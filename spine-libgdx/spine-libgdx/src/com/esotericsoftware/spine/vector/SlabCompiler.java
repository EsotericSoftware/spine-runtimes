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

import static com.esotericsoftware.spine.BlendMode.*;
import static com.esotericsoftware.spine.render.RenderCommands.*;
import static com.esotericsoftware.spine.render.RenderSettings.*;
import static com.esotericsoftware.spine.utils.SpineUtils.*;
import static com.esotericsoftware.spine.utils.SpineUtils.size;
import static com.esotericsoftware.spine.vector.Binner.*;
import static com.esotericsoftware.spine.vector.SlabProduct.*;

import com.badlogic.gdx.graphics.Texture;
import com.badlogic.gdx.graphics.g2d.TextureRegion;
import com.badlogic.gdx.math.MathUtils;
import com.badlogic.gdx.math.Matrix4;
import com.badlogic.gdx.utils.FloatArray;
import com.badlogic.gdx.utils.Null;
import com.badlogic.gdx.utils.ShortArray;

import com.esotericsoftware.spine.attachments.RegionAttachment;
import com.esotericsoftware.spine.render.Metrics;
import com.esotericsoftware.spine.render.RenderSnapshot;
import com.esotericsoftware.spine.utils.SkeletonClipper;
import com.esotericsoftware.spine.vector.SlabProduct.MeshPage;

/** The GPU slab backend of {@link ShapeCompiler}: packs binned slabs into the {@link SlabProduct}'s batches (split where state
 * changes), mesh and data pages, polygon clip spans and jobs, group clips, and reduced resolution feather jobs. The plans
 * compiled until {@link #reset()} form one product, appending to its pages and atlases. Owned by {@link SlabEmitter}. */
class SlabCompiler extends ShapeCompiler {
	static final int GUTTER = 2;
	static final int SLAB_BYTES = MESH_VERTEX_SIZE * 4 * 4 * 2 + 12;
	static private final float FEATHER_STEEP_SCALE = 0.5f, FEATHER_STEEP_REACH = 0.66f;
	static private final int POLYGON_PAGES = (RUN_POLYGON_PAGE >>> RUN_POLYGON_SHIFT) + 1;

	final SlabProduct product;
	private final Space featherSpace = new Space();
	private final boolean bufferedFeathers, r8Target;
	final int maxTextureSize;
	int maxPolygonSize = BUDGET_CLIP_PAGE_SIZE, maxFeatherSize = BUDGET_FEATHER_PAGE_SIZE;
	int maxMeshSlabs, maxMeshPages;
	boolean productOpen, pmaTextures;
	private long targetBudget;
	private boolean firstUnit, cut;
	private int compileDropped;
	private final Metrics compileMark = new Metrics();
	private boolean coverageDark;
	private final int[] contentBounds = new int[4];

	private @Null Texture paintTexture;
	private boolean paintTextureSampled;
	private int groupClipJob = -1, groupClipSource = -1, groupClipTargetX, groupClipTargetY;

	private boolean polygonInverse, polygonPacked, polygonPerRun;
	private int polygonVersion, packedVersion = -1, packedTriangles, uniformPolygon = -1;
	private @Null Object polygonAttachment;
	private float[] polygonVertices = emptyf;
	private short[] polygonTriangles = emptys;
	private int polygonVerticesSize, polygonTrianglesSize;
	private int styleFlags;

	private boolean spanOpen, spanUniform;
	private int spanRecord = -1;
	private final Mark spanMark = new Mark();

	private boolean featherPending, featherOpen;
	private int featherPage = -1;
	private final Mark featherMark = new Mark();
	private float[] paintAnchors = emptyf;

	SlabCompiler (SlabProduct product, Binner binner, Painter painter, Metrics metrics, boolean bufferedFeathers,
		int maxTextureSize, boolean r8Target) {
		super(binner, painter, metrics, false);
		this.product = product;
		this.bufferedFeathers = bufferedFeathers;
		this.maxTextureSize = maxTextureSize;
		this.r8Target = r8Target;
		maxMeshBytes(32 * 1024 * 1024);
	}

	/** Starts the product when none is open and saves the state the next plan rolls back to. */
	void mark () {
		if (!productOpen) {
			productOpen = true;
			product.beginProduct(binner);
		}
		product.mark(binner);
	}

	void reset () {
		productOpen = false;
	}

	boolean beginPlan (boolean retry, boolean content, Matrix4 combined, int viewportX, int viewportY, int viewportWidth,
		int viewportHeight) {
		if (!retry) mark();
		if (!content && product.batchesSize == 0) return false;
		begin(combined, viewportX, viewportY, viewportWidth, viewportHeight, 0);
		if (!content) return false;
		compileUses = cacheUses;
		binner.meshFull = false;
		compileDropped = binner.droppedContent;
		if (RENDER_METRICS) compileMark.set(metrics);
		return true;
	}

	void beginUnit (long targetBudget, boolean first) {
		this.targetBudget = targetBudget;
		firstUnit = first;
	}

	void shape (RenderSnapshot snapshot, int entry, int groupClipJob, int targetX, int targetY, SkeletonClipper clipper) {
		if (cut) return;
		groupClip(groupClipJob, targetX, targetY);
		polygonClip(clipper);
		binner.drawIndex = snapshot.entries[entry + RenderSnapshot.ENTRY_DRAW_ORDER];
		compile(snapshot, entry);
	}

	boolean coverage (RenderSnapshot snapshot, int entry, boolean luminance) {
		if (cut) return true;
		binner.drawIndex = -1;
		return compileCoverage(snapshot, entry, luminance);
	}

	int boundary () {
		if (cut) return 0;
		closeBatch();
		return product.boundary();
	}

	/** Settles the unit's deferred charges: an open polygon clip span packs its page at the current viewport.
	 * @return The target budget left, or -1 when a budget ends the plan before the unit, rolling back its content. */
	long endUnit () {
		if (!cut) closeSpan();
		if (cut) {
			abort();
			return -1;
		}
		return targetBudget;
	}

	boolean endPlan () {
		product.settleData(binner);
		if (RENDER_METRICS) metrics.droppedVectorContent = binner.droppedContent;
		return binner.droppedContent != compileDropped;
	}

	/** A style that drops for the rest of a data or mesh page holding other content compiles again on the next page, each kind at
	 * most once. */
	void compileStyle (ShapeAttachment shape, Style style, int styleIndex, float[] points, float[] block,
		@Null ShapeCaches shapeCaches, Space space, float r, float g, float b, float a) {
		Binner binner = this.binner;
		for (boolean dataRetried = false, meshRetried = false;;) {
			// Only a mesh page with other content can retry: the next one may fit the style.
			boolean meshRetry = !meshRetried && product.meshPage + 1 < maxMeshPages
				&& (binner.slabs + binner.featherSlabs > 0 || binner.verticesStart > 0);
			binner.pageFull = false;
			binner.meshFull = false;
			binner.meshRetry = meshRetry;
			super.compileStyle(shape, style, styleIndex, points, block, shapeCaches, space, r, g, b, a);
			boolean pageFull = binner.pageFull, meshFull = binner.meshFull;
			if (meshFull && !meshRetry) {
				meshFull = false;
				if (product.meshPage + 1 >= maxMeshPages) overBudget();
			}
			if (!(pageFull || meshFull) || (pageFull && dataRetried)) return;
			closeBatch();
			if (pageFull) {
				if (!beginDataPage()) return;
				dataRetried = true;
			}
			if (meshFull) {
				nextMeshPage();
				meshRetried = true;
			}
			binner.droppedContent--;
		}
	}

