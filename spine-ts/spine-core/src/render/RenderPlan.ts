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
import type { ClippingAttachment } from "../attachments/ClippingAttachment.js";
import { BlendMode } from "../BlendMode.js";
import { Matrix4 } from "../Matrix4.js";
import type { Skeleton } from "../Skeleton.js";
import { SkeletonClipper } from "../SkeletonClipper.js";
import type { Slot } from "../Slot.js";
import { MathUtils, type NumberArrayLike, Utils } from "../Utils.js";
import { ShapeAttachment } from "../vector/ShapeAttachment.js";
import type { SlabEmitter } from "../vector/SlabEmitter.js";
import { Marker } from "./Marker.js";
import type { Metrics } from "./Metrics.js";
import { RenderResources } from "./RenderResources.js";
import { RenderSettings } from "./RenderSettings.js";
import { RenderSnapshot } from "./RenderSnapshot.js";

const CLIP_PAGE_SHELF_X = 2, CLIP_PAGE_SHELF_Y = 3, CLIP_PAGE_SHELF_HEIGHT = 4;
const UNAVAILABLE = -2;
const SHELF_PAGE = 0, SHELF_X = 1, SHELF_Y = 2, SHELF_HEIGHT = 3, SHELF_SIZE = 4;
/** A vector boundary draw while partitioning. */
const BOUNDARY = -2147483648;
const PAD = 2;
const INT_MAX = 2147483647, FLOAT_MAX = MathUtils.floatMax;
const BLEND_DARKER_COLOR = BlendMode.DarkerColor, BLEND_HIDDEN = BlendMode.Hidden;

const {
	RASTER, VECTOR, POLYGON_CLIP, POLYGON_CLIP_END, SEPARATOR, SCOPE, SCOPE_END, CLIP_SOURCE, ENTRY_SIZE, ENTRY_OBJECT,
	ENTRY_OFFSET, ENTRY_COUNT, ENTRY_TINT, ENTRY_CLIP, ENTRY_POLYGON_CLIP, ENTRY_POLYGON_CLIP_ID, ENTRY_SCOPE, ENTRY_SCISSOR,
	TINT_MARKER, SCOPE_PARENT, SCOPE_CLIP, SCOPE_BLEND, SCOPE_FALLBACK, SCOPE_SIZE, CLIP_KEY, CLIP_GROUP,
	CLIP_INVERSE, CLIP_PARENT, CLIP_ENTRY, CLIP_COUNT, CLIP_LUMINANCE, CLIP_REMAP, CLIP_SIZE, UNIT_ENTRY, UNIT_SCOPE, UNIT_CLIP,
	UNIT_SIZE
} = RenderSnapshot;

/** Camera dependent rendering plan compiled from a {@link RenderSnapshot}. Valid until the next {@link compile}.
 *
 * Scopes and clip jobs are snapshot record offsets ({@link RenderSnapshot.scopes}, {@link RenderSnapshot.clips}). Producers run
 * in this order, each reading only earlier products: vector uploads and feather pages, {@link produced} group clip jobs
 * ascending, polygon clip pages, then scope streams in {@link scopeOrder}. Then the main stream draws by run.
 *
 * The plan walks its streams to compile their vector content as it adds each unit (a recorded skeleton or shape), a
 * {@link SlabEmitter} boundary replacing each `BOUNDARY` draw.
 * @internal */
export class RenderPlan {
	static readonly CLIP_PAGE_WIDTH = 0;
	static readonly CLIP_PAGE_HEIGHT = 1;
	static readonly CLIP_PAGE_SIZE = 5;
	static readonly SCOPE_PAGE_WIDTH = 0;
	static readonly SCOPE_PAGE_HEIGHT = 1;
	static readonly SCOPE_PAGE_LEVEL = 2;
	static readonly SCOPE_PAGE_SPECIAL = 3;
	static readonly SCOPE_PAGE_SIZE = 4;
	/** Cleared texels around each packed clip and scope region. */
	static readonly BORDER = 1;

	/** Compile input: the clip page device or precision limit. */
	maxClipPageSize = INT_MAX;
	/** Compile input: the scope target device limit. */
	maxScopeSize = INT_MAX;
	/** Compile input: R8 clip pages, else RGBA. */
	r8Target = false;
	/** Compile input: the render target bytes the plan may use for scopes, clip pages, and vector pages, beyond which it ends
	 * before a unit or drops content. */
	maxTargetBytes = Number.MAX_SAFE_INTEGER;

	/** Set by {@link compile} and {@link drawOrder}. */
	snapshot!: RenderSnapshot;
	/** The recorded units this plan renders. A budget may end the plan before the compile's `to`. */
	unitStart = 0;
	unitEnd = 0;
	/** The snapshot record ranges of {@link unitStart} to {@link unitEnd}: entry, {@link RenderSnapshot.scopes} and
	 * {@link RenderSnapshot.clips} offsets. Tables indexed by scope or job hold this plan's values only in its ranges. Clip
	 * queries outside them read as none. */
	entryStart = 0;
	entryEnd = 0;
	scopeStart = 0;
	scopeEnd = 0;
	clipStart = 0;
	clipEnd = 0;

	/** World to clip space. */
	readonly combined = new Matrix4();
	viewportX = 0;
	viewportY = 0;
	viewportWidth = 0;
	viewportHeight = 0;
	/** W varies across the plane. */
	projective = false;
	/** The view mirrors the plane. */
	flipped = false;
	/** The plane homography's 3x3 inverse. */
	readonly inverse = new Float32Array(9);

	/** The {@link maxTargetBytes} the plan left unused. */
	targetBudget = 0;
	/** True if the plan dropped content over resource limits. Kept without {@link RenderSettings.RENDER_METRICS}. */
	omitted = false;

	/** Main stream, then scope streams. Values are snapshot entry offsets, or `~boundary` for a vector boundary executing the
	 * vector content compiled since the previous boundary, which shares a scissor. Streams start unclipped. Executors end a
	 * polygon clip a stream leaves active. A POLYGON_CLIP_END may have no start in its stream. */
	draws: Int32Array = Utils.emptyi;
	/** The end of the main stream. */
	mainCount = 0;
	/** While compiling, the scope streams, which {@link scopeRanges} index until they follow the main stream in {@link draws}. */
	scopeDraws: Int32Array = Utils.emptyi;
	/** Main stream draw index start,end pairs, split by separators. */
	readonly runs = new IntArray(2);
	/** The first {@link markerCount} are live, marker i follows run i. */
	readonly markers: Marker[] = [];
	markerCount = 0;

	/** Draw index start,end per scope, at `scope / SCOPE_SIZE * 2`. Empty when culled. */
	scopeRanges: Int32Array = Utils.emptyi;
	/** Window x,y,w,h at `scope`, width 0 when culled. */
	scopeBounds: Int32Array = Utils.emptyi;
	/** Scope offsets in close and production order. */
	readonly scopeOrder = new IntArray(0);
	/** At `scope / SCOPE_SIZE`: {@link RenderSnapshot.SCOPE_BLEND}, or the fallback when a special mode's backdrop doesn't fit the
	 * target budget. */
	scopeBlends: Int32Array = Utils.emptyi;
	/** At `scope / SCOPE_SIZE * 3`: page, x, y. */
	scopeRegions: Int32Array = Utils.emptyi;
	/** {@link SCOPE_PAGE_SIZE} ints per page. A level is 1 more than its scopes' highest child's. */
	readonly scopePages = new IntArray();
	/** Per page, the start of its live scopes in {@link pageScopes}. */
	pageStarts: Int32Array = Utils.emptyi;
	pageScopes: Int32Array = Utils.emptyi;
	/** Pages with live scopes in production order: by level, special modes last. */
	readonly pageOrder = new IntArray();

	/** Window x,y,w,h at `job`, 4 of CLIP_SIZE. */
	clipBounds: Int32Array = Utils.emptyi;
	private clipAlias: Int32Array = Utils.emptyi;
	clipLive: boolean[] = Utils.emptyb;
	/** Page offset and clip x,y at `job / CLIP_SIZE * 3`, content starts at +BORDER, page -1 if absent. */
	clipRegions: Int32Array = Utils.emptyi;
	/** {@link CLIP_PAGE_SIZE} ints per atlas page. */
	readonly clipPages = new IntArray();
	private readonly keptPages = new IntArray();
	private readonly pageLimits = new IntArray();
	private readonly savedPages = new IntArray();
	private readonly savedScopePages = new IntArray();
	/** At `job / CLIP_SIZE`: the first vector boundary of the job's shape sources (one per run of them), else -1. */
	clipCoverage: Int32Array = Utils.emptyi;
	/** At `job / CLIP_SIZE`: a budget drop left the shape coverage partial, so the region must be cleared to hide its content. */
	clipPartial: boolean[] = Utils.emptyb;

