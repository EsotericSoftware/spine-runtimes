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
import static com.esotericsoftware.spine.render.RenderResources.*;
import static com.esotericsoftware.spine.render.RenderSettings.*;
import static com.esotericsoftware.spine.utils.SpineUtils.*;
import static com.esotericsoftware.spine.vector.Binner.*;
import static com.esotericsoftware.spine.vector.SlabCompiler.*;
import static com.esotericsoftware.spine.vector.SlabProduct.*;

import com.badlogic.gdx.math.Matrix4;
import com.badlogic.gdx.utils.IntArray;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.render.Capabilities;
import com.esotericsoftware.spine.render.CommandWriter;
import com.esotericsoftware.spine.render.Metrics;
import com.esotericsoftware.spine.render.RenderCommands;
import com.esotericsoftware.spine.render.RenderCompiler;
import com.esotericsoftware.spine.render.RenderConfig;
import com.esotericsoftware.spine.render.RenderResources;
import com.esotericsoftware.spine.render.RenderSnapshot;
import com.esotericsoftware.spine.render.ResourceWriter;
import com.esotericsoftware.spine.utils.SkeletonClipper;
import com.esotericsoftware.spine.vector.SlabProduct.MeshPage;

/** Compiles {@link ShapeAttachment} content for GPU shapes as the render plan walks it, emits it as {@link RenderCommands}, and
 * retains the vector resources. The sections emitted until {@link #reset(ResourceWriter)} share the pages. Driven by
 * {@link RenderCompiler}: its public methods are cross-package plumbing, not a stable API. Requires
 * {@link Capabilities#vector}. */
public class SlabEmitter {
	static private final int INITIAL_SLABS = 2048;
	static private final float[] IDENTITY = new Matrix4().val;

	final SlabProduct product = new SlabProduct();
	final SlabCompiler compiler;
	final Metrics metrics;
	final boolean r8Target;

	private final IntArray meshes = new IntArray(), dataPages = new IntArray(), featherPages = new IntArray(),
		polygonPages = new IntArray(), polygonMeshes = new IntArray();
	private int meshPagesUsed, meshSlabsUsed, dataPagesUsed, polygonMeshesUsed;
	private final IntArray meshUploaded = new IntArray(), dataUploaded = new IntArray();

	private final IntArray groupClipPages = new IntArray();
	private float[] groupClipCoords = emptyf;
	private final float[] featherProjection = new float[16];

	int frameId = -1;
	private int evictFrame;
	private boolean evictPending;

	/** @param binCache Shares the bin caches with other compilers, null for private caches. */
	public SlabEmitter (Metrics metrics, RenderConfig config, @Null BinCache binCache) {
		this(metrics, config, new Binner(), null);
		if (binCache != null) binCache.add(compiler);
	}

	SlabEmitter (Metrics metrics, RenderConfig config, Binner binner, @Null Painter painter) {
		this.metrics = metrics;
		Capabilities capabilities = config.capabilities;
		if (!capabilities.vector) throw new RuntimeException(
			"Vector rendering is not supported: float textures, fragment highp, " + "derivatives, " + Capabilities.VECTOR_SAMPLERS
				+ " fragment samplers, and a " + RenderCommands.DATA_WIDTH + " texture size are required.");
		r8Target = capabilities.r8Target;
		compiler = new SlabCompiler(product, binner, painter == null ? new SlabPainter(binner) : painter, metrics,
			capabilities.bufferedFeathers, capabilities.maxTextureSize, r8Target);
		product.ensureMeshPage();
		compiler.maxMeshBytes(config.maxMeshBytes);
		binner.maxDataFloats = config.maxDataPageRows() * RenderCommands.DATA_WIDTH * 4;
		binner.linearColorSpace = config.linearColorSpace;
		product.maxDataPages = config.maxDataPages;
	}

	/** Starts compiling a plan, clearing the previous plan's batches.
	 * @param retry Compiles the plan again after a budget cut ended it before a skeleton, rolling back to its start.
	 * @param content The plan has vector content.
	 * @return False without vector content: the plan makes no other calls. */
	public boolean beginPlan (boolean retry, boolean content, Matrix4 combined, int viewportX, int viewportY, int viewportWidth,
		int viewportHeight) {
		return compiler.beginPlan(retry, content, combined, viewportX, viewportY, viewportWidth, viewportHeight);
	}