	void endCoverage () {
		closeBatch();
	}

	void paintTexture (Texture texture) {
		if (texture != paintTexture) {
			if (hasSlabs() && paintTextureSampled) closeBatch();
			paintTexture = texture;
		}
	}

	void beginStyle (boolean texturePaint, boolean gradient, boolean innerFeather) {
		ensureSpan();
		if (texturePaint) paintTextureSampled = true;
		if (gradient) styleFlags |= FLAG_GRADIENT;
		if (innerFeather) styleFlags |= FLAG_INNER_FEATHER;
		if (featherPending) openFeather();
	}

	boolean bufferFeather (ShapeAttachment shape, Style style, int styleIndex, float[] points, float[] block,
		@Null ShapeCaches shapeCaches, Space space, Space bone, boolean world, @Null Stroke stroke, float pad, Feather feather,
		float featherStrength, float r, float g, float b, float a) {
		float pixelSize = bone.pixelSize;
		if (featherJob || !bufferedFeathers || !(VECTOR_FEATHER_BUFFER > 0) || !(pixelSize > 0)) return false;
		float radius = featherStrength / pixelSize;
		if (!(radius > VECTOR_FEATHER_BUFFER)) return false;
		boolean inner = feather.inner;
		float scale = VECTOR_FEATHER_RESOLUTION / (radius * 2);
		if (projective) {
			scale = projectiveScale(world, bone, pad, inner ? null : feather, featherStrength, scale);
			if (scale == 0) return false;
		}
		if (!inner && gradient(style) == null && style.texture == null) {
			binner.compositeColor(r, g, b, a);
			int job = featherJob(shape, style, styleIndex, points, block, shapeCaches, space, scale, true);
			if (job != -1) {
				ensureSpan();
				compositeQuad(job);
			}
			return true;
		}
		if (inner && !visible(world, bone, pad, null, 0)) return true;
		int dropped = binner.droppedContent;
		int job = featherJob(shape, style, styleIndex, points, block, shapeCaches, space, scale, false);
		if (binner.droppedContent != dropped || (job == -1 && !inner)) return true; // Dropped is also a page retry.
		if (world) updateStrokeSpace(space);
		consume(job, shape, style, styleIndex, points, block, shapeCaches, bone, world, pad, feather, featherStrength, scale, r, g,
			b, a);
		return true;
	}

	void evict (int frameId) {
		super.evict(frameId);
		product.releaseArenas();
	}

	void clear () {
		super.clear();
		paintTexture = null;
		polygonAttachment = null;
	}

	void maxMeshBytes (int bytes) {
		int budgetSlabs = Math.max(1, bytes / SLAB_BYTES);
		maxMeshSlabs = Math.min(MAX_SLABS, budgetSlabs);
		maxMeshPages = Math.max(1, budgetSlabs / maxMeshSlabs);
		binner.maxBatchSlabs = maxMeshSlabs;
	}

	private boolean hasSlabs () {
		return binner.slabs > 0 || binner.featherSlabs > 0;
	}

	private void closeBatch () {
		if (emitBatch() != -1) beginBatch();
	}

	void beginBatch () {
		Binner binner = this.binner;
		binner.beginBatch();
		paintTextureSampled = false;
		featherPage = -1;
		uniformPolygon = -1;
		polygonPacked = false;
		polygonPerRun = false;
		styleFlags = 0;
		stage();
	}

	private void stage () {
		MeshPage page = product.ensureMeshPage();
		Binner binner = this.binner;
		binner.vertices = page.staging;
		binner.verticesStart = binner.verticesSize = page.stagedFloats;
		binner.maxBatchSlabs = maxMeshSlabs - page.stagedSlabs();
	}

	private boolean nextMeshPage () {
		SlabProduct product = this.product;
		if (product.meshPage + 1 >= maxMeshPages) return false;
		product.meshPage++;
		stage();
		return true;
	}

	private void abort () {
		abortedFrom = compileUses;
		abortedTo = cacheUses;
		binner.droppedContent = compileDropped;
		if (RENDER_METRICS) {
			Metrics metrics = this.metrics;
			int binned = metrics.binnedSegments;
			long bin = metrics.binNanos, sort = metrics.sortNanos, sweep = metrics.sweepNanos, cache = metrics.cacheNanos;
			metrics.set(compileMark);
			metrics.binnedSegments = binned;
			metrics.binNanos = bin;
			metrics.sortNanos = sort;
			metrics.sweepNanos = sweep;
			metrics.cacheNanos = cache;
		}
	}

	/** Ends the plan before the unit whose content didn't fit. The plan's first unit drops it instead: only its content was
	 * compiled before it. */
	private void overBudget () {
		if (!firstUnit) cut = true;
	}

	private boolean beginDataPage () {
		if (product.beginDataPage(binner)) return true;
		overBudget();
		return false;
	}

	void begin (Matrix4 combined, int viewportX, int viewportY, int viewportWidth, int viewportHeight, long targetBudget) {
		if (!productOpen) mark();
		product.beginPlan(binner);
		binner.beginPlan();
		stage();
		cut = false;
		firstUnit = true;
		this.targetBudget = targetBudget;
		paintTexture = null;
		paintTextureSampled = false;
		groupClipJob = -1;
		groupClipSource = -1;
		polygonAttachment = null;
		spanOpen = false;
		spanRecord = -1;
		uniformPolygon = -1;
		polygonPacked = false;
		polygonPerRun = false;
		styleFlags = 0;
		packedVersion = -1;
		featherPage = -1;
		featherPending = false;
		featherOpen = false;
		binner.bounded = false;
		view(combined, viewportX, viewportY, viewportWidth, viewportHeight);
	}

	void polygonClip (SkeletonClipper clipper) {
		Object attachment = clipper.getClipAttachment();
		if (attachment == null) {
			if (polygonAttachment == null) return;
			polygonChange();
			polygonAttachment = null;
			return;
		}
		if (attachment == polygonAttachment && clipper.getVersion() == polygonVersion) return;
		polygonChange();
		polygonAttachment = attachment;
		polygonVersion = clipper.getVersion();
		polygonInverse = clipper.getInverse();
		FloatArray polygon = clipper.getPolygon();
		polygonVerticesSize = polygon.size;
		polygonVertices = size(polygonVertices, polygon.size);
		System.arraycopy(polygon.items, 0, polygonVertices, 0, polygon.size);
		ShortArray triangles = clipper.triangulate();
		polygonTrianglesSize = triangles.size;
		polygonTriangles = size(polygonTriangles, triangles.size);
		System.arraycopy(triangles.items, 0, polygonTriangles, 0, triangles.size);
	}

	private void polygonChange () {
		if (hasSlabs() && groupClipJob != -1)
			closeBatch();
		else
			closeSpan();
	}

	private boolean spanMapped () {
		return polygonAttachment != null && !covering && !(spanOpen ? spanUniform : groupClipJob != -1);
	}

