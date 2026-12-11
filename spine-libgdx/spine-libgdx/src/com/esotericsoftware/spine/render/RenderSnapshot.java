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

package com.esotericsoftware.spine.render;

import static com.esotericsoftware.spine.BlendMode.*;
import static com.esotericsoftware.spine.render.RenderSettings.*;
import static com.esotericsoftware.spine.utils.SpineUtils.*;

import java.util.Arrays;

import com.badlogic.gdx.graphics.Color;
import com.badlogic.gdx.graphics.Texture;
import com.badlogic.gdx.graphics.g2d.TextureRegion;
import com.badlogic.gdx.math.Affine2;
import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.FloatArray;
import com.badlogic.gdx.utils.IntArray;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.BlendMode;
import com.esotericsoftware.spine.BlendPose;
import com.esotericsoftware.spine.Bone;
import com.esotericsoftware.spine.BoneData;
import com.esotericsoftware.spine.BonePose;
import com.esotericsoftware.spine.Group;
import com.esotericsoftware.spine.GroupData;
import com.esotericsoftware.spine.GroupPose;
import com.esotericsoftware.spine.Skeleton;
import com.esotericsoftware.spine.Slot;
import com.esotericsoftware.spine.SlotData;
import com.esotericsoftware.spine.SlotPose;
import com.esotericsoftware.spine.attachments.Attachment;
import com.esotericsoftware.spine.attachments.ClippingAttachment;
import com.esotericsoftware.spine.attachments.MeshAttachment;
import com.esotericsoftware.spine.attachments.RegionAttachment;
import com.esotericsoftware.spine.attachments.ScissorAttachment;
import com.esotericsoftware.spine.attachments.Sequence;
import com.esotericsoftware.spine.vector.ShapeAttachment;
import com.esotericsoftware.spine.vector.Style;

/** Camera independent rendering snapshot of units in draw order: entries, resolved pose geometry, scopes, tint folds, and clip
 * jobs. Each record call appends a unit, a skeleton or a shape. Valid until the next {@link #begin(boolean)}. Recording only
 * reads the skeletons and attachments, so snapshots can record on other threads, one per thread, while the skeletons aren't
 * modified. Public members are what the shape compilers read of shape entries, and {@link #entriesSize} for hosts walking the
 * entries. */
public class RenderSnapshot {
	/** Entry types, the {@link #ENTRY_TYPE} field. */
	static public final int RASTER = 0, VECTOR = 1, POLYGON_CLIP = 2, POLYGON_CLIP_END = 3, SEPARATOR = 4, SCOPE = 5,
		SCOPE_END = 6, CLIP_SOURCE = 7;
	/** Entry fields of every type. The object is an index in {@link #objects}: the attachment (a raster texture follows it), or
	 * the SEPARATOR slot (null for {@link #endRun()}) followed by its skeleton (null after a shape or before any unit). The draw
	 * order is the index in its skeleton's applied draw order of the slot being recorded, -1 for CLIP_SOURCE entries and entries
	 * of no slot. */
	static public final int ENTRY_TYPE = 0, ENTRY_OBJECT = 1, ENTRY_DRAW_ORDER = 12, ENTRY_SIZE = 13;
	/** RASTER, VECTOR, and POLYGON_CLIP entry fields: position, point, or polygon offset and count in {@link #geometry} (-1 for a
	 * VECTOR_FLAG_STATIC entry without VECTOR_FLAG_ANCHORS: its points are the attachment vertices), blend mode ordinal, tint
	 * state offset (-1 identity), clip job (-1 none). */
	static public final int ENTRY_OFFSET = 2, ENTRY_COUNT = 3, ENTRY_BLEND = 4, ENTRY_TINT = 9, ENTRY_CLIP = 10;
	/** RASTER entry fields: index in {@link #uvs} and {@link #indices}, index in {@link #colors}, then the triangle index
	 * count. */
	static final int ENTRY_UVS = 5, ENTRY_COLOR = 6, ENTRY_INDEX_COUNT = 8;
	/** VECTOR entry fields: state offset, flags, style block offset (-1 setup block) and length. */
	static public final int ENTRY_STATE = 5, ENTRY_FLAGS = 6, ENTRY_BLOCK = 7, ENTRY_BLOCK_LENGTH = 8;
	/** SEPARATOR entry fields: the active POLYGON_CLIP entry offset and id among the recorded skeletons, -1 when none.
	 * {@link #ENTRY_CLIP} is the effective group clip job, captured before groups close. {@link #ENTRY_TINT} is the tint state of
	 * the skeleton's last draw before it, -1 when none or for {@link #endRun()}. SCOPE and SCOPE_END entry field: the scope record
	 * offset. */
	static final int ENTRY_POLYGON_CLIP = 2, ENTRY_POLYGON_CLIP_ID = 3, ENTRY_SCOPE = 2;
	/** RASTER, VECTOR, and SEPARATOR entry field: the {@link #geometry} offset of the active scissor's two world corners, the
	 * intersection of the active {@link ScissorAttachment scissors}, -1 when none. Draws sharing a scissor share the offset. */
	static final int ENTRY_SCISSOR = 11;
	/** Entry vector flags. VECTOR_FLAG_DARK: the state's dark color applies. VECTOR_FLAG_STATIC: every control point is unweighted
	 * and undeformed, read from the attachment vertices. VECTOR_FLAG_ANCHORS: points offset/count are the weighted tail.
	 * VECTOR_FLAG_RIGID: the state has rigid style transforms and the points hold only the unweighted prefix, the contours not in
	 * {@link ShapeAttachment#getRigidContours()}, and the anchors, the rest undefined. VECTOR_FLAG_SPLIT: the shape has
	 * {@link ShapeAttachment#getSplitContours() split contours}, whose cubics the compiler converts, so it's never static.
	 * VECTOR_FLAG_BLENDS: the state has per style blend modes. The 8 bits from VECTOR_ADDITIVE_SHIFT are how additive the entry's
	 * blend mode is (0-255), 0 unless it is additive. Styles with their own additive blend mode are fully additive. */
	static public final int VECTOR_FLAG_DARK = 1, VECTOR_FLAG_STATIC = 2, VECTOR_FLAG_ANCHORS = 4, VECTOR_FLAG_RIGID = 8,
		VECTOR_FLAG_SPLIT = 16, VECTOR_FLAG_BLENDS = 32, VECTOR_ADDITIVE_SHIFT = 8;
	/** Entry vector state offsets: bone 2x3, skeleton/slot/shape color light fold RGBA, skeleton/slot/shape color dark fold RGB.
	 * VECTOR_FLAG_RIGID entries append the bone world 2x3 (a, b, c, d, worldX, worldY) of each rigid style
	 * ({@link Style#getBone()} >= 0) at VECTOR_STATE_RIGID, in style order. VECTOR_FLAG_BLENDS entries then append each style's
	 * blend mode ordinal ({@link Style#getBlend()}, else the entry's), in style order. */
	static public final int VECTOR_STATE_TRANSFORM = 0, VECTOR_STATE_LIGHT = 6, VECTOR_STATE_DARK = 10, VECTOR_STATE_SIZE = 13,
		VECTOR_STATE_RIGID = 13;
	/** Entry tint state offsets: uncombined group PMA ({@code rgb * mul + alpha * add}) and alpha product, full group RGBA product
	 * for markers. */
	static public final int TINT_MUL = 0, TINT_ADD = 3, TINT_ALPHA = 6, TINT_MARKER = 7, TINT_SIZE = 11;

	/** A scope is a run of a combined group's consecutive draws, rendered to a buffer and composited as one, or a layer: a single
	 * draw whose slot has a special blend mode. Scope offsets: parent scope offset (-1 main), composite clip job (-1), color
	 * offset, the first member's {@link #ENTRY_DRAW_ORDER}, then the composite's blend mode ordinal. A special mode blends with
	 * the parent scope's content (never main): fallback is the simple mode when the plan can't provide the backdrop, or hidden's
	 * ordinal to not draw, and spill is 1 to also draw where the backdrop is transparent. SCOPE_COLOR addresses 7 geometry floats:
	 * PMA light RGBA + dark add RGB, including the outer tint fold. SCOPE_AMOUNT (0-255) is a special mode's blend amount, else
	 * the composite's dark alpha, how additive it is: 0 unless {@link #darkAdditive}. */
	static final int SCOPE_PARENT = 0, SCOPE_CLIP = 1, SCOPE_COLOR = 2, SCOPE_DRAW_ORDER = 3, SCOPE_BLEND = 4, SCOPE_FALLBACK = 5,
		SCOPE_SPILL = 6, SCOPE_AMOUNT = 7, SCOPE_SIZE = 8;

	/** Clip job offsets: source key (the clip slot index in its skeleton, or the slot count plus the clip group index, times 2
	 * plus luminance), {@link #groupBounds} group index, inverse flag, parent job offset (-1), the first clip source entry offset
	 * and the count of consecutive source entries (shared by the jobs of a skeleton's source key), luminance flag, and the
	 * {@link #geometry} offset of the threshold and softness (-1 when they leave coverage unchanged). */
	static final int CLIP_KEY = 0, CLIP_GROUP = 1, CLIP_INVERSE = 2, CLIP_PARENT = 3, CLIP_ENTRY = 4, CLIP_COUNT = 5,
		CLIP_LUMINANCE = 6, CLIP_REMAP = 7, CLIP_SIZE = 8;

	/** Unit offsets: where a recorded unit's entries, scope records, and clip records start. */
	static final int UNIT_ENTRY = 0, UNIT_SCOPE = 1, UNIT_CLIP = 2, UNIT_SIZE = 3;

	static private final int STACK_GROUP = 0, STACK_SCOPE = 1, STACK_CLIP = 2, STACK_TINT = 3, STACK_BLEND = 4, STACK_ADDITIVE = 5,
		STACK_SIZE = 6;
	static private final int SOURCE_NONE = 0, SOURCE_OK = 1, SOURCE_UNAVAILABLE = 2;

	/** The {@link #begin(boolean)} color representation. */
	boolean pmaColors;
	/** True if shaders take the dark alpha as how additive a raster draw or composite is. Else PMA colors fold it into the light
	 * alpha and straight colors blend fully additive. */
	boolean darkAdditive;
	/** How additive the draw being recorded is (0-255), 0 unless its blend mode is additive. */
	int additive;
	/** The blend amount of the layer being recorded (0-255), for {@link #beginLayer}. */
	private int fill;
	/** True if the recording omitted content the device doesn't support. Kept without {@code RENDER_METRICS}. */
	boolean omitted;
	/** Omission diagnostics. */
	final Metrics metrics = new Metrics();

