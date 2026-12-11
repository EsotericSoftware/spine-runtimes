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
import static com.esotericsoftware.spine.render.RenderCommands.*;
import static com.esotericsoftware.spine.render.RenderPlan.*;
import static com.esotericsoftware.spine.render.RenderSnapshot.*;
import static com.esotericsoftware.spine.utils.SpineUtils.*;
import static com.esotericsoftware.spine.utils.SpineUtils.size;

import java.util.Arrays;

import com.badlogic.gdx.graphics.Color;
import com.badlogic.gdx.math.Affine2;
import com.badlogic.gdx.math.Matrix4;
import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.FloatArray;
import com.badlogic.gdx.utils.IntArray;
import com.badlogic.gdx.utils.Null;
import com.badlogic.gdx.utils.ShortArray;

import com.esotericsoftware.spine.Skeleton;
import com.esotericsoftware.spine.SlotData;
import com.esotericsoftware.spine.attachments.ClippingAttachment;
import com.esotericsoftware.spine.render.RenderConfig.Groups;
import com.esotericsoftware.spine.render.RenderConfig.PathFeathers;
import com.esotericsoftware.spine.render.RenderConfig.PolygonClips;
import com.esotericsoftware.spine.render.RenderConfig.Shapes;
import com.esotericsoftware.spine.utils.SkeletonClipper;
import com.esotericsoftware.spine.utils.SkeletonClipper.Visibility;
import com.esotericsoftware.spine.vector.BinCache;
import com.esotericsoftware.spine.vector.PathEmitter;
import com.esotericsoftware.spine.vector.ShapeAttachment;
import com.esotericsoftware.spine.vector.SlabEmitter;
import com.esotericsoftware.spine.vector.Style;

/** Emits skeleton and shape rendering plans as {@link RenderCommands} for a backend, retaining the resources they reference in
 * {@link RenderResources}. Without {@link Groups#BUFFERED} groups no resources are used.
 * <p>
 * Per frame, {@link #beginFrame(int, long)}, then per recording {@link #begin()} and {@link #record}s, then per plan
 * {@link #plan} and {@link #emit()}, and {@link #reset()} once the backend consumed the sections and nothing references the
 * product. A recording may be planned again, eg for another view. Each record call appends a unit, a skeleton or a shape: plans
 * cover ranges of units, and budgets end a plan between units. {@link #endRun()} ends a run where the host draws its own content.
 * <p>
 * The sections between resets are a product sharing pages and budgets. A section's draws may read data an earlier section
 * uploaded, and pages may grow: later uploads are supersets, and earlier sections' draws address a data page by its final rows. A
 * backend executes the product's uploads and producer passes in emission order, and may run every section's producer passes
 * before any main pass. An exception in {@link #plan} or {@link #emit()} invalidates the product: {@link #reset()} before
 * rendering again.
 * <p>
 * A compiler is used by one thread at a time, and another thread reads its product only after the compiler is done with it.
 * Compilers may run concurrently, only reading shared data (skeleton data, attachments, textures), and may share through a
 * {@link BinCache}. Budgets apply per compiler. */
public class RenderCompiler {
	final RenderConfig config;
	final RenderSnapshot snapshot;
	final RenderPlan plan = new RenderPlan();
	final @Null SlabEmitter vector;
	final @Null PathEmitter paths;
	final CommandWriter commands = new CommandWriter();
	final ResourceWriter resources;
	final Metrics metrics;
	final SkeletonClipper clipper = new SkeletonClipper();
	private final Groups groups;
	private final Shapes shapes;
	private final boolean buffered, shaders, linearColorSpace, pathClips, viewDependent;
	private final int maxRasterVertices, maxRasterFloats;

	private boolean productOpen, compiled, pmaTextures, nextPmaTextures, nextPmaColors, omitted;
	private long millis, maxTargetBytes, targetUsed;

	private final Matrix4 identity = new Matrix4();
	private int clipGroupJob = -1, clipGroupBlend, memberBlend = -1, polygonEntry = -1, polygonPath = -1;
	private int scissorPushed = -1, scissorPath = -1, scissorPathOffset = -1;
	private boolean clipPathPushed;
	private int[] groupBounds = emptyi;
	private float[] groupReach = emptyf;
	private int groupDepth;

	int[] pageBuffers = emptyi;
	private int[] pageLeft = emptyi;
	private int[] scopeCursors = emptyi, scopeClips = emptyi, scopeScissors = emptyi, scopeBackdrops = emptyi;
	private int[] clipPageLimits = emptyi;
	private final IntArray backdropPages = new IntArray(), pendingScopes = new IntArray();
	private int geometryObject, objectsStart, uvsStart, indicesStart, rasterPmaMode, white;
	private final Vertices source = new Vertices();
	private final float[] quads = new float[32], clipMap = new float[4];
	private int[] remap = emptyi;
	private final FloatArray splitPositions = new FloatArray(0), splitUvs = new FloatArray(0);
	private final IntArray splitIndices = new IntArray(0), sourceIndices = new IntArray(0);

	private int passState, passX, passY, passWidth, passHeight, targetX, targetY;
	private int rasterState, rasterUniforms, rasterBlend, rasterPreblend, rasterJob, rasterClip, rasterScissor;
	private int compositeState;
	private int scissorOffset = -1;
	private final int[] scissorRect = new int[4];

	/** @param compilerIndex Selects the compiler's {@link RenderResources} id range, distinct per compiler a backend consumes. */
	public RenderCompiler (RenderConfig config, int compilerIndex) {
		this(config, compilerIndex, null, new RenderSnapshot(), null);
	}

	/** @param binCache Shares bin caches with other compilers constructed with it, null for private caches. Construct on the owner
	 *           thread while none of the shared bin cache's compilers are planning, which registers it. */
	public RenderCompiler (RenderConfig config, int compilerIndex, @Null BinCache binCache) {
		this(config, compilerIndex, binCache, new RenderSnapshot(), null);
	}

	/** @param vector Built from the same config, or null to create one. Used only with GPU shapes. */
	RenderCompiler (RenderConfig config, int compilerIndex, RenderSnapshot snapshot, @Null SlabEmitter vector) {
		this(config, compilerIndex, null, snapshot, vector);
	}

	/** @throws IllegalArgumentException For an invalid config, or {@link Groups#BUFFERED} groups without capabilities. */
	private RenderCompiler (RenderConfig config, int compilerIndex, @Null BinCache binCache, RenderSnapshot snapshot,
		@Null SlabEmitter vector) {
		config.validate();
		this.config = config = new RenderConfig(config);
		this.snapshot = snapshot;
		groups = config.groups;
		shapes = config.shapes;
		buffered = groups == Groups.BUFFERED;
		Capabilities capabilities = config.capabilities;
		if (buffered && capabilities == null)
			throw new IllegalArgumentException("The config requires capabilities: " + groups + "/" + shapes);
		shaders = config.shaders;
		linearColorSpace = config.linearColorSpace;
		pathClips = config.polygonClips == PolygonClips.PATH;
		viewDependent = config.viewDependent();
		maxRasterVertices = config.maxRasterVertices;
		maxRasterFloats = maxRasterVertices << 1;
		nextPmaTextures = config.pmaTextures;
		nextPmaColors = config.pmaColors;
		metrics = snapshot.metrics;
		paths = shapes == Shapes.PATHS ? new PathEmitter(metrics, config.pathFeathers == PathFeathers.OMIT) : null;
		resources = new ResourceWriter(compilerIndex);
		if (shapes == Shapes.GPU) {
			if (vector == null) vector = new SlabEmitter(metrics, config, binCache); // Registers with the bin cache.
			resources.maxDataPageRows = config.maxDataPageRows();
		} else
			vector = null;
		this.vector = vector;

		snapshot.vector = vector != null || paths != null;
		snapshot.polygonShapes = vector != null ? capabilities.clipTargets : pathClips;
		snapshot.scissorShapes = vector != null || pathClips;
		snapshot.groupClips = buffered ? capabilities.clipTargets : groups == Groups.NESTED;
		snapshot.combinedGroups = buffered ? capabilities.combinedGroups : groups == Groups.NESTED;
		snapshot.tintBlack = config.tintBlack;
		snapshot.darkAdditive = linearColorSpace;
		int blends = config.blendModes;
		if (capabilities != null) {
			if (!capabilities.blendMinMax) blends &= ~(1 << BLEND_DARKEN | 1 << BLEND_LIGHTEN);
			if (capabilities.maxFragmentSamplers < Capabilities.BACKDROP_SAMPLERS) blends &= (1 << BLEND_DARKER_COLOR) - 1;
			plan.maxClipPageSize = capabilities.maxClipPageSize;
			plan.maxScopeSize = capabilities.maxTextureSize;
			plan.r8Target = capabilities.r8Target;
			resources.r8Target = capabilities.r8Target;
		}
		snapshot.blendModes = blends;
	}

	/** Starts a frame.
	 * @param frameId The host's frame counter, shared by every compiler and recording in the frame.
	 * @param millis The wall clock for time based retention. */
	public void beginFrame (int frameId, long millis) {
		this.millis = millis;
		if (vector != null) vector.beginFrame(frameId, resources);
		if (paths != null) paths.beginFrame(frameId);
	}

