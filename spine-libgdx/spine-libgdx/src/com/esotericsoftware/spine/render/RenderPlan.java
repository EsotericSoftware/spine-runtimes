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
import static com.esotericsoftware.spine.render.RenderSettings.*;
import static com.esotericsoftware.spine.render.RenderSnapshot.*;
import static com.esotericsoftware.spine.utils.SpineUtils.*;

import java.util.Arrays;

import com.badlogic.gdx.math.MathUtils;
import com.badlogic.gdx.math.Matrix4;
import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.IntArray;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.Skeleton;
import com.esotericsoftware.spine.Slot;
import com.esotericsoftware.spine.attachments.ClippingAttachment;
import com.esotericsoftware.spine.utils.SkeletonClipper;
import com.esotericsoftware.spine.vector.ShapeAttachment;
import com.esotericsoftware.spine.vector.SlabEmitter;

/** Camera dependent rendering plan compiled from a {@link RenderSnapshot}. Valid until the next {@link #compile}.
 * <p>
 * Scopes and clip jobs are snapshot record offsets ({@link RenderSnapshot#scopes}, {@link RenderSnapshot#clips}). Producers run
 * in this order, each reading only earlier products: vector uploads and feather pages, {@link #produced(int)} group clip jobs
 * ascending, polygon clip pages, then scope streams in {@link #scopeOrder}. Then the main stream draws by run.
 * <p>
 * The plan walks its streams to compile their vector content as it adds each unit (a recorded skeleton or shape), a
 * {@link SlabEmitter} boundary replacing each {@link #BOUNDARY} draw. */
class RenderPlan {
	static final int CLIP_PAGE_WIDTH = 0, CLIP_PAGE_HEIGHT = 1, CLIP_PAGE_SIZE = 5;
	static private final int CLIP_PAGE_SHELF_X = 2, CLIP_PAGE_SHELF_Y = 3, CLIP_PAGE_SHELF_HEIGHT = 4;
	static final int SCOPE_PAGE_WIDTH = 0, SCOPE_PAGE_HEIGHT = 1, SCOPE_PAGE_LEVEL = 2, SCOPE_PAGE_SPECIAL = 3,
		SCOPE_PAGE_SIZE = 4;
	static private final int OPEN_PAGE = 0, OPEN_NODE = 1, OPEN_LAST = 2, OPEN_FLOOR = 3, OPEN_LEFT = 4, OPEN_STOP = 5,
		OPEN_HEIGHT = 6, OPEN_SIZE = 7;
	static private final int NODE_X = 0, NODE_Y = 1, NODE_NEXT = 2, NODE_SIZE = 3;
	static private final int UNAVAILABLE = -2;

	/** A vector boundary draw while partitioning. */
	static private final int BOUNDARY = Integer.MIN_VALUE;

	static private final int PAD = 2;
	/** Cleared texels around each packed clip and scope region. */
	static final int BORDER = 1;

	/** Compile input: the clip page device or precision limit. */
	int maxClipPageSize = Integer.MAX_VALUE;
	/** Compile input: the scope target device limit. */
	int maxScopeSize = Integer.MAX_VALUE;
	/** Compile input: R8 clip pages, else RGBA. */
	boolean r8Target;
	/** Compile input: the render target bytes the plan may use for scopes, clip pages, and vector pages, beyond which it ends
	 * before a unit or drops content. */
	long maxTargetBytes = Long.MAX_VALUE;

	RenderSnapshot snapshot;
	/** The recorded units this plan renders. A budget may end the plan before the compile's range does. */
	int unitStart, unitEnd;
	/** The snapshot record ranges of {@link #unitStart} to {@link #unitEnd}: entry, {@link RenderSnapshot#scopes} and
	 * {@link RenderSnapshot#clips} offsets. Tables indexed by scope or job hold this plan's values only in its ranges. Clip
	 * queries outside them read as none. */
	int entryStart, entryEnd, scopeStart, scopeEnd, clipStart, clipEnd;

	/** World to clip space. */
	final Matrix4 combined = new Matrix4();
	int viewportX, viewportY, viewportWidth, viewportHeight;
	/** W varies across the plane. */
	boolean projective; // Ports: can be hardcoded false, requiring M30 = M31 = 0.
	/** The view mirrors the plane. */
	boolean flipped;
	/** The plane homography's 3x3 inverse. */
	final float[] inverse = new float[9];

	/** The {@link #maxTargetBytes} the plan left unused. */
	long targetBudget;
	/** True if the plan dropped content over resource limits. Kept without {@link RenderSettings#RENDER_METRICS}. */
	boolean omitted;

	/** Main stream, then scope streams. Values are snapshot entry offsets, or ~boundary for a vector boundary executing the vector
	 * content compiled since the previous boundary, which shares a scissor. Streams start unclipped. Executors end a polygon clip
	 * a stream leaves active. A POLYGON_CLIP_END may have no start in its stream. */
	int[] draws = emptyi;
	/** The end of the main stream. */
	int mainCount;
	/** While compiling, the scope streams, which {@link #scopeRanges} index until they follow the main stream in
	 * {@link #draws}. */
	int[] scopeDraws = emptyi;
	/** Main stream draw index start,end pairs, split by separators. */
	final IntArray runs = new IntArray(2);
	/** The first {@link #markerCount} are live, marker i follows run i. */
	final Array<Marker> markers = new Array(true, 0, Marker[]::new);
	int markerCount;

	/** Draw index start,end per scope, at {@code scope / SCOPE_SIZE * 2}. Empty when culled. */
	int[] scopeRanges = emptyi;
	/** Window x,y,w,h per scope, at its offset, width 0 when culled. */
	int[] scopeBounds = emptyi;
	/** Scope offsets in close and production order. */
	final IntArray scopeOrder = new IntArray(0);
	/** At {@code scope / SCOPE_SIZE}: {@link RenderSnapshot#SCOPE_BLEND}, or the fallback when a special mode's backdrop doesn't
	 * fit the target budget. */
	int[] scopeBlends = emptyi;
	/** At {@code scope / SCOPE_SIZE * 3}: page, x, y. */
	int[] scopeRegions = emptyi;
	/** {@link #SCOPE_PAGE_SIZE} ints per page. A level is 1 more than its scopes' highest child's. */
	final IntArray scopePages = new IntArray();
	/** Per page, the start of its live scopes in {@link #pageScopes}. */
	int[] pageStarts = emptyi, pageScopes = emptyi;
	/** Pages with live scopes in production order: by level, special modes last. */
	final IntArray pageOrder = new IntArray();

	/** Window x,y,w,h per job, at its offset, 4 of CLIP_SIZE. */
	int[] clipBounds = emptyi;
	private int[] clipAlias = emptyi;
	boolean[] clipLive = emptyb;
	/** Page offset and clip x,y at {@code job / CLIP_SIZE * 3}, content starts at +BORDER, page -1 if absent. */
	int[] clipRegions = emptyi;
	/** {@link #CLIP_PAGE_SIZE} ints per atlas page. */
	final IntArray clipPages = new IntArray();
	private final IntArray keptPages = new IntArray(), pageLimits = new IntArray(), savedPages = new IntArray(),
		savedScopePages = new IntArray();
	/** At {@code job / CLIP_SIZE}: the first vector boundary of the job's shape sources (one per run of them), else -1. */
	int[] clipCoverage = emptyi;
	/** At {@code job / CLIP_SIZE}: a budget drop left the shape coverage partial, so the region must be cleared to hide its
	 * content. */
	boolean[] clipPartial = emptyb;

	private Metrics metrics;
	private int droppedGroupBuffers, droppedGroupClips;
	private boolean degenerate;
	private int[] counts = emptyi, streamPolygon = emptyi, streamScissor = emptyi, keyJobs = emptyi, previousJobs = emptyi;
	private int[] levels = emptyi;
	/** Per (level, special) slot. FLOOR, LEFT: lower bounds of y before STOP (where the last walk ended) and LAST's next. */
	private int[] open = emptyi;
	/** Skyline nodes, NODE_*: y is the top from x to the next node. A page's last node starts its unused width. */
	private int[] nodes = emptyi;
	private int scopeLevels, nodeCount;
	private boolean[] streamVector = emptyb;
	private int mainSize, scopeSize, runStart, mainPolygon, mainScissor, polygonEntry, polygonEndEntry, compiledMain;
	private boolean mainVector, scopeVector;
	private final SkeletonClipper clipper = new SkeletonClipper();
	private long[] jobAreas = {};
	private final IntArray stack = new IntArray(0);
	private final float[] corners = new float[8], polygon = new float[10];
	private final int[] scissorRect = new int[4];

