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

import { FloatArray, IntArray } from "../Arrays.js";
import type { Affine2 } from "../Affine2.js";
import type { Attachment } from "../attachments/Attachment.js";
import { ClippingAttachment } from "../attachments/ClippingAttachment.js";
import { MeshAttachment } from "../attachments/MeshAttachment.js";
import { RegionAttachment } from "../attachments/RegionAttachment.js";
import { ScissorAttachment } from "../attachments/ScissorAttachment.js";
import { BlendMode } from "../BlendMode.js";
import type { BlendPose } from "../BlendPose.js";
import { Bone } from "../Bone.js";
import { BoneData } from "../BoneData.js";
import type { BonePose } from "../BonePose.js";
import type { GroupData } from "../GroupData.js";
import type { Skeleton } from "../Skeleton.js";
import type { Slot } from "../Slot.js";
import type { SlotData } from "../SlotData.js";
import type { SlotPose } from "../SlotPose.js";
import type { Texture, TextureRegion } from "../Texture.js";
import { type Color, MathUtils, type NumberArrayLike, Utils } from "../Utils.js";
import { ShapeAttachment } from "../vector/ShapeAttachment.js";
import type { Style } from "../vector/Style.js";
import { Metrics } from "./Metrics.js";
import { RenderSettings } from "./RenderSettings.js";

const STACK_GROUP = 0, STACK_SCOPE = 1, STACK_CLIP = 2, STACK_TINT = 3, STACK_BLEND = 4, STACK_ADDITIVE = 5, STACK_SIZE = 6;
const SOURCE_NONE = 0, SOURCE_OK = 1, SOURCE_UNAVAILABLE = 2;
const FLOAT_MAX = MathUtils.floatMax;

/** Camera independent rendering snapshot of units in draw order: entries, resolved pose geometry, scopes, tint folds, and clip
 * jobs. Each record call appends a unit, a skeleton or a shape. Valid until the next {@link begin}. Recording only
 * reads the skeletons and attachments, so snapshots can record on other threads, one per thread, while the skeletons aren't
 * modified. Public members are what the shape compilers read of shape entries, and {@link entriesSize} for hosts walking the
 * entries. */
export class RenderSnapshot {
	/** Entry types, the {@link ENTRY_TYPE} field. */
	static readonly RASTER = 0; static readonly VECTOR = 1; static readonly POLYGON_CLIP = 2; static readonly POLYGON_CLIP_END = 3;
	static readonly SEPARATOR = 4; static readonly SCOPE = 5; static readonly SCOPE_END = 6; static readonly CLIP_SOURCE = 7;

	/** Entry fields of every type. The object is an index in {@link objects}: the attachment (a raster texture follows it), or
	 * the SEPARATOR slot (null for {@link endRun}) followed by its skeleton (null after a shape or before any unit). The draw
	 * order is the index in its skeleton's applied draw order of the slot being recorded, -1 for CLIP_SOURCE entries and entries
	 * of no slot. */
	static readonly ENTRY_TYPE = 0; static readonly ENTRY_OBJECT = 1; static readonly ENTRY_DRAW_ORDER = 12;
	static readonly ENTRY_SIZE = 13;

	/** RASTER, VECTOR, and POLYGON_CLIP entry fields: position, point, or polygon offset and count in {@link geometry} (-1 for a
	 * VECTOR_FLAG_STATIC entry without VECTOR_FLAG_ANCHORS: its points are the attachment vertices), blend mode ordinal, tint
	 * state offset (-1 identity), clip job (-1 none). */
	static readonly ENTRY_OFFSET = 2; static readonly ENTRY_COUNT = 3; static readonly ENTRY_BLEND = 4; static readonly ENTRY_TINT = 9;
	static readonly ENTRY_CLIP = 10;

	/** RASTER entry fields: index in {@link uvs} and {@link indices}, index in {@link colors}, then the triangle index
	 * count. */
	static readonly ENTRY_UVS = 5; static readonly ENTRY_COLOR = 6; static readonly ENTRY_INDEX_COUNT = 8;

	/** VECTOR entry fields: state offset, flags, style block offset (-1 setup block) and length. */
	static readonly ENTRY_STATE = 5; static readonly ENTRY_FLAGS = 6; static readonly ENTRY_BLOCK = 7;
	static readonly ENTRY_BLOCK_LENGTH = 8;

	/** SEPARATOR entry fields: the active POLYGON_CLIP entry offset and id among the recorded skeletons, -1 when none.
	 * {@link ENTRY_CLIP} is the effective group clip job, captured before groups close. {@link ENTRY_TINT} is the tint state of
	 * the skeleton's last draw before it, -1 when none or for {@link endRun}. SCOPE and SCOPE_END entry field: the scope record
	 * offset. */
	static readonly ENTRY_POLYGON_CLIP = 2; static readonly ENTRY_POLYGON_CLIP_ID = 3; static readonly ENTRY_SCOPE = 2;

	/** RASTER, VECTOR, and SEPARATOR entry field: the {@link geometry} offset of the active scissor's two world corners, the
	 * intersection of the active {@link ScissorAttachment | scissors}, -1 when none. Draws sharing a scissor share the offset. */
	static readonly ENTRY_SCISSOR = 11;

	/** Entry vector flags. VECTOR_FLAG_DARK: the state's dark color applies. VECTOR_FLAG_STATIC: every control point is unweighted
	 * and undeformed, read from the attachment vertices. VECTOR_FLAG_ANCHORS: points offset/count are the weighted tail.
	 * VECTOR_FLAG_RIGID: the state has rigid style transforms and the points hold only the unweighted prefix, the contours not in
	 * {@link ShapeAttachment.rigidContours}, and the anchors, the rest undefined. VECTOR_FLAG_SPLIT: the shape has
	 * {@link ShapeAttachment.splitContours | split contours}, whose cubics the compiler converts, so it's never static.
	 * VECTOR_FLAG_BLENDS: the state has per style blend modes. The 8 bits from VECTOR_ADDITIVE_SHIFT are how additive the entry's
	 * blend mode is (0-255), 0 unless it is additive. Styles with their own additive blend mode are fully additive. */
	static readonly VECTOR_FLAG_DARK = 1; static readonly VECTOR_FLAG_STATIC = 2; static readonly VECTOR_FLAG_ANCHORS = 4;
	static readonly VECTOR_FLAG_RIGID = 8; static readonly VECTOR_FLAG_SPLIT = 16; static readonly VECTOR_FLAG_BLENDS = 32;
	static readonly VECTOR_ADDITIVE_SHIFT = 8;

	/** Entry vector state offsets: bone 2x3, skeleton/slot/shape color light fold RGBA, skeleton/slot/shape color dark fold RGB.
	 * VECTOR_FLAG_RIGID entries append the bone world 2x3 (a, b, c, d, worldX, worldY) of each rigid style
	 * ({@link Style.getBone} >= 0) at VECTOR_STATE_RIGID, in style order. VECTOR_FLAG_BLENDS entries then append each style's
	 * blend mode ordinal ({@link Style.getBlend}, else the entry's), in style order. */
	static readonly VECTOR_STATE_TRANSFORM = 0; static readonly VECTOR_STATE_LIGHT = 6; static readonly VECTOR_STATE_DARK = 10;
	static readonly VECTOR_STATE_SIZE = 13; static readonly VECTOR_STATE_RIGID = 13;

	/** Entry tint state offsets: uncombined group PMA (`rgb * mul + alpha * add`) and alpha product, full group RGBA product
	 * for markers. */
	static readonly TINT_MUL = 0; static readonly TINT_ADD = 3; static readonly TINT_ALPHA = 6; static readonly TINT_MARKER = 7;
	static readonly TINT_SIZE = 11;

	/** A scope is a run of a combined group's consecutive draws, rendered to a buffer and composited as one, or a layer: a single
	 * draw whose slot has a special blend mode. Scope offsets: parent scope offset (-1 main), composite clip job (-1), color
	 * offset, the first member's {@link ENTRY_DRAW_ORDER}, then the composite's blend mode ordinal. A special mode blends with the
	 * parent scope's content (never main): fallback is the simple mode when the plan can't provide the backdrop, or hidden's
	 * ordinal to not draw, and spill is 1 to also draw where the backdrop is transparent. SCOPE_COLOR addresses 7 geometry floats:
	 * PMA light RGBA + dark add RGB, including the outer tint fold. SCOPE_AMOUNT (0-255) is a special mode's blend amount, else
	 * the composite's dark alpha, how additive it is: 0 unless {@link darkAdditive}. */
	static readonly SCOPE_PARENT = 0; static readonly SCOPE_CLIP = 1; static readonly SCOPE_COLOR = 2; static readonly SCOPE_DRAW_ORDER = 3;
	static readonly SCOPE_BLEND = 4; static readonly SCOPE_FALLBACK = 5; static readonly SCOPE_SPILL = 6;
	static readonly SCOPE_AMOUNT = 7; static readonly SCOPE_SIZE = 8;

	/** Clip job offsets: source key (the clip slot index in its skeleton, or the slot count plus the clip group index, times 2
	 * plus luminance), {@link groupBounds} group index, inverse flag, parent job offset (-1), the first clip source entry offset
	 * and the count of consecutive source entries (shared by the jobs of a skeleton's source key), luminance flag, and the
	 * {@link geometry} offset of the threshold and softness (-1 when they leave coverage unchanged). */
	static readonly CLIP_KEY = 0; static readonly CLIP_GROUP = 1; static readonly CLIP_INVERSE = 2; static readonly CLIP_PARENT = 3;
	static readonly CLIP_ENTRY = 4; static readonly CLIP_COUNT = 5; static readonly CLIP_LUMINANCE = 6; static readonly CLIP_REMAP = 7;
	static readonly CLIP_SIZE = 8;

	/** Unit offsets: where a recorded unit's entries, scope records, and clip records start. */
	static readonly UNIT_ENTRY = 0; static readonly UNIT_SCOPE = 1; static readonly UNIT_CLIP = 2; static readonly UNIT_SIZE = 3;

	/** The {@link begin} color representation.
	 * @internal */
	pmaColors = false;

	/** True if shaders take the dark alpha as how additive a raster draw or composite is. Else PMA colors fold it into the light
	 * alpha and straight colors blend fully additive.
	 * @internal */
	darkAdditive = false;

	/** How additive the draw being recorded is (0-255), 0 unless its blend mode is additive.
	 * @internal */
	additive = 0;

	/** The blend amount of the layer being recorded (0-255), for {@link beginLayer}. */
	private fill = 0;

	/** True if the recording omitted content the device doesn't support. Kept without `RENDER_METRICS`.
	 * @internal */
	omitted = false;

	/** Omission diagnostics.
	 * @internal */
	readonly metrics = new Metrics();

	/** Backend features available to {@link record}. Shapes are omitted without {@link vector}, under a polygon clip without
	 * {@link polygonShapes}, and under a scissor without {@link scissorShapes}. Groups with a clip source are omitted without
	 * {@link groupClips} (and {@link vector} for shape clip sources). Combined groups render uncombined without
	 * {@link combinedGroups}, their members drawing with the group's blend mode when theirs is normal, and special blend modes
	 * use their fallback. Slot and group dark colors are ignored without {@link tintBlack}.
	 * @internal */
	vector = true;
	/** @internal */
	polygonShapes = true;
	/** @internal */
	scissorShapes = true;
	/** @internal */
	groupClips = true;
	/** @internal */
	combinedGroups = true;
	/** @internal */
	tintBlack = true;

