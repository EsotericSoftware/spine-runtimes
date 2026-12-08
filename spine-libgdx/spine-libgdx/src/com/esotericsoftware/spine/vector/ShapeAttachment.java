/******************************************************************************
 * Spine Runtimes License Agreement
 * Last updated November 14, 2026. Replaces all prior versions.
 *
 * Copyright (c) 2013-2026, Esoteric Software LLC
 *
 * You may integrate the Spine Runtimes into software or otherwise create
 * derivative works of the Spine Runtimes (collectively, "Products"), provided
 * that:
 *   (a) each user of the Products obtains their own Spine Editor license, unless
 *   you have licensed the Spine Editor and comply with Section 2 of the Spine
 *   Editor License Agreement (https://esotericsoftware.com/spine-editor-license);
 *   (b) Products made available to others do not substitute for the Spine Editor
 *   in creating or editing skeletons or animations for the Spine Runtimes; and
 *   (c) redistribution of the Products in any form includes this license and
 *   copyright notice.
 * A user is any person or entity that uses a Product other than to integrate
 * or evaluate the Spine Runtimes.
 *
 * THE SPINE RUNTIMES ARE PROVIDED BY ESOTERIC SOFTWARE LLC "AS IS" AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL ESOTERIC SOFTWARE LLC BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES,
 * BUSINESS INTERRUPTION, OR LOSS OF USE, DATA, OR PROFITS) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THE
 * SPINE RUNTIMES, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *****************************************************************************/

package com.esotericsoftware.spine.vector;

import static com.esotericsoftware.spine.utils.SpineUtils.*;

import java.util.Arrays;

import com.badlogic.gdx.graphics.Color;
import com.badlogic.gdx.math.Affine2;
import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.FloatArray;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.Bone;
import com.esotericsoftware.spine.BonePose;
import com.esotericsoftware.spine.Skeleton;
import com.esotericsoftware.spine.Slot;
import com.esotericsoftware.spine.SlotPose;
import com.esotericsoftware.spine.attachments.Attachment;
import com.esotericsoftware.spine.attachments.VertexAttachment;

/** An attachment with contours of quadratic Bezier segments, rendered with fill and stroke styles.
 * <p>
 * Rendering and timelines read the {@link #getSetupBlock() block}, not the style objects. After changing a shape:
 * <ul>
 * <li>Keyable values: set them with the {@link Style} and {@link Stroke} setters, which update the setup block. Setters on
 * {@link Stroke.Dash}, {@link Trim}, {@link Stroke.Taper}, {@link Feather}, and {@link Paint} only change the object, written to
 * the block by the next {@link #updateStyleBlock()}.
 * <li>Style structure (styles, paints, feathers, dashes, trims, tapers, stop counts, dash pattern lengths): call
 * {@link #updateStyleBlock()}, then {@link SlotPose#setupPoseBlock()} for slots showing the shape. Style timelines keep the block
 * indices they were created with, and linked shapes must mirror the new structure.
 * <li>Vertices or topology: call {@link #modified()}, then on each linked shape of a source shape.
 * <li>A single slot's values: {@link SlotPose#setBlockValue(int, float)}.
 * </ul>
 */
public class ShapeAttachment extends VertexAttachment {
	static private int nextVersion;

	final Color color = new Color(1, 1, 1, 1);
	final Array<Style> styles;
	int[] contours = emptyi;
	int controlLength;
	@Null int[] splitContours;
	private int version = nextVersion();
	float[] styleBlock = emptyf;
	@Null ShapeAttachment sourceShape;
	boolean styleContours, strokes, styleBlends;
	int rigidStyles;
	@Null int[] rigidContours;

	@Null int[] cubicContours, cubicBones;
	@Null float[] splits, cubicVertices;
	int cubicWeightedVertexCount;

	private int derivedVersion = -1;
	private final float[] controlBounds = new float[4];
	private float[] contourBounds = emptyf;
	private int[] weightedOffsets = emptyi, distinctBones = emptyi;

	public ShapeAttachment (String name) {
		super(name);
		styles = new Array(true, 4, Style[]::new);
	}

	public ShapeAttachment (String name, Array<Style> styles) {
		super(name);
		this.styles = new Array(true, Math.max(styles.size, 4), Style[]::new);
		this.styles.addAll(styles);
	}