	/** Starts a recording, discarding the previous one.
	 * @throws IllegalStateException While sections reference the recording: {@link #reset()} first. */
	public void begin () {
		if (commands.sections.size > 0) throw new IllegalStateException("Sections reference the recording, reset first.");
		boolean pmaTextures = nextPmaTextures;
		this.pmaTextures = pmaTextures;
		if (vector != null) vector.setPmaTextures(pmaTextures);
		snapshot.begin(nextPmaColors);
		commands.pmaColors = snapshot.pmaColors;
	}

	public boolean getPmaTextures () {
		return nextPmaTextures;
	}

	/** True if attachment and texture paint textures are premultiplied alpha, else the shaders premultiply after sampling, from
	 * the next {@link #begin()}. Default is {@link RenderConfig#pmaTextures}.
	 * @throws IllegalArgumentException For true with {@link RenderConfig#linearColorSpace}. */
	public void setPmaTextures (boolean pmaTextures) {
		if (linearColorSpace && pmaTextures)
			throw new IllegalArgumentException("Linear color space requires straight alpha textures.");
		nextPmaTextures = pmaTextures;
	}

	public boolean getPmaColors () {
		return nextPmaColors;
	}

	/** True if light and dark colors are premultiplied alpha, from the next {@link #begin()}. Default is
	 * {@link RenderConfig#pmaColors}.
	 * @throws IllegalArgumentException For false with {@link RenderConfig#shaders}. */
	public void setPmaColors (boolean pmaColors) {
		if (shaders && !pmaColors) throw new IllegalArgumentException("Shaders require PMA colors.");
		nextPmaColors = pmaColors;
	}

	/** Records the skeleton's current pose after the recorded units: its entries in draw order with their pose state frozen. A
	 * polygon clip the previous skeleton left open ends before them.
	 * @param transform Applied to the skeleton's world coordinates, so skeletons drawn with different transforms can render as one
	 *           plan, or null.
	 * @param separators Slots before which to record a separator, so each starts a run, even when the slot doesn't have an
	 *           attachment visible. */
	public void record (Skeleton skeleton, @Null Affine2 transform, @Null Array<SlotData> separators) {
		snapshot.record(skeleton, transform, separators);
	}

	/** Records a shape without a skeleton after the recorded units, drawn with the transform in place of its slot bone's world
	 * transform. No scissor, group, or clip applies. The shape's blend is normal, its styles' blend modes apply.
	 * <p>
	 * The transform and color are copied. The shape's vertices, contours, styles, paints, and setup block are read until
	 * {@link #reset()}, so the shape must not change until then. Call {@link ShapeAttachment#modified()} before recording after a
	 * geometry edit. A shape recorded more than once draws the same geometry and style values with each record's transform and
	 * color.
	 * @param transform The whole local to world mapping. The transform doesn't scale world space strokes and feathers. Null for
	 *           identity.
	 * @param color Multiplies {@link ShapeAttachment#getColor()}, null for white.
	 * @throws IllegalArgumentException For a shape with {@link ShapeAttachment#getBones() bones} (weights require a skeleton). */
	public void record (ShapeAttachment shape, @Null Affine2 transform, @Null Color color) {
		snapshot.record(shape, transform, color);
	}

	/** Ends the run after the recorded units, so the host can draw its own content there: the run's {@link RenderCommands#RUN_END}
	 * gets a {@link Marker} whose slot is null and whose skeleton is the skeleton recorded last, null after a shape or before any
	 * unit. Ends a polygon clip the previous skeleton left open first. Every call ends a run: consecutive calls give an empty run
	 * between them, and a call before any unit gives an empty first run. */
	public void endRun () {
		snapshot.endRun();
	}

	/** Plans the recorded units from {@code from} to {@code to} while their content fits the product's remaining budgets.
	 * @param projection World to clip space.
	 * @param viewportX The viewport in window pixels, which may be 0s when {@link #needsViewport()} is false.
	 * @return The unit the plan ends before: after emitting, plan from there until {@code to}.
	 * @throws IllegalStateException When the last plan wasn't emitted. */
	public int plan (int from, int to, Matrix4 projection, int viewportX, int viewportY, int viewportWidth, int viewportHeight) {
		if (compiled) throw new IllegalStateException("Emit the plan before the next plan.");
		int count = snapshot.unitCount();
		if (from < 0 || from >= to || to > count)
			throw new IllegalArgumentException("Invalid unit range: " + from + " to " + to + " of " + count);
		if (!buffered)
			plan.drawOrder(snapshot, from, to, projection, viewportX, viewportY, viewportWidth, viewportHeight);
		else {
			if (!productOpen) {
				productOpen = true;
				maxTargetBytes = config.maxTargetBytes;
			}
			plan.maxTargetBytes = maxTargetBytes - targetUsed;
			plan.compile(snapshot, from, to, projection, viewportX, viewportY, viewportWidth, viewportHeight, vector);
		}
		compiled = true;
		if (snapshot.omitted || plan.omitted) omitted = true;
		return plan.unitEnd;
	}

	/** Plans without a view, for configs whose output doesn't depend on it ({@link RenderConfig#viewDependent()}) and recordings
	 * without scissors that need it ({@link #needsViewport()}).
	 * @throws IllegalStateException For a view dependent config or recording. */
	public int plan (int from, int to) {
		if (viewDependent) throw new IllegalStateException("The config's output depends on the view.");
		if (windowScissors()) throw new IllegalStateException("The recording's scissors depend on the view.");
		return plan(from, to, identity, 0, 0, 0, 0);
	}

	/** The number of units recorded since {@link #begin()}, including the empty one an {@link #endRun()} before any record
	 * starts. */
	public int unitCount () {
		return snapshot.unitCount();
	}

	/** True when the recording's plans read the viewport: buffered groups or clips, shapes, or scissors without clip paths.
	 * Otherwise {@link #plan} may be given 0s. */
	public boolean needsViewport () {
		RenderSnapshot snapshot = this.snapshot;
		return snapshot.vectorCount > 0 || (buffered && (snapshot.scopes.size > 0 || snapshot.clips.size > 0)) || windowScissors();
	}

	/** True when the recording has scissors emitted as window rects, not clip paths. */
	private boolean windowScissors () {
		return snapshot.scissorCount > 0 && !pathClips;
	}

	/** Appends the plan's commands as a section of {@link #getCommands()}.
	 * @return The section index.
	 * @throws IllegalStateException Without a plan to emit. */
	public int emit () {
		if (!compiled) throw new IllegalStateException("There is no plan to emit.");
		if (!buffered) return emitDrawOrder();
		RenderPlan plan = this.plan;
		RenderSnapshot snapshot = plan.snapshot;
		CommandWriter out = commands;
		ResourceWriter resources = this.resources;
		@Null
		SlabEmitter vector = this.vector;
		int start = out.commandsSize, markerStart = out.markerCount;
		boolean grouped = plan.scopeOrder.size > 0 || plan.clipPages.size > 0;
		boolean vectorWork = vector != null && vector.preparePages(resources);
		if (grouped) {
			resources.ensureClip(plan, millis);
			if (vectorWork) resolveGroupClips(vector);
		}
		beginSection();
		markers(plan);

		if (vectorWork) {
			vector.emitUploads(out, resources);
			vector.emitFeathers(out, resources);
		}
		if (grouped) {
			int scopeCount = snapshot.scopes.size / SCOPE_SIZE;
			if (scopeCursors.length < scopeCount) {
				scopeCursors = new int[scopeCount];
				scopeClips = new int[scopeCount];
				scopeScissors = new int[scopeCount];
				scopeBackdrops = new int[scopeCount];
			}
			clipPasses();
		}
		if (vectorWork) vector.emitPolygons(out);
		if (grouped) scopePasses();

		int main = out.commandsSize;
		mainPass(markerStart);
		targetUsed = maxTargetBytes - plan.targetBudget;
		if (plan.clipPages.size > 0) keepClipPages();
		return endSection(start, main, markerStart, plan.runCount());
	}

	private int emitDrawOrder () {
		RenderPlan plan = this.plan;
		CommandWriter out = commands;
		int start = out.commandsSize, markerStart = out.markerCount;
		beginSection();
		if (paths != null) {
			paths.begin(out, plan.combined, plan.viewportX, plan.viewportY, plan.viewportWidth, plan.viewportHeight,
				plan.snapshot.pmaColors);
		}
		drawOrder();
		if (paths != null && paths.omitted()) omitted = plan.omitted = true;
		return endSection(start, start, markerStart, out.markerCount - markerStart + 1);
	}

	private void beginSection () {
		CommandWriter out = commands;
		tables(out);
		rasterPmaMode = pmaTextures ? 1 : plan.snapshot.pmaColors ? 2 : 0;
		white = -1;
		scissorOffset = -1;
		scissorPathOffset = -1;
		out.retireMarkers(false);
	}

	private int endSection (int start, int main, int markerStart, int runCount) {
		CommandWriter out = commands;
		out.refreshArenas();
		compiled = false;
		out.sections.add(start, main, out.commandsSize, markerStart, out.markerCount - markerStart, runCount);
		return out.sections.size / SECTION_SIZE - 1;
	}

	/** Begins the main pass on the host target. */
	private void hostPass () {
		RenderPlan plan = this.plan;
		int x = plan.viewportX, y = plan.viewportY, width = plan.viewportWidth, height = plan.viewportHeight;
		int p = commands.command(PASS_BEGIN);
		int[] c = commands.commands;
		c[p + PASS_TARGET] = TARGET_HOST;
		c[p + PASS_LOAD] = LOAD;
		c[p + PASS_REGION] = x;
		c[p + PASS_REGION + 1] = y;
		c[p + PASS_REGION + 2] = width;
		c[p + PASS_REGION + 3] = height;
		passContext(SCISSOR_HOST | VIEWPORT_HOST, x, y, width, height, 0, 0);
	}