	/** Bits `1 << BlendMode.ordinal()` of the supported blend modes, others record as normal, special modes as their
	 * fallback. Default all.
	 * @internal */
	blendModes = -1;

	/** {@link ENTRY_SIZE} ints per entry, fields per the ENTRY_* offsets. CLIP_SOURCE entries are frozen clip source content, not
	 * streamed: the RASTER layout for regions and meshes, the VECTOR layout for shapes. Alpha clips record white at the source
	 * alpha, luminance clips the slot and attachment colors, with {@link ENTRY_TINT} for clip group members. */
	entries: Int32Array = Utils.emptyi;
	entriesSize = 0;

	/** Point pairs, vector/tint states, style blocks, composite colors. */
	geometry: Float32Array = Utils.emptyf;
	/** @internal */
	geometrySize = 0;

	/** Attachment UV and triangle index arrays, referenced rather than copied, one of each per raster entry.
	 * @internal */
	uvs: NumberArrayLike[] = [];
	/** @internal */
	uvsSize = 0;
	/** @internal */
	indices: ArrayLike<number>[] = [];

	/** Light and dark colors, one pair per RASTER entry and raster CLIP_SOURCE entry.
	 * @internal */
	colors: Int32Array = Utils.emptyi;
	/** @internal */
	darkColors: Int32Array = Utils.emptyi;
	/** @internal */
	colorsSize = 0;

	/** Attachments, textures, separator slots, and their skeletons. */
	objects: unknown[] = [];
	/** @internal */
	objectsSize = 0;

	/** VECTOR and shape CLIP_SOURCE entries.
	 * @internal */
	vectorCount = 0;

	/** Scissors started.
	 * @internal */
	scissorCount = 0;

	/** Packed SCOPE_* records.
	 * @internal */
	readonly scopes = new IntArray(0);

	/** Packed CLIP_* records.
	 * @internal */
	readonly clips = new IntArray(0);

	/** Packed UNIT_* records, one per {@link record} call, and one for an {@link endRun} before any.
	 * @internal */
	readonly units = new IntArray(0);

	/** World minX,minY,maxX,maxY per group, inverted (min > max) when empty. Skeletons with clipped groups append theirs in record
	 * order. A group collects bounds from its first clip job, the only reader.
	 * @internal */
	readonly groupBounds = new FloatArray(0);

	/** World minX,minY,maxX,maxY per scope record, inverted when empty: the draws in its buffer.
	 * @internal */
	readonly scopeBounds = new FloatArray(0);

	/** @internal */
	skeleton: Skeleton | null = null;
	private transform: Affine2 | null = null;
	private stackInts: Int32Array = Utils.emptyi;
	private stackFloats: Float32Array = Utils.emptyf;
	private stackIntsSize = 0;
	private stackFloatsSize = 0;
	private needsBounds: boolean[] = Utils.emptyb;
	private hasLayers: boolean[] = Utils.emptyb;
	private separatorFlags: boolean[] = Utils.emptyb;
	private groupJobs: Int32Array = Utils.emptyi;
	private previousJobs: Int32Array = Utils.emptyi;
	private sources: Int32Array = Utils.emptyi;
	private sourceCounts: Int32Array = Utils.emptyi;
	private sourceStates: Int32Array = Utils.emptyi;
	private droppedLevel = -1;
	private groupBase = 0;
	private polygonClips = 0;
	private lastTint = 0;
	private drawIndex = -1;
	private innerBounds = -1;
	private anyBounds = false;
	private polygonOpen = false;
	private scissorEnds: (SlotData | null)[] = [];
	/** Per active scissor its world minX, minY, maxX, maxY. */
	private scissorRects: Float32Array = Utils.emptyf;
	private activeScissors = 0;
	private scissor = -1;
	private readonly drawBounds = new Float32Array(4);
	private readonly boundsScratch: number[] = [];
	private localBones: Bone[] = [];

	/** Removes all entries and releases the recorded skeleton, attachments, and textures.
	 * @internal */
	clear () {
		this.skeleton = null;
		this.omitted = false;
		this.entriesSize = 0;
		this.vectorCount = 0;
		this.scissorCount = 0;
		this.clearScissors();
		this.geometrySize = 0;
		this.colorsSize = 0;
		this.uvs.fill(null as unknown as NumberArrayLike, 0, this.uvsSize);
		this.indices.fill(null as unknown as ArrayLike<number>, 0, this.uvsSize);
		this.uvsSize = 0;
		this.objects.fill(null, 0, this.objectsSize);
		this.objectsSize = 0;
		this.scopes.clear();
		this.clips.clear();
		this.units.clear();
		this.groupBounds.clear();
		this.scopeBounds.clear();
		this.stackIntsSize = 0;
		this.innerBounds = -1;
		this.stackFloatsSize = 0;
		this.droppedLevel = -1;
		this.polygonClips = 0;
		this.polygonOpen = false;
		if (RenderSettings.RENDER_METRICS) {
			const metrics = this.metrics;
			metrics.unsupportedShapes = 0;
			metrics.unsupportedBlends = 0;
			metrics.unsupportedGroups = 0;
			metrics.droppedGroupBuffers = 0;
			metrics.droppedGroupClips = 0;
		}
	}

	/** Clears the snapshot to record skeletons and shapes in draw order with {@link record} and
	 * {@link record}.
	 * @param pmaColors Whether canonical RGB is multiplied by source alpha.
	 * @internal */
	begin (pmaColors: boolean) {
		this.clear();
		this.pmaColors = pmaColors;
	}

	/** Appends the skeleton's ordered entries and freezes their pose state. A polygon clip the previous skeleton left open ends
	 * before them.
	 * @param transform Applied to the skeleton's world coordinates, so skeletons drawn with different transforms can render as one
	 *           plan, or null.
	 * @param separators Slots before which to record a separator, so each starts a run, even when the slot doesn't have an
	 *           attachment visible.
	 * @internal */
	record (skeleton: Skeleton, transform: Affine2 | null, separators: SlotData[] | null) {
		if (this.polygonOpen) {
			this.polygonOpen = false;
			this.entry(RenderSnapshot.POLYGON_CLIP_END);
		}
		const entryStart = this.entriesSize;
		this.units.add(entryStart, this.scopes.size, this.clips.size);
		this.skeleton = skeleton;
		this.transform = transform;
		this.lastTint = -1;
		this.groupBase = this.groupBounds.size >> 2;
		const hasGroups = skeleton.groups.length > 0;
		if (hasGroups) this.beginGroups();
		const slots = skeleton.drawOrder.appliedPose;
		const separatorSlots = separators != null ? this.separatorSlots(separators) : null;
		let polygon: ClippingAttachment | null = null;
		let polygonEntry = -1;
		const visible = skeleton.color.a !== 0; // Clips and separators still record.
		for (let i = 0, n = slots.length; i < n; i++) {
			const slot = slots[i];
			this.drawIndex = i;
			if (separatorSlots?.[slot.data.index]) this.separator(slot, polygonEntry);
			if (this.active(slot)) {
				const pose = slot.appliedPose;
				const a = this.attachment(slot, pose);
				if (a instanceof ScissorAttachment) {
					if (polygon != null && polygon.endSlot === slot.data) {
						this.entry(RenderSnapshot.POLYGON_CLIP_END);
						polygon = null;
						polygonEntry = -1;
					}
					if (this.activeScissors > 0) this.endScissors(slot.data);
					this.startScissor(slot, a);
					continue;
				}
				if (a instanceof ClippingAttachment) {
					if (polygon != null && polygon.endSlot === slot.data) {
						this.entry(RenderSnapshot.POLYGON_CLIP_END);
						polygon = null;
						polygonEntry = -1;
					}
					if (this.activeScissors > 0) this.endScissors(slot.data);
					if (polygon == null && this.startsPolygonClip(slot, a)) {
						polygon = a;
						const count = a.worldVerticesLength, offset = this.geometrySize;
						const c = this.entry(RenderSnapshot.POLYGON_CLIP);
						const items = this.entries;
						items[c + RenderSnapshot.ENTRY_OFFSET] = offset;
						items[c + RenderSnapshot.ENTRY_COUNT] = count;

						let vertices = this.geometry;
						if (vertices.length < offset + count) this.geometry = vertices = Utils.grow(vertices, offset, count);
						this.geometrySize = offset + count;
						a.computeWorldVertices(skeleton, slot, vertices, offset);
						this.addObject(a);
						polygonEntry = c;
						this.polygonClips++;
					}
					continue;
				}
				if (visible && a != null && pose.color.a !== 0 && (!hasGroups || !this.invisible(slot, a))) {
					if (a instanceof RegionAttachment) {
						const sequence = a.sequence;
						const index = sequence.resolveIndex(pose), offset = this.geometrySize;
						let vertices = this.geometry;
						if (vertices.length < offset + 8) this.geometry = vertices = Utils.grow(vertices, offset, 8);
						this.geometrySize = offset + 8;
						a.computeWorldVertices(slot, sequence.getOffsets(index), vertices, offset);
						if ((this.scissor === -1 || !this.outsideScissor(offset, 8)) && (!hasGroups || this.syncGroups(slot, a, offset, 8))) {
							this.rasterDraw(offset, 8, slot, a, a.color, this.texture(slot, a, sequence.getRegion(index)),
								sequence.getUVs(index), RegionAttachment.QUAD_TRIANGLES);
						}
					} else if (a instanceof MeshAttachment) {
						const count = a.worldVerticesLength;
						const offset = this.geometrySize;
						let vertices = this.geometry;
						if (vertices.length < offset + count) this.geometry = vertices = Utils.grow(vertices, offset, count);
						this.geometrySize = offset + count;
						a.computeWorldVertices(skeleton, slot, vertices, offset);
						const sequence = a.sequence;
						const index = sequence.resolveIndex(pose);
						if ((this.scissor === -1 || !this.outsideScissor(offset, count)) && (!hasGroups || this.syncGroups(slot, a, offset, count))) {
							this.rasterDraw(offset, count, slot, a, a.color, this.texture(slot, a, sequence.getRegion(index)),
								sequence.getUVs(index), a.triangles);
						}
					} else if (RenderSettings.RENDER_VECTOR && a instanceof ShapeAttachment) {
						if (!this.vector || (polygon != null && !this.polygonShapes) || (this.scissor !== -1 && !this.scissorShapes)) {
							this.omitted = true;
							if (RenderSettings.RENDER_METRICS) this.metrics.unsupportedShapes++;
						} else if (!hasGroups || this.syncGroups(slot, a, -1, 0)) //
							this.vectorDraw(slot, pose, a, hasGroups);
					}
				}
			}
			if (polygon != null && polygon.endSlot === slot.data) {
				this.entry(RenderSnapshot.POLYGON_CLIP_END);
				polygon = null;
				polygonEntry = -1;
			}
			if (this.activeScissors > 0) this.endScissors(slot.data);
		}
		this.drawIndex = -1;
		this.closeGroups();
		this.clearScissors();
		if (polygon != null) this.polygonOpen = true;
		if (transform != null) {
			this.transformEntries(transform, entryStart);
			this.transform = null;
		}
	}

