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
import { RenderCommands } from "../render/RenderCommands.js";
import type { Texture } from "../Texture.js";
import { Utils } from "../Utils.js";
import { Atlas } from "./Atlas.js";
import type { Binner } from "./Binner.js";

/** The GPU shape output that {@link SlabCompiler} packs and {@link SlabEmitter} emits. Per plan, until the next plan compiles:
 * batches, boundaries, and producer jobs. Per product, until {@link beginProduct}: mesh and data pages, polygon clip meshes, and
 * the feather and polygon atlases, which plans only append to since earlier sections reference them.
 * @internal */
export class SlabProduct {
	/** A batch draws a slab range of one mesh page with one data page, paint texture, feather page, and polygon or group clip, a
	 * DRAW per blend run. GROUP_CLIP is a {@link groupClipJobs} index or -1. */
	static readonly BATCH_MESH_PAGE = 0;
	static readonly BATCH_SLAB = 1;
	static readonly BATCH_SLABS = 2;
	static readonly BATCH_DATA_PAGE = 3;
	static readonly BATCH_BLEND_RUN = 4;
	static readonly BATCH_BLEND_RUNS = 5;
	static readonly BATCH_PAINT_TEXTURE = 6;
	static readonly BATCH_FEATHER_PAGE = 7;
	static readonly BATCH_POLYGON_PAGE = 8;
	static readonly BATCH_POLYGON_JOB = 9;
	static readonly BATCH_POLYGON_X = 10;
	static readonly BATCH_POLYGON_Y = 11;
	static readonly BATCH_GROUP_CLIP = 12;
	static readonly BATCH_GROUP_CLIP_TARGET_X = 13;
	static readonly BATCH_GROUP_CLIP_TARGET_Y = 14;
	static readonly BATCH_FLAGS = 15;
	static readonly BATCH_SIZE = 16;
	/** PMA_TEXTURES when the paint texture is premultiplied, colors always are. */
	static readonly FLAG_COVERAGE = 1;
	static readonly FLAG_PMA_TEXTURES = 2;
	static readonly FLAG_POLYGON = 4;
	static readonly FLAG_POLYGON_UNIFORM = 8;
	static readonly FLAG_POLYGON_PER_RUN = 16;
	static readonly FLAG_GRADIENT = 32;
	static readonly FLAG_INNER_FEATHER = 64;

	/** Cleared texels around each polygon clip region. */
	static readonly BORDER = 1;
	/** TRIANGLES is a batch-relative offset and count, GROUP_CLIP is source + 1 or 0 for none. */
	static readonly POLYGON_JOB_REGION = 0;
	static readonly POLYGON_JOB_WINDOW = 4;
	static readonly POLYGON_JOB_INVERSE = 6;
	static readonly POLYGON_JOB_TRIANGLES = 7;
	static readonly POLYGON_JOB_GROUP_CLIP = 9;
	static readonly POLYGON_JOB_GROUP_CLIP_TARGET = 10;
	static readonly POLYGON_JOB_PAGE = 12;
	static readonly POLYGON_JOB_VIEWPORT = 13;
	static readonly POLYGON_JOB_SIZE = 17;
	/** VERTICES is offset,floats, TRIANGLES is offset,count, JOBS_END is the end of the batch's polygon jobs. Each batch is one
	 * upload with 16-bit indices, starting with {@link POLYGON_QUAD}. */
	static readonly POLYGON_BATCH_VERTICES = 0;
	static readonly POLYGON_BATCH_TRIANGLES = 2;
	static readonly POLYGON_BATCH_JOBS_END = 4;
	static readonly POLYGON_BATCH_SIZE = 5;
	static readonly POLYGON_QUAD: readonly number[] = [-1, -1, -1, 1, 1, 1, 1, -1];

	/** BOUNDS is window x,y,x2,y2, SCALE/OFFSET map window to atlas, PROJECTION scales NDC into the margin inflated viewport. */
	static readonly FEATHER_JOB_SLAB = 0;
	static readonly FEATHER_JOB_SLABS = 1;
	static readonly FEATHER_JOB_BOUNDS = 2;
	static readonly FEATHER_JOB_VIEWPORT = 6;
	static readonly FEATHER_JOB_REGION = 10;
	static readonly FEATHER_JOB_SCALE_X = 14;
	static readonly FEATHER_JOB_SCALE_Y = 15;
	static readonly FEATHER_JOB_OFFSET_X = 16;
	static readonly FEATHER_JOB_OFFSET_Y = 17;
	static readonly FEATHER_JOB_PROJECTION_X = 18;
	static readonly FEATHER_JOB_PROJECTION_Y = 19;
	static readonly FEATHER_JOB_PAGE = 20;
	static readonly FEATHER_JOB_MESH_PAGE = 21;
	static readonly FEATHER_JOB_DATA_PAGE = 22;
	static readonly FEATHER_JOB_SIZE = 23;
	static readonly FEATHER_PATCH_SIZE = 14;

