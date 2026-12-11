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
import { FloatArray, IntArray } from "../Arrays.js";
import type { ClippingAttachment } from "../attachments/ClippingAttachment.js";
import { BlendMode } from "../BlendMode.js";
import { Matrix4 } from "../Matrix4.js";
import type { Skeleton } from "../Skeleton.js";
import { SkeletonClipper, Visibility } from "../SkeletonClipper.js";
import type { SlotData } from "../SlotData.js";
import { type Color, type NumberArrayLike, Utils } from "../Utils.js";
import type { BinCache } from "../vector/BinCache.js";
import { PathEmitter } from "../vector/PathEmitter.js";
import { ShapeAttachment } from "../vector/ShapeAttachment.js";
import { ShapeCompiler } from "../vector/ShapeCompiler.js";
import { SlabEmitter } from "../vector/SlabEmitter.js";
import { Style } from "../vector/Style.js";
import { Capabilities } from "./Capabilities.js";
import { CommandWriter } from "./CommandWriter.js";
import type { Metrics } from "./Metrics.js";
import { Groups, PathFeathers, PolygonClips, type RenderConfig, Shapes } from "./RenderConfig.js";
import { RenderCommands } from "./RenderCommands.js";
import { RenderPlan } from "./RenderPlan.js";
import { RenderResources } from "./RenderResources.js";
import type { RenderSettings } from "./RenderSettings.js";
import { RenderSnapshot } from "./RenderSnapshot.js";
import { ResourceWriter } from "./ResourceWriter.js";
import { Vertices } from "./Vertices.js";

const INT_MAX = 2147483647;
const BLEND_NORMAL = BlendMode.Normal, BLEND_ADDITIVE = BlendMode.Additive, BLEND_DARKEN = BlendMode.Darken;
const BLEND_LIGHTEN = BlendMode.Lighten, BLEND_DARKER_COLOR = BlendMode.DarkerColor;
const {
	PASS_BEGIN, PASS_END, PASS_TARGET, PASS_LOAD, PASS_REGION, TARGET_HOST, LOAD, RUN_END, RUN_MARKER, GROUP_BEGIN, GROUP_CLIP,
	GROUP_END, GROUP_BOUNDS, GROUP_COLOR, GROUP_BLEND, GROUP_AMOUNT, GROUP_CLIP_INVERSE, GROUP_CLIP_COUNT, GROUP_CLIP_LUMINANCE,
	GROUP_CLIP_REMAP, CLIP_PATH_PUSH, CLIP_PATH_POP, CLIP_PATH_PATH, CLIP_PATH_INVERSE, PATH_LINES, DRAW, DRAW_SIZE, DRAW_STATE,
	DRAW_TEXTURE, DRAW_GEOMETRY, DRAW_ORDER, GEOMETRY_RASTER, GEOMETRY_QUAD, RASTER_POSITIONS, RASTER_POSITION_OFFSET,
	RASTER_UVS, RASTER_UV_OFFSET, RASTER_INDICES, RASTER_INDEX_OFFSET, RASTER_INDEX_COUNT, RASTER_VERTEX_COUNT, RASTER_LIGHT,
	RASTER_DARK, QUAD_VALUES, QUAD_COUNT, QUAD_COLOR, STATE_CLIP, STATE_PAINT, NONE, SCISSOR_HOST, SCISSOR_OFF, SCISSOR_RECT,
	SCISSOR_HOST_RECT, SCISSOR_MASK, VIEWPORT_HOST, CULL_OFF, STENCIL_OFF, PROGRAM_RASTER, PROGRAM_COVERAGE, PROGRAM_COMPOSITE,
	PROGRAM_COMPOSITE_SCREEN, RASTER_GROUP_CLIP, RASTER_PREBLEND, COMPOSITE_PREBLEND, COMPOSITE_BACKDROP, BLEND_COVERAGE,
	BLEND_COVERAGE_INVERSE, BLEND_MULTIPLY_DST, BLEND_COMPOSITE, BLEND_BACKDROP, UNIFORM_CLIP_MAP, UNIFORM_TEXTURE_MAP,
	UNIFORM_FLAGS, CLIP_SOFTNESS_MIN, SECTION_SIZE, OBJECT_CLIP_POSITIONS, OBJECT_CLIP_UVS, OBJECT_CLIP_INDICES
} = RenderCommands;
const {
	RASTER, VECTOR, POLYGON_CLIP, POLYGON_CLIP_END, SEPARATOR, SCOPE, SCOPE_END, CLIP_SOURCE, ENTRY_SIZE, ENTRY_OBJECT,
	ENTRY_DRAW_ORDER, ENTRY_OFFSET, ENTRY_COUNT, ENTRY_BLEND, ENTRY_TINT, ENTRY_CLIP, ENTRY_UVS, ENTRY_COLOR, ENTRY_INDEX_COUNT,
	ENTRY_FLAGS, ENTRY_BLOCK, ENTRY_SCOPE, ENTRY_SCISSOR, VECTOR_FLAG_BLENDS, SCOPE_PARENT, SCOPE_CLIP, SCOPE_COLOR,
	SCOPE_DRAW_ORDER, SCOPE_BLEND, SCOPE_SPILL, SCOPE_AMOUNT, SCOPE_SIZE, CLIP_GROUP, CLIP_INVERSE, CLIP_PARENT, CLIP_ENTRY,
	CLIP_COUNT, CLIP_LUMINANCE, CLIP_REMAP, CLIP_SIZE
} = RenderSnapshot;
const { CLIP_PAGE_SIZE, BORDER, SCOPE_PAGE_WIDTH, SCOPE_PAGE_HEIGHT, SCOPE_PAGE_SIZE } = RenderPlan;

/** Emits skeleton and shape rendering plans as {@link RenderCommands} for a backend, retaining the resources they reference in
 * {@link RenderResources}. Without {@link Groups.Buffered} groups no resources are used.
 *
 * Per frame, {@link beginFrame}, then per recording {@link begin} and {@link record}s, then per plan {@link plan} and
 * {@link emit}, and {@link reset} once the backend consumed the sections and nothing references the product. A recording may be
 * planned again, eg for another view. Each record call appends a unit, a skeleton or a shape: plans cover ranges of units, and
 * budgets end a plan between units. {@link endRun} ends a run where the host draws its own content.
 *
 * The sections between resets are a product sharing pages and budgets. A section's draws may read data an earlier section
 * uploaded, and pages may grow: later uploads are supersets, and earlier sections' draws address a data page by its final rows. A
 * backend executes the product's uploads and producer passes in emission order, and may run every section's producer passes
 * before any main pass. An exception in {@link plan} or {@link emit} invalidates the product: {@link reset} before rendering
 * again.
 *
 * A compiler is used by one thread at a time, and another thread reads its product only after the compiler is done with it.
 * Compilers may run concurrently, only reading shared data (skeleton data, attachments, textures), and may share through a
 * {@link BinCache}. Budgets apply per compiler. */
export class RenderCompiler {
	/** @internal */
	readonly config: RenderConfig;
	/** @internal */
	readonly snapshot: RenderSnapshot;
	/** @internal */
	readonly renderPlan = new RenderPlan();
	/** @internal */
	readonly vector: SlabEmitter | null;
	/** @internal */
	readonly paths: PathEmitter | null;
	/** @internal */
	readonly commands = new CommandWriter();
	/** @internal */
	readonly resources: ResourceWriter;
	/** @internal */
	readonly metrics: Metrics;
	/** @internal */
	readonly clipper = new SkeletonClipper();
	private readonly groups: Groups;
	private readonly shapes: Shapes;
	private readonly buffered: boolean;
	private readonly shaders: boolean;
	private readonly linearColorSpace: boolean;
	private readonly pathClips: boolean;
	private readonly isViewDependent: boolean;
	private readonly maxRasterVertices: number;
	private readonly maxRasterFloats: number;

	private productOpen = false;
	private compiled = false;
	private pmaTextures = false;
	private nextPmaTextures: boolean;
	private nextPmaColors: boolean;
	private omitted = false;
	private millis = 0;
	private maxTargetBytes = 0;
	private targetUsed = 0;

	private readonly identity = new Matrix4();
	private clipGroupJob = -1;
	private clipGroupBlend = 0;
	private memberBlend = -1;
	private polygonEntry = -1;
	private polygonPath = -1;
	private scissorPushed = -1;
	private scissorPath = -1;
	private scissorPathOffset = -1;
	private clipPathPushed = false;
	private groupBounds: Int32Array = Utils.emptyi;
	private groupReach: Float32Array = Utils.emptyf;
	private groupDepth = 0;

	/** @internal */
	pageBuffers: Int32Array = Utils.emptyi;
	/** Per page, its scopes not yet composited. */
	private pageLeft: Int32Array = Utils.emptyi;
	private scopeCursors: Int32Array = Utils.emptyi;
	private scopeClips: Int32Array = Utils.emptyi;
	private scopeScissors: Int32Array = Utils.emptyi;
	private scopeBackdrops: Int32Array = Utils.emptyi;
	private clipPageLimits: Int32Array = Utils.emptyi;
	private readonly backdropPages = new IntArray(0);
	private readonly pendingScopes = new IntArray(0);
	private geometryObject = 0;
	private objectsStart = 0;
	private uvsStart = 0;
	private indicesStart = 0;
	private rasterPmaMode = 0;
	private white = -1;
	private readonly source = new Vertices();
	private readonly quadValues = new Float32Array(32);
	private readonly clipMap = new Float32Array(4);
	private remap: Int32Array = Utils.emptyi;
	private readonly splitPositions = new FloatArray(0);
	private readonly splitUvs = new FloatArray(0);
	private readonly splitIndices = new IntArray(0);
	private readonly sourceIndices = new IntArray(0);

	private passState = 0;
	private passX = 0;
	private passY = 0;
	private passWidth = 0;
	private passHeight = 0;
	private targetX = 0;
	private targetY = 0;
	private rasterState = 0;
	private rasterUniforms = 0;
	private rasterBlend = 0;
	private rasterPreblend = 0;
	private rasterJob = 0;
	private rasterClip = 0;
	private rasterScissor = 0;
	private scissorOffset = -1;
	private readonly scissorRectValues = new Int32Array(4);