	/** Starts a skeleton's content, charging its pages to the target budget.
	 * @param first The plan's first skeleton, which drops what doesn't fit rather than ending the plan before it. */
	public void beginSkeleton (long targetBudget, boolean first) {
		compiler.beginSkeleton(targetBudget, first);
	}

	/** Sets the viewport of the target the next content draws into. */
	public void viewport (int x, int y, int width, int height) {
		compiler.viewport(x, y, width, height);
	}

	/** Compiles a {@link RenderSnapshot#VECTOR} entry under a group clip and the clipper's polygon clip. After a budget cut, the
	 * skeleton's remaining calls do nothing.
	 * @param groupClipJob An aliased clip job, or -1.
	 * @param targetX The origin of the target the group clip's page maps from. */
	public void shape (RenderSnapshot snapshot, int entry, int groupClipJob, int targetX, int targetY, SkeletonClipper clipper) {
		compiler.shape(snapshot, entry, groupClipJob, targetX, targetY, clipper);
	}

	/** Compiles a shape clip source entry's coverage.
	 * @param luminance Compiles the source's colors.
	 * @return False when a budget dropped content: the coverage is partial. */
	public boolean coverage (RenderSnapshot snapshot, int entry, boolean luminance) {
		return compiler.coverage(snapshot, entry, luminance);
	}

	/** Ends the content since the previous boundary, which {@link #emitBoundary} emits.
	 * @return The boundary's index. */
	public int boundary () {
		return compiler.boundary();
	}

	/** Settles the skeleton's deferred page charges at the current viewport.
	 * @return The target budget left, or -1 when a budget ends the plan before the skeleton: compile the plan again. */
	public long endSkeleton () {
		return compiler.endSkeleton();
	}

	/** @return True when a budget dropped content. */
	public boolean endPlan () {
		return compiler.endPlan();
	}

	/** Sets whether paint textures are premultiplied for the next recording. Vector output is always premultiplied. */
	public void setPmaTextures (boolean pmaTextures) {
		compiler.pmaTextures = pmaTextures;
	}

	/** Does nothing when the frame id is unchanged. */
	public void beginFrame (int frameId, ResourceWriter resources) {
		if (frameId == this.frameId) return;
		this.frameId = frameId;
		if (RENDER_METRICS) {
			Metrics metrics = this.metrics;
			metrics.uploadBytes = 0;
			metrics.droppedVectorContent = 0;
			metrics.droppedPolygonClips = 0;
			metrics.droppedFeathers = 0;
		}
		if (frameId - evictFrame > EVICT_IDLE_FRAMES) {
			evictFrame = frameId;
			if (compiler.productOpen)
				evictPending = true; // Sections reference the pages.
			else
				evict(resources);
		}
		compiler.beginFrame(frameId);
	}

	/** Ends the product: the next plan packs into empty pages. */
	public void reset (ResourceWriter resources) {
		compiler.reset();
		meshUploaded.clear();
		dataUploaded.clear();
		if (evictPending) {
			evictPending = false;
			evict(resources);
		}
	}

	/** Sizes the plan's feather and polygon pages, freezing their sizes for the product, and resolves their mappings. Call before
	 * {@link #emitUploads}.
	 * @return False when the plan has no batches to upload, produce, or draw: it emits nothing. */
	public boolean preparePages (ResourceWriter resources) {
		SlabProduct product = this.product;
		if (product.batchesSize == 0) return false;
		if (product.polygonJobsSize > 0) ensurePages(resources, polygonPages, product.polygonAtlas, false);
		if (product.featherJobsSize > 0) ensurePages(resources, featherPages, product.featherAtlas, true);
		compiler.resolvePages();
		return true;
	}

	/** The clip job of a group clip the plan's content uses, for {@link #groupClip(int, int, int, int, int, int)}.
	 * @return -1 past the last. */
	public int groupClipJob (int index) {
		return index < product.groupClipJobsSize ? product.groupClipJobs[index] : -1;
	}

	/** Resolves the {@link #groupClipJob(int)} group clip to its group clip page, where window position clipX,clipY maps to the
	 * page's origin. Call after group clip pages are sized. */
	public void groupClip (int index, int page, int clipX, int clipY, int pageWidth, int pageHeight) {
		int s = index << 2;
		IntArray pages = groupClipPages;
		if (index == 0) pages.clear();
		pages.add(page);
		float[] coords = groupClipCoords = grow(groupClipCoords, s, 4);
		coords[s] = clipX;
		coords[s + 1] = clipY;
		coords[s + 2] = 1f / pageWidth;
		coords[s + 3] = 1f / pageHeight;
	}