	/** Compiles the recorded units [from, to) while their content fits the budgets, else ends the plan at {@link #unitEnd}: render
	 * it, then compile the next from there. Content a lone unit can't fit is dropped.
	 * @param vector Null without GPU shapes, whose snapshots record none. Used by one thread at a time. Its pages persist across
	 *           compiles until {@link SlabEmitter#reset}. */
	void compile (RenderSnapshot snapshot, int from, int to, Matrix4 projection, int viewportX, int viewportY, int viewportWidth,
		int viewportHeight, @Null SlabEmitter vector) {
		if (from < 0 || from >= to || to > snapshot.unitCount())
			throw new IllegalArgumentException("Invalid unit range: " + from + " to " + to);
		setView(snapshot, projection, viewportX, viewportY, viewportWidth, viewportHeight);
		metrics = snapshot.metrics;
		view();
		int retire = markerCount, end = to;
		droppedGroupBuffers = metrics.droppedGroupBuffers;
		droppedGroupClips = metrics.droppedGroupClips;
		for (boolean retry = false; !compile(from, end, vector, retry); retry = true) {
			retire = Math.max(retire, markerCount);
			end = unitEnd;
		}
		retire(markerCount, retire);
	}

	private boolean compile (int unit, int end, @Null SlabEmitter vector, boolean retry) {
		RenderSnapshot snapshot = this.snapshot;
		unitStart = unit;
		range(unit);
		entryStart = entryEnd;
		scopeStart = scopeEnd;
		clipStart = clipEnd;
		runs.clear();
		scopeOrder.clear();
		markerCount = 0;
		omitted = false;
		if (RENDER_METRICS) {
			metrics.droppedGroupBuffers = droppedGroupBuffers;
			metrics.droppedGroupClips = droppedGroupClips;
		}

		targetBudget = maxTargetBytes;
		int jobCount = snapshot.clips.size / CLIP_SIZE;
		scopeBounds = size(scopeBounds, snapshot.scopes.size);
		clipBounds = size(clipBounds, snapshot.clips.size);
		clipAlias = size(clipAlias, jobCount);
		clipLive = size(clipLive, jobCount);
		clipRegions = size(clipRegions, jobCount * 3);
		previousJobs = size(previousJobs, jobCount);
		if (jobAreas.length < jobCount) jobAreas = new long[jobCount];
		clipPages.clear();
		clipPages.addAll(keptPages);
		clipCoverage = size(clipCoverage, jobCount);
		clipPartial = size(clipPartial, jobCount);
		scopeRanges = size(scopeRanges, snapshot.scopes.size / SCOPE_SIZE << 1);
		scopeBlends = size(scopeBlends, snapshot.scopes.size / SCOPE_SIZE);
		scopeRegions = size(scopeRegions, snapshot.scopes.size / SCOPE_SIZE * 3);
		levels = size(levels, snapshot.scopes.size / SCOPE_SIZE);
		nodes = size(nodes, snapshot.scopes.size / SCOPE_SIZE * 2 * NODE_SIZE);
		scopePages.clear();
		scopeLevels = 0;
		nodeCount = 0;
		mainSize = 0;
		scopeSize = 0;
		runStart = 0;
		mainPolygon = -1;
		mainScissor = -1;
		mainVector = false;
		polygonEntry = -1;
		polygonEndEntry = -1;
		mainCount = 0;
		compiledMain = 0;
		boolean vectors = vector != null
			&& vector.beginPlan(retry, snapshot.vectorCount > 0, combined, viewportX, viewportY, viewportWidth, viewportHeight);
		// Unit by unit, so a plan costs its range rather than the range it may end before, and budgets cut where content stops
		// fitting.
		for (; unit < end; unit++) {
			int entryFrom = entryEnd, scopeFrom = scopeEnd, clipFrom = clipEnd;
			range(unit + 1);
			if (!fits(unit, entryFrom, scopeFrom, clipFrom)) {
				entryEnd = entryFrom;
				scopeEnd = scopeFrom;
				clipEnd = clipFrom;
				break;
			}
			if (clipFrom < clipEnd) {
				int first = clipFrom / CLIP_SIZE, last = clipEnd / CLIP_SIZE;
				int[] alias = clipAlias;
				for (int job = first; job < last; job++) {
					int a = alias[job];
					if (a >= 0 && alias[a / CLIP_SIZE] == UNAVAILABLE) alias[job] = UNAVAILABLE;
				}
				Arrays.fill(clipCoverage, first, last, -1);
				Arrays.fill(clipPartial, first, last, false);
			}
			int orderFrom = scopeOrder.size;
			partition(entryFrom, scopeFrom, clipFrom, vectors);
			if (vectors && !compileVector(vector, unit, clipFrom, orderFrom)) {
				unitEnd = unit;
				return false;
			}
		}
		unitEnd = unit;
		draws = grow(draws, mainSize, 1);
		if (mainVector) {
			mainVector = false;
			draws[mainSize++] = BOUNDARY;
		}
		runs.add(runStart, mainSize);
		int mainCount = this.mainCount = mainSize;
		if (vectors) {
			compileMain(vector, compiledMain, mainCount);
			clipper.clipEnd();
			if (vector.endPlan()) omitted = true;
		}
		draws = grow(draws, mainCount, scopeSize);
		System.arraycopy(scopeDraws, 0, draws, mainCount, scopeSize);
		int[] ranges = scopeRanges;
		for (int r = scopeStart / SCOPE_SIZE << 1, n = scopeEnd / SCOPE_SIZE << 1; r < n; r++)
			ranges[r] += mainCount;
		pageLists();
		return true;
	}

	/** Compiles the vector content of the unit just partitioned, sharing the target budget: a leading main boundary (ending the
	 * earlier units' main vector run), the coverage of its produced shape clip jobs, its scope streams, then the rest of its main
	 * draws. Sets draws to ~boundary, the jobs' coverage boundaries, and their partial flags.
	 * @param orderFrom The unit's first {@link #scopeOrder} index.
	 * @return False when a budget ends the plan before the unit. */
	private boolean compileVector (SlabEmitter vector, int unit, int clipFrom, int orderFrom) {
		vector.beginUnit(targetBudget, unit == unitStart);
		int mainFrom = compiledMain, mainTo = mainSize;
		int mainSplit = mainFrom < mainTo && draws[mainFrom] < 0 ? mainFrom + 1 : mainFrom;
		compileMain(vector, mainFrom, mainSplit);

		RenderSnapshot snapshot = this.snapshot;
		int[] entries = snapshot.entries, jobs = snapshot.clips.items;
		Object[] objects = snapshot.objects;
		boolean producing = false;
		for (int job = clipFrom, n = clipEnd; job < n; job += CLIP_SIZE) {
			if (!produced(job)) continue;
			int first = -1;
			boolean partial = false, run = false, luminance = jobs[job + CLIP_LUMINANCE] != 0;
			for (int e = jobs[job + CLIP_ENTRY], end = e + jobs[job + CLIP_COUNT] * ENTRY_SIZE; e < end; e += ENTRY_SIZE) {
				if (objects[entries[e + ENTRY_OBJECT]] instanceof ShapeAttachment) {
					if (!run) {
						run = true;
						if (!producing) {
							producing = true;
							clipper.clipEnd();
						}
						vector.viewport(viewportX - clipX(job), viewportY - clipY(job), viewportWidth, viewportHeight);
					}
					if (!vector.coverage(snapshot, e, luminance)) partial = true;
				} else if (run) {
					run = false;
					int boundary = vector.boundary();
					if (first == -1) first = boundary;
				}
			}
			if (run) {
				int boundary = vector.boundary();
				if (first == -1) first = boundary;
			}
			clipPartial[job / CLIP_SIZE] = partial;
			clipCoverage[job / CLIP_SIZE] = first;
		}

		int[] order = scopeOrder.items, ranges = scopeRanges;
		for (int i = orderFrom, n = scopeOrder.size; i < n; i++) {
			int scope = order[i], r = scope / SCOPE_SIZE << 1;
			vector.viewport(viewportX - scopeX(scope), viewportY - scopeY(scope), viewportWidth, viewportHeight);
			clipper.clipEnd();
			compileStream(vector, scopeDraws, ranges[r], ranges[r + 1], scope);
			clipper.clipEnd();
		}

		// Settle the open polygon span's page now at the main viewport, which compileMain leaves, so the next unit's budget checks
		// see it. Its clip ends with the skeleton.
		if (mainSplit < mainTo)
			compileMain(vector, mainSplit, mainTo);
		else
			vector.viewport(viewportX, viewportY, viewportWidth, viewportHeight);
		long budget = vector.endUnit();
		if (budget == -1) {
			clipper.clipEnd();
			return false;
		}
		targetBudget = budget;
		compiledMain = mainTo;
		return true;
	}