	private metrics!: Metrics;
	private droppedGroupBuffers = 0;
	private droppedGroupClips = 0;
	private degenerate = false;
	private counts: Int32Array = Utils.emptyi;
	private streamPolygon: Int32Array = Utils.emptyi;
	private streamScissor: Int32Array = Utils.emptyi;
	private keyJobs: Int32Array = Utils.emptyi;
	private previousJobs: Int32Array = Utils.emptyi;
	private streamVector: boolean[] = Utils.emptyb;
	private levels: Int32Array = Utils.emptyi;
	private shelves: Int32Array = Utils.emptyi;
	private savedShelves: Int32Array = Utils.emptyi;
	private scopeLevels = 0;
	private savedLevels = 0;
	private mainSize = 0;
	private scopeSize = 0;
	private runStart = 0;
	private mainPolygon = 0;
	private mainScissor = 0;
	private polygonEntry = 0;
	private polygonEndEntry = 0;
	private compiledMain = 0;
	private mainVector = false;
	private scopeVector = false;
	private readonly clipper = new SkeletonClipper();
	private jobAreas: Float64Array = new Float64Array(0);
	private readonly stack = new IntArray(0);
	private readonly corners = new Float32Array(8);
	private readonly polygon = new Float32Array(10);
	private readonly scissorRect = new Int32Array(4);

	/** Compiles the recorded units from `from` to `to` while their content fits the budgets, else ends the plan at
	 * {@link unitEnd}: render it, then compile the next from there. Content a lone unit can't fit is dropped.
	 * @param vector Null without GPU shapes, whose snapshots record none. Used by one thread at a time. Its pages persist across
	 *           compiles until {@link SlabEmitter.reset}. */
	compile (snapshot: RenderSnapshot, from: number, to: number, projection: Matrix4, viewportX: number, viewportY: number,
		viewportWidth: number, viewportHeight: number, vector: SlabEmitter | null) {
		if (from < 0 || from >= to || to > snapshot.unitCount()) throw new Error(`Invalid unit range: ${from} to ${to}`);
		this.setView(snapshot, projection, viewportX, viewportY, viewportWidth, viewportHeight);
		this.metrics = snapshot.metrics;
		this.view();
		let retire = this.markerCount, end = to;
		this.droppedGroupBuffers = this.metrics.droppedGroupBuffers;
		this.droppedGroupClips = this.metrics.droppedGroupClips;
		for (let retry = false; !this.compileUnits(from, end, vector, retry); retry = true) {
			retire = Math.max(retire, this.markerCount);
			end = this.unitEnd;
		}
		this.retire(this.markerCount, retire);
	}

	private compileUnits (unit: number, end: number, vector: SlabEmitter | null, retry: boolean): boolean {
		const snapshot = this.snapshot;
		this.unitStart = unit;
		this.range(unit);
		this.entryStart = this.entryEnd;
		this.scopeStart = this.scopeEnd;
		this.clipStart = this.clipEnd;
		this.runs.clear();
		this.scopeOrder.clear();
		this.markerCount = 0;
		this.omitted = false;
		if (RenderSettings.RENDER_METRICS) {
			this.metrics.droppedGroupBuffers = this.droppedGroupBuffers;
			this.metrics.droppedGroupClips = this.droppedGroupClips;
		}

		this.targetBudget = this.maxTargetBytes;
		const jobCount = snapshot.clips.size / CLIP_SIZE;
		this.scopeBounds = Utils.size(this.scopeBounds, snapshot.scopes.size);
		this.clipBounds = Utils.size(this.clipBounds, snapshot.clips.size);
		this.clipAlias = Utils.size(this.clipAlias, jobCount);
		this.clipLive = Utils.sizeBooleans(this.clipLive, jobCount);
		this.clipRegions = Utils.size(this.clipRegions, jobCount * 3);
		this.previousJobs = Utils.size(this.previousJobs, jobCount);
		if (this.jobAreas.length < jobCount) this.jobAreas = new Float64Array(jobCount);
		this.clipPages.clear();
		this.clipPages.addAll(this.keptPages);
		this.clipCoverage = Utils.size(this.clipCoverage, jobCount);
		this.clipPartial = Utils.sizeBooleans(this.clipPartial, jobCount);
		this.scopeRanges = Utils.size(this.scopeRanges, snapshot.scopes.size / SCOPE_SIZE << 1);
		this.scopeBlends = Utils.size(this.scopeBlends, snapshot.scopes.size / SCOPE_SIZE);
		this.scopeRegions = Utils.size(this.scopeRegions, snapshot.scopes.size / SCOPE_SIZE * 3);
		this.levels = Utils.size(this.levels, snapshot.scopes.size / SCOPE_SIZE);
		this.scopePages.clear();
		this.scopeLevels = 0;
		this.mainSize = 0;
		this.scopeSize = 0;
		this.runStart = 0;
		this.mainPolygon = -1;
		this.mainScissor = -1;
		this.mainVector = false;
		this.polygonEntry = -1;
		this.polygonEndEntry = -1;
		this.mainCount = 0;
		this.compiledMain = 0;
		const vectors = vector?.beginPlan(retry, snapshot.vectorCount > 0, this.combined, this.viewportX, this.viewportY,
			this.viewportWidth, this.viewportHeight) === true;
		// Unit by unit, so a plan costs its range rather than the range it may end before, and budgets cut where content stops
		// fitting.
		for (; unit < end; unit++) {
			const entryFrom = this.entryEnd, scopeFrom = this.scopeEnd, clipFrom = this.clipEnd;
			this.range(unit + 1);
			if (!this.fits(unit, entryFrom, scopeFrom, clipFrom)) {
				this.entryEnd = entryFrom;
				this.scopeEnd = scopeFrom;
				this.clipEnd = clipFrom;
				break;
			}
			if (clipFrom < this.clipEnd) {
				const first = clipFrom / CLIP_SIZE, last = this.clipEnd / CLIP_SIZE;
				const alias = this.clipAlias;
				for (let job = first; job < last; job++) {
					const a = alias[job];
					if (a >= 0 && alias[a / CLIP_SIZE] === UNAVAILABLE) alias[job] = UNAVAILABLE;
				}
				this.clipCoverage.fill(-1, first, last);
				this.clipPartial.fill(false, first, last);
			}
			const orderFrom = this.scopeOrder.size;
			this.partition(entryFrom, scopeFrom, clipFrom, vectors);
			// biome-ignore lint/style/noNonNullAssertion: vectors requires an emitter.
			if (vectors && !this.compileVector(vector!, unit, clipFrom, orderFrom)) {
				this.unitEnd = unit;
				return false;
			}
		}
		this.unitEnd = unit;
		this.draws = Utils.grow(this.draws, this.mainSize, 1);
		if (this.mainVector) {
			this.mainVector = false;
			this.draws[this.mainSize++] = BOUNDARY;
		}
		this.runs.add(this.runStart, this.mainSize);
		const mainCount = this.mainCount = this.mainSize;
		if (vectors) {
			// biome-ignore lint/style/noNonNullAssertion: vectors requires an emitter.
			this.compileMain(vector!, this.compiledMain, mainCount);
			this.clipper.clipEnd();
			// biome-ignore lint/style/noNonNullAssertion: vectors requires an emitter.
			if (vector!.endPlan()) this.omitted = true;
		}
		const draws = this.draws = Utils.grow(this.draws, mainCount, this.scopeSize);
		draws.set(this.scopeDraws.subarray(0, this.scopeSize), mainCount);
		const ranges = this.scopeRanges;
		for (let r = this.scopeStart / SCOPE_SIZE << 1, n = this.scopeEnd / SCOPE_SIZE << 1; r < n; r++)
			ranges[r] += mainCount;
		this.pageLists();
		return true;
	}