	/** Appends a shape without a skeleton, freezing its transform and color. A polygon clip the previous skeleton left open ends
	 * before it.
	 * @param transform The shape's local to world transform, in place of a slot bone's world transform, or null for identity.
	 * @param color Multiplies the shape's color, or null for white.
	 * @throws Error For a weighted shape.
	 * @internal */
	recordShape (shape: ShapeAttachment, transform: Affine2 | null, color: Color | null) {
		if (shape.getBones() != null) throw new Error(`Weighted shapes require a skeleton: ${shape.name}`);
		if (this.polygonOpen) {
			this.polygonOpen = false;
			this.entry(RenderSnapshot.POLYGON_CLIP_END);
		}
		this.units.add(this.entriesSize, this.scopes.size, this.clips.size);
		this.skeleton = null;
		const shapeColor = shape.color;
		let r = shapeColor.r, g = shapeColor.g, b = shapeColor.b, a = shapeColor.a;
		if (color != null) {
			r *= color.r;
			g *= color.g;
			b *= color.b;
			a *= color.a;
		}
		if (a !== 0) {
			if (RenderSettings.RENDER_VECTOR && this.vector)
				this.shapeEntry(shape, transform, r, g, b, a);
			else {
				this.omitted = true;
				if (RenderSettings.RENDER_METRICS) this.metrics.unsupportedShapes++;
			}
		}
	}

	/** Records a separator after the recorded units, ending a polygon clip the previous skeleton left open first. It belongs to
	 * the last unit, or before any to an empty unit.
	 * @internal */
	endRun () {
		if (this.polygonOpen) {
			this.polygonOpen = false;
			this.entry(RenderSnapshot.POLYGON_CLIP_END);
		}
		if (this.units.size === 0) this.units.add(this.entriesSize, this.scopes.size, this.clips.size);
		this.separator(null, -1);
	}

	private separatorSlots (separators: SlotData[]): boolean[] {
		// biome-ignore lint/style/noNonNullAssertion: recording a skeleton
		const slots = this.skeleton!.data.slots;
		const count = slots.length;
		const flags = this.separatorFlags = Utils.sizeBooleans(this.separatorFlags, count);
		flags.fill(false, 0, count);
		for (let i = 0, n = separators.length; i < n; i++) {
			const data = separators[i];
			if (data.index < count && slots[data.index] === data) flags[data.index] = true;
		}
		return flags;
	}

	/** Group bounds are transformed as they are added. */
	private transformEntries (t: Affine2, entryStart: number) {
		const entries = this.entries;
		const g = this.geometry;
		const objects = this.objects;
		for (let e = entryStart, lastScissor = -1; e < this.entriesSize; e += RenderSnapshot.ENTRY_SIZE) {
			const scissor = entries[e + RenderSnapshot.ENTRY_SCISSOR];
			if (scissor > lastScissor) { // Scissors are allocated in entry order.
				transformPoints(t, g, scissor, 4);
				lastScissor = scissor;
			}
			const type = entries[e];
			if (type === RenderSnapshot.VECTOR
				|| (type === RenderSnapshot.CLIP_SOURCE && objects[entries[e + RenderSnapshot.ENTRY_OBJECT]] instanceof ShapeAttachment)) {
				// Points are in bone space: only the matrices map.
				const s = entries[e + RenderSnapshot.ENTRY_STATE];
				transformMatrix(t, g, s + RenderSnapshot.VECTOR_STATE_TRANSFORM);
				if ((entries[e + RenderSnapshot.ENTRY_FLAGS] & RenderSnapshot.VECTOR_FLAG_RIGID) !== 0) {
					const shape = objects[entries[e + RenderSnapshot.ENTRY_OBJECT]] as ShapeAttachment;
					for (let o = s + RenderSnapshot.VECTOR_STATE_RIGID, n = o + shape.getRigidStyleCount() * 6; o < n; o += 6)
						transformMatrix(t, g, o);
				}
			} else if (type === RenderSnapshot.RASTER || type === RenderSnapshot.POLYGON_CLIP || type === RenderSnapshot.CLIP_SOURCE)
				transformPoints(t, g, entries[e + RenderSnapshot.ENTRY_OFFSET], entries[e + RenderSnapshot.ENTRY_COUNT]);
		}
	}

	/** @internal */
	unitCount (): number {
		return (this.units.size / RenderSnapshot.UNIT_SIZE) | 0;
	}

	private separator (slot: Slot | null, polygonEntry: number) {
		const clip = this.separatorClip();
		this.closeGroups();
		const b = this.entry(RenderSnapshot.SEPARATOR);
		const items = this.entries;
		items[b + RenderSnapshot.ENTRY_POLYGON_CLIP] = polygonEntry;
		items[b + RenderSnapshot.ENTRY_POLYGON_CLIP_ID] = polygonEntry === -1 ? -1 : this.polygonClips - 1;
		items[b + RenderSnapshot.ENTRY_CLIP] = clip;
		items[b + RenderSnapshot.ENTRY_TINT] = slot != null ? this.lastTint : -1;
		items[b + RenderSnapshot.ENTRY_SCISSOR] = this.scissor;
		this.addObjects(slot, this.skeleton);
	}

	private startScissor (slot: Slot, attachment: ScissorAttachment) {
		const index = this.activeScissors++;
		if (this.scissorEnds.length === index) {
			this.scissorEnds.length = index + 4;
			this.scissorEnds.fill(null, index);
			const rects = new Float32Array(index + 4 << 2);
			rects.set(this.scissorRects);
			this.scissorRects = rects;
		}
		this.scissorEnds[index] = attachment.endSlot;
		const rects = this.scissorRects;
		const r = index << 2;
		// biome-ignore lint/style/noNonNullAssertion: recording a skeleton
		attachment.computeWorldRectangle(this.skeleton!, slot, rects, r);
		const x1 = rects[r], y1 = rects[r + 1], x2 = rects[r + 2], y2 = rects[r + 3];
		rects[r] = Math.min(x1, x2);
		rects[r + 1] = Math.min(y1, y2);
		rects[r + 2] = Math.max(x1, x2);
		rects[r + 3] = Math.max(y1, y2);
		this.scissorCount++;
		this.intersectScissors();
	}

	/** Ends the scissors whose end slot is the specified slot. */
	private endScissors (slot: SlotData) {
		const ends = this.scissorEnds;
		const rects = this.scissorRects;
		const count = this.activeScissors;
		let kept = 0;
		for (let i = 0; i < count; i++) {
			if (ends[i] === slot) continue;
			if (kept !== i) {
				ends[kept] = ends[i];
				rects.copyWithin(kept << 2, i << 2, (i << 2) + 4);
			}
			kept++;
		}
		if (kept === count) return;
		ends.fill(null, kept, count);
		this.activeScissors = kept;
		this.intersectScissors();
	}

	/** Records the active scissors' intersection as two corners, empty at the first corner when they don't overlap. */
	private intersectScissors () {
		const count = this.activeScissors;
		if (count === 0) {
			this.scissor = -1;
			return;
		}
		const rects = this.scissorRects;
		let minX = rects[0], minY = rects[1], maxX = rects[2], maxY = rects[3];
		for (let r = 4, n = count << 2; r < n; r += 4) {
			minX = Math.max(minX, rects[r]);
			minY = Math.max(minY, rects[r + 1]);
			maxX = Math.min(maxX, rects[r + 2]);
			maxY = Math.min(maxY, rects[r + 3]);
		}
		const offset = this.geometrySize;
		let g = this.geometry;
		if (g.length < offset + 4) this.geometry = g = Utils.grow(g, offset, 4);
		this.geometrySize = offset + 4;
		g[offset] = minX;
		g[offset + 1] = minY;
		g[offset + 2] = Math.max(minX, maxX);
		g[offset + 3] = Math.max(minY, maxY);
		this.scissor = offset;
	}

	private clearScissors () {
		this.scissorEnds.fill(null, 0, this.activeScissors);
		this.activeScissors = 0;
		this.scissor = -1;
	}

	/** True when the world vertices are entirely outside the active scissor. */
	private outsideScissor (offset: number, count: number): boolean {
		const g = this.geometry;
		const s = this.scissor;
		const minX = g[s], minY = g[s + 1], maxX = g[s + 2], maxY = g[s + 3];
		let left = true, right = true, below = true, above = true;
		for (let v = offset, n = offset + count; v < n; v += 2) {
			const x = g[v], y = g[v + 1];
			left &&= x < minX;
			right &&= x > maxX;
			below &&= y < minY;
			above &&= y > maxY;
		}
		return left || right || below || above;
	}

	private separatorClip (): number {
		const ints = this.stackInts, scopes = this.scopes.items;
		for (let level = this.stackIntsSize - STACK_SIZE; level >= 0; level -= STACK_SIZE) {
			let clip = ints[level + STACK_CLIP];
			if (clip === -1) {
				const scope = ints[level + STACK_SCOPE];
				if (scope !== -1) clip = scopes[scope + RenderSnapshot.SCOPE_CLIP];
			}
			if (clip !== -1) return clip;
		}
		return -1;
	}

	private entry (type: number): number {
		const i = this.entriesSize;
		let items = this.entries;
		if (items.length < i + RenderSnapshot.ENTRY_SIZE) this.entries = items = Utils.grow(items, i, RenderSnapshot.ENTRY_SIZE);
		items[i] = type;
		items[i + RenderSnapshot.ENTRY_OBJECT] = this.objectsSize;
		items.fill(0, i + 2, i + 9);
		items[i + RenderSnapshot.ENTRY_TINT] = -1;
		items[i + RenderSnapshot.ENTRY_CLIP] = -1;
		items[i + RenderSnapshot.ENTRY_SCISSOR] = -1;
		items[i + RenderSnapshot.ENTRY_DRAW_ORDER] = type === RenderSnapshot.CLIP_SOURCE ? -1 : this.drawIndex;
		this.entriesSize = i + RenderSnapshot.ENTRY_SIZE;
		return i;
	}