	/** Backend features available to {@link #record}. Shapes are omitted without {@link #vector}, under a polygon clip without
	 * {@link #polygonShapes}, and under a scissor without {@link #scissorShapes}. Groups with a clip source are omitted without
	 * {@link #groupClips} (and {@link #vector} for shape clip sources). Combined groups render uncombined without
	 * {@link #combinedGroups}, their members drawing with the group's blend mode when theirs is normal, and special blend modes
	 * use their fallback. Slot and group dark colors are ignored without {@link #tintBlack}. */
	boolean vector = true, polygonShapes = true, scissorShapes = true, groupClips = true, combinedGroups = true, tintBlack = true;
	/** Bits {@code 1 << BlendMode.ordinal()} of the supported blend modes, others record as normal, special modes as their
	 * fallback. Default all. */
	int blendModes = -1;

	/** {@link #ENTRY_SIZE} ints per entry, fields per the ENTRY_* offsets. CLIP_SOURCE entries are frozen clip source content, not
	 * streamed: the RASTER layout for regions and meshes, the VECTOR layout for shapes. Alpha clips record white at the source
	 * alpha, luminance clips the slot and attachment colors, with {@link #ENTRY_TINT} for clip group members. */
	public int[] entries = emptyi;
	public int entriesSize;
	/** Point pairs, vector/tint states, style blocks, composite colors. */
	public float[] geometry = emptyf;
	int geometrySize;
	/** Attachment UV and triangle index arrays, referenced rather than copied, one of each per raster entry. */
	float[][] uvs = new float[32][];
	int uvsSize;
	short[][] indices = new short[32][];
	/** Light and dark colors, one pair per RASTER entry and raster CLIP_SOURCE entry. */
	int[] colors = emptyi, darkColors = emptyi;
	int colorsSize;
	/** Attachments, textures, separator slots, and their skeletons. */
	public Object[] objects = new Object[32];
	int objectsSize;
	/** VECTOR and shape CLIP_SOURCE entries. */
	int vectorCount;
	/** Scissors started. */
	int scissorCount;
	/** Packed SCOPE_* records. */
	final IntArray scopes = new IntArray(0);
	/** Packed CLIP_* records. */
	final IntArray clips = new IntArray(0);
	/** Packed UNIT_* records, one per {@link #record} call, and one for an {@link #endRun()} before any. */
	final IntArray units = new IntArray(0);
	/** World minX,minY,maxX,maxY per group, inverted (min > max) when empty. Skeletons with clipped groups append theirs in record
	 * order. A group collects bounds from its first clip job, the only reader. */
	final FloatArray groupBounds = new FloatArray(0);
	/** World minX,minY,maxX,maxY per scope record, inverted when empty: the draws in its buffer. */
	final FloatArray scopeBounds = new FloatArray(0);

	Skeleton skeleton;
	private @Null Affine2 transform;
	private int[] stackInts = emptyi;
	private float[] stackFloats = emptyf;
	private int stackIntsSize, stackFloatsSize;
	private boolean[] needsBounds = emptyb, hasLayers = emptyb, separatorSlots = emptyb;
	private int[] groupJobs = emptyi, previousJobs = emptyi, sources = emptyi, sourceCounts = emptyi, sourceStates = emptyi;
	private int droppedLevel = -1, groupBase, polygonClips, lastTint, drawIndex = -1, innerBounds = -1;
	private boolean anyBounds, polygonOpen;
	private @Null SlotData[] scissorEnds = new SlotData[0];
	private float[] scissorRects = emptyf; // Per active scissor its world minX, minY, maxX, maxY.
	private int activeScissors, scissor = -1;
	private final float[] drawBounds = new float[4];
	private final FloatArray boundsScratch = new FloatArray(0);
	private Bone[] localBones = new Bone[0];

	RenderSnapshot () {
	}

	/** Removes all entries and releases the recorded skeleton, attachments, and textures. */
	void clear () {
		skeleton = null;
		omitted = false;
		entriesSize = 0;
		vectorCount = 0;
		scissorCount = 0;
		clearScissors();
		geometrySize = 0;
		colorsSize = 0;
		Arrays.fill(uvs, 0, uvsSize, null);
		Arrays.fill(indices, 0, uvsSize, null);
		uvsSize = 0;
		Arrays.fill(objects, 0, objectsSize, null);
		objectsSize = 0;
		scopes.clear();
		clips.clear();
		units.clear();
		groupBounds.clear();
		scopeBounds.clear();
		stackIntsSize = 0;
		innerBounds = -1;
		stackFloatsSize = 0;
		droppedLevel = -1;
		polygonClips = 0;
		polygonOpen = false;
		if (RENDER_METRICS) {
			metrics.unsupportedShapes = 0;
			metrics.unsupportedBlends = 0;
			metrics.unsupportedGroups = 0;
			metrics.droppedGroupBuffers = 0;
			metrics.droppedGroupClips = 0;
		}
	}

	/** Clears the snapshot to record skeletons and shapes in draw order with {@link #record(Skeleton, Affine2, Array)} and
	 * {@link #record(ShapeAttachment, Affine2, Color)}.
	 * @param pmaColors Whether canonical RGB is multiplied by source alpha. */
	void begin (boolean pmaColors) {
		clear();
		this.pmaColors = pmaColors;
	}

	/** Appends the skeleton's ordered entries and freezes their pose state. A polygon clip the previous skeleton left open ends
	 * before them.
	 * @param transform Applied to the skeleton's world coordinates, so skeletons drawn with different transforms can render as one
	 *           plan, or null.
	 * @param separators Slots before which to record a separator, so each starts a run, even when the slot doesn't have an
	 *           attachment visible. */
	void record (Skeleton skeleton, @Null Affine2 transform, @Null Array<SlotData> separators) {
		if (polygonOpen) {
			polygonOpen = false;
			entry(POLYGON_CLIP_END);
		}
		int entryStart = entriesSize;
		units.add(entryStart, scopes.size, clips.size);
		this.skeleton = skeleton;
		this.transform = transform;
		lastTint = -1;
		groupBase = groupBounds.size >> 2;
		boolean hasGroups = skeleton.getGroups().size > 0;
		if (hasGroups) beginGroups();
		Array<Slot> drawOrder = skeleton.getDrawOrder().getAppliedPose();
		Slot[] slots = drawOrder.items;
		boolean[] separatorSlots = separators != null ? separatorSlots(separators) : null;
		ClippingAttachment polygon = null;
		int polygonEntry = -1;
		boolean visible = skeleton.getColor().a != 0; // Clips and separators still record.
		for (int i = 0, n = drawOrder.size; i < n; i++) {
			Slot slot = slots[i];
			drawIndex = i;
			if (separatorSlots != null && separatorSlots[slot.getData().getIndex()]) separator(slot, polygonEntry);
			if (active(slot)) {
				SlotPose pose = slot.getAppliedPose();
				Attachment a = attachment(slot, pose);
				if (a instanceof ScissorAttachment attachment) {
					if (polygon != null && polygon.getEndSlot() == slot.getData()) {
						entry(POLYGON_CLIP_END);
						polygon = null;
						polygonEntry = -1;
					}
					if (activeScissors > 0) endScissors(slot.getData());
					startScissor(slot, attachment);
					continue;
				}
				if (a instanceof ClippingAttachment attachment) {
					if (polygon != null && polygon.getEndSlot() == slot.getData()) {
						entry(POLYGON_CLIP_END);
						polygon = null;
						polygonEntry = -1;
					}
					if (activeScissors > 0) endScissors(slot.getData());
					if (polygon == null && startsPolygonClip(slot, attachment)) {
						polygon = attachment;
						int count = attachment.getWorldVerticesLength(), offset = geometrySize;
						int c = entry(POLYGON_CLIP);
						int[] items = entries;
						items[c + ENTRY_OFFSET] = offset;
						items[c + ENTRY_COUNT] = count;

						float[] vertices = geometry;
						if (vertices.length < offset + count) geometry = vertices = grow(vertices, offset, count);
						geometrySize = offset + count;
						attachment.computeWorldVertices(skeleton, slot, vertices, offset);
						addObject(attachment);
						polygonEntry = c;
						polygonClips++;
					}
					continue;
				}
				if (visible && a != null && pose.getColor().a != 0 && (!hasGroups || !invisible(slot, a))) {
					if (a instanceof RegionAttachment region) {
						Sequence sequence = region.getSequence();
						int index = sequence.resolveIndex(pose), offset = geometrySize;
						float[] vertices = geometry;
						if (vertices.length < offset + 8) geometry = vertices = grow(vertices, offset, 8);
						geometrySize = offset + 8;
						region.computeWorldVertices(slot, sequence.getOffsets(index), vertices, offset);
						if ((scissor == -1 || !outsideScissor(offset, 8)) && (!hasGroups || syncGroups(slot, a, offset, 8))) {
							rasterDraw(offset, 8, slot, region, region.getColor(), texture(slot, region, sequence.getRegion(index)),
								sequence.getUVs(index), RegionAttachment.QUAD_TRIANGLES);
						}
					} else if (a instanceof MeshAttachment mesh) {
						int count = mesh.getWorldVerticesLength();
						int offset = geometrySize;
						float[] vertices = geometry;
						if (vertices.length < offset + count) geometry = vertices = grow(vertices, offset, count);
						geometrySize = offset + count;
						mesh.computeWorldVertices(skeleton, slot, vertices, offset);
						Sequence sequence = mesh.getSequence();
						int index = sequence.resolveIndex(pose);
						if ((scissor == -1 || !outsideScissor(offset, count)) && (!hasGroups || syncGroups(slot, a, offset, count))) {
							rasterDraw(offset, count, slot, mesh, mesh.getColor(), texture(slot, mesh, sequence.getRegion(index)),
								sequence.getUVs(index), mesh.getTriangles());
						}
					} else if (RENDER_VECTOR && a instanceof ShapeAttachment shape) {
						if (!vector || (polygon != null && !polygonShapes) || (scissor != -1 && !scissorShapes)) {
							omitted = true;
							if (RENDER_METRICS) metrics.unsupportedShapes++;
						} else if (!hasGroups || syncGroups(slot, a, -1, 0)) //
							vectorDraw(slot, pose, shape, hasGroups);
					}
				}
			}
			if (polygon != null && polygon.getEndSlot() == slot.getData()) {
				entry(POLYGON_CLIP_END);
				polygon = null;
				polygonEntry = -1;
			}
			if (activeScissors > 0) endScissors(slot.getData());
		}
		drawIndex = -1;
		closeGroups();
		clearScissors();
		if (polygon != null) polygonOpen = true;
		if (transform != null) {
			transform(transform, entryStart);
			this.transform = null;
		}
	}