	/** Compiles the vector content of the unit just partitioned, sharing the target budget: a leading main boundary (ending the
	 * earlier units' main vector run), the coverage of its produced shape clip jobs, its scope streams, then the rest of its main
	 * draws. Sets draws to `~boundary`, the jobs' coverage boundaries, and their partial flags.
	 * @param orderFrom The unit's first {@link scopeOrder} index.
	 * @returns False when a budget ends the plan before the unit. */
	private compileVector (vector: SlabEmitter, unit: number, clipFrom: number, orderFrom: number): boolean {
		vector.beginUnit(this.targetBudget, unit === this.unitStart);
		const mainFrom = this.compiledMain, mainTo = this.mainSize;
		const mainSplit = mainFrom < mainTo && this.draws[mainFrom] < 0 ? mainFrom + 1 : mainFrom;
		this.compileMain(vector, mainFrom, mainSplit);

		const snapshot = this.snapshot;
		const entries = snapshot.entries, jobs = snapshot.clips.items;
		const objects = snapshot.objects;
		const viewportX = this.viewportX, viewportY = this.viewportY;
		const viewportWidth = this.viewportWidth, viewportHeight = this.viewportHeight;
		let producing = false;
		for (let job = clipFrom, n = this.clipEnd; job < n; job += CLIP_SIZE) {
			if (!this.produced(job)) continue;
			let first = -1;
			let partial = false, run = false;
			const luminance = jobs[job + CLIP_LUMINANCE] !== 0;
			for (let e = jobs[job + CLIP_ENTRY], end = e + jobs[job + CLIP_COUNT] * ENTRY_SIZE; e < end; e += ENTRY_SIZE) {
				if (objects[entries[e + ENTRY_OBJECT]] instanceof ShapeAttachment) {
					if (!run) {
						run = true;
						if (!producing) {
							producing = true;
							this.clipper.clipEnd();
						}
						vector.viewport(viewportX - this.clipX(job), viewportY - this.clipY(job), viewportWidth, viewportHeight);
					}
					if (!vector.coverage(snapshot, e, luminance)) partial = true;
				} else if (run) {
					run = false;
					const boundary = vector.boundary();
					if (first === -1) first = boundary;
				}
			}
			if (run) {
				const boundary = vector.boundary();
				if (first === -1) first = boundary;
			}
			this.clipPartial[job / CLIP_SIZE] = partial;
			this.clipCoverage[job / CLIP_SIZE] = first;
		}

		const order = this.scopeOrder.items, ranges = this.scopeRanges;
		for (let i = orderFrom, n = this.scopeOrder.size; i < n; i++) {
			const scope = order[i], r = scope / SCOPE_SIZE << 1;
			vector.viewport(viewportX - this.scopeX(scope), viewportY - this.scopeY(scope), viewportWidth, viewportHeight);
			this.clipper.clipEnd();
			this.compileStream(vector, this.scopeDraws, ranges[r], ranges[r + 1], scope);
			this.clipper.clipEnd();
		}

		// Settle the open polygon span's page now at the main viewport, which compileMain leaves, so the next unit's budget checks
		// see it. Its clip ends with the skeleton.
		if (mainSplit < mainTo)
			this.compileMain(vector, mainSplit, mainTo);
		else
			vector.viewport(viewportX, viewportY, viewportWidth, viewportHeight);
		const budget = vector.endUnit();
		if (budget === -1) {
			this.clipper.clipEnd();
			return false;
		}
		this.targetBudget = budget;
		this.compiledMain = mainTo;
		return true;
	}

	private compileMain (vector: SlabEmitter, from: number, to: number) {
		if (from === to) return;
		vector.viewport(this.viewportX, this.viewportY, this.viewportWidth, this.viewportHeight);
		this.compileStream(vector, this.draws, from, to, -1);
	}

	/** @param targetScope The scope whose buffer the stream draws into, or -1 for the main pass. */
	private compileStream (vector: SlabEmitter, draws: Int32Array, from: number, to: number, targetScope: number) {
		const snapshot = this.snapshot;
		const entries = snapshot.entries;
		const objects = snapshot.objects;
		const clipper = this.clipper;
		for (let d = from; d < to; d++) {
			const e = draws[d];
			if (e < 0) {
				draws[d] = ~vector.boundary();
				continue;
			}
			switch (entries[e]) {
				case POLYGON_CLIP:
					clipper.clipStart(objects[entries[e + ENTRY_OBJECT]] as ClippingAttachment, snapshot.geometry,
						entries[e + ENTRY_OFFSET], entries[e + ENTRY_COUNT]);
					break;
				case POLYGON_CLIP_END:
					clipper.clipEnd();
					break;
				case VECTOR: {
					const job = this.alias(entries[e + ENTRY_CLIP]);
					let x = 0, y = 0;
					if (job !== -1 && targetScope !== -1) {
						x = this.scopeX(targetScope);
						y = this.scopeY(targetScope);
					}
					vector.shape(snapshot, e, job, x, y, clipper);
					break;
				}
				case SCOPE_END:
				case RASTER:
					break;
				default:
					throw new Error(`Unexpected entry type: ${entries[e]}`);
			}
		}
	}

	/** Sets only the view and the unit and entry ranges, for draw order sections, which walk the entries and build their markers
	 * with {@link marker}. */
	drawOrder (snapshot: RenderSnapshot, from: number, to: number, projection: Matrix4, viewportX: number, viewportY: number,
		viewportWidth: number, viewportHeight: number) {
		this.setView(snapshot, projection, viewportX, viewportY, viewportWidth, viewportHeight);
		this.clear();
		this.unitStart = from;
		this.unitEnd = to;
		this.range(from);
		this.entryStart = this.entryEnd;
		this.range(to);
		this.scopeStart = 0;
		this.scopeEnd = 0;
		this.clipStart = 0;
		this.clipEnd = 0;
		this.omitted = false;
	}

	private setView (snapshot: RenderSnapshot, projection: Matrix4, viewportX: number, viewportY: number, viewportWidth: number,
		viewportHeight: number) {
		this.snapshot = snapshot;
		this.combined.set(projection);
		this.viewportX = viewportX;
		this.viewportY = viewportY;
		this.viewportWidth = viewportWidth;
		this.viewportHeight = viewportHeight;
	}

	/** Sets the record range ends to the unit's record starts. */
	private range (unit: number) {
		const snapshot = this.snapshot;
		const i = unit * UNIT_SIZE;
		if (i < snapshot.units.size) {
			const units = snapshot.units.items;
			this.entryEnd = units[i + UNIT_ENTRY];
			this.scopeEnd = units[i + UNIT_SCOPE];
			this.clipEnd = units[i + UNIT_CLIP];
		} else {
			this.entryEnd = snapshot.entriesSize;
			this.scopeEnd = snapshot.scopes.size;
			this.clipEnd = snapshot.clips.size;
		}
	}

	/** Adds the unit's scopes and clips, its records being from the arguments to the range ends. The first unit drops what doesn't
	 * fit.
	 * @returns False when a later unit doesn't fit the target budget, its changes undone: the plan ends before it. */
	private fits (unit: number, entryFrom: number, scopeFrom: number, clipFrom: number): boolean {
		if (scopeFrom === this.scopeEnd && clipFrom === this.clipEnd) return true;
		const first = unit === this.unitStart, clips = clipFrom < this.clipEnd, scopes = scopeFrom < this.scopeEnd;
		const budget = this.targetBudget;
		const omitted = this.omitted;
		const metrics = this.metrics;
		const droppedScopes = metrics.droppedGroupBuffers, droppedClips = metrics.droppedGroupClips;
		if (!first) {
			if (clips) {
				this.savedPages.clear();
				this.savedPages.addAll(this.clipPages);
			}
			if (scopes) {
				this.savedScopePages.clear();
				this.savedScopePages.addAll(this.scopePages);
				this.savedShelves = Utils.size(this.savedShelves, this.shelves.length);
				this.savedShelves.set(this.shelves);
				this.savedLevels = this.scopeLevels;
			}
		}
		this.bounds(scopeFrom, clipFrom);
		if (clips) this.aliasClips(clipFrom);
		if (this.packScopes(scopeFrom, first)) {
			if (!clips) return true;
			this.liveClips(entryFrom);
			if (this.packClips(clipFrom, first)) return true;
			this.clipPages.clear();
			this.clipPages.addAll(this.savedPages);
		}
		if (scopes) {
			this.scopePages.clear();
			this.scopePages.addAll(this.savedScopePages);
			this.shelves.set(this.savedShelves.subarray(0, this.savedLevels * 2 * SHELF_SIZE));
			this.scopeLevels = this.savedLevels;
		}
		this.targetBudget = budget;
		this.omitted = omitted;
		metrics.droppedGroupBuffers = droppedScopes;
		metrics.droppedGroupClips = droppedClips;
		return false;
	}