	/** Emits the uploads of the pages the plan appended to and of its polygon meshes. */
	public void emitUploads (CommandWriter out, ResourceWriter resources) {
		SlabProduct product = this.product;
		SlabCompiler compiler = this.compiler;
		IntArray meshUploaded = this.meshUploaded;
		MeshPage[] meshPages = product.meshPages.items;
		for (int i = 0, n = product.meshPages.size; i < n; i++) {
			MeshPage page = meshPages[i];
			int slabs = page.stagedSlabs();
			while (meshUploaded.size <= i)
				meshUploaded.add(0);
			if (slabs == 0 || page.stagedFloats == meshUploaded.items[i]) continue;
			meshUploaded.items[i] = page.stagedFloats;
			while (meshes.size <= i)
				meshes.add(-1);
			int id = meshes.items[i], capacity = id != -1 ? resources.width(id) : 0;
			if (capacity < slabs) {
				int grown = Math.max(capacity, Math.min(INITIAL_SLABS, compiler.maxMeshSlabs));
				while (grown < slabs)
					grown *= 2;
				grown = Math.min(grown, compiler.maxMeshSlabs);
				if (id == -1)
					meshes.items[i] = id = resources.create(MESH, grown, 0, 0);
				else
					resources.resize(id, grown, 0);
			}
			upload(out, id, page.staging, 0, page.stagedFloats);
			if (RENDER_METRICS) metrics.uploadBytes += page.stagedFloats << 2;
		}
		if (product.meshPage >= meshPagesUsed) meshPagesUsed = product.meshPage + 1;
		int slabs0 = product.meshPages.first().stagedSlabs();
		if (slabs0 > meshSlabsUsed) meshSlabsUsed = slabs0;

		for (int page = 0, last = product.dataPage; page <= last; page++)
			uploadData(out, resources, page, product.dataArena(page), product.dataSize(page));

		int[] batches = product.polygonBatches;
		for (int b = product.polygonBatchStart, i = b / POLYGON_BATCH_SIZE,
			n = product.polygonBatchesSize; b < n; b += POLYGON_BATCH_SIZE, i++) {
			int floats = batches[b + POLYGON_BATCH_VERTICES + 1], indexCount = batches[b + POLYGON_BATCH_TRIANGLES + 1];
			int vertices = floats >> 1;
			while (polygonMeshes.size <= i)
				polygonMeshes.add(-1);
			int id = polygonMeshes.items[i];
			if (id == -1 || resources.width(id) < vertices || resources.height(id) < indexCount) {
				int current = id == -1 ? 0 : resources.width(id), currentIndices = id == -1 ? 0 : resources.height(id);
				int w = Math.max(Math.max(vertices * 3 / 2, 64), current);
				int h = Math.max(Math.max(indexCount * 3 / 2, 192), currentIndices);
				if (id == -1)
					polygonMeshes.items[i] = id = resources.create(POLYGON_MESH, w, h, 0);
				else
					resources.resize(id, w, h);
			}
			int u = upload(out, id, product.polygonVertices, batches[b + POLYGON_BATCH_VERTICES], floats);
			int[] c = out.commands;
			c[u + UPLOAD_INDEX_OBJECT] = out.object(product.polygonTriangles);
			c[u + UPLOAD_INDEX_OFFSET] = batches[b + POLYGON_BATCH_TRIANGLES];
			c[u + UPLOAD_INDEX_COUNT] = indexCount;
			if (i >= polygonMeshesUsed) polygonMeshesUsed = i + 1;
		}
	}

	private int upload (CommandWriter out, int id, Object arena, int offset, int count) {
		int u = out.command(UPLOAD);
		int[] c = out.commands;
		c[u + UPLOAD_RESOURCE] = id;
		c[u + UPLOAD_OBJECT] = out.object(arena);
		c[u + UPLOAD_OFFSET] = offset;
		c[u + UPLOAD_COUNT] = count;
		return u;
	}