	/** @param compilerIndex Selects the compiler's {@link RenderResources} id range, distinct per compiler a backend consumes.
	 * @param binCache Shares bin caches with other compilers constructed with it, null for private caches. Construct on the owner
	 *           thread while none of the shared bin cache's compilers are planning, which registers it.
	 * @param snapshot Internal: the snapshot to record into, for tests. Defaults to a new one.
	 * @param vector Internal: built from the same config, or null to create one. Used only with GPU shapes.
	 * @throws Error For an invalid config, or {@link Groups.Buffered} groups without capabilities. */
	constructor (config: RenderConfig, compilerIndex: number, binCache: BinCache | null = null, snapshot?: RenderSnapshot,
		vector?: SlabEmitter | null) {
		config.validate();
		this.config = config = config.copy();
		snapshot ??= new RenderSnapshot();
		this.snapshot = snapshot;
		const groups = this.groups = config.groups;
		const shapes = this.shapes = config.shapes;
		const buffered = this.buffered = groups === Groups.Buffered;
		const capabilities = config.capabilities;
		if (buffered && capabilities == null)
			throw new Error(`The config requires capabilities: ${Groups[groups].toUpperCase()}/${Shapes[shapes].toUpperCase()}`);
		this.shaders = config.shaders;
		this.linearColorSpace = config.linearColorSpace;
		const pathClips = this.pathClips = config.polygonClips === PolygonClips.Path;
		this.isViewDependent = config.viewDependent();
		this.maxRasterVertices = config.maxRasterVertices;
		this.maxRasterFloats = this.maxRasterVertices << 1;
		this.nextPmaTextures = config.pmaTextures;
		this.nextPmaColors = config.pmaColors;
		const metrics = this.metrics = snapshot.metrics;
		this.paths = shapes === Shapes.Paths ? new PathEmitter(metrics, config.pathFeathers === PathFeathers.Omit) : null;
		const resources = this.resources = new ResourceWriter(compilerIndex);
		if (shapes === Shapes.Gpu) {
			vector ??= new SlabEmitter(metrics, config, binCache); // Registers with the bin cache.
			resources._maxDataPageRows = config.maxDataPageRows();
		} else
			vector = null;
		this.vector = vector;

		snapshot.vector = vector != null || this.paths != null;
		// biome-ignore lint/style/noNonNullAssertion: GPU shapes require buffered groups, which require capabilities.
		snapshot.polygonShapes = vector != null ? capabilities!.clipTargets : pathClips;
		snapshot.scissorShapes = vector != null || pathClips;
		// biome-ignore-start lint/style/noNonNullAssertion: buffered groups require capabilities.
		snapshot.groupClips = buffered ? capabilities!.clipTargets : groups === Groups.Nested;
		snapshot.combinedGroups = buffered ? capabilities!.combinedGroups : groups === Groups.Nested;
		// biome-ignore-end lint/style/noNonNullAssertion: buffered groups require capabilities.
		snapshot.tintBlack = config.tintBlack;
		snapshot.darkAdditive = this.linearColorSpace;
		let blends = config.blendModes;
		if (capabilities != null) {
			if (!capabilities.blendMinMax) blends &= ~(1 << BLEND_DARKEN | 1 << BLEND_LIGHTEN);
			if (capabilities.maxFragmentSamplers < Capabilities.BACKDROP_SAMPLERS) blends &= (1 << BLEND_DARKER_COLOR) - 1;
			const plan = this.renderPlan;
			plan.maxClipPageSize = capabilities.maxClipPageSize;
			plan.maxScopeSize = capabilities.maxTextureSize;
			plan.r8Target = capabilities.r8Target;
			resources._r8Target = capabilities.r8Target;
		}
		snapshot.blendModes = blends;
	}

	/** Starts a frame.
	 * @param frameId The host's frame counter, shared by every compiler and recording in the frame.
	 * @param millis The wall clock for time based retention. */
	beginFrame (frameId: number, millis: number) {
		this.millis = millis;
		if (this.vector != null) this.vector.beginFrame(frameId, this.resources);
		if (this.paths != null) this.paths.beginFrame(frameId);
	}

	/** Starts a recording, discarding the previous one.
	 * @throws Error While sections reference the recording: {@link reset} first. */
	begin () {
		if (this.commands.sections.size > 0) throw new Error("Sections reference the recording, reset first.");
		const pmaTextures = this.nextPmaTextures;
		this.pmaTextures = pmaTextures;
		if (this.vector != null) this.vector.setPmaTextures(pmaTextures);
		this.snapshot.begin(this.nextPmaColors);
		this.commands.pmaColors = this.snapshot.pmaColors;
	}

	getPmaTextures (): boolean {
		return this.nextPmaTextures;
	}

	/** True if attachment and texture paint textures are premultiplied alpha, else the shaders premultiply after sampling, from
	 * the next {@link begin}. Default is {@link RenderConfig.pmaTextures}.
	 * @throws Error For true with {@link RenderConfig.linearColorSpace}. */
	setPmaTextures (pmaTextures: boolean) {
		if (this.linearColorSpace && pmaTextures) throw new Error("Linear color space requires straight alpha textures.");
		this.nextPmaTextures = pmaTextures;
	}

	getPmaColors (): boolean {
		return this.nextPmaColors;
	}

	/** True if light and dark colors are premultiplied alpha, from the next {@link begin}. Default is
	 * {@link RenderConfig.pmaColors}.
	 * @throws Error For false with {@link RenderConfig.shaders}. */
	setPmaColors (pmaColors: boolean) {
		if (this.shaders && !pmaColors) throw new Error("Shaders require PMA colors.");
		this.nextPmaColors = pmaColors;
	}

	/** Records the skeleton's current pose after the recorded units: its entries in draw order with their pose state frozen. A
	 * polygon clip the previous skeleton left open ends before them.
	 * @param transform Applied to the skeleton's world coordinates, so skeletons drawn with different transforms can render as one
	 *           plan, or null.
	 * @param separators Slots before which to record a separator, so each starts a run, even when the slot doesn't have an
	 *           attachment visible. */
	record (skeleton: Skeleton, transform: Affine2 | null = null, separators: SlotData[] | null = null) {
		this.snapshot.record(skeleton, transform, separators);
	}

	/** Records a shape without a skeleton after the recorded units, drawn with the transform in place of its slot bone's world
	 * transform. No scissor, group, or clip applies. The shape's blend is normal, its styles' blend modes apply.
	 *
	 * The transform and color are copied. The shape's vertices, contours, styles, paints, and setup block are read until
	 * {@link reset}, so the shape must not change until then. Call {@link ShapeAttachment.modified} before recording after a
	 * geometry edit. A shape recorded more than once draws the same geometry and style values with each record's transform and
	 * color.
	 * @param transform The whole local to world mapping. The transform doesn't scale world space strokes and feathers. Null for
	 *           identity.
	 * @param color Multiplies {@link ShapeAttachment.color}, null for white.
	 * @throws Error For a shape with {@link ShapeAttachment.bones | bones} (weights require a skeleton). */
	recordShape (shape: ShapeAttachment, transform: Affine2 | null = null, color: Color | null = null) {
		this.snapshot.recordShape(shape, transform, color);
	}

	/** Ends the run after the recorded units, so the host can draw its own content there: the run's {@link RenderCommands.RUN_END}
	 * gets a {@link Marker} whose slot is null and whose skeleton is the skeleton recorded last, null after a shape or before any
	 * unit. Ends a polygon clip the previous skeleton left open first. Every call ends a run: consecutive calls give an empty run
	 * between them, and a call before any unit gives an empty first run. */
	endRun () {
		this.snapshot.endRun();
	}

	/** Plans the recorded units from `from` to `to` while their content fits the product's remaining budgets. Without a projection,
	 * plans without a view, for configs whose output doesn't depend on it ({@link RenderConfig.viewDependent}) and recordings
	 * without scissors that need it ({@link needsViewport}).
	 * @param projection World to clip space.
	 * @param viewportX The viewport in window pixels, which may be 0s when {@link needsViewport} is false.
	 * @returns The unit the plan ends before: after emitting, plan from there until `to`.
	 * @throws Error When the last plan wasn't emitted, or without a projection for a view dependent config or recording. */
	plan (from: number, to: number, projection?: Matrix4, viewportX = 0, viewportY = 0, viewportWidth = 0, viewportHeight = 0)
		: number {
		if (projection === undefined) {
			if (this.isViewDependent) throw new Error("The config's output depends on the view.");
			if (this.windowScissors()) throw new Error("The recording's scissors depend on the view.");
			projection = this.identity;
		}
		if (this.compiled) throw new Error("Emit the plan before the next plan.");
		const snapshot = this.snapshot, plan = this.renderPlan;
		const count = snapshot.unitCount();
		if (from < 0 || from >= to || to > count) throw new Error(`Invalid unit range: ${from} to ${to} of ${count}`);
		if (!this.buffered)
			plan.drawOrder(snapshot, from, to, projection, viewportX, viewportY, viewportWidth, viewportHeight);
		else {
			if (!this.productOpen) {
				this.productOpen = true;
				this.maxTargetBytes = this.config.maxTargetBytes;
			}
			plan.maxTargetBytes = this.maxTargetBytes - this.targetUsed;
			plan.compile(snapshot, from, to, projection, viewportX, viewportY, viewportWidth, viewportHeight, this.vector);
		}
		this.compiled = true;
		if (snapshot.omitted || plan.omitted) this.omitted = true;
		return plan.unitEnd;
	}

	/** The number of units recorded since {@link begin}, including the empty one an {@link endRun} before any record starts. */
	unitCount (): number {
		return this.snapshot.unitCount();
	}

	/** True when the recording's plans read the viewport: buffered groups or clips, shapes, or scissors without clip paths.
	 * Otherwise {@link plan} may be given 0s. */
	needsViewport (): boolean {
		const snapshot = this.snapshot;
		return snapshot.vectorCount > 0 || (this.buffered && (snapshot.scopes.size > 0 || snapshot.clips.size > 0))
			|| this.windowScissors();
	}

	/** True when the recording has scissors emitted as window rects, not clip paths. */
	private windowScissors (): boolean {
		return this.snapshot.scissorCount > 0 && !this.pathClips;
	}