	/** Keeps the packed clip pages for the next compiles until {@link clearClipPages}, each growing only within its limit: the
	 * texture size emitted sections mapped. */
	keepClipPages (limits: ArrayLike<number>) {
		this.keptPages.clear();
		this.keptPages.addAll(this.clipPages);
		this.pageLimits.clear();
		this.pageLimits.addAll(limits, 0, this.clipPages.size / RenderPlan.CLIP_PAGE_SIZE << 1);
	}

	keptClipPages (): number {
		return this.keptPages.size / RenderPlan.CLIP_PAGE_SIZE;
	}

	/** The next compiles pack clips onto empty pages again. */
	clearClipPages () {
		this.keptPages.clear();
		this.pageLimits.clear();
	}

	/** Releases the markers and runs, so the plan retains no slots or attachments. */
	clear () {
		this.retire(0, this.markerCount);
		this.markerCount = 0;
		this.runs.clear();
		this.scopeOrder.clear();
	}

	private retire (from: number, to: number) {
		const markers = this.markers;
		for (let i = from; i < to; i++)
			markers[i].clear();
	}

	private view () {
		const m = this.combined.values;
		this.projective = m[Matrix4.M30] !== 0 || m[Matrix4.M31] !== 0;
		this.flipped = MathUtils.planeFlips(m);
		this.degenerate = !MathUtils.planeInverse(m, this.inverse);
	}

	private bounds (scopeStart: number, clipStart: number) {
		const scopeEnd = this.scopeEnd, clipEnd = this.clipEnd;
		if (scopeStart === scopeEnd && clipStart === clipEnd) return;
		const snapshot = this.snapshot;
		const scopeBounds = this.scopeBounds, clipBounds = this.clipBounds;

		const clips = snapshot.clips.items;
		const m = this.combined.values;
		const ww = m[Matrix4.M33];
		const empty = this.degenerate || (!this.projective && ww <= 0);
		if (empty) {
			RenderPlan.cull(scopeBounds, scopeStart, scopeEnd, SCOPE_SIZE);
			RenderPlan.cull(clipBounds, clipStart, clipEnd, CLIP_SIZE);
			return;
		}
		const pieces = snapshot.scopeBounds.items, groups = snapshot.groupBounds.items;
		if (this.projective) {
			for (let s = scopeStart, b = (scopeStart / SCOPE_SIZE) << 2; s < scopeEnd; s += SCOPE_SIZE, b += 4)
				this.windowProjective(pieces, b, scopeBounds, s);
			for (let c = clipStart; c < clipEnd; c += CLIP_SIZE)
				this.windowProjective(groups, clips[c + CLIP_GROUP] << 2, clipBounds, c);
		} else {
			const viewportX = this.viewportX, viewportY = this.viewportY;
			const sx = this.viewportWidth / 2, sy = this.viewportHeight / 2;
			const xx = sx * (m[Matrix4.M00] / ww), xy = sx * (m[Matrix4.M01] / ww), xw = viewportX + sx * (m[Matrix4.M03] / ww + 1);
			const yx = sy * (m[Matrix4.M10] / ww), yy = sy * (m[Matrix4.M11] / ww), yw = viewportY + sy * (m[Matrix4.M13] / ww + 1);
			for (let s = scopeStart, b = (scopeStart / SCOPE_SIZE) << 2; s < scopeEnd; s += SCOPE_SIZE, b += 4)
				this.window(pieces, b, xx, xy, xw, yx, yy, yw, scopeBounds, s);
			for (let c = clipStart; c < clipEnd; c += CLIP_SIZE)
				this.window(groups, clips[c + CLIP_GROUP] << 2, xx, xy, xw, yx, yy, yw, clipBounds, c);
		}
	}

	/** Merges jobs only within a skeleton: they share a clip source entry. */
	private aliasClips (clipStart: number) {
		const clipEnd = this.clipEnd;
		const alias = this.clipAlias;
		const live = this.clipLive;
		const clips = this.snapshot.clips.items, clipBounds = this.clipBounds;
		let keyJobs = this.keyJobs;
		for (let c = clipStart; c < clipEnd; c += CLIP_SIZE) {
			const key = clips[c + CLIP_KEY];
			if (key >= keyJobs.length) this.keyJobs = keyJobs = Utils.grow(keyJobs, key, 1);
			keyJobs[key] = -1;
		}
		for (let c = clipStart; c < clipEnd; c += CLIP_SIZE) {
			const self = c / CLIP_SIZE;
			alias[self] = clipBounds[c + 2] > 0 && clipBounds[c + 3] > 0 ? this.merge(c) : this.alias(clips[c + CLIP_PARENT]);
			live[self] = false;
		}
	}