	private void uploadData (CommandWriter out, ResourceWriter resources, int page, float[] arena, int size) {
		int budget = compiler.binner.maxDataFloats;
		if (size > budget) throw new IllegalStateException("Data page overflow: " + size + " > " + budget);
		if (page == dataPages.size) dataPages.add(resources.create(DATA, RenderCommands.DATA_WIDTH, 1, 0));
		if (page >= dataPagesUsed) dataPagesUsed = page + 1;
		IntArray uploaded = dataUploaded;
		while (uploaded.size <= page)
			uploaded.add(0);
		if (size == uploaded.items[page]) return;
		boolean shared = uploaded.items[page] > 0;
		uploaded.items[page] = size;
		int rowFloats = RenderCommands.DATA_WIDTH * 4, rows = Math.max(1, (size + rowFloats - 1) / rowFloats);
		int id = dataPages.items[page];
		if (shared) { // Earlier sections' draws address the page by its final rows.
			int current = resources.height(id);
			if (rows <= current)
				rows = current;
			else {
				rows = Math.max(rows, Math.min(current << 1, compiler.binner.maxDataFloats / rowFloats));
				textureMaps(out, id, rows);
			}
		}
		if (RENDER_METRICS) metrics.uploadBytes += rows * RenderCommands.DATA_WIDTH * 16;
		resources.rows(id, rows);
		upload(out, id, arena, 0, size);
	}

	public void emitFeathers (CommandWriter out, ResourceWriter resources) {
		SlabProduct product = this.product;
		float[] jobs = product.featherJobs, combined = compiler.combined.val, projection = featherProjection;
		int page = -1, pass = -1;
		for (int job = 0, n = product.featherJobsSize; job < n; job += FEATHER_JOB_SIZE) {
			int rx = (int)jobs[job + FEATHER_JOB_REGION], ry = (int)jobs[job + FEATHER_JOB_REGION + 1];
			int rw = (int)jobs[job + FEATHER_JOB_REGION + 2], rh = (int)jobs[job + FEATHER_JOB_REGION + 3];
			int jobPage = (int)jobs[job + FEATHER_JOB_PAGE];
			if (jobPage != page) {
				if (pass != -1) out.command(PASS_END);
				page = jobPage;
				pass = out.passBegin(featherPages.items[page], rx, ry, rw, rh, true);
			} else
				out.passRegion(pass, rx, ry, rw, rh);
			out.clearRegion(rx, ry, rw, rh, 0);

			int vx = (int)jobs[job + FEATHER_JOB_VIEWPORT], vy = (int)jobs[job + FEATHER_JOB_VIEWPORT + 1];
			int vw = (int)jobs[job + FEATHER_JOB_VIEWPORT + 2], vh = (int)jobs[job + FEATHER_JOB_VIEWPORT + 3];
			float px = jobs[job + FEATHER_JOB_PROJECTION_X], py = jobs[job + FEATHER_JOB_PROJECTION_Y];
			System.arraycopy(combined, 0, projection, 0, 16);
			projection[Matrix4.M00] *= px;
			projection[Matrix4.M01] *= px;
			projection[Matrix4.M02] *= px;
			projection[Matrix4.M03] *= px;
			projection[Matrix4.M10] *= py;
			projection[Matrix4.M11] *= py;
			projection[Matrix4.M12] *= py;
			projection[Matrix4.M13] *= py;
			int data = dataPages.items[(int)jobs[job + FEATHER_JOB_DATA_PAGE]];
			int u = out.uniforms(projection);
			out.viewport(u, vx, vy, vw, vh);
			out.values[u + UNIFORM_TEXTURE_MAP] = 1f / resources.height(data);
			out.vec4(u + UNIFORM_FLAGS, 1, 0, 1, 0); // Feather pages hold coverage.
			int state = out.state(PROGRAM_VECTOR, 0, BLEND_COMPOSITE, SCISSOR_RECT | STENCIL_OFF, vx, vy, vw, vh, u);
			out.scissor(state, rx, ry, rw, rh);
			out.states[state + STATE_DATA] = data;
			int d = out.draw(state, GEOMETRY_SLABS);
			int[] c = out.commands;
			c[d + MESH_RESOURCE] = meshes.items[(int)jobs[job + FEATHER_JOB_MESH_PAGE]];
			c[d + MESH_FIRST] = (int)jobs[job + FEATHER_JOB_SLAB];
			c[d + MESH_COUNT] = (int)jobs[job + FEATHER_JOB_SLABS];
		}
		if (pass != -1) out.command(PASS_END);
	}

