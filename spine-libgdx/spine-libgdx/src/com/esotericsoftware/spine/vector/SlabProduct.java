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

import static com.esotericsoftware.spine.render.RenderCommands.*;
import static com.esotericsoftware.spine.utils.SpineUtils.*;

import java.util.Arrays;

import com.badlogic.gdx.graphics.Texture;
import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.IntArray;

/** The GPU shape output that {@link SlabCompiler} packs and {@link SlabEmitter} emits. Per plan, until the next plan compiles:
 * batches, boundaries, and producer jobs. Per product, until {@link #beginProduct(Binner)}: mesh and data pages, polygon clip
 * meshes, and the feather and polygon atlases, which plans only append to since earlier sections reference them. */
class SlabProduct {
	/** A batch draws a slab range of one mesh page with one data page, paint texture, feather page, and polygon or group clip, a
	 * DRAW per blend run. GROUP_CLIP is a {@link #groupClipJobs} index or -1. */
	static final int BATCH_MESH_PAGE = 0, BATCH_SLAB = 1, BATCH_SLABS = 2, BATCH_DATA_PAGE = 3, BATCH_BLEND_RUN = 4,
		BATCH_BLEND_RUNS = 5, BATCH_PAINT_TEXTURE = 6, BATCH_FEATHER_PAGE = 7, BATCH_POLYGON_PAGE = 8, BATCH_POLYGON_JOB = 9,
		BATCH_POLYGON_X = 10, BATCH_POLYGON_Y = 11, BATCH_GROUP_CLIP = 12, BATCH_GROUP_CLIP_TARGET_X = 13,
		BATCH_GROUP_CLIP_TARGET_Y = 14, BATCH_FLAGS = 15, BATCH_SIZE = 16;
	/** PMA_TEXTURES when the paint texture is premultiplied, colors always are. */
	static final int FLAG_COVERAGE = 1, FLAG_PMA_TEXTURES = 2, FLAG_POLYGON = 4, FLAG_POLYGON_UNIFORM = 8,
		FLAG_POLYGON_PER_RUN = 16, FLAG_GRADIENT = 32, FLAG_INNER_FEATHER = 64;

	/** Cleared texels around each polygon clip region. */
	static final int BORDER = 1;
	/** TRIANGLES is a batch-relative offset and count, GROUP_CLIP is source + 1 or 0 for none. */
	static final int POLYGON_JOB_REGION = 0, POLYGON_JOB_WINDOW = 4, POLYGON_JOB_INVERSE = 6, POLYGON_JOB_TRIANGLES = 7,
		POLYGON_JOB_GROUP_CLIP = 9, POLYGON_JOB_GROUP_CLIP_TARGET = 10, POLYGON_JOB_PAGE = 12, POLYGON_JOB_VIEWPORT = 13,
		POLYGON_JOB_SIZE = 17;
	/** VERTICES is offset,floats, TRIANGLES is offset,count, JOBS_END is the end of the batch's polygon jobs. Each batch is one
	 * upload with 16-bit indices, starting with {@link #POLYGON_QUAD}. */
	static final int POLYGON_BATCH_VERTICES = 0, POLYGON_BATCH_TRIANGLES = 2, POLYGON_BATCH_JOBS_END = 4, POLYGON_BATCH_SIZE = 5;
	static final float[] POLYGON_QUAD = {-1, -1, -1, 1, 1, 1, 1, -1};

	/** BOUNDS is window x,y,x2,y2, SCALE/OFFSET map window to atlas, PROJECTION scales NDC into the margin inflated viewport. */
	static final int FEATHER_JOB_SLAB = 0, FEATHER_JOB_SLABS = 1, FEATHER_JOB_BOUNDS = 2, FEATHER_JOB_VIEWPORT = 6,
		FEATHER_JOB_REGION = 10, FEATHER_JOB_SCALE_X = 14, FEATHER_JOB_SCALE_Y = 15, FEATHER_JOB_OFFSET_X = 16,
		FEATHER_JOB_OFFSET_Y = 17, FEATHER_JOB_PROJECTION_X = 18, FEATHER_JOB_PROJECTION_Y = 19, FEATHER_JOB_PAGE = 20,
		FEATHER_JOB_MESH_PAGE = 21, FEATHER_JOB_DATA_PAGE = 22, FEATHER_JOB_SIZE = 23;
	static final int FEATHER_PATCH_SIZE = 14;

	int[] batches = emptyi, boundaries = emptyi, blendRuns = emptyi, groupClipJobs = emptyi;
	int batchesSize, boundariesSize, blendRunsSize, groupClipJobsSize;
	Texture[] paintTextures = new Texture[4];
	int paintTexturesSize;
	final Array<MeshPage> meshPages = new Array(MeshPage[]::new);
	int meshPage;

	/** Closed data pages: the binner writes the current one. */
	final Array<float[]> dataArenas = new Array(float[][]::new);
	final IntArray dataSizes = new IntArray(4);
	private final Array<float[]> arenaPool = new Array(float[][]::new);
	int dataPage, maxDataPages = 4;
	private float[] data = emptyf; // The current page as of settleData().
	private int dataSize;
	private long nextDataPageId;

	float[] featherJobs = emptyf;
	float[] featherVertices = emptyf;
	float[] featherPatches = emptyf;
	int[] featherComposites = emptyi;
	int featherJobsSize, featherVerticesSize, featherPatchesSize, featherCompositesSize, featherStaged;
	final Atlas featherAtlas = new Atlas(128);

