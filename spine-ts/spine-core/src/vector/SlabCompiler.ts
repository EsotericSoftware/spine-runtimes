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

import { RegionAttachment } from "../attachments/RegionAttachment.js";
import { BlendMode } from "../BlendMode.js";
import { Matrix4 } from "../Matrix4.js";
import { Metrics } from "../render/Metrics.js";
import { RenderCommands } from "../render/RenderCommands.js";
import { RenderSettings } from "../render/RenderSettings.js";
import { RenderSnapshot } from "../render/RenderSnapshot.js";
import type { SkeletonClipper } from "../SkeletonClipper.js";
import type { Texture, TextureRegion } from "../Texture.js";
import { MathUtils, type NumberArrayLike, Utils } from "../Utils.js";
import type { BinCacheEntry } from "./BinCacheEntry.js";
import { Binner } from "./Binner.js";
import type { Feather } from "./Feather.js";
import type { Paint } from "./Paint.js";
import { Painter } from "./Painter.js";
import type { ShapeAttachment } from "./ShapeAttachment.js";
import { type ShapeCaches, ShapeCompiler } from "./ShapeCompiler.js";
import { SlabPainter } from "./SlabPainter.js";
import { SlabProduct } from "./SlabProduct.js";
import { Space } from "./Space.js";
import type { Stroke } from "./Stroke.js";
import type { Style } from "./Style.js";

const FEATHER_PROJECTIVE = 3;
const POLYGON_PAGES = (Binner.RUN_POLYGON_PAGE >>> Binner.RUN_POLYGON_SHIFT) + 1;
const QUAD_FLOATS = RenderCommands.MESH_VERTEX_SIZE * 4;
const INT_MAX = 2147483647, FLOAT_MAX = MathUtils.floatMax;
const { CACHE_HIT, CACHE_CAPTURE, CACHE_BIN, CACHE_DROP } = ShapeCompiler;
const {
	BATCH_MESH_PAGE, BATCH_SLAB, BATCH_SLABS, BATCH_DATA_PAGE, BATCH_BLEND_RUN, BATCH_BLEND_RUNS, BATCH_PAINT_TEXTURE,
	BATCH_FEATHER_PAGE, BATCH_POLYGON_PAGE, BATCH_POLYGON_JOB, BATCH_POLYGON_X, BATCH_POLYGON_Y, BATCH_GROUP_CLIP,
	BATCH_GROUP_CLIP_TARGET_X, BATCH_GROUP_CLIP_TARGET_Y, BATCH_FLAGS, BATCH_SIZE, FLAG_COVERAGE, FLAG_PMA_TEXTURES, FLAG_POLYGON,
	FLAG_POLYGON_UNIFORM, FLAG_POLYGON_PER_RUN, FLAG_GRADIENT, FLAG_INNER_FEATHER, BORDER, POLYGON_JOB_REGION, POLYGON_JOB_WINDOW,
	POLYGON_JOB_INVERSE, POLYGON_JOB_TRIANGLES, POLYGON_JOB_GROUP_CLIP, POLYGON_JOB_GROUP_CLIP_TARGET, POLYGON_JOB_PAGE,
	POLYGON_JOB_VIEWPORT, POLYGON_JOB_SIZE, POLYGON_BATCH_VERTICES, POLYGON_BATCH_TRIANGLES, POLYGON_BATCH_JOBS_END,
	POLYGON_BATCH_SIZE, FEATHER_JOB_SLAB, FEATHER_JOB_SLABS, FEATHER_JOB_BOUNDS, FEATHER_JOB_VIEWPORT, FEATHER_JOB_REGION,
	FEATHER_JOB_SCALE_X, FEATHER_JOB_SCALE_Y, FEATHER_JOB_OFFSET_X, FEATHER_JOB_OFFSET_Y, FEATHER_JOB_PROJECTION_X,
	FEATHER_JOB_PROJECTION_Y, FEATHER_JOB_PAGE, FEATHER_JOB_MESH_PAGE, FEATHER_JOB_DATA_PAGE, FEATHER_JOB_SIZE, FEATHER_PATCH_SIZE
} = SlabProduct;

/** The smallest power of two greater than or equal to the value. */
function nextPowerOfTwo (value: number): number {
	if (value === 0) return 1;
	value--;
	value |= value >> 1;
	value |= value >> 2;
	value |= value >> 4;
	value |= value >> 8;
	value |= value >> 16;
	return value + 1;
}

/** The GPU slab backend of {@link ShapeCompiler}: packs binned slabs into the {@link SlabProduct}'s batches (split where state
 * changes), mesh and data pages, polygon clip spans and jobs, group clips, and reduced resolution feather jobs. The plans
 * compiled until {@link reset} form one product, appending to its pages and atlases. Owned by {@link SlabEmitter}.
 * @internal */
export class SlabCompiler extends ShapeCompiler {
	static readonly GUTTER = 2;
	static readonly SLAB_BYTES = QUAD_FLOATS * 4 * 2 + 12;

	readonly product: SlabProduct;
	private readonly featherSpace = new Space();
	private readonly bufferedFeathers: boolean;
	private readonly r8Target: boolean;
	readonly maxTextureSize: number;
	maxPolygonSize = RenderSettings.BUDGET_CLIP_PAGE_SIZE;
	maxFeatherSize = RenderSettings.BUDGET_FEATHER_PAGE_SIZE;
	maxMeshSlabs = 0;
	maxMeshPages = 0;
	productOpen = false;
	pmaTextures = false;
	private targetBudget = 0;
	private firstUnit = false;
	private cut = false;
	private compileDropped = 0;
	private readonly compileMark = new Metrics();
	private coverageDark = false;
	private readonly contentBounds: Int32Array = new Int32Array(4);

	private currentPaintTexture: Texture | null = null;
	private paintTextureSampled = false;
	private groupClipJob = -1;
	private groupClipSource = -1;
	private groupClipTargetX = 0;
	private groupClipTargetY = 0;

	private polygonInverse = false;
	private polygonPacked = false;
	private polygonPerRun = false;
	private polygonVersion = 0;
	private packedVersion = -1;
	private packedTriangles = 0;
	private uniformPolygon = -1;
	private polygonAttachment: object | null = null;
	private polygonVertices: Float32Array = Utils.emptyf;
	private polygonTriangles: Uint16Array = Utils.emptys;
	private polygonVerticesSize = 0;
	private polygonTrianglesSize = 0;
	private styleFlags = 0;

	private spanOpen = false;
	private spanUniform = false;
	private spanRecord = -1;
	private readonly spanMark = new Mark();

	private featherPending = false;
	private featherOpen = false;
	private featherPage = -1;
	private readonly featherMark = new Mark();
	private paintAnchors: Float32Array = Utils.emptyf;

	constructor (product: SlabProduct, binner: Binner, painter: Painter, metrics: Metrics, bufferedFeathers: boolean,
		maxTextureSize: number, r8Target: boolean) {
		super(binner, painter, metrics, false);
		this.product = product;
		this.bufferedFeathers = bufferedFeathers;
		this.maxTextureSize = maxTextureSize;
		this.r8Target = r8Target;
		this.maxMeshBytes(32 * 1024 * 1024);
	}

	/** Starts the product when none is open and saves the state the next plan rolls back to. */
	mark () {
		if (!this.productOpen) {
			this.productOpen = true;
			this.product.beginProduct(this.binner);
		}
		this.product.mark(this.binner);
	}

	reset () {
		this.productOpen = false;
	}

	beginPlan (retry: boolean, content: boolean, combined: Matrix4, viewportX: number, viewportY: number, viewportWidth: number,
		viewportHeight: number): boolean {
		if (!retry) this.mark();
		if (!content && this.product.batchesSize === 0) return false;
		this.begin(combined, viewportX, viewportY, viewportWidth, viewportHeight, 0);
		if (!content) return false;
		this.compileUses = this.cacheUses;
		this.binner.meshFull = false;
		this.compileDropped = this.binner.droppedContent;
		if (RenderSettings.RENDER_METRICS) this.compileMark.set(this.metrics);
		return true;
	}