	/** Call after the last split point. */
	private void ensureSpan () {
		Binner binner = this.binner;
		if (polygonAttachment == null || covering) {
			binner.polygonRecord = -1;
			return;
		}
		boolean uniform = groupClipJob != -1;
		if (!spanOpen) {
			spanOpen = true;
			spanUniform = uniform;
			spanMark.set(binner);
		}
		if (spanUniform) {
			binner.polygonRecord = -1;
			return;
		}
		if (spanRecord == -1) {
			if (binner.dataSize + 4 > binner.maxDataFloats) throw new IllegalStateException(
				"Span record exceeds the data budget: " + binner.dataSize + " + 4 > " + binner.maxDataFloats);
			spanRecord = binner.dataSize >> 2;
			binner.data = grow(binner.data, binner.dataSize, 4);
			binner.dataSize += 4;
		}
		binner.polygonRecord = spanRecord;
	}

	private void closeSpan () {
		if (!spanOpen) return;
		spanOpen = false;
		Binner binner = this.binner;
		Mark mark = spanMark;
		int job = -1;
		if (binner.slabs > mark.slabs) {
			if (computeContentBounds(viewportX, viewportY, viewportWidth, viewportHeight, 0)) {
				job = packPolygon(false);
				if (job == -2) job = packPolygon(true);
			}
			if (job == -1) {
				mark.rollback(binner);
				binner.truncateRuns(mark.runs, mark.runKey);
			}
		}
		if (job == -1)
			mark.restoreBounds(binner);
		else {
			mark.unionBounds(binner);
			SlabProduct product = this.product;
			int bits = product.polygonAtlas.page << RUN_POLYGON_SHIFT;
			if (bits != binner.polygonPageBits) binner.repageRuns(mark.runs, mark.slabs, bits);
			polygonPacked = true;
			if (product.polygonAtlas.page > 0) polygonPerRun = true;
			if (spanUniform)
				uniformPolygon = job;
			else {
				int[] patches = product.polygonPatches = grow(product.polygonPatches, product.polygonPatchesSize, 3);
				patches[product.polygonPatchesSize] = spanRecord;
				patches[product.polygonPatchesSize + 1] = job;
				patches[product.polygonPatchesSize + 2] = product.dataPage;
				product.polygonPatchesSize += 3;
			}
		}
		spanRecord = -1;
		binner.polygonRecord = -1;
		binner.bounded = featherOpen;
	}

	/** Returns the job offset, -1 if dropped, or -2 to retry on a new page. */
	private int packPolygon (boolean next) {
		int[] bounds = contentBounds;
		int bx = bounds[0], by = bounds[1], bw = bounds[2] - bx, bh = bounds[3] - by;
		int rw = bw + BORDER * 2, rh = bh + BORDER * 2;
		int stretch = MathUtils.nextPowerOfTwo(Math.max(rw, rh));
		int max = Math.min(maxTextureSize, Math.max(maxPolygonSize, stretch));
		SlabProduct product = this.product;
		Atlas atlas = product.polygonAtlas;
		if (rw > max || rh > max) return dropPolygon();
		long charge = atlas.page + (next ? 1 : 0) == POLYGON_PAGES ? -1
			: atlas.pack(rw, rh, max, r8Target ? 1 : 4, next, targetBudget);
		if (charge == -2) return -2;
		if (charge == -1) {
			overBudget();
			return dropPolygon();
		}
		targetBudget -= charge;
		int x = atlas.x, y = atlas.y;

		int job = product.polygonJobsSize;
		float[] items = product.polygonJobs = grow(product.polygonJobs, job, POLYGON_JOB_SIZE);
		items[job + POLYGON_JOB_REGION] = x;
		items[job + POLYGON_JOB_REGION + 1] = y;
		items[job + POLYGON_JOB_REGION + 2] = rw;
		items[job + POLYGON_JOB_REGION + 3] = rh;
		items[job + POLYGON_JOB_WINDOW] = bx;
		items[job + POLYGON_JOB_WINDOW + 1] = by;
		items[job + POLYGON_JOB_INVERSE] = polygonInverse ? 1 : 0;
		int batch;
		if (polygonVersion == packedVersion)
			batch = product.polygonBatchesSize - POLYGON_BATCH_SIZE;
		else {
			batch = polygonBatch(polygonVerticesSize);
			int[] batches = product.polygonBatches;
			int vertices = product.polygonVerticesSize, triangles = product.polygonTrianglesSize;
			int base = vertices - batches[batch + POLYGON_BATCH_VERTICES] >> 1;
			product.polygonVertices = grow(product.polygonVertices, vertices, polygonVerticesSize);
			System.arraycopy(polygonVertices, 0, product.polygonVertices, vertices, polygonVerticesSize);
			product.polygonVerticesSize = vertices + polygonVerticesSize;
			short[] indices = product.polygonTriangles = grow(product.polygonTriangles, triangles, polygonTrianglesSize);
			short[] source = polygonTriangles;
			for (int i = 0; i < polygonTrianglesSize; i++)
				indices[triangles + i] = (short)(source[i] + base);
			product.polygonTrianglesSize = triangles + polygonTrianglesSize;
			batches[batch + POLYGON_BATCH_VERTICES + 1] += polygonVerticesSize;
			batches[batch + POLYGON_BATCH_TRIANGLES + 1] += polygonTrianglesSize;
			packedVersion = polygonVersion;
			packedTriangles = triangles - batches[batch + POLYGON_BATCH_TRIANGLES];
		}
		items[job + POLYGON_JOB_TRIANGLES] = packedTriangles;
		items[job + POLYGON_JOB_TRIANGLES + 1] = polygonTrianglesSize;
		product.polygonBatches[batch + POLYGON_BATCH_JOBS_END] = job + POLYGON_JOB_SIZE;
		if (groupClipJob == -1)
			items[job + POLYGON_JOB_GROUP_CLIP] = 0;
		else {
			items[job + POLYGON_JOB_GROUP_CLIP] = 1 + groupClipSource;
			items[job + POLYGON_JOB_GROUP_CLIP_TARGET] = groupClipTargetX;
			items[job + POLYGON_JOB_GROUP_CLIP_TARGET + 1] = groupClipTargetY;
		}
		items[job + POLYGON_JOB_PAGE] = atlas.page;
		items[job + POLYGON_JOB_VIEWPORT] = viewportX;
		items[job + POLYGON_JOB_VIEWPORT + 1] = viewportY;
		items[job + POLYGON_JOB_VIEWPORT + 2] = viewportWidth;
		items[job + POLYGON_JOB_VIEWPORT + 3] = viewportHeight;
		product.polygonJobsSize = job + POLYGON_JOB_SIZE;
		return job;
	}