	private beginGroups () {
		// biome-ignore lint/style/noNonNullAssertion: recording a skeleton
		const skeleton = this.skeleton!;
		const groupDatas = skeleton.data.groups;
		const groupCount = groupDatas.length;
		if (this.needsBounds.length < groupCount) {
			this.needsBounds = new Array<boolean>(groupCount).fill(false);
			this.hasLayers = new Array<boolean>(groupCount).fill(false);
			this.groupJobs = new Int32Array(groupCount);
		}
		const slotCount = skeleton.slots.length, keys = slotCount + groupCount;
		if (this.sourceStates.length < keys) {
			this.sources = new Int32Array(keys << 1);
			this.sourceCounts = new Int32Array(keys << 1);
			this.sourceStates = new Int32Array(keys);
		}
		const needsBounds = this.needsBounds, hasLayers = this.hasLayers;
		const groupJobs = this.groupJobs, sources = this.sources, sourceStates = this.sourceStates;
		const skeletonGroups = skeleton.groups;
		this.anyBounds = false;
		let bounds = false, combined = false, special = false;
		for (let i = 0; i < groupCount; i++) {
			const data = groupDatas[i];
			needsBounds[data.index] = false;
			hasLayers[data.index] = false;
			groupJobs[data.index] = -1;
			const clipSlot = data.getClipSlot();
			const clipGroup = data.getClipGroup();
			if (clipSlot != null || clipGroup != null) {
				// biome-ignore lint/style/noNonNullAssertion: one of them is set
				const key = clipSlot != null ? clipSlot.index : slotCount + clipGroup!.index;
				sources[key << 1] = -1;
				sources[key << 1 | 1] = -1;
				sourceStates[key] = -1;
				bounds = true;
			}
			if (data.combine && this.combinedGroups) {
				combined = true;
				special ||= BlendMode.isSpecial(skeletonGroups[data.index].appliedPose.blendMode);
			}
		}
		// A layer blends with the innermost combined group around it, so that group isn't elided.
		if (combined) {
			const slots = skeleton.slots;
			for (let i = 0, n = slots.length; i < n; i++) {
				const slot = slots[i];
				const layer = BlendMode.isSpecial(slot.appliedPose.blendMode);
				if (!layer && !special) continue;
				const attachment = slot.appliedPose.attachment;
				if (attachment == null) continue;
				const list = groupsOf(slot, attachment);
				let parent = -1;
				for (let ii = 0, nn = list.length; ii < nn; ii++) {
					const data = list[ii];
					if (!data.combine) continue;
					if (parent !== -1 && BlendMode.isSpecial(skeletonGroups[data.index].appliedPose.blendMode)) hasLayers[parent] = true;
					parent = data.index;
				}
				if (layer && parent !== -1) hasLayers[parent] = true;
			}
		}
		if (!bounds) return;
		const n = (this.groupBase + groupCount) << 2;
		const groupBounds = this.groupBounds.setSize(n);
		for (let i = this.groupBase << 2; i < n; i += 4) {
			groupBounds[i] = FLOAT_MAX;
			groupBounds[i + 1] = FLOAT_MAX;
			groupBounds[i + 2] = -FLOAT_MAX;
			groupBounds[i + 3] = -FLOAT_MAX;
		}
	}

	/** True if a transparent or hidden group hides the attachment. */
	private invisible (slot: Slot, attachment: Attachment): boolean {
		const groups = groupsOf(slot, attachment);
		// biome-ignore lint/style/noNonNullAssertion: recording a skeleton
		const skeletonGroups = this.skeleton!.groups;
		for (let i = 0, n = groups.length; i < n; i++) {
			const pose = skeletonGroups[groups[i].index].appliedPose;
			if (pose.color.a === 0) return true;
			if (pose.blendMode === BlendMode.Hidden && this.groupBlend(groups[i], BlendMode.Hidden) === BlendMode.Hidden) return true;
		}
		return false;
	}

	/** @param offset The world vertices in the geometry, or -1 for a shape.
	 * @return False if an enclosing group was omitted. */
	private syncGroups (slot: Slot, attachment: Attachment, offset: number, count: number): boolean {
		const wanted = groupsOf(slot, attachment);
		const stack = this.stackInts;
		const size = (this.stackIntsSize / STACK_SIZE) | 0, groupSize = wanted.length;
		let keep = 0;
		const matchable = Math.min(size, groupSize);
		while (keep < matchable && stack[keep * STACK_SIZE + STACK_GROUP] === wanted[keep].index)
			keep++;
		for (let i = size; i > keep; i--)
			this.popGroup();
		for (let i = keep; i < groupSize; i++)
			this.pushGroup(wanted[i]);
		if (this.droppedLevel !== -1) return false;

		if (offset !== -1 && this.boundsNeeded(wanted)) {
			this.vertexBounds(offset, count);
			this.addBounds(wanted);
		}
		return true;
	}

	/** @param layer The shape's layer scope, or -1. */
	private shapeBounds (slot: Slot, shape: ShapeAttachment, entry: number, layer: number) {
		const groups = groupsOf(slot, shape);
		if (!this.boundsNeeded(groups) || !this.shapeWorldBounds(slot, shape, entry)) return;
		this.addBounds(groups);
		if (layer !== -1) this.layerBounds(layer);
	}

	/** Sets {@link drawBounds} to a recorded shape's world bounds, false when empty. */
	private shapeWorldBounds (slot: Slot, shape: ShapeAttachment, entry: number): boolean {
		const entries = this.entries;
		return (entries[entry + RenderSnapshot.ENTRY_FLAGS] & (RenderSnapshot.VECTOR_FLAG_STATIC | RenderSnapshot.VECTOR_FLAG_RIGID)) !== 0
			// biome-ignore lint/style/noNonNullAssertion: recording a skeleton
			? shape.getWorldBounds(this.skeleton!, slot, this.transform, this.drawBounds, this.boundsScratch)
			: shape.getWorldBounds(slot, this.geometry, entries[entry + RenderSnapshot.ENTRY_OFFSET], this.transform, this.drawBounds);
	}

	private boundsNeeded (groups: GroupData[]): boolean {
		if (this.innerBounds !== -1) return true;
		if (!this.anyBounds) return false;
		const needsBounds = this.needsBounds;
		for (let i = 0, n = groups.length; i < n; i++)
			if (needsBounds[groups[i].index]) return true;
		return false;
	}

	private addBounds (groups: GroupData[]) {
		const bounds = this.drawBounds;
		const minX = bounds[0], minY = bounds[1], maxX = bounds[2], maxY = bounds[3];
		if (this.anyBounds) this.addGroupBounds(groups, minX, minY, maxX, maxY);
		const b = this.innerBounds;
		if (b === -1) return;
		const scopeBounds = this.scopeBounds.items;
		scopeBounds[b] = Math.min(scopeBounds[b], minX);
		scopeBounds[b + 1] = Math.min(scopeBounds[b + 1], minY);
		scopeBounds[b + 2] = Math.max(scopeBounds[b + 2], maxX);
		scopeBounds[b + 3] = Math.max(scopeBounds[b + 3], maxY);
	}

	private addGroupBounds (groups: GroupData[], minX: number, minY: number, maxX: number, maxY: number) {
		const needsBounds = this.needsBounds;
		const groupBounds = this.groupBounds.items;
		for (let i = 0, n = groups.length; i < n; i++) {
			const data = groups[i];
			if (!needsBounds[data.index]) continue;
			const b = (this.groupBase + data.index) << 2;
			groupBounds[b] = Math.min(groupBounds[b], minX);
			groupBounds[b + 1] = Math.min(groupBounds[b + 1], minY);
			groupBounds[b + 2] = Math.max(groupBounds[b + 2], maxX);
			groupBounds[b + 3] = Math.max(groupBounds[b + 3], maxY);
		}
	}

	private closeGroups () {
		while (this.stackIntsSize > 0)
			this.popGroup();
	}