	private void compileMain (SlabEmitter vector, int from, int to) {
		if (from == to) return;
		vector.viewport(viewportX, viewportY, viewportWidth, viewportHeight);
		compileStream(vector, draws, from, to, -1);
	}

	/** @param targetScope The scope whose buffer the stream draws into, or -1 for the main pass. */
	private void compileStream (SlabEmitter vector, int[] draws, int from, int to, int targetScope) {
		RenderSnapshot snapshot = this.snapshot;
		int[] entries = snapshot.entries;
		Object[] objects = snapshot.objects;
		SkeletonClipper clipper = this.clipper;
		for (int d = from; d < to; d++) {
			int e = draws[d];
			if (e < 0) {
				draws[d] = ~vector.boundary();
				continue;
			}
			switch (entries[e]) {
			case POLYGON_CLIP -> clipper.clipStart((ClippingAttachment)objects[entries[e + ENTRY_OBJECT]], snapshot.geometry,
				entries[e + ENTRY_OFFSET], entries[e + ENTRY_COUNT]);
			case POLYGON_CLIP_END -> clipper.clipEnd();
			case VECTOR -> {
				int job = alias(entries[e + ENTRY_CLIP]), x = 0, y = 0;
				if (job != -1 && targetScope != -1) {
					x = scopeX(targetScope);
					y = scopeY(targetScope);
				}
				vector.shape(snapshot, e, job, x, y, clipper);
			}
			case SCOPE_END, RASTER -> {}
			default -> throw new IllegalStateException("Unexpected entry type: " + entries[e]);
			}
		}
	}

	/** Sets only the view and the unit and entry ranges, for draw order sections, which walk the entries and build their markers
	 * with {@link #marker(Marker, int)}. */
	void drawOrder (RenderSnapshot snapshot, int from, int to, Matrix4 projection, int viewportX, int viewportY, int viewportWidth,
		int viewportHeight) {
		setView(snapshot, projection, viewportX, viewportY, viewportWidth, viewportHeight);
		clear();
		unitStart = from;
		unitEnd = to;
		range(from);
		entryStart = entryEnd;
		range(to);
		scopeStart = 0;
		scopeEnd = 0;
		clipStart = 0;
		clipEnd = 0;
		omitted = false;
	}

	private void setView (RenderSnapshot snapshot, Matrix4 projection, int viewportX, int viewportY, int viewportWidth,
		int viewportHeight) {
		this.snapshot = snapshot;
		combined.set(projection);
		this.viewportX = viewportX;
		this.viewportY = viewportY;
		this.viewportWidth = viewportWidth;
		this.viewportHeight = viewportHeight;
	}

	/** Sets the record range ends to the unit's record starts. */
	private void range (int unit) {
		RenderSnapshot snapshot = this.snapshot;
		int i = unit * UNIT_SIZE;
		if (i < snapshot.units.size) {
			int[] units = snapshot.units.items;
			entryEnd = units[i + UNIT_ENTRY];
			scopeEnd = units[i + UNIT_SCOPE];
			clipEnd = units[i + UNIT_CLIP];
		} else {
			entryEnd = snapshot.entriesSize;
			scopeEnd = snapshot.scopes.size;
			clipEnd = snapshot.clips.size;
		}
	}

	/** Adds the unit's scopes and clips, its records being from the arguments to the range ends. The first unit drops what doesn't
	 * fit.
	 * @return False when a later unit doesn't fit the target budget, its changes undone: the plan ends before it. */
	private boolean fits (int unit, int entryFrom, int scopeFrom, int clipFrom) {
		if (scopeFrom == scopeEnd && clipFrom == clipEnd) return true;
		boolean first = unit == unitStart, clips = clipFrom < clipEnd, scopes = scopeFrom < scopeEnd;
		long budget = targetBudget;
		boolean omitted = this.omitted;
		int droppedScopes = metrics.droppedGroupBuffers, droppedClips = metrics.droppedGroupClips;
		if (!first) {
			if (clips) {
				savedPages.clear();
				savedPages.addAll(clipPages);
			}
			if (scopes) {
				savedScopePages.clear();
				savedScopePages.addAll(scopePages);
			}
		}
		bounds(scopeFrom, clipFrom);
		if (clips) aliasClips(clipFrom);
		if (packScopes(scopeFrom, first)) {
			if (!clips) return true;
			liveClips(entryFrom);
			if (packClips(clipFrom, first)) return true;
			clipPages.clear();
			clipPages.addAll(savedPages);
		}
		if (scopes) {
			scopePages.clear();
			scopePages.addAll(savedScopePages);
		}
		targetBudget = budget;
		this.omitted = omitted;
		metrics.droppedGroupBuffers = droppedScopes;
		metrics.droppedGroupClips = droppedClips;
		return false;
	}

	/** Keeps the packed clip pages for the next compiles until {@link #clearClipPages()}, each growing only within its limit: the
	 * texture size emitted sections mapped. */
	void keepClipPages (int[] limits) {
		keptPages.clear();
		keptPages.addAll(clipPages);
		pageLimits.clear();
		pageLimits.addAll(limits, 0, clipPages.size / CLIP_PAGE_SIZE << 1);
	}

	int keptClipPages () {
		return keptPages.size / CLIP_PAGE_SIZE;
	}

	/** The next compiles pack clips onto empty pages again. */
	void clearClipPages () {
		keptPages.clear();
		pageLimits.clear();
	}

	/** Releases the markers and runs, so the plan retains no slots or attachments. */
	void clear () {
		retire(0, markerCount);
		markerCount = 0;
		runs.clear();
		scopeOrder.clear();
	}

	private void retire (int from, int to) {
		Marker[] markers = this.markers.items;
		for (int i = from; i < to; i++)
			markers[i].clear();
	}

	private void view () {
		float[] m = combined.val;
		projective = m[Matrix4.M30] != 0 || m[Matrix4.M31] != 0;
		flipped = planeFlips(m);
		degenerate = !planeInverse(m, inverse);
	}

	private void bounds (int scopeStart, int clipStart) {
		int scopeEnd = this.scopeEnd, clipEnd = this.clipEnd;
		if (scopeStart == scopeEnd && clipStart == clipEnd) return;
		RenderSnapshot snapshot = this.snapshot;
		int[] scopeBounds = this.scopeBounds, clipBounds = this.clipBounds;

		int[] clips = snapshot.clips.items;
		float[] m = combined.val;
		float ww = m[Matrix4.M33];
		boolean empty = degenerate || (!projective && ww <= 0);
		if (empty) {
			cull(scopeBounds, scopeStart, scopeEnd, SCOPE_SIZE);
			cull(clipBounds, clipStart, clipEnd, CLIP_SIZE);
			return;
		}
		float[] pieces = snapshot.scopeBounds.items, groups = snapshot.groupBounds.items;
		if (projective) {
			for (int s = scopeStart, b = scopeStart / SCOPE_SIZE << 2; s < scopeEnd; s += SCOPE_SIZE, b += 4)
				window(pieces, b, scopeBounds, s);
			for (int c = clipStart; c < clipEnd; c += CLIP_SIZE)
				window(groups, clips[c + CLIP_GROUP] << 2, clipBounds, c);
		} else {
			float sx = viewportWidth / 2f, sy = viewportHeight / 2f;
			float xx = sx * (m[Matrix4.M00] / ww), xy = sx * (m[Matrix4.M01] / ww), xw = viewportX + sx * (m[Matrix4.M03] / ww + 1);
			float yx = sy * (m[Matrix4.M10] / ww), yy = sy * (m[Matrix4.M11] / ww), yw = viewportY + sy * (m[Matrix4.M13] / ww + 1);
			for (int s = scopeStart, b = scopeStart / SCOPE_SIZE << 2; s < scopeEnd; s += SCOPE_SIZE, b += 4)
				window(pieces, b, xx, xy, xw, yx, yy, yw, scopeBounds, s);
			for (int c = clipStart; c < clipEnd; c += CLIP_SIZE)
				window(groups, clips[c + CLIP_GROUP] << 2, xx, xy, xw, yx, yy, yw, clipBounds, c);
		}
	}