	beginUnit (targetBudget: number, first: boolean) {
		this.targetBudget = targetBudget;
		this.firstUnit = first;
	}

	shape (snapshot: RenderSnapshot, entry: number, groupClipJob: number, targetX: number, targetY: number,
		clipper: SkeletonClipper) {
		if (this.cut) return;
		this.groupClip(groupClipJob, targetX, targetY);
		this.polygonClip(clipper);
		this.binner.drawIndex = snapshot.entries[entry + RenderSnapshot.ENTRY_DRAW_ORDER];
		this.compile(snapshot, entry);
	}

	coverage (snapshot: RenderSnapshot, entry: number, luminance: boolean): boolean {
		if (this.cut) return true;
		this.binner.drawIndex = -1;
		return this.compileCoverage(snapshot, entry, luminance);
	}

	boundary (): number {
		if (this.cut) return 0;
		this.closeBatch();
		return this.product.boundary();
	}

	/** Settles the unit's deferred charges: an open polygon clip span packs its page at the current viewport.
	 * @returns The target budget left, or -1 when a budget ends the plan before the unit, rolling back its content. */
	endUnit (): number {
		if (!this.cut) this.closeSpan();
		if (this.cut) {
			this.abort();
			return -1;
		}
		return this.targetBudget;
	}

	endPlan (): boolean {
		this.product.settleData(this.binner);
		if (RenderSettings.RENDER_METRICS) this.metrics.droppedVectorContent = this.binner.droppedContent;
		return this.binner.droppedContent !== this.compileDropped;
	}

	/** A style that drops for the rest of a data or mesh page holding other content compiles again on the next page, each kind at
	 * most once. */
	override compileStyle (shape: ShapeAttachment, style: Style, styleIndex: number, points: NumberArrayLike, block: NumberArrayLike,
		shapeCaches: ShapeCaches | null, space: Space, r: number, g: number, b: number, a: number) {
		const binner = this.binner, product = this.product;
		for (let dataRetried = false, meshRetried = false; ;) {
			// Only a mesh page with other content can retry: the next one may fit the style.
			const meshRetry = !meshRetried && product.meshPage + 1 < this.maxMeshPages
				&& (binner.slabs + binner.featherSlabs > 0 || binner.verticesStart > 0);
			binner.pageFull = false;
			binner.meshFull = false;
			binner.meshRetry = meshRetry;
			super.compileStyle(shape, style, styleIndex, points, block, shapeCaches, space, r, g, b, a);
			const pageFull = binner.pageFull;
			let meshFull = binner.meshFull;
			if (meshFull && !meshRetry) {
				meshFull = false;
				if (product.meshPage + 1 >= this.maxMeshPages) this.overBudget();
			}
			if (!(pageFull || meshFull) || (pageFull && dataRetried)) return;
			this.closeBatch();
			if (pageFull) {
				if (!this.beginDataPage()) return;
				dataRetried = true;
			}
			if (meshFull) {
				this.nextMeshPage();
				meshRetried = true;
			}
			binner.droppedContent--;
		}
	}

	override endCoverage () {
		this.closeBatch();
	}

	override paintTexture (texture: Texture) {
		if (texture !== this.currentPaintTexture) {
			if (this.hasSlabs() && this.paintTextureSampled) this.closeBatch();
			this.currentPaintTexture = texture;
		}
	}

	override beginStyle (texturePaint: boolean, gradient: boolean, innerFeather: boolean) {
		this.ensureSpan();
		if (texturePaint) this.paintTextureSampled = true;
		if (gradient) this.styleFlags |= FLAG_GRADIENT;
		if (innerFeather) this.styleFlags |= FLAG_INNER_FEATHER;
		if (this.featherPending) this.openFeather();
	}

	override bufferFeather (shape: ShapeAttachment, style: Style, styleIndex: number, points: NumberArrayLike,
		block: NumberArrayLike, shapeCaches: ShapeCaches | null, space: Space, bone: Space, world: boolean, stroke: Stroke | null,
		pad: number, feather: Feather, featherStrength: number, r: number, g: number, b: number, a: number): boolean {
		const pixelSize = bone.pixelSize;
		const buffer = RenderSettings.VECTOR_FEATHER_BUFFER;
		if (this.featherJob || !this.bufferedFeathers || !(buffer > 0) || !(pixelSize > 0) || this.steepFeather(featherStrength))
			return false;
		const radius = featherStrength / pixelSize;
		if (!(radius > buffer)) return false;
		const inner = feather.inner;
		if (inner && stroke != null) return false; // Stroke outlines only exist after the stroker.
		const scale = RenderSettings.VECTOR_FEATHER_RESOLUTION / (radius * 2);
		const binner = this.binner;
		if (!inner && ShapeCompiler.gradient(style) == null && style.texture == null) {
			binner.compositeColor(r, g, b, a);
			const job = this.bufferJob(shape, style, styleIndex, points, block, shapeCaches, space, scale, true);
			if (job !== -1) {
				this.ensureSpan();
				this.compositeQuad(job);
			}
			return true;
		}
		if (inner && !this.visible(world, bone, 0, null, 0)) return true;
		const dropped = binner.droppedContent;
		const job = this.bufferJob(shape, style, styleIndex, points, block, shapeCaches, space, scale, false);
		if (binner.droppedContent !== dropped || (job === -1 && !inner)) return true; // Dropped is also a page retry.
		if (world) this.updateStrokeSpace(space);
		this.consume(job, shape, style, styleIndex, points, block, shapeCaches, bone, world, pad, feather, featherStrength, scale, r,
			g, b, a);
		return true;
	}

	override evict (frameId: number) {
		super.evict(frameId);
		this.product.releaseArenas();
	}

	override clear () {
		super.clear();
		this.currentPaintTexture = null;
		this.polygonAttachment = null;
	}

	maxMeshBytes (bytes: number) {
		const budgetSlabs = Math.max(1, (bytes / SlabCompiler.SLAB_BYTES) | 0);
		this.maxMeshSlabs = Math.min(Binner.MAX_SLABS, budgetSlabs);
		this.maxMeshPages = Math.max(1, (budgetSlabs / this.maxMeshSlabs) | 0);
		this.binner.maxBatchSlabs = this.maxMeshSlabs;
	}

	private hasSlabs (): boolean {
		return this.binner.slabs > 0 || this.binner.featherSlabs > 0;
	}

	private closeBatch () {
		if (this.emitBatch() !== -1) this.beginBatch();
	}

	beginBatch () {
		this.binner.beginBatch();
		this.paintTextureSampled = false;
		this.featherPage = -1;
		this.uniformPolygon = -1;
		this.polygonPacked = false;
		this.polygonPerRun = false;
		this.styleFlags = 0;
		this.stage();
	}

	private stage () {
		const page = this.product.ensureMeshPage();
		const binner = this.binner;
		binner.vertices = page.staging;
		binner.verticesStart = binner.verticesSize = page.stagedFloats;
		binner.maxBatchSlabs = this.maxMeshSlabs - page.stagedSlabs();
	}

	private nextMeshPage (): boolean {
		const product = this.product;
		if (product.meshPage + 1 >= this.maxMeshPages) return false;
		product.meshPage++;
		this.stage();
		return true;
	}

	private abort () {
		this.abortedFrom = this.compileUses;
		this.abortedTo = this.cacheUses;
		this.binner.droppedContent = this.compileDropped;
		if (RenderSettings.RENDER_METRICS) {
			const metrics = this.metrics;
			const binned = metrics.binnedSegments;
			const bin = metrics.binNanos, sort = metrics.sortNanos, sweep = metrics.sweepNanos, cache = metrics.cacheNanos;
			metrics.set(this.compileMark);
			metrics.binnedSegments = binned;
			metrics.binNanos = bin;
			metrics.sortNanos = sort;
			metrics.sweepNanos = sweep;
			metrics.cacheNanos = cache;
		}
	}