	private int polygonBatch (int floats) {
		SlabProduct product = this.product;
		int batch = product.polygonBatchesSize - POLYGON_BATCH_SIZE;
		int[] batches = product.polygonBatches;
		if (batch >= product.polygonBatchStart && batches[batch + POLYGON_BATCH_VERTICES + 1] + floats >> 1 <= 65536) return batch;
		batch = product.polygonBatchesSize;
		batches = product.polygonBatches = grow(batches, batch, POLYGON_BATCH_SIZE);
		product.polygonBatchesSize = batch + POLYGON_BATCH_SIZE;
		int vertices = product.polygonVerticesSize, triangles = product.polygonTrianglesSize;
		batches[batch + POLYGON_BATCH_VERTICES] = vertices;
		batches[batch + POLYGON_BATCH_VERTICES + 1] = 8;
		batches[batch + POLYGON_BATCH_TRIANGLES] = triangles;
		batches[batch + POLYGON_BATCH_TRIANGLES + 1] = 6;
		product.polygonVertices = grow(product.polygonVertices, vertices, 8);
		System.arraycopy(POLYGON_QUAD, 0, product.polygonVertices, vertices, 8);
		product.polygonVerticesSize = vertices + 8;
		product.polygonTriangles = grow(product.polygonTriangles, triangles, 6);
		System.arraycopy(RegionAttachment.QUAD_TRIANGLES, 0, product.polygonTriangles, triangles, 6);
		product.polygonTrianglesSize = triangles + 6;
		return batch;
	}

	private int dropPolygon () {
		binner.droppedContent++;
		if (RENDER_METRICS) metrics.droppedPolygonClips++;
		return -1;
	}

	void groupClip (int job, int tx, int ty) {
		if (job == groupClipJob && (job == -1 || (tx == groupClipTargetX && ty == groupClipTargetY))) return;
		if (hasSlabs()) closeBatch();
		groupClipJob = job;
		groupClipSource = job == -1 ? -1 : product.groupClip(job);
		groupClipTargetX = tx;
		groupClipTargetY = ty;
	}

	/** A job's scale for the blur's narrowest screen extent in the near part of its reach.
	 * @param scale The center's, the least returned.
	 * @return 0 to draw exact: the reach meets the camera plane or is culled. */
	private float projectiveScale (boolean world, Space bone, float pad, @Null Feather outer, float featherStrength,
		float scale) {
		float wmin = shapeWmin - featherStrength * (Math.abs(shapeGx) + Math.abs(shapeGy));
		if (wmin <= 0) return 0;
		if (!visible(world, bone, pad, outer, featherStrength)) return 0;
		float[] m = combined.val, bounds = visibleBounds;
		float m30 = m[Matrix4.M30], m31 = m[Matrix4.M31], m33 = m[Matrix4.M33];
		float m00 = m[Matrix4.M00], m01 = m[Matrix4.M01], m03 = m[Matrix4.M03];
		float m10 = m[Matrix4.M10], m11 = m[Matrix4.M11], m13 = m[Matrix4.M13];
		float a = bone.a, b = bone.b, c = bone.c, d = bone.d, sx = viewportWidth * 0.5f, sy = viewportHeight * 0.5f;
		// Corners past the resolved W slide onto it, toward the nearest corner.
		float gx = m30 * a + m31 * c, gy = m30 * b + m31 * d, w0 = m30 * bone.worldX + m31 * bone.worldY + m33;
		float nearX = gx >= 0 ? bounds[0] : bounds[2], nearY = gy >= 0 ? bounds[1] : bounds[3];
		float near = gx * nearX + gy * nearY + w0;
		float far = gx * (gx >= 0 ? bounds[2] : bounds[0]) + gy * (gy >= 0 ? bounds[3] : bounds[1]) + w0;
		float front = Math.max(near, wmin), wf = front + (far - front) * FEATHER_STEEP_REACH;
		float min = Float.MAX_VALUE;
		for (int i = 0; i < 4; i++) {
			float x = bounds[(i & 1) << 1], y = bounds[(i & 2) + 1];
			float w = gx * x + gy * y + w0;
			if (w > wf) {
				float t = (wf - near) / (w - near);
				x = nearX + (x - nearX) * t;
				y = nearY + (y - nearY) * t;
			}
			float wx = a * x + b * y + bone.worldX, wy = c * x + d * y + bone.worldY;
			w = m30 * wx + m31 * wy + m33;
			if (!(w > 0)) continue; // Ports: NaN test, needs a bit test with fast math.
			float px = m00 * wx + m01 * wy + m03, py = m10 * wx + m11 * wy + m13, iw2 = 1 / (w * w);
			float ja = sx * (m00 * w - px * m30) * iw2, jb = sx * (m01 * w - px * m31) * iw2;
			float jc = sy * (m10 * w - py * m30) * iw2, jd = sy * (m11 * w - py * m31) * iw2;
			min = Math.min(min, Space.minScale(ja * a + jb * c, ja * b + jb * d, jc * a + jd * c, jc * b + jd * d));
		}
		return Math.max(scale, Math.min(FEATHER_STEEP_SCALE, VECTOR_FEATHER_RESOLUTION / (featherStrength * 2 * min)));
	}

	boolean reserveHit (BinCacheEntry cache, int recordFloats, boolean span, float r, float g, float b, float a) {
		Binner binner = this.binner;
		int slabs = cache.capture.quadsSize >> 3;
		int floats = replayFloats(cache, recordFloats, span, r, g, b, a);
		if (slabs > MAX_SLABS || floats > binner.maxDataFloats) {
			cache.failed = true;
			cache.failedFloats = slabs > MAX_SLABS ? Integer.MAX_VALUE : binner.maxDataFloats;
			return false;
		}
		if (binner.featherSlabs + binner.slabs + slabs > binner.maxBatchSlabs || binner.dataSize + floats > binner.maxDataFloats) {
			closeBatch(); // Closes any span, the record is pending again.
			if (slabs > binner.maxBatchSlabs && !nextMeshPage()) {
				overBudget();
				return false;
			}
			floats = replayFloats(cache, recordFloats, span, r, g, b, a);
			if (floats > binner.maxDataFloats) {
				cache.failed = true;
				cache.failedFloats = binner.maxDataFloats;
				return false;
			}
		}
		if (binner.dataSize + floats > binner.maxDataFloats) {
			if (!beginDataPage()) return false;
			if (replayFloats(cache, recordFloats, span, r, g, b, a) > binner.maxDataFloats) {
				cache.failed = true;
				cache.failedFloats = binner.maxDataFloats;
				return false;
			}
		}
		return true;
	}

	/** Returns the data floats a hit writes, with the span record {@link #ensureSpan()} would add. */
	private int replayFloats (BinCacheEntry cache, int recordFloats, boolean span, float r, float g, float b, float a) {
		boolean mapped = span && spanMapped(); // A feather bracket's content isn't mapped.
		return recordFloats + (mapped && spanRecord == -1 ? 4 : 0)
			+ binner.pasteFloats(cache, recordFloats != 0 || (mapped && !featherPending), r, g, b, a);
	}

	boolean reserve () {
		Binner binner = this.binner;
		if (binner.featherSlabs + binner.slabs > binner.maxBatchSlabs - 2048) {
			closeBatch();
			if (binner.maxBatchSlabs < maxMeshSlabs >> 1) nextMeshPage();
		}
		int budget = binner.maxDataFloats, margin = budget >> 4;
		if (binner.dataSize > budget - margin) {
			closeBatch();
			if (!beginDataPage()) return false;
		}
		return true;
	}