	private merge (job: number): number {
		const clips = this.snapshot.clips.items, bounds = this.clipBounds, keyJobs = this.keyJobs, previousJobs = this.previousJobs;
		const areas = this.jobAreas;
		const key = clips[job + CLIP_KEY], source = clips[job + CLIP_ENTRY], inverse = clips[job + CLIP_INVERSE];
		const parent = this.alias(clips[job + CLIP_PARENT]), remap = clips[job + CLIP_REMAP];
		const x = bounds[job], y = bounds[job + 1], x2 = x + bounds[job + 2], y2 = y + bounds[job + 3];
		const area = bounds[job + 2] * bounds[job + 3];
		const geometry = this.snapshot.geometry;
		for (let r = keyJobs[key]; r !== -1 && clips[r + CLIP_ENTRY] === source; r = previousJobs[r / CLIP_SIZE]) {
			if (clips[r + CLIP_INVERSE] !== inverse || this.alias(clips[r + CLIP_PARENT]) !== parent) continue;
			const other = clips[r + CLIP_REMAP];
			if (other !== remap
				&& (other === -1 || remap === -1 || geometry[other] !== geometry[remap] || geometry[other + 1] !== geometry[remap + 1]))
				continue;
			const ux = Math.min(x, bounds[r]), uy = Math.min(y, bounds[r + 1]);
			const uw = Math.max(x2, bounds[r] + bounds[r + 2]) - ux, uh = Math.max(y2, bounds[r + 1] + bounds[r + 3]) - uy;
			const sum = areas[r / CLIP_SIZE] + area;
			if (uw * uh > sum || Math.max(uw, uh) + RenderPlan.BORDER * 2 > this.maxClipPageSize) continue;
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

	private windowProjective (world: Float32Array, i: number, bounds: Int32Array, offset: number) {
		bounds[offset + 2] = 0;
		bounds[offset + 3] = 0;
		const wminX = world[i], wmaxX = world[i + 2];
		if (wminX > wmaxX) return;
		const wminY = world[i + 1], wmaxY = world[i + 3];
		const m = this.combined.values;
		const m30 = m[Matrix4.M30], m31 = m[Matrix4.M31], m33 = m[Matrix4.M33];
		const m00 = m[Matrix4.M00], m01 = m[Matrix4.M01], m03 = m[Matrix4.M03];
		const m10 = m[Matrix4.M10], m11 = m[Matrix4.M11], m13 = m[Matrix4.M13];
		const viewportX = this.viewportX, viewportY = this.viewportY;
		const viewportWidth = this.viewportWidth, viewportHeight = this.viewportHeight;
		const sx = viewportWidth / 2, sy = viewportHeight / 2;
		let minX = FLOAT_MAX, minY = FLOAT_MAX, maxX = -FLOAT_MAX, maxY = -FLOAT_MAX;
		let behind = 0;
		for (let corner = 0; corner < 4; corner++) {
			const x = (corner & 1) === 0 ? wminX : wmaxX, y = (corner & 2) === 0 ? wminY : wmaxY;
			const w = m30 * x + m31 * y + m33;
			if (w <= 0) {
				behind++;
				continue;
			}
			const invw = 1 / w;
			const wx = viewportX + sx * ((m00 * x + m01 * y + m03) * invw + 1);
			const wy = viewportY + sy * ((m10 * x + m11 * y + m13) * invw + 1);
			minX = Math.min(minX, wx);
			maxX = Math.max(maxX, wx);
			minY = Math.min(minY, wy);
			maxY = Math.max(maxY, wy);
		}
		if (behind === 4) return;
		// Near-horizon projections overflow int.
		const loX = viewportX - PAD - 1, hiX = viewportX + viewportWidth + PAD + 1;
		const loY = viewportY - PAD - 1, hiY = viewportY + viewportHeight + PAD + 1;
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
		const x = Math.max((minX | 0) - PAD, viewportX), y = Math.max((minY | 0) - PAD, viewportY);
		const width = Math.max(Math.min((maxX | 0) + PAD + 1, viewportX + viewportWidth) - x, 0);
		const height = Math.max(Math.min((maxY | 0) + PAD + 1, viewportY + viewportHeight) - y, 0);
		if (width <= 0 || height <= 0) return;
		bounds[offset] = x;
		bounds[offset + 1] = y;
		bounds[offset + 2] = width;
		bounds[offset + 3] = height;
	}

	private window (world: Float32Array, i: number, xx: number, xy: number, xw: number, yx: number, yy: number, yw: number,
		bounds: Int32Array, offset: number) {
		const wminX = world[i], wmaxX = world[i + 2];
		if (wminX > wmaxX) {
			bounds[offset + 2] = 0;
			bounds[offset + 3] = 0;
			return;
		}
		const wminY = world[i + 1], wmaxY = world[i + 3];
		const ax = xx * wminX, bx = xx * wmaxX, ay = xy * wminY, by = xy * wmaxY;
		const cx = yx * wminX, dx = yx * wmaxX, cy = yy * wminY, dy = yy * wmaxY;
		const minX = Math.min(ax, bx) + Math.min(ay, by) + xw;
		const maxX = Math.max(ax, bx) + Math.max(ay, by) + xw;
		const minY = Math.min(cx, dx) + Math.min(cy, dy) + yw;
		const maxY = Math.max(cx, dx) + Math.max(cy, dy) + yw;
		const viewportX = this.viewportX, viewportY = this.viewportY;
		const x = Math.max(RenderPlan.toInt(minX) - PAD, viewportX), y = Math.max(RenderPlan.toInt(minY) - PAD, viewportY);
		bounds[offset] = x;
		bounds[offset + 1] = y;
		bounds[offset + 2] = Math.max(Math.min(RenderPlan.toInt(maxX) + PAD + 1, viewportX + this.viewportWidth) - x, 0);
		bounds[offset + 3] = Math.max(Math.min(RenderPlan.toInt(maxY) + PAD + 1, viewportY + this.viewportHeight) - y, 0);
	}

	/** A special blend mode also charges its backdrop copy. When only that doesn't fit, the scope uses its fallback.
	 * @returns False when a scope doesn't fit the target budget and isn't the first unit's. */
	private packScopes (scopeStart: number, first: boolean): boolean {
		const scopes = this.snapshot.scopes.items, bounds = this.scopeBounds, blends = this.scopeBlends, levels = this.levels;
		levels.fill(0, scopeStart / SCOPE_SIZE, this.scopeEnd / SCOPE_SIZE);
		for (let s = this.scopeEnd - SCOPE_SIZE; s >= scopeStart; s -= SCOPE_SIZE) { // Children follow their parent.
			const parent = scopes[s + SCOPE_PARENT];
			if (parent !== -1 && bounds[s + 2] > 0 && bounds[s + 3] > 0)
				levels[parent / SCOPE_SIZE] = Math.max(levels[parent / SCOPE_SIZE], levels[s / SCOPE_SIZE] + 1);
		}
		for (let s = scopeStart, n = this.scopeEnd; s < n; s += SCOPE_SIZE) {
			const parent = scopes[s + SCOPE_PARENT], index = s / SCOPE_SIZE;
			let blend = scopes[s + SCOPE_BLEND];
			blends[index] = blend;
			if (parent !== -1 && bounds[parent + 2] <= 0) {
				bounds[s + 2] = 0;
				bounds[s + 3] = 0;
				continue;
			}
			const w = bounds[s + 2], h = bounds[s + 3];
			if (w <= 0 || h <= 0) continue;
			if (w <= this.maxScopeSize && h <= this.maxScopeSize) {
				const special = blend >= BLEND_DARKER_COLOR ? 1 : 0;
				if (this.place(s, levels[index], special)) continue;
				if (!first) return false;
				if (special === 1) {
					blends[index] = blend = scopes[s + SCOPE_FALLBACK];
					if (blend !== BLEND_HIDDEN && this.place(s, levels[index], 0)) {
						this.omitted = true;
						if (RenderSettings.RENDER_METRICS) this.metrics.droppedGroupBuffers++;
						continue;
					}
				}
			}
			bounds[s + 2] = 0;
			bounds[s + 3] = 0;
			this.omitted = true;
			if (RenderSettings.RENDER_METRICS) this.metrics.droppedGroupBuffers++;
		}
		return true;
	}

	/** Charges page growth as the texture's, twice for a special page: its backdrop copy is a page of its size. */
	private place (scope: number, level: number, special: number): boolean {
		const bounds = this.scopeBounds, BORDER = RenderPlan.BORDER, maxScopeSize = this.maxScopeSize;
		if (level >= this.scopeLevels) {
			const slots = (level + 1) << 1;
			if (this.shelves.length < slots * SHELF_SIZE) {
				const shelves = new Int32Array(slots * SHELF_SIZE);
				shelves.set(this.shelves);
				this.shelves = shelves;
			}
			for (let i = this.scopeLevels << 1; i < slots; i++)
				this.shelves[i * SHELF_SIZE + SHELF_PAGE] = -1;
			this.scopeLevels = level + 1;
		}
		const bw = bounds[scope + 2], bh = bounds[scope + 3], w = bw + BORDER * 2, h = bh + BORDER * 2;
		// A texel of padding keeps the window's pixel parity, so derivatives' 2x2 quads match.
		const px = (BORDER - bounds[scope]) & 1, py = (BORDER - bounds[scope + 1]) & 1;
		const limit = Math.min(maxScopeSize, Math.max(RenderSettings.BUDGET_GROUP_PAGE_SIZE, Math.max(w + px, h + py)));
		const shelves = this.shelves, s = ((level << 1) | special) * SHELF_SIZE;
		let page = shelves[s + SHELF_PAGE];
		if (page !== -1) {
			let x = shelves[s + SHELF_X], y = shelves[s + SHELF_Y], row = shelves[s + SHELF_HEIGHT], ax = (x + px) & 1;
			if (x > 0 && x + ax + w > limit) {
				x = 0;
				y += row;
				row = 0;
				ax = px;
			}
			const ay = (y + py) & 1, p = page * RenderPlan.SCOPE_PAGE_SIZE, pages = this.scopePages.items;
			const width = pages[p + RenderPlan.SCOPE_PAGE_WIDTH], height = pages[p + RenderPlan.SCOPE_PAGE_HEIGHT];
			const grownWidth = Math.max(width, x + ax + w), grownHeight = Math.max(height, y + ay + h);
			if (grownWidth <= limit && grownHeight <= limit
				&& this.charge(RenderPlan.texels(grownWidth, grownHeight) - RenderPlan.texels(width, height), special)) {
				pages[p + RenderPlan.SCOPE_PAGE_WIDTH] = grownWidth;
				pages[p + RenderPlan.SCOPE_PAGE_HEIGHT] = grownHeight;
				this.region(scope, page, x + ax + BORDER, y + ay + BORDER);
				shelves[s + SHELF_X] = x + ax + w;
				shelves[s + SHELF_Y] = y;
				shelves[s + SHELF_HEIGHT] = Math.max(row, ay + h);
				return true;
			}
		}
		if (w <= maxScopeSize && h <= maxScopeSize) {
			const ax = w + px <= maxScopeSize ? px : 0, ay = h + py <= maxScopeSize ? py : 0;
			if (this.charge(RenderPlan.texels(w + ax, h + ay), special)) {
				page = this.page(w + ax, h + ay, level, special);
				this.region(scope, page, ax + BORDER, ay + BORDER);
				shelves[s + SHELF_PAGE] = page;
				shelves[s + SHELF_X] = w + ax;
				shelves[s + SHELF_Y] = 0;
				shelves[s + SHELF_HEIGHT] = h + ay;
				return true;
			}
		}
		if (!this.charge(RenderPlan.texels(bw, bh), special)) return false;
		this.region(scope, this.page(bw, bh, level, special), 0, 0); // The texture edge clamps.
		return true;
	}

	private charge (texels: number, special: number): boolean {
		const bytes = texels * (4 << special);
		if (bytes > this.targetBudget) return false;
		this.targetBudget -= bytes;
		return true;
	}

	private region (scope: number, page: number, x: number, y: number) {
		const r = scope / SCOPE_SIZE * 3;
		this.scopeRegions[r] = page;
		this.scopeRegions[r + 1] = x;
		this.scopeRegions[r + 2] = y;
	}

	private page (width: number, height: number, level: number, special: number): number {
		const page = this.scopePages.size / RenderPlan.SCOPE_PAGE_SIZE;
		this.scopePages.add(width, height, level, special);
		return page;
	}

	private pageLists () {
		const order = this.scopeOrder.items, regions = this.scopeRegions, pages = this.scopePages.items;
		const count = this.scopeOrder.size, pageCount = this.scopePages.size / RenderPlan.SCOPE_PAGE_SIZE;
		const starts = this.pageStarts = Utils.size(this.pageStarts, pageCount + 1);
		const list = this.pageScopes = Utils.size(this.pageScopes, count);
		starts.fill(0, 0, pageCount + 1);
		for (let i = 0; i < count; i++)
			starts[regions[order[i] / SCOPE_SIZE * 3]]++;
		for (let p = 1; p < pageCount; p++)
			starts[p] += starts[p - 1];
		for (let i = count - 1; i >= 0; i--)
			list[--starts[regions[order[i] / SCOPE_SIZE * 3]]] = order[i];
		starts[pageCount] = count;
		const pageOrder = this.pageOrder;
		pageOrder.clear();
		for (let level = 0; level < this.scopeLevels; level++)
			for (let special = 0; special < 2; special++)
				for (let p = 0; p < pageCount; p++)
					if (starts[p] < starts[p + 1] && pages[p * RenderPlan.SCOPE_PAGE_SIZE + RenderPlan.SCOPE_PAGE_LEVEL] === level
						&& pages[p * RenderPlan.SCOPE_PAGE_SIZE + RenderPlan.SCOPE_PAGE_SPECIAL] === special) pageOrder.add(p);
	}

	private liveClips (entryStart: number) {
		const snapshot = this.snapshot;
		const entries = snapshot.entries, scopes = snapshot.scopes.items, scopeBounds = this.scopeBounds;
		for (let e = entryStart, n = this.entryEnd, culledDepth = 0; e < n; e += ENTRY_SIZE) {
			switch (entries[e]) {
				case POLYGON_CLIP:
				case POLYGON_CLIP_END:
				case CLIP_SOURCE:
					break;
				case SCOPE: {
					const scope = entries[e + ENTRY_SCOPE];
					if (culledDepth > 0 || scopeBounds[scope + 2] <= 0 || scopeBounds[scope + 3] <= 0) culledDepth++;
					break;
				}
				case SCOPE_END: {
					if (culledDepth > 0) {
						culledDepth--;
						break;
					}
					const scope = entries[e + ENTRY_SCOPE];
					if (scopes[scope + SCOPE_CLIP] !== -1) this.live(scopes[scope + SCOPE_CLIP]);
					break;
				}
				case SEPARATOR:
					if (entries[e + ENTRY_CLIP] !== -1) this.live(entries[e + ENTRY_CLIP]);
					break;
				default:
					if (culledDepth === 0 && entries[e + ENTRY_CLIP] !== -1) this.live(entries[e + ENTRY_CLIP]);
			}
		}
	}

	private live (job: number) {
		job = this.alias(job);
		const clips = this.snapshot.clips.items;
		const live = this.clipLive;
		while (job >= 0 && !live[job / CLIP_SIZE]) {
			live[job / CLIP_SIZE] = true;
			job = this.alias(clips[job + CLIP_PARENT]);
		}
	}

	/** Parent and child use different pages to avoid sampling the render target.
	 * @returns False when a clip doesn't fit the target budget and isn't the first unit's. */
	private packClips (clipStart: number, first: boolean): boolean {
		const regions = this.clipRegions, jobs = this.snapshot.clips.items, bounds = this.clipBounds, alias = this.clipAlias;
		const live = this.clipLive, BORDER = RenderPlan.BORDER;
		for (let job = clipStart / CLIP_SIZE, r = job * 3, c = clipStart, end = this.clipEnd / CLIP_SIZE; job < end;
			job++, r += 3, c += CLIP_SIZE) {
			regions[r] = -1;
			if (!live[job] || alias[job] !== c) continue;
			let parent = this.alias(jobs[c + CLIP_PARENT]);
			if (parent >= 0) parent = this.alias(parent); // The parent's job may have failed above.
			if (parent === UNAVAILABLE) {
				alias[job] = UNAVAILABLE;
				this.omitted = true;
				if (RenderSettings.RENDER_METRICS) this.metrics.droppedGroupClips++;
				continue;
			}
			const avoid = parent === -1 ? -1 : regions[(parent / CLIP_SIZE) * 3];
			const packed = this.pack(bounds[c + 2] + BORDER * 2, bounds[c + 3] + BORDER * 2, avoid, regions, r);
			if (packed !== 1) {
				if (packed === 0 && !first) return false;
				alias[job] = UNAVAILABLE;
				this.omitted = true;
				if (RenderSettings.RENDER_METRICS) this.metrics.droppedGroupClips++;
			}
		}
		return true;
	}

	/** Returns 1 when packed, 0 when over the target budget, -1 when too large. */
	private pack (clipW: number, clipH: number, avoid: number, regions: Int32Array, r: number): number {
		const max = Math.min(this.maxClipPageSize,
			Math.max(RenderSettings.BUDGET_CLIP_PAGE_SIZE, RenderPlan.nextPowerOfTwo(Math.max(clipW, clipH))));
		if (clipW > max || clipH > max) return -1;
		const texelBytes = this.r8Target ? 1 : 4;
		const pages = this.clipPages, CLIP_PAGE_SIZE = RenderPlan.CLIP_PAGE_SIZE;
		const CLIP_PAGE_WIDTH = RenderPlan.CLIP_PAGE_WIDTH, CLIP_PAGE_HEIGHT = RenderPlan.CLIP_PAGE_HEIGHT;
		const items = pages.items;
		const limits = this.pageLimits.items;
		for (let p = 0, kept = this.keptPages.size; p < pages.size; p += CLIP_PAGE_SIZE) {
			if (p === avoid) continue;
			const w0 = items[p + CLIP_PAGE_WIDTH], h0 = items[p + CLIP_PAGE_HEIGHT];
			let w = w0, h = h0, maxW = max, maxH = max;
			if (p < kept) {
				const l = p / CLIP_PAGE_SIZE << 1;
				maxW = Math.min(max, limits[l]);
				maxH = Math.min(max, limits[l + 1]);
			}
			let x = items[p + CLIP_PAGE_SHELF_X], y = items[p + CLIP_PAGE_SHELF_Y], shelf = items[p + CLIP_PAGE_SHELF_HEIGHT];
			while (true) {
				if (x + clipW <= w && y + clipH <= h) break;
				if (x > 0 && clipW <= w && y + shelf + clipH <= h) {
					y += shelf;
					x = 0;
					shelf = 0;
					continue;
				}
				const needW = Math.max(x + clipW, w + 1), needH = Math.max((x > 0 ? y + shelf : y) + clipH, h + 1);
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
			if (x === -1) continue;
			const grow = (w * h - w0 * h0) * texelBytes;
			if (grow > this.targetBudget) continue;
			this.targetBudget -= grow;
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
		const w = RenderResources.clipPageSize(clipW, 0, max), h = RenderResources.clipPageSize(clipH, 0, max);
		const need = w * h * texelBytes;
		if (need > this.targetBudget) return 0;
		this.targetBudget -= need;
		regions[r] = pages.size;
		regions[r + 1] = 0;
		regions[r + 2] = 0;
		pages.add(w, h, clipW);
		pages.add(0, clipH);
		return 1;
	}

	/** Appends the unit's entries to the streams: its main draws after the plan's earlier units', its scope streams to the scope
	 * draws. With vector producers (shape clip coverage, vector content in scope streams), which compile before its main draws, it
	 * first ends an open main vector run: the main draws then start with that boundary. */
	private partition (entryFrom: number, scopeFrom: number, clipFrom: number, vectors: boolean) {
		const streams = 1 + (this.scopeEnd - scopeFrom) / SCOPE_SIZE, base = scopeFrom / SCOPE_SIZE;
		let counts = this.counts;
		if (this.streamPolygon.length < streams) this.streamPolygon = new Int32Array(streams);
		if (this.streamScissor.length < streams) this.streamScissor = new Int32Array(streams);
		if (this.streamVector.length < streams) this.streamVector = new Array<boolean>(streams).fill(false);
		this.scopeVector = false;
		let total = this.scopeSize;
		if (streams === 1) { // No clip syncs without scopes.
			const need = ((this.entryEnd - entryFrom) / ENTRY_SIZE << 2) + 2;
			if (this.draws.length < this.mainSize + need) this.draws = Utils.grow(this.draws, this.mainSize, need);
		} else {
			if (counts.length < streams + 1) this.counts = counts = new Int32Array(streams + 1);
			counts.fill(0, 0, streams + 1);
			this.partitionStreams(false, entryFrom, scopeFrom, streams);
			for (let i = 2; i <= streams; i++) {
				const count = counts[i];
				counts[i] = total;
				total += count;
			}
			const ranges = this.scopeRanges;
			for (let i = 2; i <= streams; i++)
				ranges[base + i - 2 << 1] = counts[i];
			this.draws = Utils.grow(this.draws, this.mainSize, counts[1] + 2);
			this.scopeDraws = Utils.grow(this.scopeDraws, this.scopeSize, total - this.scopeSize);
		}
		if (vectors && this.mainVector && (this.scopeVector || (clipFrom < this.clipEnd && this.shapeCoverage(clipFrom)))) {
			this.mainVector = false;
			this.draws[this.mainSize++] = BOUNDARY;
		}
		this.partitionStreams(true, entryFrom, scopeFrom, streams);
		if (streams > 1) {
			const ranges = this.scopeRanges;
			for (let i = 2, r = (base << 1) + 1; i <= streams; i++, r += 2)
				ranges[r] = counts[i];
			this.scopeSize = total;
		}
	}

	private shapeCoverage (clipFrom: number): boolean {
		const snapshot = this.snapshot;
		const jobs = snapshot.clips.items, entries = snapshot.entries;
		const objects = snapshot.objects;
		for (let job = clipFrom, n = this.clipEnd; job < n; job += CLIP_SIZE) {
			if (!this.produced(job)) continue;
			for (let e = jobs[job + CLIP_ENTRY], end = e + jobs[job + CLIP_COUNT] * ENTRY_SIZE; e < end; e += ENTRY_SIZE)
				if (objects[entries[e + ENTRY_OBJECT]] instanceof ShapeAttachment) return true;
		}
		return false;
	}

	/** Counts or fills the unit's streams. The main stream's state carries across units. Counting leaves it
	 * unchanged. */
	private partitionStreams (fill: boolean, entryFrom: number, scopeFrom: number, streams: number) {
		const snapshot = this.snapshot;
		const entries = snapshot.entries, scopeBounds = this.scopeBounds;
		const stack = this.stack;
		stack.clear();
		const streamPolygon = this.streamPolygon, streamScissor = this.streamScissor;
		const streamVector = this.streamVector;
		if (streams > 1) {
			streamPolygon.fill(-1, 1, streams);
			streamScissor.fill(-1, 1, streams);
			streamVector.fill(false, 1, streams);
		}
		streamPolygon[0] = this.mainPolygon;
		streamScissor[0] = this.mainScissor;
		streamVector[0] = this.mainVector;
		let stream = 0, culledDepth = 0;
		let polygonEntry = this.polygonEntry, polygonEndEntry = this.polygonEndEntry;
		for (let i = entryFrom, n = this.entryEnd; i < n; i += ENTRY_SIZE) {
			switch (entries[i]) {
				case POLYGON_CLIP:
					polygonEntry = i;
					if (culledDepth === 0) {
						if (streamPolygon[stream] !== -1) this.emit(fill, stream, polygonEndEntry);
						streamPolygon[stream] = i;
						this.emit(fill, stream, i);
					}
					break;
				case POLYGON_CLIP_END:
					polygonEntry = -1;
					polygonEndEntry = i;
					if (culledDepth === 0) {
						streamPolygon[stream] = -1;
						this.emit(fill, stream, i);
					}
					break;
				case SCOPE: {
					const scope = entries[i + ENTRY_SCOPE];
					if (culledDepth > 0 || scopeBounds[scope + 2] <= 0 || scopeBounds[scope + 3] <= 0) {
						culledDepth++;
						break;
					}
					if (this.unavailable(snapshot.scopes.items[scope + SCOPE_CLIP])) {
						if (fill) {
							this.omitted = true;
							if (RenderSettings.RENDER_METRICS) this.metrics.droppedGroupBuffers++;
						}
						culledDepth++;
						break;
					}
					stack.add(stream);
					stream = 1 + (scope - scopeFrom) / SCOPE_SIZE;
					streamPolygon[stream] = -1;
					break;
				}
				case SCOPE_END:
					if (culledDepth > 0) {
						culledDepth--;
						break;
					}
					this.boundary(fill, stream);
					stream = stack.pop();
					this.boundary(fill, stream);
					this.emit(fill, stream, i);
					if (fill) this.scopeOrder.add(entries[i + ENTRY_SCOPE]);
					break;
				case CLIP_SOURCE:
					break;
				case SEPARATOR:
					this.boundary(fill, stream);
					if (fill) {
						this.runs.add(this.runStart, this.mainSize);
						this.runStart = this.mainSize;
						const marker = Marker.pooled(this.markers, this.markerCount++);
						this.marker(marker, i);
						if (this.unavailable(entries[i + ENTRY_CLIP]))
							marker.groupClipMissing = true;
						else
							marker.groupClipJob = entries[i + ENTRY_CLIP];
					}
					break;
				default:
					if (culledDepth > 0) break;
					if (this.unavailable(entries[i + ENTRY_CLIP])) break;
					if (streamPolygon[stream] !== polygonEntry) {
						// End first, the clipper ignores starts while active.
						if (streamPolygon[stream] !== -1 && polygonEntry !== -1) this.emit(fill, stream, polygonEndEntry);
						streamPolygon[stream] = polygonEntry;
						this.emit(fill, stream, polygonEntry !== -1 ? polygonEntry : polygonEndEntry);
					}
					if (entries[i] === VECTOR) {
						const scissor = entries[i + ENTRY_SCISSOR];
						if (streamScissor[stream] !== scissor) {
							this.boundary(fill, stream);
							streamScissor[stream] = scissor;
						}
						streamVector[stream] = true;
						if (stream !== 0) this.scopeVector = true;
					} else
						this.boundary(fill, stream);
					this.emit(fill, stream, i);
			}
		}
		if (fill) {
			this.mainPolygon = streamPolygon[0];
			this.mainScissor = streamScissor[0];
			this.mainVector = streamVector[0];
			this.polygonEntry = polygonEntry;
			this.polygonEndEntry = polygonEndEntry;
		}
	}

	private emit (fill: boolean, stream: number, entry: number) {
		if (!fill)
			this.counts[stream + 1]++;
		else if (stream === 0)
			this.draws[this.mainSize++] = entry;
		else
			this.scopeDraws[this.counts[stream + 1]++] = entry;
	}

	private boundary (fill: boolean, stream: number) {
		if (!this.streamVector[stream]) return;
		this.streamVector[stream] = false;
		this.emit(fill, stream, BOUNDARY);
	}

	/** Sets the marker from a SEPARATOR entry, without a group clip. */
	marker (marker: Marker, entry: number) {
		const snapshot = this.snapshot;
		const entries = snapshot.entries;
		const objects = snapshot.objects;
		const objectIndex = entries[entry + ENTRY_OBJECT];
		marker.slot = objects[objectIndex] as Slot;
		marker.skeleton = objects[objectIndex + 1] as Skeleton;
		marker.transform.set(this.combined);
		this.tint(marker, entries[entry + ENTRY_TINT]);
		marker.polygonClipVertices.clear();
		const polygon = entries[entry + ENTRY_POLYGON_CLIP];
		if (polygon === -1) {
			marker.polygonClipId = -1;
			marker.polygonClipAttachment = null;
		} else {
			marker.polygonClipId = entries[entry + ENTRY_POLYGON_CLIP_ID];
			marker.polygonClipAttachment = objects[entries[polygon + ENTRY_OBJECT]] as ClippingAttachment;
			marker.polygonClipVertices.addAll(snapshot.geometry, entries[polygon + ENTRY_OFFSET], entries[polygon + ENTRY_COUNT]);
		}
		const scissor = entries[entry + ENTRY_SCISSOR];
		marker.scissor = scissor !== -1;
		if (scissor === -1)
			marker.scissorBounds.set(0, 0, 0, 0);
		else {
			const rect = this.scissorRect;
			this.scissor(scissor, rect);
			marker.scissorBounds.set(rect[0], rect[1], rect[2], rect[3]);
		}
		marker.clearGroupClip();
	}

	/** Writes the window rect of a scissor ({@link RenderSnapshot.ENTRY_SCISSOR}): the viewport pixels whose centers are within
	 * the window bounds of its two corners. It matches the scissor's rectangle unless the view rotates or skews the skeleton
	 * plane. A corner behind a projective view scissors to the viewport.
	 * @param rect Receives x, y, width, height. */
	scissor (offset: number, rect: Int32Array) {
		const g = this.snapshot.geometry, m = this.combined.values;
		const m30 = m[Matrix4.M30], m31 = m[Matrix4.M31], m33 = m[Matrix4.M33];
		const sx = this.viewportWidth / 2, sy = this.viewportHeight / 2;
		let x1 = this.viewportX, y1 = this.viewportY, x2 = x1 + this.viewportWidth, y2 = y1 + this.viewportHeight;
		const ax = g[offset], ay = g[offset + 1], bx = g[offset + 2], by = g[offset + 3];
		const aw = m30 * ax + m31 * ay + m33, bw = m30 * bx + m31 * by + m33;
		if (aw > 0 && bw > 0) {
			const m00 = m[Matrix4.M00], m01 = m[Matrix4.M01], m03 = m[Matrix4.M03];
			const m10 = m[Matrix4.M10], m11 = m[Matrix4.M11], m13 = m[Matrix4.M13];
			const wax = x1 + sx * ((m00 * ax + m01 * ay + m03) / aw + 1), way = y1 + sy * ((m10 * ax + m11 * ay + m13) / aw + 1);
			const wbx = x1 + sx * ((m00 * bx + m01 * by + m03) / bw + 1), wby = y1 + sy * ((m10 * bx + m11 * by + m13) / bw + 1);
			const left = RenderPlan.pixel(Math.min(wax, wbx), x1, x2), bottom = RenderPlan.pixel(Math.min(way, wby), y1, y2);
			x2 = RenderPlan.pixel(Math.max(wax, wbx), x1, x2);
			y2 = RenderPlan.pixel(Math.max(way, wby), y1, y2);
			x1 = left;
			y1 = bottom;
		}
		rect[0] = x1;
		rect[1] = y1;
		rect[2] = x2 - x1;
		rect[3] = y2 - y1;
	}

	private tint (marker: Marker, state: number) {
		if (state === -1) {
			marker.tint.set(1, 1, 1, 1);
			return;
		}
		const geometry = this.snapshot.geometry;
		marker.tint.set(geometry[state + TINT_MARKER], geometry[state + TINT_MARKER + 1], geometry[state + TINT_MARKER + 2],
			geometry[state + TINT_MARKER + 3]);
	}

	/** Resolves a clip reference to its live job, -1 for none, or less than -1 when {@link unavailable}. */
	alias (job: number): number {
		return job < this.clipStart || job >= this.clipEnd ? -1 : this.clipAlias[job / CLIP_SIZE];
	}

	/** True for a live job that isn't aliased: producers render it. */
	produced (job: number): boolean {
		if (job < this.clipStart || job >= this.clipEnd) return false;
		const index = job / CLIP_SIZE;
		return this.clipLive[index] && this.clipAlias[index] === job;
	}

	/** The atlas page index of a live job. */
	clipPage (job: number): number {
		return Math.floor(this.clipRegions[job / CLIP_SIZE * 3] / RenderPlan.CLIP_PAGE_SIZE);
	}

	/** Window X that maps to x 0 of the job's atlas page. */
	clipX (job: number): number {
		return this.clipBounds[job] - this.clipRegions[job / CLIP_SIZE * 3 + 1] - RenderPlan.BORDER;
	}

	/** Window Y that maps to y 0 of the job's atlas page. */
	clipY (job: number): number {
		return this.clipBounds[job + 1] - this.clipRegions[job / CLIP_SIZE * 3 + 2] - RenderPlan.BORDER;
	}

	/** Window X that maps to x 0 of the scope's page. */
	scopeX (scope: number): number {
		return this.scopeBounds[scope] - this.scopeRegions[scope / SCOPE_SIZE * 3 + 1];
	}

	/** Window Y that maps to y 0 of the scope's page. */
	scopeY (scope: number): number {
		return this.scopeBounds[scope + 1] - this.scopeRegions[scope / SCOPE_SIZE * 3 + 2];
	}

	/** True when the job couldn't be produced: its consumers were omitted. */
	unavailable (job: number): boolean {
		return job >= this.clipStart && job < this.clipEnd && this.clipAlias[job / CLIP_SIZE] === UNAVAILABLE;
	}

	runCount (): number {
		return this.runs.size >> 1;
	}

	/** Writes a quad covering a window rect: 4 vertices of x,y on the skeleton plane then s,t (0 for the rect's left/bottom edge,
	 * 1 for its right/top), wound clockwise in world space.
	 * @param vertices At least 16 floats. */
	compositeQuad (x: number, y: number, width: number, height: number, vertices: NumberArrayLike) {
		const vw = this.viewportWidth, vh = this.viewportHeight;
		const x0 = (x - this.viewportX) * 2 / vw - 1, y0 = (y - this.viewportY) * 2 / vh - 1;
		const x1 = x0 + width * 2 / vw, y1 = y0 + height * 2 / vh;
		const corners = this.corners;
		corners[0] = x0;
		corners[1] = y0;
		corners[2] = x0;
		corners[3] = y1;
		corners[4] = x1;
		corners[5] = y1;
		corners[6] = x1;
		corners[7] = y0;
		MathUtils.planeUnproject(this.inverse, corners, 8);
		this.quad(vertices, 0, corners[0], corners[1], corners[2], corners[3], corners[4], corners[5], corners[6], corners[7]);
	}

	/** Writes 0 to 2 quads laid out as {@link compositeQuad} covering a window rect clipped at the visible horizon, for projective
	 * views. Their s,t don't map the rect: sample at window coordinates.
	 * @param vertices At least 32 floats.
	 * @returns The number of quads. */
	compositeQuadsHorizon (x: number, y: number, width: number, height: number, vertices: NumberArrayLike): number {
		const vw = this.viewportWidth, vh = this.viewportHeight;
		const inv = this.inverse, poly = this.polygon;
		const x0 = (x - this.viewportX) * 2 / vw - 1, y0 = (y - this.viewportY) * 2 / vh - 1;
		const x1 = x0 + width * 2 / vw, y1 = y0 + height * 2 / vh;
		const n = MathUtils.planeClipHorizon(inv, x0, y0, x1, y1, vw, vh, poly);
		if (n < 6) return 0;
		MathUtils.planeUnproject(inv, poly, n);
		this.quad(vertices, 0, poly[0], poly[1], poly[2], poly[3], poly[4], poly[5], n >= 8 ? poly[6] : poly[4],
			n >= 8 ? poly[7] : poly[5]);
		if (n < 10) return 1;
		this.quad(vertices, 16, poly[0], poly[1], poly[6], poly[7], poly[8], poly[9], poly[8], poly[9]);
		return 2;
	}

	private quad (vertices: NumberArrayLike, o: number, ax: number, ay: number, bx: number, by: number, cx: number, cy: number,
		dx: number, dy: number) {
		const flipped = this.flipped;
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

	private static texels (width: number, height: number): number {
		return RenderResources.bufferSize(width) * RenderResources.bufferSize(height);
	}

	/** The first pixel whose center is at or after a window coordinate, within min and max. */
	private static pixel (coordinate: number, min: number, max: number): number {
		return Math.ceil(Math.min(Math.max(coordinate - 0.5, min), max));
	}

	private static cull (bounds: Int32Array, start: number, end: number, size: number) {
		for (let i = start; i < end; i += size) {
			bounds[i + 2] = 0;
			bounds[i + 3] = 0;
		}
	}

	/** Truncates toward zero and saturates at the int range, NaN to 0. */
	private static toInt (value: number): number {
		return Number.isNaN(value) ? 0 : value >= INT_MAX ? INT_MAX : value <= -2147483648 ? -2147483648 : Math.trunc(value);
	}

	/** The smallest power of two greater than or equal to the value. */
	static nextPowerOfTwo (value: number): number {
		if (value === 0) return 1;
		value--;
		value |= value >> 1;
		value |= value >> 2;
		value |= value >> 4;
		value |= value >> 8;
		value |= value >> 16;
		return value + 1;
	}
}