	private pushGroup (data: GroupData) {
		const level = this.stackIntsSize, floats = this.stackFloatsSize;
		const ints = this.stackInts = Utils.grow(this.stackInts, level, STACK_SIZE);
		const state = this.stackFloats = Utils.grow(this.stackFloats, floats, RenderSnapshot.TINT_SIZE);
		this.stackIntsSize = level + STACK_SIZE;
		this.stackFloatsSize = floats + RenderSnapshot.TINT_SIZE;
		const TINT_MUL = RenderSnapshot.TINT_MUL, TINT_ADD = RenderSnapshot.TINT_ADD, TINT_ALPHA = RenderSnapshot.TINT_ALPHA;
		const TINT_MARKER = RenderSnapshot.TINT_MARKER;

		let pmulR = 1, pmulG = 1, pmulB = 1, paddR = 0, paddG = 0, paddB = 0, palpha = 1;
		let pmarkerR = 1, pmarkerG = 1, pmarkerB = 1, pmarkerA = 1;
		let parentClip = -1;
		const parentScope = this.parentScope();
		if (level > 0) {
			const p = floats - RenderSnapshot.TINT_SIZE;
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
		const ptinted = pmulR !== 1 || pmulG !== 1 || pmulB !== 1 || paddR !== 0 || paddG !== 0 || paddB !== 0 || palpha !== 1;

		// biome-ignore lint/style/noNonNullAssertion: recording a skeleton
		const pose = this.skeleton!.groups[data.index].appliedPose;
		const color = pose.color, darkColor = this.tintBlack ? pose.darkColor : null;
		const lr = color.r, lg = color.g, lb = color.b, la = color.a;
		let dr = 0, dg = 0, db = 0;
		let hasTint = la !== 1 || lr !== 1 || lg !== 1 || lb !== 1;
		if (darkColor != null) {
			dr = darkColor.r;
			dg = darkColor.g;
			db = darkColor.b;
			hasTint ||= dr !== 0 || dg !== 0 || db !== 0;
		}

		state[floats + TINT_MARKER] = pmarkerR * lr;
		state[floats + TINT_MARKER + 1] = pmarkerG * lg;
		state[floats + TINT_MARKER + 2] = pmarkerB * lb;
		state[floats + TINT_MARKER + 3] = pmarkerA * la;
		ints[level + STACK_GROUP] = data.index;
		ints[level + STACK_TINT] = -2;

		let dropped = this.droppedLevel !== -1;
		const combine = data.combine && this.combinedGroups;
		const source = dropped ? SOURCE_NONE : this.clipState(data);
		if (!dropped && source === SOURCE_UNAVAILABLE) {
			this.droppedLevel = level;
			this.omitted = true;
			if (RenderSettings.RENDER_METRICS) this.metrics.unsupportedGroups++;
			dropped = true;
		}

		// A combined group's blend: a simple mode, a special mode when a scope is its backdrop, else its fallback.
		let blend: number = BlendMode.Normal, fallback: number = BlendMode.Normal, spill = 0, additive = 0, fill = 255;
		if (!dropped && data.combine && (blend = this.groupBlend(data, pose.blendMode)) !== BlendMode.Normal) {
			if (blend < BlendMode.DarkerColor) {
				blend = this.supported(blend);
				if (blend === BlendMode.Additive && (additive = amount(pose.blendAmount)) === 0) blend = BlendMode.Normal;
			} else {
				const layer = combine && parentScope !== -1 && (this.blendModes & 1 << blend) !== 0;
				fallback = this.fallback(pose, !layer);
				if (layer) {
					spill = pose.blendSpill ? 1 : 0;
					if (BlendMode.hasAmount(blend)) fill = amount(pose.blendAmount);
				} else {
					this.unsupportedSpecial(blend);
					blend = fallback;
					if (blend === BlendMode.Hidden) { // The members aren't drawn.
						blend = BlendMode.Normal;
						this.droppedLevel = level;
						dropped = true;
					} else if (blend === BlendMode.Additive) //
						additive = 255;
				}
			}
		}

		let clipJob = -1;
		const renderable = source === SOURCE_OK;
		if (!dropped && combine
			&& (renderable || hasTint || ptinted || parentClip !== -1 || blend !== BlendMode.Normal || this.hasLayers[data.index])) {
			if (renderable) clipJob = this.clipJob(data, parentClip);
			const colorOffset = this.geometrySize, scope = this.scopes.size;
			const e = this.entry(RenderSnapshot.SCOPE);
			this.entries[e + RenderSnapshot.ENTRY_SCOPE] = scope;

			let g = this.geometry;
			if (g.length < colorOffset + 7) this.geometry = g = Utils.grow(g, colorOffset, 7);
			this.geometrySize = colorOffset + 7;
			if (ptinted) {
				const mr = (lr - dr) * la * pmulR, mg = (lg - dg) * la * pmulG, mb = (lb - db) * la * pmulB;
				const ar = dr * la * pmulR + la * paddR, ag = dg * la * pmulG + la * paddG, ab = db * la * pmulB + la * paddB;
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
			let scopeAmount = blend >= BlendMode.DarkerColor ? fill : 0;
			if (additive !== 0 && additive !== 255) { // Partially additive composites as normal. Fully uses the blend.
				if (this.darkAdditive) {
					scopeAmount = additive;
					blend = BlendMode.Normal;
				} else if (this.pmaColors) {
					g[colorOffset + 3] *= (255 - additive) * (1 / 255);
					blend = BlendMode.Normal;
				}
			}
			const scopes = this.scopes;
			scopes.add(parentScope, clipJob !== -1 ? clipJob : parentClip, colorOffset, this.drawIndex);
			scopes.add(blend, fallback, spill, scopeAmount);
			this.innerBounds = this.scopeBounds.size;
			this.scopeBounds.add(FLOAT_MAX, FLOAT_MAX, -FLOAT_MAX, -FLOAT_MAX);
			if (renderable) {
				this.needsBounds[data.index] = true;
				this.anyBounds = true;
			}
			ints[level + STACK_SCOPE] = scope;
			ints[level + STACK_CLIP] = -1; // Clip at composite, not within the buffer.
			ints[level + STACK_BLEND] = BlendMode.Normal;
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
		const own = blend !== BlendMode.Normal || level === 0;
		ints[level + STACK_BLEND] = own ? blend : ints[level - STACK_SIZE + STACK_BLEND];
		ints[level + STACK_ADDITIVE] = own ? additive : ints[level - STACK_SIZE + STACK_ADDITIVE];
		if (renderable && !combine) {
			clipJob = this.clipJob(data, parentClip);
			this.needsBounds[data.index] = true;
			this.anyBounds = true;
		}
		ints[level + STACK_CLIP] = clipJob !== -1 ? clipJob : parentClip;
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

	private popGroup () {
		const level = this.stackIntsSize - STACK_SIZE;
		const scope = this.stackInts[level + STACK_SCOPE];
		if (level === this.droppedLevel) this.droppedLevel = -1;
		this.stackIntsSize = level;
		this.stackFloatsSize -= RenderSnapshot.TINT_SIZE;
		if (scope !== -1) this.endScope(scope);
	}

	private endScope (scope: number) {
		const parent = this.scopes.items[scope + RenderSnapshot.SCOPE_PARENT];
		if (parent === -1)
			this.innerBounds = -1;
		else { // The enclosing buffer covers this one.
			const bounds = this.scopeBounds.items;
			const b = this.innerBounds, p = (parent / RenderSnapshot.SCOPE_SIZE) << 2;
			bounds[p] = Math.min(bounds[p], bounds[b]);
			bounds[p + 1] = Math.min(bounds[p + 1], bounds[b + 1]);
			bounds[p + 2] = Math.max(bounds[p + 2], bounds[b + 2]);
			bounds[p + 3] = Math.max(bounds[p + 3], bounds[b + 3]);
			this.innerBounds = p;
		}
		const e = this.entry(RenderSnapshot.SCOPE_END);
		this.entries[e + RenderSnapshot.ENTRY_SCOPE] = scope;
	}

	private clipState (data: GroupData): number {
		// biome-ignore lint/style/noNonNullAssertion: recording a skeleton
		const skeleton = this.skeleton!;
		const clipSlot = data.getClipSlot();
		if (clipSlot != null) {
			const slot = skeleton.slots[clipSlot.index];
			return this.active(slot) ? this.sourceState(slot.appliedPose.attachment) : SOURCE_NONE;
		}
		const clipGroup = data.getClipGroup();
		if (clipGroup == null) return SOURCE_NONE;
		const key = skeleton.slots.length + clipGroup.index;
		let state = this.sourceStates[key];
		if (state === -1) this.sourceStates[key] = state = this.groupState(clipGroup);
		return state;
	}

	private sourceState (attachment: Attachment | null): number {
		if (attachment instanceof RegionAttachment || attachment instanceof MeshAttachment)
			return this.groupClips ? SOURCE_OK : SOURCE_UNAVAILABLE;
		if (attachment instanceof ShapeAttachment) //
			return RenderSettings.RENDER_VECTOR && this.vector && this.groupClips ? SOURCE_OK : SOURCE_UNAVAILABLE;
		return SOURCE_NONE;
	}

	/** A clip group is a source when a member has a region, mesh, or shape. */
	private groupState (clipGroup: GroupData): number {
		let state = SOURCE_NONE;
		// biome-ignore lint/style/noNonNullAssertion: recording a skeleton
		const slots = this.skeleton!.slots;
		for (let i = 0, n = slots.length; i < n; i++) {
			const slot = slots[i];
			if (!this.active(slot)) continue;
			const attachment = slot.appliedPose.attachment;
			if (attachment == null || groupsOf(slot, attachment).indexOf(clipGroup) === -1) continue;
			const member = this.sourceState(attachment);
			if (member === SOURCE_UNAVAILABLE) return SOURCE_UNAVAILABLE;
			if (member === SOURCE_OK) state = SOURCE_OK;
		}
		return state;
	}

	private clipJob (data: GroupData, parentClip: number): number {
		// biome-ignore lint/style/noNonNullAssertion: recording a skeleton
		const skeleton = this.skeleton!;
		const items = this.clips.items;
		for (let job = this.groupJobs[data.index]; job !== -1; job = this.previousJobs[(job / RenderSnapshot.CLIP_SIZE) | 0])
			if (items[job + RenderSnapshot.CLIP_PARENT] === parentClip) return job;
		const clipSlot = data.getClipSlot();
		const luminance = data.clipLuminance;
		// biome-ignore lint/style/noNonNullAssertion: a clipped group has a clip slot or a clip group
		const key = (clipSlot != null ? clipSlot.index : skeleton.slots.length + data.getClipGroup()!.index) << 1 | (luminance ? 1 : 0);
		let source = this.sources[key];
		if (source === -1) {
			this.sources[key] = source = this.entriesSize;
			if (clipSlot != null) {
				const slot = skeleton.slots[clipSlot.index];
				this.sourceEntry(slot, slot.appliedPose, luminance, null, 0, 1);
			} else
				// biome-ignore lint/style/noNonNullAssertion: a clipped group has a clip slot or a clip group
				this.groupSource(data.getClipGroup()!, luminance);
			this.sourceCounts[key] = ((this.entriesSize - source) / RenderSnapshot.ENTRY_SIZE) | 0;
		}
		const pose = skeleton.groups[data.index].appliedPose;
		const threshold = pose.clipThreshold, softness = pose.clipSoftness;
		let remap = -1;
		if (threshold !== 0.5 || softness !== 1) {
			remap = this.geometrySize;
			let g = this.geometry;
			if (g.length < remap + 2) this.geometry = g = Utils.grow(g, remap, 2);
			this.geometrySize = remap + 2;
			g[remap] = threshold;
			g[remap + 1] = softness;
		}
		const job = this.clips.size, index = (job / RenderSnapshot.CLIP_SIZE) | 0;
		this.clips.add(key, this.groupBase + data.index, data.clipInverse ? 1 : 0, parentClip);
		this.clips.add(source, this.sourceCounts[key], luminance ? 1 : 0, remap);
		const previousJobs = this.previousJobs = Utils.grow(this.previousJobs, index, 1);
		previousJobs[index] = this.groupJobs[data.index];
		this.groupJobs[data.index] = job;
		return job;
	}

	/** Records the clip group's members in draw order, except those with zero alpha. */
	private groupSource (clipGroup: GroupData, luminance: boolean) {
		// biome-ignore lint/style/noNonNullAssertion: recording a skeleton
		const slots = this.skeleton!.drawOrder.appliedPose;
		for (let i = 0, n = slots.length; i < n; i++) {
			const slot = slots[i];
			if (!this.active(slot)) continue;
			const pose = slot.appliedPose;
			const attachment = pose.attachment;
			let color: Color;
			if (attachment instanceof RegionAttachment)
				color = attachment.color;
			else if (attachment instanceof MeshAttachment)
				color = attachment.color;
			else if (attachment instanceof ShapeAttachment)
				color = attachment.color;
			else
				continue;
			const groups = groupsOf(slot, attachment);
			const fold = groups.indexOf(clipGroup);
			if (fold === -1) continue;
			const alpha = this.foldAlpha(groups, fold);
			if (pose.color.a * color.a * alpha !== 0) this.sourceEntry(slot, pose, luminance, groups, fold, alpha);
		}
	}

	/** Records a slot's region, mesh, or shape as a CLIP_SOURCE entry, excluding the skeleton color.
	 * @param groups Folds the tint of these groups from `fold` on, or null.
	 * @param groupAlpha Their {@link foldAlpha}, 1 for null. */
	private sourceEntry (slot: Slot, pose: SlotPose, luminance: boolean, groups: GroupData[] | null, fold: number,
		groupAlpha: number) {
		const attachment = pose.attachment;
		const light = pose.color;
		if (attachment instanceof ShapeAttachment) {
			const color = attachment.color;
			if (!luminance) {
				this.vectorEntry(RenderSnapshot.CLIP_SOURCE, slot, pose, attachment, 1, 1, 1, light.a * color.a * groupAlpha, null, -1);
				return;
			}
			const dark = this.tintBlack ? pose.darkColor : null;
			const e = this.vectorEntry(RenderSnapshot.CLIP_SOURCE, slot, pose, attachment, light.r * color.r, light.g * color.g,
				light.b * color.b, light.a * color.a, dark, -1);
			if (dark != null) {
				const g = this.geometry;
				const d = this.entries[e + RenderSnapshot.ENTRY_STATE] + RenderSnapshot.VECTOR_STATE_DARK;
				g[d] = dark.r * color.r;
				g[d + 1] = dark.g * color.g;
				g[d + 2] = dark.b * color.b;
			}
			if (groups != null) this.entries[e + RenderSnapshot.ENTRY_TINT] = this.foldTint(groups, fold);
			return;
		}
		const offset = this.geometrySize;
		let count: number;
		let color: Color;
		let texture: Texture | null;
		let sourceUvs: NumberArrayLike;
		let sourceIndices: ArrayLike<number>;
		if (attachment instanceof RegionAttachment) {
			const sequence = attachment.sequence;
			const index = sequence.resolveIndex(pose);
			count = 8;
			let vertices = this.geometry;
			if (vertices.length < offset + 8) this.geometry = vertices = Utils.grow(vertices, offset, 8);
			this.geometrySize = offset + 8;
			attachment.computeWorldVertices(slot, sequence.getOffsets(index), vertices, offset);
			color = attachment.color;
			texture = this.clipSourceTexture(slot, attachment, sequence.getRegion(index));
			sourceUvs = sequence.getUVs(index);
			sourceIndices = RegionAttachment.QUAD_TRIANGLES;
		} else {
			const mesh = attachment as MeshAttachment;
			count = mesh.worldVerticesLength;
			let vertices = this.geometry;
			if (vertices.length < offset + count) this.geometry = vertices = Utils.grow(vertices, offset, count);
			this.geometrySize = offset + count;
			// biome-ignore lint/style/noNonNullAssertion: recording a skeleton
			mesh.computeWorldVertices(this.skeleton!, slot, vertices, offset);
			const sequence = mesh.sequence;
			const index = sequence.resolveIndex(pose);
			color = mesh.color;
			texture = this.clipSourceTexture(slot, mesh, sequence.getRegion(index));
			sourceUvs = sequence.getUVs(index);
			sourceIndices = mesh.triangles;
		}
		const i = this.entry(RenderSnapshot.CLIP_SOURCE), c = this.addColor();
		const entries = this.entries;
		entries[i + RenderSnapshot.ENTRY_OFFSET] = offset;
		entries[i + RenderSnapshot.ENTRY_COUNT] = count;
		entries[i + RenderSnapshot.ENTRY_UVS] = this.addArrays(sourceUvs, sourceIndices);
		entries[i + RenderSnapshot.ENTRY_COLOR] = c;
		entries[i + RenderSnapshot.ENTRY_INDEX_COUNT] = sourceIndices.length;
		if (luminance) {
			const alpha = light.a * color.a * 255, multiplier = this.pmaColors ? alpha : 255;
			const r = color.r * multiplier, g = color.g * multiplier, b = color.b * multiplier;
			this.colors[c] = MathUtils.rgba(r * light.r, g * light.g, b * light.b, alpha);
			const dark = this.tintBlack ? pose.darkColor : null;
			this.darkColors[c] = dark == null ? 0 : MathUtils.rgba(r * dark.r, g * dark.g, b * dark.b, 0);
			if (groups != null) entries[i + RenderSnapshot.ENTRY_TINT] = this.foldTint(groups, fold);
		} else {
			const alpha = light.a * color.a * groupAlpha;
			this.colors[c] = 0xffffff00 | MathUtils.pack255(alpha);
			this.darkColors[c] = 0;
		}
		this.addObjects(attachment, texture);
	}

	/** The alpha product of the groups from `fold` on. */
	private foldAlpha (groups: GroupData[], fold: number): number {
		// biome-ignore lint/style/noNonNullAssertion: recording a skeleton
		const skeletonGroups = this.skeleton!.groups;
		let alpha = 1;
		for (let i = fold, n = groups.length; i < n; i++)
			alpha *= skeletonGroups[groups[i].index].appliedPose.color.a;
		return alpha;
	}

	/** Appends the uncombined tint state of the groups from `fold` on.
	 * @return The offset, or -1 for identity. */
	private foldTint (groups: GroupData[], fold: number): number {
		// biome-ignore lint/style/noNonNullAssertion: recording a skeleton
		const skeletonGroups = this.skeleton!.groups;
		let mulR = 1, mulG = 1, mulB = 1, addR = 0, addG = 0, addB = 0, alpha = 1;
		let tinted = false;
		for (let i = fold, n = groups.length; i < n; i++) { // Outer to inner, as pushGroup.
			const pose = skeletonGroups[groups[i].index].appliedPose;
			const color = pose.color, darkColor = this.tintBlack ? pose.darkColor : null;
			const lr = color.r, lg = color.g, lb = color.b, la = color.a;
			let dr = 0, dg = 0, db = 0;
			if (darkColor != null) {
				dr = darkColor.r;
				dg = darkColor.g;
				db = darkColor.b;
			}
			if (la === 1 && lr === 1 && lg === 1 && lb === 1 && dr === 0 && dg === 0 && db === 0) continue;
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
		const offset = this.geometrySize;
		let g = this.geometry;
		if (g.length < offset + RenderSnapshot.TINT_SIZE) this.geometry = g = Utils.grow(g, offset, RenderSnapshot.TINT_SIZE);
		this.geometrySize = offset + RenderSnapshot.TINT_SIZE;
		g[offset + RenderSnapshot.TINT_MUL] = mulR;
		g[offset + RenderSnapshot.TINT_MUL + 1] = mulG;
		g[offset + RenderSnapshot.TINT_MUL + 2] = mulB;
		g[offset + RenderSnapshot.TINT_ADD] = addR;
		g[offset + RenderSnapshot.TINT_ADD + 1] = addG;
		g[offset + RenderSnapshot.TINT_ADD + 2] = addB;
		g[offset + RenderSnapshot.TINT_ALPHA] = alpha;
		g.fill(1, offset + RenderSnapshot.TINT_MARKER, offset + RenderSnapshot.TINT_SIZE);
		return offset;
	}

	/** The lazily interned tint state offset, or -1 for identity.
	 * @internal */
	tintState (): number {
		const size = this.stackIntsSize;
		if (size === 0) return -1;
		const level = size - STACK_SIZE;
		const ints = this.stackInts;
		let offset = ints[level + STACK_TINT];
		if (offset !== -2) return offset;
		const state = this.stackFloats;
		const f = this.stackFloatsSize - RenderSnapshot.TINT_SIZE;
		const TINT_MUL = RenderSnapshot.TINT_MUL, TINT_ADD = RenderSnapshot.TINT_ADD, TINT_MARKER = RenderSnapshot.TINT_MARKER;
		offset = -1;
		if (state[f + TINT_MUL] !== 1 || state[f + TINT_MUL + 1] !== 1 || state[f + TINT_MUL + 2] !== 1 //
			|| state[f + TINT_ADD] !== 0 || state[f + TINT_ADD + 1] !== 0 || state[f + TINT_ADD + 2] !== 0 //
			|| state[f + RenderSnapshot.TINT_ALPHA] !== 1 //
			|| state[f + TINT_MARKER] !== 1 || state[f + TINT_MARKER + 1] !== 1 || state[f + TINT_MARKER + 2] !== 1
			|| state[f + TINT_MARKER + 3] !== 1) {
			offset = this.geometrySize;
			if (this.geometry.length < offset + RenderSnapshot.TINT_SIZE)
				this.geometry = Utils.grow(this.geometry, offset, RenderSnapshot.TINT_SIZE);
			this.geometry.set(state.subarray(f, f + RenderSnapshot.TINT_SIZE), offset);
			this.geometrySize = offset + RenderSnapshot.TINT_SIZE;
		}
		ints[level + STACK_TINT] = offset;
		return offset;
	}

	private clipRef (): number {
		const size = this.stackIntsSize;
		return size === 0 ? -1 : this.stackInts[size - STACK_SIZE + STACK_CLIP];
	}

	private vectorDraw (slot: Slot, pose: SlotPose, shape: ShapeAttachment, hasGroups: boolean) {
		// biome-ignore lint/style/noNonNullAssertion: recording a skeleton
		const skeletonColor = this.skeleton!.color, lightColor = pose.color, color = shape.color;
		let blend = this.slotBlend(slot, null);
		if (blend === -1) return;
		let layer = -1;
		if (blend >= BlendMode.DarkerColor) {
			layer = this.beginLayer(slot.appliedPose, blend, this.lastTint = this.tintState(), this.clipRef());
			blend = BlendMode.Normal;
		}
		const e = this.vectorEntry(RenderSnapshot.VECTOR, slot, pose, shape, //
			color.r * lightColor.r * skeletonColor.r, //
			color.g * lightColor.g * skeletonColor.g, //
			color.b * lightColor.b * skeletonColor.b, //
			color.a * lightColor.a * skeletonColor.a, this.tintBlack ? pose.darkColor : null, blend);
		const entries = this.entries;
		entries[e + RenderSnapshot.ENTRY_BLEND] = blend;
		entries[e + RenderSnapshot.ENTRY_FLAGS] |= this.additive << RenderSnapshot.VECTOR_ADDITIVE_SHIFT;
		if (layer === -1) { // Else the layer's composite has them.
			entries[e + RenderSnapshot.ENTRY_TINT] = this.lastTint = this.tintState();
			entries[e + RenderSnapshot.ENTRY_CLIP] = this.clipRef();
		}
		entries[e + RenderSnapshot.ENTRY_SCISSOR] = this.scissor;
		if (hasGroups) this.shapeBounds(slot, shape, e, layer); // A layer is always in a group.
		if (layer !== -1) this.endLayer(layer);
	}

	/** The blend mode ordinal a slot's draw records: a special mode when the draw is a layer, else a supported simple mode, or -1
	 * to not draw. */
	private slotBlend (slot: Slot, texture: Texture | null): number {
		this.additive = 0;
		const pose = slot.appliedPose;
		let blend = this.blend(slot, texture, pose.blendMode);
		if (blend === BlendMode.Normal) {
			if (this.stackIntsSize === 0) return BlendMode.Normal;
			blend = this.stackInts[this.stackIntsSize - STACK_SIZE + STACK_BLEND];
			if (blend === BlendMode.Additive) this.additive = this.stackInts[this.stackIntsSize - STACK_SIZE + STACK_ADDITIVE];
			return blend;
		}
		if (blend < BlendMode.DarkerColor) {
			blend = this.supported(blend);
			if (blend === BlendMode.Additive && (this.additive = amount(pose.blendAmount)) === 0) blend = BlendMode.Normal;
			return blend;
		}
		if (blend >= BlendMode.Hidden) return -1;
		if (this.combinedGroups && (this.blendModes & 1 << blend) !== 0 && this.parentScope() !== -1) {
			this.fill = BlendMode.hasAmount(blend) ? amount(pose.blendAmount) : 255;
			return blend;
		}
		this.unsupportedSpecial(blend);
		const fallback = this.fallback(pose, true);
		if (fallback === BlendMode.Hidden) return -1;
		if (fallback === BlendMode.Additive) this.additive = 255;
		return fallback;
	}

	/** Counts as omitted only when the backend is the reason. */
	private unsupportedSpecial (blend: number) {
		if (!this.combinedGroups || (this.blendModes & 1 << blend) === 0) this.omitted = true;
		if (RenderSettings.RENDER_METRICS) this.metrics.unsupportedBlends++;
	}

	private fallback (pose: BlendPose, used: boolean): number {
		const fallback = pose.blendFallback;
		if (fallback === BlendMode.Hidden || (this.blendModes & 1 << fallback) !== 0) return fallback;
		if (used) this.omitted = true;
		return BlendMode.Normal;
	}

	/** The innermost open scope, or -1. */
	private parentScope (): number {
		return this.innerBounds === -1 ? -1 : (this.innerBounds >> 2) * RenderSnapshot.SCOPE_SIZE;
	}

	/** Begins a scope of the next draw alone. Its composite takes the tint fold and clip the draw would have had.
	 * @param tint The draw's tint state offset, or -1. */
	private beginLayer (pose: SlotPose, blend: number, tint: number, clip: number): number {
		const colorOffset = this.geometrySize, scope = this.scopes.size;
		const e = this.entry(RenderSnapshot.SCOPE);
		this.entries[e + RenderSnapshot.ENTRY_SCOPE] = scope;
		let g = this.geometry;
		if (g.length < colorOffset + 7) this.geometry = g = Utils.grow(g, colorOffset, 7);
		this.geometrySize = colorOffset + 7;
		if (tint === -1) {
			g[colorOffset] = 1;
			g[colorOffset + 1] = 1;
			g[colorOffset + 2] = 1;
			g[colorOffset + 3] = 1;
			g[colorOffset + 4] = 0;
			g[colorOffset + 5] = 0;
			g[colorOffset + 6] = 0;
		} else {
			const addR = g[tint + RenderSnapshot.TINT_ADD], addG = g[tint + RenderSnapshot.TINT_ADD + 1];
			const addB = g[tint + RenderSnapshot.TINT_ADD + 2];
			g[colorOffset] = g[tint + RenderSnapshot.TINT_MUL] + addR;
			g[colorOffset + 1] = g[tint + RenderSnapshot.TINT_MUL + 1] + addG;
			g[colorOffset + 2] = g[tint + RenderSnapshot.TINT_MUL + 2] + addB;
			g[colorOffset + 3] = g[tint + RenderSnapshot.TINT_ALPHA];
			g[colorOffset + 4] = addR;
			g[colorOffset + 5] = addG;
			g[colorOffset + 6] = addB;
		}
		const fallback = this.fallback(pose, false);
		this.scopes.add(this.parentScope(), clip, colorOffset, this.drawIndex);
		this.scopes.add(blend, fallback, pose.blendSpill ? 1 : 0, this.fill);
		this.scopeBounds.add(FLOAT_MAX, FLOAT_MAX, -FLOAT_MAX, -FLOAT_MAX);
		return scope;
	}

	/** Sets a layer's bounds to {@link drawBounds}, which its draw set: the group the layer blends with collects bounds. */
	private layerBounds (scope: number) {
		this.scopeBounds.items.set(this.drawBounds, (scope / RenderSnapshot.SCOPE_SIZE) << 2);
	}

	private endLayer (scope: number) {
		const e = this.entry(RenderSnapshot.SCOPE_END);
		this.entries[e + RenderSnapshot.ENTRY_SCOPE] = scope;
	}

	/** @param blend The entry's blend mode, -1 to record no style blend modes. */
	private vectorEntry (type: number, slot: Slot, pose: SlotPose, shape: ShapeAttachment, lightR: number, lightG: number,
		lightB: number, lightA: number, darkColor: Color | null, blend: number): number {
		// biome-ignore lint/style/noNonNullAssertion: recording a skeleton
		const skeleton = this.skeleton!;
		const bone = slot.bone.appliedPose;
		let flags = 0, pointsOffset = -1, pointsCount = 0, rigidCount = 0;
		const count = shape.worldVerticesLength, split = shape.unweightedVertexCount;
		const splitContours = shape.splitContours;
		const deform = pose.deform;
		if (deform.length === 0 && split >= shape.controlLength && splitContours == null) {
			flags |= RenderSnapshot.VECTOR_FLAG_STATIC;
			if (split < count) {
				flags |= RenderSnapshot.VECTOR_FLAG_ANCHORS;
				pointsCount = count - split;
				pointsOffset = this.geometrySize;
				let vertices = this.geometry;
				if (vertices.length < pointsOffset + pointsCount) this.geometry = vertices = Utils.grow(vertices, pointsOffset, pointsCount);
				this.geometrySize = pointsOffset + pointsCount;
				shape.computeWorldVertices(this.locals(bone, shape), slot, split, pointsCount, vertices, pointsOffset);
			}
		} else {
			if (splitContours != null) flags |= RenderSnapshot.VECTOR_FLAG_SPLIT;
			pointsCount = count;
			pointsOffset = this.geometrySize;
			let vertices = this.geometry;
			if (vertices.length < pointsOffset + pointsCount) this.geometry = vertices = Utils.grow(vertices, pointsOffset, pointsCount);
			this.geometrySize = pointsOffset + pointsCount;
			const source = deform.length > 0 ? deform : shape.vertices;
			for (let i = 0; i < split; i++)
				vertices[pointsOffset + i] = source[i];
			if (deform.length === 0 && (rigidCount = shape.getRigidStyleCount()) > 0) {
				flags |= RenderSnapshot.VECTOR_FLAG_RIGID;
				this.computeNonRigid(bone, shape, pointsOffset, split, count);
			} else if (split < count) //
				shape.computeWorldVertices(this.locals(bone, shape), slot, split, count - split, vertices, pointsOffset + split);
		}
		const blends = blend !== -1 && shape.getStyleBlends() ? shape.styles.length : 0;
		const state = this.geometrySize, transform = state + RenderSnapshot.VECTOR_STATE_TRANSFORM;
		const light = state + RenderSnapshot.VECTOR_STATE_LIGHT, dark = state + RenderSnapshot.VECTOR_STATE_DARK;
		const stateSize = RenderSnapshot.VECTOR_STATE_SIZE + rigidCount * 6 + blends;
		let g = this.geometry;
		if (g.length < state + stateSize) this.geometry = g = Utils.grow(g, state, stateSize);
		this.geometrySize = state + stateSize;
		g[transform] = bone.a;
		g[transform + 1] = bone.b;
		g[transform + 2] = bone.c;
		g[transform + 3] = bone.d;
		g[transform + 4] = bone.worldX;
		g[transform + 5] = bone.worldY;
		g[light] = lightR;
		g[light + 1] = lightG;
		g[light + 2] = lightB;
		g[light + 3] = lightA;
		if (darkColor == null) {
			g[dark] = 0;
			g[dark + 1] = 0;
			g[dark + 2] = 0;
		} else {
			flags |= RenderSnapshot.VECTOR_FLAG_DARK;
			const skeletonColor = skeleton.color, color = shape.color;
			g[dark] = darkColor.r * skeletonColor.r * color.r;
			g[dark + 1] = darkColor.g * skeletonColor.g * color.g;
			g[dark + 2] = darkColor.b * skeletonColor.b * color.b;
		}
		if (rigidCount > 0) {
			const bones = skeleton.bones;
			const styles = shape.styles;
			for (let i = 0, o = state + RenderSnapshot.VECTOR_STATE_RIGID, end = o + rigidCount * 6; o < end; i++) {
				const index = styles[i].getBone();
				if (index < 0) continue;
				const rigid = bones[index].appliedPose;
				g[o] = rigid.a;
				g[o + 1] = rigid.b;
				g[o + 2] = rigid.c;
				g[o + 3] = rigid.d;
				g[o + 4] = rigid.worldX;
				g[o + 5] = rigid.worldY;
				o += 6;
			}
		}
		if (blends > 0) {
			flags |= RenderSnapshot.VECTOR_FLAG_BLENDS;
			const styles = shape.styles;
			for (let i = 0, o = state + RenderSnapshot.VECTOR_STATE_RIGID + rigidCount * 6; i < blends; i++) {
				const mode = styles[i].getBlend();
				g[o + i] = mode == null ? blend : this.supported(this.blend(slot, null, mode));
			}
		}
		flags = this.vectorFlags(slot, shape, type, flags, state);

		// biome-ignore lint/style/noNonNullAssertion: a shape's pose has a block
		const block = pose.block!, setup = shape.getSetupBlock();
		let blockOffset = -1;
		const blockLength = setup.length; // The pose block may be larger.
		if (block !== setup) {
			blockOffset = this.geometrySize;
			if (this.geometry.length < blockOffset + blockLength) this.geometry = Utils.grow(this.geometry, blockOffset, blockLength);
			const target = this.geometry;
			for (let i = 0; i < blockLength; i++)
				target[blockOffset + i] = block[i];
			this.geometrySize = blockOffset + blockLength;
		}

		const e = this.entry(type);
		const entries = this.entries;
		entries[e + RenderSnapshot.ENTRY_OFFSET] = pointsOffset;
		entries[e + RenderSnapshot.ENTRY_COUNT] = pointsCount;
		entries[e + RenderSnapshot.ENTRY_STATE] = state;
		entries[e + RenderSnapshot.ENTRY_FLAGS] = flags;
		entries[e + RenderSnapshot.ENTRY_BLOCK] = blockOffset;
		entries[e + RenderSnapshot.ENTRY_BLOCK_LENGTH] = blockLength;
		this.addObject(shape);
		this.vectorCount++;
		return e;
	}

	private shapeEntry (shape: ShapeAttachment, transform: Affine2 | null, lightR: number, lightG: number, lightB: number,
		lightA: number) {
		let flags = RenderSnapshot.VECTOR_FLAG_STATIC, pointsOffset = -1, pointsCount = 0;
		if (shape.splitContours != null) {
			flags = RenderSnapshot.VECTOR_FLAG_SPLIT;
			pointsCount = shape.worldVerticesLength;
			pointsOffset = this.geometrySize;
			let vertices = this.geometry;
			if (vertices.length < pointsOffset + pointsCount) this.geometry = vertices = Utils.grow(vertices, pointsOffset, pointsCount);
			this.geometrySize = pointsOffset + pointsCount;
			const source = shape.vertices;
			for (let i = 0; i < pointsCount; i++)
				vertices[pointsOffset + i] = source[i];
		}
		const blends = shape.getStyleBlends() ? shape.styles.length : 0;
		const state = this.geometrySize, t = state + RenderSnapshot.VECTOR_STATE_TRANSFORM;
		const light = state + RenderSnapshot.VECTOR_STATE_LIGHT, dark = state + RenderSnapshot.VECTOR_STATE_DARK;
		const stateSize = RenderSnapshot.VECTOR_STATE_SIZE + blends;
		let g = this.geometry;
		if (g.length < state + stateSize) this.geometry = g = Utils.grow(g, state, stateSize);
		this.geometrySize = state + stateSize;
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
			flags |= RenderSnapshot.VECTOR_FLAG_BLENDS;
			const styles = shape.styles;
			for (let i = 0, o = state + RenderSnapshot.VECTOR_STATE_RIGID; i < blends; i++) {
				const mode = styles[i].getBlend();
				g[o + i] = mode == null ? BlendMode.Normal : this.supported(mode);
			}
		}

		const e = this.entry(RenderSnapshot.VECTOR);
		const entries = this.entries;
		entries[e + RenderSnapshot.ENTRY_OFFSET] = pointsOffset;
		entries[e + RenderSnapshot.ENTRY_COUNT] = pointsCount;
		entries[e + RenderSnapshot.ENTRY_BLEND] = BlendMode.Normal;
		entries[e + RenderSnapshot.ENTRY_STATE] = state;
		entries[e + RenderSnapshot.ENTRY_FLAGS] = flags;
		entries[e + RenderSnapshot.ENTRY_BLOCK] = -1;
		entries[e + RenderSnapshot.ENTRY_BLOCK_LENGTH] = shape.getSetupBlock().length;
		this.addObject(shape);
		this.vectorCount++;
	}

	/** Transforms the weighted values by their bones without deform, except the controls of rigid contours. */
	private computeNonRigid (bone: BonePose, shape: ShapeAttachment, offset: number, split: number, count: number) {
		const bones = this.locals(bone, shape);
		const contours = shape.getContours(), rigid = shape.rigidContours, offsets = shape.getWeightedOffsets();
		const n = contours.length, rigidCount = rigid == null ? 0 : rigid.length, controlLength = shape.controlLength;
		for (let c = 0, r = 0; ;) {
			// biome-ignore lint/style/noNonNullAssertion: rigidCount is 0 without rigid contours
			while (r < rigidCount && rigid![r] === c) {
				r++;
				c++;
			}
			// biome-ignore lint/style/noNonNullAssertion: rigidCount is 0 without rigid contours
			const next = r < rigidCount ? rigid![r] : n;
			const start = Math.max(c < n ? contours[c] >> 1 : controlLength, split), end = next < n ? contours[next] >> 1 : count;
			if (start < end)
				shape.computeWeightedVertices(bones, offsets[c << 1], offsets[(c << 1) + 1], end - start, this.geometry, offset + start);
			if (next === n) break;
			c = next;
		}
	}

	private locals (slotBone: BonePose, shape: ShapeAttachment): Bone[] {
		// biome-ignore lint/style/noNonNullAssertion: recording a skeleton
		const bones = this.skeleton!.bones;
		let locals = this.localBones;
		const boneCount = bones.length;
		if (locals.length < boneCount) {
			const start = locals.length;
			locals = this.localBones = locals.concat(new Array<Bone>(boneCount - start));
			const data = new BoneData(0, "local", null);
			for (let i = start; i < boneCount; i++)
				locals[i] = new Bone(data, null);
		}
		const a = slotBone.a, b = slotBone.b, c = slotBone.c, d = slotBone.d, id = 1 / (a * d - b * c);
		const la = d * id, lb = -b * id, lc = -c * id, ld = a * id, x = slotBone.worldX, y = slotBone.worldY;
		const distinct = shape.getDistinctBones();
		for (let i = 0, n = distinct.length; i < n; i++) {
			const index = distinct[i];
			const world = bones[index].appliedPose, local = locals[index].appliedPose;
			const wa = world.a, wb = world.b, wc = world.c, wd = world.d;
			const wx = world.worldX - x, wy = world.worldY - y;
			local.a = la * wa + lb * wc;
			local.b = la * wb + lb * wd;
			local.c = lc * wa + ld * wc;
			local.d = lc * wb + ld * wd;
			local.worldX = la * wx + lb * wy;
			local.worldY = lc * wx + ld * wy;
		}
		return locals;
	}

	private rasterDraw (offset: number, count: number, slot: Slot, attachment: Attachment, color: Color, texture: Texture | null,
		sourceUvs: NumberArrayLike, sourceIndices: ArrayLike<number>) {
		let blend = this.slotBlend(slot, texture);
		if (blend === -1) return;
		if (blend === BlendMode.Additive && this.darkAdditive) blend = BlendMode.Normal;
		let tint = this.lastTint = this.rasterTint(slot, texture), clip = this.clipRef(), layer = -1;
		if (blend >= BlendMode.DarkerColor) {
			layer = this.beginLayer(slot.appliedPose, blend, tint, clip);
			this.layerBounds(layer);
			blend = BlendMode.Normal;
			tint = clip = -1;
		}
		const i = this.entry(RenderSnapshot.RASTER), colorIndex = this.addColor();
		const entries = this.entries;
		entries[i + RenderSnapshot.ENTRY_OFFSET] = offset;
		entries[i + RenderSnapshot.ENTRY_COUNT] = count;
		entries[i + RenderSnapshot.ENTRY_BLEND] = blend;
		entries[i + RenderSnapshot.ENTRY_UVS] = this.addArrays(sourceUvs, sourceIndices);
		entries[i + RenderSnapshot.ENTRY_COLOR] = colorIndex;
		entries[i + RenderSnapshot.ENTRY_INDEX_COUNT] = sourceIndices.length;
		entries[i + RenderSnapshot.ENTRY_TINT] = tint;
		entries[i + RenderSnapshot.ENTRY_CLIP] = clip;
		entries[i + RenderSnapshot.ENTRY_SCISSOR] = this.scissor;

		this.rasterColors(slot, attachment, color, texture, colorIndex);
		if (this.pmaColors) this.darkColors[colorIndex] |= this.additive;
		this.addObjects(attachment, texture);
		if (layer !== -1) this.endLayer(layer);
	}

	/** Sets {@link drawBounds} to the bounds of world vertices in the geometry. */
	private vertexBounds (offset: number, count: number) {
		const vertices = this.geometry;
		let minX = FLOAT_MAX, minY = FLOAT_MAX, maxX = -FLOAT_MAX, maxY = -FLOAT_MAX;
		for (let v = offset, vn = offset + count; v < vn; v += 2) {
			const x = vertices[v], y = vertices[v + 1];
			if (x < minX) minX = x;
			if (x > maxX) maxX = x;
			if (y < minY) minY = y;
			if (y > maxY) maxY = y;
		}
		const t = this.transform;
		if (t != null) {
			const x = (minX + maxX) * 0.5, y = (minY + maxY) * 0.5, w = maxX - x, h = maxY - y;
			const cx = t.m00 * x + t.m01 * y + t.m02, cy = t.m10 * x + t.m11 * y + t.m12;
			const ex = Math.abs(t.m00) * w + Math.abs(t.m01) * h, ey = Math.abs(t.m10) * w + Math.abs(t.m11) * h;
			minX = cx - ex;
			minY = cy - ey;
			maxX = cx + ex;
			maxY = cy + ey;
		}
		const bounds = this.drawBounds;
		bounds[0] = minX;
		bounds[1] = minY;
		bounds[2] = maxX;
		bounds[3] = maxY;
	}

	/** @internal */
	rasterColors (slot: Slot, attachment: Attachment, color: Color, texture: Texture | null, index: number) {
		// biome-ignore lint/style/noNonNullAssertion: recording a skeleton
		const skeletonColor = this.skeleton!.color, lightColor = slot.appliedPose.color;
		const alpha = skeletonColor.a * lightColor.a * color.a * 255;
		const multiplier = this.pmaColors ? alpha : 255;
		const r = color.r * skeletonColor.r * multiplier;
		const g = color.g * skeletonColor.g * multiplier;
		const b = color.b * skeletonColor.b * multiplier;
		const lr = r * lightColor.r, lg = g * lightColor.g, lb = b * lightColor.b;
		let dr = 0, dg = 0, db = 0;
		const darkColor = this.tintBlack ? slot.appliedPose.darkColor : null;
		if (darkColor != null) {
			dr = r * darkColor.r;
			dg = g * darkColor.g;
			db = b * darkColor.b;
		}
		this.colors[index] = MathUtils.rgba(lr, lg, lb, alpha);
		this.darkColors[index] = MathUtils.rgba(dr, dg, db, 0);
	}

	private addArrays (uvs: NumberArrayLike, indices: ArrayLike<number>): number {
		const index = this.uvsSize;
		this.uvs[index] = uvs;
		this.indices[index] = indices;
		this.uvsSize = index + 1;
		return index;
	}

	private addObject (object: unknown) {
		this.objects[this.objectsSize++] = object;
	}

	private addObjects (first: unknown, second: unknown) {
		const index = this.objectsSize;
		this.objects[index] = first;
		this.objects[index + 1] = second;
		this.objectsSize = index + 2;
	}

	private addColor (): number {
		const index = this.colorsSize;
		if (this.colors.length < index + 1) this.colors = Utils.grow(this.colors, index, 1);
		if (this.darkColors.length < index + 1) this.darkColors = Utils.grow(this.darkColors, index, 1);
		this.colorsSize = index + 1;
		return index;
	}

	// Inline or do not port:

	/** @internal */
	active (slot: Slot): boolean {
		return slot.bone.active;
	}

	/** The slot's attachment to record, or null to skip the slot. A hidden slot records only attachments that don't draw.
	 * @internal */
	attachment (slot: Slot, pose: SlotPose): Attachment | null {
		const attachment = pose.attachment;
		const hidden = pose.blendMode === BlendMode.Hidden;
		if (attachment instanceof RegionAttachment || attachment instanceof MeshAttachment || attachment instanceof ShapeAttachment)
			return hidden || attachment.color.a === 0 ? null : attachment;
		return attachment;
	}

	/** @internal */
	startsPolygonClip (slot: Slot, attachment: ClippingAttachment): boolean {
		return true;
	}

	/** @internal */
	texture (slot: Slot, attachment: Attachment, region: TextureRegion | null): Texture | null {
		// biome-ignore lint/style/noNonNullAssertion: rendered attachments have regions
		return region!.texture;
	}

	/** @internal */
	clipSourceTexture (slot: Slot, attachment: Attachment, region: TextureRegion | null): Texture | null {
		return this.texture(slot, attachment, region);
	}

	private supported (blend: number): number {
		if ((this.blendModes & 1 << blend) !== 0) return blend;
		this.omitted = true;
		if (RenderSettings.RENDER_METRICS) this.metrics.unsupportedBlends++;
		return BlendMode.Normal;
	}

	/** @param texture Null for vector shapes.
	 * @param blend The slot's blend mode, or a style's.
	 * @internal */
	blend (slot: Slot, texture: Texture | null, blend: BlendMode): number {
		return blend;
	}

	/** @param blend The group's blend mode. Hidden doesn't draw the group's members unless another ordinal is returned.
	 * @internal */
	groupBlend (group: GroupData, blend: BlendMode): number {
		return blend;
	}

	/** The tint state offset for a raster draw, or -1 to bypass the uncombined group fold.
	 * @internal */
	rasterTint (slot: Slot, texture: Texture | null): number {
		return this.tintState();
	}

	/** Adjusts flags once per recorded shape, whose {@link geometry} state is at `state`.
	 * @param type {@link VECTOR} or {@link CLIP_SOURCE}.
	 * @internal */
	vectorFlags (slot: Slot, shape: ShapeAttachment, type: number, flags: number, state: number): number {
		return flags;
	}
}

function amount (value: number): number {
	return value <= 0 ? 0 : value >= 1 ? 255 : (value * 255 + 0.5) | 0;
}

function groupsOf (slot: Slot, attachment: Attachment): GroupData[] {
	const groups = attachment.groups;
	return groups != null ? groups : slot.data.groups;
}

function transformMatrix (t: Affine2, g: Float32Array, o: number) {
	const ta = t.m00, tb = t.m01, tc = t.m10, td = t.m11;
	const a = g[o], b = g[o + 1], c = g[o + 2], d = g[o + 3], x = g[o + 4], y = g[o + 5];
	g[o] = ta * a + tb * c;
	g[o + 1] = ta * b + tb * d;
	g[o + 2] = tc * a + td * c;
	g[o + 3] = tc * b + td * d;
	g[o + 4] = ta * x + tb * y + t.m02;
	g[o + 5] = tc * x + td * y + t.m12;
}

function transformPoints (t: Affine2, g: Float32Array, o: number, count: number) {
	const a = t.m00, b = t.m01, c = t.m10, d = t.m11, tx = t.m02, ty = t.m12;
	for (const n = o + count; o < n; o += 2) {
		const x = g[o], y = g[o + 1];
		g[o] = a * x + b * y + tx;
		g[o + 1] = c * x + d * y + ty;
	}
}