	/** Appends a shape without a skeleton, freezing its transform and color. A polygon clip the previous skeleton left open ends
	 * before it.
	 * @param transform The shape's local to world transform, in place of a slot bone's world transform, or null for identity.
	 * @param color Multiplies the shape's color, or null for white.
	 * @throws IllegalArgumentException For a weighted shape. */
	void record (ShapeAttachment shape, @Null Affine2 transform, @Null Color color) {
		if (shape.getBones() != null) throw new IllegalArgumentException("Weighted shapes require a skeleton: " + shape.getName());
		if (polygonOpen) {
			polygonOpen = false;
			entry(POLYGON_CLIP_END);
		}
		units.add(entriesSize, scopes.size, clips.size);
		skeleton = null;
		Color shapeColor = shape.getColor();
		float r = shapeColor.r, g = shapeColor.g, b = shapeColor.b, a = shapeColor.a;
		if (color != null) {
			r *= color.r;
			g *= color.g;
			b *= color.b;
			a *= color.a;
		}
		if (a != 0) {
			if (RENDER_VECTOR && vector)
				shapeEntry(shape, transform, r, g, b, a);
			else {
				omitted = true;
				if (RENDER_METRICS) metrics.unsupportedShapes++;
			}
		}
	}

	/** Records a separator after the recorded units, ending a polygon clip the previous skeleton left open first. It belongs to
	 * the last unit, or before any to an empty unit. */
	void endRun () {
		if (polygonOpen) {
			polygonOpen = false;
			entry(POLYGON_CLIP_END);
		}
		if (units.size == 0) units.add(entriesSize, scopes.size, clips.size);
		separator(null, -1);
	}

	private boolean[] separatorSlots (Array<SlotData> separators) {
		Array<SlotData> slots = skeleton.getData().getSlots();
		int count = slots.size;
		boolean[] flags = separatorSlots = size(separatorSlots, count);
		Arrays.fill(flags, 0, count, false);
		Object[] items = separators.items;
		for (int i = 0, n = separators.size; i < n; i++) {
			var data = (SlotData)items[i];
			if (data.getIndex() < count && slots.items[data.getIndex()] == data) flags[data.getIndex()] = true;
		}
		return flags;
	}

	/** Group bounds are transformed as they are added. */
	private void transform (Affine2 t, int entryStart) {
		int[] entries = this.entries;
		float[] g = geometry;
		Object[] objects = this.objects;
		for (int e = entryStart, lastScissor = -1; e < entriesSize; e += ENTRY_SIZE) {
			int scissor = entries[e + ENTRY_SCISSOR];
			if (scissor > lastScissor) { // Scissors are allocated in entry order.
				transformPoints(t, g, scissor, 4);
				lastScissor = scissor;
			}
			int type = entries[e];
			if (type == VECTOR || (type == CLIP_SOURCE && objects[entries[e + ENTRY_OBJECT]] instanceof ShapeAttachment)) {
				// Points are in bone space: only the matrices map.
				int s = entries[e + ENTRY_STATE];
				transform(t, g, s + VECTOR_STATE_TRANSFORM);
				if ((entries[e + ENTRY_FLAGS] & VECTOR_FLAG_RIGID) != 0) {
					var shape = (ShapeAttachment)objects[entries[e + ENTRY_OBJECT]];
					for (int o = s + VECTOR_STATE_RIGID, n = o + shape.getRigidStyleCount() * 6; o < n; o += 6)
						transform(t, g, o);
				}
			} else if (type == RASTER || type == POLYGON_CLIP || type == CLIP_SOURCE)
				transformPoints(t, g, entries[e + ENTRY_OFFSET], entries[e + ENTRY_COUNT]);
		}
	}

	int unitCount () {
		return units.size / UNIT_SIZE;
	}

	private void separator (@Null Slot slot, int polygonEntry) {
		int clip = separatorClip();
		closeGroups();
		int b = entry(SEPARATOR);
		int[] items = entries;
		items[b + ENTRY_POLYGON_CLIP] = polygonEntry;
		items[b + ENTRY_POLYGON_CLIP_ID] = polygonEntry == -1 ? -1 : polygonClips - 1;
		items[b + ENTRY_CLIP] = clip;
		items[b + ENTRY_TINT] = slot != null ? lastTint : -1;
		items[b + ENTRY_SCISSOR] = scissor;
		addObjects(slot, skeleton);
	}

	private void startScissor (Slot slot, ScissorAttachment attachment) {
		int index = activeScissors++;
		if (scissorEnds.length == index) {
			scissorEnds = Arrays.copyOf(scissorEnds, index + 4);
			scissorRects = Arrays.copyOf(scissorRects, index + 4 << 2);
		}
		scissorEnds[index] = attachment.getEndSlot();
		float[] rects = scissorRects;
		int r = index << 2;
		attachment.computeWorldRectangle(skeleton, slot, rects, r);
		float x1 = rects[r], y1 = rects[r + 1], x2 = rects[r + 2], y2 = rects[r + 3];
		rects[r] = Math.min(x1, x2);
		rects[r + 1] = Math.min(y1, y2);
		rects[r + 2] = Math.max(x1, x2);
		rects[r + 3] = Math.max(y1, y2);
		scissorCount++;
		intersectScissors();
	}

	/** Ends the scissors whose end slot is the specified slot. */
	private void endScissors (SlotData slot) {
		SlotData[] ends = scissorEnds;
		float[] rects = scissorRects;
		int count = activeScissors, kept = 0;
		for (int i = 0; i < count; i++) {
			if (ends[i] == slot) continue;
			if (kept != i) {
				ends[kept] = ends[i];
				System.arraycopy(rects, i << 2, rects, kept << 2, 4);
			}
			kept++;
		}
		if (kept == count) return;
		Arrays.fill(ends, kept, count, null);
		activeScissors = kept;
		intersectScissors();
	}

	/** Records the active scissors' intersection as two corners, empty at the first corner when they don't overlap. */
	private void intersectScissors () {
		int count = activeScissors;
		if (count == 0) {
			scissor = -1;
			return;
		}
		float[] rects = scissorRects;
		float minX = rects[0], minY = rects[1], maxX = rects[2], maxY = rects[3];
		for (int r = 4, n = count << 2; r < n; r += 4) {
			minX = Math.max(minX, rects[r]);
			minY = Math.max(minY, rects[r + 1]);
			maxX = Math.min(maxX, rects[r + 2]);
			maxY = Math.min(maxY, rects[r + 3]);
		}
		int offset = geometrySize;
		float[] g = geometry;
		if (g.length < offset + 4) geometry = g = grow(g, offset, 4);
		geometrySize = offset + 4;
		g[offset] = minX;
		g[offset + 1] = minY;
		g[offset + 2] = Math.max(minX, maxX);
		g[offset + 3] = Math.max(minY, maxY);
		scissor = offset;
	}

	private void clearScissors () {
		Arrays.fill(scissorEnds, 0, activeScissors, null);
		activeScissors = 0;
		scissor = -1;
	}

	/** True when the world vertices are entirely outside the active scissor. */
	private boolean outsideScissor (int offset, int count) {
		float[] g = geometry;
		int s = scissor;
		float minX = g[s], minY = g[s + 1], maxX = g[s + 2], maxY = g[s + 3];
		boolean left = true, right = true, below = true, above = true;
		for (int v = offset, n = offset + count; v < n; v += 2) {
			float x = g[v], y = g[v + 1];
			left &= x < minX;
			right &= x > maxX;
			below &= y < minY;
			above &= y > maxY;
		}
		return left || right || below || above;
	}

	private int separatorClip () {
		int[] ints = stackInts, scopes = this.scopes.items;
		for (int level = stackIntsSize - STACK_SIZE; level >= 0; level -= STACK_SIZE) {
			int clip = ints[level + STACK_CLIP];
			if (clip == -1) {
				int scope = ints[level + STACK_SCOPE];
				if (scope != -1) clip = scopes[scope + SCOPE_CLIP];
			}
			if (clip != -1) return clip;
		}
		return -1;
	}

	private int entry (int type) {
		int i = entriesSize;
		int[] items = entries;
		if (items.length < i + ENTRY_SIZE) entries = items = grow(items, i, ENTRY_SIZE);
		items[i] = type;
		items[i + ENTRY_OBJECT] = objectsSize;
		items[i + 2] = 0;
		items[i + 3] = 0;
		items[i + 4] = 0;
		items[i + 5] = 0;
		items[i + 6] = 0;
		items[i + 7] = 0;
		items[i + 8] = 0;
		items[i + ENTRY_TINT] = -1;
		items[i + ENTRY_CLIP] = -1;
		items[i + ENTRY_SCISSOR] = -1;
		items[i + ENTRY_DRAW_ORDER] = type == CLIP_SOURCE ? -1 : drawIndex;
		entriesSize = i + ENTRY_SIZE;
		return i;
	}

	private void beginGroups () {
		Array<GroupData> groupDatas = skeleton.getData().getGroups();
		int groupCount = groupDatas.size;
		if (needsBounds.length < groupCount) {
			needsBounds = new boolean[groupCount];
			hasLayers = new boolean[groupCount];
			groupJobs = new int[groupCount];
		}
		int slotCount = skeleton.getSlots().size, keys = slotCount + groupCount;
		if (sourceStates.length < keys) {
			sources = new int[keys << 1];
			sourceCounts = new int[keys << 1];
			sourceStates = new int[keys];
		}
		boolean[] needsBounds = this.needsBounds, hasLayers = this.hasLayers;
		int[] groupJobs = this.groupJobs, sources = this.sources, sourceStates = this.sourceStates;
		GroupData[] items = groupDatas.items;
		Group[] skeletonGroups = skeleton.getGroups().items;
		anyBounds = false;
		boolean bounds = false, combined = false, special = false;
		for (int i = 0; i < groupCount; i++) {
			GroupData data = items[i];
			needsBounds[data.getIndex()] = false;
			hasLayers[data.getIndex()] = false;
			groupJobs[data.getIndex()] = -1;
			SlotData clipSlot = data.getClipSlot();
			GroupData clipGroup = data.getClipGroup();
			if (clipSlot != null || clipGroup != null) {
				int key = clipSlot != null ? clipSlot.getIndex() : slotCount + clipGroup.getIndex();
				sources[key << 1] = -1;
				sources[key << 1 | 1] = -1;
				sourceStates[key] = -1;
				bounds = true;
			}
			if (data.getCombine() && combinedGroups) {
				combined = true;
				special |= skeletonGroups[data.getIndex()].getAppliedPose().getBlendMode().isSpecial();
			}
		}
		// A layer blends with the innermost combined group around it, so that group isn't elided.
		if (combined) {
			Slot[] slots = skeleton.getSlots().items;
			for (int i = 0, n = skeleton.getSlots().size; i < n; i++) {
				Slot slot = slots[i];
				boolean layer = slot.getAppliedPose().getBlendMode().isSpecial();
				if (!layer && !special) continue;
				Attachment attachment = slot.getAppliedPose().getAttachment();
				if (attachment == null) continue;
				Array<GroupData> groups = groups(slot, attachment);
				GroupData[] list = groups.items;
				int parent = -1;
				for (int ii = 0, nn = groups.size; ii < nn; ii++) {
					GroupData data = list[ii];
					if (!data.getCombine()) continue;
					if (parent != -1 && skeletonGroups[data.getIndex()].getAppliedPose().getBlendMode().isSpecial())
						hasLayers[parent] = true;
					parent = data.getIndex();
				}
				if (layer && parent != -1) hasLayers[parent] = true;
			}
		}
		if (!bounds) return;
		int n = (groupBase + groupCount) << 2;
		float[] groupBounds = this.groupBounds.setSize(n);
		for (int i = groupBase << 2; i < n; i += 4) {
			groupBounds[i] = Float.MAX_VALUE;
			groupBounds[i + 1] = Float.MAX_VALUE;
			groupBounds[i + 2] = -Float.MAX_VALUE;
			groupBounds[i + 3] = -Float.MAX_VALUE;
		}
	}