	/** Ends the plan before the unit whose content didn't fit. The plan's first unit drops it instead: only its content was
	 * compiled before it. */
	private overBudget () {
		if (!this.firstUnit) this.cut = true;
	}

	private beginDataPage (): boolean {
		if (this.product.beginDataPage(this.binner)) return true;
		this.overBudget();
		return false;
	}

	begin (combined: Matrix4, viewportX: number, viewportY: number, viewportWidth: number, viewportHeight: number,
		targetBudget: number) {
		if (!this.productOpen) this.mark();
		this.product.beginPlan(this.binner);
		this.binner.beginPlan();
		this.stage();
		this.cut = false;
		this.firstUnit = true;
		this.targetBudget = targetBudget;
		this.currentPaintTexture = null;
		this.paintTextureSampled = false;
		this.groupClipJob = -1;
		this.groupClipSource = -1;
		this.polygonAttachment = null;
		this.spanOpen = false;
		this.spanRecord = -1;
		this.uniformPolygon = -1;
		this.polygonPacked = false;
		this.polygonPerRun = false;
		this.styleFlags = 0;
		this.packedVersion = -1;
		this.featherPage = -1;
		this.featherPending = false;
		this.featherOpen = false;
		this.binner.bounded = false;
		this.view(combined, viewportX, viewportY, viewportWidth, viewportHeight);
	}

	polygonClip (clipper: SkeletonClipper) {
		const attachment = clipper.clipAttachment;
		if (attachment == null) {
			if (this.polygonAttachment == null) return;
			this.polygonChange();
			this.polygonAttachment = null;
			return;
		}
		if (attachment === this.polygonAttachment && clipper.version === this.polygonVersion) return;
		this.polygonChange();
		this.polygonAttachment = attachment;
		this.polygonVersion = clipper.version;
		this.polygonInverse = clipper.inverse;
		const polygon = clipper.getPolygon();
		this.polygonVerticesSize = polygon.length;
		this.polygonVertices = Utils.size(this.polygonVertices, polygon.length);
		this.polygonVertices.set(polygon);
		const triangles = clipper.triangulate();
		this.polygonTrianglesSize = triangles.length;
		this.polygonTriangles = Utils.size(this.polygonTriangles, triangles.length);
		this.polygonTriangles.set(triangles);
	}

	private polygonChange () {
		if (this.hasSlabs() && this.groupClipJob !== -1)
			this.closeBatch();
		else
			this.closeSpan();
	}

	private spanMapped (): boolean {
		return this.polygonAttachment != null && !this.covering && !(this.spanOpen ? this.spanUniform : this.groupClipJob !== -1);
	}

	/** Call after the last split point. */
	private ensureSpan () {
		const binner = this.binner;
		if (this.polygonAttachment == null || this.covering) {
			binner.polygonRecord = -1;
			return;
		}
		const uniform = this.groupClipJob !== -1;
		if (!this.spanOpen) {
			this.spanOpen = true;
			this.spanUniform = uniform;
			this.spanMark.set(binner);
		}
		if (this.spanUniform) {
			binner.polygonRecord = -1;
			return;
		}
		if (this.spanRecord === -1) {
			if (binner.dataSize + 4 > binner.maxDataFloats)
				throw new Error(`Span record exceeds the data budget: ${binner.dataSize} + 4 > ${binner.maxDataFloats}`);
			this.spanRecord = binner.dataSize >> 2;
			binner.data = Utils.grow(binner.data, binner.dataSize, 4);
			binner.dataSize += 4;
		}
		binner.polygonRecord = this.spanRecord;
	}

	private closeSpan () {
		if (!this.spanOpen) return;
		this.spanOpen = false;
		const binner = this.binner;
		const mark = this.spanMark;
		let job = -1;
		if (binner.slabs > mark.slabs) {
			if (this.computeContentBounds(this.viewportX, this.viewportY, this.viewportWidth, this.viewportHeight, 0)) {
				job = this.packPolygon(false);
				if (job === -2) job = this.packPolygon(true);
			}
			if (job === -1) {
				mark.rollback(binner);
				binner.truncateRuns(mark.runs, mark.runKey);
			}
		}
		if (job === -1)
			mark.restoreBounds(binner);
		else {
			mark.unionBounds(binner);
			const product = this.product;
			const bits = product.polygonAtlas.page << Binner.RUN_POLYGON_SHIFT;
			if (bits !== binner.polygonPageBits) binner.repageRuns(mark.runs, mark.slabs, bits);
			this.polygonPacked = true;
			if (product.polygonAtlas.page > 0) this.polygonPerRun = true;
			if (this.spanUniform)
				this.uniformPolygon = job;
			else {
				const patches = product.polygonPatches = Utils.grow(product.polygonPatches, product.polygonPatchesSize, 3);
				patches[product.polygonPatchesSize] = this.spanRecord;
				patches[product.polygonPatchesSize + 1] = job;
				patches[product.polygonPatchesSize + 2] = product.dataPage;
				product.polygonPatchesSize += 3;
			}
		}
		this.spanRecord = -1;
		binner.polygonRecord = -1;
		binner.bounded = this.featherOpen;
	}

	/** Returns the job offset, -1 if dropped, or -2 to retry on a new page. */
	private packPolygon (next: boolean): number {
		const bounds = this.contentBounds;
		const bx = bounds[0], by = bounds[1], bw = bounds[2] - bx, bh = bounds[3] - by;
		const rw = bw + BORDER * 2, rh = bh + BORDER * 2;
		const stretch = nextPowerOfTwo(Math.max(rw, rh));
		const max = Math.min(this.maxTextureSize, Math.max(this.maxPolygonSize, stretch));
		const product = this.product;
		const atlas = product.polygonAtlas;
		if (rw > max || rh > max) return this.dropPolygon();
		const charge = atlas.page + (next ? 1 : 0) === POLYGON_PAGES ? -1
			: atlas.pack(rw, rh, max, this.r8Target ? 1 : 4, next, this.targetBudget);
		if (charge === -2) return -2;
		if (charge === -1) {
			this.overBudget();
			return this.dropPolygon();
		}
		this.targetBudget -= charge;
		const x = atlas.x, y = atlas.y;

		const job = product.polygonJobsSize;
		const items = product.polygonJobs = Utils.grow(product.polygonJobs, job, POLYGON_JOB_SIZE);
		items[job + POLYGON_JOB_REGION] = x;
		items[job + POLYGON_JOB_REGION + 1] = y;
		items[job + POLYGON_JOB_REGION + 2] = rw;
		items[job + POLYGON_JOB_REGION + 3] = rh;
		items[job + POLYGON_JOB_WINDOW] = bx;
		items[job + POLYGON_JOB_WINDOW + 1] = by;
		items[job + POLYGON_JOB_INVERSE] = this.polygonInverse ? 1 : 0;
		let batch: number;
		const polygonVerticesSize = this.polygonVerticesSize, polygonTrianglesSize = this.polygonTrianglesSize;
		if (this.polygonVersion === this.packedVersion)
			batch = product.polygonBatchesSize - POLYGON_BATCH_SIZE;
		else {
			batch = this.polygonBatch(polygonVerticesSize);
			const batches = product.polygonBatches;
			const vertices = product.polygonVerticesSize, triangles = product.polygonTrianglesSize;
			const base = vertices - batches[batch + POLYGON_BATCH_VERTICES] >> 1;
			product.polygonVertices = Utils.grow(product.polygonVertices, vertices, polygonVerticesSize);
			product.polygonVertices.set(this.polygonVertices.subarray(0, polygonVerticesSize), vertices);
			product.polygonVerticesSize = vertices + polygonVerticesSize;
			const indices = product.polygonTriangles = Utils.grow(product.polygonTriangles, triangles, polygonTrianglesSize);
			const source = this.polygonTriangles;
			for (let i = 0; i < polygonTrianglesSize; i++)
				indices[triangles + i] = source[i] + base;
			product.polygonTrianglesSize = triangles + polygonTrianglesSize;
			batches[batch + POLYGON_BATCH_VERTICES + 1] += polygonVerticesSize;
			batches[batch + POLYGON_BATCH_TRIANGLES + 1] += polygonTrianglesSize;
			this.packedVersion = this.polygonVersion;
			this.packedTriangles = triangles - batches[batch + POLYGON_BATCH_TRIANGLES];
		}
		items[job + POLYGON_JOB_TRIANGLES] = this.packedTriangles;
		items[job + POLYGON_JOB_TRIANGLES + 1] = polygonTrianglesSize;
		product.polygonBatches[batch + POLYGON_BATCH_JOBS_END] = job + POLYGON_JOB_SIZE;
		if (this.groupClipJob === -1)
			items[job + POLYGON_JOB_GROUP_CLIP] = 0;
		else {
			items[job + POLYGON_JOB_GROUP_CLIP] = 1 + this.groupClipSource;
			items[job + POLYGON_JOB_GROUP_CLIP_TARGET] = this.groupClipTargetX;
			items[job + POLYGON_JOB_GROUP_CLIP_TARGET + 1] = this.groupClipTargetY;
		}
		items[job + POLYGON_JOB_PAGE] = atlas.page;
		items[job + POLYGON_JOB_VIEWPORT] = this.viewportX;
		items[job + POLYGON_JOB_VIEWPORT + 1] = this.viewportY;
		items[job + POLYGON_JOB_VIEWPORT + 2] = this.viewportWidth;
		items[job + POLYGON_JOB_VIEWPORT + 3] = this.viewportHeight;
		product.polygonJobsSize = job + POLYGON_JOB_SIZE;
		return job;
	}