	float[] polygonJobs = emptyf;
	float[] polygonVertices = emptyf;
	short[] polygonTriangles = emptys;
	int[] polygonBatches = emptyi;
	int[] polygonPatches = emptyi;
	int polygonJobsSize, polygonVerticesSize, polygonTrianglesSize, polygonBatchesSize, polygonPatchesSize;
	int polygonBatchStart;
	final Atlas polygonAtlas = new Atlas(256);

	private int markMeshPage, markStaged, markPolygonVertices, markPolygonTriangles, markPolygonBatches, markDataPage,
		markDataSize;

	/** The prior product's arenas must be consumed. */
	void beginProduct (Binner binner) {
		meshPage = 0;
		MeshPage[] pages = meshPages.items;
		for (int i = 0, n = meshPages.size; i < n; i++)
			pages[i].stagedFloats = 0;
		polygonVerticesSize = 0;
		polygonTrianglesSize = 0;
		polygonBatchesSize = 0;
		polygonAtlas.begin();
		featherAtlas.begin();
		binner.slabs = binner.featherSlabs = 0;
		arenaPool.addAll(dataArenas);
		dataArenas.clear();
		dataSizes.clear();
		dataPage = -1;
		beginDataPage(binner);
	}

	/** Saves the state the next plan rolls back to. */
	void mark (Binner binner) {
		markMeshPage = meshPage;
		markStaged = ensureMeshPage().stagedFloats;
		markPolygonVertices = polygonVerticesSize;
		markPolygonTriangles = polygonTrianglesSize;
		markPolygonBatches = polygonBatchesSize;
		markDataPage = dataPage;
		markDataSize = binner.dataSize;
		polygonAtlas.mark();
		featherAtlas.mark();
	}

	/** Rolls back to the mark and clears the plan's batches and jobs. */
	void beginPlan (Binner binner) {
		if (dataPage != markDataPage || binner.dataSize != markDataSize) {
			while (dataPage > markDataPage) {
				arenaPool.add(binner.data);
				binner.data = dataArenas.pop();
				dataSizes.pop();
				dataPage--;
			}
			binner.dataSize = markDataSize;
			binner.dataPageId = nextDataPageId++;
		}
		batchesSize = 0;
		boundariesSize = 0;
		blendRunsSize = 0;
		clearPaintTextures();
		groupClipJobsSize = 0;
		polygonJobsSize = 0;
		polygonVerticesSize = markPolygonVertices;
		polygonTrianglesSize = markPolygonTriangles;
		polygonBatchesSize = polygonBatchStart = markPolygonBatches;
		polygonPatchesSize = 0;
		polygonAtlas.rollback();
		featherJobsSize = 0;
		featherVerticesSize = 0;
		featherPatchesSize = 0;
		featherCompositesSize = 0;
		featherStaged = 0;
		featherAtlas.rollback();
		meshPage = markMeshPage;
		MeshPage[] pages = meshPages.items;
		pages[meshPage].stagedFloats = markStaged;
		for (int i = meshPage + 1, n = meshPages.size; i < n; i++)
			pages[i].stagedFloats = 0;
	}

	/** Closes the binner's data page and has it write the next.
	 * @return False when the product has no page left. */
	boolean beginDataPage (Binner binner) {
		if (dataPage + 1 >= maxDataPages) return false;
		if (dataPage >= 0) {
			dataArenas.add(binner.data);
			dataSizes.add(binner.dataSize);
			binner.data = arenaPool.size > 0 ? arenaPool.pop() : emptyf;
		}
		dataPage++;
		binner.dataPageId = nextDataPageId++;
		binner.dataSize = 0;
		binner.beginBatch();
		return true;
	}

	/** Makes the binner's data page readable by {@link #dataArena(int)} and {@link #dataSize(int)}. */
	void settleData (Binner binner) {
		data = binner.data;
		dataSize = binner.dataSize;
	}

	float[] dataArena (int page) {
		return page == dataPage ? data : dataArenas.items[page];
	}

	int dataSize (int page) {
		return page == dataPage ? dataSize : dataSizes.items[page];
	}

	void releaseArenas () {
		arenaPool.clear();
		dataArenas.clear();
		dataSizes.clear();
		data = emptyf;
	}

	MeshPage ensureMeshPage () {
		while (meshPages.size <= meshPage)
			meshPages.add(new MeshPage());
		return meshPages.items[meshPage];
	}

	int batch () {
		int b = batchesSize;
		if (batches.length < b + BATCH_SIZE) batches = grow(batches, b, BATCH_SIZE);
		batchesSize = b + BATCH_SIZE;
		return b;
	}

	int boundary () {
		int index = boundariesSize;
		boundaries = grow(boundaries, index, 1);
		boundaries[index] = batchesSize;
		boundariesSize = index + 1;
		return index;
	}

	int paintTexture (Texture texture) {
		int index = paintTexturesSize;
		Texture[] paintTextures = this.paintTextures;
		if (index > 0 && paintTextures[index - 1] == texture) return index - 1;
		if (paintTextures.length == index) this.paintTextures = paintTextures = grow(paintTextures, index, 1);
		paintTextures[index] = texture;
		paintTexturesSize = index + 1;
		return index;
	}

	void clearPaintTextures () {
		Arrays.fill(paintTextures, 0, paintTexturesSize, null);
		paintTexturesSize = 0;
	}

	int groupClip (int job) {
		int index = groupClipJobsSize;
		if (index > 0 && groupClipJobs[index - 1] == job) return index - 1;
		groupClipJobs = grow(groupClipJobs, index, 1);
		groupClipJobs[index] = job;
		groupClipJobsSize = index + 1;
		return index;
	}

	static class MeshPage {
		float[] staging = emptyf;
		int stagedFloats;

		int stagedSlabs () {
			return stagedFloats / (MESH_VERTEX_SIZE * 4);
		}
	}
}