	public ShapeAttachment (ShapeAttachment other) {
		super(other);
		color.set(other.color);

		styles = copyStyles(other.styles);
		if (other.rigidContours != null) rigidContours = Arrays.copyOf(other.rigidContours, other.rigidContours.length);

		sourceShape = other.sourceShape;
		if (sourceShape == null) {
			contours = Arrays.copyOf(other.contours, other.contours.length);
			if (other.splitContours != null) splitContours = Arrays.copyOf(other.splitContours, other.splitContours.length);
		} else {
			contours = other.contours;
			splitContours = other.splitContours;
			setBones(other.getBones());
			setVertices(other.getVertices());
		}
		controlLength = other.controlLength;
		cubicContours = other.cubicContours;
		splits = other.splits;
		cubicBones = other.cubicBones;
		cubicVertices = other.cubicVertices;
		cubicWeightedVertexCount = other.cubicWeightedVertexCount;
		updateStyleBlock();
		modified();
	}

	/** Call after changing the style structure (see {@link ShapeAttachment}) to rebuild the setup block from the styles. Slots
	 * showing the shape keep the previous block until {@link SlotPose#setupPoseBlock()}. */
	public void updateStyleBlock () {
		int size = 0;
		Style[] items = styles.items;
		int n = styles.size;
		for (int i = 0; i < n; i++) {
			items[i].attachment = this;
			size = items[i].layout(size);
		}
		if (styleBlock.length != size) styleBlock = new float[size];
		for (int i = 0; i < n; i++)
			items[i].write(styleBlock);
		updateStyleFlags();
		updateStyleBounds();
	}

	void updateStyle (Style style) {
		updateStyleFlags();
		updateStyleBounds(style);
	}

	void updateStyleFlags () {
		Style[] items = styles.items;
		boolean lists = false, stroked = false, blends = false;
		int rigid = 0;
		for (int i = 0, n = styles.size; i < n; i++) {
			Style style = items[i];
			if (style.contours != null) lists = true;
			if (style.bone >= 0) rigid++;
			if (style instanceof Stroke) stroked = true;
			if (style.blend != null) blends = true;
		}
		styleContours = lists;
		strokes = stroked;
		styleBlends = blends;
		rigidStyles = rigid;
	}

	/** Call after changing the vertices or topology to derive the geometry caches and style bounds, then call it on each linked
	 * shape. Geometry getters throw until then. */
	public void modified () {
		if (sourceShape == null) {
			version = nextVersion(); // Unique across attachments: caches key by identity and version, and C/C++ reuse addresses.
			float[] vertices = getVertices();
			if (getUnweightedVertexCount() >= controlLength) {
				aabb(vertices, controlLength, controlBounds);
				int size = contours.length << 2;
				if (contourBounds.length != size) contourBounds = new float[size];
				computeContourBounds(vertices, 0, contours, controlLength, null, contourBounds);
			}
			if (getBones() != null) {
				deriveWeightedOffsets();
				deriveDistinctBones();
			}
			derivedVersion = version;
		} else
			derivedVersion = sourceShape.version;
		updateStyleBounds();
	}

	private void updateStyleBounds () {
		Style[] items = styles.items;
		for (int i = 0, n = styles.size; i < n; i++)
			updateStyleBounds(items[i]);
	}

	void updateStyleBounds (Style style) {
		ShapeAttachment geometry = sourceShape != null ? sourceShape : this;
		if (geometry.derivedVersion != geometry.version) return;
		int[] list = style.contours;
		if (getUnweightedVertexCount() >= controlLength) {
			if (list != null) contourUnion(geometry.contourBounds, list, list.length, style.bounds, 0);
		} else if (style.bone >= 0) //
			geometry.rigidBounds(list, style.bounds);
	}