	/** Call after group clip production, which produces the group clip sources. */
	public void emitPolygons (CommandWriter out) {
		SlabProduct product = this.product;
		float[] jobs = product.polygonJobs, combined = compiler.combined.val;
		int[] batches = product.polygonBatches;
		int page = -1, pass = -1;
		for (int batch = product.polygonBatchStart, b = batch / POLYGON_BATCH_SIZE, job = 0,
			n = product.polygonBatchesSize; batch < n; batch += POLYGON_BATCH_SIZE, b++) {
			int mesh = polygonMeshes.items[b];
			for (int end = batches[batch + POLYGON_BATCH_JOBS_END]; job < end; job += POLYGON_JOB_SIZE) {
				int rx = (int)jobs[job + POLYGON_JOB_REGION], ry = (int)jobs[job + POLYGON_JOB_REGION + 1];
				int rw = (int)jobs[job + POLYGON_JOB_REGION + 2], rh = (int)jobs[job + POLYGON_JOB_REGION + 3];
				int jobPage = (int)jobs[job + POLYGON_JOB_PAGE];
				if (jobPage != page) {
					if (pass != -1) out.command(PASS_END);
					page = jobPage;
					pass = out.passBegin(polygonPages.items[page], rx, ry, rw, rh, true);
				} else
					out.passRegion(pass, rx, ry, rw, rh);
				int bx = (int)jobs[job + POLYGON_JOB_WINDOW], by = (int)jobs[job + POLYGON_JOB_WINDOW + 1];
				boolean inverse = jobs[job + POLYGON_JOB_INVERSE] != 0;
				out.clearRegion(rx, ry, rw, rh, inverse ? 1 : 0);

				int vx = (int)jobs[job + POLYGON_JOB_VIEWPORT] - bx + rx + BORDER;
				int vy = (int)jobs[job + POLYGON_JOB_VIEWPORT + 1] - by + ry + BORDER;
				int vw = (int)jobs[job + POLYGON_JOB_VIEWPORT + 2], vh = (int)jobs[job + POLYGON_JOB_VIEWPORT + 3];
				int u = out.uniforms(combined);
				out.viewport(u, vx, vy, vw, vh);
				int flags = SCISSOR_RECT | CULL_OFF | STENCIL_OFF;
				int state = out.state(PROGRAM_POLYGON, 0, inverse ? BLEND_COVERAGE_INVERSE : BLEND_REPLACE, flags, vx, vy, vw, vh, u);
				out.scissor(state, rx, ry, rw, rh);
				int d = out.draw(state, GEOMETRY_POLYGON);
				int[] c = out.commands;
				c[d + MESH_RESOURCE] = mesh;
				c[d + MESH_FIRST] = (int)jobs[job + POLYGON_JOB_TRIANGLES];
				c[d + MESH_COUNT] = (int)jobs[job + POLYGON_JOB_TRIANGLES + 1];

				int source = (int)jobs[job + POLYGON_JOB_GROUP_CLIP];
				if (source == 0) continue;
				float[] coords = groupClipCoords;
				int s = (source - 1) << 2;
				float scaleX = coords[s + 2], scaleY = coords[s + 3];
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
				out.states[state + STATE_CLIP] = groupClipPages.items[source - 1];
				d = out.draw(state, GEOMETRY_POLYGON);
				c = out.commands;
				c[d + MESH_RESOURCE] = mesh;
				c[d + MESH_FIRST] = 0; // The batch's quad.
				c[d + MESH_COUNT] = 6;
			}
		}
		if (pass != -1) out.command(PASS_END);
	}