	batches: Int32Array = Utils.emptyi;
	boundaries: Int32Array = Utils.emptyi;
	blendRuns: Int32Array = Utils.emptyi;
	groupClipJobs: Int32Array = Utils.emptyi;
	batchesSize = 0;
	boundariesSize = 0;
	blendRunsSize = 0;
	groupClipJobsSize = 0;
	paintTextures: (Texture | null)[] = [];
	paintTexturesSize = 0;
	readonly meshPages: MeshPage[] = [];
	meshPage = 0;

	/** Closed data pages: the binner writes the current one. */
	readonly dataArenas: Float32Array[] = [];
	readonly dataSizes = new IntArray(4);
	private readonly arenaPool: Float32Array[] = [];
	dataPage = 0;
	maxDataPages = 4;
	private data: Float32Array = Utils.emptyf; // The current page as of settleData().
	private dataSize = 0;
	private nextDataPageId = 0;

	featherJobs: Float32Array = Utils.emptyf;
	featherVertices: Float32Array = Utils.emptyf;
	featherPatches: Float32Array = Utils.emptyf;
	featherComposites: Int32Array = Utils.emptyi;
	featherJobsSize = 0;
	featherVerticesSize = 0;
	featherPatchesSize = 0;
	featherCompositesSize = 0;
	featherStaged = 0;
	readonly featherAtlas = new Atlas(128);

	polygonJobs: Float32Array = Utils.emptyf;
	polygonVertices: Float32Array = Utils.emptyf;
	polygonTriangles: Uint16Array = Utils.emptys;
	polygonBatches: Int32Array = Utils.emptyi;
	polygonPatches: Int32Array = Utils.emptyi;
	polygonJobsSize = 0;
	polygonVerticesSize = 0;
	polygonTrianglesSize = 0;
	polygonBatchesSize = 0;
	polygonPatchesSize = 0;
	polygonBatchStart = 0;
	readonly polygonAtlas = new Atlas(256);

	private markMeshPage = 0;
	private markStaged = 0;
	private markPolygonVertices = 0;
	private markPolygonTriangles = 0;
	private markPolygonBatches = 0;
	private markDataPage = 0;
	private markDataSize = 0;

	/** The prior product's arenas must be consumed. */
	beginProduct (binner: Binner) {
		this.meshPage = 0;
		const pages = this.meshPages;
		for (let i = 0, n = pages.length; i < n; i++)
			pages[i].stagedFloats = 0;
		this.polygonVerticesSize = 0;
		this.polygonTrianglesSize = 0;
		this.polygonBatchesSize = 0;
		this.polygonAtlas.begin();
		this.featherAtlas.begin();
		binner.slabs = binner.featherSlabs = 0;
		this.arenaPool.push(...this.dataArenas);
		this.dataArenas.length = 0;
		this.dataSizes.clear();
		this.dataPage = -1;
		this.beginDataPage(binner);
	}

	/** Saves the state the next plan rolls back to. */
	mark (binner: Binner) {
		this.markMeshPage = this.meshPage;
		this.markStaged = this.ensureMeshPage().stagedFloats;
		this.markPolygonVertices = this.polygonVerticesSize;
		this.markPolygonTriangles = this.polygonTrianglesSize;
		this.markPolygonBatches = this.polygonBatchesSize;
		this.markDataPage = this.dataPage;
		this.markDataSize = binner.dataSize;
		this.polygonAtlas.mark();
		this.featherAtlas.mark();
	}

