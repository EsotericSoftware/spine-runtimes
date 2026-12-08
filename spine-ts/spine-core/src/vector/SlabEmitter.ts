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

import { IntArray } from "../Arrays.js";
import { BlendMode } from "../BlendMode.js";
import { Matrix4 } from "../Matrix4.js";
import { Capabilities } from "../render/Capabilities.js";
import { CommandWriter } from "../render/CommandWriter.js";
import type { Metrics } from "../render/Metrics.js";
import { RenderCommands } from "../render/RenderCommands.js";
import type { RenderConfig } from "../render/RenderConfig.js";
import { RenderResources } from "../render/RenderResources.js";
import { RenderSettings } from "../render/RenderSettings.js";
import type { RenderSnapshot } from "../render/RenderSnapshot.js";
import type { ResourceWriter } from "../render/ResourceWriter.js";
import type { SkeletonClipper } from "../SkeletonClipper.js";
import { Utils } from "../Utils.js";
import type { Atlas } from "./Atlas.js";
import type { BinCache } from "./BinCache.js";
import { Binner } from "./Binner.js";
import type { Painter } from "./Painter.js";
import { SlabCompiler } from "./SlabCompiler.js";
import { SlabPainter } from "./SlabPainter.js";
import { SlabProduct } from "./SlabProduct.js";

const INITIAL_SLABS = 2048;
const IDENTITY = new Matrix4().values;
const {
	UPLOAD, UPLOAD_RESOURCE, UPLOAD_OBJECT, UPLOAD_OFFSET, UPLOAD_COUNT, UPLOAD_INDEX_OBJECT, UPLOAD_INDEX_OFFSET, UPLOAD_INDEX_COUNT,
	PASS_END, UNIFORM_TEXTURE_MAP, UNIFORM_FLAGS, UNIFORM_CLIP_MAP, PROGRAM_VECTOR, PROGRAM_POLYGON, BLEND_COMPOSITE,
	BLEND_COVERAGE_INVERSE, BLEND_REPLACE, BLEND_MULTIPLY_DST, SCISSOR_RECT, SCISSOR_MASK, STENCIL_OFF, CULL_OFF, STATE_DATA,
	STATE_PAINT, STATE_CLIP, STATE_FEATHER, STATE_UNIFORMS, STATE_SIZE, GEOMETRY_SLABS, GEOMETRY_POLYGON, MESH_RESOURCE,
	MESH_FIRST, MESH_COUNT, DRAW_ORDER, POLYGON_GROUP_CLIP, VECTOR_COVERAGE, VECTOR_LUMINANCE, VECTOR_GRADIENT,
	VECTOR_INNER_FEATHER, VECTOR_TEXTURE_PAINT, VECTOR_FEATHER, VECTOR_POLYGON_CLIP, VECTOR_GROUP_CLIP, NONE, MESH_VERTEX_SIZE,
	DATA_WIDTH
} = RenderCommands;
const {
	BATCH_MESH_PAGE, BATCH_SLAB, BATCH_SLABS, BATCH_DATA_PAGE, BATCH_BLEND_RUN, BATCH_BLEND_RUNS, BATCH_PAINT_TEXTURE,
	BATCH_FEATHER_PAGE, BATCH_POLYGON_PAGE, BATCH_POLYGON_X, BATCH_POLYGON_Y, BATCH_GROUP_CLIP, BATCH_GROUP_CLIP_TARGET_X,
	BATCH_GROUP_CLIP_TARGET_Y, BATCH_FLAGS, BATCH_SIZE, FLAG_COVERAGE, FLAG_PMA_TEXTURES, FLAG_POLYGON, FLAG_POLYGON_UNIFORM,
	FLAG_POLYGON_PER_RUN, FLAG_GRADIENT, FLAG_INNER_FEATHER, BORDER, POLYGON_JOB_REGION, POLYGON_JOB_WINDOW, POLYGON_JOB_INVERSE,
	POLYGON_JOB_TRIANGLES, POLYGON_JOB_GROUP_CLIP, POLYGON_JOB_GROUP_CLIP_TARGET, POLYGON_JOB_PAGE, POLYGON_JOB_VIEWPORT,
	POLYGON_JOB_SIZE, POLYGON_BATCH_VERTICES, POLYGON_BATCH_TRIANGLES, POLYGON_BATCH_JOBS_END, POLYGON_BATCH_SIZE,
	FEATHER_JOB_SLAB, FEATHER_JOB_SLABS, FEATHER_JOB_VIEWPORT, FEATHER_JOB_REGION, FEATHER_JOB_PROJECTION_X,
	FEATHER_JOB_PROJECTION_Y, FEATHER_JOB_PAGE, FEATHER_JOB_MESH_PAGE, FEATHER_JOB_DATA_PAGE, FEATHER_JOB_SIZE
} = SlabProduct;
const { RUN_MODE, RUN_POLYGON_PAGE, RUN_POLYGON_SHIFT, RUN_SIZE } = Binner;