	private polygonBatch (floats: number): number {
		const product = this.product;
		let batch = product.polygonBatchesSize - POLYGON_BATCH_SIZE;
		let batches = product.polygonBatches;
		if (batch >= product.polygonBatchStart && batches[batch + POLYGON_BATCH_VERTICES + 1] + floats >> 1 <= 65536) return batch;
		batch = product.polygonBatchesSize;
		batches = product.polygonBatches = Utils.grow(batches, batch, POLYGON_BATCH_SIZE);
		product.polygonBatchesSize = batch + POLYGON_BATCH_SIZE;
		const vertices = product.polygonVerticesSize, triangles = product.polygonTrianglesSize;
		batches[batch + POLYGON_BATCH_VERTICES] = vertices;
		batches[batch + POLYGON_BATCH_VERTICES + 1] = 8;
		batches[batch + POLYGON_BATCH_TRIANGLES] = triangles;
		batches[batch + POLYGON_BATCH_TRIANGLES + 1] = 6;
		product.polygonVertices = Utils.grow(product.polygonVertices, vertices, 8);
		product.polygonVertices.set(SlabProduct.POLYGON_QUAD, vertices);
		product.polygonVerticesSize = vertices + 8;
		product.polygonTriangles = Utils.grow(product.polygonTriangles, triangles, 6);
		product.polygonTriangles.set(RegionAttachment.QUAD_TRIANGLES, triangles);
		product.polygonTrianglesSize = triangles + 6;
		return batch;
	}

	private dropPolygon (): number {
		this.binner.droppedContent++;
		if (RenderSettings.RENDER_METRICS) this.metrics.droppedPolygonClips++;
		return -1;
	}

	groupClip (job: number, tx: number, ty: number) {
		if (job === this.groupClipJob && (job === -1 || (tx === this.groupClipTargetX && ty === this.groupClipTargetY))) return;
		if (this.hasSlabs()) this.closeBatch();
		this.groupClipJob = job;
		this.groupClipSource = job === -1 ? -1 : this.product.groupClip(job);
		this.groupClipTargetX = tx;
		this.groupClipTargetY = ty;
	}

	private steepFeather (pad: number): boolean {
		if (!this.projective) return false;
		const reach = pad * (Math.abs(this.shapeGx) + Math.abs(this.shapeGy));
		const wmin = this.shapeWmin - reach;
		return wmin <= 0 || this.shapeWmax + reach > wmin * FEATHER_PROJECTIVE;
	}

	override reserveHit (cache: BinCacheEntry, recordFloats: number, span: boolean, r: number, g: number, b: number, a: number)
		: boolean {
		const binner = this.binner;
		const slabs = cache.capture.quadsSize >> 3;
		let floats = this.replayFloats(cache, recordFloats, span, r, g, b, a);
		if (slabs > Binner.MAX_SLABS || floats > binner.maxDataFloats) {
			cache.failed = true;
			cache.failedFloats = slabs > Binner.MAX_SLABS ? INT_MAX : binner.maxDataFloats;
			return false;
		}
		if (binner.featherSlabs + binner.slabs + slabs > binner.maxBatchSlabs || binner.dataSize + floats > binner.maxDataFloats) {
			this.closeBatch(); // Closes any span, the record is pending again.
			if (slabs > binner.maxBatchSlabs && !this.nextMeshPage()) {
				this.overBudget();
				return false;
			}
			floats = this.replayFloats(cache, recordFloats, span, r, g, b, a);
			if (floats > binner.maxDataFloats) {
				cache.failed = true;
				cache.failedFloats = binner.maxDataFloats;
				return false;
			}
		}
		if (binner.dataSize + floats > binner.maxDataFloats) {
			if (!this.beginDataPage()) return false;
			if (this.replayFloats(cache, recordFloats, span, r, g, b, a) > binner.maxDataFloats) {
				cache.failed = true;
				cache.failedFloats = binner.maxDataFloats;
				return false;
			}
		}
		return true;
	}

	/** Returns the data floats a hit writes, with the span record {@link ensureSpan} would add. */
	private replayFloats (cache: BinCacheEntry, recordFloats: number, span: boolean, r: number, g: number, b: number, a: number)
		: number {
		const mapped = span && this.spanMapped(); // A feather bracket's content isn't mapped.
		return recordFloats + (mapped && this.spanRecord === -1 ? 4 : 0)
			+ this.binner.pasteFloats(cache, recordFloats !== 0 || (mapped && !this.featherPending), r, g, b, a);
	}

	override reserve (): boolean {
		const binner = this.binner;
		if (binner.featherSlabs + binner.slabs > binner.maxBatchSlabs - 2048) {
			this.closeBatch();
			if (binner.maxBatchSlabs < this.maxMeshSlabs >> 1) this.nextMeshPage();
		}
		const budget = binner.maxDataFloats, margin = budget >> 4;
		if (binner.dataSize > budget - margin) {
			this.closeBatch();
			if (!this.beginDataPage()) return false;
		}
		return true;
	}