	/** Appends the plan's commands as a section of {@link getCommands}.
	 * @returns The section index.
	 * @throws Error Without a plan to emit. */
	emit (): number {
		if (!this.compiled) throw new Error("There is no plan to emit.");
		if (!this.buffered) return this.emitDrawOrder();
		const plan = this.renderPlan;
		const snapshot = plan.snapshot;
		const out = this.commands;
		const resources = this.resources;
		const vector = this.vector;
		const start = out.commandsSize, markerStart = out.markerCount;
		const grouped = plan.scopeOrder.size > 0 || plan.clipPages.size > 0;
		const vectorWork = vector?.preparePages(resources) === true;
		if (grouped) {
			resources.ensureClip(plan, this.millis);
			// biome-ignore lint/style/noNonNullAssertion: vectorWork requires an emitter.
			if (vectorWork) this.resolveGroupClips(vector!);
		}
		this.beginSection();
		this.markers(plan);

		if (vectorWork) {
			// biome-ignore-start lint/style/noNonNullAssertion: vectorWork requires an emitter.
			vector!.emitUploads(out, resources);
			vector!.emitFeathers(out, resources);
			// biome-ignore-end lint/style/noNonNullAssertion: vectorWork requires an emitter.
		}
		if (grouped) {
			const scopeCount = snapshot.scopes.size / SCOPE_SIZE;
			if (this.scopeCursors.length < scopeCount) {
				this.scopeCursors = new Int32Array(scopeCount);
				this.scopeClips = new Int32Array(scopeCount);
				this.scopeScissors = new Int32Array(scopeCount);
				this.scopeBackdrops = new Int32Array(scopeCount);
			}
			this.clipPasses();
		}
		// biome-ignore lint/style/noNonNullAssertion: vectorWork requires an emitter.
		if (vectorWork) vector!.emitPolygons(out);
		if (grouped) this.scopePasses();

		const main = out.commandsSize;
		this.mainPass(markerStart);
		this.targetUsed = this.maxTargetBytes - plan.targetBudget;
		if (plan.clipPages.size > 0) this.keepClipPages();
		return this.endSection(start, main, markerStart, plan.runCount());
	}

	private emitDrawOrder (): number {
		const plan = this.renderPlan;
		const out = this.commands;
		const start = out.commandsSize, markerStart = out.markerCount;
		this.beginSection();
		const paths = this.paths;
		if (paths != null) {
			paths.begin(out, plan.combined, plan.viewportX, plan.viewportY, plan.viewportWidth, plan.viewportHeight,
				plan.snapshot.pmaColors);
		}
		this.drawOrder();
		if (paths?.wasOmitted()) this.omitted = plan.omitted = true;
		return this.endSection(start, start, markerStart, out.markerCount - markerStart + 1);
	}

	private beginSection () {
		const out = this.commands;
		this.tables(out);
		this.rasterPmaMode = this.pmaTextures ? 1 : this.renderPlan.snapshot.pmaColors ? 2 : 0;
		this.white = -1;
		this.scissorOffset = -1;
		this.scissorPathOffset = -1;
		out.retireMarkers(false);
	}

	private endSection (start: number, main: number, markerStart: number, runCount: number): number {
		const out = this.commands;
		out.refreshArenas();
		this.compiled = false;
		out.sections.add(start, main, out.commandsSize, markerStart);
		out.sections.add(out.markerCount - markerStart, runCount);
		return out.sections.size / SECTION_SIZE - 1;
	}

	/** Begins the main pass on the host target. */
	private hostPass () {
		const plan = this.renderPlan;
		const x = plan.viewportX, y = plan.viewportY, width = plan.viewportWidth, height = plan.viewportHeight;
		const p = this.commands.command(PASS_BEGIN);
		const c = this.commands.commands;
		c[p + PASS_TARGET] = TARGET_HOST;
		c[p + PASS_LOAD] = LOAD;
		c[p + PASS_REGION] = x;
		c[p + PASS_REGION + 1] = y;
		c[p + PASS_REGION + 2] = width;
		c[p + PASS_REGION + 3] = height;
		this.passContext(SCISSOR_HOST | VIEWPORT_HOST, x, y, width, height, 0, 0);
	}

	/** The white color pair, appended once per section. */
	private whitePair (): number {
		if (this.white === -1) this.white = this.commands.colors(1, 1, 1, 1, 0, 0, 0);
		return this.white;
	}

	/** Walks the entries, not the plan's streams, which cull scopes without a viewport. */
	private drawOrder () {
		const plan = this.renderPlan;
		const snapshot = plan.snapshot;
		const out = this.commands;
		this.hostPass();
		const clipper = this.clipper;
		const pathClips = this.pathClips;
		const entries = snapshot.entries, scopes = snapshot.scopes.items;
		const geometry = snapshot.geometry;
		const objects = snapshot.objects;
		for (let e = plan.entryStart, n = plan.entryEnd; e < n; e += ENTRY_SIZE) {
			switch (entries[e]) {
				case RASTER: {
					this.clipGroup(entries[e + ENTRY_CLIP], entries[e + ENTRY_BLEND]);
					let scissor = entries[e + ENTRY_SCISSOR];
					if (pathClips) {
						this.pushClipPaths(scissor);
						scissor = -1;
					}
					this.raster(e, scissor);
					break;
				}
				case VECTOR: {
					const job = entries[e + ENTRY_CLIP], blend = entries[e + ENTRY_BLEND];
					if (job !== -1 && ((entries[e + ENTRY_FLAGS] & VECTOR_FLAG_BLENDS) !== 0 || (blend !== BLEND_NORMAL
						&& blend !== BLEND_ADDITIVE && (objects[entries[e + ENTRY_OBJECT]] as ShapeAttachment).styles.length > 1)))
						this.styleRuns(e, job);
					else {
						this.clipGroup(job, blend);
						this.pushClipPaths(entries[e + ENTRY_SCISSOR]); // Without clip paths, shapes under scissors aren't recorded.
						// biome-ignore lint/style/noNonNullAssertion: vector entries are recorded only with path shapes here.
						this.paths!.shape(snapshot, e, this.memberBlend);
					}
					break;
				}
				case POLYGON_CLIP:
					if (pathClips) {
						this.popClipPath();
						if (entries[e + ENTRY_COUNT] < 6) break; // SkeletonClipper ignores clips under 3 points.
						this.polygonEntry = e;
						this.polygonPath = -1;
					} else {
						clipper.clipStart(objects[entries[e + ENTRY_OBJECT]] as ClippingAttachment, geometry, entries[e + ENTRY_OFFSET],
							entries[e + ENTRY_COUNT]);
						this.polygonClipStarted(e);
					}
					break;
				case POLYGON_CLIP_END:
					if (pathClips) {
						this.popClipPath();
						this.polygonEntry = -1;
					} else
						clipper.clipEnd();
					break;
				case SCOPE: {
					this.clipGroup(-1, BLEND_NORMAL);
					const scope = entries[e + ENTRY_SCOPE], color = scopes[scope + SCOPE_COLOR];
					const a = geometry[color + 3], scale = snapshot.pmaColors || a === 0 ? 1 : 1 / a;
					const pair = out.colors(geometry[color] * scale, geometry[color + 1] * scale, geometry[color + 2] * scale, a,
						geometry[color + 4] * scale, geometry[color + 5] * scale, geometry[color + 6] * scale);
					const blend = scopes[scope + SCOPE_BLEND], amount = blend >= BLEND_DARKER_COLOR ? scopes[scope + SCOPE_AMOUNT] : 255;
					this.groupBegin(snapshot.scopeBounds.items, (scope / SCOPE_SIZE) << 2, pair, blend, amount);
					break;
				}
				case SCOPE_END:
					this.clipGroup(-1, BLEND_NORMAL);
					this.groupEnd(scopes[entries[e + ENTRY_SCOPE] + SCOPE_CLIP]);
					break;
				case SEPARATOR: {
					this.clipGroup(-1, BLEND_NORMAL);
					this.popClipPaths();
					const marker = out.markerCount;
					plan.marker(out.marker(), e);
					const r = out.command(RUN_END);
					out.commands[r + RUN_MARKER] = marker;
					break;
				}
			}
		}
		this.clipGroup(-1, BLEND_NORMAL);
		this.popClipPaths();
		this.polygonEntry = -1;
		clipper.clipEnd();
		const r = out.command(RUN_END);
		out.commands[r + RUN_MARKER] = -1;
		out.command(PASS_END);
	}

	/** Draws a clipped shape's shown styles in clip groups with their blends, grouped as draws are: a run of normal or additive
	 * styles shares one, other blends get one per style. */
	private styleRuns (e: number, job: number) {
		const snapshot = this.renderPlan.snapshot;
		const entries = snapshot.entries;
		const geometry = snapshot.geometry;
		const shape = snapshot.objects[entries[e + ENTRY_OBJECT]] as ShapeAttachment;
		const blends = ShapeCompiler.styleBlends(entries, e, shape), entryBlend = entries[e + ENTRY_BLEND];
		let blockOffset = entries[e + ENTRY_BLOCK];
		let block: NumberArrayLike = geometry;
		if (blockOffset === -1) {
			block = shape.getSetupBlock();
			blockOffset = 0;
		}
		const styles = shape.styles;
		for (let i = 0, n = styles.length; i < n;) {
			if (RenderCompiler.hidden(styles[i], block, blockOffset)) {
				i++;
				continue;
			}
			const blend = blends === -1 ? entryBlend : geometry[blends + i];
			let end = i + 1;
			if (blend === BLEND_NORMAL || blend === BLEND_ADDITIVE) {
				for (; end < n; end++) {
					if (!RenderCompiler.hidden(styles[end], block, blockOffset)
						&& (blends === -1 ? entryBlend : geometry[blends + end]) !== blend) break;
				}
			}
			this.clipGroup(job, blend);
			this.pushClipPaths(entries[e + ENTRY_SCISSOR]);
			// biome-ignore lint/style/noNonNullAssertion: vector entries are recorded only with path shapes here.
			this.paths!.shape(snapshot, e, this.memberBlend, i, end);
			i = end;
		}
	}

	/** Opens or closes the GROUP_BEGIN/GROUP_END that clips an entry to its clip job, -1 for none. */
	private clipGroup (job: number, blend: number) {
		if (job !== -1 && blend === BLEND_ADDITIVE && this.renderPlan.snapshot.pmaColors) blend = BLEND_NORMAL;
		if (job === this.clipGroupJob
			&& (job === -1 || (blend === this.clipGroupBlend && (blend === BLEND_NORMAL || blend === BLEND_ADDITIVE)))) return;
		if (this.clipGroupJob !== -1) this.groupEnd(this.clipGroupJob);
		this.clipGroupJob = job;
		this.clipGroupBlend = blend;
		this.memberBlend = -1;
		if (job === -1) return;
		const snapshot = this.renderPlan.snapshot;
		this.groupBegin(snapshot.groupBounds.items, snapshot.clips.items[job + CLIP_GROUP] << 2, this.whitePair(), blend, 255);
		this.memberBlend = blend === BLEND_ADDITIVE ? BLEND_ADDITIVE : BLEND_NORMAL;
	}