	int emitBatch () {
		closeSpan();
		Binner binner = this.binner;
		SlabProduct product = this.product;
		boolean feathers = product.featherStaged < product.featherJobsSize;
		if (binner.slabs == 0 && !feathers) return -1;
		int mainSlabs = binner.slabs;
		int featherFloats = product.featherVerticesSize, end = binner.verticesSize;
		MeshPage page = product.ensureMeshPage();
		int firstSlab = page.stagedSlabs();
		if ((end + featherFloats) / (MESH_VERTEX_SIZE * 4) > maxMeshSlabs) {
			throw new IllegalStateException(
				"Mesh page overflow: " + firstSlab + " + " + (end + featherFloats - page.stagedFloats) / (MESH_VERTEX_SIZE * 4));
		}
		float[] staging = page.staging = grow(binner.vertices, end, featherFloats);
		if (featherFloats > 0) {
			System.arraycopy(product.featherVertices, 0, staging, end, featherFloats);
			product.featherVerticesSize = 0;
		}
		page.stagedFloats = end + featherFloats;
		float[] jobs = product.featherJobs;
		for (int job = product.featherStaged, n = product.featherJobsSize; job < n; job += FEATHER_JOB_SIZE)
			jobs[job + FEATHER_JOB_SLAB] = firstSlab + mainSlabs + (int)jobs[job + FEATHER_JOB_SLAB];
		product.featherStaged = product.featherJobsSize;
		int runStart = product.blendRunsSize;
		int[] runs = product.blendRuns;
		if (runs.length < runStart + binner.blendRunsSize) product.blendRuns = runs = grow(runs, runStart, binner.blendRunsSize);
		System.arraycopy(binner.blendRuns, 0, runs, runStart, binner.blendRunsSize);
		product.blendRunsSize = runStart + binner.blendRunsSize;

		int batch = product.batch();
		int[] c = product.batches;
		c[batch + BATCH_MESH_PAGE] = product.meshPage;
		c[batch + BATCH_SLAB] = firstSlab;
		c[batch + BATCH_SLABS] = mainSlabs;
		c[batch + BATCH_DATA_PAGE] = product.dataPage;
		c[batch + BATCH_BLEND_RUN] = runStart;
		c[batch + BATCH_BLEND_RUNS] = binner.blendRunsSize;
		c[batch + BATCH_PAINT_TEXTURE] = paintTextureSampled ? product.paintTexture(paintTexture) : -1;
		c[batch + BATCH_FEATHER_PAGE] = featherPage;
		c[batch + BATCH_POLYGON_PAGE] = 0;
		c[batch + BATCH_POLYGON_JOB] = uniformPolygon;
		c[batch + BATCH_POLYGON_X] = 0;
		c[batch + BATCH_POLYGON_Y] = 0;
		c[batch + BATCH_GROUP_CLIP] = covering ? -1 : groupClipSource;
		c[batch + BATCH_GROUP_CLIP_TARGET_X] = groupClipTargetX;
		c[batch + BATCH_GROUP_CLIP_TARGET_Y] = groupClipTargetY;
		int flags = styleFlags;
		if (covering) flags |= FLAG_COVERAGE;
		if (pmaTextures) flags |= FLAG_PMA_TEXTURES;
		if (polygonPacked) {
			flags |= FLAG_POLYGON;
			if (uniformPolygon != -1)
				flags |= FLAG_POLYGON_UNIFORM;
			else if (polygonPerRun) //
				flags |= FLAG_POLYGON_PER_RUN;
		}
		c[batch + BATCH_FLAGS] = flags;
		return batch;
	}

	private boolean computeContentBounds (int vx, int vy, int vw, int vh, int margin) {
		Binner binner = this.binner;
		float minX = 1e9f, minY = 1e9f, maxX = -1e9f, maxY = -1e9f;
		float[] m = combined.val;
		float m30 = m[Matrix4.M30], m31 = m[Matrix4.M31], m33 = m[Matrix4.M33];
		float m00 = m[Matrix4.M00], m01 = m[Matrix4.M01], m03 = m[Matrix4.M03];
		float m10 = m[Matrix4.M10], m11 = m[Matrix4.M11], m13 = m[Matrix4.M13];
		float bMinX = binner.boundsMinX, bMaxX = binner.boundsMaxX, bMinY = binner.boundsMinY, bMaxY = binner.boundsMaxY;
		int behind = 0;
		for (int i = 0; i < 4; i++) {
			float x = (i & 1) == 0 ? bMinX : bMaxX;
			float y = (i & 2) == 0 ? bMinY : bMaxY;
			float w = m30 * x + m31 * y + m33;
			if (projective && w <= 0) {
				behind++;
				continue;
			}
			float invw = 1 / w;
			float fx = vx + ((m00 * x + m01 * y + m03) * invw + 1) * 0.5f * vw;
			float fy = vy + ((m10 * x + m11 * y + m13) * invw + 1) * 0.5f * vh;
			minX = Math.min(minX, fx);
			maxX = Math.max(maxX, fx);
			minY = Math.min(minY, fy);
			maxY = Math.max(maxY, fy);
		}
		if (behind == 4) return false;
		// Clamp before the int casts, which overflow near the horizon or at extreme zoom.
		float loX = vx - margin - 3, hiX = vx + vw + margin + 3, loY = vy - margin - 3, hiY = vy + vh + margin + 3;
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
		int[] bounds = contentBounds;
		bounds[0] = Math.max((int)minX - 2, Math.max(vx, 0) - margin);
		bounds[1] = Math.max((int)minY - 2, Math.max(vy, 0) - margin);
		bounds[2] = Math.min((int)maxX + 3, vx + vw + margin);
		bounds[3] = Math.min((int)maxY + 3, vy + vh + margin);
		return bounds[2] > bounds[0] && bounds[3] > bounds[1];
	}

	/** Returns the job offset, or -1 when culled, offscreen or dropped. */
	private int featherJob (ShapeAttachment shape, Style style, int styleIndex, float[] points, float[] block,
		@Null ShapeCaches shapeCaches, Space space, float scale, boolean includeBounds) {
		Binner binner = this.binner;
		int blendMode = coverageBegin();
		float ppu = binner.pixelsPerUnit;
		binner.pixelsPerUnit = ppu * scale;
		binner.dropScale = scale;
		Space reduced = featherSpace.set(space.a, space.b, space.c, space.d, space.worldX, space.worldY, binner.pixelsPerUnit,
			binner.padScale);
		featherJob = true;
		featherPending = true;
		super.compileStyle(shape, style, styleIndex, points, block, shapeCaches, reduced, 1, 1, 1, 1);
		featherJob = false;
		featherPending = false; // compileStyle can return before opening.
		binner.pixelsPerUnit = ppu;
		binner.dropScale = 1;
		coverageEnd(blendMode);
		return featherOpen ? closeFeather(scale, includeBounds) : -1;
	}