	/** Emits the batches of the content ended by the specified {@link #boundary()} index.
	 * @param coverageBlend The blend of coverage batches.
	 * @param coverage What coverage batches output: 1 alpha, 2 luminance, 3 alpha minus luminance.
	 * @param remap The coverage batches' {@link RenderCommands#UNIFORM_CLIP_MAP} remap, or null. */
	public void emitBoundary (CommandWriter out, ResourceWriter resources, int boundary, int coverageBlend, int coverage,
		@Null float[] remap, int state, int viewportX, int viewportY, int viewportWidth, int viewportHeight, int scissorX,
		int scissorY, int scissorWidth, int scissorHeight) {
		SlabProduct product = this.product;
		int[] boundaries = product.boundaries, c = product.batches, runs = product.blendRuns;
		float[] combined = compiler.combined.val;
		for (int batch = boundary == 0 ? 0 : boundaries[boundary - 1],
			end = boundaries[boundary]; batch < end; batch += BATCH_SIZE) {
			int slabCount = c[batch + BATCH_SLABS];
			if (slabCount == 0) continue;
			int flags = c[batch + BATCH_FLAGS];
			boolean covering = (flags & FLAG_COVERAGE) != 0;
			int variant = covering ? VECTOR_COVERAGE | (coverage > 1 ? VECTOR_LUMINANCE : 0) : 0;
			if ((flags & FLAG_GRADIENT) != 0) variant |= VECTOR_GRADIENT;
			if ((flags & FLAG_INNER_FEATHER) != 0) variant |= VECTOR_INNER_FEATHER;

			int paintTextureIndex = c[batch + BATCH_PAINT_TEXTURE], paint = NONE;
			if (paintTextureIndex != -1) {
				paint = ~out.object(product.paintTextures[paintTextureIndex]);
				variant |= VECTOR_TEXTURE_PAINT;
			}
			int featherPage = c[batch + BATCH_FEATHER_PAGE], feather = NONE;
			if (featherPage != -1) {
				feather = featherPages.items[featherPage];
				variant |= VECTOR_FEATHER;
			}
			int clip = NONE;
			boolean clipUniforms = false, polygonPaged = false;
			float clipScaleX = 0, clipScaleY = 0, clipOffsetX = 0, clipOffsetY = 0;
			if ((flags & FLAG_POLYGON) != 0) {
				variant |= VECTOR_POLYGON_CLIP;
				if ((flags & FLAG_POLYGON_UNIFORM) != 0) {
					clip = polygonPages.items[c[batch + BATCH_POLYGON_PAGE]];
					clipUniforms = true;
					clipScaleX = 1f / resources.width(clip);
					clipScaleY = 1f / resources.height(clip);
					clipOffsetX = -c[batch + BATCH_POLYGON_X] * clipScaleX;
					clipOffsetY = -c[batch + BATCH_POLYGON_Y] * clipScaleY;
				} else {
					clip = polygonPages.items[0]; // Runs open on page 0, the run keys page them.
					polygonPaged = (flags & FLAG_POLYGON_PER_RUN) != 0;
				}
			} else if (c[batch + BATCH_GROUP_CLIP] != -1) {
				variant |= VECTOR_GROUP_CLIP;
				int source = c[batch + BATCH_GROUP_CLIP], s = source << 2;
				clip = groupClipPages.items[source];
				clipUniforms = true;
				float[] coords = groupClipCoords;
				clipScaleX = coords[s + 2];
				clipScaleY = coords[s + 3];
				clipOffsetX = (c[batch + BATCH_GROUP_CLIP_TARGET_X] - coords[s]) * clipScaleX;
				clipOffsetY = (c[batch + BATCH_GROUP_CLIP_TARGET_Y] - coords[s + 1]) * clipScaleY;
			}
			int data = dataPages.items[c[batch + BATCH_DATA_PAGE]], mesh = meshes.items[c[batch + BATCH_MESH_PAGE]];
			float textureMapX = 1f / resources.height(data), pmaMode = (flags & FLAG_PMA_TEXTURES) != 0 ? 1 : 2;
			float clipEnabled = clipUniforms ? 1 : 0;
			int firstSlab = c[batch + BATCH_SLAB];
			if (covering) {
				int u = out.uniforms(combined);
				out.viewport(u, viewportX, viewportY, viewportWidth, viewportHeight);
				// Coverage batches are never clipped: the clip map is the remap.
				if (remap != null) out.vec4(u + UNIFORM_CLIP_MAP, remap[0], remap[1], remap[2], remap[3]);
				out.values[u + UNIFORM_TEXTURE_MAP] = textureMapX;
				out.vec4(u + UNIFORM_FLAGS, pmaMode, 0, coverage, 0);
				draw(out, variant, coverageBlend, state, viewportX, viewportY, viewportWidth, viewportHeight, scissorX, scissorY,
					scissorWidth, scissorHeight, u, data, paint, clip, feather, mesh, firstSlab, slabCount, -1);
				continue;
			}
			int runStart = c[batch + BATCH_BLEND_RUN], runEnd = runStart + c[batch + BATCH_BLEND_RUNS];
			int cursor = 0, key = BLEND_NORMAL, order = runEnd > runStart ? runs[runStart + 2] : -1;
			for (int ri = runStart; ri <= runEnd; ri += RUN_SIZE) {
				int slab = ri < runEnd ? Math.min(runs[ri], slabCount) : slabCount;
				if (slab > cursor) {
					int mode = key & RUN_MODE;
					int runClip = polygonPaged ? polygonPages.items[(key & RUN_POLYGON_PAGE) >>> RUN_POLYGON_SHIFT] : clip;
					int u = out.uniforms(combined);
					out.viewport(u, viewportX, viewportY, viewportWidth, viewportHeight);
					if (clipUniforms) out.vec4(u + UNIFORM_CLIP_MAP, clipScaleX, clipScaleY, clipOffsetX, clipOffsetY);
					out.values[u + UNIFORM_TEXTURE_MAP] = textureMapX;
					int preblend = mode == BLEND_DARKEN ? 2 : mode == BLEND_LIGHTEN ? 1 : mode == BLEND_LINEAR_BURN ? 3 : 0;
					out.vec4(u + UNIFORM_FLAGS, pmaMode, preblend, 0, clipEnabled);
					draw(out, variant, mode, state, viewportX, viewportY, viewportWidth, viewportHeight, scissorX, scissorY,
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

	private void draw (CommandWriter out, int variant, int blend, int state, int viewportX, int viewportY, int viewportWidth,
		int viewportHeight, int scissorX, int scissorY, int scissorWidth, int scissorHeight, int uniforms, int data, int paint,
		int clip, int feather, int mesh, int first, int count, int order) {
		int t = out.state(PROGRAM_VECTOR, variant, blend, state, viewportX, viewportY, viewportWidth, viewportHeight, uniforms);
		if ((state & SCISSOR_MASK) >= SCISSOR_RECT) out.scissor(t, scissorX, scissorY, scissorWidth, scissorHeight);
		int[] states = out.states;
		states[t + STATE_DATA] = data;
		states[t + STATE_PAINT] = paint;
		states[t + STATE_CLIP] = clip;
		states[t + STATE_FEATHER] = feather;
		int d = out.draw(t, GEOMETRY_SLABS);
		int[] c = out.commands;
		c[d + MESH_RESOURCE] = mesh;
		c[d + MESH_FIRST] = first;
		c[d + MESH_COUNT] = count;
		c[d + DRAW_ORDER] = order;
	}

	/** Refreshes the vector byte counts of the shared {@link Metrics}. */
	public void updateMetrics (ResourceWriter resources) {
		Metrics metrics = this.metrics;
		metrics.cacheBytes = compiler.cacheBytes();
		long bytes = 0;
		SlabProduct product = this.product;
		MeshPage[] meshPages = product.meshPages.items;
		for (int i = 0, n = product.meshPages.size; i < n; i++)
			bytes += (long)meshPages[i].staging.length * 4;
		for (int i = 0, n = meshes.size; i < n; i++) {
			int id = meshes.items[i];
			if (id != -1) bytes += (long)resources.width(id) * (SLAB_BYTES - MESH_VERTEX_SIZE * 4 * 4);
		}
		metrics.meshBytes = bytes;
		bytes = 0;
		for (int i = 0, n = dataPages.size; i < n; i++)
			bytes += (long)resources.height(dataPages.items[i]) * RenderCommands.DATA_WIDTH * 16;
		metrics.dataPageBytes = bytes;
		metrics.featherPageBytes = pageBytes(resources, featherPages);
		metrics.polygonClipPageBytes = pageBytes(resources, polygonPages);
	}

	private long pageBytes (ResourceWriter resources, IntArray pages) {
		long bytes = 0;
		for (int i = 0, n = pages.size; i < n; i++) {
			int id = pages.items[i];
			bytes += (long)resources.width(id) * resources.height(id);
		}
		return bytes * (r8Target ? 1 : 4);
	}

	/** Releases the bin caches and the last plan's attachment and texture references. */
	public void clear () {
		compiler.clear();
		product.clearPaintTextures();
	}

	/** Forgets the resource ids after {@link RenderResources} released them. */
	public void releaseResources () {
		meshes.clear();
		dataPages.clear();
		featherPages.clear();
		polygonPages.clear();
		polygonMeshes.clear();
		product.featherAtlas.textureSizes.clear();
		product.polygonAtlas.textureSizes.clear();
		meshUploaded.clear();
		dataUploaded.clear();
	}

	/** Never call with an unemitted plan. */
	void releaseFeatherPages (ResourceWriter resources) {
		releasePages(resources, featherPages, product.featherAtlas);
	}

	void releasePolygonPages (ResourceWriter resources) {
		releasePages(resources, polygonPages, product.polygonAtlas);
	}

	private void releasePages (ResourceWriter resources, IntArray pages, Atlas atlas) {
		for (int i = 0, n = pages.size; i < n; i++)
			resources.release(pages.items[i]);
		pages.clear();
		atlas.textureSizes.clear();
	}

	private void ensurePages (ResourceWriter resources, IntArray pages, Atlas atlas, boolean feather) {
		int[] sizes = atlas.sizes;
		for (int page = 0, n = atlas.page; page <= n; page++) {
			int width = sizes[page << 1], height = sizes[(page << 1) + 1];
			if (page < pages.size) {
				int id = pages.items[page];
				if (resources.width(id) >= width && resources.height(id) >= height) continue;
				resources.resize(id, width, height);
			} else
				pages.add(resources.create(RenderResources.COVERAGE, width, height, feather ? LINEAR : 0));
		}
		if (atlas.page >= atlas.usedPages) atlas.usedPages = atlas.page + 1;
		textureSizes(resources, pages, atlas);
		atlas.frozenPages = atlas.page + 1;
	}

	private void evict (ResourceWriter resources) {
		SlabCompiler compiler = this.compiler;
		compiler.evict(frameId);
		SlabProduct product = this.product;
		int pages = Math.max(meshPagesUsed, 1);
		product.meshPages.truncate(pages);
		while (meshes.size > pages) {
			int id = meshes.pop();
			if (id != -1) resources.release(id);
		}
		meshPagesUsed = 0;
		MeshPage page0 = product.meshPages.first();
		int meshUsed = Math.max(meshSlabsUsed, Math.min(INITIAL_SLABS, compiler.maxMeshSlabs));
		if (meshes.size > 0 && meshes.items[0] != -1 && resources.width(meshes.items[0]) > meshUsed * 2) {
			resources.release(meshes.items[0]);
			meshes.items[0] = -1;
		}
		if (page0.staging.length > meshUsed * 2 * MESH_VERTEX_SIZE * 4) page0.staging = emptyf;
		meshSlabsUsed = 0;
		while (dataPages.size > Math.max(dataPagesUsed, 1))
			resources.release(dataPages.pop());
		dataPagesUsed = 0;
		while (polygonMeshes.size > polygonMeshesUsed) {
			int id = polygonMeshes.pop();
			if (id != -1) resources.release(id);
		}
		polygonMeshesUsed = 0;
		shrinkPages(resources, featherPages, product.featherAtlas);
		shrinkPages(resources, polygonPages, product.polygonAtlas);
	}

	static private void textureMaps (CommandWriter out, int id, int rows) {
		int[] states = out.states;
		float[] values = out.values;
		for (int t = 0, n = out.statesSize; t < n; t += STATE_SIZE)
			if (states[t + STATE_DATA] == id) values[states[t + STATE_UNIFORMS] + UNIFORM_TEXTURE_MAP] = 1f / rows;
	}

	static private void shrinkPages (ResourceWriter resources, IntArray pages, Atlas atlas) {
		while (pages.size > Math.max(atlas.usedPages, 1))
			resources.release(pages.pop());
		if (pages.size > 0) {
			int align = atlas.initialSize - 1;
			int width = (atlas.usedWidth + align) & ~align, height = (atlas.usedHeight + align) & ~align;
			int first = pages.first();
			if (width == 0 || resources.width(first) > width * 2 || resources.height(first) > height * 2) {
				resources.release(first);
				pages.removeIndex(0);
			}
		}
		atlas.usedPages = atlas.usedWidth = atlas.usedHeight = 0;
		textureSizes(resources, pages, atlas);
	}

	static private void textureSizes (ResourceWriter resources, IntArray pages, Atlas atlas) {
		IntArray sizes = atlas.textureSizes;
		sizes.clear();
		for (int i = 0, n = pages.size; i < n; i++) {
			int id = pages.items[i];
			sizes.add(resources.width(id), resources.height(id));
		}
	}
}