	private groupBegin (bounds: Float32Array, offset: number, color: number, blend: number, amount: number) {
		this.popClipPaths();
		const out = this.commands;
		const b = out.reserveValues(4);
		out.values.set(bounds.subarray(offset, offset + 4), b);
		const g = out.command(GROUP_BEGIN);
		const c = out.commands;
		c[g + GROUP_BOUNDS] = b;
		c[g + GROUP_COLOR] = color;
		c[g + GROUP_BLEND] = blend;
		c[g + GROUP_AMOUNT] = amount;
		const depth = this.groupDepth;
		if (this.groupBounds.length === depth) {
			this.groupBounds = Utils.grow(this.groupBounds, depth, 1);
			this.groupReach = Utils.grow(this.groupReach, depth, 1);
		}
		this.groupBounds[depth] = b;
		if (this.paths != null) this.groupReach[depth] = this.paths.beginGroup();
		this.groupDepth = depth + 1;
	}

	private groupEnd (clip: number) {
		this.popClipPaths();
		const snapshot = this.renderPlan.snapshot;
		const out = this.commands;
		const clips = snapshot.clips.items, entries = snapshot.entries;
		const objects = snapshot.objects;
		for (; clip !== -1; clip = clips[clip + CLIP_PARENT]) {
			let inverse = clips[clip + CLIP_INVERSE] !== 0, luminance = clips[clip + CLIP_LUMINANCE] !== 0;
			const g = out.command(GROUP_CLIP), sources = out.commandsSize;
			let count = 0, remap = clips[clip + CLIP_REMAP];
			if (remap !== -1) {
				const v = out.reserveValues(2);
				RenderCompiler.clipRemap(snapshot.geometry, remap, out.values, v);
				remap = v;
			}
			for (let e = clips[clip + CLIP_ENTRY], end = e + clips[clip + CLIP_COUNT] * ENTRY_SIZE; e < end; e += ENTRY_SIZE) {
				if (objects[entries[e + ENTRY_OBJECT]] instanceof ShapeAttachment) {
					// biome-ignore lint/style/noNonNullAssertion: shape clip sources are recorded only with path shapes here.
					const fills = this.paths!.coverage(snapshot, e, inverse, luminance);
					if (fills === -1) { // A clip missing content hides the group.
						out.commandsSize = sources;
						inverse = luminance = false;
						remap = -1;
						count = 0;
						break;
					}
					count += fills;
				} else {
					const state = this.getRasterState(BLEND_NORMAL, 0, -1, -1), start = out.commandsSize;
					this.sourceColors(e);
					this.rasterDraw(state, entries, e, this.source.color, this.source.darkColor);
					count += (out.commandsSize - start) / DRAW_SIZE; // Split over maxRasterVertices.
				}
			}
			const c = out.commands;
			c[g + GROUP_CLIP_INVERSE] = inverse ? 1 : 0;
			c[g + GROUP_CLIP_COUNT] = count;
			c[g + GROUP_CLIP_LUMINANCE] = luminance ? 1 : 0;
			c[g + GROUP_CLIP_REMAP] = remap;
		}
		out.command(GROUP_END);
		// Canvases may clip to the bounds: pad for antialiasing and feather blur.
		const depth = --this.groupDepth, b = this.groupBounds[depth];
		const paths = this.paths;
		if (paths == null) return;
		const pad = paths.endGroup(this.groupReach[depth]) + paths.pixelSize();
		const values = out.values;
		values[b] -= pad;
		values[b + 1] -= pad;
		values[b + 2] += pad;
		values[b + 3] += pad;
	}

	/** Pushes the scissor's clip path, then the polygon's. Clip paths nest inside groups and runs. */
	private pushClipPaths (scissor: number) {
		if (scissor !== this.scissorPushed) {
			this.popClipPaths();
			if (scissor !== -1) {
				if (scissor !== this.scissorPathOffset) {
					this.scissorPathOffset = scissor;
					this.scissorPath = this.writeScissorPath(scissor);
				}
				const c = this.commands.command(CLIP_PATH_PUSH);
				this.commands.commands[c + CLIP_PATH_PATH] = this.scissorPath;
				this.scissorPushed = scissor;
			}
		}
		this.pushClipPath();
	}

	/** Writes a scissor's world rectangle as a path: the bounds of its two corners. */
	private writeScissorPath (scissor: number): number {
		const g = this.renderPlan.snapshot.geometry;
		const x1 = Math.min(g[scissor], g[scissor + 2]), y1 = Math.min(g[scissor + 1], g[scissor + 3]);
		const x2 = Math.max(g[scissor], g[scissor + 2]), y2 = Math.max(g[scissor + 1], g[scissor + 3]);
		const out = this.commands;
		const path = out.reserveValues(11);
		const values = out.values;
		values[path] = 1;
		values[path + 1] = PATH_LINES;
		values[path + 2] = 4;
		values[path + 3] = x1;
		values[path + 4] = y1;
		values[path + 5] = x1;
		values[path + 6] = y2;
		values[path + 7] = x2;
		values[path + 8] = y2;
		values[path + 9] = x2;
		values[path + 10] = y1;
		return path;
	}

	private pushClipPath () {
		const polygonEntry = this.polygonEntry;
		if (polygonEntry === -1 || this.clipPathPushed) return;
		const snapshot = this.renderPlan.snapshot;
		const out = this.commands;
		const entries = snapshot.entries;
		if (this.polygonPath === -1) {
			const count = entries[polygonEntry + ENTRY_COUNT];
			const path = out.reserveValues(3 + count);
			const values = out.values;
			values[path] = 1;
			values[path + 1] = PATH_LINES;
			values[path + 2] = count >> 1;
			const offset = entries[polygonEntry + ENTRY_OFFSET];
			values.set(snapshot.geometry.subarray(offset, offset + count), path + 3);
			this.polygonPath = path;
		}
		const c = out.command(CLIP_PATH_PUSH);
		out.commands[c + CLIP_PATH_PATH] = this.polygonPath;
		out.commands[c + CLIP_PATH_INVERSE] = (snapshot.objects[entries[polygonEntry + ENTRY_OBJECT]] as ClippingAttachment).inverse
			? 1 : 0;
		this.clipPathPushed = true;
	}

	private popClipPath () {
		if (!this.clipPathPushed) return;
		this.commands.command(CLIP_PATH_POP);
		this.clipPathPushed = false;
	}

	private popClipPaths () {
		this.popClipPath();
		if (this.scissorPushed === -1) return;
		this.commands.command(CLIP_PATH_POP);
		this.scissorPushed = -1;
	}

	private resolveGroupClips (vector: SlabEmitter) {
		const plan = this.renderPlan;
		const resources = this.resources;
		for (let i = 0, job = vector.groupClipJob(0); job !== -1; job = vector.groupClipJob(++i)) {
			const page = resources.clipPage(plan.clipPage(job));
			vector.groupClip(i, page, plan.clipX(job), plan.clipY(job), resources.width(page), resources.height(page));
		}
	}

	private keepClipPages () {
		const plan = this.renderPlan;
		const resources = this.resources;
		const count = plan.clipPages.size / CLIP_PAGE_SIZE;
		const limits = this.clipPageLimits = Utils.size(this.clipPageLimits, count << 1);
		for (let i = 0; i < count; i++) {
			const id = resources.clipPage(i);
			limits[i << 1] = resources.width(id);
			limits[(i << 1) + 1] = resources.height(id);
		}
		plan.keepClipPages(limits);
	}

	private tables (out: CommandWriter) {
		const plan = this.renderPlan;
		const snapshot = plan.snapshot;
		this.geometryObject = out.object(snapshot.geometry);
		let first = plan.entryStart, last = plan.entryEnd - ENTRY_SIZE;
		while (first <= last && !RenderCompiler.rasterTables(snapshot, first))
			first += ENTRY_SIZE;
		if (first > last) return;
		while (!RenderCompiler.rasterTables(snapshot, last))
			last -= ENTRY_SIZE;
		const entries = snapshot.entries;
		const objects = entries[first + ENTRY_OBJECT], uvs = entries[first + ENTRY_UVS];
		this.objectsStart = out.addObjects(snapshot.objects, objects, entries[last + ENTRY_OBJECT] + 2) - objects;
		this.uvsStart = out.addObjects(snapshot.uvs, uvs, entries[last + ENTRY_UVS] + 1) - uvs;
		this.indicesStart = out.addObjects(snapshot.indices, uvs, entries[last + ENTRY_UVS] + 1) - uvs; // An index array per UV array.
	}

	private markers (plan: RenderPlan) {
		const out = this.commands;
		const resources = this.resources;
		const markers = plan.markers;
		for (let i = 0, n = plan.markerCount; i < n; i++) {
			const marker = out.marker();
			marker.set(markers[i]);
			const job = plan.alias(marker.groupClipJob);
			if (job < 0) continue;
			const id = resources.clipPage(plan.clipPage(job));
			marker.groupClipId = job / CLIP_SIZE;
			marker.groupClipResource = id;
			const scaleX = 1 / resources.width(id), scaleY = 1 / resources.height(id);
			marker.groupClipScaleX = scaleX;
			marker.groupClipScaleY = scaleY;
			marker.groupClipOffsetX = -plan.clipX(job) * scaleX;
			marker.groupClipOffsetY = -plan.clipY(job) * scaleY;
			const bounds = plan.clipBounds;
			marker.groupClipBounds.set(bounds[job], bounds[job + 1], bounds[job + 2], bounds[job + 3]);
		}
	}

	private passContext (state: number, x: number, y: number, width: number, height: number, targetX: number, targetY: number) {
		this.passState = state;
		this.passX = x;
		this.passY = y;
		this.passWidth = width;
		this.passHeight = height;
		this.targetX = targetX;
		this.targetY = targetY;
		this.rasterState = -1;
		this.rasterUniforms = -1;
	}

	private clipPasses () {
		const plan = this.renderPlan;
		const out = this.commands;
		const resources = this.resources;
		const jobs = plan.snapshot.clips.items, bounds = plan.clipBounds, regions = plan.clipRegions;
		let target = -1, pass = -1;
		for (let job = plan.clipStart, n = plan.clipEnd; job < n; job += CLIP_SIZE) {
			if (!plan.produced(job)) continue;
			const bw = bounds[job + 2], bh = bounds[job + 3], fw = bw + BORDER * 2, fh = bh + BORDER * 2;
			const r = job / CLIP_SIZE * 3, ax = regions[r + 1], ay = regions[r + 2];
			const page = resources.clipPage(plan.clipPage(job));
			if (page !== target) {
				if (pass !== -1) out.command(PASS_END);
				target = page;
				pass = out.passBegin(page, ax, ay, fw, fh, true);
			} else
				out.passRegion(pass, ax, ay, fw, fh);
			this.passContext(SCISSOR_RECT | CULL_OFF | STENCIL_OFF, plan.viewportX - plan.clipX(job),
				plan.viewportY - plan.clipY(job), plan.viewportWidth, plan.viewportHeight, 0, 0);
			out.clearRegion(ax, ay, fw, fh, this.clipBackground(job));
			this.clipSources(job, ax + BORDER, ay + BORDER, bw, bh);
			if (plan.clipPartial[job / CLIP_SIZE]) out.clearRegion(ax, ay, fw, fh, 0);
			const parent = plan.alias(jobs[job + CLIP_PARENT]);
			if (parent !== -1) this.multiplyClip(job, parent);
		}
		if (pass !== -1) out.command(PASS_END);
	}