	emitBatch (): number {
		this.closeSpan();
		const binner = this.binner;
		const product = this.product;
		const feathers = product.featherStaged < product.featherJobsSize;
		if (binner.slabs === 0 && !feathers) return -1;
		const mainSlabs = binner.slabs;
		const featherFloats = product.featherVerticesSize, end = binner.verticesSize;
		const page = product.ensureMeshPage();
		const firstSlab = page.stagedSlabs();
		if ((end + featherFloats) / QUAD_FLOATS > this.maxMeshSlabs)
			throw new Error(`Mesh page overflow: ${firstSlab} + ${(end + featherFloats - page.stagedFloats) / QUAD_FLOATS}`);
		const staging = page.staging = Utils.grow(binner.vertices, end, featherFloats);
		if (featherFloats > 0) {
			staging.set(product.featherVertices.subarray(0, featherFloats), end);
			product.featherVerticesSize = 0;
		}
		page.stagedFloats = end + featherFloats;
		const jobs = product.featherJobs;
		for (let job = product.featherStaged, n = product.featherJobsSize; job < n; job += FEATHER_JOB_SIZE)
			jobs[job + FEATHER_JOB_SLAB] = firstSlab + mainSlabs + jobs[job + FEATHER_JOB_SLAB];
		product.featherStaged = product.featherJobsSize;
		const runStart = product.blendRunsSize;
		let runs = product.blendRuns;
		if (runs.length < runStart + binner.blendRunsSize) product.blendRuns = runs = Utils.grow(runs, runStart, binner.blendRunsSize);
		runs.set(binner.blendRuns.subarray(0, binner.blendRunsSize), runStart);
		product.blendRunsSize = runStart + binner.blendRunsSize;

		const batch = product.batch();
		const c = product.batches;
		c[batch + BATCH_MESH_PAGE] = product.meshPage;
		c[batch + BATCH_SLAB] = firstSlab;
		c[batch + BATCH_SLABS] = mainSlabs;
		c[batch + BATCH_DATA_PAGE] = product.dataPage;
		c[batch + BATCH_BLEND_RUN] = runStart;
		c[batch + BATCH_BLEND_RUNS] = binner.blendRunsSize;
		// biome-ignore lint/style/noNonNullAssertion: a sampled paint texture was set.
		c[batch + BATCH_PAINT_TEXTURE] = this.paintTextureSampled ? product.paintTexture(this.currentPaintTexture!) : -1;
		c[batch + BATCH_FEATHER_PAGE] = this.featherPage;
		c[batch + BATCH_POLYGON_PAGE] = 0;
		c[batch + BATCH_POLYGON_JOB] = this.uniformPolygon;
		c[batch + BATCH_POLYGON_X] = 0;
		c[batch + BATCH_POLYGON_Y] = 0;
		c[batch + BATCH_GROUP_CLIP] = this.covering ? -1 : this.groupClipSource;
		c[batch + BATCH_GROUP_CLIP_TARGET_X] = this.groupClipTargetX;
		c[batch + BATCH_GROUP_CLIP_TARGET_Y] = this.groupClipTargetY;
		let flags = this.styleFlags;
		if (this.covering) flags |= FLAG_COVERAGE;
		if (this.pmaTextures) flags |= FLAG_PMA_TEXTURES;
		if (this.polygonPacked) {
			flags |= FLAG_POLYGON;
			if (this.uniformPolygon !== -1)
				flags |= FLAG_POLYGON_UNIFORM;
			else if (this.polygonPerRun) //
				flags |= FLAG_POLYGON_PER_RUN;
		}
		c[batch + BATCH_FLAGS] = flags;
		return batch;
	}

	private computeContentBounds (vx: number, vy: number, vw: number, vh: number, margin: number): boolean {
		const binner = this.binner;
		let minX = 1e9, minY = 1e9, maxX = -1e9, maxY = -1e9;
		const m = this.combined.values;
		const m30 = m[Matrix4.M30], m31 = m[Matrix4.M31], m33 = m[Matrix4.M33];
		const m00 = m[Matrix4.M00], m01 = m[Matrix4.M01], m03 = m[Matrix4.M03];
		const m10 = m[Matrix4.M10], m11 = m[Matrix4.M11], m13 = m[Matrix4.M13];
		const bMinX = binner.boundsMinX, bMaxX = binner.boundsMaxX, bMinY = binner.boundsMinY, bMaxY = binner.boundsMaxY;
		let behind = 0;
		for (let i = 0; i < 4; i++) {
			const x = (i & 1) === 0 ? bMinX : bMaxX;
			const y = (i & 2) === 0 ? bMinY : bMaxY;
			const w = m30 * x + m31 * y + m33;
			if (this.projective && w <= 0) {
				behind++;
				continue;
			}
			const invw = 1 / w;
			const fx = vx + ((m00 * x + m01 * y + m03) * invw + 1) * 0.5 * vw;
			const fy = vy + ((m10 * x + m11 * y + m13) * invw + 1) * 0.5 * vh;
			minX = Math.min(minX, fx);
			maxX = Math.max(maxX, fx);
			minY = Math.min(minY, fy);
			maxY = Math.max(maxY, fy);
		}
		if (behind === 4) return false;
		// Clamp before the int casts, which overflow near the horizon or at extreme zoom.
		const loX = vx - margin - 3, hiX = vx + vw + margin + 3, loY = vy - margin - 3, hiY = vy + vh + margin + 3;
		if (behind > 0) {
			minX = loX;
			maxX = hiX;
			minY = loY;
			maxY = hiY;
		} else {
			minX = Math.min(Math.max(minX, loX), hiX);
			maxX = Math.min(Math.max(maxX, loX), hiX);
			minY = Math.min(Math.max(minY, loY), hiY);
			maxY = Math.min(Math.max(maxY, loY), hiY);
		}
		const bounds = this.contentBounds;
		bounds[0] = Math.max((minX | 0) - 2, Math.max(vx, 0) - margin);
		bounds[1] = Math.max((minY | 0) - 2, Math.max(vy, 0) - margin);
		bounds[2] = Math.min((maxX | 0) + 3, vx + vw + margin);
		bounds[3] = Math.min((maxY | 0) + 3, vy + vh + margin);
		return bounds[2] > bounds[0] && bounds[3] > bounds[1];
	}

	/** Returns the job offset, or -1 when culled, offscreen or dropped. */
	private bufferJob (shape: ShapeAttachment, style: Style, styleIndex: number, points: NumberArrayLike, block: NumberArrayLike,
		shapeCaches: ShapeCaches | null, space: Space, scale: number, includeBounds: boolean): number {
		const binner = this.binner;
		const blendMode = this.coverageBegin();
		const ppu = binner.pixelsPerUnit;
		binner.pixelsPerUnit = ppu * scale;
		binner.dropScale = scale;
		const reduced = this.featherSpace.set(space.a, space.b, space.c, space.d, space.worldX, space.worldY, binner.pixelsPerUnit,
			binner.padScale);
		this.featherJob = true;
		this.featherPending = true;
		super.compileStyle(shape, style, styleIndex, points, block, shapeCaches, reduced, 1, 1, 1, 1);
		this.featherJob = false;
		this.featherPending = false; // compileStyle can return before opening.
		binner.pixelsPerUnit = ppu;
		binner.dropScale = 1;
		this.coverageEnd(blendMode);
		return this.featherOpen ? this.closeFeather(scale, includeBounds) : -1;
	}