	/** True if a transparent or hidden group hides the attachment. */
	private boolean invisible (Slot slot, Attachment attachment) {
		Array<GroupData> groups = groups(slot, attachment);
		Group[] skeletonGroups = skeleton.getGroups().items;
		GroupData[] items = groups.items;
		for (int i = 0, n = groups.size; i < n; i++) {
			GroupPose pose = skeletonGroups[items[i].getIndex()].getAppliedPose();
			if (pose.getColor().a == 0) return true;
			if (pose.getBlendMode() == BlendMode.hidden && blend(items[i], BlendMode.hidden) == BLEND_HIDDEN) return true;
		}
		return false;
	}

	/** @param offset The world vertices in the geometry, or -1 for a shape.
	 * @return False if an enclosing group was omitted. */
	private boolean syncGroups (Slot slot, Attachment attachment, int offset, int count) {
		Array<GroupData> groups = groups(slot, attachment);
		GroupData[] wanted = groups.items;
		int[] stack = stackInts;
		int size = stackIntsSize / STACK_SIZE, groupSize = groups.size;
		int keep = 0, matchable = Math.min(size, groupSize);
		while (keep < matchable && stack[keep * STACK_SIZE + STACK_GROUP] == wanted[keep].getIndex())
			keep++;
		for (int i = size; i > keep; i--)
			popGroup();
		for (int i = keep; i < groupSize; i++)
			pushGroup(wanted[i]);
		if (droppedLevel != -1) return false;

		if (offset != -1 && boundsNeeded(groups)) {
			vertexBounds(offset, count);
			addBounds(groups);
		}
		return true;
	}

	/** @param layer The shape's layer scope, or -1. */
	private void shapeBounds (Slot slot, ShapeAttachment shape, int entry, int layer) {
		Array<GroupData> groups = groups(slot, shape);
		if (!boundsNeeded(groups) || !shapeWorldBounds(slot, shape, entry)) return;
		addBounds(groups);
		if (layer != -1) layerBounds(layer);
	}

	/** Sets {@link #drawBounds} to a recorded shape's world bounds, false when empty. */
	private boolean shapeWorldBounds (Slot slot, ShapeAttachment shape, int entry) {
		int[] entries = this.entries;
		return (entries[entry + ENTRY_FLAGS] & (VECTOR_FLAG_STATIC | VECTOR_FLAG_RIGID)) != 0
			? shape.getWorldBounds(skeleton, slot, transform, drawBounds, boundsScratch)
			: shape.getWorldBounds(slot, geometry, entries[entry + ENTRY_OFFSET], transform, drawBounds);
	}

	private boolean boundsNeeded (Array<GroupData> groups) {
		if (innerBounds != -1) return true;
		if (!anyBounds) return false;
		boolean[] needsBounds = this.needsBounds;
		GroupData[] items = groups.items;
		for (int i = 0, n = groups.size; i < n; i++)
			if (needsBounds[items[i].getIndex()]) return true;
		return false;
	}

	private void addBounds (Array<GroupData> groups) {
		float[] bounds = drawBounds;
		float minX = bounds[0], minY = bounds[1], maxX = bounds[2], maxY = bounds[3];
		if (anyBounds) addGroupBounds(groups, minX, minY, maxX, maxY);
		int b = innerBounds;
		if (b == -1) return;
		float[] scopeBounds = this.scopeBounds.items;
		scopeBounds[b] = Math.min(scopeBounds[b], minX);
		scopeBounds[b + 1] = Math.min(scopeBounds[b + 1], minY);
		scopeBounds[b + 2] = Math.max(scopeBounds[b + 2], maxX);
		scopeBounds[b + 3] = Math.max(scopeBounds[b + 3], maxY);
	}

	private void addGroupBounds (Array<GroupData> groups, float minX, float minY, float maxX, float maxY) {
		boolean[] needsBounds = this.needsBounds;
		float[] groupBounds = this.groupBounds.items;
		GroupData[] items = groups.items;
		for (int i = 0, n = groups.size; i < n; i++) {
			GroupData data = items[i];
			if (!needsBounds[data.getIndex()]) continue;
			int b = (groupBase + data.getIndex()) << 2;
			groupBounds[b] = Math.min(groupBounds[b], minX);
			groupBounds[b + 1] = Math.min(groupBounds[b + 1], minY);
			groupBounds[b + 2] = Math.max(groupBounds[b + 2], maxX);
			groupBounds[b + 3] = Math.max(groupBounds[b + 3], maxY);
		}
	}

	private void closeGroups () {
		while (stackIntsSize > 0)
			popGroup();
	}

	private void pushGroup (GroupData data) {
		int level = stackIntsSize, floats = stackFloatsSize;
		int[] ints = stackInts = grow(stackInts, level, STACK_SIZE);
		float[] state = stackFloats = grow(stackFloats, floats, TINT_SIZE);
		stackIntsSize = level + STACK_SIZE;
		stackFloatsSize = floats + TINT_SIZE;

		float pmulR = 1, pmulG = 1, pmulB = 1, paddR = 0, paddG = 0, paddB = 0, palpha = 1;
		float pmarkerR = 1, pmarkerG = 1, pmarkerB = 1, pmarkerA = 1;
		int parentClip = -1, parentScope = parentScope();
		if (level > 0) {
			int p = floats - TINT_SIZE;
			pmulR = state[p + TINT_MUL];
			pmulG = state[p + TINT_MUL + 1];
			pmulB = state[p + TINT_MUL + 2];
			paddR = state[p + TINT_ADD];
			paddG = state[p + TINT_ADD + 1];
			paddB = state[p + TINT_ADD + 2];
			palpha = state[p + TINT_ALPHA];
			pmarkerR = state[p + TINT_MARKER];
			pmarkerG = state[p + TINT_MARKER + 1];
			pmarkerB = state[p + TINT_MARKER + 2];
			pmarkerA = state[p + TINT_MARKER + 3];
			parentClip = ints[level - STACK_SIZE + STACK_CLIP];
		}
		boolean ptinted = pmulR != 1 || pmulG != 1 || pmulB != 1 || paddR != 0 || paddG != 0 || paddB != 0 || palpha != 1;

		GroupPose pose = skeleton.getGroups().items[data.getIndex()].getAppliedPose();
		Color color = pose.getColor(), darkColor = tintBlack ? pose.getDarkColor() : null;
		float lr = color.r, lg = color.g, lb = color.b, la = color.a, dr = 0, dg = 0, db = 0;
		boolean hasTint = la != 1 || lr != 1 || lg != 1 || lb != 1;
		if (darkColor != null) {
			dr = darkColor.r;
			dg = darkColor.g;
			db = darkColor.b;
			hasTint |= dr != 0 || dg != 0 || db != 0;
		}

		state[floats + TINT_MARKER] = pmarkerR * lr;
		state[floats + TINT_MARKER + 1] = pmarkerG * lg;
		state[floats + TINT_MARKER + 2] = pmarkerB * lb;
		state[floats + TINT_MARKER + 3] = pmarkerA * la;
		ints[level + STACK_GROUP] = data.getIndex();
		ints[level + STACK_TINT] = -2;

		boolean dropped = droppedLevel != -1, combine = data.getCombine() && combinedGroups;
		int source = dropped ? SOURCE_NONE : clipState(data);
		if (!dropped && source == SOURCE_UNAVAILABLE) {
			droppedLevel = level;
			omitted = true;
			if (RENDER_METRICS) metrics.unsupportedGroups++;
			dropped = true;
		}

		// A combined group's blend: a simple mode, a special mode when a scope is its backdrop, else its fallback.
		int blend = BLEND_NORMAL, fallback = BLEND_NORMAL, spill = 0, additive = 0, fill = 255;
		if (!dropped && data.getCombine() && (blend = blend(data, pose.getBlendMode())) != BLEND_NORMAL) {
			if (blend < BLEND_DARKER_COLOR) {
				blend = supported(blend);
				if (blend == BLEND_ADDITIVE && (additive = amount(pose.getBlendAmount())) == 0) blend = BLEND_NORMAL;
			} else {
				boolean layer = combine && parentScope != -1 && (blendModes & 1 << blend) != 0;
				fallback = fallback(pose, !layer);
				if (layer) {
					spill = pose.getBlendSpill() ? 1 : 0;
					if (BlendMode.values[blend].hasAmount()) fill = amount(pose.getBlendAmount());
				} else {
					unsupportedSpecial(blend);
					blend = fallback;
					if (blend == BLEND_HIDDEN) { // The members aren't drawn.
						blend = BLEND_NORMAL;
						droppedLevel = level;
						dropped = true;
					} else if (blend == BLEND_ADDITIVE) //
						additive = 255;
				}
			}
		}

		int clipJob = -1;
		boolean renderable = source == SOURCE_OK;
		if (!dropped && combine
			&& (renderable || hasTint || ptinted || parentClip != -1 || blend != BLEND_NORMAL || hasLayers[data.getIndex()])) {
			if (renderable) clipJob = clipJob(data, parentClip);
			int colorOffset = geometrySize, scope = scopes.size;
			int e = entry(SCOPE);
			entries[e + ENTRY_SCOPE] = scope;

			float[] g = geometry;
			if (g.length < colorOffset + 7) geometry = g = grow(g, colorOffset, 7);
			geometrySize = colorOffset + 7;
			if (ptinted) {
				float mr = (lr - dr) * la * pmulR, mg = (lg - dg) * la * pmulG, mb = (lb - db) * la * pmulB;
				float ar = dr * la * pmulR + la * paddR, ag = dg * la * pmulG + la * paddG, ab = db * la * pmulB + la * paddB;
				g[colorOffset] = mr + ar;
				g[colorOffset + 1] = mg + ag;
				g[colorOffset + 2] = mb + ab;
				g[colorOffset + 3] = la * palpha;
				g[colorOffset + 4] = ar;
				g[colorOffset + 5] = ag;
				g[colorOffset + 6] = ab;
			} else {
				g[colorOffset] = lr * la;
				g[colorOffset + 1] = lg * la;
				g[colorOffset + 2] = lb * la;
				g[colorOffset + 3] = la;
				g[colorOffset + 4] = dr * la;
				g[colorOffset + 5] = dg * la;
				g[colorOffset + 6] = db * la;
			}
			int amount = blend >= BLEND_DARKER_COLOR ? fill : 0;
			if (additive != 0 && additive != 255) { // Partially additive composites as normal. Fully uses the blend.
				if (darkAdditive) {
					amount = additive;
					blend = BLEND_NORMAL;
				} else if (pmaColors) {
					g[colorOffset + 3] *= (255 - additive) * (1 / 255f);
					blend = BLEND_NORMAL;
				}
			}
			scopes.add(parentScope, clipJob != -1 ? clipJob : parentClip, colorOffset, drawIndex, blend, fallback, spill, amount);
			innerBounds = scopeBounds.size;
			scopeBounds.add(Float.MAX_VALUE, Float.MAX_VALUE, -Float.MAX_VALUE, -Float.MAX_VALUE);
			if (renderable) {
				needsBounds[data.getIndex()] = true;
				anyBounds = true;
			}
			ints[level + STACK_SCOPE] = scope;
			ints[level + STACK_CLIP] = -1; // Clip at composite, not within the buffer.
			ints[level + STACK_BLEND] = BLEND_NORMAL;
			ints[level + STACK_ADDITIVE] = 0;
			state[floats + TINT_MUL] = 1;
			state[floats + TINT_MUL + 1] = 1;
			state[floats + TINT_MUL + 2] = 1;
			state[floats + TINT_ADD] = 0;
			state[floats + TINT_ADD + 1] = 0;
			state[floats + TINT_ADD + 2] = 0;
			state[floats + TINT_ALPHA] = 1;
			return;
		}
		ints[level + STACK_SCOPE] = -1;
		// Without a buffer, members whose blend is normal draw with the group's.
		boolean own = blend != BLEND_NORMAL || level == 0;
		ints[level + STACK_BLEND] = own ? blend : ints[level - STACK_SIZE + STACK_BLEND];
		ints[level + STACK_ADDITIVE] = own ? additive : ints[level - STACK_SIZE + STACK_ADDITIVE];
		if (renderable && !combine) {
			clipJob = clipJob(data, parentClip);
			needsBounds[data.getIndex()] = true;
			anyBounds = true;
		}
		ints[level + STACK_CLIP] = clipJob != -1 ? clipJob : parentClip;
		if (!dropped && !combine && hasTint) {
			state[floats + TINT_MUL] = (lr - dr) * la * pmulR;
			state[floats + TINT_MUL + 1] = (lg - dg) * la * pmulG;
			state[floats + TINT_MUL + 2] = (lb - db) * la * pmulB;
			state[floats + TINT_ADD] = dr * la * pmulR + la * paddR;
			state[floats + TINT_ADD + 1] = dg * la * pmulG + la * paddG;
			state[floats + TINT_ADD + 2] = db * la * pmulB + la * paddB;
			state[floats + TINT_ALPHA] = la * palpha;
		} else {
			state[floats + TINT_MUL] = pmulR;
			state[floats + TINT_MUL + 1] = pmulG;
			state[floats + TINT_MUL + 2] = pmulB;
			state[floats + TINT_ADD] = paddR;
			state[floats + TINT_ADD + 1] = paddG;
			state[floats + TINT_ADD + 2] = paddB;
			state[floats + TINT_ALPHA] = palpha;
		}
	}