	/** Returns the job's background: its remapped coverage where no source draws. Sets {@link clipMap} to its
	 * {@link RenderCommands.UNIFORM_CLIP_MAP}. */
	private clipBackground (job: number): number {
		const snapshot = this.renderPlan.snapshot;
		const jobs = snapshot.clips.items;
		const inverse = jobs[job + CLIP_INVERSE], remap = jobs[job + CLIP_REMAP];
		const map = this.clipMap;
		map[3] = inverse + (jobs[job + CLIP_LUMINANCE] << 1);
		if (remap === -1) {
			map[0] = map[1] = map[2] = 0;
			return inverse;
		}
		RenderCompiler.clipRemap(snapshot.geometry, remap, map, 0);
		return map[2] = Math.min(Math.max((inverse - map[0]) / map[1] + 0.5, 0), 1);
	}

	/** Draws a clip job's sources in order, scissored to a rect of the job's region. */
	private clipSources (job: number, scissorX: number, scissorY: number, scissorWidth: number, scissorHeight: number) {
		const plan = this.renderPlan;
		const snapshot = plan.snapshot;
		const out = this.commands;
		const jobs = snapshot.clips.items, entries = snapshot.entries;
		const objects = snapshot.objects;
		const map = this.clipMap;
		const inverse = jobs[job + CLIP_INVERSE] !== 0, luminance = jobs[job + CLIP_LUMINANCE] !== 0, remap = map[1] !== 0;
		const blend = inverse && !luminance && !remap ? BLEND_COVERAGE_INVERSE : BLEND_COVERAGE;
		const coverage = luminance ? inverse ? 3 : 2 : 1;
		let state = -1, boundary = plan.clipCoverage[job / CLIP_SIZE];
		let run = false;
		for (let e = jobs[job + CLIP_ENTRY], end = e + jobs[job + CLIP_COUNT] * ENTRY_SIZE; e < end; e += ENTRY_SIZE) {
			if (objects[entries[e + ENTRY_OBJECT]] instanceof ShapeAttachment) {
				if (!run) {
					run = true;
					// biome-ignore lint/style/noNonNullAssertion: shape clip sources are recorded only with GPU shapes here.
					this.vector!.emitBoundary(out, this.resources, boundary++, blend, coverage, remap ? map : null, this.passState,
						this.passX, this.passY, this.passWidth, this.passHeight, scissorX, scissorY, scissorWidth, scissorHeight);
				}
				continue;
			}
			run = false;
			if (state === -1) {
				const u = out.uniforms(plan.combined.values);
				out.viewport(u, this.passX, this.passY, this.passWidth, this.passHeight);
				out.vec4(u + UNIFORM_CLIP_MAP, map[0], map[1], map[2], map[3]);
				out.values[u + UNIFORM_FLAGS] = this.rasterPmaMode;
				state = out.state(PROGRAM_COVERAGE, 0, blend, this.passState, this.passX, this.passY, this.passWidth, this.passHeight,
					u);
				out.scissor(state, scissorX, scissorY, scissorWidth, scissorHeight);
			}
			this.sourceColors(e);
			this.rasterDraw(state, entries, e, this.source.color, this.source.darkColor);
		}
	}

	/** Sets {@link source}'s colors to a CLIP_SOURCE entry's, tinted. */
	private sourceColors (e: number) {
		const snapshot = this.renderPlan.snapshot;
		const color = snapshot.entries[e + ENTRY_COLOR], tint = snapshot.entries[e + ENTRY_TINT];
		const vertices = this.source;
		vertices.color = snapshot.colors[color];
		vertices.darkColor = snapshot.darkColors[color];
		if (tint !== -1) {
			vertices.pmaColors = snapshot.pmaColors;
			vertices.tint(snapshot.geometry, tint);
		}
	}

	private multiplyClip (job: number, parent: number) {
		const plan = this.renderPlan;
		const bounds = plan.clipBounds;
		const bx = Math.max(bounds[job], bounds[parent]), by = Math.max(bounds[job + 1], bounds[parent + 1]);
		const bw = Math.min(bounds[job] + bounds[job + 2], bounds[parent] + bounds[parent + 2]) - bx;
		const bh = Math.min(bounds[job + 1] + bounds[job + 3], bounds[parent + 1] + bounds[parent + 3]) - by;
		if (bw <= 0 || bh <= 0) return;
		const out = this.commands, resources = this.resources;
		const page = resources.clipPage(plan.clipPage(parent));
		const u = out.uniforms(plan.combined.values);
		out.viewport(u, this.passX, this.passY, this.passWidth, this.passHeight);
		out.values[u + UNIFORM_FLAGS] = 1; // As is: RGBA pages hold coverage in red, premultiplying would scale it by alpha.
		const d = this.compositeDraw(u, 0, BLEND_MULTIPLY_DST, SCISSOR_OFF | CULL_OFF | STENCIL_OFF, bx, by, bw, bh,
			plan.clipX(parent), plan.clipY(parent), resources.width(page), resources.height(page), plan.clipX(job), plan.clipY(job));
		if (d === -1) return;
		const c = out.commands;
		c[d + DRAW_TEXTURE] = page;
		c[d + QUAD_COLOR] = this.whitePair();
	}

	private scopePasses () {
		const plan = this.renderPlan;
		const pageCount = plan.scopePages.size / SCOPE_PAGE_SIZE;
		if (this.pageBuffers.length < pageCount) {
			this.pageBuffers = new Int32Array(pageCount);
			this.pageLeft = new Int32Array(pageCount);
		}
		const order = plan.pageOrder.items;
		for (let i = 0, n = plan.pageOrder.size; i < n; i++)
			this.pagePasses(order[i]);
	}

	/** Draws each scope up to its next special composite, copies those backdrops, and resumes. */
	private pagePasses (p: number) {
		const plan = this.renderPlan;
		const out = this.commands;
		const ranges = plan.scopeRanges, draws = plan.draws, entries = plan.snapshot.entries, pages = plan.scopePages.items;
		const scopes = plan.pageScopes;
		const from = plan.pageStarts[p], to = plan.pageStarts[p + 1];
		const width = pages[p * SCOPE_PAGE_SIZE + SCOPE_PAGE_WIDTH], height = pages[p * SCOPE_PAGE_SIZE + SCOPE_PAGE_HEIGHT];
		const page = this.resources.obtainBuffer(width, height, false);
		this.pageBuffers[p] = page;
		this.pageLeft[p] = to - from;
		for (let i = from; i < to; i++) {
			const index = scopes[i] / SCOPE_SIZE;
			this.scopeCursors[index] = ranges[index << 1];
			this.scopeClips[index] = -1;
			this.scopeScissors[index] = -1;
		}
		const pending = this.pendingScopes;
		for (let first = true; ; first = false) {
			if (first) {
				out.passBegin(page, 0, 0, width, height, false);
				out.clearRegion(0, 0, width, height, 0);
			} else
				this.resumePass(page, width, height);
			pending.clear();
			for (let i = from; i < to; i++) {
				const scope = scopes[i], index = scope / SCOPE_SIZE, end = ranges[(index << 1) + 1];
				let cursor = this.scopeCursors[index];
				if (cursor >= end) continue;
				this.scopeContext(scope);
				if (this.scopeClips[index] !== -1) this.startClip(this.scopeClips[index]);
				if (!first) this.composite(entries[draws[cursor++] + ENTRY_SCOPE], scope); // Its backdrop was just copied.
				cursor = this.scopeCursors[index] = this.stream(cursor, end, scope);
				this.clipper.clipEnd();
				out.unclamp();
				if (cursor < end) pending.add(scope);
			}
			out.command(PASS_END);
			this.releaseBackdrops();
			if (pending.size === 0) break;
			this.backdropPasses();
		}
	}

	private resumePass (target: number, width: number, height: number) {
		const p = this.commands.command(PASS_BEGIN);
		const c = this.commands.commands;
		c[p + PASS_TARGET] = target;
		c[p + PASS_LOAD] = LOAD; // Not passBegin's keep, which would also load a pooled id's first pass.
		c[p + PASS_REGION + 2] = width;
		c[p + PASS_REGION + 3] = height;
	}

	private special (entries: Int32Array, e: number): boolean {
		return e >= 0 && entries[e] === SCOPE_END
			&& this.renderPlan.scopeBlends[entries[e + ENTRY_SCOPE] / SCOPE_SIZE] >= BLEND_DARKER_COLOR;
	}

	/** A backdrop has its layer's rect on a buffer of its layer's size: the composite samples both with one set of coordinates. */
	private backdropPasses () {
		const plan = this.renderPlan;
		const out = this.commands;
		const resources = this.resources;
		const pending = this.pendingScopes.items, bounds = plan.scopeBounds, regions = plan.scopeRegions, draws = plan.draws;
		const entries = plan.snapshot.entries;
		for (let i = 0, n = this.pendingScopes.size; i < n; i++) {
			if (pending[i] === -1) continue;
			const layerPage = regions[(entries[draws[this.scopeCursors[pending[i] / SCOPE_SIZE]] + ENTRY_SCOPE] / SCOPE_SIZE) * 3];
			const layerBuffer = this.pageBuffers[layerPage], p = layerPage * SCOPE_PAGE_SIZE;
			const backdrop = resources.obtainBuffer(resources.width(layerBuffer), resources.height(layerBuffer), true);
			this.backdropPages.add(backdrop);
			const width = plan.scopePages.items[p + SCOPE_PAGE_WIDTH], height = plan.scopePages.items[p + SCOPE_PAGE_HEIGHT];
			out.passBegin(backdrop, 0, 0, width, height, false);
			out.clearRegion(0, 0, width, height, 0);
			for (let j = i; j < n; j++) {
				const target = pending[j];
				if (target === -1) continue;
				const layer = entries[draws[this.scopeCursors[target / SCOPE_SIZE]] + ENTRY_SCOPE], r = (layer / SCOPE_SIZE) * 3;
				if (regions[r] !== layerPage) continue;
				pending[j] = -1;
				this.scopeBackdrops[layer / SCOPE_SIZE] = backdrop;
				const bx = bounds[layer], by = bounds[layer + 1], bw = bounds[layer + 2], bh = bounds[layer + 3];
				const x = regions[r + 1], y = regions[r + 2], targetBuffer = this.buffer(target);
				this.passContext(SCISSOR_OFF | STENCIL_OFF, plan.viewportX - bx + x, plan.viewportY - by + y, plan.viewportWidth,
					plan.viewportHeight, bx - x, by - y);
				out.clamp(x, y, bw + 1, bh + 1);
				const u = out.uniforms(plan.combined.values);
				out.viewport(u, this.passX, this.passY, this.passWidth, this.passHeight);
				out.values[u + UNIFORM_FLAGS] = 1;
				const d = this.compositeDraw(u, 0, BLEND_COMPOSITE, this.passState, bx, by, bw, bh, plan.scopeX(target),
					plan.scopeY(target), resources.width(targetBuffer), resources.height(targetBuffer), this.targetX, this.targetY);
				if (d !== -1) {
					const c = out.commands;
					c[d + DRAW_TEXTURE] = targetBuffer;
					c[d + QUAD_COLOR] = this.whitePair();
				}
				out.unclamp();
			}
			out.command(PASS_END);
		}
	}