	/** Draws the style with paints over a buffered feather's job: an inner feather's fill or stroke, or an outer feather's
	 * rectangle over its reach. Inner feather without a job (-1) draws the plain fill or stroke. */
	private void consume (int job, ShapeAttachment shape, Style style, int styleIndex, float[] points, float[] block,
		@Null ShapeCaches shapeCaches, Space bone, boolean world, float pad, Feather feather, float featherStrength, float scale,
		float r, float g, float b, float a) {
		Binner binner = this.binner;
		boolean outer = !feather.inner;
		if (outer && !visible(world, bone, pad, feather, featherStrength)) return;
		Stroke stroke = style instanceof Stroke s ? s : null;
		float width = 0, miterLimit = 0;
		if (stroke != null) {
			width = block[stroke.blockIndex + Stroke.WIDTH];
			miterLimit = block[stroke.blockIndex + Stroke.MITER_LIMIT];
			if (miterLimit < 1) miterLimit = 1;
		}
		Paint gradient = gradient(style), texture = style.texture;
		TextureRegion region = null;
		if (texture != null) {
			region = region(style, texture, block);
			paintTexture(region.getTexture());
		}
		int jobPage = -1;
		if (job != -1) {
			jobPage = (int)product.featherJobs[job + FEATHER_JOB_PAGE];
			if (featherPage != -1 && featherPage != jobPage) closeBatch();
		}
		BinCacheEntry cache = null;
		int cached;
		if (outer) // Uncached, uncounted: a rectangle.
			cached = reserve() ? CACHE_BIN : CACHE_DROP;
		else {
			if (shapeCaches != null) {
				long key = styleKey(shape, style, stroke, block, null, 0, width, miterLimit);
				int extras = world ? worldExtras() : rigid ? rigidExtras() : 0;
				cache = select(shapeCaches.style(styleIndex), sharedCaptures(shapeCaches, false, styleIndex), key, bone, extras, -1);
			}
			int recordFloats = SlabPainter.recordFloats(gradient) + SlabPainter.recordFloats(texture) + (job == -1 ? 0 : 12);
			cached = prepareCache(shapeCaches != null, cache, recordFloats, true, r, g, b, a);
		}
		if (cached == CACHE_DROP) {
			binner.droppedContent++;
			return;
		}
		beginStyle(texture != null, gradient != null, false);
		float[] anchors = this.anchors;
		this.anchors = shiftPaints(style, gradient, texture, anchors, feather.anchor);
		int paintRecord = paints(style, gradient, texture, region, world, block);
		this.anchors = anchors;
		int pageRecord = -1;
		if (job != -1) {
			featherPage = jobPage;
			pageRecord = ((SlabPainter)painter).featherPage(paintRecord, feather.inner);
			if (paintRecord == -1) paintRecord = pageRecord;
		}
		if (cached == CACHE_HIT)
			binner.emitCached(cache, bone, r, g, b, a, paintRecord, -1, 0, 0);
		else {
			if (cached == CACHE_CAPTURE) binner.beginCapture(cache, cacheTolerance, cacheToleranceCount, -1);
			binner.begin(bone, r, g, b, a, paintRecord, -1);
			if (outer) { // The reach, grown by the bilinear spread.
				float[] bounds = visibleBounds;
				float margin = featherMargin(scale) / AA_PAD, mx = bone.aaPadX * margin, my = bone.aaPadY * margin;
				float x0 = bounds[0] - mx, y0 = bounds[1] - my, x1 = bounds[2] + mx, y1 = bounds[3] + my;
				binner.moveTo(x0, y0);
				binner.lineTo(x1, y0);
				binner.lineTo(x1, y1);
				binner.lineTo(x0, y1);
				binner.close();
				binner.end();
			} else {
				if (rigidPending) fillRigid(shape, style.contours, points);
				if (stroke == null)
					fill(shape, style.contours, points);
				else
					stroke(shape, stroke, style.contours, points, block, bone, world, width, miterLimit);
			}
		}
		// Not culled or dropped, which reclaims the records.
		if (pageRecord != -1 && binner.dataSize > pageRecord * 4) featherPatch(pageRecord, job, bone);
	}

	/** Returns the anchors with the paints' moved by the feather's offset, or the anchors when it has none. */
	private float[] shiftPaints (Style style, @Null Paint gradient, @Null Paint texture, float[] anchors, int feather) {
		float x = anchors[feather + 2] - anchors[feather], y = anchors[feather + 3] - anchors[feather + 1];
		if ((x == 0 && y == 0) || (gradient == null && texture == null)) return anchors;
		float[] shifted = paintAnchors = size(paintAnchors, anchors.length);
		for (int i = 0; i < 2; i++) {
			Paint paint = i == 0 ? gradient : texture;
			if (paint == null) continue;
			for (int p = paint.anchor, end = p + Painter.anchorLength(paint.type); p < end; p += 2) {
				shifted[p] = anchors[p] + x;
				shifted[p + 1] = anchors[p + 1] + y;
			}
		}
		return shifted;
	}

	private void featherPatch (int texel, int job, Space space) {
		SlabProduct product = this.product;
		int p = product.featherPatchesSize;
		float[] patches = product.featherPatches = grow(product.featherPatches, p, FEATHER_PATCH_SIZE);
		patches[p] = texel;
		patches[p + 1] = job;
		patches[p + 2] = space.a;
		patches[p + 3] = space.b;
		patches[p + 4] = space.c;
		patches[p + 5] = space.d;
		patches[p + 6] = space.worldX;
		patches[p + 7] = space.worldY;
		patches[p + 8] = binner.rotated ? 1 : 0;
		patches[p + 9] = viewportX;
		patches[p + 10] = viewportY;
		patches[p + 11] = viewportWidth;
		patches[p + 12] = viewportHeight;
		patches[p + 13] = product.dataPage;
		product.featherPatchesSize = p + FEATHER_PATCH_SIZE;
	}