	/** Merges jobs only within a skeleton: they share a clip source entry. */
	private void aliasClips (int clipStart) {
		int clipEnd = this.clipEnd;
		int[] alias = clipAlias;
		boolean[] live = clipLive;
		int[] clips = snapshot.clips.items, clipBounds = this.clipBounds, keyJobs = this.keyJobs;
		for (int c = clipStart; c < clipEnd; c += CLIP_SIZE) {
			int key = clips[c + CLIP_KEY];
			if (key >= keyJobs.length) this.keyJobs = keyJobs = grow(keyJobs, key, 1);
			keyJobs[key] = -1;
		}
		for (int c = clipStart; c < clipEnd; c += CLIP_SIZE) {
			int self = c / CLIP_SIZE;
			alias[self] = clipBounds[c + 2] > 0 && clipBounds[c + 3] > 0 ? merge(c) : alias(clips[c + CLIP_PARENT]);
			live[self] = false;
		}
	}

	private int merge (int job) {
		int[] clips = snapshot.clips.items, bounds = clipBounds, keyJobs = this.keyJobs, previousJobs = this.previousJobs;
		long[] areas = jobAreas;
		int key = clips[job + CLIP_KEY], source = clips[job + CLIP_ENTRY], inverse = clips[job + CLIP_INVERSE];
		int parent = alias(clips[job + CLIP_PARENT]), remap = clips[job + CLIP_REMAP];
		int x = bounds[job], y = bounds[job + 1], x2 = x + bounds[job + 2], y2 = y + bounds[job + 3];
		long area = (long)bounds[job + 2] * bounds[job + 3];
		float[] geometry = snapshot.geometry;
		for (int r = keyJobs[key]; r != -1 && clips[r + CLIP_ENTRY] == source; r = previousJobs[r / CLIP_SIZE]) {
			if (clips[r + CLIP_INVERSE] != inverse || alias(clips[r + CLIP_PARENT]) != parent) continue;
			int other = clips[r + CLIP_REMAP];
			if (other != remap
				&& (other == -1 || remap == -1 || geometry[other] != geometry[remap] || geometry[other + 1] != geometry[remap + 1]))
				continue;
			int ux = Math.min(x, bounds[r]), uy = Math.min(y, bounds[r + 1]);
			int uw = Math.max(x2, bounds[r] + bounds[r + 2]) - ux, uh = Math.max(y2, bounds[r + 1] + bounds[r + 3]) - uy;
			long sum = areas[r / CLIP_SIZE] + area;
			if ((long)uw * uh > sum || Math.max(uw, uh) + BORDER * 2 > maxClipPageSize) continue;
			bounds[r] = ux;
			bounds[r + 1] = uy;
			bounds[r + 2] = uw;
			bounds[r + 3] = uh;
			areas[r / CLIP_SIZE] = sum;
			return r;
		}
		previousJobs[job / CLIP_SIZE] = keyJobs[key];
		keyJobs[key] = job;
		areas[job / CLIP_SIZE] = area;
		return job;
	}

	private void window (float[] world, int i, int[] bounds, int offset) {
		bounds[offset + 2] = 0;
		bounds[offset + 3] = 0;
		float wminX = world[i], wmaxX = world[i + 2];
		if (wminX > wmaxX) return;
		float wminY = world[i + 1], wmaxY = world[i + 3];
		float[] m = combined.val;
		float m30 = m[Matrix4.M30], m31 = m[Matrix4.M31], m33 = m[Matrix4.M33];
		float m00 = m[Matrix4.M00], m01 = m[Matrix4.M01], m03 = m[Matrix4.M03];
		float m10 = m[Matrix4.M10], m11 = m[Matrix4.M11], m13 = m[Matrix4.M13];
		float sx = viewportWidth / 2f, sy = viewportHeight / 2f;
		float minX = Float.MAX_VALUE, minY = Float.MAX_VALUE, maxX = -Float.MAX_VALUE, maxY = -Float.MAX_VALUE;
		int behind = 0;
		for (int corner = 0; corner < 4; corner++) {
			float x = (corner & 1) == 0 ? wminX : wmaxX, y = (corner & 2) == 0 ? wminY : wmaxY;
			float w = m30 * x + m31 * y + m33;
			if (w <= 0) {
				behind++;
				continue;
			}
			float invw = 1 / w;
			float wx = viewportX + sx * ((m00 * x + m01 * y + m03) * invw + 1);
			float wy = viewportY + sy * ((m10 * x + m11 * y + m13) * invw + 1);
			minX = Math.min(minX, wx);
			maxX = Math.max(maxX, wx);
			minY = Math.min(minY, wy);
			maxY = Math.max(maxY, wy);
		}
		if (behind == 4) return;
		// Near-horizon projections overflow int.
		float loX = viewportX - PAD - 1, hiX = viewportX + viewportWidth + PAD + 1;
		float loY = viewportY - PAD - 1, hiY = viewportY + viewportHeight + PAD + 1;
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
		int x = Math.max((int)minX - PAD, viewportX), y = Math.max((int)minY - PAD, viewportY);
		int width = Math.max(Math.min((int)maxX + PAD + 1, viewportX + viewportWidth) - x, 0);
		int height = Math.max(Math.min((int)maxY + PAD + 1, viewportY + viewportHeight) - y, 0);
		if (width <= 0 || height <= 0) return;
		bounds[offset] = x;
		bounds[offset + 1] = y;
		bounds[offset + 2] = width;
		bounds[offset + 3] = height;
	}

	private void window (float[] world, int i, float xx, float xy, float xw, float yx, float yy, float yw, int[] bounds,
		int offset) {
		float wminX = world[i], wmaxX = world[i + 2];
		if (wminX > wmaxX) {
			bounds[offset + 2] = 0;
			bounds[offset + 3] = 0;
			return;
		}
		float wminY = world[i + 1], wmaxY = world[i + 3];
		float ax = xx * wminX, bx = xx * wmaxX, ay = xy * wminY, by = xy * wmaxY;
		float cx = yx * wminX, dx = yx * wmaxX, cy = yy * wminY, dy = yy * wmaxY;
		float minX = Math.min(ax, bx) + Math.min(ay, by) + xw;
		float maxX = Math.max(ax, bx) + Math.max(ay, by) + xw;
		float minY = Math.min(cx, dx) + Math.min(cy, dy) + yw;
		float maxY = Math.max(cx, dx) + Math.max(cy, dy) + yw;
		int x = Math.max((int)minX - PAD, viewportX), y = Math.max((int)minY - PAD, viewportY);
		bounds[offset] = x;
		bounds[offset + 1] = y;
		bounds[offset + 2] = Math.max(Math.min((int)maxX + PAD + 1, viewportX + viewportWidth) - x, 0);
		bounds[offset + 3] = Math.max(Math.min((int)maxY + PAD + 1, viewportY + viewportHeight) - y, 0);
	}

	/** A special blend mode also charges its backdrop copy. When only that doesn't fit, the scope uses its fallback.
	 * @return False when a scope doesn't fit the target budget and isn't the first unit's. */
	private boolean packScopes (int scopeStart, boolean first) {
		int[] scopes = snapshot.scopes.items, bounds = scopeBounds, blends = scopeBlends, levels = this.levels;
		Arrays.fill(levels, scopeStart / SCOPE_SIZE, scopeEnd / SCOPE_SIZE, 0);
		for (int s = scopeEnd - SCOPE_SIZE; s >= scopeStart; s -= SCOPE_SIZE) { // Children follow their parent.
			int parent = scopes[s + SCOPE_PARENT];
			if (parent != -1 && bounds[s + 2] > 0 && bounds[s + 3] > 0)
				levels[parent / SCOPE_SIZE] = Math.max(levels[parent / SCOPE_SIZE], levels[s / SCOPE_SIZE] + 1);
		}
		for (int s = scopeStart, n = scopeEnd; s < n; s += SCOPE_SIZE) {
			int parent = scopes[s + SCOPE_PARENT], blend = scopes[s + SCOPE_BLEND], index = s / SCOPE_SIZE;
			blends[index] = blend;
			if (parent != -1 && bounds[parent + 2] <= 0) {
				bounds[s + 2] = 0;
				bounds[s + 3] = 0;
				continue;
			}
			int w = bounds[s + 2], h = bounds[s + 3];
			if (w <= 0 || h <= 0) continue;
			if (w <= maxScopeSize && h <= maxScopeSize) {
				int special = blend >= BLEND_DARKER_COLOR ? 1 : 0;
				if (place(s, levels[index], special)) continue;
				if (!first) return false;
				if (special == 1) {
					blends[index] = blend = scopes[s + SCOPE_FALLBACK];
					if (blend != BLEND_HIDDEN && place(s, levels[index], 0)) {
						omitted = true;
						if (RENDER_METRICS) metrics.droppedGroupBuffers++;
						continue;
					}
				}
			}
			bounds[s + 2] = 0;
			bounds[s + 3] = 0;
			omitted = true;
			if (RENDER_METRICS) metrics.droppedGroupBuffers++;
		}
		return true;
	}