	/** Draws the style with paints over a buffered feather's job: an inner feather's fill or an outer feather's rectangle over its
	 * reach. Inner feather without a job (-1) draws the plain fill. */
	private consume (job: number, shape: ShapeAttachment, style: Style, styleIndex: number, points: NumberArrayLike,
		block: NumberArrayLike, shapeCaches: ShapeCaches | null, bone: Space, world: boolean, pad: number, feather: Feather,
		featherStrength: number, scale: number, r: number, g: number, b: number, a: number) {
		const binner = this.binner;
		const outer = !feather.inner;
		if (outer && !this.visible(world, bone, pad, feather, featherStrength)) return;
		const gradient = ShapeCompiler.gradient(style), texture = style.texture;
		let region: TextureRegion | null = null;
		if (texture != null) {
			region = ShapeCompiler.region(style, texture, block);
			this.paintTexture(region.texture);
		}
		let jobPage = -1;
		if (job !== -1) {
			jobPage = this.product.featherJobs[job + FEATHER_JOB_PAGE];
			if (this.featherPage !== -1 && this.featherPage !== jobPage) this.closeBatch();
		}
		let cache: BinCacheEntry | null = null;
		let cached: number;
		if (outer) // Uncached, uncounted: a rectangle.
			cached = this.reserve() ? CACHE_BIN : CACHE_DROP;
		else {
			if (shapeCaches != null) {
				const key = this.styleKey(shape, style, null, block, null, 0, 0, 0);
				const extras = world ? this.worldExtras() : this.rigid ? this.rigidExtras() : 0;
				cache = this.select(shapeCaches.style(styleIndex), this.sharedCaptures(shapeCaches, false, styleIndex), key, bone, extras,
					-1);
			}
			const recordFloats = SlabPainter.recordFloats(gradient) + SlabPainter.recordFloats(texture) + (job === -1 ? 0 : 12);
			cached = this.prepareCache(shapeCaches != null, cache, recordFloats, true, r, g, b, a);
		}
		if (cached === CACHE_DROP) {
			binner.droppedContent++;
			return;
		}
		this.beginStyle(texture != null, gradient != null, false);
		const anchors = this.anchors;
		this.anchors = this.shiftPaints(gradient, texture, anchors, feather.anchor);
		let paintRecord = this.paints(style, gradient, texture, region, world, block);
		this.anchors = anchors;
		let pageRecord = -1;
		if (job !== -1) {
			this.featherPage = jobPage;
			pageRecord = (this.painter as SlabPainter).featherPage(paintRecord, feather.inner);
			if (paintRecord === -1) paintRecord = pageRecord;
		}
		if (cached === CACHE_HIT)
			// biome-ignore lint/style/noNonNullAssertion: a hit has an entry.
			binner.emitCached(cache!, bone, r, g, b, a, paintRecord, -1, 0, 0);
		else {
			// biome-ignore lint/style/noNonNullAssertion: a capture has an entry.
			if (cached === CACHE_CAPTURE) binner.beginCapture(cache!, this.cacheTolerance, this.cacheToleranceCount, -1);
			binner.begin(bone, r, g, b, a, paintRecord, -1);
			if (outer) { // The reach, grown by the bilinear spread.
				const bounds = this.visibleBounds;
				const margin = SlabCompiler.featherMargin(scale) / Binner.AA_PAD, mx = bone.aaPadX * margin, my = bone.aaPadY * margin;
				const x0 = bounds[0] - mx, y0 = bounds[1] - my, x1 = bounds[2] + mx, y1 = bounds[3] + my;
				binner.moveTo(x0, y0);
				binner.lineTo(x1, y0);
				binner.lineTo(x1, y1);
				binner.lineTo(x0, y1);
				binner.close();
				binner.end();
			} else {
				const contours = style.getContours();
				if (this.rigidPending) this.fillRigid(shape, contours, points);
				this.fill(shape, contours, points);
			}
		}
		// Not culled or dropped, which reclaims the records.
		if (pageRecord !== -1 && binner.dataSize > pageRecord * 4) this.featherPatch(pageRecord, job, bone);
	}

	/** Returns the anchors with the paints' moved by the feather's offset, or the anchors when it has none. */
	private shiftPaints (gradient: Paint | null, texture: Paint | null, anchors: NumberArrayLike, feather: number): NumberArrayLike {
		const x = anchors[feather + 2] - anchors[feather], y = anchors[feather + 3] - anchors[feather + 1];
		if ((x === 0 && y === 0) || (gradient == null && texture == null)) return anchors;
		const shifted = this.paintAnchors = Utils.size(this.paintAnchors, anchors.length);
		for (let i = 0; i < 2; i++) {
			const paint = i === 0 ? gradient : texture;
			if (paint == null) continue;
			for (let p = paint.anchor, end = p + Painter.anchorLength(paint.type); p < end; p += 2) {
				shifted[p] = anchors[p] + x;
				shifted[p + 1] = anchors[p + 1] + y;
			}
		}
		return shifted;
	}

	private featherPatch (texel: number, job: number, space: Space) {
		const product = this.product;
		const p = product.featherPatchesSize;
		const patches = product.featherPatches = Utils.grow(product.featherPatches, p, FEATHER_PATCH_SIZE);
		patches[p] = texel;
		patches[p + 1] = job;
		patches[p + 2] = space.a;
		patches[p + 3] = space.b;
		patches[p + 4] = space.c;
		patches[p + 5] = space.d;
		patches[p + 6] = space.worldX;
		patches[p + 7] = space.worldY;
		patches[p + 8] = this.binner.rotated ? 1 : 0;
		patches[p + 9] = this.viewportX;
		patches[p + 10] = this.viewportY;
		patches[p + 11] = this.viewportWidth;
		patches[p + 12] = this.viewportHeight;
		patches[p + 13] = this.product.dataPage;
		product.featherPatchesSize = p + FEATHER_PATCH_SIZE;
	}

	private compositeQuad (job: number) {
		const binner = this.binner, product = this.product;
		const jobs = product.featherJobs;
		const bx0 = jobs[job + FEATHER_JOB_BOUNDS], by0 = jobs[job + FEATHER_JOB_BOUNDS + 1];
		const bx1 = jobs[job + FEATHER_JOB_BOUNDS + 2], by1 = jobs[job + FEATHER_JOB_BOUNDS + 3];
		const viewportX = this.viewportX, viewportY = this.viewportY;
		const viewportWidth = this.viewportWidth, viewportHeight = this.viewportHeight;
		const x0 = (bx0 - viewportX) * 2 / viewportWidth - 1;
		const y0 = (by0 - viewportY) * 2 / viewportHeight - 1;
		const x1 = (bx1 - viewportX) * 2 / viewportWidth - 1;
		const y1 = (by1 - viewportY) * 2 / viewportHeight - 1;
		const m = this.inverse, corners = this.corners;
		let n: number;
		if (this.projective) {
			n = MathUtils.planeClipHorizon(m, x0, y0, x1, y1, viewportWidth, viewportHeight, corners);
			if (n < 6) return;
		} else {
			n = 8;
			corners[0] = x0;
			corners[1] = y0;
			corners[2] = x0;
			corners[3] = y1;
			corners[4] = x1;
			corners[5] = y1;
			corners[6] = x1;
			corners[7] = y0;
		}
		const jobPage = jobs[job + FEATHER_JOB_PAGE];
		if (this.featherPage !== -1 && this.featherPage !== jobPage) {
			this.closeBatch();
			if (this.spanMapped() && binner.dataSize + 4 > binner.maxDataFloats && !this.beginDataPage()) {
				binner.droppedContent++;
				return;
			}
			this.ensureSpan();
		}
		const pieces = n >= 10 ? 2 : 1;
		if (!binner.compositeFits(pieces)) {
			if (!this.reserve()) {
				binner.droppedContent++;
				return;
			}
			this.ensureSpan();
			if (!binner.compositeFits(pieces)) {
				if (product.meshPage + 1 >= this.maxMeshPages) this.overBudget();
				binner.droppedContent++;
				return;
			}
		}
		MathUtils.planeUnproject(m, corners, n);
		this.compositePiece(job, corners[0], corners[1], corners[2], corners[3], corners[4], corners[5], //
			n >= 8 ? corners[6] : corners[4], n >= 8 ? corners[7] : corners[5]);
		if (n >= 10) //
			this.compositePiece(job, corners[0], corners[1], corners[6], corners[7], corners[8], corners[9], corners[8], corners[9]);
		if (RenderSettings.RENDER_METRICS) {
			const w = Math.min(bx1, viewportX + viewportWidth) - Math.max(bx0, viewportX);
			const h = Math.min(by1, viewportY + viewportHeight) - Math.max(by0, viewportY);
			if (w > 0 && h > 0) this.metrics.vectorPixels += w * h;
		}
	}

	/** World corners are clockwise on screen. */
	private compositePiece (job: number, wx0: number, wy0: number, wx1: number, wy1: number, wx2: number, wy2: number, wx3: number,
		wy3: number) {
		if (this.flipped) {
			let t = wx1;
			wx1 = wx3;
			wx3 = t;
			t = wy1;
			wy1 = wy3;
			wy3 = t;
		}
		const record = this.binner.composite(wx0, wy0, wx1, wy1, wx2, wy2, wx3, wy3);
		const product = this.product;
		const composites = product.featherComposites = Utils.grow(product.featherComposites, product.featherCompositesSize, 3);
		composites[product.featherCompositesSize] = record;
		composites[product.featherCompositesSize + 1] = job;
		composites[product.featherCompositesSize + 2] = product.dataPage;
		product.featherCompositesSize += 3;
		this.featherPage = product.featherJobs[job + FEATHER_JOB_PAGE];
	}

