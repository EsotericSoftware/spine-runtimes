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

import { BlendMode } from "../BlendMode.js";
import type { Metrics } from "../render/Metrics.js";
import { RenderCommands } from "../render/RenderCommands.js";
import { RenderSettings } from "../render/RenderSettings.js";
import { MathUtils, type NumberArrayLike, Utils } from "../Utils.js";
import type { BinCacheEntry } from "./BinCacheEntry.js";
import type { PathEmitter } from "./PathEmitter.js";
import { ShapeCompiler } from "./ShapeCompiler.js";
import { Sink } from "./Sink.js";
import type { Space } from "./Space.js";

const AA_HEADROOM = 8;
const MERGE_HEADROOM = 32;
const COLOR_FLOATS = 16;
const MESH_VERTEX_SIZE = RenderCommands.MESH_VERTEX_SIZE, QUAD_FLOATS = MESH_VERTEX_SIZE * 4;
const BLEND_NORMAL = BlendMode.Normal, BLEND_ADDITIVE = BlendMode.Additive;
const FLOAT_MAX = MathUtils.floatMax, INT_MAX = 2147483647;

/** Nanoseconds for {@link RenderSettings.DEBUG_PROFILE}. */
function nanoTime (): number {
	return performance.now() * 1e6;
}

/** The pipeline's tail: bins a style's outline into slabs written to the current batch and data page, or hands the outline to
 * {@link pathEmitter}.
 * @internal */
export class Binner extends Sink {
	static readonly RUN_MODE = 0xff;
	static readonly RUN_POLYGON_SHIFT = 8;
	static readonly RUN_POLYGON_PAGE = 0xff << Binner.RUN_POLYGON_SHIFT;
	/** Blend runs: first slab, key, and the draw order of the entry starting the run. */
	static readonly RUN_SIZE = 3;

	/** Slab record: list texel, segment count (negative for a feather composite), color record, appearance. List entries are their
	 * segment's texel back from the list, so a shape's segments and lists move as a block. */
	static readonly SLAB_LIST = 0;
	static readonly SLAB_COUNT = 1;
	static readonly SLAB_COLOR = 2;
	static readonly SLAB_APPEARANCE = 3;
	static readonly MAX_SLAB_SEGMENTS = 256; // Shader loop bound.
	static readonly MAX_SLABS = 16384; // Short indices.
	static readonly AA_PAD = 1.5; // Screen pixels.

	pixelsPerUnit = 0;
	viewX = 0;
	viewY = 0;
	viewWidth = 0;
	viewHeight = 0;
	padScale = 1; // See Space.padScale.
	maxDataFloats = 1024 * RenderCommands.DATA_WIDTH * 4;
	maxBatchSlabs = Binner.MAX_SLABS;
	rotated = false; // Rotated: (x,y) -> (y,-x), a plain swap would reverse winding.
	drop = false;
	/** A shape dropped for the rest of a data or mesh page holding other content: the next page may fit it. */
	pageFull = false;
	meshFull = false;
	/** A mesh full shape retries on the next mesh page, so a capture doesn't retry uncached in the same room. */
	meshRetry = false;
	blendMode: number = BLEND_NORMAL;
	polygonRecord = -1;
	/** How additive the shape is when {@link blendMode} is additive, 0-255. */
	additive = 255;
	/** {@link RenderConfig.linearColorSpace}. */
	linearColorSpace = false;

	/** The current data page, which {@link SlabProduct} pages. */
	data: Float32Array = Utils.emptyf;
	dataSize = 0;
	/** Unique per data page and product: paste reuse keys on it. */
	dataPageId = -1;
	vertices: Float32Array = Utils.emptyf;
	verticesStart = 0;
	verticesSize = 0;
	slabs = 0;
	featherSlabs = 0;
	bounded = false;
	boundsMinX = 0;
	boundsMinY = 0;
	boundsMaxX = 0;
	boundsMaxY = 0;
	blendRuns: Int32Array = Utils.emptyi;
	blendRunsSize = 0;
	blendRunKey = -1;
	polygonPageBits = 0;
	/** The {@link RenderSnapshot.ENTRY_DRAW_ORDER} of the entry binning. */
	drawIndex = -1;

	pathEmitter: PathEmitter | null = null;

	/** Must be set by {@link begin} or {@link emitCached} before binning. */
	bone!: Space;
	private ba = 0;
	private bb = 0;
	private bc = 0;
	private bd = 0;
	private bworldX = 0;
	private bworldY = 0;
	private viewLoY = 0;
	private viewHiY = 0;
	shapeR = 0;
	shapeG = 0;
	shapeB = 0;
	shapeA = 0;
	private finalR = 0;
	private finalG = 0;
	private finalB = 0;
	private finalA = 0;
	darkR = 0;
	darkG = 0;
	darkB = 0;
	styleR = 0;
	styleG = 0;
	styleB = 0;
	styleA = 0;
	private compositeR = 0;
	private compositeG = 0;
	private compositeB = 0;
	private compositeA = 0;
	hasDark = false;
	paintRecord = 0;
	featherRecord = 0;
	private colorRecord = 0;
	private recordMark = -1;
	private markVertices = 0;
	private markSlabs = 0;
	private appearance = 0;
	private aaScale = 0;
	private clampMinX = 0;
	private clampMaxX = 0;
	private innerFill = false;

	segments: Float32Array = Utils.emptyf;
	segmentsSize = 0;
	private bounds: Float32Array = Utils.emptyf;
	private eventY: Float32Array = Utils.emptyf;
	private segmentsBase = 0;
	private mx0 = 0;
	private my0 = 0;
	private mcx = 0;
	private mcy = 0;
	private mendX = 0;
	private mendY = 0;
	private mminX = 0;
	private mmaxX = 0;
	private mminY = 0;
	private mmaxY = 0;
	private msegments = 0;
	private cstart = 0;
	private cminX = 0;
	private cmaxX = 0;
	private cminY = 0;
	private cmaxY = 0;
	private dropLocal = 0;
	private sminX = 0;
	private smaxX = 0;
	private sminY = 0;
	private smaxY = 0;
	private eventSegment: Int32Array = Utils.emptyi;
	private activeIndex: Int32Array = Utils.emptyi;
	private mergeMark: Int32Array = Utils.emptyi;
	private mergeId = 0;
	private active: Int32Array = new Int32Array(16);
	private slabActive: Int32Array = new Int32Array(16);

	// Holds back one slab so shared vertices are bit-identical, no cracks.
	private held = false;
	private py0 = 0;
	private py1 = 0;
	private pminX = 0;
	private pmaxX = 0;
	private pbottomMin = 0;
	private pbottomMax = 0;
	private precord = 0;
	private pcount = 0;

	private capture: BinCacheEntry | null = null;
	private captureBlockStart = 0;
	private recordEnd = 0;
	private limitFloats = 0;
	private limitExceeded = false;
	private capturePad = -1;
	private captureQuads: Float32Array = new Float32Array(128);
	private captureQuadsSize = 0;

	/** Must be set before the first frame. */
	metrics!: Metrics;
	droppedContent = 0; // Not only a metric: detects partial clip coverage.
	private shapeSlabSegments = 0;
	private shapeMaxSegmentsPerPixel = 0;
	private shapeBinnedSegments = 0;
	private shapePixels = 0;
	private shapeSegmentChecks = 0;
	private pixelAreaScale = 0;
	private insideView = false;

	beginFrame () {
		this.droppedContent = 0;
		if (RenderSettings.RENDER_METRICS) {
			const metrics = this.metrics;
			metrics.binNanos = metrics.sortNanos = metrics.sweepNanos = metrics.cacheNanos = 0;
			metrics.slabs = 0;
			metrics.slabSegments = 0;
			metrics.binnedSegments = 0;
			metrics.maxSegmentsPerPixel = 0;
			metrics.vectorPixels = 0;
			metrics.segmentChecks = 0;
			metrics.cacheHits = 0;
			metrics.cacheMisses = 0;
			metrics.dynamicStyles = 0;
		}
	}

	beginPlan () {
		this.blendMode = BLEND_NORMAL;
		this.polygonRecord = -1;
		this.slabs = this.featherSlabs = 0;
		this.beginBatch();
	}

	beginBatch () {
		if (RenderSettings.RENDER_METRICS) this.metrics.slabs += this.slabs + this.featherSlabs;
		this.verticesSize = this.verticesStart;
		this.slabs = 0;
		this.featherSlabs = 0;
		this.boundsMinX = this.boundsMinY = FLOAT_MAX;
		this.boundsMaxX = this.boundsMaxY = -FLOAT_MAX;
		this.recordMark = -1;
		this.blendRunsSize = 0;
		this.blendRunKey = -1;
		this.polygonPageBits = 0;
	}

	private blendBits (): number {
		return this.blendMode === BLEND_ADDITIVE ? BLEND_NORMAL : this.blendMode;
	}

	private splitRun () {
		const key = this.blendBits() | this.polygonPageBits;
		if (key === this.blendRunKey) return;
		this.blendRunKey = key;
		this.addRun(this.slabs, key);
	}

	private addRun (slab: number, key: number) {
		let runs = this.blendRuns;
		const size = this.blendRunsSize;
		if (runs.length < size + Binner.RUN_SIZE) this.blendRuns = runs = Utils.grow(runs, size, Binner.RUN_SIZE);
		runs[size] = slab;
		runs[size + 1] = key;
		runs[size + 2] = this.drawIndex;
		this.blendRunsSize = size + Binner.RUN_SIZE;
	}