	private void rigidBounds (@Null int[] list, float[] bounds) {
		float[] vertices = getVertices();
		int[] contours = this.contours, offsets = weightedOffsets;
		int contourCount = contours.length, controlLength = this.controlLength;
		float minX = Float.MAX_VALUE, minY = Float.MAX_VALUE, maxX = -Float.MAX_VALUE, maxY = -Float.MAX_VALUE;
		for (int ci = 0, cn = list == null ? contourCount : list.length; ci < cn; ci++) {
			int contour = list == null ? ci : list[ci];
			for (int i = contours[contour] >> 1, v = offsets[(contour << 1) + 1],
				n = contour + 1 < contourCount ? contours[contour + 1] >> 1 : controlLength; i < n; i += 2, v += 3) {
				float x = vertices[v], y = vertices[v + 1];
				if (x < minX) minX = x;
				if (x > maxX) maxX = x;
				if (y < minY) minY = y;
				if (y > maxY) maxY = y;
			}
		}
		bounds[0] = minX;
		bounds[1] = minY;
		bounds[2] = maxX;
		bounds[3] = maxY;
	}

	/** The geometry version, unique across attachments, changed by {@link #modified()}. A linked shape has its source's
	 * version. */
	public int getVersion () {
		return sourceShape == null ? version : sourceShape.getVersion();
	}

	/** The color the attachment is tinted, to be combined with {@link SlotPose#getColor()}. */
	public Color getColor () {
		return color;
	}

	/** The source shape if this is a linked shape, else null. A linked shape shares {@link #getContours()}, {@link #getBones()},
	 * and {@link #getVertices()} with the source shape. Its {@link #getStyles()} mirror the source's structure, but are separate
	 * instances with their own values. */
	public @Null ShapeAttachment getSourceShape () {
		return sourceShape;
	}

	/** Sets the source shape, sharing its geometry. Call {@link #modified()} after. */
	public void setSourceShape (@Null ShapeAttachment sourceShape) {
		this.sourceShape = sourceShape;
		if (sourceShape != null) {
			setBones(sourceShape.getBones());
			setVertices(sourceShape.getVertices());
			setWorldVerticesLength(sourceShape.getWorldVerticesLength());
			setWeightedVertexCount(sourceShape.getWeightedVertexCount());
			contours = sourceShape.contours;
			controlLength = sourceShape.controlLength;
			splitContours = sourceShape.splitContours;
			cubicContours = sourceShape.cubicContours;
			splits = sourceShape.splits;
			cubicBones = sourceShape.cubicBones;
			cubicVertices = sourceShape.cubicVertices;
			cubicWeightedVertexCount = sourceShape.cubicWeightedVertexCount;
		}
	}

	/** Returns a new shape with copies of this shape's styles and the {@link #getSourceShape()} set to this shape's source shape,
	 * if any, else to this shape. */
	public ShapeAttachment newLinkedShape () {
		var shape = new ShapeAttachment(getName(), copyStyles(styles));
		shape.setTimelineAttachment(getTimelineAttachment());
		shape.color.set(color);
		if (getGroups() != null) shape.setGroups(new Array(getGroups()));
		if (rigidContours != null) shape.rigidContours = Arrays.copyOf(rigidContours, rigidContours.length);
		shape.setSourceShape(sourceShape != null ? sourceShape : this);
		shape.updateStyleBlock();
		shape.modified();
		return shape;
	}

	/** The first style with the specified name, or null. */
	public @Null Style findStyle (String name) {
		if (name == null) throw new IllegalArgumentException("name cannot be null.");
		Style[] styles = this.styles.items;
		for (int i = 0, n = this.styles.size; i < n; i++)
			if (name.equals(styles[i].name)) return styles[i];
		return null;
	}

	/** Ordered fill and stroke styles. Call {@link #updateStyleBlock()} after changing. */
	public Array<Style> getStyles () {
		return styles;
	}

	/** Contours as quadratic Beziers, the {@link #getSplitContours()} as cubic Beziers. One entry per contour: its first vertex's
	 * offset in the world vertices {@code << 1}, with bit 0 set when closed. Each contour is its first point, then control, end
	 * per quadratic or control, control, end per cubic. A closed contour ends at its first point. */
	public int[] getContours () {
		return contours;
	}

	public void setContours (int[] contours) {
		if (contours == null) throw new IllegalArgumentException("contours cannot be null.");
		this.contours = contours;
	}

	/** The number of {@link #getVertices()} entries that are control points. Anchor points follow them. */
	public int getControlLength () {
		return controlLength;
	}

	public void setControlLength (int controlLength) {
		this.controlLength = controlLength;
	}

	/** Contours of cubics, converted to quadratics each frame: ascending, unique indices into {@link #getContours()}, or null. */
	public @Null int[] getSplitContours () {
		return splitContours;
	}