	/** Charges page growth as the texture's, twice for a special page: its backdrop copy is a page of its size. */
	private boolean place (int scope, int level, int special) {
		int[] bounds = scopeBounds;
		if (level >= scopeLevels) {
			int slots = level + 1 << 1;
			if (open.length < slots * OPEN_SIZE) open = Arrays.copyOf(open, slots * OPEN_SIZE);
			for (int i = scopeLevels << 1; i < slots; i++)
				open[i * OPEN_SIZE + OPEN_PAGE] = -1;
			scopeLevels = level + 1;
		}
		int bw = bounds[scope + 2], bh = bounds[scope + 3], w = bw + BORDER * 2, h = bh + BORDER * 2;
		// A texel of padding keeps the window's pixel parity, so derivatives' 2x2 quads match.
		int px = BORDER - bounds[scope] & 1, py = BORDER - bounds[scope + 1] & 1;
		int limit = Math.min(maxScopeSize, Math.max(BUDGET_GROUP_PAGE_SIZE, Math.max(w + px, h + py)));
		int[] open = this.open, nodes = this.nodes, pages = scopePages.items;
		int o = (level << 1 | special) * OPEN_SIZE, page = open[o + OPEN_PAGE], p = page * SCOPE_PAGE_SIZE, width, height;
		if (w <= maxScopeSize && h <= maxScopeSize) {
			if (page != -1 && (width = pages[p + SCOPE_PAGE_WIDTH]) <= limit && (height = pages[p + SCOPE_PAGE_HEIGHT]) <= limit) {
				int freeWidth = Math.min(limit, RenderResources.bufferSize(width));
				int freeHeight = Math.min(limit, RenderResources.bufferSize(height));
				int tolerance = Math.min(h, open[o + OPEN_HEIGHT]) >> 1;
				int floor = open[o + OPEN_FLOOR], left = open[o + OPEN_LEFT], stop = open[o + OPEN_STOP];
				int best = nodes[open[o + OPEN_LAST] + NODE_NEXT], bestY = nodes[best + NODE_Y];
				int x = nodes[best + NODE_X], right = x + (x + px & 1) + w;
				long bestGrowth = 0;
				// Reuse the next node when the last walk's bounds prove a walk picks it.
				boolean walk;
				if (nodes[best + NODE_NEXT] == -1) { // The tail, at y 0: left bounds every other position.
					int top = py + h;
					walk = left <= tolerance || right > limit || top > limit;
					if (!walk && (right > freeWidth || top > freeHeight)) { // It grows: no other may be free, the budget pays.
						if (left + h <= freeHeight)
							walk = true;
						else {
							bestGrowth = texels(Math.max(width, right), Math.max(height, top)) - texels(width, height);
							walk = bestGrowth > targetBudget >> 2 + special;
						}
					}
				} else if (!(walk = right > freeWidth || stop + w <= freeWidth)) {
					for (int m = nodes[best + NODE_NEXT]; m != -1 && nodes[m + NODE_X] < right; m = nodes[m + NODE_NEXT])
						if (nodes[m + NODE_Y] > bestY) bestY = nodes[m + NODE_Y];
					walk = bestY + (bestY + py & 1) + h > freeHeight || bestY - tolerance > floor || bestY + tolerance >= left;
				}
				if (walk) {
					long budget = targetBudget >> 2 + special, current = texels(width, height);
					boolean poor = texels(limit, limit) - current > budget;
					boolean bestGrows = true;
					best = -1;
					bestY = Integer.MAX_VALUE;
					floor = Integer.MAX_VALUE;
					for (int n = open[o + OPEN_NODE], before = floor; n != -1; before = floor, n = nodes[n + NODE_NEXT]) {
						stop = x = nodes[n + NODE_X];
						right = x + (x + px & 1) + w;
						if (right > limit) break;
						int y = nodes[n + NODE_Y], m = nodes[n + NODE_NEXT];
						if (y < floor && m != -1) floor = y;
						// Lower bound: the span only raises y.
						int low = y + (y + py & 1) + h;
						boolean must = right > freeWidth || low > freeHeight;
						if (low > limit || (must == bestGrows ? y + tolerance >= bestY : must)) continue;
						if (must && poor && texels(Math.max(width, right), Math.max(height, low)) - current > budget) continue;
						for (; m != -1 && nodes[m + NODE_X] < right; m = nodes[m + NODE_NEXT])
							if (nodes[m + NODE_Y] > y) y = nodes[m + NODE_Y];
						int top = y + (y + py & 1) + h;
						if (top > limit) continue;
						boolean grows = right > freeWidth || top > freeHeight;
						if (grows == bestGrows ? y + tolerance >= bestY : grows) continue;
						long growth = 0;
						if (grows) {
							growth = texels(Math.max(width, right), Math.max(height, top)) - current;
							if (growth > budget) continue;
						}
						best = n;
						bestY = y;
						bestGrows = grows;
						bestGrowth = growth;
						left = before;
					}
				}
				if (best != -1) {
					x = nodes[best + NODE_X];
					x += x + px & 1;
					right = x + w;
					int y = bestY + (bestY + py & 1), top = y + h;
					targetBudget -= bestGrowth * (4 << special);
					pages[p + SCOPE_PAGE_WIDTH] = Math.max(width, right);
					pages[p + SCOPE_PAGE_HEIGHT] = Math.max(height, top);
					region(scope, page, x + BORDER, y + BORDER);
					int next = nodes[best + NODE_NEXT], end = -1, endY = nodes[best + NODE_Y];
					nodes[best + NODE_Y] = top;
					for (; next != -1 && nodes[next + NODE_X] < right; next = nodes[next + NODE_NEXT]) {
						end = next;
						endY = nodes[next + NODE_Y];
					}
					if (next == -1 || nodes[next + NODE_X] > right) {
						if (end == -1) {
							end = nodeCount;
							nodeCount += NODE_SIZE;
						}
						nodes[end + NODE_X] = right;
						nodes[end + NODE_Y] = endY;
						nodes[end + NODE_NEXT] = next;
						next = end;
					}
					nodes[best + NODE_NEXT] = next;
					open[o + OPEN_LAST] = best;
					open[o + OPEN_FLOOR] = floor;
					open[o + OPEN_LEFT] = Math.min(left, top);
					open[o + OPEN_STOP] = stop;
					open[o + OPEN_HEIGHT] = h;
					return true;
				}
			}
			int ax = w + px <= maxScopeSize ? px : 0, ay = h + py <= maxScopeSize ? py : 0;
			if (charge(texels(w + ax, h + ay), special)) {
				page = page(w + ax, h + ay, level, special);
				region(scope, page, ax + BORDER, ay + BORDER);
				int n = nodeCount;
				nodeCount += NODE_SIZE << 1;
				nodes[n + NODE_X] = 0;
				nodes[n + NODE_Y] = h + ay;
				nodes[n + NODE_NEXT] = n + NODE_SIZE;
				nodes[n + NODE_SIZE + NODE_X] = w + ax;
				nodes[n + NODE_SIZE + NODE_Y] = 0;
				nodes[n + NODE_SIZE + NODE_NEXT] = -1;
				open[o + OPEN_PAGE] = page;
				open[o + OPEN_NODE] = n;
				open[o + OPEN_LAST] = n;
				open[o + OPEN_FLOOR] = h + ay;
				open[o + OPEN_LEFT] = h + ay;
				open[o + OPEN_STOP] = w + ax;
				open[o + OPEN_HEIGHT] = h;
				return true;
			}
		}
		if (!charge(texels(bw, bh), special)) return false;
		region(scope, page(bw, bh, level, special), 0, 0); // The texture edge clamps.
		return true;
	}