	truncateRuns (size: number, key: number) {
		this.blendRunsSize = size;
		this.blendRunKey = key;
	}

	repageRuns (fromRun: number, fromSlab: number, bits: number) {
		const RUN_SIZE = Binner.RUN_SIZE, RUN_POLYGON_PAGE = Binner.RUN_POLYGON_PAGE;
		let items = this.blendRuns;
		const n = this.blendRunsSize;
		for (let i = fromRun; i < n; i += RUN_SIZE)
			items[i + 1] = items[i + 1] & ~RUN_POLYGON_PAGE | bits;
		if (fromRun === n || items[fromRun] > fromSlab) {
			const previous = fromRun >= RUN_SIZE;
			const key = (previous ? items[fromRun - RUN_SIZE + 1] : this.blendBits()) & ~RUN_POLYGON_PAGE | bits;
			const order = previous ? items[fromRun - 1] : this.drawIndex;
			items = this.blendRuns = Utils.grow(this.blendRuns, n, RUN_SIZE);
			items.copyWithin(fromRun + RUN_SIZE, fromRun, n);
			items[fromRun] = fromSlab;
			items[fromRun + 1] = key;
			items[fromRun + 2] = order;
			this.blendRunsSize = n + RUN_SIZE;
		}
		this.blendRunKey = this.blendRunKey === -1 ? -1 : this.blendRunKey & ~RUN_POLYGON_PAGE | bits;
		this.polygonPageBits = bits;
	}

	suspendDark (): boolean {
		const had = this.hasDark;
		this.hasDark = false;
		return had;
	}

	restoreDark (hasDark: boolean) {
		this.hasDark = hasDark;
	}

	/** Shape color is the light tint. Style color multiplies evaluated paint before dark tint. Without dark, shape color includes
	 * style color. */
	dark (darkR: number, darkG: number, darkB: number, styleR: number, styleG: number, styleB: number, styleA: number) {
		this.hasDark = true;
		this.darkR = darkR;
		this.darkG = darkG;
		this.darkB = darkB;
		this.styleR = styleR;
		this.styleG = styleG;
		this.styleB = styleB;
		this.styleA = styleA;
	}

	noDark () {
		this.hasDark = false;
	}

	record (): number {
		if (this.recordMark < 0) this.recordMark = this.dataSize;
		return this.dataSize >> 2;
	}

	addData (x: number, y: number, z: number, w: number) {
		const d = this.dataSize;
		let data = this.data;
		if (data.length < d + 4) this.data = data = Utils.grow(data, d, 4);
		data[d] = x;
		data[d + 1] = y;
		data[d + 2] = z;
		data[d + 3] = w;
		this.dataSize = d + 4;
	}

	addData2 (x: number, y: number, z: number, w: number, x2: number, y2: number, z2: number, w2: number) {
		const d = this.dataSize;
		let data = this.data;
		if (data.length < d + 8) this.data = data = Utils.grow(data, d, 8);
		data[d] = x;
		data[d + 1] = y;
		data[d + 2] = z;
		data[d + 3] = w;
		data[d + 4] = x2;
		data[d + 5] = y2;
		data[d + 6] = z2;
		data[d + 7] = w2;
		this.dataSize = d + 8;
	}

	reclaim () {
		if (this.recordMark >= 0) {
			this.dataSize = this.recordMark;
			this.recordMark = -1;
		}
	}

	/** Begins a shape. `bone` must be derived for the current pixel scale. */
	begin (bone: Space, r: number, g: number, b: number, a: number, paintRecord: number, featherRecord: number) {
		this.bone = bone;
		this.shapeR = r;
		this.shapeG = g;
		this.shapeB = b;
		this.shapeA = a;
		this.paintRecord = paintRecord;
		this.featherRecord = featherRecord;
		this.recordEnd = this.dataSize;
		this.limitExceeded = this.drop = this.pageFull = false;
		this.dropLocal = RenderSettings.VECTOR_CONTOUR_DROP * bone.pixelSize;
		this.segmentsSize = 0;
		this.x = this.y = this.startX = this.startY = 0;
		this.cstart = 0;
		this.cminX = this.cmaxX = this.cminY = this.cmaxY = 0;
		this.sminX = this.sminY = FLOAT_MAX;
		this.smaxX = this.smaxY = -FLOAT_MAX;
	}

	moveTo (x: number, y: number) {
		this.dropContour();
		this.startX = this.x = x;
		this.startY = this.y = y;
		this.cstart = this.segmentsSize;
		if (this.rotated) {
			this.cminX = this.cmaxX = y;
			this.cminY = this.cmaxY = -x;
		} else {
			this.cminX = this.cmaxX = x;
			this.cminY = this.cmaxY = y;
		}
	}

	curveTo (cx: number, cy: number, x: number, y: number) {
		const i = this.segmentsSize;
		let items = this.segments;
		if (items.length < i + 6) {
			const grown = this.growSegments(6);
			if (grown == null) return;
			items = grown;
		}
		let bcx: number, bcy: number, bx: number, by: number;
		if (this.rotated) {
			items[i] = this.y;
			items[i + 1] = -this.x;
			bcx = cy;
			bcy = -cx;
			bx = y;
			by = -x;
		} else {
			items[i] = this.x;
			items[i + 1] = this.y;
			bcx = cx;
			bcy = cy;
			bx = x;
			by = y;
		}
		items[i + 2] = bcx;
		items[i + 3] = bcy;
		items[i + 4] = bx;
		items[i + 5] = by;
		this.segmentsSize = i + 6;
		if (bcx < this.cminX) this.cminX = bcx;
		if (bx < this.cminX) this.cminX = bx;
		if (bcx > this.cmaxX) this.cmaxX = bcx;
		if (bx > this.cmaxX) this.cmaxX = bx;
		if (bcy < this.cminY) this.cminY = bcy;
		if (by < this.cminY) this.cminY = by;
		if (bcy > this.cmaxY) this.cmaxY = bcy;
		if (by > this.cmaxY) this.cmaxY = by;
		this.x = x;
		this.y = y;
	}

	/** Returns null and drops the shape past {@link RenderSettings.BUDGET_SHAPE_SEGMENTS} or a data page. */
	private growSegments (floats: number): Float32Array | null {
		const needed = this.segmentsSize + floats;
		const limit = Math.min(RenderSettings.BUDGET_SHAPE_SEGMENTS, this.maxDataFloats >> 3) * 6;
		if (needed > limit) {
			this.drop = true;
			return null;
		}
		const items = this.segments;
		const grown = new Float32Array(Math.min(Math.max(needed, items.length + (items.length >> 1)), limit));
		grown.set(items);
		return this.segments = grown;
	}

	override lineTo (x: number, y: number) {
		this.curveTo((this.x + x) * 0.5, (this.y + y) * 0.5, x, y);
	}

	close () {
		if (this.x !== this.startX || this.y !== this.startY) this.lineTo(this.startX, this.startY);
	}

	end () {
		this.dropContour();
		const pathEmitter = this.pathEmitter;
		if (pathEmitter != null) {
			const entry = this.capture;
			if (entry != null) {
				this.capture = null;
				if (!this.drop) {
					const c = entry.capture;
					const size = this.segmentsSize;
					if (c.block.length < size) c.block = new Float32Array(size + (size >> 2));
					c.block.set(this.segments.subarray(0, size));
					c.blockSize = size;
					c.valid = true;
				}
			}
			pathEmitter.fillPath(this, this.segments, this.segmentsSize);
			return;
		}
		const t = RenderSettings.RENDER_METRICS && RenderSettings.DEBUG_PROFILE ? nanoTime() : 0;
		const attempted = this.capture;
		this.bin();
		if (attempted != null && this.limitExceeded && !this.pageFull && !(this.meshFull && this.meshRetry)) {
			attempted.failed = true;
			attempted.failedTransient = this.meshFull;
			attempted.failedFloats = this.limitFloats;
			this.capture = null;
			this.dataSize = this.recordEnd;
			this.droppedContent--;
			this.limitExceeded = false;
			this.meshFull = false;
			this.bin();
		}
		if (RenderSettings.RENDER_METRICS && RenderSettings.DEBUG_PROFILE) this.metrics.binNanos += nanoTime() - t;
		this.capture = null;
		this.reclaim();
	}

	private dropContour () {
		if (this.segmentsSize === this.cstart) return;
		const width = this.cmaxX - this.cminX, height = this.cmaxY - this.cminY;
		if ((width > height ? width : height) < this.dropLocal)
			this.segmentsSize = this.cstart;
		else {
			if (this.cminX < this.sminX) this.sminX = this.cminX;
			if (this.cmaxX > this.smaxX) this.smaxX = this.cmaxX;
			if (this.cminY < this.sminY) this.sminY = this.cminY;
			if (this.cmaxY > this.smaxY) this.smaxY = this.cmaxY;
		}
	}

	private binTransform (bone: Space) {
		if (this.rotated) {
			this.ba = bone.b;
			this.bb = -bone.a;
			this.bc = bone.d;
			this.bd = -bone.c;
		} else {
			this.ba = bone.a;
			this.bb = bone.b;
			this.bc = bone.c;
			this.bd = bone.d;
		}
		if (RenderSettings.RENDER_METRICS) this.pixelAreaScale = this.pixelsPerUnit * this.pixelsPerUnit * 0.5 * bone.det;
	}