	/** The white color pair, appended once per section. */
	private int white () {
		if (white == -1) white = commands.colors(1, 1, 1, 1, 0, 0, 0);
		return white;
	}

	/** Walks the entries, not the plan's streams, which cull scopes without a viewport. */
	private void drawOrder () {
		RenderPlan plan = this.plan;
		RenderSnapshot snapshot = plan.snapshot;
		CommandWriter out = commands;
		hostPass();
		SkeletonClipper clipper = this.clipper;
		boolean pathClips = this.pathClips;
		int[] entries = snapshot.entries, scopes = snapshot.scopes.items;
		float[] geometry = snapshot.geometry;
		Object[] objects = snapshot.objects;
		for (int e = plan.entryStart, n = plan.entryEnd; e < n; e += ENTRY_SIZE) {
			switch (entries[e]) {
			case RASTER -> {
				clipGroup(entries[e + ENTRY_CLIP], entries[e + ENTRY_BLEND]);
				int scissor = entries[e + ENTRY_SCISSOR];
				if (pathClips) {
					pushClipPaths(scissor);
					scissor = -1;
				}
				raster(e, scissor);
			}
			case VECTOR -> {
				int job = entries[e + ENTRY_CLIP], blend = entries[e + ENTRY_BLEND];
				if (job != -1 && ((entries[e + ENTRY_FLAGS] & VECTOR_FLAG_BLENDS) != 0 || (blend != BLEND_NORMAL
					&& blend != BLEND_ADDITIVE && ((ShapeAttachment)objects[entries[e + ENTRY_OBJECT]]).getStyles().size > 1)))
					styleRuns(e, job);
				else {
					clipGroup(job, blend);
					pushClipPaths(entries[e + ENTRY_SCISSOR]); // Without clip paths, shapes under scissors aren't recorded.
					paths.shape(snapshot, e, memberBlend);
				}
			}
			case POLYGON_CLIP -> {
				if (pathClips) {
					popClipPath();
					if (entries[e + ENTRY_COUNT] < 6) break; // SkeletonClipper ignores clips under 3 points.
					polygonEntry = e;
					polygonPath = -1;
				} else {
					clipper.clipStart((ClippingAttachment)objects[entries[e + ENTRY_OBJECT]], geometry, entries[e + ENTRY_OFFSET],
						entries[e + ENTRY_COUNT]);
					polygonClipStarted(e);
				}
			}
			case POLYGON_CLIP_END -> {
				if (pathClips) {
					popClipPath();
					polygonEntry = -1;
				} else
					clipper.clipEnd();
			}
			case SCOPE -> {
				clipGroup(-1, BLEND_NORMAL);
				int scope = entries[e + ENTRY_SCOPE], color = scopes[scope + SCOPE_COLOR];
				float a = geometry[color + 3], scale = snapshot.pmaColors || a == 0 ? 1 : 1 / a;
				int pair = commands.colors(geometry[color] * scale, geometry[color + 1] * scale, geometry[color + 2] * scale, a,
					geometry[color + 4] * scale, geometry[color + 5] * scale, geometry[color + 6] * scale);
				int blend = scopes[scope + SCOPE_BLEND], amount = blend >= BLEND_DARKER_COLOR ? scopes[scope + SCOPE_AMOUNT] : 255;
				groupBegin(snapshot.scopeBounds.items, scope / SCOPE_SIZE << 2, pair, blend, amount);
			}
			case SCOPE_END -> {
				clipGroup(-1, BLEND_NORMAL);
				groupEnd(scopes[entries[e + ENTRY_SCOPE] + SCOPE_CLIP]);
			}
			case SEPARATOR -> {
				clipGroup(-1, BLEND_NORMAL);
				popClipPaths();
				int marker = out.markerCount;
				plan.marker(out.marker(), e);
				int r = out.command(RUN_END);
				out.commands[r + RUN_MARKER] = marker;
			}
			}
		}
		clipGroup(-1, BLEND_NORMAL);
		popClipPaths();
		polygonEntry = -1;
		clipper.clipEnd();
		int r = out.command(RUN_END);
		out.commands[r + RUN_MARKER] = -1;
		out.command(PASS_END);
	}

	/** Draws a clipped shape's shown styles in clip groups with their blends, grouped as draws are: a run of normal or additive
	 * styles shares one, other blends get one per style. */
	private void styleRuns (int e, int job) {
		RenderSnapshot snapshot = plan.snapshot;
		int[] entries = snapshot.entries;
		float[] geometry = snapshot.geometry;
		var shape = (ShapeAttachment)snapshot.objects[entries[e + ENTRY_OBJECT]];
		int blends = PathEmitter.styleBlends(entries, e, shape), entryBlend = entries[e + ENTRY_BLEND];
		int blockOffset = entries[e + ENTRY_BLOCK];
		float[] block = geometry;
		if (blockOffset == -1) {
			block = shape.getSetupBlock();
			blockOffset = 0;
		}
		Style[] styles = shape.getStyles().items;
		for (int i = 0, n = shape.getStyles().size; i < n;) {
			if (hidden(styles[i], block, blockOffset)) {
				i++;
				continue;
			}
			int blend = blends == -1 ? entryBlend : (int)geometry[blends + i], end = i + 1;
			if (blend == BLEND_NORMAL || blend == BLEND_ADDITIVE) {
				for (; end < n; end++)
					if (!hidden(styles[end], block, blockOffset) && (blends == -1 ? entryBlend : (int)geometry[blends + end]) != blend)
						break;
			}
			clipGroup(job, blend);
			pushClipPaths(entries[e + ENTRY_SCISSOR]);
			paths.shape(snapshot, e, memberBlend, i, end);
			i = end;
		}
	}

	/** Opens or closes the GROUP_BEGIN/GROUP_END that clips an entry to its clip job, -1 for none. */
	private void clipGroup (int job, int blend) {
		if (job != -1 && blend == BLEND_ADDITIVE && plan.snapshot.pmaColors) blend = BLEND_NORMAL;
		if (job == clipGroupJob && (job == -1 || (blend == clipGroupBlend && (blend == BLEND_NORMAL || blend == BLEND_ADDITIVE))))
			return;
		if (clipGroupJob != -1) groupEnd(clipGroupJob);
		clipGroupJob = job;
		clipGroupBlend = blend;
		memberBlend = -1;
		if (job == -1) return;
		groupBegin(plan.snapshot.groupBounds.items, plan.snapshot.clips.items[job + CLIP_GROUP] << 2, white(), blend, 255);
		memberBlend = blend == BLEND_ADDITIVE ? BLEND_ADDITIVE : BLEND_NORMAL;
	}

	private void groupBegin (float[] bounds, int offset, int color, int blend, int amount) {
		popClipPaths();
		CommandWriter out = commands;
		int b = out.values(4);
		System.arraycopy(bounds, offset, out.values, b, 4);
		int g = out.command(GROUP_BEGIN);
		int[] c = out.commands;
		c[g + GROUP_BOUNDS] = b;
		c[g + GROUP_COLOR] = color;
		c[g + GROUP_BLEND] = blend;
		c[g + GROUP_AMOUNT] = amount;
		int depth = groupDepth;
		if (groupBounds.length == depth) {
			groupBounds = grow(groupBounds, depth, 1);
			groupReach = grow(groupReach, depth, 1);
		}
		groupBounds[depth] = b;
		if (paths != null) groupReach[depth] = paths.beginGroup();
		groupDepth = depth + 1;
	}

	private void groupEnd (int clip) {
		popClipPaths();
		RenderSnapshot snapshot = plan.snapshot;
		CommandWriter out = commands;
		int[] clips = snapshot.clips.items, entries = snapshot.entries;
		Object[] objects = snapshot.objects;
		for (; clip != -1; clip = clips[clip + CLIP_PARENT]) {
			boolean inverse = clips[clip + CLIP_INVERSE] != 0, luminance = clips[clip + CLIP_LUMINANCE] != 0;
			int g = out.command(GROUP_CLIP), sources = out.commandsSize, count = 0, remap = clips[clip + CLIP_REMAP];
			if (remap != -1) {
				int v = out.values(2);
				clipRemap(snapshot.geometry, remap, out.values, v);
				remap = v;
			}
			for (int e = clips[clip + CLIP_ENTRY], end = e + clips[clip + CLIP_COUNT] * ENTRY_SIZE; e < end; e += ENTRY_SIZE) {
				if (objects[entries[e + ENTRY_OBJECT]] instanceof ShapeAttachment) {
					int fills = paths.coverage(snapshot, e, inverse, luminance);
					if (fills == -1) { // A clip missing content hides the group.
						out.commandsSize = sources;
						inverse = luminance = false;
						remap = -1;
						count = 0;
						break;
					}
					count += fills;
				} else {
					int state = rasterState(BLEND_NORMAL, 0, -1, -1), start = out.commandsSize;
					sourceColors(e);
					rasterDraw(state, entries, e, source.color, source.darkColor);
					count += (out.commandsSize - start) / DRAW_SIZE; // Split over maxRasterVertices.
				}
			}
			int[] c = out.commands;
			c[g + GROUP_CLIP_INVERSE] = inverse ? 1 : 0;
			c[g + GROUP_CLIP_COUNT] = count;
			c[g + GROUP_CLIP_LUMINANCE] = luminance ? 1 : 0;
			c[g + GROUP_CLIP_REMAP] = remap;
		}
		out.command(GROUP_END);
		// Canvases may clip to the bounds: pad for antialiasing and feather blur.
		int depth = --groupDepth, b = groupBounds[depth];
		if (paths == null) return;
		float pad = paths.endGroup(groupReach[depth]) + paths.pixelSize();
		float[] values = out.values;
		values[b] -= pad;
		values[b + 1] -= pad;
		values[b + 2] += pad;
		values[b + 3] += pad;
	}