	private boolean charge (long texels, int special) {
		long bytes = texels * (4 << special);
		if (bytes > targetBudget) return false;
		targetBudget -= bytes;
		return true;
	}

	private void region (int scope, int page, int x, int y) {
		int r = scope / SCOPE_SIZE * 3;
		scopeRegions[r] = page;
		scopeRegions[r + 1] = x;
		scopeRegions[r + 2] = y;
	}

	private int page (int width, int height, int level, int special) {
		int page = scopePages.size / SCOPE_PAGE_SIZE;
		scopePages.add(width, height, level, special);
		return page;
	}

	private void pageLists () {
		int[] order = scopeOrder.items, regions = scopeRegions, pages = scopePages.items;
		int count = scopeOrder.size, pageCount = scopePages.size / SCOPE_PAGE_SIZE;
		int[] starts = pageStarts = size(pageStarts, pageCount + 1), list = pageScopes = size(pageScopes, count);
		Arrays.fill(starts, 0, pageCount + 1, 0);
		for (int i = 0; i < count; i++)
			starts[regions[order[i] / SCOPE_SIZE * 3]]++;
		for (int p = 1; p < pageCount; p++)
			starts[p] += starts[p - 1];
		for (int i = count - 1; i >= 0; i--)
			list[--starts[regions[order[i] / SCOPE_SIZE * 3]]] = order[i];
		starts[pageCount] = count;
		IntArray pageOrder = this.pageOrder;
		pageOrder.clear();
		for (int level = 0; level < scopeLevels; level++)
			for (int special = 0; special < 2; special++)
				for (int p = 0; p < pageCount; p++)
					if (starts[p] < starts[p + 1] && pages[p * SCOPE_PAGE_SIZE + SCOPE_PAGE_LEVEL] == level
						&& pages[p * SCOPE_PAGE_SIZE + SCOPE_PAGE_SPECIAL] == special) pageOrder.add(p);
	}

	private void liveClips (int entryStart) {
		RenderSnapshot snapshot = this.snapshot;
		int[] entries = snapshot.entries, scopes = snapshot.scopes.items, scopeBounds = this.scopeBounds;
		for (int e = entryStart, n = entryEnd, culledDepth = 0; e < n; e += ENTRY_SIZE) {
			switch (entries[e]) {
			case POLYGON_CLIP, POLYGON_CLIP_END, CLIP_SOURCE -> {}
			case SCOPE -> {
				int scope = entries[e + ENTRY_SCOPE];
				if (culledDepth > 0 || scopeBounds[scope + 2] <= 0 || scopeBounds[scope + 3] <= 0) culledDepth++;
			}
			case SCOPE_END -> {
				if (culledDepth > 0) {
					culledDepth--;
					break;
				}
				int scope = entries[e + ENTRY_SCOPE];
				if (scopes[scope + SCOPE_CLIP] != -1) live(scopes[scope + SCOPE_CLIP]);
			}
			case SEPARATOR -> {
				if (entries[e + ENTRY_CLIP] != -1) live(entries[e + ENTRY_CLIP]);
			}
			default -> {
				if (culledDepth == 0 && entries[e + ENTRY_CLIP] != -1) live(entries[e + ENTRY_CLIP]);
			}
			}
		}
	}

	private void live (int job) {
		job = alias(job);
		int[] clips = snapshot.clips.items;
		boolean[] live = clipLive;
		while (job >= 0 && !live[job / CLIP_SIZE]) {
			live[job / CLIP_SIZE] = true;
			job = alias(clips[job + CLIP_PARENT]);
		}
	}

	/** Parent and child use different pages to avoid sampling the render target.
	 * @return False when a clip doesn't fit the target budget and isn't the first unit's. */
	private boolean packClips (int clipStart, boolean first) {
		int[] regions = clipRegions, jobs = snapshot.clips.items, bounds = clipBounds, alias = clipAlias;
		boolean[] live = clipLive;
		for (int job = clipStart / CLIP_SIZE, r = job * 3, c = clipStart,
			end = clipEnd / CLIP_SIZE; job < end; job++, r += 3, c += CLIP_SIZE) {
			regions[r] = -1;
			if (!live[job] || alias[job] != c) continue;
			int parent = alias(jobs[c + CLIP_PARENT]);
			if (parent >= 0) parent = alias(parent); // The parent's job may have failed above.
			if (parent == UNAVAILABLE) {
				alias[job] = UNAVAILABLE;
				omitted = true;
				if (RENDER_METRICS) metrics.droppedGroupClips++;
				continue;
			}
			int avoid = parent == -1 ? -1 : regions[(parent / CLIP_SIZE) * 3];
			int packed = pack(bounds[c + 2] + BORDER * 2, bounds[c + 3] + BORDER * 2, avoid, regions, r);
			if (packed != 1) {
				if (packed == 0 && !first) return false;
				alias[job] = UNAVAILABLE;
				omitted = true;
				if (RENDER_METRICS) metrics.droppedGroupClips++;
			}
		}
		return true;
	}

	/** Returns 1 when packed, 0 when over the target budget, -1 when too large. */
	private int pack (int clipW, int clipH, int avoid, int[] regions, int r) {
		int max = Math.min(maxClipPageSize, Math.max(BUDGET_CLIP_PAGE_SIZE, MathUtils.nextPowerOfTwo(Math.max(clipW, clipH))));
		if (clipW > max || clipH > max) return -1;
		int texelBytes = r8Target ? 1 : 4;
		IntArray pages = clipPages;
		int[] items = pages.items;
		int[] limits = pageLimits.items;
		for (int p = 0, kept = keptPages.size; p < pages.size; p += CLIP_PAGE_SIZE) {
			if (p == avoid) continue;
			int w0 = items[p + CLIP_PAGE_WIDTH], h0 = items[p + CLIP_PAGE_HEIGHT], w = w0, h = h0, maxW = max, maxH = max;
			if (p < kept) {
				int l = p / CLIP_PAGE_SIZE << 1;
				maxW = Math.min(max, limits[l]);
				maxH = Math.min(max, limits[l + 1]);
			}
			int x = items[p + CLIP_PAGE_SHELF_X], y = items[p + CLIP_PAGE_SHELF_Y], shelf = items[p + CLIP_PAGE_SHELF_HEIGHT];
			while (true) {
				if (x + clipW <= w && y + clipH <= h) break;
				if (x > 0 && clipW <= w && y + shelf + clipH <= h) {
					y += shelf;
					x = 0;
					shelf = 0;
					continue;
				}
				int needW = Math.max(x + clipW, w + 1), needH = Math.max((x > 0 ? y + shelf : y) + clipH, h + 1);
				if (w <= h && w < maxW)
					w = RenderResources.clipPageSize(needW, w, maxW);
				else if (h < maxH)
					h = RenderResources.clipPageSize(needH, h, maxH);
				else if (w < maxW)
					w = RenderResources.clipPageSize(needW, w, maxW);
				else {
					x = -1;
					break;
				}
			}
			if (x == -1) continue;
			long grow = ((long)w * h - (long)w0 * h0) * texelBytes;
			if (grow > targetBudget) continue;
			targetBudget -= grow;
			items[p + CLIP_PAGE_WIDTH] = w;
			items[p + CLIP_PAGE_HEIGHT] = h;
			items[p + CLIP_PAGE_SHELF_X] = x + clipW;
			items[p + CLIP_PAGE_SHELF_Y] = y;
			items[p + CLIP_PAGE_SHELF_HEIGHT] = Math.max(shelf, clipH);
			regions[r] = p;
			regions[r + 1] = x;
			regions[r + 2] = y;
			return 1;
		}
		int w = RenderResources.clipPageSize(clipW, 0, max), h = RenderResources.clipPageSize(clipH, 0, max);
		long need = (long)w * h * texelBytes;
		if (need > targetBudget) return 0;
		targetBudget -= need;
		regions[r] = pages.size;
		regions[r + 1] = 0;
		regions[r + 2] = 0;
		pages.add(w, h, clipW, 0, clipH);
		return 1;
	}