/** Compiles {@link ShapeAttachment} content for GPU shapes as the render plan walks it, emits it as {@link RenderCommands}, and
 * retains the vector resources. The sections emitted until {@link reset} share the pages. Driven by {@link RenderCompiler}: its
 * public methods are cross-package plumbing, not a stable API. Requires {@link Capabilities.vector}. */
export class SlabEmitter {
	/** @internal */
	readonly product = new SlabProduct();
	/** @internal */
	readonly compiler: SlabCompiler;
	/** @internal */
	readonly metrics: Metrics;
	/** @internal */
	readonly r8Target: boolean;

	private readonly meshes = new IntArray();
	private readonly dataPages = new IntArray();
	private readonly featherPages = new IntArray();
	private readonly polygonPages = new IntArray();
	private readonly polygonMeshes = new IntArray();
	private meshPagesUsed = 0;
	private meshSlabsUsed = 0;
	private dataPagesUsed = 0;
	private polygonMeshesUsed = 0;
	private readonly meshUploaded = new IntArray();
	private readonly dataUploaded = new IntArray();

	private readonly groupClipPages = new IntArray();
	private groupClipCoords: Float32Array = Utils.emptyf;
	private readonly featherProjection = new Float32Array(16);

	/** @internal */
	frameId = -1;
	private evictFrame = 0;
	private evictPending = false;

	/** @param binCache Shares the bin caches with other compilers, null for private caches.
	 * @param binner Internal: the binner, for tests. Defaults to a new one.
	 * @param painter Internal: the painter, for tests. Defaults to a {@link SlabPainter}. */
	constructor (metrics: Metrics, config: RenderConfig, binCache: BinCache | null, binner?: Binner, painter?: Painter | null) {
		this.metrics = metrics;
		binner ??= new Binner();
		// biome-ignore lint/style/noNonNullAssertion: vector rendering requires capabilities, checked below.
		const capabilities = config.capabilities!;
		if (capabilities == null || !capabilities.vector) {
			throw new Error("Vector rendering is not supported: float textures, fragment highp, derivatives, "
				+ `${Capabilities.VECTOR_SAMPLERS} fragment samplers, and a ${DATA_WIDTH} texture size are required.`);
		}
		this.r8Target = capabilities.r8Target;
		const compiler = this.compiler = new SlabCompiler(this.product, binner, painter ?? new SlabPainter(binner), metrics,
			capabilities.bufferedFeathers, capabilities.maxTextureSize, this.r8Target);
		this.product.ensureMeshPage();
		compiler.maxMeshBytes(config.maxMeshBytes);
		binner.maxDataFloats = config.maxDataPageRows() * DATA_WIDTH * 4;
		binner.linearColorSpace = config.linearColorSpace;
		this.product.maxDataPages = config.maxDataPages;
		if (binCache != null) binCache.add(compiler);
	}

	/** Starts compiling a plan, clearing the previous plan's batches.
	 * @param retry Compiles the plan again after a budget cut ended it before a unit, rolling back to its start.
	 * @param content The plan has vector content.
	 * @returns False without vector content: the plan makes no other calls. */
	beginPlan (retry: boolean, content: boolean, combined: Matrix4, viewportX: number, viewportY: number, viewportWidth: number,
		viewportHeight: number): boolean {
		return this.compiler.beginPlan(retry, content, combined, viewportX, viewportY, viewportWidth, viewportHeight);
	}

	/** Starts a unit's content, charging its pages to the target budget.
	 * @param first The plan's first unit, which drops what doesn't fit rather than ending the plan before it. */
	beginUnit (targetBudget: number, first: boolean) {
		this.compiler.beginUnit(targetBudget, first);
	}

	/** Sets the viewport of the target the next content draws into. */
	viewport (x: number, y: number, width: number, height: number) {
		this.compiler.viewport(x, y, width, height);
	}

	/** Compiles a {@link RenderSnapshot.VECTOR} entry under a group clip and the clipper's polygon clip. After a budget cut, the
	 * unit's remaining calls do nothing.
	 * @param groupClipJob An aliased clip job, or -1.
	 * @param targetX The origin of the target the group clip's page maps from. */
	shape (snapshot: RenderSnapshot, entry: number, groupClipJob: number, targetX: number, targetY: number, clipper: SkeletonClipper) {
		this.compiler.shape(snapshot, entry, groupClipJob, targetX, targetY, clipper);
	}

	/** Compiles a shape clip source entry's coverage.
	 * @param luminance Compiles the source's colors.
	 * @returns False when a budget dropped content: the coverage is partial. */
	coverage (snapshot: RenderSnapshot, entry: number, luminance: boolean): boolean {
		return this.compiler.coverage(snapshot, entry, luminance);
	}

	/** Ends the content since the previous boundary, which {@link emitBoundary} emits.
	 * @returns The boundary's index. */
	boundary (): number {
		return this.compiler.boundary();
	}

	/** Settles the unit's deferred page charges at the current viewport.
	 * @returns The target budget left, or -1 when a budget ends the plan before the unit: compile the plan again. */
	endUnit (): number {
		return this.compiler.endUnit();
	}