	private void compositeQuad (int job) {
		float[] jobs = product.featherJobs;
		float bx0 = jobs[job + FEATHER_JOB_BOUNDS], by0 = jobs[job + FEATHER_JOB_BOUNDS + 1];
		float bx1 = jobs[job + FEATHER_JOB_BOUNDS + 2], by1 = jobs[job + FEATHER_JOB_BOUNDS + 3];
		float x0 = (bx0 - viewportX) * 2 / viewportWidth - 1;
		float y0 = (by0 - viewportY) * 2 / viewportHeight - 1;
		float x1 = (bx1 - viewportX) * 2 / viewportWidth - 1;
		float y1 = (by1 - viewportY) * 2 / viewportHeight - 1;
		float[] m = inverse, corners = this.corners;
		int n;
		if (projective) {
			n = planeClipHorizon(m, x0, y0, x1, y1, viewportWidth, viewportHeight, corners);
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
		int jobPage = (int)jobs[job + FEATHER_JOB_PAGE];
		if (featherPage != -1 && featherPage != jobPage) {
			closeBatch();
			if (spanMapped() && binner.dataSize + 4 > binner.maxDataFloats && !beginDataPage()) {
				binner.droppedContent++;
				return;
			}
			ensureSpan();
		}
		int pieces = n >= 10 ? 2 : 1;
		if (!binner.compositeFits(pieces)) {
			if (!reserve()) {
				binner.droppedContent++;
				return;
			}
			ensureSpan();
			if (!binner.compositeFits(pieces)) {
				if (product.meshPage + 1 >= maxMeshPages) overBudget();
				binner.droppedContent++;
				return;
			}
		}
		planeUnproject(m, corners, n);
		compositePiece(job, corners[0], corners[1], corners[2], corners[3], corners[4], corners[5], //
			n >= 8 ? corners[6] : corners[4], n >= 8 ? corners[7] : corners[5]);
		if (n >= 10) //
			compositePiece(job, corners[0], corners[1], corners[6], corners[7], corners[8], corners[9], corners[8], corners[9]);
		if (RENDER_METRICS) {
			float w = Math.min(bx1, viewportX + viewportWidth) - Math.max(bx0, viewportX);
			float h = Math.min(by1, viewportY + viewportHeight) - Math.max(by0, viewportY);
			if (w > 0 && h > 0) metrics.vectorPixels += w * h;
		}
	}

	/** World corners are clockwise on screen. */
	private void compositePiece (int job, float wx0, float wy0, float wx1, float wy1, float wx2, float wy2, float wx3, float wy3) {
		if (flipped) {
			float t = wx1;
			wx1 = wx3;
			wx3 = t;
			t = wy1;
			wy1 = wy3;
			wy3 = t;
		}
		int record = binner.composite(wx0, wy0, wx1, wy1, wx2, wy2, wx3, wy3);
		SlabProduct product = this.product;
		int[] composites = product.featherComposites = grow(product.featherComposites, product.featherCompositesSize, 3);
		composites[product.featherCompositesSize] = record;
		composites[product.featherCompositesSize + 1] = job;
		composites[product.featherCompositesSize + 2] = product.dataPage;
		product.featherCompositesSize += 3;
		featherPage = (int)product.featherJobs[job + FEATHER_JOB_PAGE];
	}

	private void openFeather () {
		featherPending = false;
		featherOpen = true;
		binner.polygonRecord = -1;
		featherMark.set(binner);
	}

	private int closeFeather (float scale, boolean includeBounds) {
		featherOpen = false;
		Binner binner = this.binner;
		Mark mark = featherMark;
		int count = binner.slabs - mark.slabs, job = -1;
		if (count > 0) {
			if (computeContentBounds(viewportX, viewportY, viewportWidth, viewportHeight, featherMargin(scale))) {
				job = packFeather(scale, count, false);
				if (job == -2) job = packFeather(scale, count, true);
			}
		}
		if (job == -1)
			mark.rollback(binner);
		else { // The job's slabs move to the batch's feather vertices.
			SlabProduct product = this.product;
			int moved = binner.verticesSize - mark.vertices;
			float[] feathers = product.featherVertices = grow(product.featherVertices, product.featherVerticesSize, moved);
			System.arraycopy(binner.vertices, mark.vertices, feathers, product.featherVerticesSize, moved);
			product.featherVerticesSize += moved;
			binner.verticesSize = mark.vertices;
			binner.slabs = mark.slabs;
			binner.featherSlabs = product.featherVerticesSize / (MESH_VERTEX_SIZE * 4);
		}
		binner.truncateRuns(mark.runs, mark.runKey);
		if (includeBounds && job != -1) // For a composite over the job's window.
			mark.unionBounds(binner);
		else
			mark.restoreBounds(binner);
		binner.bounded = spanOpen;
		return job;
	}

	/** Returns the job offset, -1 if dropped, or -2 to retry on a new page. */
	private int packFeather (float scale, int count, boolean next) {
		int[] bounds = contentBounds;
		int bx = bounds[0], by = bounds[1], bx2 = bounds[2], by2 = bounds[3];
		int needW = (int)Math.ceil((bx2 - bx) * scale) + 2, needH = (int)Math.ceil((by2 - by) * scale) + 2;
		int rw = needW + GUTTER * 2, rh = needH + GUTTER * 2, max = Math.min(maxTextureSize, maxFeatherSize);
		if (rw > max || rh > max) return dropFeather();
		SlabProduct product = this.product;
		Atlas atlas = product.featherAtlas;
		long charge = atlas.pack(rw, rh, max, r8Target ? 1 : 4, next, targetBudget);
		if (charge == -2) return -2;
		if (charge == -1) {
			overBudget();
			return dropFeather();
		}
		targetBudget -= charge;
		int rx = atlas.x, ry = atlas.y;

		int margin = featherMargin(scale);
		int ivx = viewportX - margin, ivy = viewportY - margin;
		int ivw = viewportWidth + margin * 2, ivh = viewportHeight + margin * 2;
		// Ports: keep floor(x + 0.5), round() breaks ties differently per language.
		int bvx = rx + GUTTER + (int)Math.floor((ivx - bx) * scale + 0.5);
		int bvy = ry + GUTTER + (int)Math.floor((ivy - by) * scale + 0.5);
		int bvw = (int)Math.floor(ivw * scale + 0.5), bvh = (int)Math.floor(ivh * scale + 0.5);
		float fscaleX = bvw / (float)ivw, fscaleY = bvh / (float)ivh;

		int job = product.featherJobsSize;
		float[] items = product.featherJobs = grow(product.featherJobs, job, FEATHER_JOB_SIZE);
		items[job + FEATHER_JOB_SLAB] = product.featherVerticesSize / (MESH_VERTEX_SIZE * 4);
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
		items[job + FEATHER_JOB_PROJECTION_X] = viewportWidth / (float)ivw;
		items[job + FEATHER_JOB_PROJECTION_Y] = viewportHeight / (float)ivh;
		items[job + FEATHER_JOB_PAGE] = product.featherAtlas.page;
		items[job + FEATHER_JOB_MESH_PAGE] = product.meshPage;
		items[job + FEATHER_JOB_DATA_PAGE] = product.dataPage;
		product.featherJobsSize = job + FEATHER_JOB_SIZE;
		return job;
	}

	private int dropFeather () {
		binner.droppedContent++;
		if (RENDER_METRICS) metrics.droppedFeathers++;
		return -1;
	}

	private int coverageBegin () {
		Binner binner = this.binner;
		int blendMode = binner.blendMode;
		binner.blendMode = BLEND_NORMAL;
		coverageDark = binner.suspendDark();
		return blendMode;
	}

	private void coverageEnd (int blendMode) {
		binner.blendMode = blendMode;
		binner.restoreDark(coverageDark);
	}

	/** Writes record and uniform polygon page mappings once {@link Atlas#textureSizes} match the produced textures. Must precede
	 * upload, may be called again. */
	void resolvePages () {
		SlabProduct product = this.product;
		float[] p = product.featherPatches;
		for (int i = 0, n = product.featherPatchesSize; i < n; i += FEATHER_PATCH_SIZE) {
			featherMapping((int)p[i], (int)p[i + 1], p[i + 2], p[i + 3], p[i + 4], p[i + 5], p[i + 6], p[i + 7], p[i + 8] != 0,
				p[i + 9], p[i + 10], p[i + 11], p[i + 12], (int)p[i + 13]);
		}
		int[] featherSizes = product.featherAtlas.textureSizes.items;
		float[] featherJobs = product.featherJobs;
		int[] composites = product.featherComposites;
		for (int i = 0, n = product.featherCompositesSize; i < n; i += 3) {
			int texel = composites[i] * 4, job = composites[i + 1], page = (int)featherJobs[job + FEATHER_JOB_PAGE] << 1;
			float[] data = product.dataArena(composites[i + 2]);
			float invw = 1f / featherSizes[page], invh = 1f / featherSizes[page + 1];
			data[texel] = featherJobs[job + FEATHER_JOB_SCALE_X] * invw;
			data[texel + 1] = featherJobs[job + FEATHER_JOB_SCALE_Y] * invh;
			data[texel + 2] = featherJobs[job + FEATHER_JOB_OFFSET_X] * invw;
			data[texel + 3] = featherJobs[job + FEATHER_JOB_OFFSET_Y] * invh;
		}

		int[] polygonSizes = product.polygonAtlas.textureSizes.items;
		float[] polygonJobs = product.polygonJobs;
		int[] patches = product.polygonPatches;
		for (int i = 0, n = product.polygonPatchesSize; i < n; i += 3) {
			int texel = patches[i] << 2, job = patches[i + 1], page = (int)polygonJobs[job + POLYGON_JOB_PAGE] << 1;
			float[] data = product.dataArena(patches[i + 2]);
			float scaleX = 1f / polygonSizes[page], scaleY = 1f / polygonSizes[page + 1];
			data[texel] = scaleX;
			data[texel + 1] = scaleY;
			data[texel + 2] = (polygonJobs[job + POLYGON_JOB_REGION] + BORDER - polygonJobs[job + POLYGON_JOB_WINDOW]) * scaleX;
			data[texel + 3] = (polygonJobs[job + POLYGON_JOB_REGION + 1] + BORDER - polygonJobs[job + POLYGON_JOB_WINDOW + 1])
				* scaleY;
		}
		if (product.polygonJobsSize == 0) return;
		int[] c = product.batches;
		for (int batch = 0, n = product.batchesSize; batch < n; batch += BATCH_SIZE) {
			if ((c[batch + BATCH_FLAGS] & FLAG_POLYGON_UNIFORM) == 0) continue;
			int job = c[batch + BATCH_POLYGON_JOB], page = (int)polygonJobs[job + POLYGON_JOB_PAGE];
			c[batch + BATCH_POLYGON_PAGE] = page;
			c[batch + BATCH_POLYGON_X] = (int)(polygonJobs[job + POLYGON_JOB_WINDOW] - polygonJobs[job + POLYGON_JOB_REGION])
				- BORDER;
			c[batch + BATCH_POLYGON_Y] = (int)(polygonJobs[job + POLYGON_JOB_WINDOW + 1] - polygonJobs[job + POLYGON_JOB_REGION + 1])
				- BORDER;
		}
	}

	private void featherMapping (int texel, int job, float a, float b, float c, float d, float worldX, float worldY,
		boolean rotated, float viewportX, float viewportY, float viewportWidth, float viewportHeight, int dataPage) {
		float[] m = combined.val, jobs = product.featherJobs;
		float sx = jobs[job + FEATHER_JOB_SCALE_X], sy = jobs[job + FEATHER_JOB_SCALE_Y];
		float offsetX = jobs[job + FEATHER_JOB_OFFSET_X], offsetY = jobs[job + FEATHER_JOB_OFFSET_Y];
		float ox = jobs[job + FEATHER_JOB_BOUNDS] * sx + offsetX, oy = jobs[job + FEATHER_JOB_BOUNDS + 1] * sy + offsetY;
		float sw = (jobs[job + FEATHER_JOB_BOUNDS + 2] - jobs[job + FEATHER_JOB_BOUNDS]) * sx;
		float sh = (jobs[job + FEATHER_JOB_BOUNDS + 3] - jobs[job + FEATHER_JOB_BOUNDS + 1]) * sy;
		float wwr = m[Matrix4.M33];
		float type, uA, uB, vA, vB, uC, vC;
		if (projective) {
			type = SlabPainter.RECORD_FEATHER_WINDOW;
			uA = sx / sw;
			uB = 0;
			vA = 0;
			vB = sy / sh;
			uC = (offsetX - ox) / sw;
			vC = (offsetY - oy) / sh;
		} else {
			type = SlabPainter.RECORD_FEATHER;
			float kx0 = 0.5f * viewportWidth * (m[Matrix4.M00] / wwr);
			float kx1 = 0.5f * viewportWidth * (m[Matrix4.M01] / wwr);
			float ky0 = 0.5f * viewportHeight * (m[Matrix4.M10] / wwr);
			float ky1 = 0.5f * viewportHeight * (m[Matrix4.M11] / wwr);
			float wxC = kx0 * worldX + kx1 * worldY + (viewportX + 0.5f * viewportWidth * (m[Matrix4.M03] / wwr + 1));
			float wyC = ky0 * worldX + ky1 * worldY + (viewportY + 0.5f * viewportHeight * (m[Matrix4.M13] / wwr + 1));
			float wxA = kx0 * a + kx1 * c, wxB = kx0 * b + kx1 * d;
			float wyA = ky0 * a + ky1 * c, wyB = ky0 * b + ky1 * d;
			uA = wxA * sx / sw;
			uB = wxB * sx / sw;
			uC = (wxC * sx + offsetX - ox) / sw;
			vA = wyA * sy / sh;
			vB = wyB * sy / sh;
			vC = (wyC * sy + offsetY - oy) / sh;
			if (rotated) {
				float t = uA;
				uA = uB;
				uB = -t;
				t = vA;
				vA = vB;
				vB = -t;
			}
		}
		int page = (int)jobs[job + FEATHER_JOB_PAGE] << 1;
		int[] featherSizes = product.featherAtlas.textureSizes.items;
		float textureWidth = featherSizes[page], textureHeight = featherSizes[page + 1];
		float[] data = product.dataArena(dataPage);
		int i = texel * 4;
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

	static int featherMargin (float scale) {
		return (int)Math.ceil(2 / scale);
	}

	/** Binner state saved where a span or feather bracket opens. */
	static private class Mark {
		int vertices, slabs, runs, runKey;
		float minX, minY, maxX, maxY;
		int slabSegments, maxSegmentsPerPixel;
		float vectorPixels, segmentChecks;

		/** Saves the binner's state and starts bounding the bracket's content. */
		void set (Binner binner) {
			vertices = binner.verticesSize;
			slabs = binner.slabs;
			runs = binner.blendRunsSize;
			runKey = binner.blendRunKey;
			minX = binner.boundsMinX;
			minY = binner.boundsMinY;
			maxX = binner.boundsMaxX;
			maxY = binner.boundsMaxY;
			binner.boundsMinX = binner.boundsMinY = Float.MAX_VALUE;
			binner.boundsMaxX = binner.boundsMaxY = -Float.MAX_VALUE;
			binner.bounded = true;
			if (RENDER_METRICS) {
				Metrics metrics = binner.metrics;
				slabSegments = metrics.slabSegments;
				maxSegmentsPerPixel = metrics.maxSegmentsPerPixel;
				vectorPixels = metrics.vectorPixels;
				segmentChecks = metrics.segmentChecks;
			}
		}

		/** Drops the bracket's slabs. */
		void rollback (Binner binner) {
			binner.verticesSize = vertices;
			binner.slabs = slabs;
			if (RENDER_METRICS) {
				Metrics metrics = binner.metrics;
				metrics.slabSegments = slabSegments;
				metrics.maxSegmentsPerPixel = maxSegmentsPerPixel;
				metrics.vectorPixels = vectorPixels;
				metrics.segmentChecks = segmentChecks;
			}
		}

		/** Bounds the content before the bracket too. */
		void unionBounds (Binner binner) {
			binner.boundsMinX = Math.min(binner.boundsMinX, minX);
			binner.boundsMinY = Math.min(binner.boundsMinY, minY);
			binner.boundsMaxX = Math.max(binner.boundsMaxX, maxX);
			binner.boundsMaxY = Math.max(binner.boundsMaxY, maxY);
		}

		/** Bounds only the content before the bracket. */
		void restoreBounds (Binner binner) {
			binner.boundsMinX = minX;
			binner.boundsMinY = minY;
			binner.boundsMaxX = maxX;
			binner.boundsMaxY = maxY;
		}
	}
}