	private void popGroup () {
		int level = stackIntsSize - STACK_SIZE;
		int scope = stackInts[level + STACK_SCOPE];
		if (level == droppedLevel) droppedLevel = -1;
		stackIntsSize = level;
		stackFloatsSize -= TINT_SIZE;
		if (scope != -1) endScope(scope);
	}

	private void endScope (int scope) {
		int parent = scopes.items[scope + SCOPE_PARENT];
		if (parent == -1)
			innerBounds = -1;
		else { // The enclosing buffer covers this one.
			float[] bounds = scopeBounds.items;
			int b = innerBounds, p = parent / SCOPE_SIZE << 2;
			bounds[p] = Math.min(bounds[p], bounds[b]);
			bounds[p + 1] = Math.min(bounds[p + 1], bounds[b + 1]);
			bounds[p + 2] = Math.max(bounds[p + 2], bounds[b + 2]);
			bounds[p + 3] = Math.max(bounds[p + 3], bounds[b + 3]);
			innerBounds = p;
		}
		int e = entry(SCOPE_END);
		entries[e + ENTRY_SCOPE] = scope;
	}

	private int clipState (GroupData data) {
		SlotData clipSlot = data.getClipSlot();
		if (clipSlot != null) {
			Slot slot = skeleton.getSlots().items[clipSlot.getIndex()];
			return active(slot) ? sourceState(slot.getAppliedPose().getAttachment()) : SOURCE_NONE;
		}
		GroupData clipGroup = data.getClipGroup();
		if (clipGroup == null) return SOURCE_NONE;
		int key = skeleton.getSlots().size + clipGroup.getIndex(), state = sourceStates[key];
		if (state == -1) sourceStates[key] = state = groupState(clipGroup);
		return state;
	}

	private int sourceState (@Null Attachment attachment) {
		if (attachment instanceof RegionAttachment || attachment instanceof MeshAttachment)
			return groupClips ? SOURCE_OK : SOURCE_UNAVAILABLE;
		if (attachment instanceof ShapeAttachment) //
			return RENDER_VECTOR && vector && groupClips ? SOURCE_OK : SOURCE_UNAVAILABLE;
		return SOURCE_NONE;
	}

	/** A clip group is a source when a member has a region, mesh, or shape. */
	private int groupState (GroupData clipGroup) {
		int state = SOURCE_NONE;
		Slot[] slots = skeleton.getSlots().items;
		for (int i = 0, n = skeleton.getSlots().size; i < n; i++) {
			Slot slot = slots[i];
			if (!active(slot)) continue;
			Attachment attachment = slot.getAppliedPose().getAttachment();
			if (attachment == null || groups(slot, attachment).indexOf(clipGroup, true) == -1) continue;
			int member = sourceState(attachment);
			if (member == SOURCE_UNAVAILABLE) return SOURCE_UNAVAILABLE;
			if (member == SOURCE_OK) state = SOURCE_OK;
		}
		return state;
	}

	private int clipJob (GroupData data, int parentClip) {
		int[] items = clips.items;
		for (int job = groupJobs[data.getIndex()]; job != -1; job = previousJobs[job / CLIP_SIZE])
			if (items[job + CLIP_PARENT] == parentClip) return job;
		SlotData clipSlot = data.getClipSlot();
		boolean luminance = data.getClipLuminance();
		int key = (clipSlot != null ? clipSlot.getIndex() : skeleton.getSlots().size + data.getClipGroup().getIndex()) << 1
			| (luminance ? 1 : 0);
		int source = sources[key];
		if (source == -1) {
			sources[key] = source = entriesSize;
			if (clipSlot != null) {
				Slot slot = skeleton.getSlots().items[clipSlot.getIndex()];
				sourceEntry(slot, slot.getAppliedPose(), luminance, null, 0, 1);
			} else
				groupSource(data.getClipGroup(), luminance);
			sourceCounts[key] = (entriesSize - source) / ENTRY_SIZE;
		}
		GroupPose pose = skeleton.getGroups().items[data.getIndex()].getAppliedPose();
		float threshold = pose.getClipThreshold(), softness = pose.getClipSoftness();
		int remap = -1;
		if (threshold != 0.5f || softness != 1) {
			remap = geometrySize;
			float[] g = geometry;
			if (g.length < remap + 2) geometry = g = grow(g, remap, 2);
			geometrySize = remap + 2;
			g[remap] = threshold;
			g[remap + 1] = softness;
		}
		int job = clips.size, index = job / CLIP_SIZE;
		clips.add(key, groupBase + data.getIndex(), data.getClipInverse() ? 1 : 0, parentClip, source, sourceCounts[key],
			luminance ? 1 : 0, remap);
		int[] previousJobs = this.previousJobs = grow(this.previousJobs, index, 1);
		previousJobs[index] = groupJobs[data.getIndex()];
		groupJobs[data.getIndex()] = job;
		return job;
	}

	/** Records the clip group's members in draw order, except those with zero alpha. */
	private void groupSource (GroupData clipGroup, boolean luminance) {
		Array<Slot> drawOrder = skeleton.getDrawOrder().getAppliedPose();
		Slot[] slots = drawOrder.items;
		for (int i = 0, n = drawOrder.size; i < n; i++) {
			Slot slot = slots[i];
			if (!active(slot)) continue;
			SlotPose pose = slot.getAppliedPose();
			Attachment attachment = pose.getAttachment();
			Color color;
			if (attachment instanceof RegionAttachment region)
				color = region.getColor();
			else if (attachment instanceof MeshAttachment mesh)
				color = mesh.getColor();
			else if (attachment instanceof ShapeAttachment shape)
				color = shape.getColor();
			else
				continue;
			Array<GroupData> groups = groups(slot, attachment);
			int fold = groups.indexOf(clipGroup, true);
			if (fold == -1) continue;
			float alpha = foldAlpha(groups, fold);
			if (pose.getColor().a * color.a * alpha != 0) sourceEntry(slot, pose, luminance, groups, fold, alpha);
		}
	}