	private openFeather () {
		this.featherPending = false;
		this.featherOpen = true;
		this.binner.polygonRecord = -1;
		this.featherMark.set(this.binner);
	}

	private closeFeather (scale: number, includeBounds: boolean): number {
		this.featherOpen = false;
		const binner = this.binner;
		const mark = this.featherMark;
		const count = binner.slabs - mark.slabs;
		let job = -1;
		if (count > 0) {
			if (this.computeContentBounds(this.viewportX, this.viewportY, this.viewportWidth, this.viewportHeight,
				SlabCompiler.featherMargin(scale))) {
				job = this.packFeather(scale, count, false);
				if (job === -2) job = this.packFeather(scale, count, true);
			}
		}
		if (job === -1)
			mark.rollback(binner);
		else { // The job's slabs move to the batch's feather vertices.
			const product = this.product;
			const moved = binner.verticesSize - mark.vertices;
			const feathers = product.featherVertices = Utils.grow(product.featherVertices, product.featherVerticesSize, moved);
			feathers.set(binner.vertices.subarray(mark.vertices, mark.vertices + moved), product.featherVerticesSize);
			product.featherVerticesSize += moved;
			binner.verticesSize = mark.vertices;
			binner.slabs = mark.slabs;
			binner.featherSlabs = (product.featherVerticesSize / QUAD_FLOATS) | 0;
		}
		binner.truncateRuns(mark.runs, mark.runKey);
		if (includeBounds && job !== -1) // For a composite over the job's window.
			mark.unionBounds(binner);
		else
			mark.restoreBounds(binner);
		binner.bounded = this.spanOpen;
		return job;
	}

	/** Returns the job offset, -1 if dropped, or -2 to retry on a new page. */
	private packFeather (scale: number, count: number, next: boolean): number {
		const GUTTER = SlabCompiler.GUTTER;
		const bounds = this.contentBounds;
		const bx = bounds[0], by = bounds[1], bx2 = bounds[2], by2 = bounds[3];
		const needW = Math.ceil((bx2 - bx) * scale) + 2, needH = Math.ceil((by2 - by) * scale) + 2;
		const rw = needW + GUTTER * 2, rh = needH + GUTTER * 2, max = Math.min(this.maxTextureSize, this.maxFeatherSize);
		if (rw > max || rh > max) return this.dropFeather();
		const product = this.product;
		const atlas = product.featherAtlas;
		const charge = atlas.pack(rw, rh, max, this.r8Target ? 1 : 4, next, this.targetBudget);
		if (charge === -2) return -2;
		if (charge === -1) {
			this.overBudget();
			return this.dropFeather();
		}
		this.targetBudget -= charge;
		const rx = atlas.x, ry = atlas.y;

		const margin = SlabCompiler.featherMargin(scale);
		const viewportWidth = this.viewportWidth, viewportHeight = this.viewportHeight;
		const ivx = this.viewportX - margin, ivy = this.viewportY - margin;
		const ivw = viewportWidth + margin * 2, ivh = viewportHeight + margin * 2;
		const bvx = rx + GUTTER + Math.floor((ivx - bx) * scale + 0.5);
		const bvy = ry + GUTTER + Math.floor((ivy - by) * scale + 0.5);
		const bvw = Math.floor(ivw * scale + 0.5), bvh = Math.floor(ivh * scale + 0.5);
		const fscaleX = bvw / ivw, fscaleY = bvh / ivh;

		const job = product.featherJobsSize;
		const items = product.featherJobs = Utils.grow(product.featherJobs, job, FEATHER_JOB_SIZE);
		items[job + FEATHER_JOB_SLAB] = (product.featherVerticesSize / QUAD_FLOATS) | 0;
		items[job + FEATHER_JOB_SLABS] = count;
		items[job + FEATHER_JOB_BOUNDS] = bx;
		items[job + FEATHER_JOB_BOUNDS + 1] = by;
		items[job + FEATHER_JOB_BOUNDS + 2] = bx2;
		items[job + FEATHER_JOB_BOUNDS + 3] = by2;
		items[job + FEATHER_JOB_VIEWPORT] = bvx;
		items[job + FEATHER_JOB_VIEWPORT + 1] = bvy;
		items[job + FEATHER_JOB_VIEWPORT + 2] = bvw;
		items[job + FEATHER_JOB_VIEWPORT + 3] = bvh;
		items[job + FEATHER_JOB_REGION] = rx;
		items[job + FEATHER_JOB_REGION + 1] = ry;
		items[job + FEATHER_JOB_REGION + 2] = rw;
		items[job + FEATHER_JOB_REGION + 3] = rh;
		items[job + FEATHER_JOB_SCALE_X] = fscaleX;
		items[job + FEATHER_JOB_SCALE_Y] = fscaleY;
		items[job + FEATHER_JOB_OFFSET_X] = bvx - ivx * fscaleX;
		items[job + FEATHER_JOB_OFFSET_Y] = bvy - ivy * fscaleY;
		items[job + FEATHER_JOB_PROJECTION_X] = viewportWidth / ivw;
		items[job + FEATHER_JOB_PROJECTION_Y] = viewportHeight / ivh;
		items[job + FEATHER_JOB_PAGE] = product.featherAtlas.page;
		items[job + FEATHER_JOB_MESH_PAGE] = product.meshPage;
		items[job + FEATHER_JOB_DATA_PAGE] = product.dataPage;
		product.featherJobsSize = job + FEATHER_JOB_SIZE;
		return job;
	}

	private dropFeather (): number {
		this.binner.droppedContent++;
		if (RenderSettings.RENDER_METRICS) this.metrics.droppedFeathers++;
		return -1;
	}

	private coverageBegin (): number {
		const binner = this.binner;
		const blendMode = binner.blendMode;
		binner.blendMode = BlendMode.Normal;
		this.coverageDark = binner.suspendDark();
		return blendMode;
	}

	private coverageEnd (blendMode: number) {
		this.binner.blendMode = blendMode;
		this.binner.restoreDark(this.coverageDark);
	}

	/** Writes record and uniform polygon page mappings once {@link Atlas.textureSizes} match the produced textures. Must precede
	 * upload, may be called again. */
	resolvePages () {
		const product = this.product;
		const p = product.featherPatches;
		for (let i = 0, n = product.featherPatchesSize; i < n; i += FEATHER_PATCH_SIZE) {
			this.featherMapping(p[i], p[i + 1], p[i + 2], p[i + 3], p[i + 4], p[i + 5], p[i + 6], p[i + 7], p[i + 8] !== 0, p[i + 9],
				p[i + 10], p[i + 11], p[i + 12], p[i + 13]);
		}
		const featherSizes = product.featherAtlas.textureSizes.items;
		const featherJobs = product.featherJobs;
		const composites = product.featherComposites;
		for (let i = 0, n = product.featherCompositesSize; i < n; i += 3) {
			const texel = composites[i] * 4, job = composites[i + 1], page = featherJobs[job + FEATHER_JOB_PAGE] << 1;
			const data = product.dataArena(composites[i + 2]);
			const invw = 1 / featherSizes[page], invh = 1 / featherSizes[page + 1];
			data[texel] = featherJobs[job + FEATHER_JOB_SCALE_X] * invw;
			data[texel + 1] = featherJobs[job + FEATHER_JOB_SCALE_Y] * invh;
			data[texel + 2] = featherJobs[job + FEATHER_JOB_OFFSET_X] * invw;
			data[texel + 3] = featherJobs[job + FEATHER_JOB_OFFSET_Y] * invh;
		}

		const polygonSizes = product.polygonAtlas.textureSizes.items;
		const polygonJobs = product.polygonJobs;
		const patches = product.polygonPatches;
		for (let i = 0, n = product.polygonPatchesSize; i < n; i += 3) {
			const texel = patches[i] << 2, job = patches[i + 1], page = polygonJobs[job + POLYGON_JOB_PAGE] << 1;
			const data = product.dataArena(patches[i + 2]);
			const scaleX = 1 / polygonSizes[page], scaleY = 1 / polygonSizes[page + 1];
			data[texel] = scaleX;
			data[texel + 1] = scaleY;
			data[texel + 2] = (polygonJobs[job + POLYGON_JOB_REGION] + BORDER - polygonJobs[job + POLYGON_JOB_WINDOW]) * scaleX;
			data[texel + 3] = (polygonJobs[job + POLYGON_JOB_REGION + 1] + BORDER - polygonJobs[job + POLYGON_JOB_WINDOW + 1])
				* scaleY;
		}
		if (product.polygonJobsSize === 0) return;
		const c = product.batches;
		for (let batch = 0, n = product.batchesSize; batch < n; batch += BATCH_SIZE) {
			if ((c[batch + BATCH_FLAGS] & FLAG_POLYGON_UNIFORM) === 0) continue;
			const job = c[batch + BATCH_POLYGON_JOB], page = polygonJobs[job + POLYGON_JOB_PAGE];
			c[batch + BATCH_POLYGON_PAGE] = page;
			c[batch + BATCH_POLYGON_X] = Math.trunc(polygonJobs[job + POLYGON_JOB_WINDOW] - polygonJobs[job + POLYGON_JOB_REGION])
				- BORDER;
			c[batch + BATCH_POLYGON_Y] = Math.trunc(polygonJobs[job + POLYGON_JOB_WINDOW + 1]
				- polygonJobs[job + POLYGON_JOB_REGION + 1]) - BORDER;
		}
	}