	private releaseBackdrops () {
		const pages = this.backdropPages;
		for (let i = 0, n = pages.size; i < n; i++)
			this.resources.freeBuffer(pages.items[i], this.millis, false);
		pages.clear();
	}

	private scopeContext (scope: number) {
		const plan = this.renderPlan;
		const bounds = plan.scopeBounds, regions = plan.scopeRegions;
		const originX = plan.scopeX(scope), originY = plan.scopeY(scope), r = (scope / SCOPE_SIZE) * 3;
		this.passContext(SCISSOR_OFF | STENCIL_OFF, plan.viewportX - originX, plan.viewportY - originY, plan.viewportWidth,
			plan.viewportHeight, originX, originY);
		this.commands.clamp(regions[r + 1], regions[r + 2], bounds[scope + 2] + 1, bounds[scope + 3] + 1); // With the guard texel.
	}

	private buffer (scope: number): number {
		return this.pageBuffers[this.renderPlan.scopeRegions[(scope / SCOPE_SIZE) * 3]];
	}

	private startClip (e: number) {
		const snapshot = this.renderPlan.snapshot;
		const entries = snapshot.entries;
		this.clipper.clipStart(snapshot.objects[entries[e + ENTRY_OBJECT]] as ClippingAttachment, snapshot.geometry,
			entries[e + ENTRY_OFFSET], entries[e + ENTRY_COUNT]);
	}

	private mainPass (markerStart: number) {
		const plan = this.renderPlan;
		const out = this.commands;
		this.hostPass();
		const runs = plan.runs.items;
		for (let run = 0, n = plan.runCount(), markers = plan.markerCount; run < n; run++) {
			this.stream(runs[run << 1], runs[(run << 1) + 1], -1);
			const e = out.command(RUN_END);
			out.commands[e + RUN_MARKER] = run < markers ? markerStart + run : -1;
		}
		this.clipper.clipEnd();
		out.command(PASS_END);
	}

	/** A scope's stream stops before a special composite, keeping its polygon clip and vector scissor to resume.
	 * @returns Where it stopped, else `to`. */
	private stream (from: number, to: number, targetScope: number): number {
		const snapshot = this.renderPlan.snapshot;
		const clipper = this.clipper;
		const entries = snapshot.entries, draws = this.renderPlan.draws;
		const geometry = snapshot.geometry;
		const objects = snapshot.objects;
		const scope = targetScope !== -1, index = targetScope / SCOPE_SIZE;
		let vectorScissor = scope ? this.scopeScissors[index] : -1; // A boundary's vector content shares its scissor.
		let d = from;
		for (; d < to; d++) {
			const e = draws[d];
			if (scope && this.special(entries, e)) break;
			if (e < 0) {
				// biome-ignore lint/style/noNonNullAssertion: boundaries are planned only with GPU shapes.
				const vector = this.vector!;
				if (vectorScissor === -1) {
					vector.emitBoundary(this.commands, this.resources, ~e, -1, 0, null, this.passState, this.passX, this.passY,
						this.passWidth, this.passHeight, 0, 0, 0, 0);
				} else {
					const rect = this.scissorRect(vectorScissor);
					vector.emitBoundary(this.commands, this.resources, ~e, -1, 0, null, RenderCompiler.scissorFlags(this.passState),
						this.passX, this.passY, this.passWidth, this.passHeight, rect[0] - this.targetX, rect[1] - this.targetY, rect[2],
						rect[3]);
				}
				continue;
			}
			switch (entries[e]) {
				case POLYGON_CLIP:
					clipper.clipStart(objects[entries[e + ENTRY_OBJECT]] as ClippingAttachment, geometry, entries[e + ENTRY_OFFSET],
						entries[e + ENTRY_COUNT]);
					this.polygonClipStarted(e);
					if (scope) this.scopeClips[index] = e;
					break;
				case POLYGON_CLIP_END:
					clipper.clipEnd();
					if (scope) this.scopeClips[index] = -1;
					break;
				case VECTOR:
					vectorScissor = entries[e + ENTRY_SCISSOR];
					break;
				case SCOPE_END:
					this.composite(entries[e + ENTRY_SCOPE], targetScope);
					break;
				case RASTER:
					this.raster(e, entries[e + ENTRY_SCISSOR]);
					break;
				default:
					throw new Error(`Unexpected entry type: ${entries[e]}`);
			}
		}
		if (scope) this.scopeScissors[index] = vectorScissor;
		return d;
	}

	/** @param scissor The {@link RenderSnapshot.ENTRY_SCISSOR} to scissor the draw state to, or -1. */
	private raster (e: number, scissor: number) {
		const snapshot = this.renderPlan.snapshot;
		const entries = snapshot.entries;
		let blend = entries[e + ENTRY_BLEND];
		const pmaAdd = blend === BLEND_ADDITIVE && snapshot.pmaColors;
		if (pmaAdd) blend = BLEND_NORMAL;
		if (this.memberBlend !== -1) blend = this.memberBlend;
		const preblend = CommandWriter.preblend(blend);
		const color = entries[e + ENTRY_COLOR];
		let light = snapshot.colors[color], dark = snapshot.darkColors[color];
		const vertices = this.source;
		const tint = entries[e + ENTRY_TINT];
		if (tint !== -1 || pmaAdd) {
			vertices.color = light;
			vertices.darkColor = dark;
			vertices.pmaColors = snapshot.pmaColors;
			if (tint !== -1) vertices.tint(snapshot.geometry, tint);
			if (pmaAdd) vertices.additive(); // After the tint, whose add term scales by alpha.
			light = vertices.color;
			dark = vertices.darkColor;
		}
		const clipper = this.clipper;
		let partial = false;
		if (clipper.isClipping()) {
			this.arrays(e, vertices);
			// biome-ignore lint/style/noNonNullAssertion: arrays sets the positions.
			const visibility = clipper.visibility(vertices.positions!, vertices.positionOffset, vertices.vertexCount);
			if (visibility === Visibility.Hidden) return;
			partial = visibility === Visibility.Partial;
		}
		const state = this.getRasterState(blend, preblend, this.buffered ? this.renderPlan.alias(entries[e + ENTRY_CLIP]) : -1,
			scissor);
		if (partial)
			this.clipped(state, e, light, dark);
		else
			this.rasterDraw(state, entries, e, light, dark);
	}

	private rasterDraw (state: number, entries: Int32Array, e: number, light: number, dark: number) {
		if (entries[e + ENTRY_COUNT] > this.maxRasterFloats) // Out of line, keeping this method small enough to inline.
			this.splitDraw(state, entries, e, 0, entries[e + ENTRY_INDEX_COUNT], light, dark);
		else
			this.sourceDraw(state, entries, e, 0, entries[e + ENTRY_INDEX_COUNT], light, dark);
	}

	/** Draws an index range of the entry's source arrays. */
	private sourceDraw (state: number, entries: Int32Array, e: number, indexOffset: number, indexCount: number, light: number,
		dark: number) {
		const out = this.commands;
		const d = out.commandsSize;
		let c = out.commands;
		if (c.length < d + DRAW_SIZE) out.commands = c = Utils.grow(c, d, DRAW_SIZE);
		out.commandsSize = d + DRAW_SIZE;
		c[d] = DRAW;
		c[d + DRAW_STATE] = state;
		c[d + DRAW_TEXTURE] = ~(this.objectsStart + entries[e + ENTRY_OBJECT] + 1);
		c[d + DRAW_GEOMETRY] = GEOMETRY_RASTER;
		c[d + RASTER_POSITIONS] = this.geometryObject;
		c[d + RASTER_POSITION_OFFSET] = entries[e + ENTRY_OFFSET];
		c[d + RASTER_UVS] = this.uvsStart + entries[e + ENTRY_UVS];
		c[d + RASTER_UV_OFFSET] = 0;
		c[d + RASTER_INDICES] = this.indicesStart + entries[e + ENTRY_UVS];
		c[d + RASTER_INDEX_OFFSET] = indexOffset;
		c[d + RASTER_INDEX_COUNT] = indexCount;
		c[d + RASTER_VERTEX_COUNT] = entries[e + ENTRY_COUNT] >> 1;
		c[d + RASTER_LIGHT] = light;
		c[d + RASTER_DARK] = dark;
		c[d + DRAW_ORDER] = entries[e + ENTRY_DRAW_ORDER];
	}

	/** Copies an index range of the entry's source arrays into draws that fit maxRasterVertices. */
	private splitDraw (state: number, entries: Int32Array, e: number, indexOffset: number, indexCount: number, light: number,
		dark: number) {
		const snapshot = this.renderPlan.snapshot;
		const source = snapshot.indices[entries[e + ENTRY_UVS]];
		const indices = this.sourceIndices.setSize(indexCount);
		for (let i = 0; i < indexCount; i++) // A number[] or Uint16Array into an Int32Array.
			indices[i] = source[indexOffset + i];
		this.split(state, e, snapshot.geometry, entries[e + ENTRY_OFFSET], snapshot.uvs[entries[e + ENTRY_UVS]], indices, indexCount,
			entries[e + ENTRY_COUNT] >> 1, light, dark);
	}