	private viewRange (worldX: number, worldY: number) {
		const ba = this.ba, bb = this.bb, bc = this.bc, bd = this.bd;
		const id = 1 / (ba * bd - bb * bc);
		const dx0 = this.viewX - worldX, dx1 = dx0 + this.viewWidth;
		const dy0 = this.viewY - worldY, dy1 = dy0 + this.viewHeight;
		const x0 = -bc * dx0, x1 = -bc * dx1, y0 = ba * dy0, y1 = ba * dy1;
		const lo = Math.min(x0, x1) + Math.min(y0, y1), hi = Math.max(x0, x1) + Math.max(y0, y1);
		if (id < 0) {
			this.viewLoY = hi * id;
			this.viewHiY = lo * id;
		} else {
			this.viewLoY = lo * id;
			this.viewHiY = hi * id;
		}
	}

	private bin () {
		if (this.drop) {
			this.droppedContent++;
			return;
		}
		const bone = this.bone;
		if (bone.degenerate) return;
		if (this.shapeA <= 0) return;
		let count = this.segmentsSize / 6;
		if (count === 0) {
			if (this.capture != null) {
				this.captureBlockStart = this.dataSize;
				this.captureQuadsSize = 0;
				this.commitCapture();
			}
			return;
		}

		this.binTransform(bone);
		this.bworldX = bone.worldX;
		this.bworldY = bone.worldY;

		let aaPadX = bone.aaPadX, aaPadY = bone.aaPadY;
		if (this.rotated) {
			const t = aaPadX;
			aaPadX = aaPadY;
			aaPadY = t;
		}
		const padX = aaPadX, padY = aaPadY, tolerancePadY = aaPadY / bone.padScale;

		let fMinX = 0, fMaxX = 0, fMinY = 0, fMaxY = 0;
		this.innerFill = false;
		if (this.featherRecord >= 0) {
			const data = this.data, f = this.featherRecord * 4;
			const strength = data[f], offX = data[f + 1], offY = data[f + 2];
			this.innerFill = data[f + 3] > 0;
			if (this.capture != null && this.capturePad >= 0) {
				fMinX = fMinY = -this.capturePad;
				fMaxX = fMaxY = this.capturePad;
			} else if (this.innerFill) {
				fMinX = -strength - Math.abs(offX);
				fMaxX = -fMinX;
				fMinY = -strength - Math.abs(offY);
				fMaxY = -fMinY;
			} else {
				fMinX = offX - strength;
				fMaxX = offX + strength;
				fMinY = offY - strength;
				fMaxY = offY + strength;
			}
		}

		const s = this.segments;
		const sminX = this.sminX, sminY = this.sminY, smaxX = this.smaxX, smaxY = this.smaxY;
		if (this.culled(this.ba, this.bb, this.bc, this.bd, bone.worldX, bone.worldY, sminX + fMinX - padX, sminY + fMinY - padY,
			smaxX + fMaxX + padX, smaxY + fMaxY + padY)) return;

		if (this.bounds.length < count * 2) {
			let n = Math.max(16, (count * 3 / 2) | 0);
			this.activeIndex = new Int32Array(n);
			this.mergeMark = new Int32Array(n);
			n *= 2;
			this.bounds = new Float32Array(n);
			this.eventY = new Float32Array(n);
			this.eventSegment = new Int32Array(n);
		}

		const heightY = smaxY - sminY;
		let aaScale = 1;
		if (!RenderSettings.VECTOR_AA)
			aaScale = ShapeCompiler.E5;
		else if (tolerancePadY > 0 && heightY > 0) {
			aaScale = AA_HEADROOM * heightY / (2 * count * tolerancePadY);
			if (aaScale > 1)
				aaScale = 1;
			else if (aaScale < ShapeCompiler.E5) //
				aaScale = ShapeCompiler.E5;
		}
		this.aaScale = aaScale;

		const padMinX = fMinX - aaScale * aaPadX, padMaxX = fMaxX + aaScale * aaPadX;
		const padMinY = fMinY - aaScale * aaPadY, padMaxY = fMaxY + aaScale * aaPadY;
		if (Number.isNaN(padMinY) || Number.isNaN(padMaxY)) return;

		if (this.dataSize + count * 8 > this.maxDataFloats) {
			this.droppedContent++;
			this.limitExceeded = true;
			this.limitFloats = this.maxDataFloats;
			this.pageFull = (this.recordMark >= 0 ? this.recordMark : this.recordEnd) > 0;
			return;
		}

		// Captures must stay translation-invariant; inner clamps need the full hull.
		const cull = this.capture == null && !this.innerFill;
		if (cull) this.viewRange(bone.worldX, bone.worldY);
		const viewLoY = cull ? this.viewLoY : 0, viewHiY = cull ? this.viewHiY : 0;

		this.writeColorRecord();

		this.markVertices = this.verticesSize;
		this.markSlabs = this.slabs;
		if (RenderSettings.RENDER_METRICS) {
			this.shapeSlabSegments = this.shapeMaxSegmentsPerPixel = 0;
			this.shapeBinnedSegments = count;
			this.shapePixels = this.shapeSegmentChecks = 0;
		}
		if (this.capture != null) {
			this.captureBlockStart = this.dataSize;
			this.captureQuadsSize = 0;
		}
		this.segmentsBase = this.dataSize >> 2;

		let clampMinY = 0, clampMaxY = 0;
		const endBase = count;
		let globalMinX = FLOAT_MAX, globalMinY = FLOAT_MAX;
		let globalMaxX = -FLOAT_MAX, globalMaxY = -FLOAT_MAX;
		const eventY = this.eventY, bounds = this.bounds;
		const eventSegment = this.eventSegment;
		const segmentsBase4 = this.segmentsBase * 4;
		const inner = this.innerFill;
		let kept = 0;
		let items = this.data;
		if (items.length < this.dataSize + count * 8) this.data = items = Utils.grow(items, this.dataSize, count * 8);
		const mergeLocal = inner ? 0 : this.dropLocal * 0.5;
		this.msegments = 0;
		for (let i = 0, n = count * 6; i < n; i += 6) {
			const x0 = s[i], y0 = s[i + 1], x1 = s[i + 2], y1 = s[i + 3], x2 = s[i + 4], y2 = s[i + 5];
			let xLo = x0 < x2 ? x0 : x2, xHi = x0 > x2 ? x0 : x2;
			if (x1 < xLo || x1 > xHi) {
				const d = x0 - x1, ext = x0 - d * d / (x0 - 2 * x1 + x2);
				if (ext < xLo) xLo = ext;
				if (ext > xHi) xHi = ext;
			}
			if (!(xLo <= xHi)) return; // NaN would stall the sweep.
			let yLo = y0 < y2 ? y0 : y2, yHi = y0 > y2 ? y0 : y2;
			if (y1 < yLo || y1 > yHi) {
				const d = y0 - y1, ext = y0 - d * d / (y0 - 2 * y1 + y2);
				if (ext < yLo) yLo = ext;
				if (ext > yHi) yHi = ext;
			}
			if (!(yLo <= yHi)) return;
			if (cull && (yHi + padMaxY < viewLoY || yLo + padMinY > viewHiY)) {
				if (this.msegments > 0) kept = this.keepMerge(items, kept, endBase, padMinX, padMaxX, padMinY, padMaxY);
				continue;
			}
			if (mergeLocal > 0) {
				if (this.msegments > 0 && x0 === this.mendX && y0 === this.mendY) {
					const uMinX = xLo < this.mminX ? xLo : this.mminX, uMaxX = xHi > this.mmaxX ? xHi : this.mmaxX;
					const uMinY = yLo < this.mminY ? yLo : this.mminY, uMaxY = yHi > this.mmaxY ? yHi : this.mmaxY;
					if (uMaxX - uMinX < mergeLocal && uMaxY - uMinY < mergeLocal) {
						this.mminX = uMinX;
						this.mmaxX = uMaxX;
						this.mminY = uMinY;
						this.mmaxY = uMaxY;
						this.mendX = x2;
						this.mendY = y2;
						this.msegments++;
						continue;
					}
				}
				if (this.msegments > 0) kept = this.keepMerge(items, kept, endBase, padMinX, padMaxX, padMinY, padMaxY);
				if (xHi - xLo < mergeLocal && yHi - yLo < mergeLocal) {
					this.msegments = 1;
					this.mx0 = x0;
					this.my0 = y0;
					this.mcx = x1;
					this.mcy = y1;
					this.mendX = x2;
					this.mendY = y2;
					this.mminX = xLo;
					this.mmaxX = xHi;
					this.mminY = yLo;
					this.mmaxY = yHi;
					continue;
				}
			}
			// keep(), inlined.
			const e = segmentsBase4 + kept * 8;
			items[e] = y0;
			items[e + 1] = y1;
			items[e + 2] = y2;
			items[e + 3] = xLo;
			items[e + 4] = x0;
			items[e + 5] = x1;
			items[e + 6] = x2;
			items[e + 7] = xHi;
			const b = kept << 1;
			bounds[b] = xLo + padMinX;
			bounds[b + 1] = xHi + padMaxX;
			eventY[kept] = yLo + padMinY;
			eventSegment[kept] = kept;
			eventY[endBase + kept] = yHi + padMaxY;
			eventSegment[endBase + kept] = kept;
			kept++;
			if (inner) {
				const bMinX = xLo + padMinX, bMaxX = xHi + padMaxX, minY = yLo + padMinY, maxY = yHi + padMaxY;
				if (bMinX < globalMinX) globalMinX = bMinX;
				if (minY < globalMinY) globalMinY = minY;
				if (bMaxX > globalMaxX) globalMaxX = bMaxX;
				if (maxY > globalMaxY) globalMaxY = maxY;
			}
		}
		if (this.msegments > 0) kept = this.keepMerge(items, kept, endBase, padMinX, padMaxX, padMinY, padMaxY);
		this.dataSize = segmentsBase4 + kept * 8;
		if (kept === 0) return;
		if (kept < count) {
			eventY.copyWithin(kept, endBase, endBase + kept);
			eventSegment.copyWithin(kept, endBase, endBase + kept);
			count = kept;
		}
		if (this.innerFill) {
			this.clampMinX = globalMinX - fMinX;
			this.clampMaxX = globalMaxX - fMaxX;
			clampMinY = globalMinY - fMinY;
			clampMaxY = globalMaxY - fMaxY;
		}

		if (count > 1) {
			const t = RenderSettings.RENDER_METRICS && RenderSettings.DEBUG_PROFILE ? nanoTime() : 0;
			Binner.sort(eventY, eventSegment, 0, count - 1);
			Binner.sort(eventY, eventSegment, count, count * 2 - 1);
			if (RenderSettings.RENDER_METRICS && RenderSettings.DEBUG_PROFILE) this.metrics.sortNanos += nanoTime() - t;
		}

		const mergeSize = RenderSettings.VECTOR_MERGE_SIZE;
		const slabMinY = Math.min((mergeSize > 1 ? tolerancePadY * mergeSize : tolerancePadY) / Binner.AA_PAD,
			MERGE_HEADROOM * heightY / count);

		const t = RenderSettings.RENDER_METRICS && RenderSettings.DEBUG_PROFILE ? nanoTime() : 0;
		const dropped = this.sweep(count, slabMinY, clampMinY, clampMaxY);
		if (RenderSettings.RENDER_METRICS && RenderSettings.DEBUG_PROFILE) this.metrics.sweepNanos += nanoTime() - t;
		if (dropped) return;
		if (this.capture != null) this.commitCapture();
		if (RenderSettings.RENDER_METRICS) this.commitStats();
		this.recordMark = -1;
	}