	/** @returns True when a budget dropped content. */
	endPlan (): boolean {
		return this.compiler.endPlan();
	}

	/** Sets whether paint textures are premultiplied for the next recording. Vector output is always premultiplied. */
	setPmaTextures (pmaTextures: boolean) {
		this.compiler.pmaTextures = pmaTextures;
	}

	/** Does nothing when the frame id is unchanged. */
	beginFrame (frameId: number, resources: ResourceWriter) {
		if (frameId === this.frameId) return;
		this.frameId = frameId;
		if (RenderSettings.RENDER_METRICS) {
			const metrics = this.metrics;
			metrics.uploadBytes = 0;
			metrics.droppedVectorContent = 0;
			metrics.droppedPolygonClips = 0;
			metrics.droppedFeathers = 0;
		}
		if (frameId - this.evictFrame > RenderSettings.EVICT_IDLE_FRAMES) {
			this.evictFrame = frameId;
			if (this.compiler.productOpen)
				this.evictPending = true; // Sections reference the pages.
			else
				this.evict(resources);
		}
		this.compiler.beginFrame(frameId);
	}

	/** Ends the product: the next plan packs into empty pages. */
	reset (resources: ResourceWriter) {
		this.compiler.reset();
		this.meshUploaded.clear();
		this.dataUploaded.clear();
		if (this.evictPending) {
			this.evictPending = false;
			this.evict(resources);
		}
	}

	/** Sizes the plan's feather and polygon pages, freezing their sizes for the product, and resolves their mappings. Call before
	 * {@link emitUploads}.
	 * @returns False when the plan has no batches to upload, produce, or draw: it emits nothing. */
	preparePages (resources: ResourceWriter): boolean {
		const product = this.product;
		if (product.batchesSize === 0) return false;
		if (product.polygonJobsSize > 0) this.ensurePages(resources, this.polygonPages, product.polygonAtlas, false);
		if (product.featherJobsSize > 0) this.ensurePages(resources, this.featherPages, product.featherAtlas, true);
		this.compiler.resolvePages();
		return true;
	}

	/** The clip job of a group clip the plan's content uses, for {@link groupClip}.
	 * @returns -1 past the last. */
	groupClipJob (index: number): number {
		return index < this.product.groupClipJobsSize ? this.product.groupClipJobs[index] : -1;
	}

	/** Resolves the {@link groupClipJob} group clip to its group clip page, where window position clipX,clipY maps to the page's
	 * origin. Call after group clip pages are sized. */
	groupClip (index: number, page: number, clipX: number, clipY: number, pageWidth: number, pageHeight: number) {
		const s = index << 2;
		const pages = this.groupClipPages;
		if (index === 0) pages.clear();
		pages.add(page);
		const coords = this.groupClipCoords = Utils.grow(this.groupClipCoords, s, 4);
		coords[s] = clipX;
		coords[s + 1] = clipY;
		coords[s + 2] = 1 / pageWidth;
		coords[s + 3] = 1 / pageHeight;
	}

	/** Emits the uploads of the pages the plan appended to and of its polygon meshes. */
	emitUploads (out: CommandWriter, resources: ResourceWriter) {
		const product = this.product;
		const compiler = this.compiler;
		const meshUploaded = this.meshUploaded, meshes = this.meshes;
		const meshPages = product.meshPages;
		for (let i = 0, n = meshPages.length; i < n; i++) {
			const page = meshPages[i];
			const slabs = page.stagedSlabs();
			while (meshUploaded.size <= i)
				meshUploaded.add(0);
			if (slabs === 0 || page.stagedFloats === meshUploaded.items[i]) continue;
			meshUploaded.items[i] = page.stagedFloats;
			while (meshes.size <= i)
				meshes.add(-1);
			let id = meshes.items[i];
			const capacity = id !== -1 ? resources.width(id) : 0;
			if (capacity < slabs) {
				let grown = Math.max(capacity, Math.min(INITIAL_SLABS, compiler.maxMeshSlabs));
				while (grown < slabs)
					grown *= 2;
				grown = Math.min(grown, compiler.maxMeshSlabs);
				if (id === -1)
					meshes.items[i] = id = resources.create(RenderResources.MESH, grown, 0, 0);
				else
					resources.resize(id, grown, 0);
			}
			this.upload(out, id, page.staging, 0, page.stagedFloats);
			if (RenderSettings.RENDER_METRICS) this.metrics.uploadBytes += page.stagedFloats << 2;
		}
		if (product.meshPage >= this.meshPagesUsed) this.meshPagesUsed = product.meshPage + 1;
		const slabs0 = meshPages[0].stagedSlabs();
		if (slabs0 > this.meshSlabsUsed) this.meshSlabsUsed = slabs0;

		for (let page = 0, last = product.dataPage; page <= last; page++)
			this.uploadData(out, resources, page, product.dataArena(page), product.dataPageSize(page));

		const batches = product.polygonBatches, polygonMeshes = this.polygonMeshes;
		for (let b = product.polygonBatchStart, i = b / POLYGON_BATCH_SIZE, n = product.polygonBatchesSize; b < n;
			b += POLYGON_BATCH_SIZE, i++) {
			const floats = batches[b + POLYGON_BATCH_VERTICES + 1], indexCount = batches[b + POLYGON_BATCH_TRIANGLES + 1];
			const vertices = floats >> 1;
			while (polygonMeshes.size <= i)
				polygonMeshes.add(-1);
			let id = polygonMeshes.items[i];
			if (id === -1 || resources.width(id) < vertices || resources.height(id) < indexCount) {
				const current = id === -1 ? 0 : resources.width(id), currentIndices = id === -1 ? 0 : resources.height(id);
				const w = Math.max(Math.max((vertices * 3 / 2) | 0, 64), current);
				const h = Math.max(Math.max((indexCount * 3 / 2) | 0, 192), currentIndices);
				if (id === -1)
					polygonMeshes.items[i] = id = resources.create(RenderResources.POLYGON_MESH, w, h, 0);
				else
					resources.resize(id, w, h);
			}
			const u = this.upload(out, id, product.polygonVertices, batches[b + POLYGON_BATCH_VERTICES], floats);
			const c = out.commands;
			c[u + UPLOAD_INDEX_OBJECT] = out.object(product.polygonTriangles);
			c[u + UPLOAD_INDEX_OFFSET] = batches[b + POLYGON_BATCH_TRIANGLES];
			c[u + UPLOAD_INDEX_COUNT] = indexCount;
			if (i >= this.polygonMeshesUsed) this.polygonMeshesUsed = i + 1;
		}
	}