	/** Pushes the scissor's clip path, then the polygon's. Clip paths nest inside groups and runs. */
	private void pushClipPaths (int scissor) {
		if (scissor != scissorPushed) {
			popClipPaths();
			if (scissor != -1) {
				if (scissor != scissorPathOffset) {
					scissorPathOffset = scissor;
					scissorPath = scissorPath(scissor);
				}
				int c = commands.command(CLIP_PATH_PUSH);
				commands.commands[c + CLIP_PATH_PATH] = scissorPath;
				scissorPushed = scissor;
			}
		}
		pushClipPath();
	}

	/** Writes a scissor's world rectangle as a path: the bounds of its two corners. */
	private int scissorPath (int scissor) {
		float[] g = plan.snapshot.geometry;
		float x1 = Math.min(g[scissor], g[scissor + 2]), y1 = Math.min(g[scissor + 1], g[scissor + 3]);
		float x2 = Math.max(g[scissor], g[scissor + 2]), y2 = Math.max(g[scissor + 1], g[scissor + 3]);
		CommandWriter out = commands;
		int path = out.values(11);
		float[] values = out.values;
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

	private void pushClipPath () {
		if (polygonEntry == -1 || clipPathPushed) return;
		RenderSnapshot snapshot = plan.snapshot;
		CommandWriter out = commands;
		int[] entries = snapshot.entries;
		if (polygonPath == -1) {
			int count = entries[polygonEntry + ENTRY_COUNT];
			int path = out.values(3 + count);
			float[] values = out.values;
			values[path] = 1;
			values[path + 1] = PATH_LINES;
			values[path + 2] = count >> 1;
			System.arraycopy(snapshot.geometry, entries[polygonEntry + ENTRY_OFFSET], values, path + 3, count);
			polygonPath = path;
		}
		int c = out.command(CLIP_PATH_PUSH);
		out.commands[c + CLIP_PATH_PATH] = polygonPath;
		out.commands[c + CLIP_PATH_INVERSE] = ((ClippingAttachment)snapshot.objects[entries[polygonEntry + ENTRY_OBJECT]])
			.getInverse() ? 1 : 0;
		clipPathPushed = true;
	}

	private void popClipPath () {
		if (!clipPathPushed) return;
		commands.command(CLIP_PATH_POP);
		clipPathPushed = false;
	}

	private void popClipPaths () {
		popClipPath();
		if (scissorPushed == -1) return;
		commands.command(CLIP_PATH_POP);
		scissorPushed = -1;
	}

	private void resolveGroupClips (SlabEmitter vector) {
		RenderPlan plan = this.plan;
		ResourceWriter resources = this.resources;
		for (int i = 0, job; (job = vector.groupClipJob(i)) != -1; i++) {
			int page = resources.clipPage(plan.clipPage(job));
			vector.groupClip(i, page, plan.clipX(job), plan.clipY(job), resources.width(page), resources.height(page));
		}
	}

	private void keepClipPages () {
		RenderPlan plan = this.plan;
		ResourceWriter resources = this.resources;
		int count = plan.clipPages.size / CLIP_PAGE_SIZE;
		int[] limits = clipPageLimits = size(clipPageLimits, count << 1);
		for (int i = 0; i < count; i++) {
			int id = resources.clipPage(i);
			limits[i << 1] = resources.width(id);
			limits[(i << 1) + 1] = resources.height(id);
		}
		plan.keepClipPages(limits);
	}

	private void tables (CommandWriter out) {
		RenderPlan plan = this.plan;
		RenderSnapshot snapshot = plan.snapshot;
		geometryObject = out.object(snapshot.geometry);
		int first = plan.entryStart, last = plan.entryEnd - ENTRY_SIZE;
		while (first <= last && !rasterTables(snapshot, first))
			first += ENTRY_SIZE;
		if (first > last) return;
		while (!rasterTables(snapshot, last))
			last -= ENTRY_SIZE;
		int[] entries = snapshot.entries;
		int objects = entries[first + ENTRY_OBJECT], uvs = entries[first + ENTRY_UVS];
		objectsStart = out.objects(snapshot.objects, objects, entries[last + ENTRY_OBJECT] + 2) - objects;
		uvsStart = out.objects(snapshot.uvs, uvs, entries[last + ENTRY_UVS] + 1) - uvs;
		indicesStart = out.objects(snapshot.indices, uvs, entries[last + ENTRY_UVS] + 1) - uvs; // An index array per UV array.
	}

	private void markers (RenderPlan plan) {
		CommandWriter out = commands;
		ResourceWriter resources = this.resources;
		Marker[] markers = plan.markers.items;
		for (int i = 0, n = plan.markerCount; i < n; i++) {
			Marker marker = out.marker();
			marker.set(markers[i]);
			int job = plan.alias(marker.groupClipJob);
			if (job < 0) continue;
			int id = resources.clipPage(plan.clipPage(job));
			marker.groupClipId = job / CLIP_SIZE;
			marker.groupClipResource = id;
			float scaleX = 1f / resources.width(id), scaleY = 1f / resources.height(id);
			marker.groupClipScaleX = scaleX;
			marker.groupClipScaleY = scaleY;
			marker.groupClipOffsetX = -plan.clipX(job) * scaleX;
			marker.groupClipOffsetY = -plan.clipY(job) * scaleY;
			int[] bounds = plan.clipBounds;
			marker.groupClipBounds.set(bounds[job], bounds[job + 1], bounds[job + 2], bounds[job + 3]);
		}
	}

	private void passContext (int state, int x, int y, int width, int height, int targetX, int targetY) {
		passState = state;
		passX = x;
		passY = y;
		passWidth = width;
		passHeight = height;
		this.targetX = targetX;
		this.targetY = targetY;
		rasterState = -1;
		rasterUniforms = -1;
		compositeState = -1;
	}

	private void clipPasses () {
		RenderPlan plan = this.plan;
		CommandWriter out = commands;
		ResourceWriter resources = this.resources;
		int[] jobs = plan.snapshot.clips.items, bounds = plan.clipBounds, regions = plan.clipRegions;
		int target = -1, pass = -1;
		for (int job = plan.clipStart, n = plan.clipEnd; job < n; job += CLIP_SIZE) {
			if (!plan.produced(job)) continue;
			int bw = bounds[job + 2], bh = bounds[job + 3], fw = bw + BORDER * 2, fh = bh + BORDER * 2;
			int r = job / CLIP_SIZE * 3, ax = regions[r + 1], ay = regions[r + 2];
			int page = resources.clipPage(plan.clipPage(job));
			if (page != target) {
				if (pass != -1) out.command(PASS_END);
				target = page;
				pass = out.passBegin(page, ax, ay, fw, fh, true);
			} else
				out.passRegion(pass, ax, ay, fw, fh);
			passContext(SCISSOR_RECT | CULL_OFF | STENCIL_OFF, plan.viewportX - plan.clipX(job), plan.viewportY - plan.clipY(job),
				plan.viewportWidth, plan.viewportHeight, 0, 0);
			out.clearRegion(ax, ay, fw, fh, clipBackground(job));
			clipSources(job, ax + BORDER, ay + BORDER, bw, bh);
			if (plan.clipPartial[job / CLIP_SIZE]) out.clearRegion(ax, ay, fw, fh, 0);
			int parent = plan.alias(jobs[job + CLIP_PARENT]);
			if (parent != -1) multiplyClip(job, parent);
		}
		if (pass != -1) out.command(PASS_END);
	}

	/** Returns the job's background: its remapped coverage where no source draws. Sets {@link #clipMap} to its
	 * {@link RenderCommands#UNIFORM_CLIP_MAP}. */
	private float clipBackground (int job) {
		RenderSnapshot snapshot = plan.snapshot;
		int[] jobs = snapshot.clips.items;
		int inverse = jobs[job + CLIP_INVERSE], remap = jobs[job + CLIP_REMAP];
		float[] map = clipMap;
		map[3] = inverse + (jobs[job + CLIP_LUMINANCE] << 1);
		if (remap == -1) {
			map[0] = map[1] = map[2] = 0;
			return inverse;
		}
		clipRemap(snapshot.geometry, remap, map, 0);
		return map[2] = Math.min(Math.max((inverse - map[0]) / map[1] + 0.5f, 0), 1);
	}

	/** Draws a clip job's sources in order, scissored to a rect of the job's region. */
	private void clipSources (int job, int scissorX, int scissorY, int scissorWidth, int scissorHeight) {
		RenderPlan plan = this.plan;
		RenderSnapshot snapshot = plan.snapshot;
		CommandWriter out = commands;
		int[] jobs = snapshot.clips.items, entries = snapshot.entries;
		Object[] objects = snapshot.objects;
		float[] map = clipMap;
		boolean inverse = jobs[job + CLIP_INVERSE] != 0, luminance = jobs[job + CLIP_LUMINANCE] != 0, remap = map[1] != 0;
		int blend = inverse && !luminance && !remap ? BLEND_COVERAGE_INVERSE : BLEND_COVERAGE;
		int coverage = luminance ? inverse ? 3 : 2 : 1, state = -1, boundary = plan.clipCoverage[job / CLIP_SIZE];
		boolean run = false;
		for (int e = jobs[job + CLIP_ENTRY], end = e + jobs[job + CLIP_COUNT] * ENTRY_SIZE; e < end; e += ENTRY_SIZE) {
			if (objects[entries[e + ENTRY_OBJECT]] instanceof ShapeAttachment) {
				if (!run) {
					run = true;
					vector.emitBoundary(out, resources, boundary++, blend, coverage, remap ? map : null, passState, passX, passY,
						passWidth, passHeight, scissorX, scissorY, scissorWidth, scissorHeight);
				}
				continue;
			}
			run = false;
			if (state == -1) {
				int u = out.uniforms(plan.combined.val);
				out.viewport(u, passX, passY, passWidth, passHeight);
				out.vec4(u + UNIFORM_CLIP_MAP, map[0], map[1], map[2], map[3]);
				out.values[u + UNIFORM_FLAGS] = rasterPmaMode;
				state = out.state(PROGRAM_COVERAGE, 0, blend, passState, passX, passY, passWidth, passHeight, u);
				out.scissor(state, scissorX, scissorY, scissorWidth, scissorHeight);
			}
			sourceColors(e);
			rasterDraw(state, entries, e, source.color, source.darkColor);
		}
	}

	/** Sets {@link #source}'s colors to a CLIP_SOURCE entry's, tinted. */
	private void sourceColors (int e) {
		RenderSnapshot snapshot = plan.snapshot;
		int color = snapshot.entries[e + ENTRY_COLOR], tint = snapshot.entries[e + ENTRY_TINT];
		Vertices vertices = source;
		vertices.color = snapshot.colors[color];
		vertices.darkColor = snapshot.darkColors[color];
		if (tint != -1) {
			vertices.pmaColors = snapshot.pmaColors;
			vertices.tint(snapshot.geometry, tint);
		}
	}

	private void multiplyClip (int job, int parent) {
		RenderPlan plan = this.plan;
		int[] bounds = plan.clipBounds;
		int bx = Math.max(bounds[job], bounds[parent]), by = Math.max(bounds[job + 1], bounds[parent + 1]);
		int bw = Math.min(bounds[job] + bounds[job + 2], bounds[parent] + bounds[parent + 2]) - bx;
		int bh = Math.min(bounds[job + 1] + bounds[job + 3], bounds[parent + 1] + bounds[parent + 3]) - by;
		if (bw <= 0 || bh <= 0) return;
		CommandWriter out = commands;
		int page = resources.clipPage(plan.clipPage(parent));
		int u = out.uniforms(plan.combined.val);
		out.viewport(u, passX, passY, passWidth, passHeight);
		out.values[u + UNIFORM_FLAGS] = 1; // As is: RGBA pages hold coverage in red, premultiplying would scale it by alpha.
		int d = compositeDraw(-1, u, 0, BLEND_MULTIPLY_DST, SCISSOR_OFF | CULL_OFF | STENCIL_OFF, bx, by, bw, bh,
			plan.clipX(parent), plan.clipY(parent), resources.width(page), resources.height(page), plan.clipX(job), plan.clipY(job));
		if (d == -1) return;
		int[] c = out.commands;
		c[d + DRAW_TEXTURE] = page;
		c[d + QUAD_COLOR] = white();
	}

	private void scopePasses () {
		RenderPlan plan = this.plan;
		int pageCount = plan.scopePages.size / SCOPE_PAGE_SIZE;
		if (pageBuffers.length < pageCount) {
			pageBuffers = new int[pageCount];
			pageLeft = new int[pageCount];
		}
		int[] order = plan.pageOrder.items;
		for (int i = 0, n = plan.pageOrder.size; i < n; i++)
			pagePasses(order[i]);
	}

	/** Draws each scope up to its next special composite, copies those backdrops, and resumes. */
	private void pagePasses (int p) {
		RenderPlan plan = this.plan;
		CommandWriter out = commands;
		int[] ranges = plan.scopeRanges, draws = plan.draws, entries = plan.snapshot.entries, pages = plan.scopePages.items;
		int[] scopes = plan.pageScopes;
		int from = plan.pageStarts[p], to = plan.pageStarts[p + 1];
		int width = pages[p * SCOPE_PAGE_SIZE + SCOPE_PAGE_WIDTH], height = pages[p * SCOPE_PAGE_SIZE + SCOPE_PAGE_HEIGHT];
		int page = resources.obtainBuffer(width, height, false);
		pageBuffers[p] = page;
		pageLeft[p] = to - from;
		for (int i = from; i < to; i++) {
			int index = scopes[i] / SCOPE_SIZE;
			scopeCursors[index] = ranges[index << 1];
			scopeClips[index] = -1;
			scopeScissors[index] = -1;
		}
		IntArray pending = pendingScopes;
		for (boolean first = true;; first = false) {
			if (first) {
				out.passBegin(page, 0, 0, width, height, false);
				out.clearRegion(0, 0, width, height, 0);
			} else
				resumePass(page, width, height);
			pending.clear();
			for (int i = from; i < to; i++) {
				int scope = scopes[i], index = scope / SCOPE_SIZE, cursor = scopeCursors[index], end = ranges[(index << 1) + 1];
				if (cursor >= end) continue;
				scopeContext(scope);
				if (scopeClips[index] != -1) startClip(scopeClips[index]);
				if (!first) composite(entries[draws[cursor++] + ENTRY_SCOPE], scope); // Its backdrop was just copied.
				cursor = scopeCursors[index] = stream(cursor, end, scope);
				clipper.clipEnd();
				out.unclamp();
				if (cursor < end) pending.add(scope);
			}
			out.command(PASS_END);
			releaseBackdrops();
			if (pending.size == 0) break;
			backdropPasses();
		}
	}

	private void resumePass (int target, int width, int height) {
		int p = commands.command(PASS_BEGIN);
		int[] c = commands.commands;
		c[p + PASS_TARGET] = target;
		c[p + PASS_LOAD] = LOAD; // Not passBegin's keep, which would also load a pooled id's first pass.
		c[p + PASS_REGION + 2] = width;
		c[p + PASS_REGION + 3] = height;
	}

	private boolean special (int[] entries, int e) {
		return e >= 0 && entries[e] == SCOPE_END && plan.scopeBlends[entries[e + ENTRY_SCOPE] / SCOPE_SIZE] >= BLEND_DARKER_COLOR;
	}

	/** A backdrop has its layer's rect on a buffer of its layer's size: the composite samples both with one set of coordinates. */
	private void backdropPasses () {
		RenderPlan plan = this.plan;
		CommandWriter out = commands;
		ResourceWriter resources = this.resources;
		int[] pending = pendingScopes.items, bounds = plan.scopeBounds, regions = plan.scopeRegions, draws = plan.draws,
			entries = plan.snapshot.entries;
		for (int i = 0, n = pendingScopes.size; i < n; i++) {
			if (pending[i] == -1) continue;
			int layerPage = regions[entries[draws[scopeCursors[pending[i] / SCOPE_SIZE]] + ENTRY_SCOPE] / SCOPE_SIZE * 3];
			int layerBuffer = pageBuffers[layerPage], p = layerPage * SCOPE_PAGE_SIZE;
			int backdrop = resources.obtainBuffer(resources.width(layerBuffer), resources.height(layerBuffer), true);
			backdropPages.add(backdrop);
			int width = plan.scopePages.items[p + SCOPE_PAGE_WIDTH], height = plan.scopePages.items[p + SCOPE_PAGE_HEIGHT];
			out.passBegin(backdrop, 0, 0, width, height, false);
			out.clearRegion(0, 0, width, height, 0);
			for (int j = i; j < n; j++) {
				int target = pending[j];
				if (target == -1) continue;
				int layer = entries[draws[scopeCursors[target / SCOPE_SIZE]] + ENTRY_SCOPE], r = layer / SCOPE_SIZE * 3;
				if (regions[r] != layerPage) continue;
				pending[j] = -1;
				scopeBackdrops[layer / SCOPE_SIZE] = backdrop;
				int bx = bounds[layer], by = bounds[layer + 1], bw = bounds[layer + 2], bh = bounds[layer + 3];
				int x = regions[r + 1], y = regions[r + 2], targetBuffer = buffer(target);
				passContext(SCISSOR_OFF | STENCIL_OFF, plan.viewportX - bx + x, plan.viewportY - by + y, plan.viewportWidth,
					plan.viewportHeight, bx - x, by - y);
				out.clamp(x, y, bw + 1, bh + 1);
				int u = out.uniforms(plan.combined.val);
				out.viewport(u, passX, passY, passWidth, passHeight);
				out.values[u + UNIFORM_FLAGS] = 1;
				int d = compositeDraw(-1, u, 0, BLEND_COMPOSITE, passState, bx, by, bw, bh, plan.scopeX(target), plan.scopeY(target),
					resources.width(targetBuffer), resources.height(targetBuffer), targetX, targetY);
				if (d != -1) {
					int[] c = out.commands;
					c[d + DRAW_TEXTURE] = targetBuffer;
					c[d + QUAD_COLOR] = white();
				}
				out.unclamp();
			}
			out.command(PASS_END);
		}
	}

	private void releaseBackdrops () {
		IntArray pages = backdropPages;
		for (int i = 0, n = pages.size; i < n; i++)
			resources.freeBuffer(pages.items[i], millis, false);
		pages.clear();
	}

	private void scopeContext (int scope) {
		RenderPlan plan = this.plan;
		int[] bounds = plan.scopeBounds, regions = plan.scopeRegions;
		int originX = plan.scopeX(scope), originY = plan.scopeY(scope), r = scope / SCOPE_SIZE * 3;
		passContext(SCISSOR_OFF | STENCIL_OFF, plan.viewportX - originX, plan.viewportY - originY, plan.viewportWidth,
			plan.viewportHeight, originX, originY);
		commands.clamp(regions[r + 1], regions[r + 2], bounds[scope + 2] + 1, bounds[scope + 3] + 1); // With the guard texel.
	}

	private int buffer (int scope) {
		return pageBuffers[plan.scopeRegions[scope / SCOPE_SIZE * 3]];
	}

	private void startClip (int e) {
		RenderSnapshot snapshot = plan.snapshot;
		int[] entries = snapshot.entries;
		clipper.clipStart((ClippingAttachment)snapshot.objects[entries[e + ENTRY_OBJECT]], snapshot.geometry,
			entries[e + ENTRY_OFFSET], entries[e + ENTRY_COUNT]);
	}

	private void mainPass (int markerStart) {
		RenderPlan plan = this.plan;
		CommandWriter out = commands;
		hostPass();
		int[] runs = plan.runs.items;
		for (int run = 0, n = plan.runCount(), markers = plan.markerCount; run < n; run++) {
			stream(runs[run << 1], runs[(run << 1) + 1], -1);
			int e = out.command(RUN_END);
			out.commands[e + RUN_MARKER] = run < markers ? markerStart + run : -1;
		}
		clipper.clipEnd();
		out.command(PASS_END);
	}

	/** A scope's stream stops before a special composite, keeping its polygon clip and vector scissor to resume.
	 * @return Where it stopped, else {@code to}. */
	private int stream (int from, int to, int targetScope) {
		RenderSnapshot snapshot = plan.snapshot;
		SkeletonClipper clipper = this.clipper;
		int[] entries = snapshot.entries, draws = plan.draws;
		float[] geometry = snapshot.geometry;
		Object[] objects = snapshot.objects;
		boolean scope = targetScope != -1;
		int index = targetScope / SCOPE_SIZE, d = from;
		int vectorScissor = scope ? scopeScissors[index] : -1; // A boundary's vector content shares its scissor.
		for (; d < to; d++) {
			int e = draws[d];
			if (scope && special(entries, e)) break;
			if (e < 0) {
				if (vectorScissor == -1) {
					vector.emitBoundary(commands, resources, ~e, -1, 0, null, passState, passX, passY, passWidth, passHeight, //
						0, 0, 0, 0);
				} else {
					int[] rect = scissorRect(vectorScissor);
					vector.emitBoundary(commands, resources, ~e, -1, 0, null, scissorFlags(passState), passX, passY, passWidth,
						passHeight, rect[0] - targetX, rect[1] - targetY, rect[2], rect[3]);
				}
				continue;
			}
			switch (entries[e]) {
			case POLYGON_CLIP -> {
				clipper.clipStart((ClippingAttachment)objects[entries[e + ENTRY_OBJECT]], geometry, entries[e + ENTRY_OFFSET],
					entries[e + ENTRY_COUNT]);
				polygonClipStarted(e);
				if (scope) scopeClips[index] = e;
			}
			case POLYGON_CLIP_END -> {
				clipper.clipEnd();
				if (scope) scopeClips[index] = -1;
			}
			case VECTOR -> vectorScissor = entries[e + ENTRY_SCISSOR];
			case SCOPE_END -> composite(entries[e + ENTRY_SCOPE], targetScope);
			case RASTER -> raster(e, entries[e + ENTRY_SCISSOR]);
			default -> throw new IllegalStateException("Unexpected entry type: " + entries[e]);
			}
		}
		if (scope) scopeScissors[index] = vectorScissor;
		return d;
	}

	/** @param scissor The {@link RenderSnapshot#ENTRY_SCISSOR} to scissor the draw state to, or -1. */
	private void raster (int e, int scissor) {
		RenderSnapshot snapshot = plan.snapshot;
		int[] entries = snapshot.entries;
		int blend = entries[e + ENTRY_BLEND];
		boolean pmaAdd = blend == BLEND_ADDITIVE && snapshot.pmaColors;
		if (pmaAdd) blend = BLEND_NORMAL;
		if (memberBlend != -1) blend = memberBlend;
		int preblend = CommandWriter.preblend(blend);
		int color = entries[e + ENTRY_COLOR], light = snapshot.colors[color], dark = snapshot.darkColors[color];
		Vertices vertices = source;
		int tint = entries[e + ENTRY_TINT];
		if (tint != -1 || pmaAdd) {
			vertices.color = light;
			vertices.darkColor = dark;
			vertices.pmaColors = snapshot.pmaColors;
			if (tint != -1) vertices.tint(snapshot.geometry, tint);
			if (pmaAdd) vertices.additive(); // After the tint, whose add term scales by alpha.
			light = vertices.color;
			dark = vertices.darkColor;
		}
		SkeletonClipper clipper = this.clipper;
		boolean partial = false;
		if (clipper.isClipping()) {
			arrays(e, vertices);
			Visibility visibility = clipper.visibility(vertices.positions, vertices.positionOffset, vertices.vertexCount);
			if (visibility == Visibility.hidden) return;
			partial = visibility == Visibility.partial;
		}
		int state = rasterState(blend, preblend, buffered ? plan.alias(entries[e + ENTRY_CLIP]) : -1, scissor);
		if (partial)
			clipped(state, e, light, dark);
		else
			rasterDraw(state, entries, e, light, dark);
	}

	private void rasterDraw (int state, int[] entries, int e, int light, int dark) {
		if (entries[e + ENTRY_COUNT] > maxRasterFloats) // Out of line, keeping this method small enough to inline.
			splitDraw(state, entries, e, 0, entries[e + ENTRY_INDEX_COUNT], light, dark);
		else
			sourceDraw(state, entries, e, 0, entries[e + ENTRY_INDEX_COUNT], light, dark);
	}

	/** Draws an index range of the entry's source arrays. */
	private void sourceDraw (int state, int[] entries, int e, int indexOffset, int indexCount, int light, int dark) {
		CommandWriter out = commands;
		int d = out.commandsSize;
		int[] c = out.commands;
		if (c.length < d + DRAW_SIZE) out.commands = c = grow(c, d, DRAW_SIZE);
		out.commandsSize = d + DRAW_SIZE;
		c[d] = DRAW;
		c[d + DRAW_STATE] = state;
		c[d + DRAW_TEXTURE] = ~(objectsStart + entries[e + ENTRY_OBJECT] + 1);
		c[d + DRAW_GEOMETRY] = GEOMETRY_RASTER;
		c[d + RASTER_POSITIONS] = geometryObject;
		c[d + RASTER_POSITION_OFFSET] = entries[e + ENTRY_OFFSET];
		c[d + RASTER_UVS] = uvsStart + entries[e + ENTRY_UVS];
		c[d + RASTER_UV_OFFSET] = 0;
		c[d + RASTER_INDICES] = indicesStart + entries[e + ENTRY_UVS];
		c[d + RASTER_INDEX_OFFSET] = indexOffset;
		c[d + RASTER_INDEX_COUNT] = indexCount;
		c[d + RASTER_VERTEX_COUNT] = entries[e + ENTRY_COUNT] >> 1;
		c[d + RASTER_LIGHT] = light;
		c[d + RASTER_DARK] = dark;
		c[d + DRAW_ORDER] = entries[e + ENTRY_DRAW_ORDER];
	}

	/** Copies an index range of the entry's source arrays into draws that fit maxRasterVertices. */
	private void splitDraw (int state, int[] entries, int e, int indexOffset, int indexCount, int light, int dark) {
		RenderSnapshot snapshot = plan.snapshot;
		short[] source = snapshot.indices[entries[e + ENTRY_UVS]];
		int[] indices = sourceIndices.setSize(indexCount);
		for (int i = 0; i < indexCount; i++)
			indices[i] = source[indexOffset + i] & 0xffff;
		split(state, e, snapshot.geometry, entries[e + ENTRY_OFFSET], snapshot.uvs[entries[e + ENTRY_UVS]], indices, indexCount,
			entries[e + ENTRY_COUNT] >> 1, light, dark);
	}

	/** Clips the triangles in chunks whose worst case output fits maxRasterVertices. A run of chunks the clip leaves whole draws
	 * from the source when it has at least as many indices as the source has vertices, so it transfers no more than its copy. */
	private void clipped (int state, int e, int light, int dark) {
		Vertices vertices = source;
		SkeletonClipper clipper = this.clipper;
		int indexCount = vertices.indexCount, vertexCount = vertices.vertexCount, max = maxRasterVertices;
		int sourceRun = vertexCount <= max ? vertexCount : Integer.MAX_VALUE; // The run length drawn from the source.
		cpuClipped(e, indexCount);
		int chunk = Vertices.clipChunk(clipper, max);
		CommandWriter out = commands;
		FloatArray positions = out.clipPositions, uvs = out.clipUvs;
		ShortArray indices = out.clipIndices;
		int[] entries = plan.snapshot.entries;
		boolean wide = clipper.maxClippedVertices() > max; // A triangle's output may not fit: clip to int indices, then split.
		FloatArray splitPositions = this.splitPositions, splitUvs = this.splitUvs;
		IntArray splitIndices = this.splitIndices;
		int run = -1, runV = 0, runT = 0; // The unclipped run's first index and arena offsets.
		for (int i = 0; i < indexCount; i += chunk) {
			int count = Math.min(chunk, indexCount - i), v = positions.size, t = indices.size;
			boolean clipping;
			if (wide) {
				splitPositions.size = 0;
				splitUvs.size = 0;
				splitIndices.size = 0;
				clipping = clipper.clipTriangles(vertices.positions, vertices.positionOffset, vertices.indices, i, count,
					vertices.uvs, vertices.uvOffset, splitPositions, splitUvs, splitIndices);
			} else {
				clipping = clipper.clipTriangles(vertices.positions, vertices.positionOffset, vertices.indices, i, count,
					vertices.uvs, vertices.uvOffset, positions, uvs, indices);
			}
			if (!clipping) { // Unless wide, the arenas end with a de-indexed copy.
				if (run == -1) {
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
			if (run != -1) {
				unclippedRun(state, entries, e, run, i, runV, runT, chunk, sourceRun, wide, light, dark);
				run = -1;
			}
			if (wide) {
				if (splitIndices.size > 0) {
					split(state, e, splitPositions.items, 0, splitUvs.items, splitIndices.items, splitIndices.size,
						splitPositions.size >> 1, light, dark);
				}
			} else if (indices.size > t) //
				copiedDraw(state, e, v, t, (positions.size - v) >> 1, indices.size - t, light, dark);
		}
		if (run != -1) unclippedRun(state, entries, e, run, indexCount, runV, runT, chunk, sourceRun, wide, light, dark);
	}

	/** Draws the source index range from {@code from} to {@code to} the clip left whole. Unless wide or drawn from the source, the
	 * arenas have its de-indexed copy at {@code v} and {@code t}, chunk by chunk. */
	private void unclippedRun (int state, int[] entries, int e, int from, int to, int v, int t, int chunk, int sourceRun,
		boolean wide, int light, int dark) {
		int count = to - from;
		if (count == entries[e + ENTRY_INDEX_COUNT]) {
			if (!wide) { // The copy is last.
				CommandWriter out = commands;
				out.clipPositions.size = v;
				out.clipUvs.size = v;
				out.clipIndices.size = t;
			}
			rasterDraw(state, entries, e, light, dark);
		} else if (count >= sourceRun)
			sourceDraw(state, entries, e, from, count, light, dark);
		else if (wide)
			splitDraw(state, entries, e, from, count, light, dark);
		else {
			for (int i = from; i < to; i += chunk, v += chunk << 1, t += chunk) {
				int n = Math.min(chunk, to - i);
				copiedDraw(state, e, v, t, n, n, light, dark);
			}
		}
	}

	/** Copies triangles into the clip arenas as draws of at most maxRasterVertices vertices, in order.
	 * @param positionOffset The first vertex in positions. UVs start at 0. */
	private void split (int state, int e, float[] sourcePositions, int positionOffset, float[] sourceUvs, int[] sourceIndices,
		int indexCount, int vertexCount, int light, int dark) {
		int max = maxRasterVertices, floats = Math.min(max, vertexCount) << 1;
		int[] remap = this.remap;
		if (remap.length < vertexCount) { // -1 between uses.
			this.remap = remap = new int[vertexCount];
			Arrays.fill(remap, -1);
		}
		CommandWriter out = commands;
		FloatArray positions = out.clipPositions, uvs = out.clipUvs;
		ShortArray indices = out.clipIndices;
		for (int i = 0; i < indexCount;) {
			int start = i, v = positions.size, t = indices.size, added = 0, n = indexCount;
			float[] p = positions.ensureCapacity(floats), u = uvs.ensureCapacity(floats);
			short[] x = indices.ensureCapacity(n - i);
			int xi = t;
			for (; i < n; i += 3) {
				int a = sourceIndices[i], b = sourceIndices[i + 1], c = sourceIndices[i + 2];
				if (added + (remap[a] >>> 31) + (remap[b] >>> 31) + (remap[c] >>> 31) > max) break;
				for (int k = i, kn = i + 3; k < kn; k++) {
					int s = sourceIndices[k], r = remap[s];
					if (r == -1) {
						remap[s] = r = added++;
						int o = v + (r << 1), ps = positionOffset + (s << 1), us = s << 1;
						p[o] = sourcePositions[ps];
						p[o + 1] = sourcePositions[ps + 1];
						u[o] = sourceUvs[us];
						u[o + 1] = sourceUvs[us + 1];
					}
					x[xi++] = (short)r;
				}
			}
			positions.size = v + (added << 1);
			uvs.size = positions.size;
			indices.size = xi;
			for (int k = start; k < i; k++)
				remap[sourceIndices[k]] = -1;
			copiedDraw(state, e, v, t, added, xi - t, light, dark);
		}
	}

	private void copiedDraw (int state, int e, int v, int t, int vertexCount, int indexCount, int light, int dark) {
		CommandWriter out = commands;
		int d = out.draw(state, GEOMETRY_RASTER);
		int[] c = out.commands;
		c[d + DRAW_TEXTURE] = ~(objectsStart + plan.snapshot.entries[e + ENTRY_OBJECT] + 1);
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
		c[d + DRAW_ORDER] = plan.snapshot.entries[e + ENTRY_DRAW_ORDER];
	}

	private void arrays (int e, Vertices vertices) {
		RenderSnapshot snapshot = plan.snapshot;
		int[] entries = snapshot.entries;
		int arrays = entries[e + ENTRY_UVS];
		vertices.positions = snapshot.geometry;
		vertices.positionOffset = entries[e + ENTRY_OFFSET];
		vertices.uvs = snapshot.uvs[arrays];
		vertices.uvOffset = 0;
		vertices.indices = snapshot.indices[arrays];
		vertices.indexOffset = 0;
		vertices.vertexCount = entries[e + ENTRY_COUNT] >> 1;
		vertices.indexCount = entries[e + ENTRY_INDEX_COUNT];
	}

	private int rasterState (int blend, int preblend, int job, int scissor) {
		if (rasterState != -1 && blend == rasterBlend && preblend == rasterPreblend && job == rasterJob && scissor == rasterScissor)
			return rasterState;
		return newRasterState(blend, preblend, job, scissor);
	}

	private int newRasterState (int blend, int preblend, int job, int scissor) {
		CommandWriter out = commands;
		int u = rasterUniforms;
		if (u == -1 || preblend != rasterPreblend || job != rasterJob) {
			u = out.uniforms(plan.combined.val);
			out.viewport(u, passX, passY, passWidth, passHeight);
			int clip = NONE;
			if (job != -1) {
				clip = resources.clipPage(plan.clipPage(job));
				float scaleX = 1f / resources.width(clip), scaleY = 1f / resources.height(clip);
				out.vec4(u + UNIFORM_CLIP_MAP, scaleX, scaleY, (targetX - plan.clipX(job)) * scaleX,
					(targetY - plan.clipY(job)) * scaleY);
			}
			out.vec4(u + UNIFORM_FLAGS, rasterPmaMode, preblend, 0, 0);
			rasterUniforms = u;
			rasterPreblend = preblend;
			rasterJob = job;
			rasterClip = clip;
		}
		int variant = (job != -1 ? RASTER_GROUP_CLIP : 0) | (preblend != 0 ? RASTER_PREBLEND : 0);
		int state;
		if (scissor == -1)
			state = out.state(PROGRAM_RASTER, variant, blend, passState, passX, passY, passWidth, passHeight, u);
		else {
			state = out.state(PROGRAM_RASTER, variant, blend, scissorFlags(passState), passX, passY, passWidth, passHeight, u);
			int[] rect = scissorRect(scissor);
			out.scissor(state, rect[0] - targetX, rect[1] - targetY, rect[2], rect[3]);
		}
		out.states[state + STATE_CLIP] = rasterClip;
		rasterState = state;
		rasterBlend = blend;
		rasterScissor = scissor;
		return state;
	}

	/** The window rect of a scissor, computed once per section for consecutive draws sharing it. */
	private int[] scissorRect (int scissor) {
		int[] rect = scissorRect;
		if (scissor != scissorOffset) {
			scissorOffset = scissor;
			plan.scissor(scissor, rect);
		}
		return rect;
	}

	/** Pass state flags with the scissor rect: within the host's in the main pass, else the target's. */
	static private int scissorFlags (int flags) {
		return flags & ~SCISSOR_MASK | ((flags & SCISSOR_MASK) == SCISSOR_HOST ? SCISSOR_HOST_RECT : SCISSOR_RECT);
	}

	private void composite (int scope, int targetScope) {
		RenderPlan plan = this.plan;
		RenderSnapshot snapshot = plan.snapshot;
		CommandWriter out = commands;
		ResourceWriter resources = this.resources;
		int[] scopes = snapshot.scopes.items, bounds = plan.scopeBounds;
		int bx = bounds[scope], by = bounds[scope + 1], bw = bounds[scope + 2], bh = bounds[scope + 3];
		int buffer = buffer(scope), textureWidth = resources.width(buffer), textureHeight = resources.height(buffer);
		int originX = plan.scopeX(scope), originY = plan.scopeY(scope);

		float[] geometry = snapshot.geometry;
		int color = scopes[scope + SCOPE_COLOR];

		// A special mode blends in the program with a copy of the target's content.
		int blend = plan.scopeBlends[scope / SCOPE_SIZE], variant = 0, preblend = 0, backdrop = NONE;
		int amount = scopes[scope + SCOPE_AMOUNT], darkAlpha = scopes[scope + SCOPE_BLEND] < BLEND_DARKER_COLOR ? amount : 0;
		float fill = 0;
		if (blend == BLEND_NORMAL)
			blend = BLEND_COMPOSITE;
		else if (blend >= BLEND_DARKER_COLOR) {
			backdrop = scopeBackdrops[scope / SCOPE_SIZE]; // Copied by backdropPasses.
			variant = COMPOSITE_BACKDROP;
			fill = amount * (1 / 255f);
			boolean spill = scopes[scope + SCOPE_SPILL] != 0;
			preblend = spill ? -blend : blend;
			blend = spill ? BLEND_COMPOSITE : BLEND_BACKDROP;
		} else {
			preblend = CommandWriter.preblend(blend);
			if (preblend != 0 && blend != BLEND_LIGHTEN) variant = COMPOSITE_PREBLEND; // Lighten's output is unchanged.
		}

		int clip = plan.alias(scopes[scope + SCOPE_CLIP]), clipPage = NONE, state = -1, u = -1;
		// With one blend these have equal state in their target region.
		boolean share = clip == -1 && backdrop == NONE && !plan.projective;
		if (share && compositeState != -1 && out.states[compositeState + STATE_BLEND] == blend)
			state = compositeState;
		else {
			u = out.uniforms(plan.combined.val);
			out.viewport(u, passX, passY, passWidth, passHeight);
			out.vec4(u + UNIFORM_FLAGS, 1, preblend, fill, 0);
			if (clip != -1) { // COMPOSITE_SCREEN maps window coordinates, COMPOSITE the buffer's UVs.
				clipPage = resources.clipPage(plan.clipPage(clip));
				int clipX = plan.clipX(clip), clipY = plan.clipY(clip);
				if (plan.projective) {
					float scaleX = 1f / resources.width(clipPage), scaleY = 1f / resources.height(clipPage);
					out.vec4(u + UNIFORM_CLIP_MAP, scaleX, scaleY, (targetX - clipX) * scaleX, (targetY - clipY) * scaleY);
				} else {
					float clipW = resources.width(clipPage), clipH = resources.height(clipPage);
					out.vec4(u + UNIFORM_CLIP_MAP, textureWidth / clipW, textureHeight / clipH, (originX - clipX) / clipW,
						(originY - clipY) / clipH);
				}
			}
		}
		int d = compositeDraw(state, u, variant, blend, passState, bx, by, bw, bh, originX, originY, textureWidth, textureHeight,
			targetX, targetY);
		if (d != -1) {
			int[] c = out.commands;
			state = c[d + DRAW_STATE];
			if (share) compositeState = state;
			c[d + DRAW_TEXTURE] = buffer;
			c[d + DRAW_ORDER] = scopes[scope + SCOPE_DRAW_ORDER];
			out.states[state + STATE_CLIP] = clipPage;
			out.states[state + STATE_PAINT] = backdrop;
			int pair = out.colors(geometry[color], geometry[color + 1], geometry[color + 2], geometry[color + 3],
				geometry[color + 4], geometry[color + 5], geometry[color + 6]);
			if (darkAlpha != 0) out.values[pair + 7] = (darkAlpha + 0.5f) * (1 / 255f); // Packing truncates.
			c[d + QUAD_COLOR] = pair;
		}
		int page = plan.scopeRegions[scope / SCOPE_SIZE * 3];
		if (--pageLeft[page] == 0) resources.freeBuffer(buffer, millis, targetScope == -1); // Main passes sample until reset.
	}

	/** Draws the window rect from a texture whose origin is at window {@code textureX,textureY}, in a pass whose target origin is
	 * at window {@code targetX,targetY}: projective views draw COMPOSITE_SCREEN horizon clipped quads mapping window coordinates,
	 * others a COMPOSITE quad with UVs.
	 * @return The draw, or -1 when the horizon culls the rect. */
	private int compositeDraw (int state, int u, int variant, int blend, int flags, int bx, int by, int bw, int bh, int textureX,
		int textureY, int textureWidth, int textureHeight, int targetX, int targetY) {
		RenderPlan plan = this.plan;
		CommandWriter out = commands;
		if (plan.projective) {
			float x = textureX - targetX, y = textureY - targetY, scaleX = 1f / textureWidth, scaleY = 1f / textureHeight;
			out.vec4(u + UNIFORM_TEXTURE_MAP, scaleX, scaleY, -x * scaleX, -y * scaleY);
			int count = plan.compositeQuadsHorizon(bx, by, bw, bh, quads);
			if (count == 0) return -1;
			return quads(out.state(PROGRAM_COMPOSITE_SCREEN, variant, blend, flags, passX, passY, passWidth, passHeight, u), count,
				0, 0, 0, 0);
		}
		float width = textureWidth, height = textureHeight, u1 = (bx - textureX) / width, v1 = (by - textureY) / height;
		plan.compositeQuad(bx, by, bw, bh, quads);
		if (state == -1) state = out.state(PROGRAM_COMPOSITE, variant, blend, flags, passX, passY, passWidth, passHeight, u);
		return quads(state, 1, u1, v1, u1 + bw / width, v1 + bh / height);
	}

	private int quads (int state, int count, float u, float v, float u2, float v2) {
		CommandWriter out = commands;
		float[] quads = this.quads;
		int floats = count << 4, o = out.values(floats);
		float[] values = out.values;
		for (int i = 0; i < floats; i += 4) {
			values[o + i] = quads[i];
			values[o + i + 1] = quads[i + 1];
			values[o + i + 2] = quads[i + 2] == 0 ? u : u2;
			values[o + i + 3] = quads[i + 3] == 0 ? v : v2;
		}
		int d = out.draw(state, GEOMETRY_QUAD);
		int[] c = out.commands;
		c[d + QUAD_VALUES] = o;
		c[d + QUAD_COUNT] = count;
		return d;
	}

	/** Releases the product, keeping the recording to plan again. */
	public void reset () {
		productOpen = false;
		compiled = false;
		targetUsed = 0;
		plan.clear();
		plan.clearClipPages();
		if (vector != null) vector.reset(resources);
		commands.clear();
		clipper.clipEnd();
		clipGroupJob = -1;
		memberBlend = -1;
		polygonEntry = -1;
		clipPathPushed = false;
		scissorPushed = -1;
		groupDepth = 0;
		ResourceWriter resources = this.resources;
		int[] pageLeft = this.pageLeft;
		for (int i = 0, n = pageLeft.length; i < n; i++) { // Those an exception left obtained.
			if (pageLeft[i] == 0) continue;
			resources.freeBuffer(pageBuffers[i], millis, false);
			pageLeft[i] = 0;
		}
		releaseBackdrops();
		resources.endClip(millis);
		resources.endBuffers(millis);
	}

	/** Releases the recording, plan, product, and caches, so the skeletons, attachments, and textures they reference can be freed.
	 * Keeps the resource table. */
	public void clear () {
		reset();
		commands.retireMarkers(true);
		snapshot.clear();
		source.clear();
		commands.releaseObjects();
		if (vector != null) vector.clear();
		if (paths != null) paths.clear();
	}

	/** Releases every resource id, eg when the backend disposes its objects. The next sections create them again. */
	public void releaseResources () {
		resources.releaseAll();
		if (vector != null) vector.releaseResources();
	}

	/** True if content was omitted since {@link #clearOmitted()}: unsupported by the config or device, or over the budgets. Kept
	 * without {@link RenderSettings#RENDER_METRICS}. */
	public boolean getOmitted () {
		return omitted;
	}

	public void clearOmitted () {
		omitted = false;
	}

	/** Returns the live metrics. */
	public Metrics getMetrics () {
		if (vector != null) vector.updateMetrics(resources);
		if (paths != null) metrics.cacheBytes = paths.cacheBytes();
		metrics.groupClipPageBytes = resources.clipPageBytes();
		metrics.groupPageBytes = resources.bufferTexels() * 4;
		return metrics;
	}

	public RenderCommands getCommands () {
		return commands;
	}

	public RenderResources getResources () {
		return resources;
	}

	/** Called after the clipper starts a polygon clip, at its POLYGON_CLIP entry. */
	void polygonClipStarted (int entry) {
	}

	/** Called before CPU clipping a raster draw. */
	void cpuClipped (int entry, int indexCount) {
	}

	static private boolean hidden (Style style, float[] block, int offset) {
		int i = offset + style.getBlockIndex();
		return block[i + Style.VISIBLE] == 0 || block[i + Style.A] <= 0;
	}

	static private void clipRemap (float[] geometry, int remap, float[] values, int offset) {
		float softness = Math.max(geometry[remap + 1], CLIP_SOFTNESS_MIN);
		values[offset] = geometry[remap] * (1 + softness) - softness * 0.5f;
		values[offset + 1] = softness;
	}

	static private boolean rasterTables (RenderSnapshot snapshot, int e) {
		int[] entries = snapshot.entries;
		int type = entries[e];
		return type == RASTER || (type == CLIP_SOURCE && !(snapshot.objects[entries[e + ENTRY_OBJECT]] instanceof ShapeAttachment));
	}
}