	private commitStats () {
		const metrics = this.metrics;
		metrics.slabSegments += this.shapeSlabSegments;
		metrics.binnedSegments += this.shapeBinnedSegments;
		if (this.shapeMaxSegmentsPerPixel > metrics.maxSegmentsPerPixel) metrics.maxSegmentsPerPixel = this.shapeMaxSegmentsPerPixel;
		metrics.vectorPixels += this.shapePixels;
		metrics.segmentChecks += this.shapeSegmentChecks;
	}

	/** Mirrored in {@link bin}. */
	private keep (items: Float32Array, kept: number, endBase: number, x0: number, y0: number, x1: number, y1: number, x2: number,
		y2: number, xLo: number, xHi: number, yLo: number, yHi: number, padMinX: number, padMaxX: number, padMinY: number,
		padMaxY: number): number {
		let i = this.segmentsBase * 4 + kept * 8;
		items[i] = y0;
		items[i + 1] = y1;
		items[i + 2] = y2;
		items[i + 3] = xLo;
		items[i + 4] = x0;
		items[i + 5] = x1;
		items[i + 6] = x2;
		items[i + 7] = xHi;
		i = kept << 1;
		const bounds = this.bounds, eventY = this.eventY, eventSegment = this.eventSegment;
		bounds[i] = xLo + padMinX;
		bounds[i + 1] = xHi + padMaxX;
		eventY[kept] = yLo + padMinY;
		eventSegment[kept] = kept;
		eventY[endBase + kept] = yHi + padMaxY;
		eventSegment[endBase + kept] = kept;
		return kept + 1;
	}

	private keepMerge (items: Float32Array, kept: number, endBase: number, padMinX: number, padMaxX: number, padMinY: number,
		padMaxY: number): number {
		let cx: number, cy: number, xLo: number, xHi: number, yLo: number, yHi: number;
		const mx0 = this.mx0, my0 = this.my0, mendX = this.mendX, mendY = this.mendY;
		if (this.msegments === 1) {
			cx = this.mcx;
			cy = this.mcy;
			xLo = this.mminX;
			xHi = this.mmaxX;
			yLo = this.mminY;
			yHi = this.mmaxY;
		} else {
			cx = (mx0 + mendX) * 0.5;
			cy = (my0 + mendY) * 0.5;
			if (mx0 < mendX) {
				xLo = mx0;
				xHi = mendX;
			} else {
				xLo = mendX;
				xHi = mx0;
			}
			if (my0 < mendY) {
				yLo = my0;
				yHi = mendY;
			} else {
				yLo = mendY;
				yHi = my0;
			}
		}
		this.msegments = 0;
		return this.keep(items, kept, endBase, mx0, my0, cx, cy, mendX, mendY, xLo, xHi, yLo, yHi, padMinX, padMaxX, padMinY, padMaxY);
	}

	private sweep (count: number, slabMinY: number, clampMinY: number, clampMaxY: number): boolean {
		let activeItems = this.active;
		if (activeItems.length < count) this.active = activeItems = new Int32Array(Math.max(16, (count * 3 / 2) | 0));
		let slabItems = this.slabActive;
		if (slabItems.length < count) this.slabActive = slabItems = new Int32Array(Math.max(16, (count * 3 / 2) | 0));
		const eventY = this.eventY;
		const eventSegment = this.eventSegment, activeIndex = this.activeIndex, marks = this.mergeMark;
		const inner = this.innerFill;
		// Merged bands list the union: a missing crossing breaks winding.
		this.held = false;
		let merging = false, marked = false, addsPending = false;
		let mergeY0 = 0, mergeY1 = 0;
		let activeSize = 0, slabSize = 0, start = 0, end = count;
		const endLimit = count * 2;
		let y = eventY[0];
		let nextBegin = y, nextEnd = eventY[count];
		while (true) {
			while (nextBegin === y) {
				const s = eventSegment[start++], size = activeSize;
				activeIndex[s] = size;
				activeItems[size] = s;
				activeSize = size + 1;
				addsPending = true;
				nextBegin = start < count ? eventY[start] : NaN;
			}
			while (nextEnd === y) {
				const s = eventSegment[end++], pos = activeIndex[s], last = --activeSize;
				if (pos < last) {
					const moved = activeItems[last];
					activeItems[pos] = moved;
					activeIndex[moved] = pos;
				}
				if (end === endLimit) break;
				nextEnd = eventY[end];
			}
			if (end === endLimit) break;
			let by0 = y, by1 = nextBegin <= nextEnd ? nextBegin : nextEnd;
			y = by1;
			let empty = activeSize === 0;
			if (!empty && inner) {
				if (by0 < clampMinY) by0 = clampMinY;
				if (by1 > clampMaxY) by1 = clampMaxY;
				empty = by1 <= by0;
			}
			if (empty) {
				if (merging) {
					if (this.slab(mergeY0, mergeY1, slabItems, slabSize)) return true;
					merging = false;
				}
				continue;
			}
			if (!merging) {
				if (by1 - by0 >= slabMinY) {
					if (this.slab(by0, by1, activeItems, activeSize)) return true;
					continue;
				}
				merging = true;
				marked = false;
				addsPending = false;
				mergeY0 = by0;
				slabSize = activeSize;
				for (let i = 0; i < activeSize; i++) // Short lists: a loop is faster than set(subarray), and allocates no view.
					slabItems[i] = activeItems[i];
			} else if (slabSize + activeSize > Binner.MAX_SLAB_SEGMENTS) {
				if (this.slab(mergeY0, by0, slabItems, slabSize)) return true;
				marked = false;
				addsPending = false;
				mergeY0 = by0;
				slabSize = activeSize;
				for (let i = 0; i < activeSize; i++) // Short lists: a loop is faster than set(subarray), and allocates no view.
					slabItems[i] = activeItems[i];
			} else if (addsPending) {
				addsPending = false;
				if (!marked) {
					marked = true;
					let id = this.mergeId = (this.mergeId + 1) | 0; // Wraps as an int: marks is an Int32Array.
					if (id === 0) id = this.mergeId = 1;
					for (let i = 0; i < slabSize; i++)
						marks[slabItems[i]] = id;
				}
				const id = this.mergeId;
				for (let i = 0, n = activeSize; i < n; i++) {
					const s = activeItems[i];
					if (marks[s] !== id) {
						marks[s] = id;
						slabItems[slabSize++] = s;
					}
				}
			}
			mergeY1 = by1;
			if (by1 - mergeY0 >= slabMinY) {
				if (this.slab(mergeY0, mergeY1, slabItems, slabSize)) return true;
				merging = false;
			}
		}
		if (merging && this.slab(mergeY0, mergeY1, slabItems, slabSize)) return true;
		if (this.held) this.quad(this.py0, this.py1, this.pbottomMin, this.pbottomMax, this.pminX, this.pmaxX, this.precord, this.pcount);
		return false;
	}