	private upload (out: CommandWriter, id: number, arena: unknown, offset: number, count: number): number {
		const u = out.command(UPLOAD);
		const c = out.commands;
		c[u + UPLOAD_RESOURCE] = id;
		c[u + UPLOAD_OBJECT] = out.object(arena);
		c[u + UPLOAD_OFFSET] = offset;
		c[u + UPLOAD_COUNT] = count;
		return u;
	}

	private uploadData (out: CommandWriter, resources: ResourceWriter, page: number, arena: Float32Array, size: number) {
		const maxDataFloats = this.compiler.binner.maxDataFloats;
		if (size > maxDataFloats) throw new Error(`Data page overflow: ${size} > ${maxDataFloats}`);
		const dataPages = this.dataPages;
		if (page === dataPages.size) dataPages.add(resources.create(RenderResources.DATA, DATA_WIDTH, 1, 0));
		if (page >= this.dataPagesUsed) this.dataPagesUsed = page + 1;
		const uploaded = this.dataUploaded;
		while (uploaded.size <= page)
			uploaded.add(0);
		if (size === uploaded.items[page]) return;
		const shared = uploaded.items[page] > 0;
		uploaded.items[page] = size;
		const rowFloats = DATA_WIDTH * 4;
		let rows = Math.max(1, ((size + rowFloats - 1) / rowFloats) | 0);
		const id = dataPages.items[page];
		if (shared) { // Earlier sections' draws address the page by its final rows.
			const current = resources.height(id);
			if (rows <= current)
				rows = current;
			else {
				rows = Math.max(rows, Math.min(current << 1, (maxDataFloats / rowFloats) | 0));
				SlabEmitter.textureMaps(out, id, rows);
			}
		}
		if (RenderSettings.RENDER_METRICS) this.metrics.uploadBytes += rows * DATA_WIDTH * 16;
		resources.rows(id, rows);
		this.upload(out, id, arena, 0, size);
	}

	emitFeathers (out: CommandWriter, resources: ResourceWriter) {
		const product = this.product;
		const jobs = product.featherJobs, combined = this.compiler.combined.values, projection = this.featherProjection;
		let page = -1, pass = -1;
		for (let job = 0, n = product.featherJobsSize; job < n; job += FEATHER_JOB_SIZE) {
			const rx = jobs[job + FEATHER_JOB_REGION], ry = jobs[job + FEATHER_JOB_REGION + 1];
			const rw = jobs[job + FEATHER_JOB_REGION + 2], rh = jobs[job + FEATHER_JOB_REGION + 3];
			const jobPage = jobs[job + FEATHER_JOB_PAGE];
			if (jobPage !== page) {
				if (pass !== -1) out.command(PASS_END);
				page = jobPage;
				pass = out.passBegin(this.featherPages.items[page], rx, ry, rw, rh, true);
			} else
				out.passRegion(pass, rx, ry, rw, rh);
			out.clearRegion(rx, ry, rw, rh, 0);

			const vx = jobs[job + FEATHER_JOB_VIEWPORT], vy = jobs[job + FEATHER_JOB_VIEWPORT + 1];
			const vw = jobs[job + FEATHER_JOB_VIEWPORT + 2], vh = jobs[job + FEATHER_JOB_VIEWPORT + 3];
			const px = jobs[job + FEATHER_JOB_PROJECTION_X], py = jobs[job + FEATHER_JOB_PROJECTION_Y];
			projection.set(combined);
			projection[Matrix4.M00] *= px;
			projection[Matrix4.M01] *= px;
			projection[Matrix4.M02] *= px;
			projection[Matrix4.M03] *= px;
			projection[Matrix4.M10] *= py;
			projection[Matrix4.M11] *= py;
			projection[Matrix4.M12] *= py;
			projection[Matrix4.M13] *= py;
			const data = this.dataPages.items[jobs[job + FEATHER_JOB_DATA_PAGE]];
			const u = out.uniforms(projection);
			out.viewport(u, vx, vy, vw, vh);
			out.values[u + UNIFORM_TEXTURE_MAP] = 1 / resources.height(data);
			out.vec4(u + UNIFORM_FLAGS, 1, 0, 1, 0); // Feather pages hold coverage.
			const state = out.state(PROGRAM_VECTOR, 0, BLEND_COMPOSITE, SCISSOR_RECT | STENCIL_OFF, vx, vy, vw, vh, u);
			out.scissor(state, rx, ry, rw, rh);
			out.states[state + STATE_DATA] = data;
			const d = out.draw(state, GEOMETRY_SLABS);
			const c = out.commands;
			c[d + MESH_RESOURCE] = this.meshes.items[jobs[job + FEATHER_JOB_MESH_PAGE]];
			c[d + MESH_FIRST] = jobs[job + FEATHER_JOB_SLAB];
			c[d + MESH_COUNT] = jobs[job + FEATHER_JOB_SLABS];
		}
		if (pass !== -1) out.command(PASS_END);
	}