	public void setSplitContours (@Null int[] splitContours) {
		this.splitContours = splitContours;
	}

	/** The setup values of the styles' keyable properties. */
	public float[] getSetupBlock () {
		return styleBlock;
	}

	boolean closed (@Null int[] list) {
		int[] contours = this.contours;
		if (list == null) {
			for (int contour : contours)
				if ((contour & 1) == 0) return false;
			return contours.length > 0;
		}
		for (int c : list)
			if ((contours[c] & 1) == 0) return false;
		return list.length > 0;
	}

	/** minX,minY,maxX,maxY, excluding anchors. Valid only when control points are unweighted. */
	float[] getControlBounds () {
		return derived().controlBounds;
	}

	/** minX,minY,maxX,maxY per contour. Valid only when control points are unweighted. */
	float[] getContourBounds () {
		return derived().contourBounds;
	}

	/** Contours only rigid styles paint: ascending, unique indices into {@link #getContours()}, or null. Their controls are
	 * weighted 1 to the bone of the rigid styles painting them, with one influence. */
	public @Null int[] getRigidContours () {
		return rigidContours;
	}

	public void setRigidContours (@Null int[] rigidContours) {
		this.rigidContours = rigidContours;
	}

	/** The number of styles with a bone ({@link Style#getBone()} >= 0). */
	public int getRigidStyleCount () {
		return rigidStyles;
	}

	/** True if a style has a {@link Style#getBlend() blend mode}. */
	public boolean getStyleBlends () {
		return styleBlends;
	}

	/** For each contour, then for the anchors at {@link #getControlLength()}: the {@link #getBones()} and {@link #getVertices()}
	 * offsets of its first weighted vertex, 2 ints each, for
	 * {@link VertexAttachment#computeWeightedVertices(Bone[], int, int, int, float[], int)}. Derived by {@link #modified()}.
	 * Requires weighted controls. */
	public int[] getWeightedOffsets () {
		return derived().weightedOffsets;
	}

	private void deriveWeightedOffsets () {
		int[] contours = this.contours, bones = getBones(), offsets = weightedOffsets;
		int n = contours.length, split = getUnweightedVertexCount(), size = (n + 1) << 1;
		if (offsets.length != size) weightedOffsets = offsets = new int[size];
		for (int c = 0, i = split, v = 0, b = split; c <= n; c++) {
			for (int start = c < n ? contours[c] >> 1 : controlLength; i < start; i += 2) {
				int influences = bones[v];
				v += influences + 1;
				b += influences * 3;
			}
			offsets[c << 1] = v;
			offsets[(c << 1) + 1] = b;
		}
	}

	/** The {@link Skeleton#getBones()} indices in {@link #getBones()}, each once, ascending. Derived by {@link #modified()}.
	 * Requires weighted vertices. */
	public int[] getDistinctBones () {
		return derived().distinctBones;
	}

	private void deriveDistinctBones () {
		int[] bones = getBones();
		int n = bones.length, max = -1, count = 0;
		for (int i = 0; i < n; i += bones[i] + 1)
			for (int b = i + 1, end = b + bones[i]; b < end; b++)
				max = Math.max(max, bones[b]);
		boolean[] used = new boolean[max + 1];
		for (int i = 0; i < n; i += bones[i] + 1) {
			for (int b = i + 1, end = b + bones[i]; b < end; b++) {
				if (!used[bones[b]]) {
					used[bones[b]] = true;
					count++;
				}
			}
		}
		int[] distinct = distinctBones = new int[count];
		for (int b = 0, i = 0; i < count; b++)
			if (used[b]) distinct[i++] = b;
	}

	float[] getStyleBounds (Style style) {
		derived();
		return style.bounds;
	}

	private ShapeAttachment derived () {
		ShapeAttachment geometry = sourceShape != null ? sourceShape : this;
		int version = geometry.version;
		if (derivedVersion != version || geometry.derivedVersion != version) throw notModified();
		return geometry;
	}

	private IllegalStateException notModified () {
		return new IllegalStateException("modified() must be called after changing the shape's geometry: " + getName());
	}