	private slab (y0: number, y1: number, list: Int32Array, n: number): boolean {
		const listFloats = (n + 3) & ~3;
		const MAX_SLAB_SEGMENTS = Binner.MAX_SLAB_SEGMENTS, maxDataFloats = this.maxDataFloats;
		if (n > MAX_SLAB_SEGMENTS || this.dataSize + listFloats + 4 > maxDataFloats
			|| this.featherSlabs + this.slabs + 2 > this.maxBatchSlabs) {
			this.droppedContent++;
			this.limitExceeded = true;
			this.limitFloats = n > MAX_SLAB_SEGMENTS ? INT_MAX : maxDataFloats;
			if (this.featherSlabs + this.slabs + 2 > this.maxBatchSlabs) this.meshFull = true;
			if (n <= MAX_SLAB_SEGMENTS && this.dataSize + listFloats + 4 > maxDataFloats) this.pageFull = this.recordMark > 0;
			this.dropShape();
			return true;
		}
		let minX = FLOAT_MAX, maxX = -FLOAT_MAX;
		let d = this.dataSize;
		const listTexel = d >> 2, origin = listTexel - this.segmentsBase;
		let items = this.data;
		const bounds = this.bounds;
		if (items.length < d + listFloats + 4) this.data = items = Utils.grow(items, d, listFloats + 4);
		for (let i = 0; i < n; i++) {
			const s = list[i], b = s << 1;
			items[d + i] = origin - b;
			const lo = bounds[b], hi = bounds[b + 1];
			if (lo < minX) minX = lo;
			if (hi > maxX) maxX = hi;
		}
		if (this.innerFill) {
			if (minX < this.clampMinX) minX = this.clampMinX;
			if (maxX > this.clampMaxX) maxX = this.clampMaxX;
		}
		d += listFloats;
		const slabRecord = d >> 2;
		items[d + Binner.SLAB_LIST] = listTexel;
		items[d + Binner.SLAB_COUNT] = n;
		items[d + Binner.SLAB_COLOR] = this.colorRecord;
		items[d + Binner.SLAB_APPEARANCE] = this.appearance;
		this.dataSize = d + 4;
		if (RenderSettings.RENDER_METRICS) {
			this.shapeSlabSegments += n;
			if (n > this.shapeMaxSegmentsPerPixel) this.shapeMaxSegmentsPerPixel = n;
		}
		let bottomMin = minX, bottomMax = maxX;
		if (this.held && this.py1 === y0) {
			const umin = this.pminX < minX ? this.pminX : minX, umax = this.pmaxX > maxX ? this.pmaxX : maxX;
			this.quad(this.py0, this.py1, this.pbottomMin, this.pbottomMax, umin, umax, this.precord, this.pcount);
			bottomMin = umin;
			bottomMax = umax;
		} else if (this.held) //
			this.quad(this.py0, this.py1, this.pbottomMin, this.pbottomMax, this.pminX, this.pmaxX, this.precord, this.pcount);
		this.held = true;
		this.py0 = y0;
		this.py1 = y1;
		this.pminX = minX;
		this.pmaxX = maxX;
		this.pbottomMin = bottomMin;
		this.pbottomMax = bottomMax;
		this.precord = slabRecord;
		this.pcount = n;
		return false;
	}

	/** Writes the color record and sets the slab appearance: the AA scale when 0 to 1, paint record + 2 when above 1, -(feather
	 * record + 2) when below -1, else -1 with an appearance record following: paint and feather records (-1 for none), AA scale,
	 * and dark + 2 * (polygon record + 1). With dark, dark and style color records follow that. */
	private writeColorRecord () {
		this.splitRun();
		let d = this.dataSize;
		if (this.recordMark < 0) this.recordMark = d;
		this.colorRecord = d >> 2;
		let data = this.data;
		if (data.length < d + COLOR_FLOATS) this.data = data = Utils.grow(data, d, COLOR_FLOATS);
		let r = this.shapeR, g = this.shapeG, b = this.shapeB, a = this.shapeA;
		const darkScale = a;
		r *= a;
		g *= a;
		b *= a;
		if (this.blendMode === BLEND_ADDITIVE) a = this.additiveAlpha(a);
		this.finalR = r;
		this.finalG = g;
		this.finalB = b;
		this.finalA = a;
		data[d] = r;
		data[d + 1] = g;
		data[d + 2] = b;
		data[d + 3] = a;
		this.dataSize = d += 4;
		const paintRecord = this.paintRecord, featherRecord = this.featherRecord, aaScale = this.aaScale;
		if (this.hasDark || this.polygonRecord >= 0) {
			this.appearance = -1;
			data[d] = paintRecord;
			data[d + 1] = featherRecord;
			data[d + 2] = aaScale;
			data[d + 3] = (this.hasDark ? 1 : 0) + (this.polygonRecord + 1) * 2;
			this.dataSize = d += 4;
			if (this.hasDark) {
				const styleA = this.styleA;
				data[d] = this.darkR * darkScale;
				data[d + 1] = this.darkG * darkScale;
				data[d + 2] = this.darkB * darkScale;
				data[d + 3] = 0;
				data[d + 4] = this.styleR * styleA;
				data[d + 5] = this.styleG * styleA;
				data[d + 6] = this.styleB * styleA;
				data[d + 7] = styleA;
				this.dataSize = d + 8;
			}
			return;
		}
		const paint = paintRecord >= 0, feather = featherRecord >= 0;
		if (!paint && !feather)
			this.appearance = aaScale;
		else if (aaScale === 1 && paint !== feather)
			this.appearance = paint ? paintRecord + 2 : -featherRecord - 2;
		else {
			this.appearance = -1;
			data[d] = paintRecord;
			data[d + 1] = featherRecord;
			data[d + 2] = aaScale;
			data[d + 3] = 0;
			this.dataSize = d + 4;
		}
	}

	/** @param pad Symmetric bin space feather inflation for inner feather capacity, or -1. */
	beginCapture (cache: BinCacheEntry, tolerance: Float32Array, toleranceCount: number, pad: number) {
		this.capture = cache;
		this.capturePad = pad;
		const c = cache.capture;
		c.valid = false;
		if (c.tolerance.length < toleranceCount) c.tolerance = new Float32Array(toleranceCount);
		c.tolerance.set(tolerance.subarray(0, toleranceCount));
		c.toleranceCount = toleranceCount;
	}

	private commitCapture () {
		// biome-ignore lint/style/noNonNullAssertion: called with a capture.
		const entry = this.capture!;
		const c = entry.capture;
		const size = this.dataSize - this.captureBlockStart, captureQuadsSize = this.captureQuadsSize;
		if (size + captureQuadsSize > this.maxDataFloats) {
			c.valid = false;
			entry.failed = true;
			entry.failedTransient = false;
			entry.failedFloats = this.maxDataFloats;
			return;
		}
		if (c.block.length < size) c.block = new Float32Array(size + (size >> 2));
		c.block.set(this.data.subarray(this.captureBlockStart, this.captureBlockStart + size));
		c.blockSize = size;
		if (c.quads.length < captureQuadsSize) c.quads = new Float32Array(captureQuadsSize + (captureQuadsSize >> 2));
		c.quads.set(this.captureQuads.subarray(0, captureQuadsSize));
		c.quadsSize = captureQuadsSize;
		c.aaScale = this.aaScale;
		c.rotated = this.rotated;
		c.valid = true;
		entry.failed = false;
		this.pasted(entry, this.captureBlockStart >> 2,
			this.paintRecord < 0 && this.featherRecord < 0 && !this.hasDark && this.polygonRecord < 0);
		const quads = c.quads, blockData = c.block;
		for (let i = 0, qn = c.quadsSize; i < qn; i += 8) {
			const o = quads[i + 6] << 2;
			blockData[o + Binner.SLAB_LIST] = 0;
			blockData[o + Binner.SLAB_COLOR] = 0;
			blockData[o + Binner.SLAB_APPEARANCE] = 0;
			// The list's padding, unwritten: a capture mustn't depend on what a reused arena held.
			blockData.fill(0, o - (-(quads[i + 7] | 0) & 3), o);
		}
	}

	private pasted (c: BinCacheEntry, baseOffset: number, plain: boolean) {
		c.pasteBase = baseOffset;
		c.pastePageId = this.dataPageId;
		c.pastePlain = plain;
		c.pasteR = this.finalR;
		c.pasteG = this.finalG;
		c.pasteB = this.finalB;
		c.pasteA = this.finalA;
	}

	/** Floats a cache hit will append, excluding paint and feather records.
	 * @param records True when the hit writes paint or feather records or maps through a polygon record: it can't reuse the
	 *           paste's records. */
	pasteFloats (c: BinCacheEntry, records: boolean, r: number, g: number, b: number, a: number): number {
		if (c.pastePageId !== this.dataPageId) return c.capture.blockSize + COLOR_FLOATS;
		if (!records && !this.hasDark && c.pastePlain && this.pasteMatches(c, r, g, b, a)) return 0;
		return COLOR_FLOATS + (c.capture.quadsSize >> 1);
	}

	private pasteMatches (c: BinCacheEntry, r: number, g: number, b: number, a: number): boolean {
		r *= a;
		g *= a;
		b *= a;
		if (this.blendMode === BLEND_ADDITIVE) a = this.additiveAlpha(a);
		return r === c.pasteR && g === c.pasteG && b === c.pasteB && a === c.pasteA;
	}

