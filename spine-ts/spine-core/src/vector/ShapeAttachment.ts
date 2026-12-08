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

import type { Affine2 } from "../Affine2.js";
import type { Attachment } from "../attachments/Attachment.js";
import { VertexAttachment } from "../attachments/VertexAttachment.js";
import type { Skeleton } from "../Skeleton.js";
import { Slot } from "../Slot.js";
import type { SlotPose } from "../SlotPose.js";
import { Color, type NumberArrayLike, Utils } from "../Utils.js";
import type { Feather } from "./Feather.js";
import type { Paint } from "./Paint.js";
import { Stroke } from "./Stroke.js";
import { Style } from "./Style.js";

/** An attachment with contours of quadratic Bezier segments, rendered with fill and stroke styles.
 *
 * Rendering and timelines read the {@link getSetupBlock | block}, not the style objects. After changing a shape:
 * - Keyable values: set them with the {@link Style} and {@link Stroke} setters, which update the setup block. Setters on
 *   {@link Stroke.dash}, {@link Stroke.trim}, {@link Stroke.taper}, {@link Feather}, and {@link Paint} only change the object,
 *   written to the block by the next {@link updateStyleBlock}.
 * - Style structure (styles, paints, feathers, dashes, trims, tapers, stop counts, dash pattern lengths): call
 *   {@link updateStyleBlock}, then {@link SlotPose.setupPoseBlock} for slots showing the shape. Style timelines keep the offsets
 *   they were created with, and linked shapes must mirror the new structure.
 * - Vertices or topology: call {@link modified}, then on each linked shape of a source shape.
 * - A single slot's values: {@link SlotPose.setBlockValue}. */
export class ShapeAttachment extends VertexAttachment {
	private static nextVersion = 0;
	private static readonly emptyi: number[] = [];

	/** The color the attachment is tinted, to be combined with {@link SlotPose.color}. */
	readonly color = new Color(1, 1, 1, 1);

	/** Ordered fill and stroke styles. Call {@link updateStyleBlock} after changing. */
	readonly styles: Style[];

	private contours: number[] = ShapeAttachment.emptyi;

	/** The number of {@link vertices} entries that are control points. Anchor points follow them. */
	controlLength = 0;

	/** Contours of cubics, converted to quadratics each frame: ascending, unique indices into {@link getContours}, or null. */
	splitContours: number[] | null = null;

	private version = ShapeAttachment.nextVersion++;

	/** The setup values of the styles' keyable properties, see {@link getSetupBlock}. */
	styleBlock: NumberArrayLike = Utils.newFloatArray(0);

	private sourceShape: ShapeAttachment | null = null;
	styleContours = false;
	strokes = false;
	private styleBlends = false;
	private rigidStyles = 0;

	/** Contours only rigid styles paint: ascending, unique indices into {@link getContours}, or null. Their controls are weighted 1
	 * to the bone of the rigid styles painting them, with one influence. */
	rigidContours: number[] | null = null;

	/** Nonessential cubic contours, or null. One entry per contour: first vertex index `<< 1`, with bit 0 set when closed. */
	cubicContours: number[] | null = null;

	/** Nonessential cubic contour bones for weighted vertices, or null when unavailable or no cubic vertices are weighted. See
	 * {@link getBones}. */
	cubicBones: number[] | null = null;

	/** Nonessential pinned fractional quadratic count per outgoing cubic knot, or null. A split n is ceil(n) quadratics over the
	 * cubic's t, placed so the last grows from zero length as n passes an integer. */
	splits: NumberArrayLike | null = null;

	/** Nonessential cubic contour vertices, or null. See {@link vertices}. */
	cubicVertices: NumberArrayLike | null = null;

	/** Nonessential number of weighted vertex values at the end of {@link cubicVertices} (2 per vertex). */
	cubicWeightedVertexCount = 0;