	/** Clips the triangles in chunks whose worst case output fits maxRasterVertices. A run of chunks the clip leaves whole draws
	 * from the source when it has at least as many indices as the source has vertices, so it transfers no more than its copy. */
	private clipped (state: number, e: number, light: number, dark: number) {
		const vertices = this.source;
		const clipper = this.clipper;
		const indexCount = vertices.indexCount, vertexCount = vertices.vertexCount, max = this.maxRasterVertices;
		const sourceRun = vertexCount <= max ? vertexCount : INT_MAX; // The run length drawn from the source.
		this.cpuClipped(e, indexCount);
		const chunk = Vertices.clipChunk(clipper, max);
		const out = this.commands;
		const positions = out.clipPositions, uvs = out.clipUvs;
		const indices = out.clipIndices;
		const entries = this.renderPlan.snapshot.entries;
		const wide = clipper.maxClippedVertices() > max; // A triangle's output may not fit: clip to int indices, then split.
		const splitPositions = this.splitPositions, splitUvs = this.splitUvs;
		const splitIndices = this.splitIndices;
		// biome-ignore-start lint/style/noNonNullAssertion: arrays set them when the clip started.
		const sourcePositions = vertices.positions!, sourceIndices = vertices.indices!, sourceUvs = vertices.uvs!;
		// biome-ignore-end lint/style/noNonNullAssertion: arrays set them when the clip started.
		let run = -1, runV = 0, runT = 0; // The unclipped run's first index and arena offsets.
		for (let i = 0; i < indexCount; i += chunk) {
			const count = Math.min(chunk, indexCount - i), v = positions.size, t = indices.size;
			let clipping: boolean;
			if (wide) {
				splitPositions.size = 0;
				splitUvs.size = 0;
				splitIndices.size = 0;
				clipping = clipper.clipTriangles(sourcePositions, vertices.positionOffset, sourceIndices, i, count, sourceUvs,
					vertices.uvOffset, splitPositions, splitUvs, splitIndices);
			} else {
				clipping = clipper.clipTriangles(sourcePositions, vertices.positionOffset, sourceIndices, i, count, sourceUvs,
					vertices.uvOffset, positions, uvs, indices);
			}
			if (!clipping) { // Unless wide, the arenas end with a de-indexed copy.
				if (run === -1) {
					run = i;
					runV = v;
					runT = t;
				}
				if (!wide && i + count - run >= sourceRun) { // Drop the copies.
					positions.size = runV;
					uvs.size = runV;
					indices.size = runT;
				}
				continue;
			}
			if (run !== -1) {
				this.unclippedRun(state, entries, e, run, i, runV, runT, chunk, sourceRun, wide, light, dark);
				run = -1;
			}
			if (wide) {
				if (splitIndices.size > 0) {
					this.split(state, e, splitPositions.items, 0, splitUvs.items, splitIndices.items, splitIndices.size,
						splitPositions.size >> 1, light, dark);
				}
			} else if (indices.size > t) //
				this.copiedDraw(state, e, v, t, (positions.size - v) >> 1, indices.size - t, light, dark);
		}
		if (run !== -1) this.unclippedRun(state, entries, e, run, indexCount, runV, runT, chunk, sourceRun, wide, light, dark);
	}

	/** Draws the source index range from `from` to `to` the clip left whole. Unless wide or drawn from the source, the arenas have
	 * its de-indexed copy at `v` and `t`, chunk by chunk. */
	private unclippedRun (state: number, entries: Int32Array, e: number, from: number, to: number, v: number, t: number,
		chunk: number, sourceRun: number, wide: boolean, light: number, dark: number) {
		const count = to - from;
		if (count === entries[e + ENTRY_INDEX_COUNT]) {
			if (!wide) { // The copy is last.
				const out = this.commands;
				out.clipPositions.size = v;
				out.clipUvs.size = v;
				out.clipIndices.size = t;
			}
			this.rasterDraw(state, entries, e, light, dark);
		} else if (count >= sourceRun)
			this.sourceDraw(state, entries, e, from, count, light, dark);
		else if (wide)
			this.splitDraw(state, entries, e, from, count, light, dark);
		else {
			for (let i = from; i < to; i += chunk, v += chunk << 1, t += chunk) {
				const n = Math.min(chunk, to - i);
				this.copiedDraw(state, e, v, t, n, n, light, dark);
			}
		}
	}

	/** Copies triangles into the clip arenas as draws of at most maxRasterVertices vertices, in order.
	 * @param positionOffset The first vertex in positions. UVs start at 0. */
	private split (state: number, e: number, sourcePositions: NumberArrayLike, positionOffset: number, sourceUvs: NumberArrayLike,
		sourceIndices: Int32Array, indexCount: number, vertexCount: number, light: number, dark: number) {
		const max = this.maxRasterVertices, floats = Math.min(max, vertexCount) << 1;
		let remap = this.remap;
		if (remap.length < vertexCount) { // -1 between uses.
			this.remap = remap = new Int32Array(vertexCount);
			remap.fill(-1);
		}
		const out = this.commands;
		const positions = out.clipPositions, uvs = out.clipUvs;
		const indices = out.clipIndices;
		for (let i = 0; i < indexCount;) {
			const start = i, v = positions.size, t = indices.size, n = indexCount;
			let added = 0;
			const p = positions.ensureCapacity(floats), u = uvs.ensureCapacity(floats);
			const x = indices.ensureCapacity(n - i);
			let xi = t;
			for (; i < n; i += 3) {
				const a = sourceIndices[i], b = sourceIndices[i + 1], c = sourceIndices[i + 2];
				if (added + (remap[a] >>> 31) + (remap[b] >>> 31) + (remap[c] >>> 31) > max) break;
				for (let k = i, kn = i + 3; k < kn; k++) {
					const s = sourceIndices[k];
					let r = remap[s];
					if (r === -1) {
						remap[s] = r = added++;
						const o = v + (r << 1), ps = positionOffset + (s << 1), us = s << 1;
						p[o] = sourcePositions[ps];
						p[o + 1] = sourcePositions[ps + 1];
						u[o] = sourceUvs[us];
						u[o + 1] = sourceUvs[us + 1];
					}
					x[xi++] = r;
				}
			}
			positions.size = v + (added << 1);
			uvs.size = positions.size;
			indices.size = xi;
			for (let k = start; k < i; k++)
				remap[sourceIndices[k]] = -1;
			this.copiedDraw(state, e, v, t, added, xi - t, light, dark);
		}
	}

	private copiedDraw (state: number, e: number, v: number, t: number, vertexCount: number, indexCount: number, light: number,
		dark: number) {
		const out = this.commands;
		const d = out.draw(state, GEOMETRY_RASTER);
		const c = out.commands;
		const entries = this.renderPlan.snapshot.entries;
		c[d + DRAW_TEXTURE] = ~(this.objectsStart + entries[e + ENTRY_OBJECT] + 1);
		c[d + RASTER_POSITIONS] = OBJECT_CLIP_POSITIONS;
		c[d + RASTER_POSITION_OFFSET] = v;
		c[d + RASTER_UVS] = OBJECT_CLIP_UVS;
		c[d + RASTER_UV_OFFSET] = v;
		c[d + RASTER_INDICES] = OBJECT_CLIP_INDICES;
		c[d + RASTER_INDEX_OFFSET] = t;
		c[d + RASTER_INDEX_COUNT] = indexCount;
		c[d + RASTER_VERTEX_COUNT] = vertexCount;
		c[d + RASTER_LIGHT] = light;
		c[d + RASTER_DARK] = dark;
		c[d + DRAW_ORDER] = entries[e + ENTRY_DRAW_ORDER];
	}

	private arrays (e: number, vertices: Vertices) {
		const snapshot = this.renderPlan.snapshot;
		const entries = snapshot.entries;
		const arrays = entries[e + ENTRY_UVS];
		vertices.positions = snapshot.geometry;
		vertices.positionOffset = entries[e + ENTRY_OFFSET];
		vertices.uvs = snapshot.uvs[arrays];
		vertices.uvOffset = 0;
		vertices.indices = snapshot.indices[arrays];
		vertices.indexOffset = 0;
		vertices.vertexCount = entries[e + ENTRY_COUNT] >> 1;
		vertices.indexCount = entries[e + ENTRY_INDEX_COUNT];
	}

	private getRasterState (blend: number, preblend: number, job: number, scissor: number): number {
		if (this.rasterState !== -1 && blend === this.rasterBlend && preblend === this.rasterPreblend && job === this.rasterJob
			&& scissor === this.rasterScissor) return this.rasterState;
		return this.newRasterState(blend, preblend, job, scissor);
	}

	private newRasterState (blend: number, preblend: number, job: number, scissor: number): number {
		const out = this.commands, plan = this.renderPlan;
		let u = this.rasterUniforms;
		if (u === -1 || preblend !== this.rasterPreblend || job !== this.rasterJob) {
			u = out.uniforms(plan.combined.values);
			out.viewport(u, this.passX, this.passY, this.passWidth, this.passHeight);
			let clip = NONE;
			if (job !== -1) {
				const resources = this.resources;
				clip = resources.clipPage(plan.clipPage(job));
				const scaleX = 1 / resources.width(clip), scaleY = 1 / resources.height(clip);
				out.vec4(u + UNIFORM_CLIP_MAP, scaleX, scaleY, (this.targetX - plan.clipX(job)) * scaleX,
					(this.targetY - plan.clipY(job)) * scaleY);
			}
			out.vec4(u + UNIFORM_FLAGS, this.rasterPmaMode, preblend, 0, 0);
			this.rasterUniforms = u;
			this.rasterPreblend = preblend;
			this.rasterJob = job;
			this.rasterClip = clip;
		}
		const variant = (job !== -1 ? RASTER_GROUP_CLIP : 0) | (preblend !== 0 ? RASTER_PREBLEND : 0);
		let state: number;
		if (scissor === -1) {
			state = out.state(PROGRAM_RASTER, variant, blend, this.passState, this.passX, this.passY, this.passWidth, this.passHeight,
				u);
		} else {
			state = out.state(PROGRAM_RASTER, variant, blend, RenderCompiler.scissorFlags(this.passState), this.passX, this.passY,
				this.passWidth, this.passHeight, u);
			const rect = this.scissorRect(scissor);
			out.scissor(state, rect[0] - this.targetX, rect[1] - this.targetY, rect[2], rect[3]);
		}
		out.states[state + STATE_CLIP] = this.rasterClip;
		this.rasterState = state;
		this.rasterBlend = blend;
		this.rasterScissor = scissor;
		return state;
	}

	/** The window rect of a scissor, computed once per section for consecutive draws sharing it. */
	private scissorRect (scissor: number): Int32Array {
		const rect = this.scissorRectValues;
		if (scissor !== this.scissorOffset) {
			this.scissorOffset = scissor;
			this.renderPlan.scissor(scissor, rect);
		}
		return rect;
	}