	/** Replays a cached shape into the {@link pasteFloats} the caller reserved, or in path mode fills its segments. */
	emitCached (c: BinCacheEntry, bone: Space, r: number, g: number, b: number, a: number, paintRecord: number,
		featherRecord: number, slideX: number, slideY: number) {
		const pathEmitter = this.pathEmitter;
		if (pathEmitter != null) {
			this.begin(bone, r, g, b, a, paintRecord, featherRecord);
			pathEmitter.fillPath(this, c.capture.block, c.capture.blockSize);
			if (RenderSettings.RENDER_METRICS) this.metrics.cacheHits++;
			return;
		}
		const time = RenderSettings.RENDER_METRICS && RenderSettings.DEBUG_PROFILE ? nanoTime() : 0;
		this.bone = bone;
		const cached = c.capture;
		if (!bone.degenerate && a > 0 && cached.quadsSize > 0) {
			this.binTransform(bone);
			const pa = this.ba, pb = this.bb, pc = this.bc, pd = this.bd;
			const worldX = bone.worldX + pa * slideX + pb * slideY, worldY = bone.worldY + pc * slideX + pd * slideY;
			this.viewRange(worldX, worldY);
			const viewLoY = this.viewLoY, viewHiY = this.viewHiY;
			const q = cached.quads;
			this.bworldX = worldX;
			this.bworldY = worldY;
			this.shapeR = r;
			this.shapeG = g;
			this.shapeB = b;
			this.shapeA = a;
			this.paintRecord = paintRecord;
			this.featherRecord = featherRecord;
			this.aaScale = cached.aaScale;
			if (RenderSettings.RENDER_METRICS) {
				this.shapeSlabSegments = this.shapeMaxSegmentsPerPixel = this.shapeBinnedSegments = 0;
				this.shapePixels = this.shapeSegmentChecks = 0;
			}
			const plain = paintRecord < 0 && featherRecord < 0 && !this.hasDark && this.polygonRecord < 0;
			let records = false, baseOffset: number;
			const qn = cached.quadsSize;
			if (c.pastePageId === this.dataPageId) {
				baseOffset = c.pasteBase;
				if (plain && c.pastePlain && this.pasteMatches(c, r, g, b, a))
					this.splitRun();
				else {
					this.writeColorRecord();
					if (this.data.length < this.dataSize + (qn >> 1)) this.data = Utils.grow(this.data, this.dataSize, qn >> 1);
					records = true;
				}
			} else {
				this.writeColorRecord();
				baseOffset = this.dataSize >> 2;
				let items = this.data;
				if (items.length < this.dataSize + cached.blockSize) this.data = items = Utils.grow(items, this.dataSize, cached.blockSize);
				items.set(cached.block.subarray(0, cached.blockSize), this.dataSize);
				this.dataSize += cached.blockSize;
				const colorRecord = this.colorRecord, appearance = this.appearance;
				for (let i = 0; i < qn; i += 8) {
					const record = baseOffset + q[i + 6], o = record << 2;
					items[o + Binner.SLAB_LIST] = record - ((q[i + 7] + 3) >> 2);
					items[o + Binner.SLAB_COLOR] = colorRecord;
					items[o + Binner.SLAB_APPEARANCE] = appearance;
				}
				this.pasted(c, baseOffset, plain);
			}
			// quad(), inlined.
			let vi = this.verticesSize;
			let v = this.vertices;
			if (v.length < vi + (qn >> 3) * QUAD_FLOATS) this.vertices = v = Utils.grow(v, vi, (qn >> 3) * QUAD_FLOATS);
			const bounded = this.bounded, colorRecord = this.colorRecord, appearance = this.appearance;
			const start = vi;
			for (let i = 0; i < qn; i += 8) {
				const y0 = q[i], y1 = q[i + 1];
				if (y1 < viewLoY || y0 > viewHiY) continue;
				const minBottom = q[i + 2], maxBottom = q[i + 3], minTop = q[i + 4], maxTop = q[i + 5];
				const count = q[i + 7];
				let record = baseOffset + q[i + 6];
				if (records) {
					const d = this.dataSize, items = this.data;
					items[d + Binner.SLAB_LIST] = record - ((count + 3) >> 2);
					items[d + Binner.SLAB_COUNT] = count;
					items[d + Binner.SLAB_COLOR] = colorRecord;
					items[d + Binner.SLAB_APPEARANCE] = appearance;
					record = d >> 2;
					this.dataSize = d + 4;
				}
				const rec = record;
				const x0 = pb * y0 + worldX, y0w = pd * y0 + worldY;
				const x1 = pb * y1 + worldX, y1w = pd * y1 + worldY;
				const ax = pa * minBottom + x0, ay = pc * minBottom + y0w;
				const bx = pa * maxBottom + x0, by = pc * maxBottom + y0w;
				const cx = pa * maxTop + x1, cy = pc * maxTop + y1w;
				const dx = pa * minTop + x1, dy = pc * minTop + y1w;
				if (RenderSettings.RENDER_METRICS) {
					this.quadMetrics(y0, y1, minBottom, maxBottom, minTop, maxTop, count, ax, ay, bx, by, cx, cy, dx, dy);
					this.shapeSlabSegments += count;
					if (count > this.shapeMaxSegmentsPerPixel) this.shapeMaxSegmentsPerPixel = count;
				}
				if (bounded) this.bound(ax, ay, bx, by, cx, cy, dx, dy);
				v[vi] = ax;
				v[vi + 1] = ay;
				v[vi + 2] = minBottom;
				v[vi + 3] = y0;
				v[vi + 4] = rec;
				v[vi + 5] = dx;
				v[vi + 6] = dy;
				v[vi + 7] = minTop;
				v[vi + 8] = y1;
				v[vi + 9] = rec;
				v[vi + 10] = cx;
				v[vi + 11] = cy;
				v[vi + 12] = maxTop;
				v[vi + 13] = y1;
				v[vi + 14] = rec;
				v[vi + 15] = bx;
				v[vi + 16] = by;
				v[vi + 17] = maxBottom;
				v[vi + 18] = y0;
				v[vi + 19] = rec;
				vi += QUAD_FLOATS;
			}
			this.verticesSize = vi;
			this.slabs += (vi - start) / QUAD_FLOATS;
			if (RenderSettings.RENDER_METRICS) {
				this.commitStats();
				this.metrics.cacheHits++;
			}
			this.recordMark = -1;
		} else if (RenderSettings.RENDER_METRICS && cached.quadsSize === 0) //
			this.metrics.cacheHits++;
		this.reclaim();
		if (RenderSettings.RENDER_METRICS && RenderSettings.DEBUG_PROFILE) this.metrics.cacheNanos += nanoTime() - time;
	}

	compositeColor (r: number, g: number, b: number, a: number) {
		const lightA = a;
		r *= a;
		g *= a;
		b *= a;
		if (this.hasDark) {
			const sa = this.styleA, sr = this.styleR * sa, sg = this.styleG * sa, sb = this.styleB * sa;
			r = this.darkR * lightA * (sa - sr) + r * sr;
			g = this.darkG * lightA * (sa - sg) + g * sg;
			b = this.darkB * lightA * (sa - sb) + b * sb;
			a *= sa;
		}
		if (this.blendMode === BLEND_ADDITIVE) a = this.additiveAlpha(a);
		this.compositeR = r;
		this.compositeG = g;
		this.compositeB = b;
		this.compositeA = a;
	}

	/** A color record's alpha for additive drawn with normal blending. vector.frag needs the alpha to convert colors, so
	 * {@link linearColorSpace} adds twice {@link additive} instead of scaling. */
	private additiveAlpha (alpha: number): number {
		return this.linearColorSpace ? alpha + (this.additive << 1) : alpha * (255 - this.additive) * (1 / 255);
	}

	compositeFits (count: number): boolean {
		return this.dataSize + count * 12 <= this.maxDataFloats && this.featherSlabs + this.slabs + count <= this.maxBatchSlabs;
	}