	/** Stroke and feather padded world AABB: minX,minY,maxX,maxY. The shape must be the slot's applied attachment.
	 * @param scratch Holds the world vertices of weighted shapes.
	 * @return False when the shape has no control points or visible styles. */
	public boolean getWorldBounds (Skeleton skeleton, Slot slot, float[] bounds, FloatArray scratch) {
		return getWorldBounds(skeleton, slot, null, bounds, scratch);
	}

	/** Like {@link #getWorldBounds(Skeleton, Slot, float[], FloatArray)}, as rendered with a transform after world space: world
	 * space strokes and feathers keep their size.
	 * @param transform May be null. */
	public boolean getWorldBounds (Skeleton skeleton, Slot slot, @Null Affine2 transform, float[] bounds, FloatArray scratch) {
		int worldCount = visibleLength(slot);
		if (worldCount == -1) return false;
		FloatArray deform = slot.getAppliedPose().getDeform();
		int unweighted = getUnweightedVertexCount();
		if (unweighted >= controlLength) {
			float[] hull;
			if (deform.size > 0) {
				aabb(deform.items, controlLength, bounds); // Scratch, overwritten below.
				hull = bounds;
			} else
				hull = getControlBounds();
			float hminX = hull[0], hminY = hull[1], hmaxX = hull[2], hmaxY = hull[3];
			if (hminX > hmaxX) return false; // NaN.
			BonePose bone = slot.getBone().getAppliedPose();
			float a = bone.getA(), b = bone.getB(), c = bone.getC(), d = bone.getD();
			float worldX = bone.getWorldX(), worldY = bone.getWorldY();
			float ax = a * hminX, bx = a * hmaxX, ay = b * hminY, by = b * hmaxY;
			float cx = c * hminX, dx = c * hmaxX, cy = d * hminY, dy = d * hmaxY;
			return pad(skeleton, slot, null, deform.size > 0 ? deform.items : getVertices(), 0, unweighted,
				Math.min(ax, bx) + Math.min(ay, by) + worldX, Math.min(cx, dx) + Math.min(cy, dy) + worldY,
				Math.max(ax, bx) + Math.max(ay, by) + worldX, Math.max(cx, dx) + Math.max(cy, dy) + worldY, transform, bounds,
				scratch);
		}
		float[] points = scratch.setSize(worldCount);
		computeWorldVertices(skeleton, slot, 0, worldCount, points, 0);
		aabb(points, controlLength, bounds);
		if (bounds[0] > bounds[2]) return false; // NaN.
		return pad(skeleton, slot, points, null, 0, 0, bounds[0], bounds[1], bounds[2], bounds[3], transform, bounds, null);
	}

	/** Like {@link #getWorldBounds(Skeleton, Slot, float[], FloatArray)}, but from the slot's computed local points instead of
	 * computing them again.
	 * @param points The controls then anchors, in the slot bone's space, from <code>offset</code>.
	 * @param transform See {@link #getWorldBounds(Skeleton, Slot, Affine2, float[], FloatArray)}. */
	public boolean getWorldBounds (Slot slot, float[] points, int offset, @Null Affine2 transform, float[] bounds) {
		if (visibleLength(slot) == -1) return false;
		BonePose bone = slot.getBone().getAppliedPose();
		float a = bone.getA(), b = bone.getB(), c = bone.getC(), d = bone.getD();
		float worldX = bone.getWorldX(), worldY = bone.getWorldY();
		float minX = Float.MAX_VALUE, minY = Float.MAX_VALUE, maxX = -Float.MAX_VALUE, maxY = -Float.MAX_VALUE;
		for (int i = offset, n = offset + controlLength; i < n; i += 2) {
			float lx = points[i], ly = points[i + 1], x = a * lx + b * ly + worldX, y = c * lx + d * ly + worldY;
			if (x < minX) minX = x;
			if (x > maxX) maxX = x;
			if (y < minY) minY = y;
			if (y > maxY) maxY = y;
		}
		if (minX > maxX) return false; // NaN.
		return pad(null, slot, null, points, offset, getWorldVerticesLength(), minX, minY, maxX, maxY, transform, bounds, null);
	}