	/** Rolls back to the mark and clears the plan's batches and jobs. */
	beginPlan (binner: Binner) {
		if (this.dataPage !== this.markDataPage || binner.dataSize !== this.markDataSize) {
			while (this.dataPage > this.markDataPage) {
				this.arenaPool.push(binner.data);
				// biome-ignore lint/style/noNonNullAssertion: a later page closed this one.
				binner.data = this.dataArenas.pop()!;
				this.dataSizes.pop();
				this.dataPage--;
			}
			binner.dataSize = this.markDataSize;
			binner.dataPageId = this.nextDataPageId++;
		}
		this.batchesSize = 0;
		this.boundariesSize = 0;
		this.blendRunsSize = 0;
		this.clearPaintTextures();
		this.groupClipJobsSize = 0;
		this.polygonJobsSize = 0;
		this.polygonVerticesSize = this.markPolygonVertices;
		this.polygonTrianglesSize = this.markPolygonTriangles;
		this.polygonBatchesSize = this.polygonBatchStart = this.markPolygonBatches;
		this.polygonPatchesSize = 0;
		this.polygonAtlas.rollback();
		this.featherJobsSize = 0;
		this.featherVerticesSize = 0;
		this.featherPatchesSize = 0;
		this.featherCompositesSize = 0;
		this.featherStaged = 0;
		this.featherAtlas.rollback();
		this.meshPage = this.markMeshPage;
		const pages = this.meshPages;
		pages[this.meshPage].stagedFloats = this.markStaged;
		for (let i = this.meshPage + 1, n = pages.length; i < n; i++)
			pages[i].stagedFloats = 0;
	}

	/** Closes the binner's data page and has it write the next.
	 * @returns False when the product has no page left. */
	beginDataPage (binner: Binner): boolean {
		if (this.dataPage + 1 >= this.maxDataPages) return false;
		if (this.dataPage >= 0) {
			this.dataArenas.push(binner.data);
			this.dataSizes.add(binner.dataSize);
			binner.data = this.arenaPool.length > 0 ? this.arenaPool.pop() as Float32Array : Utils.emptyf;
		}
		this.dataPage++;
		binner.dataPageId = this.nextDataPageId++;
		binner.dataSize = 0;
		binner.beginBatch();
		return true;
	}

	/** Makes the binner's data page readable by {@link dataArena} and {@link dataPageSize}. */
	settleData (binner: Binner) {
		this.data = binner.data;
		this.dataSize = binner.dataSize;
	}

	dataArena (page: number): Float32Array {
		return page === this.dataPage ? this.data : this.dataArenas[page];
	}

	dataPageSize (page: number): number {
		return page === this.dataPage ? this.dataSize : this.dataSizes.items[page];
	}

	releaseArenas () {
		this.arenaPool.length = 0;
		this.dataArenas.length = 0;
		this.dataSizes.clear();
		this.data = Utils.emptyf;
	}

	ensureMeshPage (): MeshPage {
		const pages = this.meshPages;
		while (pages.length <= this.meshPage)
			pages.push(new MeshPage());
		return pages[this.meshPage];
	}

	batch (): number {
		const b = this.batchesSize;
		if (this.batches.length < b + SlabProduct.BATCH_SIZE) this.batches = Utils.grow(this.batches, b, SlabProduct.BATCH_SIZE);
		this.batchesSize = b + SlabProduct.BATCH_SIZE;
		return b;
	}

	boundary (): number {
		const index = this.boundariesSize;
		this.boundaries = Utils.grow(this.boundaries, index, 1);
		this.boundaries[index] = this.batchesSize;
		this.boundariesSize = index + 1;
		return index;
	}

	paintTexture (texture: Texture): number {
		const index = this.paintTexturesSize;
		const paintTextures = this.paintTextures;
		if (index > 0 && paintTextures[index - 1] === texture) return index - 1;
		paintTextures[index] = texture;
		this.paintTexturesSize = index + 1;
		return index;
	}

	clearPaintTextures () {
		this.paintTextures.fill(null, 0, this.paintTexturesSize);
		this.paintTexturesSize = 0;
	}

	groupClip (job: number): number {
		const index = this.groupClipJobsSize;
		if (index > 0 && this.groupClipJobs[index - 1] === job) return index - 1;
		this.groupClipJobs = Utils.grow(this.groupClipJobs, index, 1);
		this.groupClipJobs[index] = job;
		this.groupClipJobsSize = index + 1;
		return index;
	}
}

/** @internal */
export class MeshPage {
	staging: Float32Array = Utils.emptyf;
	stagedFloats = 0;

	stagedSlabs (): number {
		return (this.stagedFloats / (RenderCommands.MESH_VERTEX_SIZE * 4)) | 0;
	}
}