	/** Call after group clip production, which produces the group clip sources. */
	emitPolygons (out: CommandWriter) {
		const product = this.product;
		const jobs = product.polygonJobs, combined = this.compiler.combined.values;
		const batches = product.polygonBatches;
		let page = -1, pass = -1;
		for (let batch = product.polygonBatchStart, b = batch / POLYGON_BATCH_SIZE, job = 0, n = product.polygonBatchesSize;
			batch < n; batch += POLYGON_BATCH_SIZE, b++) {
			const mesh = this.polygonMeshes.items[b];
			for (const end = batches[batch + POLYGON_BATCH_JOBS_END]; job < end; job += POLYGON_JOB_SIZE) {
				const rx = jobs[job + POLYGON_JOB_REGION], ry = jobs[job + POLYGON_JOB_REGION + 1];
				const rw = jobs[job + POLYGON_JOB_REGION + 2], rh = jobs[job + POLYGON_JOB_REGION + 3];
				const jobPage = jobs[job + POLYGON_JOB_PAGE];
				if (jobPage !== page) {
					if (pass !== -1) out.command(PASS_END);
					page = jobPage;
					pass = out.passBegin(this.polygonPages.items[page], rx, ry, rw, rh, true);
				} else
					out.passRegion(pass, rx, ry, rw, rh);
				const bx = jobs[job + POLYGON_JOB_WINDOW], by = jobs[job + POLYGON_JOB_WINDOW + 1];
				const inverse = jobs[job + POLYGON_JOB_INVERSE] !== 0;
				out.clearRegion(rx, ry, rw, rh, inverse ? 1 : 0);

				let vx = jobs[job + POLYGON_JOB_VIEWPORT] - bx + rx + BORDER;
				let vy = jobs[job + POLYGON_JOB_VIEWPORT + 1] - by + ry + BORDER;
				let vw = jobs[job + POLYGON_JOB_VIEWPORT + 2], vh = jobs[job + POLYGON_JOB_VIEWPORT + 3];
				let u = out.uniforms(combined);
				out.viewport(u, vx, vy, vw, vh);
				const flags = SCISSOR_RECT | CULL_OFF | STENCIL_OFF;
				let state = out.state(PROGRAM_POLYGON, 0, inverse ? BLEND_COVERAGE_INVERSE : BLEND_REPLACE, flags, vx, vy, vw, vh, u);
				out.scissor(state, rx, ry, rw, rh);
				let d = out.draw(state, GEOMETRY_POLYGON);
				let c = out.commands;
				c[d + MESH_RESOURCE] = mesh;
				c[d + MESH_FIRST] = jobs[job + POLYGON_JOB_TRIANGLES];
				c[d + MESH_COUNT] = jobs[job + POLYGON_JOB_TRIANGLES + 1];

				const source = jobs[job + POLYGON_JOB_GROUP_CLIP];
				if (source === 0) continue;
				const coords = this.groupClipCoords;
				const s = (source - 1) << 2;
				const scaleX = coords[s + 2], scaleY = coords[s + 3];
				vx = rx + BORDER;
				vy = ry + BORDER;
				vw = rw - BORDER * 2;
				vh = rh - BORDER * 2;
				u = out.uniforms(IDENTITY);
				out.viewport(u, vx, vy, vw, vh);
				out.vec4(u + UNIFORM_CLIP_MAP, scaleX, scaleY, //
					(jobs[job + POLYGON_JOB_GROUP_CLIP_TARGET] + bx - rx - BORDER - coords[s]) * scaleX, //
					(jobs[job + POLYGON_JOB_GROUP_CLIP_TARGET + 1] + by - ry - BORDER - coords[s + 1]) * scaleY);
				state = out.state(PROGRAM_POLYGON, POLYGON_GROUP_CLIP, BLEND_MULTIPLY_DST, flags, vx, vy, vw, vh, u);
				out.scissor(state, rx, ry, rw, rh);
				out.states[state + STATE_CLIP] = this.groupClipPages.items[source - 1];
				d = out.draw(state, GEOMETRY_POLYGON);
				c = out.commands;
				c[d + MESH_RESOURCE] = mesh;
				c[d + MESH_FIRST] = 0; // The batch's quad.
				c[d + MESH_COUNT] = 6;
			}
		}
		if (pass !== -1) out.command(PASS_END);
	}