	/** Records a slot's region, mesh, or shape as a CLIP_SOURCE entry, excluding the skeleton color.
	 * @param groups Folds the tint of these groups from {@code fold} on, or null.
	 * @param groupAlpha Their {@link #foldAlpha(Array, int)}, 1 for null. */
	private void sourceEntry (Slot slot, SlotPose pose, boolean luminance, @Null Array<GroupData> groups, int fold,
		float groupAlpha) {
		Attachment attachment = pose.getAttachment();
		Color light = pose.getColor();
		if (attachment instanceof ShapeAttachment shape) {
			Color color = shape.getColor();
			if (!luminance) {
				vectorEntry(CLIP_SOURCE, slot, pose, shape, 1, 1, 1, light.a * color.a * groupAlpha, null, -1);
				return;
			}
			Color dark = tintBlack ? pose.getDarkColor() : null;
			int e = vectorEntry(CLIP_SOURCE, slot, pose, shape, light.r * color.r, light.g * color.g, light.b * color.b,
				light.a * color.a, dark, -1);
			if (dark != null) {
				float[] g = geometry;
				int d = entries[e + ENTRY_STATE] + VECTOR_STATE_DARK;
				g[d] = dark.r * color.r;
				g[d + 1] = dark.g * color.g;
				g[d + 2] = dark.b * color.b;
			}
			if (groups != null) entries[e + ENTRY_TINT] = foldTint(groups, fold);
			return;
		}
		int offset = geometrySize, count;
		Color color;
		Texture texture;
		float[] sourceUvs;
		short[] sourceIndices;
		if (attachment instanceof RegionAttachment region) {
			Sequence sequence = region.getSequence();
			int index = sequence.resolveIndex(pose);
			count = 8;
			float[] vertices = geometry;
			if (vertices.length < offset + 8) geometry = vertices = grow(vertices, offset, 8);
			geometrySize = offset + 8;
			region.computeWorldVertices(slot, sequence.getOffsets(index), vertices, offset);
			color = region.getColor();
			texture = clipSourceTexture(slot, region, sequence.getRegion(index));
			sourceUvs = sequence.getUVs(index);
			sourceIndices = RegionAttachment.QUAD_TRIANGLES;
		} else {
			var mesh = (MeshAttachment)attachment;
			count = mesh.getWorldVerticesLength();
			float[] vertices = geometry;
			if (vertices.length < offset + count) geometry = vertices = grow(vertices, offset, count);
			geometrySize = offset + count;
			mesh.computeWorldVertices(skeleton, slot, vertices, offset);
			Sequence sequence = mesh.getSequence();
			int index = sequence.resolveIndex(pose);
			color = mesh.getColor();
			texture = clipSourceTexture(slot, mesh, sequence.getRegion(index));
			sourceUvs = sequence.getUVs(index);
			sourceIndices = mesh.getTriangles();
		}
		int i = entry(CLIP_SOURCE), c = addColor();
		int[] entries = this.entries;
		entries[i + ENTRY_OFFSET] = offset;
		entries[i + ENTRY_COUNT] = count;
		entries[i + ENTRY_UVS] = addArrays(sourceUvs, sourceIndices);
		entries[i + ENTRY_COLOR] = c;
		entries[i + ENTRY_INDEX_COUNT] = sourceIndices.length;
		if (luminance) {
			float alpha = light.a * color.a * 255, multiplier = pmaColors ? alpha : 255;
			float r = color.r * multiplier, g = color.g * multiplier, b = color.b * multiplier;
			colors[c] = rgba(r * light.r, g * light.g, b * light.b, alpha);
			Color dark = tintBlack ? pose.getDarkColor() : null;
			darkColors[c] = dark == null ? 0 : rgba(r * dark.r, g * dark.g, b * dark.b, 0);
			if (groups != null) entries[i + ENTRY_TINT] = foldTint(groups, fold);
		} else {
			float alpha = light.a * color.a * groupAlpha;
			colors[c] = 0xffffff00 | pack255(alpha);
			darkColors[c] = 0;
		}
		addObjects(attachment, texture);
	}

	/** The alpha product of the groups from {@code fold} on. */
	private float foldAlpha (Array<GroupData> groups, int fold) {
		Group[] skeletonGroups = skeleton.getGroups().items;
		GroupData[] items = groups.items;
		float alpha = 1;
		for (int i = fold, n = groups.size; i < n; i++)
			alpha *= skeletonGroups[items[i].getIndex()].getAppliedPose().getColor().a;
		return alpha;
	}

	/** Appends the uncombined tint state of the groups from {@code fold} on.
	 * @return The offset, or -1 for identity. */
	private int foldTint (Array<GroupData> groups, int fold) {
		Group[] skeletonGroups = skeleton.getGroups().items;
		GroupData[] items = groups.items;
		float mulR = 1, mulG = 1, mulB = 1, addR = 0, addG = 0, addB = 0, alpha = 1;
		boolean tinted = false;
		for (int i = fold, n = groups.size; i < n; i++) { // Outer to inner, as pushGroup.
			GroupPose pose = skeletonGroups[items[i].getIndex()].getAppliedPose();
			Color color = pose.getColor(), darkColor = tintBlack ? pose.getDarkColor() : null;
			float lr = color.r, lg = color.g, lb = color.b, la = color.a, dr = 0, dg = 0, db = 0;
			if (darkColor != null) {
				dr = darkColor.r;
				dg = darkColor.g;
				db = darkColor.b;
			}
			if (la == 1 && lr == 1 && lg == 1 && lb == 1 && dr == 0 && dg == 0 && db == 0) continue;
			tinted = true;
			addR = dr * la * mulR + la * addR;
			addG = dg * la * mulG + la * addG;
			addB = db * la * mulB + la * addB;
			mulR *= (lr - dr) * la;
			mulG *= (lg - dg) * la;
			mulB *= (lb - db) * la;
			alpha *= la;
		}
		if (!tinted) return -1;
		int offset = geometrySize;
		float[] g = geometry;
		if (g.length < offset + TINT_SIZE) geometry = g = grow(g, offset, TINT_SIZE);
		geometrySize = offset + TINT_SIZE;
		g[offset + TINT_MUL] = mulR;
		g[offset + TINT_MUL + 1] = mulG;
		g[offset + TINT_MUL + 2] = mulB;
		g[offset + TINT_ADD] = addR;
		g[offset + TINT_ADD + 1] = addG;
		g[offset + TINT_ADD + 2] = addB;
		g[offset + TINT_ALPHA] = alpha;
		for (int i = offset + TINT_MARKER, n = offset + TINT_SIZE; i < n; i++)
			g[i] = 1;
		return offset;
	}

	/** The lazily interned tint state offset, or -1 for identity. */
	private int tintState () {
		int size = stackIntsSize;
		if (size == 0) return -1;
		int level = size - STACK_SIZE;
		int[] ints = stackInts;
		int offset = ints[level + STACK_TINT];
		if (offset != -2) return offset;
		float[] state = stackFloats;
		int f = stackFloatsSize - TINT_SIZE;
		offset = -1;
		if (state[f + TINT_MUL] != 1 || state[f + TINT_MUL + 1] != 1 || state[f + TINT_MUL + 2] != 1 //
			|| state[f + TINT_ADD] != 0 || state[f + TINT_ADD + 1] != 0 || state[f + TINT_ADD + 2] != 0 //
			|| state[f + TINT_ALPHA] != 1 //
			|| state[f + TINT_MARKER] != 1 || state[f + TINT_MARKER + 1] != 1 || state[f + TINT_MARKER + 2] != 1
			|| state[f + TINT_MARKER + 3] != 1) {
			offset = geometrySize;
			if (geometry.length < offset + TINT_SIZE) geometry = grow(geometry, offset, TINT_SIZE);
			System.arraycopy(state, f, geometry, offset, TINT_SIZE);
			geometrySize = offset + TINT_SIZE;
		}
		ints[level + STACK_TINT] = offset;
		return offset;
	}

	private int clipRef () {
		int size = stackIntsSize;
		return size == 0 ? -1 : stackInts[size - STACK_SIZE + STACK_CLIP];
	}

	private void vectorDraw (Slot slot, SlotPose pose, ShapeAttachment shape, boolean hasGroups) {
		Color skeletonColor = skeleton.getColor(), lightColor = pose.getColor(), color = shape.getColor();
		int blend = slotBlend(slot, null);
		if (blend == -1) return;
		int layer = -1;
		if (blend >= BLEND_DARKER_COLOR) {
			layer = beginLayer(slot.getAppliedPose(), blend, lastTint = tintState(), clipRef());
			blend = BLEND_NORMAL;
		}
		int e = vectorEntry(VECTOR, slot, pose, shape, //
			color.r * lightColor.r * skeletonColor.r, //
			color.g * lightColor.g * skeletonColor.g, //
			color.b * lightColor.b * skeletonColor.b, //
			color.a * lightColor.a * skeletonColor.a, tintBlack ? pose.getDarkColor() : null, blend);
		int[] entries = this.entries;
		entries[e + ENTRY_BLEND] = blend;
		entries[e + ENTRY_FLAGS] |= additive << VECTOR_ADDITIVE_SHIFT;
		if (layer == -1) { // Else the layer's composite has them.
			entries[e + ENTRY_TINT] = lastTint = tintState();
			entries[e + ENTRY_CLIP] = clipRef();
		}
		entries[e + ENTRY_SCISSOR] = scissor;
		if (hasGroups) shapeBounds(slot, shape, e, layer); // A layer is always in a group.
		if (layer != -1) endLayer(layer);
	}

	/** The blend mode ordinal a slot's draw records: a special mode when the draw is a layer, else a supported simple mode, or -1
	 * to not draw. */
	private int slotBlend (Slot slot, @Null Texture texture) {
		additive = 0;
		SlotPose pose = slot.getAppliedPose();
		int blend = blend(slot, texture, pose.getBlendMode());
		if (blend == BLEND_NORMAL) {
			if (stackIntsSize == 0) return BLEND_NORMAL;
			blend = stackInts[stackIntsSize - STACK_SIZE + STACK_BLEND];
			if (blend == BLEND_ADDITIVE) additive = stackInts[stackIntsSize - STACK_SIZE + STACK_ADDITIVE];
			return blend;
		}
		if (blend < BLEND_DARKER_COLOR) {
			blend = supported(blend);
			if (blend == BLEND_ADDITIVE && (additive = amount(pose.getBlendAmount())) == 0) blend = BLEND_NORMAL;
			return blend;
		}
		if (blend >= BLEND_HIDDEN) return -1;
		if (combinedGroups && (blendModes & 1 << blend) != 0 && parentScope() != -1) {
			fill = BlendMode.values[blend].hasAmount() ? amount(pose.getBlendAmount()) : 255;
			return blend;
		}
		unsupportedSpecial(blend);
		int fallback = fallback(pose, true);
		if (fallback == BLEND_HIDDEN) return -1;
		if (fallback == BLEND_ADDITIVE) additive = 255;
		return fallback;
	}

	/** Counts as omitted only when the backend is the reason. */
	private void unsupportedSpecial (int blend) {
		if (!combinedGroups || (blendModes & 1 << blend) == 0) omitted = true;
		if (RENDER_METRICS) metrics.unsupportedBlends++;
	}

	private int fallback (BlendPose pose, boolean used) {
		int fallback = pose.getBlendFallback().ordinal();
		if (fallback == BLEND_HIDDEN || (blendModes & 1 << fallback) != 0) return fallback;
		if (used) omitted = true;
		return BLEND_NORMAL;
	}

	/** The innermost open scope, or -1. */
	private int parentScope () {
		return innerBounds == -1 ? -1 : (innerBounds >> 2) * SCOPE_SIZE;
	}