	/** Appends the unit's entries to the streams: its main draws after the plan's earlier units', its scope streams to the scope
	 * draws. With vector producers (shape clip coverage, vector content in scope streams), which compile before its main draws, it
	 * first ends an open main vector run: the main draws then start with that boundary. */
	private void partition (int entryFrom, int scopeFrom, int clipFrom, boolean vectors) {
		int streams = 1 + (scopeEnd - scopeFrom) / SCOPE_SIZE, base = scopeFrom / SCOPE_SIZE;
		int[] counts = this.counts;
		if (streamPolygon.length < streams) streamPolygon = new int[streams];
		if (streamScissor.length < streams) streamScissor = new int[streams];
		if (streamVector.length < streams) streamVector = new boolean[streams];
		scopeVector = false;
		int total = scopeSize;
		if (streams == 1) { // No clip syncs without scopes.
			int need = ((entryEnd - entryFrom) / ENTRY_SIZE << 2) + 2;
			if (draws.length < mainSize + need) draws = grow(draws, mainSize, need);
		} else {
			if (counts.length < streams + 1) this.counts = counts = new int[streams + 1];
			Arrays.fill(counts, 0, streams + 1, 0);
			partition(false, entryFrom, scopeFrom, streams);
			for (int i = 2; i <= streams; i++) {
				int count = counts[i];
				counts[i] = total;
				total += count;
			}
			int[] ranges = scopeRanges;
			for (int i = 2; i <= streams; i++)
				ranges[base + i - 2 << 1] = counts[i];
			draws = grow(draws, mainSize, counts[1] + 2);
			scopeDraws = grow(scopeDraws, scopeSize, total - scopeSize);
		}
		if (vectors && mainVector && (scopeVector || (clipFrom < clipEnd && shapeCoverage(clipFrom)))) {
			mainVector = false;
			draws[mainSize++] = BOUNDARY;
		}
		partition(true, entryFrom, scopeFrom, streams);
		if (streams > 1) {
			int[] ranges = scopeRanges;
			for (int i = 2, r = (base << 1) + 1; i <= streams; i++, r += 2)
				ranges[r] = counts[i];
			scopeSize = total;
		}
	}

	private boolean shapeCoverage (int clipFrom) {
		RenderSnapshot snapshot = this.snapshot;
		int[] jobs = snapshot.clips.items, entries = snapshot.entries;
		Object[] objects = snapshot.objects;
		for (int job = clipFrom, n = clipEnd; job < n; job += CLIP_SIZE) {
			if (!produced(job)) continue;
			for (int e = jobs[job + CLIP_ENTRY], end = e + jobs[job + CLIP_COUNT] * ENTRY_SIZE; e < end; e += ENTRY_SIZE)
				if (objects[entries[e + ENTRY_OBJECT]] instanceof ShapeAttachment) return true;
		}
		return false;
	}

	/** Counts or fills the unit's streams. The main stream's state carries across units. Counting leaves it unchanged. */
	private void partition (boolean fill, int entryFrom, int scopeFrom, int streams) {
		RenderSnapshot snapshot = this.snapshot;
		int[] entries = snapshot.entries, scopeBounds = this.scopeBounds;
		IntArray stack = this.stack;
		stack.clear();
		int[] streamPolygon = this.streamPolygon, streamScissor = this.streamScissor;
		boolean[] streamVector = this.streamVector;
		if (streams > 1) {
			Arrays.fill(streamPolygon, 1, streams, -1);
			Arrays.fill(streamScissor, 1, streams, -1);
			Arrays.fill(streamVector, 1, streams, false);
		}
		streamPolygon[0] = mainPolygon;
		streamScissor[0] = mainScissor;
		streamVector[0] = mainVector;
		int stream = 0, culledDepth = 0;
		int polygonEntry = this.polygonEntry, polygonEndEntry = this.polygonEndEntry;
		for (int i = entryFrom, n = entryEnd; i < n; i += ENTRY_SIZE) {
			switch (entries[i]) {
			case POLYGON_CLIP -> {
				polygonEntry = i;
				if (culledDepth == 0) {
					if (streamPolygon[stream] != -1) emit(fill, stream, polygonEndEntry);
					streamPolygon[stream] = i;
					emit(fill, stream, i);
				}
			}
			case POLYGON_CLIP_END -> {
				polygonEntry = -1;
				polygonEndEntry = i;
				if (culledDepth == 0) {
					streamPolygon[stream] = -1;
					emit(fill, stream, i);
				}
			}
			case SCOPE -> {
				int scope = entries[i + ENTRY_SCOPE];
				if (culledDepth > 0 || scopeBounds[scope + 2] <= 0 || scopeBounds[scope + 3] <= 0) {
					culledDepth++;
					break;
				}
				if (unavailable(snapshot.scopes.items[scope + SCOPE_CLIP])) {
					if (fill) {
						omitted = true;
						if (RENDER_METRICS) metrics.droppedGroupBuffers++;
					}
					culledDepth++;
					break;
				}
				stack.add(stream);
				stream = 1 + (scope - scopeFrom) / SCOPE_SIZE;
				streamPolygon[stream] = -1;
			}
			case SCOPE_END -> {
				if (culledDepth > 0) {
					culledDepth--;
					break;
				}
				boundary(fill, stream);
				stream = stack.pop();
				boundary(fill, stream);
				emit(fill, stream, i);
				if (fill) scopeOrder.add(entries[i + ENTRY_SCOPE]);
			}
			case CLIP_SOURCE -> {}
			case SEPARATOR -> {
				boundary(fill, stream);
				if (fill) {
					runs.add(runStart, mainSize);
					runStart = mainSize;
					Marker marker = Marker.pooled(markers, markerCount++);
					marker(marker, i);
					if (unavailable(entries[i + ENTRY_CLIP]))
						marker.groupClipMissing = true;
					else
						marker.groupClipJob = entries[i + ENTRY_CLIP];
				}
			}
			default -> {
				if (culledDepth > 0) break;
				if (unavailable(entries[i + ENTRY_CLIP])) break;
				if (streamPolygon[stream] != polygonEntry) {
					// End first, the clipper ignores starts while active.
					if (streamPolygon[stream] != -1 && polygonEntry != -1) emit(fill, stream, polygonEndEntry);
					streamPolygon[stream] = polygonEntry;
					emit(fill, stream, polygonEntry != -1 ? polygonEntry : polygonEndEntry);
				}
				if (entries[i] == VECTOR) {
					int scissor = entries[i + ENTRY_SCISSOR];
					if (streamScissor[stream] != scissor) {
						boundary(fill, stream);
						streamScissor[stream] = scissor;
					}
					streamVector[stream] = true;
					if (stream != 0) scopeVector = true;
				} else
					boundary(fill, stream);
				emit(fill, stream, i);
			}
			}
		}
		if (fill) {
			mainPolygon = streamPolygon[0];
			mainScissor = streamScissor[0];
			mainVector = streamVector[0];
			this.polygonEntry = polygonEntry;
			this.polygonEndEntry = polygonEndEntry;
		}
	}

	private void emit (boolean fill, int stream, int entry) {
		if (!fill)
			counts[stream + 1]++;
		else if (stream == 0)
			draws[mainSize++] = entry;
		else
			scopeDraws[counts[stream + 1]++] = entry;
	}

	private void boundary (boolean fill, int stream) {
		if (!streamVector[stream]) return;
		streamVector[stream] = false;
		emit(fill, stream, BOUNDARY);
	}

	/** Sets the marker from a SEPARATOR entry, without a group clip. */
	void marker (Marker marker, int entry) {
		RenderSnapshot snapshot = this.snapshot;
		int[] entries = snapshot.entries;
		Object[] objects = snapshot.objects;
		int objectIndex = entries[entry + ENTRY_OBJECT];
		marker.slot = (Slot)objects[objectIndex];
		marker.skeleton = (Skeleton)objects[objectIndex + 1];
		marker.transform.set(combined);
		tint(marker, entries[entry + ENTRY_TINT]);
		marker.polygonClipVertices.clear();
		int polygon = entries[entry + ENTRY_POLYGON_CLIP];
		if (polygon == -1) {
			marker.polygonClipId = -1;
			marker.polygonClipAttachment = null;
		} else {
			marker.polygonClipId = entries[entry + ENTRY_POLYGON_CLIP_ID];
			marker.polygonClipAttachment = (ClippingAttachment)objects[entries[polygon + ENTRY_OBJECT]];
			marker.polygonClipVertices.addAll(snapshot.geometry, entries[polygon + ENTRY_OFFSET], entries[polygon + ENTRY_COUNT]);
		}
		int scissor = entries[entry + ENTRY_SCISSOR];
		marker.scissor = scissor != -1;
		if (scissor == -1)
			marker.scissorBounds.set(0, 0, 0, 0);
		else {
			int[] rect = scissorRect;
			scissor(scissor, rect);
			marker.scissorBounds.set(rect[0], rect[1], rect[2], rect[3]);
		}
		marker.clearGroupClip();
	}