	/** Emits the batches of the content ended by the specified {@link boundary} index.
	 * @param coverageBlend The blend of coverage batches.
	 * @param coverage What coverage batches output: 1 alpha, 2 luminance, 3 alpha minus luminance.
	 * @param remap The coverage batches' {@link RenderCommands.UNIFORM_CLIP_MAP} remap, or null. */
	emitBoundary (out: CommandWriter, resources: ResourceWriter, boundary: number, coverageBlend: number, coverage: number,
		remap: ArrayLike<number> | null, state: number, viewportX: number, viewportY: number, viewportWidth: number,
		viewportHeight: number, scissorX: number, scissorY: number, scissorWidth: number, scissorHeight: number) {
		const product = this.product;
		const boundaries = product.boundaries, c = product.batches, runs = product.blendRuns;
		const combined = this.compiler.combined.values;
		const featherPages = this.featherPages, polygonPages = this.polygonPages;
		for (let batch = boundary === 0 ? 0 : boundaries[boundary - 1], end = boundaries[boundary]; batch < end;
			batch += BATCH_SIZE) {
			const slabCount = c[batch + BATCH_SLABS];
			if (slabCount === 0) continue;
			const flags = c[batch + BATCH_FLAGS];
			const covering = (flags & FLAG_COVERAGE) !== 0;
			let variant = covering ? VECTOR_COVERAGE | (coverage > 1 ? VECTOR_LUMINANCE : 0) : 0;
			if ((flags & FLAG_GRADIENT) !== 0) variant |= VECTOR_GRADIENT;
			if ((flags & FLAG_INNER_FEATHER) !== 0) variant |= VECTOR_INNER_FEATHER;

			const paintTextureIndex = c[batch + BATCH_PAINT_TEXTURE];
			let paint = NONE;
			if (paintTextureIndex !== -1) {
				paint = ~out.object(product.paintTextures[paintTextureIndex]);
				variant |= VECTOR_TEXTURE_PAINT;
			}
			const featherPage = c[batch + BATCH_FEATHER_PAGE];
			let feather = NONE;
			if (featherPage !== -1) {
				feather = featherPages.items[featherPage];
				variant |= VECTOR_FEATHER;
			}
			let clip = NONE;
			let clipUniforms = false, polygonPaged = false;
			let clipScaleX = 0, clipScaleY = 0, clipOffsetX = 0, clipOffsetY = 0;
			if ((flags & FLAG_POLYGON) !== 0) {
				variant |= VECTOR_POLYGON_CLIP;
				if ((flags & FLAG_POLYGON_UNIFORM) !== 0) {
					clip = polygonPages.items[c[batch + BATCH_POLYGON_PAGE]];
					clipUniforms = true;
					clipScaleX = 1 / resources.width(clip);
					clipScaleY = 1 / resources.height(clip);
					clipOffsetX = -c[batch + BATCH_POLYGON_X] * clipScaleX;
					clipOffsetY = -c[batch + BATCH_POLYGON_Y] * clipScaleY;
				} else {
					clip = polygonPages.items[0]; // Runs open on page 0, the run keys page them.
					polygonPaged = (flags & FLAG_POLYGON_PER_RUN) !== 0;
				}
			} else if (c[batch + BATCH_GROUP_CLIP] !== -1) {
				variant |= VECTOR_GROUP_CLIP;
				const source = c[batch + BATCH_GROUP_CLIP], s = source << 2;
				clip = this.groupClipPages.items[source];
				clipUniforms = true;
				const coords = this.groupClipCoords;
				clipScaleX = coords[s + 2];
				clipScaleY = coords[s + 3];
				clipOffsetX = (c[batch + BATCH_GROUP_CLIP_TARGET_X] - coords[s]) * clipScaleX;
				clipOffsetY = (c[batch + BATCH_GROUP_CLIP_TARGET_Y] - coords[s + 1]) * clipScaleY;
			}
			const data = this.dataPages.items[c[batch + BATCH_DATA_PAGE]], mesh = this.meshes.items[c[batch + BATCH_MESH_PAGE]];
			const textureMapX = 1 / resources.height(data), pmaMode = (flags & FLAG_PMA_TEXTURES) !== 0 ? 1 : 2;
			const clipEnabled = clipUniforms ? 1 : 0;
			const firstSlab = c[batch + BATCH_SLAB];
			if (covering) {
				const u = out.uniforms(combined);
				out.viewport(u, viewportX, viewportY, viewportWidth, viewportHeight);
				// Coverage batches are never clipped: the clip map is the remap.
				if (remap != null) out.vec4(u + UNIFORM_CLIP_MAP, remap[0], remap[1], remap[2], remap[3]);
				out.values[u + UNIFORM_TEXTURE_MAP] = textureMapX;
				out.vec4(u + UNIFORM_FLAGS, pmaMode, 0, coverage, 0);
				this.draw(out, variant, coverageBlend, state, viewportX, viewportY, viewportWidth, viewportHeight, scissorX, scissorY,
					scissorWidth, scissorHeight, u, data, paint, clip, feather, mesh, firstSlab, slabCount, -1);
				continue;
			}
			const runStart = c[batch + BATCH_BLEND_RUN], runEnd = runStart + c[batch + BATCH_BLEND_RUNS];
			let cursor = 0, key: number = BlendMode.Normal, order = runEnd > runStart ? runs[runStart + 2] : -1;
			for (let ri = runStart; ri <= runEnd; ri += RUN_SIZE) {
				const slab = ri < runEnd ? Math.min(runs[ri], slabCount) : slabCount;
				if (slab > cursor) {
					const mode = key & RUN_MODE;
					const runClip = polygonPaged ? polygonPages.items[(key & RUN_POLYGON_PAGE) >>> RUN_POLYGON_SHIFT] : clip;
					const u = out.uniforms(combined);
					out.viewport(u, viewportX, viewportY, viewportWidth, viewportHeight);
					if (clipUniforms) out.vec4(u + UNIFORM_CLIP_MAP, clipScaleX, clipScaleY, clipOffsetX, clipOffsetY);
					out.values[u + UNIFORM_TEXTURE_MAP] = textureMapX;
					out.vec4(u + UNIFORM_FLAGS, pmaMode, CommandWriter.preblend(mode), 0, clipEnabled);
					this.draw(out, variant, mode, state, viewportX, viewportY, viewportWidth, viewportHeight, scissorX, scissorY,
						scissorWidth, scissorHeight, u, data, paint, runClip, feather, mesh, firstSlab + cursor, slab - cursor, order);
					cursor = slab;
				}
				if (ri < runEnd) {
					key = runs[ri + 1];
					order = runs[ri + 2];
				}
			}
		}
	}