	private int visibleLength (Slot slot) {
		if (controlLength == 0 || styles.size == 0) return -1;
		float[] block = slot.getAppliedPose().getBlock();
		Style[] items = styles.items;
		int length = -1;
		for (int i = 0, n = styles.size; i < n; i++) {
			Style style = items[i];
			if (block[style.blockIndex + Style.VISIBLE] == 0) continue;
			if (length == -1) length = controlLength;
			Feather feather = style.feather;
			if (feather != null && !feather.inner) length = Math.max(length, feather.anchor + 4);
		}
		return length;
	}

	/** Pads by the styles' reach: local parts before the transform, world space stroke widths and feather strengths after it. */
	private boolean pad (@Null Skeleton skeleton, Slot slot, @Null float[] world, @Null float[] local, int localOffset,
		int localLength, float minX, float minY, float maxX, float maxY, @Null Affine2 transform, float[] bounds,
		@Null FloatArray scratch) {
		float[] block = slot.getAppliedPose().getBlock();
		BonePose bone = slot.getBone().getAppliedPose();
		float a = bone.getA(), b = bone.getB(), c = bone.getC(), d = bone.getD();
		float extentX = (float)Math.sqrt(a * a + b * b), extentY = (float)Math.sqrt(c * c + d * d);
		float padX = 0, padY = 0, preX = 0, preY = 0, post = 0;
		Style[] items = styles.items;
		for (int i = 0, n = styles.size; i < n; i++) {
			Style style = items[i];
			if (block[style.blockIndex + Style.VISIBLE] == 0) continue;
			Stroke stroke = style instanceof Stroke ? (Stroke)style : null;
			boolean isLocal = style.local;
			float fpadX = 0, fpadY = 0;
			Feather feather = style.feather;
			if (feather != null && !feather.inner) {
				float ox, oy;
				int p = feather.anchor;
				if (world != null) {
					ox = world[p + 2] - world[p];
					oy = world[p + 3] - world[p + 1];
				} else if (p + 4 <= localLength) {
					int q = localOffset + p;
					float lx = local[q + 2] - local[q], ly = local[q + 3] - local[q + 1];
					ox = a * lx + b * ly;
					oy = c * lx + d * ly;
				} else {
					float[] anchors = scratch.setSize(4);
					computeWorldVertices(skeleton, slot, p, 4, anchors, 0);
					ox = anchors[2] - anchors[0];
					oy = anchors[3] - anchors[1];
				}
				float strength = Math.max(block[style.blockFeather], 0);
				fpadX = strength * (isLocal ? extentX : 1) + Math.abs(ox);
				fpadY = strength * (isLocal ? extentY : 1) + Math.abs(oy);
				if (isLocal) {
					preX = Math.max(preX, fpadX);
					preY = Math.max(preY, fpadY);
				} else {
					preX = Math.max(preX, Math.abs(ox));
					preY = Math.max(preY, Math.abs(oy));
					post = Math.max(post, strength);
				}
			}
			if (stroke != null) {
				int bi = style.blockIndex;
				float reach = Stroke.reach(block[bi + Stroke.WIDTH], stroke.join, block[bi + Stroke.MITER_LIMIT]);
				padX = Math.max(padX, reach * (isLocal ? extentX : 1) + fpadX);
				padY = Math.max(padY, reach * (isLocal ? extentY : 1) + fpadY);
				if (isLocal) {
					preX = Math.max(preX, reach * extentX + fpadX);
					preY = Math.max(preY, reach * extentY + fpadY);
				} else
					post = Math.max(post, reach + (feather != null && !feather.inner ? Math.max(block[style.blockFeather], 0) : 0));
			} else {
				padX = Math.max(padX, fpadX);
				padY = Math.max(padY, fpadY);
			}
		}
		if (transform == null) {
			bounds[0] = minX - padX;
			bounds[1] = minY - padY;
			bounds[2] = maxX + padX;
			bounds[3] = maxY + padY;
			return true;
		}
		float x = (minX + maxX) * 0.5f, y = (minY + maxY) * 0.5f, w = maxX - x + preX, h = maxY - y + preY;
		float ta = transform.m00, tb = transform.m01, tc = transform.m10, td = transform.m11;
		float cx = ta * x + tb * y + transform.m02, cy = tc * x + td * y + transform.m12;
		float ex = Math.abs(ta) * w + Math.abs(tb) * h + post, ey = Math.abs(tc) * w + Math.abs(td) * h + post;
		bounds[0] = cx - ex;
		bounds[1] = cy - ey;
		bounds[2] = cx + ex;
		bounds[3] = cy + ey;
		return true;
	}