	/** Writes the window rect of a scissor ({@link RenderSnapshot#ENTRY_SCISSOR}): the viewport pixels whose centers are within
	 * the window bounds of its two corners. It matches the scissor's rectangle unless the view rotates or skews the skeleton
	 * plane. A corner behind a projective view scissors to the viewport.
	 * @param rect Receives x, y, width, height. */
	void scissor (int offset, int[] rect) {
		float[] g = snapshot.geometry, m = combined.val;
		float m30 = m[Matrix4.M30], m31 = m[Matrix4.M31], m33 = m[Matrix4.M33];
		float sx = viewportWidth / 2f, sy = viewportHeight / 2f;
		int x1 = viewportX, y1 = viewportY, x2 = x1 + viewportWidth, y2 = y1 + viewportHeight;
		float ax = g[offset], ay = g[offset + 1], bx = g[offset + 2], by = g[offset + 3];
		float aw = m30 * ax + m31 * ay + m33, bw = m30 * bx + m31 * by + m33;
		if (aw > 0 && bw > 0) {
			float m00 = m[Matrix4.M00], m01 = m[Matrix4.M01], m03 = m[Matrix4.M03];
			float m10 = m[Matrix4.M10], m11 = m[Matrix4.M11], m13 = m[Matrix4.M13];
			float wax = x1 + sx * ((m00 * ax + m01 * ay + m03) / aw + 1), way = y1 + sy * ((m10 * ax + m11 * ay + m13) / aw + 1);
			float wbx = x1 + sx * ((m00 * bx + m01 * by + m03) / bw + 1), wby = y1 + sy * ((m10 * bx + m11 * by + m13) / bw + 1);
			int left = pixel(Math.min(wax, wbx), x1, x2), bottom = pixel(Math.min(way, wby), y1, y2);
			x2 = pixel(Math.max(wax, wbx), x1, x2);
			y2 = pixel(Math.max(way, wby), y1, y2);
			x1 = left;
			y1 = bottom;
		}
		rect[0] = x1;
		rect[1] = y1;
		rect[2] = x2 - x1;
		rect[3] = y2 - y1;
	}

	private void tint (Marker marker, int state) {
		if (state == -1) {
			marker.tint.set(1, 1, 1, 1);
			return;
		}
		float[] geometry = snapshot.geometry;
		marker.tint.set(geometry[state + TINT_MARKER], geometry[state + TINT_MARKER + 1], geometry[state + TINT_MARKER + 2],
			geometry[state + TINT_MARKER + 3]);
	}

	/** Resolves a clip reference to its live job, -1 for none, or less than -1 when {@link #unavailable(int)}. */
	int alias (int job) {
		return job < clipStart || job >= clipEnd ? -1 : clipAlias[job / CLIP_SIZE];
	}

	/** True for a live job that isn't aliased: producers render it. */
	boolean produced (int job) {
		if (job < clipStart || job >= clipEnd) return false;
		int index = job / CLIP_SIZE;
		return clipLive[index] && clipAlias[index] == job;
	}

	/** The atlas page index of a live job. */
	int clipPage (int job) {
		return Math.floorDiv(clipRegions[job / CLIP_SIZE * 3], CLIP_PAGE_SIZE);
	}

	/** Window X that maps to x 0 of the job's atlas page. */
	int clipX (int job) {
		return clipBounds[job] - clipRegions[job / CLIP_SIZE * 3 + 1] - BORDER;
	}

	/** Window Y that maps to y 0 of the job's atlas page. */
	int clipY (int job) {
		return clipBounds[job + 1] - clipRegions[job / CLIP_SIZE * 3 + 2] - BORDER;
	}

	/** Window X that maps to x 0 of the scope's page. */
	int scopeX (int scope) {
		return scopeBounds[scope] - scopeRegions[scope / SCOPE_SIZE * 3 + 1];
	}

	/** Window Y that maps to y 0 of the scope's page. */
	int scopeY (int scope) {
		return scopeBounds[scope + 1] - scopeRegions[scope / SCOPE_SIZE * 3 + 2];
	}

	/** True when the job couldn't be produced: its consumers were omitted. */
	boolean unavailable (int job) {
		return job >= clipStart && job < clipEnd && clipAlias[job / CLIP_SIZE] == UNAVAILABLE;
	}

	int runCount () {
		return runs.size >> 1;
	}

	/** Writes a quad covering a window rect: 4 vertices of x,y on the skeleton plane then s,t (0 for the rect's left/bottom edge,
	 * 1 for its right/top), wound clockwise in world space.
	 * @param vertices At least 16 floats. */
	void compositeQuad (int x, int y, int width, int height, float[] vertices) {
		float vw = viewportWidth, vh = viewportHeight;
		float x0 = (x - viewportX) * 2 / vw - 1, y0 = (y - viewportY) * 2 / vh - 1;
		float x1 = x0 + width * 2 / vw, y1 = y0 + height * 2 / vh;
		float[] corners = this.corners;
		corners[0] = x0;
		corners[1] = y0;
		corners[2] = x0;
		corners[3] = y1;
		corners[4] = x1;
		corners[5] = y1;
		corners[6] = x1;
		corners[7] = y0;
		planeUnproject(inverse, corners, 8);
		quad(vertices, 0, corners[0], corners[1], corners[2], corners[3], corners[4], corners[5], corners[6], corners[7]);
	}

	/** Writes 0 to 2 quads laid out as {@link #compositeQuad} covering a window rect clipped at the visible horizon, for
	 * projective views. Their s,t don't map the rect: sample at window coordinates.
	 * @param vertices At least 32 floats.
	 * @return The number of quads. */
	int compositeQuadsHorizon (int x, int y, int width, int height, float[] vertices) {
		float vw = viewportWidth, vh = viewportHeight;
		float[] inv = inverse, poly = polygon;
		float x0 = (x - viewportX) * 2 / vw - 1, y0 = (y - viewportY) * 2 / vh - 1;
		float x1 = x0 + width * 2 / vw, y1 = y0 + height * 2 / vh;
		int n = planeClipHorizon(inv, x0, y0, x1, y1, vw, vh, poly);
		if (n < 6) return 0;
		planeUnproject(inv, poly, n);
		quad(vertices, 0, poly[0], poly[1], poly[2], poly[3], poly[4], poly[5], n >= 8 ? poly[6] : poly[4],
			n >= 8 ? poly[7] : poly[5]);
		if (n < 10) return 1;
		quad(vertices, 16, poly[0], poly[1], poly[6], poly[7], poly[8], poly[9], poly[8], poly[9]);
		return 2;
	}

	private void quad (float[] vertices, int o, float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy) {
		boolean flipped = this.flipped;
		vertices[o] = ax;
		vertices[o + 1] = ay;
		vertices[o + 2] = 0;
		vertices[o + 3] = 0;
		vertices[o + 4] = flipped ? dx : bx;
		vertices[o + 5] = flipped ? dy : by;
		vertices[o + 6] = flipped ? 1 : 0;
		vertices[o + 7] = flipped ? 0 : 1;
		vertices[o + 8] = cx;
		vertices[o + 9] = cy;
		vertices[o + 10] = 1;
		vertices[o + 11] = 1;
		vertices[o + 12] = flipped ? bx : dx;
		vertices[o + 13] = flipped ? by : dy;
		vertices[o + 14] = flipped ? 0 : 1;
		vertices[o + 15] = flipped ? 1 : 0;
	}

	static private long texels (int width, int height) {
		return (long)RenderResources.bufferSize(width) * RenderResources.bufferSize(height);
	}

	/** The first pixel whose center is at or after a window coordinate, within min and max. */
	static private int pixel (float coordinate, int min, int max) {
		return (int)Math.ceil(Math.min(Math.max(coordinate - 0.5f, min), max));
	}

	static private void cull (int[] bounds, int start, int end, int size) {
		for (int i = start; i < end; i += size) {
			bounds[i + 2] = 0;
			bounds[i + 3] = 0;
		}
	}
}