	/** Begins a scope of the next draw alone. Its composite takes the tint fold and clip the draw would have had.
	 * @param tint The draw's tint state offset, or -1. */
	private int beginLayer (SlotPose pose, int blend, int tint, int clip) {
		int colorOffset = geometrySize, scope = scopes.size;
		int e = entry(SCOPE);
		entries[e + ENTRY_SCOPE] = scope;
		float[] g = geometry;
		if (g.length < colorOffset + 7) geometry = g = grow(g, colorOffset, 7);
		geometrySize = colorOffset + 7;
		if (tint == -1) {
			g[colorOffset] = 1;
			g[colorOffset + 1] = 1;
			g[colorOffset + 2] = 1;
			g[colorOffset + 3] = 1;
			g[colorOffset + 4] = 0;
			g[colorOffset + 5] = 0;
			g[colorOffset + 6] = 0;
		} else {
			float addR = g[tint + TINT_ADD], addG = g[tint + TINT_ADD + 1], addB = g[tint + TINT_ADD + 2];
			g[colorOffset] = g[tint + TINT_MUL] + addR;
			g[colorOffset + 1] = g[tint + TINT_MUL + 1] + addG;
			g[colorOffset + 2] = g[tint + TINT_MUL + 2] + addB;
			g[colorOffset + 3] = g[tint + TINT_ALPHA];
			g[colorOffset + 4] = addR;
			g[colorOffset + 5] = addG;
			g[colorOffset + 6] = addB;
		}
		int fallback = fallback(pose, false);
		scopes.add(parentScope(), clip, colorOffset, drawIndex, blend, fallback, pose.getBlendSpill() ? 1 : 0, fill);
		scopeBounds.add(Float.MAX_VALUE, Float.MAX_VALUE, -Float.MAX_VALUE, -Float.MAX_VALUE);
		return scope;
	}

	/** Sets a layer's bounds to {@link #drawBounds}, which its draw set: the group the layer blends with collects bounds. */
	private void layerBounds (int scope) {
		System.arraycopy(drawBounds, 0, scopeBounds.items, scope / SCOPE_SIZE << 2, 4);
	}

	private void endLayer (int scope) {
		int e = entry(SCOPE_END);
		entries[e + ENTRY_SCOPE] = scope;
	}

	/** @param blend The entry's blend mode, -1 to record no style blend modes. */
	private int vectorEntry (int type, Slot slot, SlotPose pose, ShapeAttachment shape, float lightR, float lightG, float lightB,
		float lightA, @Null Color darkColor, int blend) {
		BonePose bone = slot.getBone().getAppliedPose();
		int flags = 0, pointsOffset = -1, pointsCount = 0, rigidCount = 0;
		int count = shape.getWorldVerticesLength(), split = shape.getUnweightedVertexCount();
		int[] splitContours = shape.getSplitContours();
		FloatArray deform = pose.getDeform();
		if (deform.size == 0 && split >= shape.getControlLength() && splitContours == null) {
			flags |= VECTOR_FLAG_STATIC;
			if (split < count) {
				flags |= VECTOR_FLAG_ANCHORS;
				pointsCount = count - split;
				pointsOffset = geometrySize;
				float[] vertices = geometry;
				if (vertices.length < pointsOffset + pointsCount) geometry = vertices = grow(vertices, pointsOffset, pointsCount);
				geometrySize = pointsOffset + pointsCount;
				shape.computeWorldVertices(localBones(bone, shape), slot, split, pointsCount, vertices, pointsOffset);
			}
		} else {
			if (splitContours != null) flags |= VECTOR_FLAG_SPLIT;
			pointsCount = count;
			pointsOffset = geometrySize;
			float[] vertices = geometry;
			if (vertices.length < pointsOffset + pointsCount) geometry = vertices = grow(vertices, pointsOffset, pointsCount);
			geometrySize = pointsOffset + pointsCount;
			System.arraycopy(deform.size > 0 ? deform.items : shape.getVertices(), 0, vertices, pointsOffset, split);
			if (deform.size == 0 && (rigidCount = shape.getRigidStyleCount()) > 0) {
				flags |= VECTOR_FLAG_RIGID;
				computeNonRigid(bone, shape, pointsOffset, split, count);
			} else if (split < count) //
				shape.computeWorldVertices(localBones(bone, shape), slot, split, count - split, vertices, pointsOffset + split);
		}
		int blends = blend != -1 && shape.getStyleBlends() ? shape.getStyles().size : 0;
		int state = geometrySize, transform = state + VECTOR_STATE_TRANSFORM, light = state + VECTOR_STATE_LIGHT,
			dark = state + VECTOR_STATE_DARK, stateSize = VECTOR_STATE_SIZE + rigidCount * 6 + blends;
		float[] g = geometry;
		if (g.length < state + stateSize) geometry = g = grow(g, state, stateSize);
		geometrySize = state + stateSize;
		g[transform] = bone.getA();
		g[transform + 1] = bone.getB();
		g[transform + 2] = bone.getC();
		g[transform + 3] = bone.getD();
		g[transform + 4] = bone.getWorldX();
		g[transform + 5] = bone.getWorldY();
		g[light] = lightR;
		g[light + 1] = lightG;
		g[light + 2] = lightB;
		g[light + 3] = lightA;
		if (darkColor == null) {
			g[dark] = 0;
			g[dark + 1] = 0;
			g[dark + 2] = 0;
		} else {
			flags |= VECTOR_FLAG_DARK;
			Color skeletonColor = skeleton.getColor(), color = shape.getColor();
			g[dark] = darkColor.r * skeletonColor.r * color.r;
			g[dark + 1] = darkColor.g * skeletonColor.g * color.g;
			g[dark + 2] = darkColor.b * skeletonColor.b * color.b;
		}
		if (rigidCount > 0) {
			Bone[] bones = skeleton.getBones().items;
			Style[] styles = shape.getStyles().items;
			for (int i = 0, o = state + VECTOR_STATE_RIGID, end = o + rigidCount * 6; o < end; i++) {
				int index = styles[i].getBone();
				if (index < 0) continue;
				BonePose rigid = bones[index].getAppliedPose();
				g[o] = rigid.getA();
				g[o + 1] = rigid.getB();
				g[o + 2] = rigid.getC();
				g[o + 3] = rigid.getD();
				g[o + 4] = rigid.getWorldX();
				g[o + 5] = rigid.getWorldY();
				o += 6;
			}
		}
		if (blends > 0) {
			flags |= VECTOR_FLAG_BLENDS;
			Style[] styles = shape.getStyles().items;
			for (int i = 0, o = state + VECTOR_STATE_RIGID + rigidCount * 6; i < blends; i++) {
				BlendMode mode = styles[i].getBlend();
				g[o + i] = mode == null ? blend : supported(blend(slot, null, mode));
			}
		}
		flags = vectorFlags(slot, shape, type, flags, state);

		float[] block = pose.getBlock(), setup = shape.getSetupBlock();
		int blockOffset = -1, blockLength = setup.length; // The pose block may be larger.
		if (block != setup) {
			blockOffset = geometrySize;
			if (geometry.length < blockOffset + blockLength) geometry = grow(geometry, blockOffset, blockLength);
			System.arraycopy(block, 0, geometry, blockOffset, blockLength);
			geometrySize = blockOffset + blockLength;
		}

		int e = entry(type);
		int[] entries = this.entries;
		entries[e + ENTRY_OFFSET] = pointsOffset;
		entries[e + ENTRY_COUNT] = pointsCount;
		entries[e + ENTRY_STATE] = state;
		entries[e + ENTRY_FLAGS] = flags;
		entries[e + ENTRY_BLOCK] = blockOffset;
		entries[e + ENTRY_BLOCK_LENGTH] = blockLength;
		addObject(shape);
		vectorCount++;
		return e;
	}

	private void shapeEntry (ShapeAttachment shape, @Null Affine2 transform, float lightR, float lightG, float lightB,
		float lightA) {
		int flags = VECTOR_FLAG_STATIC, pointsOffset = -1, pointsCount = 0;
		if (shape.getSplitContours() != null) {
			flags = VECTOR_FLAG_SPLIT;
			pointsCount = shape.getWorldVerticesLength();
			pointsOffset = geometrySize;
			float[] vertices = geometry;
			if (vertices.length < pointsOffset + pointsCount) geometry = vertices = grow(vertices, pointsOffset, pointsCount);
			geometrySize = pointsOffset + pointsCount;
			System.arraycopy(shape.getVertices(), 0, vertices, pointsOffset, pointsCount);
		}
		int blends = shape.getStyleBlends() ? shape.getStyles().size : 0;
		int state = geometrySize, t = state + VECTOR_STATE_TRANSFORM, light = state + VECTOR_STATE_LIGHT,
			dark = state + VECTOR_STATE_DARK, stateSize = VECTOR_STATE_SIZE + blends;
		float[] g = geometry;
		if (g.length < state + stateSize) geometry = g = grow(g, state, stateSize);
		geometrySize = state + stateSize;
		if (transform == null) {
			g[t] = 1;
			g[t + 1] = 0;
			g[t + 2] = 0;
			g[t + 3] = 1;
			g[t + 4] = 0;
			g[t + 5] = 0;
		} else {
			g[t] = transform.m00;
			g[t + 1] = transform.m01;
			g[t + 2] = transform.m10;
			g[t + 3] = transform.m11;
			g[t + 4] = transform.m02;
			g[t + 5] = transform.m12;
		}
		g[light] = lightR;
		g[light + 1] = lightG;
		g[light + 2] = lightB;
		g[light + 3] = lightA;
		g[dark] = 0;
		g[dark + 1] = 0;
		g[dark + 2] = 0;
		if (blends > 0) {
			flags |= VECTOR_FLAG_BLENDS;
			Style[] styles = shape.getStyles().items;
			for (int i = 0, o = state + VECTOR_STATE_RIGID; i < blends; i++) {
				BlendMode mode = styles[i].getBlend();
				g[o + i] = mode == null ? BLEND_NORMAL : supported(mode.ordinal());
			}
		}

		int e = entry(VECTOR);
		int[] entries = this.entries;
		entries[e + ENTRY_OFFSET] = pointsOffset;
		entries[e + ENTRY_COUNT] = pointsCount;
		entries[e + ENTRY_BLEND] = BLEND_NORMAL;
		entries[e + ENTRY_STATE] = state;
		entries[e + ENTRY_FLAGS] = flags;
		entries[e + ENTRY_BLOCK] = -1;
		entries[e + ENTRY_BLOCK_LENGTH] = shape.getSetupBlock().length;
		addObject(shape);
		vectorCount++;
	}