	/** Emits a world space quad and returns its mapping texel. Requires {@link compositeFits}. */
	composite (x0: number, y0: number, x1: number, y1: number, x2: number, y2: number, x3: number, y3: number): number {
		const key = this.blendBits() | this.polygonPageBits;
		if (key !== this.blendRunKey) {
			this.blendRunKey = key;
			this.addRun(this.slabs, key);
		}
		const d = this.dataSize, record = d >> 2;
		let data = this.data;
		if (data.length < d + 12) this.data = data = Utils.grow(data, d, 12);
		data[d] = 0; // Patched at produce.
		data[d + 1] = 0;
		data[d + 2] = 0;
		data[d + 3] = 0;
		data[d + 4] = record; // Slab record: x mapping texel, y < 0 marks a composite, z polygon record or -1.
		data[d + 5] = -1;
		data[d + 6] = this.polygonRecord;
		data[d + 7] = 0;
		data[d + 8] = this.compositeR;
		data[d + 9] = this.compositeG;
		data[d + 10] = this.compositeB;
		data[d + 11] = this.compositeA;
		this.dataSize = d + 12;
		if (this.bounded) {
			let lo = Math.min(Math.min(x0, x1), Math.min(x2, x3)), hi = Math.max(Math.max(x0, x1), Math.max(x2, x3));
			if (lo < this.boundsMinX) this.boundsMinX = lo;
			if (hi > this.boundsMaxX) this.boundsMaxX = hi;
			lo = Math.min(Math.min(y0, y1), Math.min(y2, y3));
			hi = Math.max(Math.max(y0, y1), Math.max(y2, y3));
			if (lo < this.boundsMinY) this.boundsMinY = lo;
			if (hi > this.boundsMaxY) this.boundsMaxY = hi;
		}
		let v = this.vertices;
		if (v.length < this.verticesSize + QUAD_FLOATS) this.vertices = v = Utils.grow(v, this.verticesSize, QUAD_FLOATS);
		let i = this.verticesSize;
		const rec = record + 1;
		v[i] = x0;
		v[i + 1] = y0;
		v[i + 2] = 0;
		v[i + 3] = 0;
		v[i + 4] = rec;
		i += MESH_VERTEX_SIZE;
		v[i] = x1;
		v[i + 1] = y1;
		v[i + 2] = 0;
		v[i + 3] = 0;
		v[i + 4] = rec;
		i += MESH_VERTEX_SIZE;
		v[i] = x2;
		v[i + 1] = y2;
		v[i + 2] = 0;
		v[i + 3] = 0;
		v[i + 4] = rec;
		i += MESH_VERTEX_SIZE;
		v[i] = x3;
		v[i + 1] = y3;
		v[i + 2] = 0;
		v[i + 3] = 0;
		v[i + 4] = rec;
		this.verticesSize += QUAD_FLOATS;
		this.slabs++;
		return record;
	}

	fill (points: NumberArrayLike, contours: ArrayLike<number>, contourCount: number, list: ArrayLike<number> | null,
		controlLength: number) {
		const rotated = this.rotated;
		const dropLocal = this.dropLocal;
		for (let ci = 0, cn = list == null ? contourCount : list.length; ci < cn; ci++) {
			const c = list == null ? ci : list[ci];
			const entry = contours[c];
			let p = entry >> 1;
			const n = ((c + 1 < contourCount ? contours[c + 1] >> 1 : controlLength) - p - 2) >> 2;
			if (n === 0) continue;
			let items = this.segments;
			if (items.length < this.segmentsSize + n * 6 + 6) {
				const grown = this.growSegments(n * 6 + 6);
				if (grown == null) break;
				items = grown;
			}
			const start = this.segmentsSize;
			let i = start;
			const sx = points[p], sy = points[p + 1];
			let minX: number, maxX: number, minY: number, maxY: number;
			if (rotated) {
				minX = maxX = sy;
				minY = maxY = -sx;
				for (const wn = i + n * 6; i < wn; p += 4, i += 6) {
					const bcx = points[p + 3], bcy = -points[p + 2], bx = points[p + 5], by = -points[p + 4];
					items[i] = points[p + 1];
					items[i + 1] = -points[p];
					items[i + 2] = bcx;
					items[i + 3] = bcy;
					items[i + 4] = bx;
					items[i + 5] = by;
					if (bcx < minX) minX = bcx;
					if (bx < minX) minX = bx;
					if (bcx > maxX) maxX = bcx;
					if (bx > maxX) maxX = bx;
					if (bcy < minY) minY = bcy;
					if (by < minY) minY = by;
					if (bcy > maxY) maxY = bcy;
					if (by > maxY) maxY = by;
				}
			} else {
				minX = maxX = sx;
				minY = maxY = sy;
				for (const wn = i + n * 6; i < wn; p += 4, i += 6) {
					const bcx = points[p + 2], bcy = points[p + 3], bx = points[p + 4], by = points[p + 5];
					items[i] = points[p];
					items[i + 1] = points[p + 1];
					items[i + 2] = bcx;
					items[i + 3] = bcy;
					items[i + 4] = bx;
					items[i + 5] = by;
					if (bcx < minX) minX = bcx;
					if (bx < minX) minX = bx;
					if (bcx > maxX) maxX = bcx;
					if (bx > maxX) maxX = bx;
					if (bcy < minY) minY = bcy;
					if (by < minY) minY = by;
					if (bcy > maxY) maxY = bcy;
					if (by > maxY) maxY = by;
				}
			}
			const ex = points[p], ey = points[p + 1];
			if (ex !== sx || ey !== sy) {
				const mx = (ex + sx) * 0.5, my = (ey + sy) * 0.5;
				let bcx: number, bcy: number, bx: number, by: number;
				if (rotated) {
					items[i] = ey;
					items[i + 1] = -ex;
					bcx = my;
					bcy = -mx;
					bx = sy;
					by = -sx;
				} else {
					items[i] = ex;
					items[i + 1] = ey;
					bcx = mx;
					bcy = my;
					bx = sx;
					by = sy;
				}
				items[i + 2] = bcx;
				items[i + 3] = bcy;
				items[i + 4] = bx;
				items[i + 5] = by;
				i += 6;
				if (bcx < minX) minX = bcx;
				if (bx < minX) minX = bx;
				if (bcx > maxX) maxX = bcx;
				if (bx > maxX) maxX = bx;
				if (bcy < minY) minY = bcy;
				if (by < minY) minY = by;
				if (bcy > maxY) maxY = bcy;
				if (by > maxY) maxY = by;
			}
			this.segmentsSize = i;
			// dropContour, inlined.
			const width = maxX - minX, height = maxY - minY;
			if ((width > height ? width : height) < dropLocal)
				this.segmentsSize = start;
			else {
				if (minX < this.sminX) this.sminX = minX;
				if (maxX > this.smaxX) this.smaxX = maxX;
				if (minY < this.sminY) this.sminY = minY;
				if (maxY > this.smaxY) this.smaxY = maxY;
			}
		}
		this.cstart = this.segmentsSize;
		this.end();
	}

	fillInverse (points: NumberArrayLike, contours: ArrayLike<number>, contourCount: number, list: ArrayLike<number> | null,
		controlLength: number, pad: number) {
		const rotated = this.rotated;
		const dropLocal = this.dropLocal;
		let area = 0; // Sign only: the rect must wind with the contours.
		for (let ci = 0, cn = list == null ? contourCount : list.length; ci < cn; ci++) {
			const c = list == null ? ci : list[ci];
			const entry = contours[c], p = entry >> 1;
			const n = ((c + 1 < contourCount ? contours[c + 1] >> 1 : controlLength) - p - 2) >> 2;
			if (n === 0) continue;
			let items = this.segments;
			if (items.length < this.segmentsSize + n * 6 + 6) {
				const grown = this.growSegments(n * 6 + 6);
				if (grown == null) break;
				items = grown;
			}
			const start = this.segmentsSize;
			let i = start;
			const sx = points[p], sy = points[p + 1];
			const pe = p + n * 4;
			const ex = points[pe], ey = points[pe + 1];
			let carea = 0;
			let minX: number, maxX: number, minY: number, maxY: number;
			if (rotated) {
				minX = maxX = ey;
				minY = maxY = -ex;
			} else {
				minX = maxX = ex;
				minY = maxY = ey;
			}
			for (let q = pe - 4; q >= p; q -= 4, i += 6) {
				const x0 = points[q], y0 = points[q + 1], cx = points[q + 2], cy = points[q + 3];
				const x1 = points[q + 4], y1 = points[q + 5];
				carea += 2 * (x0 * cy - y0 * cx + cx * y1 - cy * x1) + x0 * y1 - y0 * x1;
				let bcx: number, bcy: number, bx: number, by: number;
				if (rotated) {
					items[i] = y1;
					items[i + 1] = -x1;
					bcx = cy;
					bcy = -cx;
					bx = y0;
					by = -x0;
				} else {
					items[i] = x1;
					items[i + 1] = y1;
					bcx = cx;
					bcy = cy;
					bx = x0;
					by = y0;
				}
				items[i + 2] = bcx;
				items[i + 3] = bcy;
				items[i + 4] = bx;
				items[i + 5] = by;
				if (bcx < minX) minX = bcx;
				if (bx < minX) minX = bx;
				if (bcx > maxX) maxX = bcx;
				if (bx > maxX) maxX = bx;
				if (bcy < minY) minY = bcy;
				if (by < minY) minY = by;
				if (bcy > maxY) maxY = bcy;
				if (by > maxY) maxY = by;
			}
			if (ex !== sx || ey !== sy) {
				carea += 3 * (ex * sy - ey * sx);
				const mx = (ex + sx) * 0.5, my = (ey + sy) * 0.5;
				let bcx: number, bcy: number, bx: number, by: number;
				if (rotated) {
					items[i] = sy;
					items[i + 1] = -sx;
					bcx = my;
					bcy = -mx;
					bx = ey;
					by = -ex;
				} else {
					items[i] = sx;
					items[i + 1] = sy;
					bcx = mx;
					bcy = my;
					bx = ex;
					by = ey;
				}
				items[i + 2] = bcx;
				items[i + 3] = bcy;
				items[i + 4] = bx;
				items[i + 5] = by;
				i += 6;
				if (bcx < minX) minX = bcx;
				if (bx < minX) minX = bx;
				if (bcx > maxX) maxX = bcx;
				if (bx > maxX) maxX = bx;
				if (bcy < minY) minY = bcy;
				if (by < minY) minY = by;
				if (bcy > maxY) maxY = bcy;
				if (by > maxY) maxY = by;
			}
			this.segmentsSize = i;
			// dropContour, inlined.
			const width = maxX - minX, height = maxY - minY;
			if ((width > height ? width : height) < dropLocal)
				this.segmentsSize = start;
			else {
				area += carea;
				if (minX < this.sminX) this.sminX = minX;
				if (maxX > this.smaxX) this.smaxX = maxX;
				if (minY < this.sminY) this.sminY = minY;
				if (maxY > this.smaxY) this.smaxY = maxY;
			}
		}
		if (this.sminX !== FLOAT_MAX && (this.segments.length >= this.segmentsSize + 24 || this.growSegments(24) != null)) {
			const x0 = this.sminX - pad, y0 = this.sminY - pad, x1 = this.smaxX + pad, y1 = this.smaxY + pad;
			const items = this.segments;
			let i = this.segmentsSize;
			if (area >= 0) {
				i = Binner.rectEdge(items, i, x0, y0, x1, y0);
				i = Binner.rectEdge(items, i, x1, y0, x1, y1);
				i = Binner.rectEdge(items, i, x1, y1, x0, y1);
				i = Binner.rectEdge(items, i, x0, y1, x0, y0);
			} else {
				i = Binner.rectEdge(items, i, x0, y0, x0, y1);
				i = Binner.rectEdge(items, i, x0, y1, x1, y1);
				i = Binner.rectEdge(items, i, x1, y1, x1, y0);
				i = Binner.rectEdge(items, i, x1, y0, x0, y0);
			}
			this.segmentsSize = i;
			this.sminX = x0;
			this.sminY = y0;
			this.smaxX = x1;
			this.smaxY = y1;
		}
		this.cstart = this.segmentsSize;
		this.end();
	}