	private draw (out: CommandWriter, variant: number, blend: number, state: number, viewportX: number, viewportY: number,
		viewportWidth: number, viewportHeight: number, scissorX: number, scissorY: number, scissorWidth: number, scissorHeight: number,
		uniforms: number, data: number, paint: number, clip: number, feather: number, mesh: number, first: number, count: number,
		order: number) {
		const t = out.state(PROGRAM_VECTOR, variant, blend, state, viewportX, viewportY, viewportWidth, viewportHeight, uniforms);
		if ((state & SCISSOR_MASK) >= SCISSOR_RECT) out.scissor(t, scissorX, scissorY, scissorWidth, scissorHeight);
		const states = out.states;
		states[t + STATE_DATA] = data;
		states[t + STATE_PAINT] = paint;
		states[t + STATE_CLIP] = clip;
		states[t + STATE_FEATHER] = feather;
		const d = out.draw(t, GEOMETRY_SLABS);
		const c = out.commands;
		c[d + MESH_RESOURCE] = mesh;
		c[d + MESH_FIRST] = first;
		c[d + MESH_COUNT] = count;
		c[d + DRAW_ORDER] = order;
	}

	/** Refreshes the vector byte counts of the shared {@link Metrics}. */
	updateMetrics (resources: ResourceWriter) {
		const metrics = this.metrics;
		metrics.cacheBytes = this.compiler.cacheBytes();
		let bytes = 0;
		const meshPages = this.product.meshPages;
		for (let i = 0, n = meshPages.length; i < n; i++)
			bytes += meshPages[i].staging.length * 4;
		const meshes = this.meshes;
		for (let i = 0, n = meshes.size; i < n; i++) {
			const id = meshes.items[i];
			if (id !== -1) bytes += resources.width(id) * (SlabCompiler.SLAB_BYTES - MESH_VERTEX_SIZE * 4 * 4);
		}
		metrics.meshBytes = bytes;
		bytes = 0;
		const dataPages = this.dataPages;
		for (let i = 0, n = dataPages.size; i < n; i++)
			bytes += resources.height(dataPages.items[i]) * DATA_WIDTH * 16;
		metrics.dataPageBytes = bytes;
		metrics.featherPageBytes = this.pageBytes(resources, this.featherPages);
		metrics.polygonClipPageBytes = this.pageBytes(resources, this.polygonPages);
	}

	private pageBytes (resources: ResourceWriter, pages: IntArray): number {
		let bytes = 0;
		for (let i = 0, n = pages.size; i < n; i++) {
			const id = pages.items[i];
			bytes += resources.width(id) * resources.height(id);
		}
		return bytes * (this.r8Target ? 1 : 4);
	}

	/** Releases the bin caches and the last plan's attachment and texture references. */
	clear () {
		this.compiler.clear();
		this.product.clearPaintTextures();
	}