	/** Transforms the weighted values by their bones without deform, except the controls of rigid contours. */
	private void computeNonRigid (BonePose bone, ShapeAttachment shape, int offset, int split, int count) {
		Bone[] bones = localBones(bone, shape);
		int[] contours = shape.getContours(), rigid = shape.getRigidContours(), offsets = shape.getWeightedOffsets();
		int n = contours.length, rigidCount = rigid == null ? 0 : rigid.length, controlLength = shape.getControlLength();
		for (int c = 0, r = 0;;) {
			while (r < rigidCount && rigid[r] == c) {
				r++;
				c++;
			}
			int next = r < rigidCount ? rigid[r] : n;
			int start = Math.max(c < n ? contours[c] >> 1 : controlLength, split), end = next < n ? contours[next] >> 1 : count;
			if (start < end)
				shape.computeWeightedVertices(bones, offsets[c << 1], offsets[(c << 1) + 1], end - start, geometry, offset + start);
			if (next == n) break;
			c = next;
		}
	}

	private Bone[] localBones (BonePose slotBone, ShapeAttachment shape) {
		Bone[] bones = skeleton.getBones().items, locals = localBones;
		int boneCount = skeleton.getBones().size;
		if (locals.length < boneCount) {
			int start = locals.length;
			locals = localBones = Arrays.copyOf(locals, boneCount);
			BoneData data = new BoneData(0, "local", null);
			for (int i = start; i < boneCount; i++)
				locals[i] = new Bone(data, null);
		}
		float a = slotBone.getA(), b = slotBone.getB(), c = slotBone.getC(), d = slotBone.getD(), id = 1 / (a * d - b * c);
		float la = d * id, lb = -b * id, lc = -c * id, ld = a * id, x = slotBone.getWorldX(), y = slotBone.getWorldY();
		int[] distinct = shape.getDistinctBones();
		for (int i = 0, n = distinct.length; i < n; i++) {
			int index = distinct[i];
			BonePose world = bones[index].getAppliedPose(), local = locals[index].getAppliedPose();
			float wa = world.getA(), wb = world.getB(), wc = world.getC(), wd = world.getD();
			float wx = world.getWorldX() - x, wy = world.getWorldY() - y;
			local.setA(la * wa + lb * wc);
			local.setB(la * wb + lb * wd);
			local.setC(lc * wa + ld * wc);
			local.setD(lc * wb + ld * wd);
			local.setWorldX(la * wx + lb * wy);
			local.setWorldY(lc * wx + ld * wy);
		}
		return locals;
	}

	private void rasterDraw (int offset, int count, Slot slot, Attachment attachment, Color color, Texture texture,
		float[] sourceUvs, short[] sourceIndices) {
		int blend = slotBlend(slot, texture);
		if (blend == -1) return;
		if (blend == BLEND_ADDITIVE && darkAdditive) blend = BLEND_NORMAL;
		int tint = lastTint = rasterTint(slot, texture), clip = clipRef(), layer = -1;
		if (blend >= BLEND_DARKER_COLOR) {
			layer = beginLayer(slot.getAppliedPose(), blend, tint, clip);
			layerBounds(layer);
			blend = BLEND_NORMAL;
			tint = clip = -1;
		}
		int i = entry(RASTER), colorIndex = addColor();
		int[] entries = this.entries;
		entries[i + ENTRY_OFFSET] = offset;
		entries[i + ENTRY_COUNT] = count;
		entries[i + ENTRY_BLEND] = blend;
		entries[i + ENTRY_UVS] = addArrays(sourceUvs, sourceIndices);
		entries[i + ENTRY_COLOR] = colorIndex;
		entries[i + ENTRY_INDEX_COUNT] = sourceIndices.length;
		entries[i + ENTRY_TINT] = tint;
		entries[i + ENTRY_CLIP] = clip;
		entries[i + ENTRY_SCISSOR] = scissor;

		rasterColors(slot, attachment, color, texture, colorIndex);
		if (pmaColors) darkColors[colorIndex] |= additive;
		addObjects(attachment, texture);
		if (layer != -1) endLayer(layer);
	}

	/** Sets {@link #drawBounds} to the bounds of world vertices in the geometry. */
	private void vertexBounds (int offset, int count) {
		float[] vertices = geometry;
		float minX = Float.MAX_VALUE, minY = Float.MAX_VALUE, maxX = -Float.MAX_VALUE, maxY = -Float.MAX_VALUE;
		for (int v = offset, vn = offset + count; v < vn; v += 2) {
			float x = vertices[v], y = vertices[v + 1];
			if (x < minX) minX = x;
			if (x > maxX) maxX = x;
			if (y < minY) minY = y;
			if (y > maxY) maxY = y;
		}
		Affine2 t = transform;
		if (t != null) {
			float x = (minX + maxX) * 0.5f, y = (minY + maxY) * 0.5f, w = maxX - x, h = maxY - y;
			float cx = t.m00 * x + t.m01 * y + t.m02, cy = t.m10 * x + t.m11 * y + t.m12;
			float ex = Math.abs(t.m00) * w + Math.abs(t.m01) * h, ey = Math.abs(t.m10) * w + Math.abs(t.m11) * h;
			minX = cx - ex;
			minY = cy - ey;
			maxX = cx + ex;
			maxY = cy + ey;
		}
		float[] bounds = drawBounds;
		bounds[0] = minX;
		bounds[1] = minY;
		bounds[2] = maxX;
		bounds[3] = maxY;
	}

	void rasterColors (Slot slot, Attachment attachment, Color color, Texture texture, int index) {
		Color skeletonColor = skeleton.getColor(), lightColor = slot.getAppliedPose().getColor();
		float alpha = skeletonColor.a * lightColor.a * color.a * 255;
		float multiplier = pmaColors ? alpha : 255;
		float r = color.r * skeletonColor.r * multiplier;
		float g = color.g * skeletonColor.g * multiplier;
		float b = color.b * skeletonColor.b * multiplier;
		float lr = r * lightColor.r, lg = g * lightColor.g, lb = b * lightColor.b;
		float dr = 0, dg = 0, db = 0;
		Color darkColor = tintBlack ? slot.getAppliedPose().getDarkColor() : null;
		if (darkColor != null) {
			dr = r * darkColor.r;
			dg = g * darkColor.g;
			db = b * darkColor.b;
		}
		colors[index] = rgba(lr, lg, lb, alpha);
		darkColors[index] = rgba(dr, dg, db, 0);
	}

	private int addArrays (float[] uvs, short[] indices) {
		int index = uvsSize;
		if (this.uvs.length == index) {
			this.uvs = grow(this.uvs, index, 1);
			this.indices = grow(this.indices, index, 1);
		}
		this.uvs[index] = uvs;
		this.indices[index] = indices;
		uvsSize = index + 1;
		return index;
	}

	private void addObject (Object object) {
		int index = objectsSize;
		if (objects.length == index) objects = grow(objects, index, 1);
		objects[index] = object;
		objectsSize = index + 1;
	}

	private void addObjects (@Null Object first, Object second) {
		int index = objectsSize;
		Object[] objects = this.objects;
		if (objects.length < index + 2) this.objects = objects = grow(objects, index, 2);
		objects[index] = first;
		objects[index + 1] = second;
		objectsSize = index + 2;
	}

	private int addColor () {
		int index = colorsSize;
		if (colors.length < index + 1) colors = grow(colors, index, 1);
		if (darkColors.length < index + 1) darkColors = grow(darkColors, index, 1);
		colorsSize = index + 1;
		return index;
	}

	// Inline or do not port:

	boolean active (Slot slot) {
		return slot.getBone().isActive();
	}

	/** The slot's attachment to record, or null to skip the slot. A hidden slot records only attachments that don't draw. */
	@Null
	Attachment attachment (Slot slot, SlotPose pose) {
		Attachment attachment = pose.getAttachment();
		boolean hidden = pose.getBlendMode() == BlendMode.hidden;
		if (attachment instanceof RegionAttachment region) return hidden || region.getColor().a == 0 ? null : region;
		if (attachment instanceof MeshAttachment mesh) return hidden || mesh.getColor().a == 0 ? null : mesh;
		if (attachment instanceof ShapeAttachment shape) return hidden || shape.getColor().a == 0 ? null : shape;
		return attachment;
	}

	boolean startsPolygonClip (Slot slot, ClippingAttachment attachment) {
		return true;
	}

	Texture texture (Slot slot, Attachment attachment, TextureRegion region) {
		return region.getTexture();
	}

	Texture clipSourceTexture (Slot slot, Attachment attachment, TextureRegion region) {
		return texture(slot, attachment, region);
	}

	private int supported (int blend) {
		if ((blendModes & 1 << blend) != 0) return blend;
		omitted = true;
		if (RENDER_METRICS) metrics.unsupportedBlends++;
		return BLEND_NORMAL;
	}

	/** @param texture Null for vector shapes.
	 * @param blend The slot's blend mode, or a style's. */
	int blend (Slot slot, @Null Texture texture, BlendMode blend) {
		return blend.ordinal();
	}

	/** @param blend The group's blend mode. Hidden doesn't draw the group's members unless another ordinal is returned. */
	int blend (GroupData group, BlendMode blend) {
		return blend.ordinal();
	}

	/** The tint state offset for a raster draw, or -1 to bypass the uncombined group fold. */
	int rasterTint (Slot slot, Texture texture) {
		return tintState();
	}

	/** Adjusts flags once per recorded shape, whose {@link #geometry} state is at {@code state}.
	 * @param type {@link #VECTOR} or {@link #CLIP_SOURCE}. */
	int vectorFlags (Slot slot, ShapeAttachment shape, int type, int flags, int state) {
		return flags;
	}

	static private int amount (float value) {
		return value <= 0 ? 0 : value >= 1 ? 255 : (int)(value * 255 + 0.5f);
	}

	static private Array<GroupData> groups (Slot slot, Attachment attachment) {
		Array<GroupData> groups = attachment.getGroups();
		return groups != null ? groups : slot.getData().getGroups();
	}

	static private void transform (Affine2 t, float[] g, int o) {
		float ta = t.m00, tb = t.m01, tc = t.m10, td = t.m11;
		float a = g[o], b = g[o + 1], c = g[o + 2], d = g[o + 3], x = g[o + 4], y = g[o + 5];
		g[o] = ta * a + tb * c;
		g[o + 1] = ta * b + tb * d;
		g[o + 2] = tc * a + td * c;
		g[o + 3] = tc * b + td * d;
		g[o + 4] = ta * x + tb * y + t.m02;
		g[o + 5] = tc * x + td * y + t.m12;
	}

	static private void transformPoints (Affine2 t, float[] g, int o, int count) {
		float a = t.m00, b = t.m01, c = t.m10, d = t.m11, tx = t.m02, ty = t.m12;
		for (int n = o + count; o < n; o += 2) {
			float x = g[o], y = g[o + 1];
			g[o] = a * x + b * y + tx;
			g[o + 1] = c * x + d * y + ty;
		}
	}
}