	private quad (y0: number, y1: number, minBottom: number, maxBottom: number, minTop: number, maxTop: number, record: number,
		count: number) {
		if (this.capture != null) this.captureQuad(y0, y1, minBottom, maxBottom, minTop, maxTop, record, count);
		const i = this.verticesSize;
		let v = this.vertices;
		if (v.length < i + QUAD_FLOATS) this.vertices = v = Utils.grow(v, i, QUAD_FLOATS);
		const pa = this.ba, pb = this.bb, pc = this.bc, pd = this.bd, rec = record;
		const bworldX = this.bworldX, bworldY = this.bworldY;
		const x0 = pb * y0 + bworldX, y0w = pd * y0 + bworldY;
		const x1 = pb * y1 + bworldX, y1w = pd * y1 + bworldY;
		const ax = pa * minBottom + x0, ay = pc * minBottom + y0w;
		const bx = pa * maxBottom + x0, by = pc * maxBottom + y0w;
		const cx = pa * maxTop + x1, cy = pc * maxTop + y1w;
		const dx = pa * minTop + x1, dy = pc * minTop + y1w;
		if (RenderSettings.RENDER_METRICS)
			this.quadMetrics(y0, y1, minBottom, maxBottom, minTop, maxTop, count, ax, ay, bx, by, cx, cy, dx, dy);
		if (this.bounded) this.bound(ax, ay, bx, by, cx, cy, dx, dy);
		v[i] = ax;
		v[i + 1] = ay;
		v[i + 2] = minBottom;
		v[i + 3] = y0;
		v[i + 4] = rec;
		v[i + 5] = dx;
		v[i + 6] = dy;
		v[i + 7] = minTop;
		v[i + 8] = y1;
		v[i + 9] = rec;
		v[i + 10] = cx;
		v[i + 11] = cy;
		v[i + 12] = maxTop;
		v[i + 13] = y1;
		v[i + 14] = rec;
		v[i + 15] = bx;
		v[i + 16] = by;
		v[i + 17] = maxBottom;
		v[i + 18] = y0;
		v[i + 19] = rec;
		this.verticesSize = i + QUAD_FLOATS;
		this.slabs++;
	}

	private captureQuad (y0: number, y1: number, minBottom: number, maxBottom: number, minTop: number, maxTop: number,
		record: number, count: number) {
		const ci = this.captureQuadsSize;
		const cq = this.captureQuads = Utils.grow(this.captureQuads, ci, 8);
		cq[ci] = y0;
		cq[ci + 1] = y1;
		cq[ci + 2] = minBottom;
		cq[ci + 3] = maxBottom;
		cq[ci + 4] = minTop;
		cq[ci + 5] = maxTop;
		cq[ci + 6] = record - (this.captureBlockStart >> 2);
		cq[ci + 7] = count;
		this.captureQuadsSize = ci + 8;
	}

	private quadMetrics (y0: number, y1: number, minBottom: number, maxBottom: number, minTop: number, maxTop: number,
		count: number, ax: number, ay: number, bx: number, by: number, cx: number, cy: number, dx: number, dy: number) {
		let area = (y1 - y0) * ((maxBottom - minBottom) + (maxTop - minTop)) * this.pixelAreaScale;
		if (!this.insideView) area *= this.viewFraction(ax, ay, bx, by, cx, cy, dx, dy);
		this.shapePixels += area;
		this.shapeSegmentChecks += area * count;
	}

	private bound (ax: number, ay: number, bx: number, by: number, cx: number, cy: number, dx: number, dy: number) {
		let lo = Math.min(Math.min(ax, bx), Math.min(cx, dx)), hi = Math.max(Math.max(ax, bx), Math.max(cx, dx));
		if (lo < this.boundsMinX) this.boundsMinX = lo;
		if (hi > this.boundsMaxX) this.boundsMaxX = hi;
		lo = Math.min(Math.min(ay, by), Math.min(cy, dy));
		hi = Math.max(Math.max(ay, by), Math.max(cy, dy));
		if (lo < this.boundsMinY) this.boundsMinY = lo;
		if (hi > this.boundsMaxY) this.boundsMaxY = hi;
	}

	culled (a: number, b: number, c: number, d: number, worldX: number, worldY: number, minX: number, minY: number, maxX: number,
		maxY: number): boolean {
		const viewX = this.viewX, viewY = this.viewY, viewWidth = this.viewWidth, viewHeight = this.viewHeight;
		const ax = a * minX, bx = a * maxX, ay = b * minY, by = b * maxY;
		const wMaxX = (ax > bx ? ax : bx) + (ay > by ? ay : by) + worldX;
		if (wMaxX < viewX) return true;
		const wMinX = (ax < bx ? ax : bx) + (ay < by ? ay : by) + worldX;
		if (wMinX > viewX + viewWidth) return true;
		const cx = c * minX, dx = c * maxX, cy = d * minY, dy = d * maxY;
		const wMaxY = (cx > dx ? cx : dx) + (cy > dy ? cy : dy) + worldY;
		if (wMaxY < viewY) return true;
		const wMinY = (cx < dx ? cx : dx) + (cy < dy ? cy : dy) + worldY;
		if (wMinY > viewY + viewHeight) return true;
		if (RenderSettings.RENDER_METRICS)
			this.insideView = wMinX >= viewX && wMaxX <= viewX + viewWidth && wMinY >= viewY && wMaxY <= viewY + viewHeight;
		return false;
	}

	private dropShape () {
		this.dataSize = this.recordMark;
		this.verticesSize = this.markVertices;
		this.slabs = this.markSlabs;
	}

	private viewFraction (ax: number, ay: number, bx: number, by: number, cx: number, cy: number, dx: number, dy: number): number {
		const minX = Math.min(Math.min(ax, bx), Math.min(cx, dx)), maxX = Math.max(Math.max(ax, bx), Math.max(cx, dx));
		const minY = Math.min(Math.min(ay, by), Math.min(cy, dy)), maxY = Math.max(Math.max(ay, by), Math.max(cy, dy));
		const w = Math.min(maxX, this.viewX + this.viewWidth) - Math.max(minX, this.viewX);
		const h = Math.min(maxY, this.viewY + this.viewHeight) - Math.max(minY, this.viewY);
		return w > 0 && h > 0 ? w * h / ((maxX - minX) * (maxY - minY)) : 0;
	}

	private static rectEdge (items: Float32Array, i: number, x0: number, y0: number, x1: number, y1: number): number {
		items[i] = x0;
		items[i + 1] = y0;
		items[i + 2] = (x0 + x1) * 0.5;
		items[i + 3] = (y0 + y1) * 0.5;
		items[i + 4] = x1;
		items[i + 5] = y1;
		return i + 6;
	}

	private static sort (keys: Float32Array, values: Int32Array, lo: number, hi: number) {
		while (lo < hi) {
			if (hi - lo < 48) { // Measured.
				for (let i = lo + 1; i <= hi; i++) {
					const k = keys[i];
					const v = values[i];
					let j = i - 1;
					for (; j >= lo && keys[j] > k; j--) {
						keys[j + 1] = keys[j];
						values[j + 1] = values[j];
					}
					keys[j + 1] = k;
					values[j + 1] = v;
				}
				return;
			}
			const p = keys[(lo + hi) >>> 1];
			let i = lo - 1, j = hi + 1;
			while (true) {
				do {
					i++;
				} while (keys[i] < p);
				do {
					j--;
				} while (keys[j] > p);
				if (i >= j) break;
				const k = keys[i];
				keys[i] = keys[j];
				keys[j] = k;
				const v = values[i];
				values[i] = values[j];
				values[j] = v;
			}
			if (j - lo < hi - j) {
				Binner.sort(keys, values, lo, j);
				lo = j + 1;
			} else {
				Binner.sort(keys, values, j + 1, hi);
				hi = j;
			}
		}
	}
}