	/** Forgets the resource ids after {@link RenderResources} released them. */
	releaseResources () {
		this.meshes.clear();
		this.dataPages.clear();
		this.featherPages.clear();
		this.polygonPages.clear();
		this.polygonMeshes.clear();
		this.product.featherAtlas.textureSizes.clear();
		this.product.polygonAtlas.textureSizes.clear();
		this.meshUploaded.clear();
		this.dataUploaded.clear();
	}

	/** Never call with an unemitted plan.
	 * @internal */
	releaseFeatherPages (resources: ResourceWriter) {
		SlabEmitter.releasePages(resources, this.featherPages, this.product.featherAtlas);
	}

	/** @internal */
	releasePolygonPages (resources: ResourceWriter) {
		SlabEmitter.releasePages(resources, this.polygonPages, this.product.polygonAtlas);
	}

	private static releasePages (resources: ResourceWriter, pages: IntArray, atlas: Atlas) {
		for (let i = 0, n = pages.size; i < n; i++)
			resources.release(pages.items[i]);
		pages.clear();
		atlas.textureSizes.clear();
	}

	private ensurePages (resources: ResourceWriter, pages: IntArray, atlas: Atlas, feather: boolean) {
		const sizes = atlas.sizes;
		for (let page = 0, n = atlas.page; page <= n; page++) {
			const width = sizes[page << 1], height = sizes[(page << 1) + 1];
			if (page < pages.size) {
				const id = pages.items[page];
				if (resources.width(id) >= width && resources.height(id) >= height) continue;
				resources.resize(id, width, height);
			} else
				pages.add(resources.create(RenderResources.COVERAGE, width, height, feather ? RenderResources.LINEAR : 0));
		}
		if (atlas.page >= atlas.usedPages) atlas.usedPages = atlas.page + 1;
		SlabEmitter.textureSizes(resources, pages, atlas);
		atlas.frozenPages = atlas.page + 1;
	}

	private evict (resources: ResourceWriter) {
		const compiler = this.compiler;
		compiler.evict(this.frameId);
		const product = this.product;
		const pages = Math.max(this.meshPagesUsed, 1);
		if (product.meshPages.length > pages) product.meshPages.length = pages;
		const meshes = this.meshes;
		while (meshes.size > pages) {
			const id = meshes.pop();
			if (id !== -1) resources.release(id);
		}
		this.meshPagesUsed = 0;
		const page0 = product.meshPages[0];
		const meshUsed = Math.max(this.meshSlabsUsed, Math.min(INITIAL_SLABS, compiler.maxMeshSlabs));
		if (meshes.size > 0 && meshes.items[0] !== -1 && resources.width(meshes.items[0]) > meshUsed * 2) {
			resources.release(meshes.items[0]);
			meshes.items[0] = -1;
		}
		if (page0.staging.length > meshUsed * 2 * MESH_VERTEX_SIZE * 4) page0.staging = Utils.emptyf;
		this.meshSlabsUsed = 0;
		const dataPages = this.dataPages;
		while (dataPages.size > Math.max(this.dataPagesUsed, 1))
			resources.release(dataPages.pop());
		this.dataPagesUsed = 0;
		const polygonMeshes = this.polygonMeshes;
		while (polygonMeshes.size > this.polygonMeshesUsed) {
			const id = polygonMeshes.pop();
			if (id !== -1) resources.release(id);
		}
		this.polygonMeshesUsed = 0;
		SlabEmitter.shrinkPages(resources, this.featherPages, product.featherAtlas);
		SlabEmitter.shrinkPages(resources, this.polygonPages, product.polygonAtlas);
	}

	private static textureMaps (out: CommandWriter, id: number, rows: number) {
		const states = out.states;
		const values = out.values;
		for (let t = 0, n = out.statesSize; t < n; t += STATE_SIZE)
			if (states[t + STATE_DATA] === id) values[states[t + STATE_UNIFORMS] + UNIFORM_TEXTURE_MAP] = 1 / rows;
	}

	private static shrinkPages (resources: ResourceWriter, pages: IntArray, atlas: Atlas) {
		while (pages.size > Math.max(atlas.usedPages, 1))
			resources.release(pages.pop());
		if (pages.size > 0) {
			const align = atlas.initialSize - 1;
			const width = (atlas.usedWidth + align) & ~align, height = (atlas.usedHeight + align) & ~align;
			const first = pages.first();
			if (width === 0 || resources.width(first) > width * 2 || resources.height(first) > height * 2) {
				resources.release(first);
				pages.removeIndex(0);
			}
		}
		atlas.usedPages = atlas.usedWidth = atlas.usedHeight = 0;
		SlabEmitter.textureSizes(resources, pages, atlas);
	}

	private static textureSizes (resources: ResourceWriter, pages: IntArray, atlas: Atlas) {
		const sizes = atlas.textureSizes;
		sizes.clear();
		for (let i = 0, n = pages.size; i < n; i++) {
			const id = pages.items[i];
			sizes.add(resources.width(id), resources.height(id));
		}
	}
}