	/** Pass state flags with the scissor rect: within the host's in the main pass, else the target's. */
	private static scissorFlags (flags: number): number {
		return flags & ~SCISSOR_MASK | ((flags & SCISSOR_MASK) === SCISSOR_HOST ? SCISSOR_HOST_RECT : SCISSOR_RECT);
	}

	private composite (scope: number, targetScope: number) {
		const plan = this.renderPlan;
		const snapshot = plan.snapshot;
		const out = this.commands;
		const resources = this.resources;
		const scopes = snapshot.scopes.items, bounds = plan.scopeBounds;
		const bx = bounds[scope], by = bounds[scope + 1], bw = bounds[scope + 2], bh = bounds[scope + 3];
		const buffer = this.buffer(scope), textureWidth = resources.width(buffer), textureHeight = resources.height(buffer);
		const originX = plan.scopeX(scope), originY = plan.scopeY(scope);

		const geometry = snapshot.geometry;
		const color = scopes[scope + SCOPE_COLOR];

		// A special mode blends in the program with a copy of the target's content.
		let blend = plan.scopeBlends[scope / SCOPE_SIZE], variant = 0, preblend = 0, backdrop = NONE;
		const amount = scopes[scope + SCOPE_AMOUNT], darkAlpha = scopes[scope + SCOPE_BLEND] < BLEND_DARKER_COLOR ? amount : 0;
		let fill = 0;
		if (blend === BLEND_NORMAL)
			blend = BLEND_COMPOSITE;
		else if (blend >= BLEND_DARKER_COLOR) {
			backdrop = this.scopeBackdrops[scope / SCOPE_SIZE]; // Copied by backdropPasses.
			variant = COMPOSITE_BACKDROP;
			fill = amount * (1 / 255);
			const spill = scopes[scope + SCOPE_SPILL] !== 0;
			preblend = spill ? -blend : blend;
			blend = spill ? BLEND_COMPOSITE : BLEND_BACKDROP;
		} else {
			preblend = CommandWriter.preblend(blend);
			if (preblend !== 0 && blend !== BLEND_LIGHTEN) variant = COMPOSITE_PREBLEND; // Lighten's output is unchanged.
		}

		const clip = plan.alias(scopes[scope + SCOPE_CLIP]);
		let clipPage = NONE;
		const u = out.uniforms(plan.combined.values);
		out.viewport(u, this.passX, this.passY, this.passWidth, this.passHeight);
		out.vec4(u + UNIFORM_FLAGS, 1, preblend, fill, 0);
		if (clip !== -1) { // COMPOSITE_SCREEN maps window coordinates, COMPOSITE the buffer's UVs.
			clipPage = resources.clipPage(plan.clipPage(clip));
			const clipX = plan.clipX(clip), clipY = plan.clipY(clip);
			if (plan.projective) {
				const scaleX = 1 / resources.width(clipPage), scaleY = 1 / resources.height(clipPage);
				out.vec4(u + UNIFORM_CLIP_MAP, scaleX, scaleY, (this.targetX - clipX) * scaleX, (this.targetY - clipY) * scaleY);
			} else {
				const clipW = resources.width(clipPage), clipH = resources.height(clipPage);
				out.vec4(u + UNIFORM_CLIP_MAP, textureWidth / clipW, textureHeight / clipH, (originX - clipX) / clipW,
					(originY - clipY) / clipH);
			}
		}
		const d = this.compositeDraw(u, variant, blend, this.passState, bx, by, bw, bh, originX, originY, textureWidth,
			textureHeight, this.targetX, this.targetY);
		if (d !== -1) {
			const c = out.commands;
			c[d + DRAW_TEXTURE] = buffer;
			c[d + DRAW_ORDER] = scopes[scope + SCOPE_DRAW_ORDER];
			out.states[c[d + DRAW_STATE] + STATE_CLIP] = clipPage;
			out.states[c[d + DRAW_STATE] + STATE_PAINT] = backdrop;
			const pair = out.colors(geometry[color], geometry[color + 1], geometry[color + 2], geometry[color + 3],
				geometry[color + 4], geometry[color + 5], geometry[color + 6]);
			if (darkAlpha !== 0) out.values[pair + 7] = (darkAlpha + 0.5) * (1 / 255); // Packing truncates.
			c[d + QUAD_COLOR] = pair;
		}
		const page = plan.scopeRegions[scope / SCOPE_SIZE * 3];
		if (--this.pageLeft[page] === 0) resources.freeBuffer(buffer, this.millis, targetScope === -1); // Main passes sample until reset.
	}

	/** Draws the window rect from a texture whose origin is at window `textureX,textureY`, in a pass whose target origin is at
	 * window `targetX,targetY`: projective views draw COMPOSITE_SCREEN horizon clipped quads mapping window coordinates, others a
	 * COMPOSITE quad with UVs.
	 * @returns The draw, or -1 when the horizon culls the rect. */
	private compositeDraw (u: number, variant: number, blend: number, flags: number, bx: number, by: number, bw: number,
		bh: number, textureX: number, textureY: number, textureWidth: number, textureHeight: number, targetX: number, targetY: number)
		: number {
		const plan = this.renderPlan;
		const out = this.commands;
		const passX = this.passX, passY = this.passY, passWidth = this.passWidth, passHeight = this.passHeight;
		if (plan.projective) {
			const x = textureX - targetX, y = textureY - targetY, scaleX = 1 / textureWidth, scaleY = 1 / textureHeight;
			out.vec4(u + UNIFORM_TEXTURE_MAP, scaleX, scaleY, -x * scaleX, -y * scaleY);
			const count = plan.compositeQuadsHorizon(bx, by, bw, bh, this.quadValues);
			if (count === 0) return -1;
			return this.quads(out.state(PROGRAM_COMPOSITE_SCREEN, variant, blend, flags, passX, passY, passWidth, passHeight, u),
				count, 0, 0, 0, 0);
		}
		const width = textureWidth, height = textureHeight, u1 = (bx - textureX) / width, v1 = (by - textureY) / height;
		plan.compositeQuad(bx, by, bw, bh, this.quadValues);
		return this.quads(out.state(PROGRAM_COMPOSITE, variant, blend, flags, passX, passY, passWidth, passHeight, u), 1, u1, v1,
			u1 + bw / width, v1 + bh / height);
	}

	private quads (state: number, count: number, u: number, v: number, u2: number, v2: number): number {
		const out = this.commands;
		const quads = this.quadValues;
		const floats = count << 4, o = out.reserveValues(floats);
		const values = out.values;
		for (let i = 0; i < floats; i += 4) {
			values[o + i] = quads[i];
			values[o + i + 1] = quads[i + 1];
			values[o + i + 2] = quads[i + 2] === 0 ? u : u2;
			values[o + i + 3] = quads[i + 3] === 0 ? v : v2;
		}
		const d = out.draw(state, GEOMETRY_QUAD);
		const c = out.commands;
		c[d + QUAD_VALUES] = o;
		c[d + QUAD_COUNT] = count;
		return d;
	}

	/** Releases the product, keeping the recording to plan again. */
	reset () {
		this.productOpen = false;
		this.compiled = false;
		this.targetUsed = 0;
		this.renderPlan.clear();
		this.renderPlan.clearClipPages();
		const resources = this.resources;
		if (this.vector != null) this.vector.reset(resources);
		this.commands.clear();
		this.clipper.clipEnd();
		this.clipGroupJob = -1;
		this.memberBlend = -1;
		this.polygonEntry = -1;
		this.clipPathPushed = false;
		this.scissorPushed = -1;
		this.groupDepth = 0;
		const pageLeft = this.pageLeft;
		for (let i = 0, n = pageLeft.length; i < n; i++) { // Those an exception left obtained.
			if (pageLeft[i] === 0) continue;
			resources.freeBuffer(this.pageBuffers[i], this.millis, false);
			pageLeft[i] = 0;
		}
		this.releaseBackdrops();
		resources.endClip(this.millis);
		resources.endBuffers(this.millis);
	}

	/** Releases the recording, plan, product, and caches, so the skeletons, attachments, and textures they reference can be freed.
	 * Keeps the resource table. */
	clear () {
		this.reset();
		this.commands.retireMarkers(true);
		this.snapshot.clear();
		this.source.clear();
		this.commands.releaseObjects();
		if (this.vector != null) this.vector.clear();
		if (this.paths != null) this.paths.clear();
	}

	/** Releases every resource id, eg when the backend disposes its objects. The next sections create them again. */
	releaseResources () {
		this.resources.releaseAll();
		if (this.vector != null) this.vector.releaseResources();
	}

	/** True if content was omitted since {@link clearOmitted}: unsupported by the config or device, or over the budgets. Kept
	 * without {@link RenderSettings.RENDER_METRICS}. */
	getOmitted (): boolean {
		return this.omitted;
	}

	clearOmitted () {
		this.omitted = false;
	}

	/** Returns the live metrics. */
	getMetrics (): Metrics {
		const metrics = this.metrics, resources = this.resources;
		if (this.vector != null) this.vector.updateMetrics(resources);
		if (this.paths != null) metrics.cacheBytes = this.paths.cacheBytes();
		metrics.groupClipPageBytes = resources.clipPageBytes();
		metrics.groupPageBytes = resources.bufferTexels() * 4;
		return metrics;
	}

	getCommands (): RenderCommands {
		return this.commands;
	}

	getResources (): RenderResources {
		return this.resources;
	}

	/** Called after the clipper starts a polygon clip, at its POLYGON_CLIP entry.
	 * @internal */
	polygonClipStarted (entry: number) {
	}

	/** Called before CPU clipping a raster draw.
	 * @internal */
	cpuClipped (entry: number, indexCount: number) {
	}

	private static hidden (style: Style, block: NumberArrayLike, offset: number): boolean {
		const o = offset + style.blockIndex;
		return block[o + Style.VISIBLE] === 0 || block[o + Style.A] <= 0;
	}

	private static clipRemap (geometry: Float32Array, remap: number, values: Float32Array, offset: number) {
		const softness = Math.max(geometry[remap + 1], CLIP_SOFTNESS_MIN);
		values[offset] = geometry[remap] * (1 + softness) - softness * 0.5;
		values[offset + 1] = softness;
	}

	private static rasterTables (snapshot: RenderSnapshot, e: number): boolean {
		const entries = snapshot.entries;
		const type = entries[e];
		return type === RASTER || (type === CLIP_SOURCE && !(snapshot.objects[entries[e + ENTRY_OBJECT]] instanceof ShapeAttachment));
	}
}