	/** Nonessential cubic contours, or null. One entry per contour: first vertex index {@code << 1}, with bit 0 set when
	 * closed. */
	public @Null int[] getCubicContours () {
		return cubicContours;
	}

	public void setCubicContours (@Null int[] cubicContours) {
		this.cubicContours = cubicContours;
	}

	/** Nonessential pinned fractional quadratic count per outgoing cubic knot, or null. A split n is ceil(n) quadratics over the
	 * cubic's t, placed so the last grows from zero length as n passes an integer. */
	public @Null float[] getSplits () {
		return splits;
	}

	public void setSplits (@Null float[] splits) {
		this.splits = splits;
	}

	/** Nonessential cubic contour bones for weighted vertices, or null when unavailable or no cubic vertices are weighted. See
	 * {@link #getBones()}. */
	public @Null int[] getCubicBones () {
		return cubicBones;
	}

	public void setCubicBones (@Null int[] cubicBones) {
		this.cubicBones = cubicBones;
	}

	/** Nonessential cubic contour vertices, or null. See {@link #getVertices()}. */
	public @Null float[] getCubicVertices () {
		return cubicVertices;
	}

	public void setCubicVertices (@Null float[] cubicVertices) {
		this.cubicVertices = cubicVertices;
	}

	/** Nonessential number of weighted vertex values at the end of {@link #getCubicVertices()} (2 per vertex). */
	public int getCubicWeightedVertexCount () {
		return cubicWeightedVertexCount;
	}

	public void setCubicWeightedVertexCount (int cubicWeightedVertexCount) {
		this.cubicWeightedVertexCount = cubicWeightedVertexCount;
	}

	public Attachment copy () {
		return new ShapeAttachment(this);
	}

	static private synchronized int nextVersion () {
		return nextVersion++;
	}

	static private Array<Style> copyStyles (Array<Style> styles) {
		int n = styles.size;
		Array<Style> copies = new Array(true, n, Style[]::new);
		Style[] items = styles.items;
		for (int i = 0; i < n; i++) {
			Style style = items[i];
			copies.add(style instanceof Stroke stroke ? new Stroke(stroke) : new Fill((Fill)style));
		}
		return copies;
	}

	static void computeContourBounds (float[] points, int offset, int[] contours, int controlLength, @Null int[] list,
		float[] bounds) {
		for (int ci = 0, cn = list == null ? contours.length : list.length; ci < cn; ci++)
			contourBounds(points, offset, contours, controlLength, list == null ? ci : list[ci], bounds);
	}

	static void contourBounds (float[] points, int offset, int[] contours, int controlLength, int c, float[] bounds) {
		int n = contours.length, b = c << 2;
		float minX = Float.MAX_VALUE, minY = Float.MAX_VALUE, maxX = -Float.MAX_VALUE, maxY = -Float.MAX_VALUE;
		for (int i = offset + (contours[c] >> 1),
			end = offset + (c + 1 < n ? contours[c + 1] >> 1 : controlLength); i < end; i += 2) {
			float x = points[i], y = points[i + 1];
			if (x < minX) minX = x;
			if (x > maxX) maxX = x;
			if (y < minY) minY = y;
			if (y > maxY) maxY = y;
		}
		bounds[b] = minX;
		bounds[b + 1] = minY;
		bounds[b + 2] = maxX;
		bounds[b + 3] = maxY;
	}

	static void contourUnion (float[] bounds, @Null int[] list, int count, float[] output, int o) {
		float minX = Float.MAX_VALUE, minY = Float.MAX_VALUE, maxX = -Float.MAX_VALUE, maxY = -Float.MAX_VALUE;
		for (int i = 0; i < count; i++) {
			int b = (list == null ? i : list[i]) << 2;
			float v = bounds[b];
			if (v < minX) minX = v;
			v = bounds[b + 1];
			if (v < minY) minY = v;
			v = bounds[b + 2];
			if (v > maxX) maxX = v;
			v = bounds[b + 3];
			if (v > maxY) maxY = v;
		}
		output[o] = minX;
		output[o + 1] = minY;
		output[o + 2] = maxX;
		output[o + 3] = maxY;
	}
}