	private featherMapping (texel: number, job: number, a: number, b: number, c: number, d: number, worldX: number, worldY: number,
		rotated: boolean, viewportX: number, viewportY: number, viewportWidth: number, viewportHeight: number, dataPage: number) {
		const product = this.product;
		const m = this.combined.values, jobs = product.featherJobs;
		const sx = jobs[job + FEATHER_JOB_SCALE_X], sy = jobs[job + FEATHER_JOB_SCALE_Y];
		const offsetX = jobs[job + FEATHER_JOB_OFFSET_X], offsetY = jobs[job + FEATHER_JOB_OFFSET_Y];
		const ox = jobs[job + FEATHER_JOB_BOUNDS] * sx + offsetX, oy = jobs[job + FEATHER_JOB_BOUNDS + 1] * sy + offsetY;
		const sw = (jobs[job + FEATHER_JOB_BOUNDS + 2] - jobs[job + FEATHER_JOB_BOUNDS]) * sx;
		const sh = (jobs[job + FEATHER_JOB_BOUNDS + 3] - jobs[job + FEATHER_JOB_BOUNDS + 1]) * sy;
		const wwr = m[Matrix4.M33];
		let type: number, uA: number, uB: number, vA: number, vB: number, uC: number, vC: number;
		if (this.projective) {
			type = SlabPainter.RECORD_FEATHER_WINDOW;
			uA = sx / sw;
			uB = 0;
			vA = 0;
			vB = sy / sh;
			uC = (offsetX - ox) / sw;
			vC = (offsetY - oy) / sh;
		} else {
			type = SlabPainter.RECORD_FEATHER;
			const kx0 = 0.5 * viewportWidth * (m[Matrix4.M00] / wwr);
			const kx1 = 0.5 * viewportWidth * (m[Matrix4.M01] / wwr);
			const ky0 = 0.5 * viewportHeight * (m[Matrix4.M10] / wwr);
			const ky1 = 0.5 * viewportHeight * (m[Matrix4.M11] / wwr);
			const wxC = kx0 * worldX + kx1 * worldY + (viewportX + 0.5 * viewportWidth * (m[Matrix4.M03] / wwr + 1));
			const wyC = ky0 * worldX + ky1 * worldY + (viewportY + 0.5 * viewportHeight * (m[Matrix4.M13] / wwr + 1));
			const wxA = kx0 * a + kx1 * c, wxB = kx0 * b + kx1 * d;
			const wyA = ky0 * a + ky1 * c, wyB = ky0 * b + ky1 * d;
			uA = wxA * sx / sw;
			uB = wxB * sx / sw;
			uC = (wxC * sx + offsetX - ox) / sw;
			vA = wyA * sy / sh;
			vB = wyB * sy / sh;
			vC = (wyC * sy + offsetY - oy) / sh;
			if (rotated) {
				let t = uA;
				uA = uB;
				uB = -t;
				t = vA;
				vA = vB;
				vB = -t;
			}
		}
		const page = jobs[job + FEATHER_JOB_PAGE] << 1;
		const featherSizes = product.featherAtlas.textureSizes.items;
		const textureWidth = featherSizes[page], textureHeight = featherSizes[page + 1];
		const data = product.dataArena(dataPage);
		const i = texel * 4;
		data[i] = uA;
		data[i + 1] = uB;
		data[i + 2] = vA;
		data[i + 3] = vB;
		data[i + 5] = type; // x is inner, written with the record.
		data[i + 6] = ox / textureWidth;
		data[i + 7] = oy / textureHeight;
		data[i + 8] = sw / textureWidth;
		data[i + 9] = sh / textureHeight;
		data[i + 10] = uC;
		data[i + 11] = vC;
	}

	static featherMargin (scale: number): number {
		return Math.ceil(2 / scale);
	}
}

/** Binner state saved where a span or feather bracket opens. */
class Mark {
	vertices = 0;
	slabs = 0;
	runs = 0;
	runKey = 0;
	minX = 0;
	minY = 0;
	maxX = 0;
	maxY = 0;
	slabSegments = 0;
	maxSegmentsPerPixel = 0;
	vectorPixels = 0;
	segmentChecks = 0;

	/** Saves the binner's state and starts bounding the bracket's content. */
	set (binner: Binner) {
		this.vertices = binner.verticesSize;
		this.slabs = binner.slabs;
		this.runs = binner.blendRunsSize;
		this.runKey = binner.blendRunKey;
		this.minX = binner.boundsMinX;
		this.minY = binner.boundsMinY;
		this.maxX = binner.boundsMaxX;
		this.maxY = binner.boundsMaxY;
		binner.boundsMinX = binner.boundsMinY = FLOAT_MAX;
		binner.boundsMaxX = binner.boundsMaxY = -FLOAT_MAX;
		binner.bounded = true;
		if (RenderSettings.RENDER_METRICS) {
			const metrics = binner.metrics;
			this.slabSegments = metrics.slabSegments;
			this.maxSegmentsPerPixel = metrics.maxSegmentsPerPixel;
			this.vectorPixels = metrics.vectorPixels;
			this.segmentChecks = metrics.segmentChecks;
		}
	}

	/** Drops the bracket's slabs. */
	rollback (binner: Binner) {
		binner.verticesSize = this.vertices;
		binner.slabs = this.slabs;
		if (RenderSettings.RENDER_METRICS) {
			const metrics = binner.metrics;
			metrics.slabSegments = this.slabSegments;
			metrics.maxSegmentsPerPixel = this.maxSegmentsPerPixel;
			metrics.vectorPixels = this.vectorPixels;
			metrics.segmentChecks = this.segmentChecks;
		}
	}

	/** Bounds the content before the bracket too. */
	unionBounds (binner: Binner) {
		binner.boundsMinX = Math.min(binner.boundsMinX, this.minX);
		binner.boundsMinY = Math.min(binner.boundsMinY, this.minY);
		binner.boundsMaxX = Math.max(binner.boundsMaxX, this.maxX);
		binner.boundsMaxY = Math.max(binner.boundsMaxY, this.maxY);
	}

	/** Bounds only the content before the bracket. */
	restoreBounds (binner: Binner) {
		binner.boundsMinX = this.minX;
		binner.boundsMinY = this.minY;
		binner.boundsMaxX = this.maxX;
		binner.boundsMaxY = this.maxY;
	}
}