	private derivedVersion = -1;
	private readonly controlBounds = Utils.newFloatArray(4);
	private contourBounds: NumberArrayLike = Utils.newFloatArray(0);
	private weightedOffsets: number[] = ShapeAttachment.emptyi;
	private distinctBones: number[] = ShapeAttachment.emptyi;

	constructor (name: string, styles?: Style[]) {
		super(name);
		this.styles = styles == null ? [] : [...styles];
	}

	/** Returns a copy of this attachment. */
	copy (): Attachment {
		const copy = new ShapeAttachment(this.name, ShapeAttachment.copyStyles(this.styles));
		this.copyTo(copy);
		copy.color.setFromColor(this.color);
		if (this.rigidContours != null) copy.rigidContours = this.rigidContours.slice();

		copy.sourceShape = this.sourceShape;
		if (this.sourceShape == null) {
			copy.contours = this.contours.slice();
			if (this.splitContours != null) copy.splitContours = this.splitContours.slice();
		} else {
			copy.contours = this.contours;
			copy.splitContours = this.splitContours;
			copy.setBones(this.getBones());
			copy.vertices = this.vertices;
		}
		copy.controlLength = this.controlLength;
		copy.cubicContours = this.cubicContours;
		copy.splits = this.splits;
		copy.cubicBones = this.cubicBones;
		copy.cubicVertices = this.cubicVertices;
		copy.cubicWeightedVertexCount = this.cubicWeightedVertexCount;
		copy.updateStyleBlock();
		copy.modified();
		return copy;
	}

	/** Call after changing the style structure (see {@link ShapeAttachment}) to rebuild the setup block from the styles. Slots
	 * showing the shape keep the previous block until {@link SlotPose.setupPoseBlock}. */
	updateStyleBlock () {
		const styles = this.styles;
		let size = 0;
		for (let i = 0, n = styles.length; i < n; i++) {
			styles[i].attachment = this;
			size = styles[i].layout(size);
		}
		if (this.styleBlock.length !== size) this.styleBlock = Utils.newFloatArray(size);
		for (let i = 0, n = styles.length; i < n; i++)
			styles[i].write(this.styleBlock);
		this.updateStyleFlags();
		this.updateAllStyleBounds();
	}

	/** Updates what the shape derives from a style after the style's contours or bone changed. */
	updateStyle (style: Style) {
		this.updateStyleFlags();
		this.updateStyleBounds(style);
	}

	/** Updates the flags the shape derives from all its styles. */
	updateStyleFlags () {
		const styles = this.styles;
		let lists = false, stroked = false, blends = false;
		let rigid = 0;
		for (let i = 0, n = styles.length; i < n; i++) {
			const style = styles[i];
			if (style.getContours() != null) lists = true;
			if (style.getBone() >= 0) rigid++;
			if (style instanceof Stroke) stroked = true;
			if (style.getBlend() != null) blends = true;
		}
		this.styleContours = lists;
		this.strokes = stroked;
		this.styleBlends = blends;
		this.rigidStyles = rigid;
	}

	/** Call after changing the vertices or topology to derive the geometry caches and style bounds, then call it on each linked
	 * shape. Geometry getters throw until then. */
	modified () {
		if (this.sourceShape == null) {
			this.version = ShapeAttachment.nextVersion++; // Unique across attachments: caches key by identity and version.
			const vertices = this.vertices;
			if (this.unweightedVertexCount >= this.controlLength) {
				ShapeAttachment.aabb(vertices, 0, this.controlLength, this.controlBounds);
				const size = this.contours.length << 2;
				if (this.contourBounds.length !== size) this.contourBounds = Utils.newFloatArray(size);
				ShapeAttachment.computeContourBounds(vertices, 0, this.contours, this.controlLength, null, this.contourBounds);
			}
			if (this.getBones() != null) {
				this.deriveWeightedOffsets();
				this.deriveDistinctBones();
			}
			this.derivedVersion = this.version;
		} else
			this.derivedVersion = this.sourceShape.version;
		this.updateAllStyleBounds();
	}

	private updateAllStyleBounds () {
		const styles = this.styles;
		for (let i = 0, n = styles.length; i < n; i++)
			this.updateStyleBounds(styles[i]);
	}

	/** Updates the style's bounds from the derived geometry. */
	updateStyleBounds (style: Style) {
		const geometry = this.sourceShape != null ? this.sourceShape : this;
		if (geometry.derivedVersion !== geometry.version) return;
		const list = style.getContours();
		if (this.unweightedVertexCount >= this.controlLength) {
			if (list != null) ShapeAttachment.contourUnion(geometry.contourBounds, list, list.length, style.bounds, 0);
		} else if (style.getBone() >= 0)
			geometry.rigidBounds(list, style.bounds);
	}

	private rigidBounds (list: number[] | null, bounds: NumberArrayLike) {
		const vertices = this.vertices, contours = this.contours, offsets = this.weightedOffsets;
		const contourCount = contours.length, controlLength = this.controlLength;
		let minX = Number.MAX_VALUE, minY = Number.MAX_VALUE, maxX = -Number.MAX_VALUE, maxY = -Number.MAX_VALUE;
		for (let ci = 0, cn = list == null ? contourCount : list.length; ci < cn; ci++) {
			const contour = list == null ? ci : list[ci];
			for (let i = contours[contour] >> 1, v = offsets[(contour << 1) + 1],
				n = contour + 1 < contourCount ? contours[contour + 1] >> 1 : controlLength; i < n; i += 2, v += 3) {
				const x = vertices[v], y = vertices[v + 1];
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

	/** The geometry version, unique across attachments, changed by {@link modified}. A linked shape has its source's version. */
	getVersion (): number {
		return this.sourceShape == null ? this.version : this.sourceShape.getVersion();
	}

	/** The source shape if this is a linked shape, else null. A linked shape shares {@link getContours}, {@link getBones}, and
	 * {@link vertices} with the source shape. Its {@link styles} mirror the source's structure, but are separate instances with
	 * their own values. */
	getSourceShape (): ShapeAttachment | null {
		return this.sourceShape;
	}

	/** Sets the source shape, sharing its geometry. Call {@link modified} after. */
	setSourceShape (sourceShape: ShapeAttachment | null) {
		this.sourceShape = sourceShape;
		if (sourceShape != null) {
			this.setBones(sourceShape.getBones());
			this.vertices = sourceShape.vertices;
			this.worldVerticesLength = sourceShape.worldVerticesLength;
			this.weightedVertexCount = sourceShape.weightedVertexCount;
			this.contours = sourceShape.contours;
			this.controlLength = sourceShape.controlLength;
			this.splitContours = sourceShape.splitContours;
			this.cubicContours = sourceShape.cubicContours;
			this.splits = sourceShape.splits;
			this.cubicBones = sourceShape.cubicBones;
			this.cubicVertices = sourceShape.cubicVertices;
			this.cubicWeightedVertexCount = sourceShape.cubicWeightedVertexCount;
		}
	}

	/** Returns a new shape with copies of this shape's styles and the {@link getSourceShape} set to this shape's source shape, if
	 * any, else to this shape. */
	newLinkedShape (): ShapeAttachment {
		const shape = new ShapeAttachment(this.name, ShapeAttachment.copyStyles(this.styles));
		shape.timelineAttachment = this.timelineAttachment;
		shape.color.setFromColor(this.color);
		if (this.groups != null) shape.groups = [...this.groups];
		if (this.rigidContours != null) shape.rigidContours = this.rigidContours.slice();
		shape.setSourceShape(this.sourceShape != null ? this.sourceShape : this);
		shape.updateStyleBlock();
		shape.modified();
		return shape;
	}

	/** The first style with the specified name, or null. */
	findStyle (name: string): Style | null {
		if (name == null) throw new Error("name cannot be null.");
		const styles = this.styles;
		for (let i = 0, n = styles.length; i < n; i++)
			if (styles[i].name === name) return styles[i];
		return null;
	}

	/** Contours as quadratic Beziers, the {@link splitContours} as cubic Beziers. One entry per contour: its first vertex's offset
	 * in the world vertices `<< 1`, with bit 0 set when closed. Each contour is its first point, then control, end per quadratic
	 * or control, control, end per cubic. A closed contour ends at its first point. */
	getContours (): number[] {
		return this.contours;
	}

	setContours (contours: number[]) {
		if (contours == null) throw new Error("contours cannot be null.");
		this.contours = contours;
	}

	/** The setup values of the styles' keyable properties. */
	override getSetupBlock (): NumberArrayLike {
		return this.styleBlock;
	}

	/** True if every contour of the list (every contour for null) is closed, and the list isn't empty. */
	closed (list: number[] | null): boolean {
		const contours = this.contours;
		if (list == null) {
			for (const contour of contours)
				if ((contour & 1) === 0) return false;
			return contours.length > 0;
		}
		for (const c of list)
			if ((contours[c] & 1) === 0) return false;
		return list.length > 0;
	}

	/** minX,minY,maxX,maxY, excluding anchors. Valid only when control points are unweighted. */
	getControlBounds (): NumberArrayLike {
		return this.derived().controlBounds;
	}

	/** minX,minY,maxX,maxY per contour. Valid only when control points are unweighted. */
	getContourBounds (): NumberArrayLike {
		return this.derived().contourBounds;
	}

	/** The number of styles with a bone ({@link Style.getBone} >= 0). */
	getRigidStyleCount (): number {
		return this.rigidStyles;
	}

	/** True if a style has a {@link Style.getBlend | blend mode}. */
	getStyleBlends (): boolean {
		return this.styleBlends;
	}

	/** For each contour, then for the anchors at {@link controlLength}: the {@link getBones} and {@link vertices} offsets of its
	 * first weighted vertex, 2 ints each, for {@link VertexAttachment.computeWeightedVertices}. Derived by {@link modified}.
	 * Requires weighted controls. */
	getWeightedOffsets (): number[] {
		return this.derived().weightedOffsets;
	}

	private deriveWeightedOffsets () {
		// biome-ignore lint/style/noNonNullAssertion: called only with weighted vertices
		const contours = this.contours, bones = this.getBones()!;
		let offsets = this.weightedOffsets;
		const n = contours.length, split = this.unweightedVertexCount, size = (n + 1) << 1;
		if (offsets.length !== size) this.weightedOffsets = offsets = new Array<number>(size).fill(0);
		for (let c = 0, i = split, v = 0, b = split; c <= n; c++) {
			for (const start = c < n ? contours[c] >> 1 : this.controlLength; i < start; i += 2) {
				const influences = bones[v];
				v += influences + 1;
				b += influences * 3;
			}
			offsets[c << 1] = v;
			offsets[(c << 1) + 1] = b;
		}
	}

	/** The {@link Skeleton.bones} indices in {@link getBones}, each once, ascending. Derived by {@link modified}. Requires
	 * weighted vertices. */
	getDistinctBones (): number[] {
		return this.derived().distinctBones;
	}

	private deriveDistinctBones () {
		// biome-ignore lint/style/noNonNullAssertion: called only with weighted vertices
		const bones = this.getBones()!;
		const n = bones.length;
		let max = -1, count = 0;
		for (let i = 0; i < n; i += bones[i] + 1)
			for (let b = i + 1, end = b + bones[i]; b < end; b++)
				max = Math.max(max, bones[b]);
		const used = new Array<boolean>(max + 1).fill(false);
		for (let i = 0; i < n; i += bones[i] + 1) {
			for (let b = i + 1, end = b + bones[i]; b < end; b++) {
				if (!used[bones[b]]) {
					used[bones[b]] = true;
					count++;
				}
			}
		}
		const distinct = this.distinctBones = new Array<number>(count);
		for (let b = 0, i = 0; i < count; b++)
			if (used[b]) distinct[i++] = b;
	}

	/** The style's bounds, see {@link Style.bounds}. Requires derived geometry. */
	getStyleBounds (style: Style): NumberArrayLike {
		this.derived();
		return style.bounds;
	}

	private derived (): ShapeAttachment {
		const geometry = this.sourceShape != null ? this.sourceShape : this;
		const version = geometry.version;
		if (this.derivedVersion !== version || geometry.derivedVersion !== version)
			throw new Error(`modified() must be called after changing the shape's geometry: ${this.name}`);
		return geometry;
	}

	/** Stroke and feather padded world AABB: minX,minY,maxX,maxY. The shape must be the slot's applied attachment.
	 * @param scratch Holds the world vertices of weighted shapes.
	 * @return False when the shape has no control points or visible styles. */
	getWorldBounds (skeleton: Skeleton, slot: Slot, bounds: NumberArrayLike, scratch: number[]): boolean;

	/** Like the overload without a transform, as rendered with a transform after world space: world space strokes and feathers
	 * keep their size.
	 * @param transform May be null. */
	getWorldBounds (skeleton: Skeleton, slot: Slot, transform: Affine2 | null, bounds: NumberArrayLike, scratch: number[]): boolean;

	/** Like the overloads with a skeleton, but from the slot's computed local points instead of computing them again.
	 * @param points The controls then anchors, in the slot bone's space, from `offset`.
	 * @param transform See the overload with a skeleton and a transform. */
	getWorldBounds (slot: Slot, points: NumberArrayLike, offset: number, transform: Affine2 | null, bounds: NumberArrayLike): boolean;

	// biome-ignore lint/suspicious/noExplicitAny: dispatches the three signatures
	getWorldBounds (a: Skeleton | Slot, b: any, c: any, d: any, e?: any): boolean {
		if (a instanceof Slot) return this.worldBoundsFromPoints(a, b, c, d, e);
		if (e === undefined) return this.worldBounds(a, b, null, c, d);
		return this.worldBounds(a, b, c, d, e);
	}

	private worldBounds (skeleton: Skeleton, slot: Slot, transform: Affine2 | null, bounds: NumberArrayLike, scratch: number[]): boolean {
		const worldCount = this.visibleLength(slot);
		if (worldCount === -1) return false;
		const deform = slot.appliedPose.deform;
		const unweighted = this.unweightedVertexCount;
		if (unweighted >= this.controlLength) {
			let hull: NumberArrayLike;
			if (deform.length > 0) {
				ShapeAttachment.aabb(deform, 0, this.controlLength, bounds); // Scratch, overwritten below.
				hull = bounds;
			} else
				hull = this.getControlBounds();
			const hminX = hull[0], hminY = hull[1], hmaxX = hull[2], hmaxY = hull[3];
			if (hminX > hmaxX) return false; // NaN.
			const bone = slot.bone.appliedPose;
			const a = bone.a, b = bone.b, c = bone.c, d = bone.d;
			const worldX = bone.worldX, worldY = bone.worldY;
			const ax = a * hminX, bx = a * hmaxX, ay = b * hminY, by = b * hmaxY;
			const cx = c * hminX, dx = c * hmaxX, cy = d * hminY, dy = d * hmaxY;
			return this.pad(skeleton, slot, null, deform.length > 0 ? deform : this.vertices, 0, unweighted,
				Math.min(ax, bx) + Math.min(ay, by) + worldX, Math.min(cx, dx) + Math.min(cy, dy) + worldY,
				Math.max(ax, bx) + Math.max(ay, by) + worldX, Math.max(cx, dx) + Math.max(cy, dy) + worldY, transform, bounds,
				scratch);
		}
		const points = Utils.setArraySize(scratch, worldCount, 0);
		this.computeWorldVertices(skeleton, slot, 0, worldCount, points, 0);
		ShapeAttachment.aabb(points, 0, this.controlLength, bounds);
		if (bounds[0] > bounds[2]) return false; // NaN.
		return this.pad(skeleton, slot, points, null, 0, 0, bounds[0], bounds[1], bounds[2], bounds[3], transform, bounds, null);
	}

	private worldBoundsFromPoints (slot: Slot, points: NumberArrayLike, offset: number, transform: Affine2 | null,
		bounds: NumberArrayLike): boolean {
		if (this.visibleLength(slot) === -1) return false;
		const bone = slot.bone.appliedPose;
		const a = bone.a, b = bone.b, c = bone.c, d = bone.d;
		const worldX = bone.worldX, worldY = bone.worldY;
		let minX = Number.MAX_VALUE, minY = Number.MAX_VALUE, maxX = -Number.MAX_VALUE, maxY = -Number.MAX_VALUE;
		for (let i = offset, n = offset + this.controlLength; i < n; i += 2) {
			const lx = points[i], ly = points[i + 1], x = a * lx + b * ly + worldX, y = c * lx + d * ly + worldY;
			if (x < minX) minX = x;
			if (x > maxX) maxX = x;
			if (y < minY) minY = y;
			if (y > maxY) maxY = y;
		}
		if (minX > maxX) return false; // NaN.
		return this.pad(null, slot, null, points, offset, this.worldVerticesLength, minX, minY, maxX, maxY, transform, bounds, null);
	}

	private visibleLength (slot: Slot): number {
		const styles = this.styles;
		if (this.controlLength === 0 || styles.length === 0) return -1;
		// biome-ignore lint/style/noNonNullAssertion: the slot's applied attachment is this shape, which has a block
		const block = slot.appliedPose.block!;
		let length = -1;
		for (let i = 0, n = styles.length; i < n; i++) {
			const style = styles[i];
			if (block[style.blockIndex + Style.VISIBLE] === 0) continue;
			if (length === -1) length = this.controlLength;
			const feather = style.feather;
			if (feather != null && !feather.inner) length = Math.max(length, feather.anchor + 4);
		}
		return length;
	}

	/** Pads by the styles' reach: local parts before the transform, world space stroke widths and feather strengths after it. */
	private pad (skeleton: Skeleton | null, slot: Slot, world: NumberArrayLike | null, local: NumberArrayLike | null, localOffset: number,
		localLength: number, minX: number, minY: number, maxX: number, maxY: number, transform: Affine2 | null, bounds: NumberArrayLike,
		scratch: number[] | null): boolean {
		// biome-ignore lint/style/noNonNullAssertion: the slot's applied attachment is this shape, which has a block
		const block = slot.appliedPose.block!;
		const bone = slot.bone.appliedPose;
		const a = bone.a, b = bone.b, c = bone.c, d = bone.d;
		const extentX = Math.sqrt(a * a + b * b), extentY = Math.sqrt(c * c + d * d);
		let padX = 0, padY = 0, preX = 0, preY = 0, post = 0;
		const styles = this.styles;
		for (let i = 0, n = styles.length; i < n; i++) {
			const style = styles[i];
			if (block[style.blockIndex + Style.VISIBLE] === 0) continue;
			const stroke = style instanceof Stroke ? style : null;
			const isLocal = style.local;
			let fpadX = 0, fpadY = 0;
			const feather = style.feather;
			if (feather != null && !feather.inner) {
				let ox: number, oy: number;
				const p = feather.anchor;
				if (world != null) {
					ox = world[p + 2] - world[p];
					oy = world[p + 3] - world[p + 1];
				} else if (p + 4 <= localLength) {
					const q = localOffset + p;
					// biome-ignore lint/style/noNonNullAssertion: local is set when world isn't
					const lx = local![q + 2] - local![q], ly = local![q + 3] - local![q + 1];
					ox = a * lx + b * ly;
					oy = c * lx + d * ly;
				} else {
					// biome-ignore lint/style/noNonNullAssertion: set by the callers that can reach here
					const anchors = Utils.setArraySize(scratch!, 4, 0);
					// biome-ignore lint/style/noNonNullAssertion: set by the callers that can reach here
					this.computeWorldVertices(skeleton!, slot, p, 4, anchors, 0);
					ox = anchors[2] - anchors[0];
					oy = anchors[3] - anchors[1];
				}
				const strength = Math.max(block[style.blockFeather], 0);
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
				const reach = Stroke.reach(block[style.blockIndex + Stroke.WIDTH], stroke.join, block[style.blockIndex + Stroke.MITER_LIMIT]);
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
		const x = (minX + maxX) * 0.5, y = (minY + maxY) * 0.5, w = maxX - x + preX, h = maxY - y + preY;
		const ta = transform.m00, tb = transform.m01, tc = transform.m10, td = transform.m11;
		const cx = ta * x + tb * y + transform.m02, cy = tc * x + td * y + transform.m12;
		const ex = Math.abs(ta) * w + Math.abs(tb) * h + post, ey = Math.abs(tc) * w + Math.abs(td) * h + post;
		bounds[0] = cx - ex;
		bounds[1] = cy - ey;
		bounds[2] = cx + ex;
		bounds[3] = cy + ey;
		return true;
	}

	private static copyStyles (styles: Style[]): Style[] {
		const copies: Style[] = [];
		for (let i = 0, n = styles.length; i < n; i++)
			copies.push(styles[i].copy());
		return copies;
	}

	/** Writes the points' bounds as minX, minY, maxX, maxY. minX > maxX when count is 0. */
	static aabb (points: NumberArrayLike, offset: number, count: number, output: NumberArrayLike) {
		let minX = Number.MAX_VALUE, minY = Number.MAX_VALUE, maxX = -Number.MAX_VALUE, maxY = -Number.MAX_VALUE;
		for (let i = offset, n = offset + count; i < n; i += 2) {
			const x = points[i], y = points[i + 1];
			if (x < minX) minX = x;
			if (x > maxX) maxX = x;
			if (y < minY) minY = y;
			if (y > maxY) maxY = y;
		}
		output[0] = minX;
		output[1] = minY;
		output[2] = maxX;
		output[3] = maxY;
	}

	static computeContourBounds (points: NumberArrayLike, offset: number, contours: number[], controlLength: number,
		list: number[] | null, bounds: NumberArrayLike) {
		for (let ci = 0, cn = list == null ? contours.length : list.length; ci < cn; ci++)
			ShapeAttachment.contourBounds(points, offset, contours, controlLength, list == null ? ci : list[ci], bounds);
	}

	static contourBounds (points: NumberArrayLike, offset: number, contours: number[], controlLength: number, c: number,
		bounds: NumberArrayLike) {
		const n = contours.length, b = c << 2;
		let minX = Number.MAX_VALUE, minY = Number.MAX_VALUE, maxX = -Number.MAX_VALUE, maxY = -Number.MAX_VALUE;
		for (let i = offset + (contours[c] >> 1), end = offset + (c + 1 < n ? contours[c + 1] >> 1 : controlLength); i < end; i += 2) {
			const x = points[i], y = points[i + 1];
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

	static contourUnion (bounds: NumberArrayLike, list: number[] | null, count: number, output: NumberArrayLike, o: number) {
		let minX = Number.MAX_VALUE, minY = Number.MAX_VALUE, maxX = -Number.MAX_VALUE, maxY = -Number.MAX_VALUE;
		for (let i = 0; i < count; i++) {
			const b = (list == null ? i : list[i]) << 2;
			let v = bounds[b];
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
