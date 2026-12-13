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
import static com.esotericsoftware.spine.vector.ShapeCompiler.*;

import java.util.Arrays;

import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.render.Metrics;
import com.esotericsoftware.spine.render.RenderSettings;

/** The pipeline's tail: bins a style's outline into slabs written to the current batch and data page, or hands the outline to
 * {@link #pathEmitter}. */
class Binner extends Sink {
	static final int RUN_MODE = 0xff, RUN_POLYGON_SHIFT = 8, RUN_POLYGON_PAGE = 0xff << RUN_POLYGON_SHIFT;
	/** Blend runs: first slab, key, and the draw order of the entry starting the run. */
	static final int RUN_SIZE = 3;

	/** Slab record: list texel, segment count (negative for a feather composite), color record, appearance. List entries are
	 * segment offsets back from the list. Segments are 2 texels: y0, y2, xLo, xHi, then x0, x1, x2, y1.
	 * <p>
	 * A slab with an interior gap is {@code [list][header: LIST, COUNT, 0, 0][record: A, B, COLOR, APPEARANCE]}, its vertices
	 * carry -record. A is the left segments' max xHi, B the right's min xLo, swapped when the gap draws nothing: its winding is
	 * zero, or the fill is inner. */
	static final int SLAB_LIST = 0, SLAB_COUNT = 1, SLAB_COLOR = 2, SLAB_APPEARANCE = 3;
	static final int MAX_SLAB_SEGMENTS = 256; // Shader loop bound.
	static final int MAX_SLABS = 16384; // Short indices.
	static final float AA_PAD = 1.5f; // Screen pixels.
	static private final int AA_HEADROOM = 8;
	static private final int MERGE_HEADROOM = 32;
	static private final int COLOR_FLOATS = 16;

	float pixelsPerUnit, viewX, viewY, viewWidth, viewHeight;
	float padScale = 1; // See Space#padScale.
	float dropScale = 1; // Bin pixels per screen pixel.
	int maxDataFloats = 1024 * DATA_WIDTH * 4, maxBatchSlabs = MAX_SLABS;
	float interiorSkip = VECTOR_INTERIOR_SKIP;
	boolean rotated, drop; // Rotated: (x,y) -> (y,-x), a plain swap would reverse winding.
	/** A shape dropped for the rest of a data or mesh page holding other content: the next page may fit it. */
	boolean pageFull, meshFull;
	/** A mesh full shape retries on the next mesh page, so a capture doesn't retry uncached in the same room. */
	boolean meshRetry;
	int blendMode, polygonRecord = -1;
	/** How additive the shape is when {@link #blendMode} is additive, 0-255. */
	int additive = 255;
	/** {@link com.esotericsoftware.spine.render.RenderConfig#linearColorSpace}. */
	boolean linearColorSpace;

	/** The current data page, which {@link SlabProduct} pages. */
	float[] data = emptyf;
	int dataSize;
	/** Unique per data page and product: paste reuse keys on it. */
	long dataPageId = -1;
	float[] vertices = emptyf;
	int verticesStart, verticesSize;
	int slabs, featherSlabs;
	boolean bounded;
	float boundsMinX, boundsMinY, boundsMaxX, boundsMaxY;
	int[] blendRuns = emptyi;
	int blendRunsSize;
	int blendRunKey = -1;
	int polygonPageBits;
	/** The {@link com.esotericsoftware.spine.render.RenderSnapshot#ENTRY_DRAW_ORDER} of the entry binning. */
	int drawIndex = -1;

	@Null PathEmitter pathEmitter;

	Space bone;
	private float ba, bb, bc, bd, bworldX, bworldY;
	private float viewLoY, viewHiY;
	float shapeR, shapeG, shapeB, shapeA;
	private float finalR, finalG, finalB, finalA;
	float darkR, darkG, darkB, styleR, styleG, styleB, styleA;
	private float compositeR, compositeG, compositeB, compositeA;
	boolean hasDark;
	int paintRecord, featherRecord;
	private int colorRecord, recordMark = -1, markVertices, markSlabs;
	private float appearance, aaScale, clampMinX, clampMaxX, shapeSkip;
	private boolean innerFill;

	float[] segments = emptyf;
	int segmentsSize;
	private float[] bounds = emptyf, eventY = emptyf;
	private int segmentsBase;
	private float mx0, my0, mcx, mcy, mendX, mendY, mminX, mmaxX, mminY, mmaxY;
	private int msegments;
	private int cstart;
	private float cminX, cmaxX, cminY, cmaxY, dropLocal, mergeLocal, sminX, smaxX, sminY, smaxY;
	private int[] eventSegment = emptyi, activeIndex = emptyi;
	private int[] mergeMark = emptyi;
	private int mergeId;
	private int[] active = new int[16], slabActive = new int[16];

	// Holds back one slab so shared vertices are bit-identical, no cracks.
	private boolean held;
	private float py0, py1, pminX, pmaxX, pbottomMin, pbottomMax;
	private int precord, pcount;

	private BinCacheEntry capture;
	private int captureBlockStart, recordEnd, limitFloats;
	private boolean limitExceeded;
	private float capturePad = -1;
	private float[] captureQuads = new float[128];
	private int captureQuadsSize;

	Metrics metrics;
	int droppedContent; // Not only a metric: detects partial clip coverage.
	private int shapeSlabSegments, shapeMaxSegmentsPerPixel, shapeBinnedSegments;
	private float shapePixels, shapeSegmentChecks, pixelAreaScale;
	private boolean insideView;

	void beginFrame () {
		droppedContent = 0;
		if (RENDER_METRICS) {
			Metrics metrics = this.metrics;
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

	void beginPlan () {
		blendMode = BLEND_NORMAL;
		polygonRecord = -1;
		slabs = featherSlabs = 0;
		beginBatch();
	}

	void beginBatch () {
		if (RENDER_METRICS) metrics.slabs += slabs + featherSlabs;
		verticesSize = verticesStart;
		slabs = 0;
		featherSlabs = 0;
		boundsMinX = boundsMinY = Float.MAX_VALUE;
		boundsMaxX = boundsMaxY = -Float.MAX_VALUE;
		recordMark = -1;
		blendRunsSize = 0;
		blendRunKey = -1;
		polygonPageBits = 0;
	}

	private int blendBits () {
		return blendMode == BLEND_ADDITIVE ? BLEND_NORMAL : blendMode;
	}

	private void splitRun () {
		int key = blendBits() | polygonPageBits;
		if (key == blendRunKey) return;
		blendRunKey = key;
		addRun(slabs, key);
	}

	private void addRun (int slab, int key) {
		int[] runs = blendRuns;
		if (runs.length < blendRunsSize + RUN_SIZE) blendRuns = runs = grow(runs, blendRunsSize, RUN_SIZE);
		runs[blendRunsSize] = slab;
		runs[blendRunsSize + 1] = key;
		runs[blendRunsSize + 2] = drawIndex;
		blendRunsSize += RUN_SIZE;
	}

	void truncateRuns (int size, int key) {
		blendRunsSize = size;
		blendRunKey = key;
	}

	void repageRuns (int fromRun, int fromSlab, int bits) {
		int[] items = blendRuns;
		int n = blendRunsSize;
		for (int i = fromRun; i < n; i += RUN_SIZE)
			items[i + 1] = items[i + 1] & ~RUN_POLYGON_PAGE | bits;
		if (fromRun == n || items[fromRun] > fromSlab) {
			boolean previous = fromRun >= RUN_SIZE;
			int key = (previous ? items[fromRun - RUN_SIZE + 1] : blendBits()) & ~RUN_POLYGON_PAGE | bits;
			int order = previous ? items[fromRun - 1] : drawIndex;
			items = blendRuns = grow(blendRuns, n, RUN_SIZE);
			System.arraycopy(items, fromRun, items, fromRun + RUN_SIZE, n - fromRun);
			items[fromRun] = fromSlab;
			items[fromRun + 1] = key;
			items[fromRun + 2] = order;
			blendRunsSize = n + RUN_SIZE;
		}
		blendRunKey = blendRunKey == -1 ? -1 : blendRunKey & ~RUN_POLYGON_PAGE | bits;
		polygonPageBits = bits;
	}

	boolean suspendDark () {
		boolean had = hasDark;
		hasDark = false;
		return had;
	}

	void restoreDark (boolean hasDark) {
		this.hasDark = hasDark;
	}

	/** Shape color is the light tint. Style color multiplies evaluated paint before dark tint. Without dark, shape color includes
	 * style color. */
	void dark (float darkR, float darkG, float darkB, float styleR, float styleG, float styleB, float styleA) {
		hasDark = true;
		this.darkR = darkR;
		this.darkG = darkG;
		this.darkB = darkB;
		this.styleR = styleR;
		this.styleG = styleG;
		this.styleB = styleB;
		this.styleA = styleA;
	}

	void noDark () {
		hasDark = false;
	}

	int record () {
		if (recordMark < 0) recordMark = dataSize;
		return dataSize >> 2;
	}

	void addData (float x, float y, float z, float w) {
		int d = dataSize;
		float[] data = this.data;
		if (data.length < d + 4) this.data = data = grow(data, d, 4);
		data[d] = x;
		data[d + 1] = y;
		data[d + 2] = z;
		data[d + 3] = w;
		dataSize = d + 4;
	}

	void addData2 (float x, float y, float z, float w, float x2, float y2, float z2, float w2) {
		int d = dataSize;
		float[] data = this.data;
		if (data.length < d + 8) this.data = data = grow(data, d, 8);
		data[d] = x;
		data[d + 1] = y;
		data[d + 2] = z;
		data[d + 3] = w;
		data[d + 4] = x2;
		data[d + 5] = y2;
		data[d + 6] = z2;
		data[d + 7] = w2;
		dataSize = d + 8;
	}

	void reclaim () {
		if (recordMark >= 0) {
			dataSize = recordMark;
			recordMark = -1;
		}
	}

	/** Begins a shape. The bone space must be derived for the current pixel scale. */
	void begin (Space bone, float r, float g, float b, float a, int paintRecord, int featherRecord) {
		this.bone = bone;
		shapeR = r;
		shapeG = g;
		shapeB = b;
		shapeA = a;
		this.paintRecord = paintRecord;
		this.featherRecord = featherRecord;
		recordEnd = dataSize;
		limitExceeded = drop = pageFull = false;
		float drop = VECTOR_CONTOUR_DROP * bone.pixelSize;
		dropLocal = drop * dropScale;
		mergeLocal = Math.min(drop * 0.5f, dropLocal); // Merge never spans a kept contour.
		segmentsSize = 0;
		x = y = startX = startY = 0;
		cstart = 0;
		cminX = cmaxX = cminY = cmaxY = 0;
		sminX = sminY = Float.MAX_VALUE;
		smaxX = smaxY = -Float.MAX_VALUE;
	}

	void moveTo (float x, float y) {
		dropContour();
		startX = this.x = x;
		startY = this.y = y;
		cstart = segmentsSize;
		if (rotated) {
			cminX = cmaxX = y;
			cminY = cmaxY = -x;
		} else {
			cminX = cmaxX = x;
			cminY = cmaxY = y;
		}
	}

	void curveTo (float cx, float cy, float x, float y) {
		int i = segmentsSize;
		float[] items = segments;
		if (items.length < i + 6) {
			items = growSegments(6);
			if (items == null) return;
		}
		float bcx, bcy, bx, by;
		if (rotated) {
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
		segmentsSize = i + 6;
		if (bcx < cminX) cminX = bcx;
		if (bx < cminX) cminX = bx;
		if (bcx > cmaxX) cmaxX = bcx;
		if (bx > cmaxX) cmaxX = bx;
		if (bcy < cminY) cminY = bcy;
		if (by < cminY) cminY = by;
		if (bcy > cmaxY) cmaxY = bcy;
		if (by > cmaxY) cmaxY = by;
		this.x = x;
		this.y = y;
	}

	/** Returns null and drops the shape past {@link RenderSettings#BUDGET_SHAPE_SEGMENTS} or a data page. */
	private @Null float[] growSegments (int floats) {
		int needed = segmentsSize + floats, limit = Math.min(BUDGET_SHAPE_SEGMENTS, maxDataFloats >> 3) * 6;
		if (needed > limit) {
			drop = true;
			return null;
		}
		float[] items = segments;
		return segments = Arrays.copyOf(items, Math.min(Math.max(needed, items.length + (items.length >> 1)), limit));
	}

	void lineTo (float x, float y) { // Ports: seal Binner so this copy of Sink's binds curveTo statically.
		curveTo((this.x + x) * 0.5f, (this.y + y) * 0.5f, x, y);
	}

	void close () {
		if (x != startX || y != startY) lineTo(startX, startY);
	}

	void end () {
		dropContour();
		if (pathEmitter != null) {
			BinCacheEntry entry = capture;
			if (entry != null) {
				capture = null;
				if (!drop) {
					BinCapture c = entry.capture;
					int size = segmentsSize;
					if (c.block.length < size) c.block = new float[size + (size >> 2)];
					System.arraycopy(segments, 0, c.block, 0, size);
					c.blockSize = size;
					c.valid = true;
				}
			}
			pathEmitter.fill(this, segments, segmentsSize);
			return;
		}
		long t = RENDER_METRICS && DEBUG_PROFILE ? System.nanoTime() : 0;
		BinCacheEntry attempted = capture;
		bin();
		if (attempted != null && limitExceeded && !pageFull && !(meshFull && meshRetry)) {
			attempted.failed = true;
			attempted.failedTransient = meshFull;
			attempted.failedFloats = limitFloats;
			capture = null;
			dataSize = recordEnd;
			droppedContent--;
			limitExceeded = false;
			meshFull = false;
			bin();
		}
		if (RENDER_METRICS && DEBUG_PROFILE) metrics.binNanos += System.nanoTime() - t;
		capture = null;
		reclaim();
	}

	private void dropContour () {
		if (segmentsSize == cstart) return;
		float width = cmaxX - cminX, height = cmaxY - cminY;
		if ((width > height ? width : height) < dropLocal)
			segmentsSize = cstart;
		else {
			if (cminX < sminX) sminX = cminX;
			if (cmaxX > smaxX) smaxX = cmaxX;
			if (cminY < sminY) sminY = cminY;
			if (cmaxY > smaxY) smaxY = cmaxY;
		}
	}

	private void binTransform (Space bone) {
		if (rotated) {
			ba = bone.b;
			bb = -bone.a;
			bc = bone.d;
			bd = -bone.c;
		} else {
			ba = bone.a;
			bb = bone.b;
			bc = bone.c;
			bd = bone.d;
		}
		if (RENDER_METRICS) pixelAreaScale = pixelsPerUnit * pixelsPerUnit * bone.det * 0.5f;
	}

	private void viewRange (float worldX, float worldY) {
		float id = 1 / (ba * bd - bb * bc);
		float dx0 = viewX - worldX, dx1 = dx0 + viewWidth;
		float dy0 = viewY - worldY, dy1 = dy0 + viewHeight;
		float x0 = -bc * dx0, x1 = -bc * dx1, y0 = ba * dy0, y1 = ba * dy1;
		float lo = Math.min(x0, x1) + Math.min(y0, y1), hi = Math.max(x0, x1) + Math.max(y0, y1);
		if (id < 0) {
			viewLoY = hi * id;
			viewHiY = lo * id;
		} else {
			viewLoY = lo * id;
			viewHiY = hi * id;
		}
	}

	private void bin () {
		if (drop) {
			droppedContent++;
			return;
		}
		if (bone.degenerate) return;
		if (shapeA <= 0) return;
		int count = segmentsSize / 6;
		if (count == 0) {
			if (capture != null) {
				captureBlockStart = dataSize;
				captureQuadsSize = 0;
				commitCapture();
			}
			return;
		}

		binTransform(bone);
		bworldX = bone.worldX;
		bworldY = bone.worldY;

		float aaPadX = bone.aaPadX, aaPadY = bone.aaPadY;
		if (rotated) {
			float t = aaPadX;
			aaPadX = aaPadY;
			aaPadY = t;
		}
		float padX = aaPadX, padY = aaPadY, tolerancePadY = aaPadY / bone.padScale;

		float fMinX = 0, fMaxX = 0, fMinY = 0, fMaxY = 0;
		innerFill = false;
		if (featherRecord >= 0) {
			int f = featherRecord * 4;
			float strength = data[f], offX = data[f + 1], offY = data[f + 2];
			innerFill = data[f + 3] > 0;
			if (capture != null && capturePad >= 0) {
				fMinX = fMinY = -capturePad;
				fMaxX = fMaxY = capturePad;
			} else if (innerFill) {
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

		float[] s = segments;
		if (culled(ba, bb, bc, bd, bone.worldX, bone.worldY, sminX + fMinX - padX, sminY + fMinY - padY, smaxX + fMaxX + padX,
			smaxY + fMaxY + padY)) return;

		if (bounds.length < count * 2) {
			int n = Math.max(16, count * 3 / 2);
			activeIndex = new int[n];
			mergeMark = new int[n];
			n *= 2;
			bounds = new float[n];
			eventY = new float[n];
			eventSegment = new int[n];
		}

		float heightY = smaxY - sminY;
		aaScale = 1;
		if (!VECTOR_AA)
			aaScale = E5;
		else if (tolerancePadY > 0 && heightY > 0) {
			aaScale = AA_HEADROOM * heightY / (2 * count * tolerancePadY);
			if (aaScale > 1)
				aaScale = 1;
			else if (aaScale < E5) //
				aaScale = E5;
		}

		float padMinX = fMinX - aaScale * aaPadX, padMaxX = fMaxX + aaScale * aaPadX;
		float padMinY = fMinY - aaScale * aaPadY, padMaxY = fMaxY + aaScale * aaPadY;
		if (padMinY != padMinY || padMaxY != padMaxY) return;
		// No gaps when the pad rounds away (under 2 ulps at the farthest |y|) or a feather's blur passes it.
		float farY = Math.max(Math.abs(sminY), Math.abs(smaxY)) + Math.max(Math.abs(padMinY), Math.abs(padMaxY));
		shapeSkip = Float.POSITIVE_INFINITY;
		if (farY + (padMaxY - padMinY) * 0.25f > farY
			&& (featherRecord < 0 || data[featherRecord << 2] >= aaScale * Math.max(aaPadX, aaPadY) / (2 * AA_PAD)))
			shapeSkip = interiorSkip / (pixelsPerUnit * pixelsPerUnit * bone.det);

		if (dataSize + count * 8 > maxDataFloats) {
			droppedContent++;
			limitExceeded = true;
			limitFloats = maxDataFloats;
			pageFull = (recordMark >= 0 ? recordMark : recordEnd) > 0;
			return;
		}

		// Captures must stay translation-invariant; inner clamps need the full hull.
		boolean cull = capture == null && !innerFill;
		if (cull) viewRange(bone.worldX, bone.worldY);
		float viewLoY = cull ? this.viewLoY : 0, viewHiY = cull ? this.viewHiY : 0;

		writeColorRecord();

		markVertices = verticesSize;
		markSlabs = slabs;
		if (RENDER_METRICS) {
			shapeSlabSegments = shapeMaxSegmentsPerPixel = 0;
			shapeBinnedSegments = count;
			shapePixels = shapeSegmentChecks = 0;
		}
		if (capture != null) {
			captureBlockStart = dataSize;
			captureQuadsSize = 0;
		}
		segmentsBase = dataSize >> 2;

		float clampMinY = 0, clampMaxY = 0;
		int endBase = count;
		float globalMinX = Float.MAX_VALUE, globalMinY = Float.MAX_VALUE;
		float globalMaxX = -Float.MAX_VALUE, globalMaxY = -Float.MAX_VALUE;
		float[] eventY = this.eventY, bounds = this.bounds;
		int[] eventSegment = this.eventSegment;
		int segmentsBase4 = segmentsBase * 4;
		boolean inner = innerFill;
		int kept = 0;
		float[] items = data;
		if (items.length < dataSize + count * 8) data = items = grow(items, dataSize, count * 8);
		float mergeLocal = inner ? 0 : this.mergeLocal;
		msegments = 0;
		for (int i = 0, n = count * 6; i < n; i += 6) {
			float x0 = s[i], y0 = s[i + 1], x1 = s[i + 2], y1 = s[i + 3], x2 = s[i + 4], y2 = s[i + 5];
			float xLo = x0 < x2 ? x0 : x2, xHi = x0 > x2 ? x0 : x2;
			if (x1 < xLo || x1 > xHi) {
				float d = x0 - x1, ext = x0 - d * d / (x0 - 2 * x1 + x2);
				if (ext < xLo) xLo = ext;
				if (ext > xHi) xHi = ext;
			}
			if (!(xLo <= xHi)) return; // NaN would stall the sweep. Ports: NaN test, needs a bit test with fast math.
			float yLo = y0 < y2 ? y0 : y2, yHi = y0 > y2 ? y0 : y2;
			if (y1 < yLo || y1 > yHi) {
				float d = y0 - y1, ext = y0 - d * d / (y0 - 2 * y1 + y2);
				if (ext < yLo) yLo = ext;
				if (ext > yHi) yHi = ext;
			}
			if (!(yLo <= yHi)) return; // Ports: NaN test, needs a bit test with fast math.
			if (cull && (yHi + padMaxY < viewLoY || yLo + padMinY > viewHiY)) {
				if (msegments > 0) kept = keepMerge(items, kept, endBase, padMinX, padMaxX, padMinY, padMaxY);
				continue;
			}
			if (mergeLocal > 0) {
				if (msegments > 0 && x0 == mendX && y0 == mendY) {
					float uMinX = xLo < mminX ? xLo : mminX, uMaxX = xHi > mmaxX ? xHi : mmaxX;
					float uMinY = yLo < mminY ? yLo : mminY, uMaxY = yHi > mmaxY ? yHi : mmaxY;
					if (uMaxX - uMinX < mergeLocal && uMaxY - uMinY < mergeLocal) {
						mminX = uMinX;
						mmaxX = uMaxX;
						mminY = uMinY;
						mmaxY = uMaxY;
						mendX = x2;
						mendY = y2;
						msegments++;
						continue;
					}
				}
				if (msegments > 0) kept = keepMerge(items, kept, endBase, padMinX, padMaxX, padMinY, padMaxY);
				if (xHi - xLo < mergeLocal && yHi - yLo < mergeLocal) {
					msegments = 1;
					mx0 = x0;
					my0 = y0;
					mcx = x1;
					mcy = y1;
					mendX = x2;
					mendY = y2;
					mminX = xLo;
					mmaxX = xHi;
					mminY = yLo;
					mmaxY = yHi;
					continue;
				}
			}
			// keep(), inlined.
			int e = segmentsBase4 + kept * 8;
			items[e] = y0;
			items[e + 1] = y2;
			items[e + 2] = xLo;
			items[e + 3] = xHi;
			items[e + 4] = x0;
			items[e + 5] = x1;
			items[e + 6] = x2;
			items[e + 7] = y1;
			int b = kept << 1;
			bounds[b] = xLo + padMinX;
			bounds[b + 1] = xHi + padMaxX;
			eventY[kept] = yLo + padMinY;
			eventSegment[kept] = kept;
			eventY[endBase + kept] = yHi + padMaxY;
			eventSegment[endBase + kept] = kept;
			kept++;
			if (inner) {
				float bMinX = xLo + padMinX, bMaxX = xHi + padMaxX, minY = yLo + padMinY, maxY = yHi + padMaxY;
				if (bMinX < globalMinX) globalMinX = bMinX;
				if (minY < globalMinY) globalMinY = minY;
				if (bMaxX > globalMaxX) globalMaxX = bMaxX;
				if (maxY > globalMaxY) globalMaxY = maxY;
			}
		}
		if (msegments > 0) kept = keepMerge(items, kept, endBase, padMinX, padMaxX, padMinY, padMaxY);
		dataSize = segmentsBase4 + kept * 8;
		if (kept == 0) return;
		if (kept < count) {
			System.arraycopy(eventY, endBase, eventY, kept, kept);
			System.arraycopy(eventSegment, endBase, eventSegment, kept, kept);
			count = kept;
		}
		if (innerFill) {
			clampMinX = globalMinX - fMinX;
			clampMaxX = globalMaxX - fMaxX;
			clampMinY = globalMinY - fMinY;
			clampMaxY = globalMaxY - fMaxY;
		}

		if (count > 1) {
			long t = RENDER_METRICS && DEBUG_PROFILE ? System.nanoTime() : 0;
			sort(eventY, eventSegment, 0, count - 1);
			sort(eventY, eventSegment, count, count * 2 - 1);
			if (RENDER_METRICS && DEBUG_PROFILE) metrics.sortNanos += System.nanoTime() - t;
		}

		float slabMinY = Math.min((VECTOR_MERGE_SIZE > 1 ? tolerancePadY * VECTOR_MERGE_SIZE : tolerancePadY) / AA_PAD,
			MERGE_HEADROOM * heightY / count);

		long t = RENDER_METRICS && DEBUG_PROFILE ? System.nanoTime() : 0;
		boolean dropped = sweep(count, slabMinY, clampMinY, clampMaxY);
		if (RENDER_METRICS && DEBUG_PROFILE) metrics.sweepNanos += System.nanoTime() - t;
		if (dropped) return;
		if (capture != null) commitCapture();
		if (RENDER_METRICS) commitStats();
		recordMark = -1;
	}

	private void commitStats () {
		Metrics metrics = this.metrics;
		metrics.slabSegments += shapeSlabSegments;
		metrics.binnedSegments += shapeBinnedSegments;
		if (shapeMaxSegmentsPerPixel > metrics.maxSegmentsPerPixel) metrics.maxSegmentsPerPixel = shapeMaxSegmentsPerPixel;
		metrics.vectorPixels += shapePixels;
		metrics.segmentChecks += shapeSegmentChecks;
	}

	/** Mirrored in {@link #bin()}. */
	private int keep (float[] items, int kept, int endBase, float x0, float y0, float x1, float y1, float x2, float y2, float xLo,
		float xHi, float yLo, float yHi, float padMinX, float padMaxX, float padMinY, float padMaxY) {
		int i = segmentsBase * 4 + kept * 8;
		items[i] = y0;
		items[i + 1] = y2;
		items[i + 2] = xLo;
		items[i + 3] = xHi;
		items[i + 4] = x0;
		items[i + 5] = x1;
		items[i + 6] = x2;
		items[i + 7] = y1;
		i = kept << 1;
		bounds[i] = xLo + padMinX;
		bounds[i + 1] = xHi + padMaxX;
		eventY[kept] = yLo + padMinY;
		eventSegment[kept] = kept;
		eventY[endBase + kept] = yHi + padMaxY;
		eventSegment[endBase + kept] = kept;
		return kept + 1;
	}

	private int keepMerge (float[] items, int kept, int endBase, float padMinX, float padMaxX, float padMinY, float padMaxY) {
		float cx, cy, xLo, xHi, yLo, yHi;
		if (msegments == 1) {
			cx = mcx;
			cy = mcy;
			xLo = mminX;
			xHi = mmaxX;
			yLo = mminY;
			yHi = mmaxY;
		} else {
			cx = (mx0 + mendX) * 0.5f;
			cy = (my0 + mendY) * 0.5f;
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
		msegments = 0;
		return keep(items, kept, endBase, mx0, my0, cx, cy, mendX, mendY, xLo, xHi, yLo, yHi, padMinX, padMaxX, padMinY, padMaxY);
	}

	private boolean sweep (int count, float slabMinY, float clampMinY, float clampMaxY) {
		int[] activeItems = active;
		if (activeItems.length < count) active = activeItems = new int[Math.max(16, count * 3 / 2)];
		int[] slabItems = slabActive;
		if (slabItems.length < count) slabActive = slabItems = new int[Math.max(16, count * 3 / 2)];
		float[] eventY = this.eventY;
		int[] eventSegment = this.eventSegment, activeIndex = this.activeIndex, marks = mergeMark;
		boolean inner = innerFill;
		// Merged bands list the union: a missing crossing breaks winding.
		held = false;
		boolean merging = false, marked = false, addsPending = false;
		float mergeY0 = 0, mergeY1 = 0;
		int activeSize = 0, slabSize = 0, start = 0, end = count, endLimit = count * 2;
		float y = eventY[0];
		float nextBegin = y, nextEnd = eventY[count];
		while (true) {
			while (nextBegin == y) {
				int s = eventSegment[start++], size = activeSize;
				activeIndex[s] = size;
				activeItems[size] = s;
				activeSize = size + 1;
				addsPending = true;
				nextBegin = start < count ? eventY[start] : Float.NaN; // Ports: NaN sentinel, test start < count with fast math.
			}
			while (nextEnd == y) {
				int s = eventSegment[end++], pos = activeIndex[s], last = --activeSize;
				if (pos < last) {
					int moved = activeItems[last];
					activeItems[pos] = moved;
					activeIndex[moved] = pos;
				}
				if (end == endLimit) break;
				nextEnd = eventY[end];
			}
			if (end == endLimit) break;
			float by0 = y, by1 = nextBegin <= nextEnd ? nextBegin : nextEnd;
			y = by1;
			boolean empty = activeSize == 0;
			if (!empty && inner) {
				if (by0 < clampMinY) by0 = clampMinY;
				if (by1 > clampMaxY) by1 = clampMaxY;
				empty = by1 <= by0;
			}
			if (empty) {
				if (merging) {
					if (slab(mergeY0, mergeY1, slabItems, slabSize)) return true;
					merging = false;
				}
				continue;
			}
			if (!merging) {
				if (by1 - by0 >= slabMinY) {
					if (slab(by0, by1, activeItems, activeSize)) return true;
					continue;
				}
				merging = true;
				marked = false;
				addsPending = false;
				mergeY0 = by0;
				slabSize = activeSize;
				System.arraycopy(activeItems, 0, slabItems, 0, activeSize);
			} else if (slabSize + activeSize > MAX_SLAB_SEGMENTS) {
				if (slab(mergeY0, by0, slabItems, slabSize)) return true;
				marked = false;
				addsPending = false;
				mergeY0 = by0;
				slabSize = activeSize;
				System.arraycopy(activeItems, 0, slabItems, 0, activeSize);
			} else if (addsPending) {
				addsPending = false;
				if (!marked) {
					marked = true;
					int id = ++mergeId;
					if (id == 0) id = mergeId = 1;
					for (int i = 0; i < slabSize; i++)
						marks[slabItems[i]] = id;
				}
				int id = mergeId;
				for (int i = 0, n = activeSize; i < n; i++) {
					int s = activeItems[i];
					if (marks[s] != id) {
						marks[s] = id;
						slabItems[slabSize++] = s;
					}
				}
			}
			mergeY1 = by1;
			if (by1 - mergeY0 >= slabMinY) {
				if (slab(mergeY0, mergeY1, slabItems, slabSize)) return true;
				merging = false;
			}
		}
		if (merging && slab(mergeY0, mergeY1, slabItems, slabSize)) return true;
		if (held) quad(py0, py1, pbottomMin, pbottomMax, pminX, pmaxX, precord, pcount);
		return false;
	}

	private boolean slab (float y0, float y1, int[] list, int n) {
		int listFloats = (n + 3) & ~3;
		if (n > MAX_SLAB_SEGMENTS || dataSize + listFloats + 4 > maxDataFloats || featherSlabs + slabs + 2 > maxBatchSlabs)
			return slabFull(n, listFloats + 4);
		float minX = Float.MAX_VALUE, maxX = -Float.MAX_VALUE;
		int d = dataSize, listTexel = d >> 2, origin = listTexel - segmentsBase;
		float[] items = data, bounds = this.bounds;
		if (items.length < d + listFloats + 8) data = items = grow(items, d, listFloats + 8);
		for (int i = 0; i < n; i++) {
			int s = list[i], b = s << 1;
			items[d + i] = origin - b;
			float lo = bounds[b], hi = bounds[b + 1];
			if (lo < minX) minX = lo;
			if (hi > maxX) maxX = hi;
		}
		if (innerFill) {
			if (minX < clampMinX) minX = clampMinX;
			if (maxX > clampMaxX) maxX = clampMaxX;
		}
		d += listFloats;
		boolean gapped = n > 1 && (y1 - y0) * (maxX - minX) * n >= shapeSkip && gap(list, n, y0, y1, minX, maxX, d);
		if (gapped && d + 8 > maxDataFloats) {
			if (capture != null && recordMark > 0) return slabFull(n, listFloats + 8);
			gapped = false;
		}
		if (gapped) {
			items[d + 4] = items[d];
			items[d + 5] = items[d + 1];
			items[d + 2] = 0;
			items[d + 3] = 0;
		}
		items[d + SLAB_LIST] = listTexel;
		items[d + SLAB_COUNT] = n;
		if (gapped) d += 4;
		int slabRecord = d >> 2;
		items[d + SLAB_COLOR] = colorRecord;
		items[d + SLAB_APPEARANCE] = appearance;
		dataSize = d + 4;
		if (gapped) slabRecord = -slabRecord;
		if (RENDER_METRICS) {
			shapeSlabSegments += n;
			if (n > shapeMaxSegmentsPerPixel) shapeMaxSegmentsPerPixel = n;
		}
		float bottomMin = minX, bottomMax = maxX;
		if (held && py1 == y0) {
			float umin = pminX < minX ? pminX : minX, umax = pmaxX > maxX ? pmaxX : maxX;
			quad(py0, py1, pbottomMin, pbottomMax, umin, umax, precord, pcount);
			bottomMin = umin;
			bottomMax = umax;
		} else if (held) //
			quad(py0, py1, pbottomMin, pbottomMax, pminX, pmaxX, precord, pcount);
		held = true;
		py0 = y0;
		py1 = y1;
		pminX = minX;
		pmaxX = maxX;
		pbottomMin = bottomMin;
		pbottomMax = bottomMax;
		precord = slabRecord;
		pcount = n;
		return false;
	}

	private boolean slabFull (int n, int floats) {
		droppedContent++;
		limitExceeded = true;
		limitFloats = n > MAX_SLAB_SEGMENTS ? Integer.MAX_VALUE : maxDataFloats;
		if (featherSlabs + slabs + 2 > maxBatchSlabs) meshFull = true;
		if (n <= MAX_SLAB_SEGMENTS && dataSize + floats > maxDataFloats) pageFull = recordMark > 0;
		dropShape();
		return true;
	}

	/** Writes A and B at record for an x interval no padded range meets, if it pays for the header fetch. */
	private boolean gap (int[] list, int n, float y0, float y1, float minX, float maxX, int record) {
		float lo = y0, hi = y1;
		if (capture == null && !innerFill) { // NaN view bounds: not culled.
			if (viewLoY > lo) lo = viewLoY;
			if (viewHiY < hi) hi = viewHiY;
		}
		float y = (lo + hi) * 0.5f;
		if (!(y > lo && y < hi)) return false; // Ports: NaN test, needs a bit test with fast math.
		// Closed contours: one sample height gives the winding.
		if (featherRecord >= 0) y -= data[(featherRecord << 2) + 2];
		float width = maxX - minX, x = (minX + maxX) * 0.5f;
		int cost = n + ((n + 3) >> 2); // Fetches saved per gap fragment.
		for (int probe = 0;; probe++) {
			boolean open = probe(list, n, x, y, record);
			float[] items = data;
			float gapLo = items[record + 2], gapHi = items[record + 3], gap = gapHi - gapLo;
			if (open && gap * cost > width - gap) return true;
			if (probe == 1) return false;
			float left = gapLo - minX, right = maxX - gapHi, side = left > right ? left : right;
			if (side * cost <= width - side) return false;
			x = left > right ? (minX + gapLo) * 0.5f : (gapHi + maxX) * 0.5f;
		}
	}

	/** Writes A, B and the open interval around x at record, else returns false with a range covering x there. */
	private boolean probe (int[] list, int n, float x, float y, int record) {
		float padLeft = -Float.MAX_VALUE, padRight = Float.MAX_VALUE, left = -Float.MAX_VALUE, right = Float.MAX_VALUE;
		int winding = 0;
		float[] bounds = this.bounds, items = data;
		int base = segmentsBase << 2;
		for (int i = 0; i < n; i++) {
			int s = list[i], b = s << 1, o = base + (s << 3);
			float padHi = bounds[b + 1];
			if (padHi < x) {
				if (padHi > padLeft) padLeft = padHi;
				if (items[o + 3] > left) left = items[o + 3];
				continue;
			}
			float padLo = bounds[b];
			if (!(padLo > x)) {
				items[record + 2] = padLo;
				items[record + 3] = padHi;
				return false;
			}
			if (padLo < padRight) padRight = padLo;
			if (items[o + 2] < right) right = items[o + 2];
			if (items[o + 1] < y) winding++;
			if (items[o] < y) winding--;
		}
		if (winding != 0 && !innerFill) { // An inner fill draws nothing in a gap: its two coverages are equal there.
			items[record] = left;
			items[record + 1] = right;
		} else {
			items[record] = right;
			items[record + 1] = left;
		}
		items[record + 2] = padLeft;
		items[record + 3] = padRight;
		return true;
	}

	private float gapPad () {
		float pad = aaScale * (rotated ? bone.aaPadY : bone.aaPadX);
		if (featherRecord >= 0) {
			int f = featherRecord << 2;
			pad += data[f];
			if (data[f + 3] > 0) pad += Math.abs(data[f + 1]);
		}
		return pad;
	}

	/** Writes the color record and sets the slab appearance: the AA scale when 0 to 1, paint record + 2 when above 1, -(feather
	 * record + 2) when below -1, else -1 with an appearance record following: paint and feather records (-1 for none), AA scale,
	 * and dark + 2 * (polygon record + 1). With dark, dark and style color records follow that. */
	private void writeColorRecord () {
		splitRun();
		int d = dataSize;
		if (recordMark < 0) recordMark = d;
		colorRecord = d >> 2;
		float[] data = this.data;
		if (data.length < d + COLOR_FLOATS) this.data = data = grow(data, d, COLOR_FLOATS);
		float r = shapeR, g = shapeG, b = shapeB, a = shapeA, darkScale = a;
		r *= a;
		g *= a;
		b *= a;
		if (blendMode == BLEND_ADDITIVE) a = additive(a);
		finalR = r;
		finalG = g;
		finalB = b;
		finalA = a;
		data[d] = r;
		data[d + 1] = g;
		data[d + 2] = b;
		data[d + 3] = a;
		dataSize = d += 4;
		if (hasDark || polygonRecord >= 0) {
			appearance = -1;
			data[d] = paintRecord;
			data[d + 1] = featherRecord;
			data[d + 2] = aaScale;
			data[d + 3] = (hasDark ? 1 : 0) + (polygonRecord + 1) * 2;
			dataSize = d += 4;
			if (hasDark) {
				data[d] = darkR * darkScale;
				data[d + 1] = darkG * darkScale;
				data[d + 2] = darkB * darkScale;
				data[d + 3] = 0;
				data[d + 4] = styleR * styleA;
				data[d + 5] = styleG * styleA;
				data[d + 6] = styleB * styleA;
				data[d + 7] = styleA;
				dataSize = d + 8;
			}
			return;
		}
		boolean paint = paintRecord >= 0, feather = featherRecord >= 0;
		if (!paint && !feather)
			appearance = aaScale;
		else if (aaScale == 1 && paint != feather)
			appearance = paint ? paintRecord + 2 : -featherRecord - 2;
		else {
			appearance = -1;
			data[d] = paintRecord;
			data[d + 1] = featherRecord;
			data[d + 2] = aaScale;
			data[d + 3] = 0;
			dataSize = d + 4;
		}
	}

	/** @param pad Symmetric bin space feather inflation for inner feather capacity, or -1. */
	void beginCapture (BinCacheEntry cache, float[] tolerance, int toleranceCount, float pad) {
		capture = cache;
		capturePad = pad;
		BinCapture c = cache.capture;
		c.valid = false;
		if (c.tolerance.length < toleranceCount) c.tolerance = new float[toleranceCount];
		System.arraycopy(tolerance, 0, c.tolerance, 0, toleranceCount);
		c.toleranceCount = toleranceCount;
	}

	private void commitCapture () {
		BinCacheEntry entry = capture;
		BinCapture c = entry.capture;
		int size = dataSize - captureBlockStart;
		if (size + captureQuadsSize > maxDataFloats) {
			c.valid = false;
			entry.failed = true;
			entry.failedTransient = false;
			entry.failedFloats = maxDataFloats;
			return;
		}
		if (c.block.length < size) c.block = new float[size + (size >> 2)];
		System.arraycopy(data, captureBlockStart, c.block, 0, size);
		c.blockSize = size;
		if (c.quads.length < captureQuadsSize) c.quads = new float[captureQuadsSize + (captureQuadsSize >> 2)];
		System.arraycopy(captureQuads, 0, c.quads, 0, captureQuadsSize);
		c.quadsSize = captureQuadsSize;
		c.aaScale = aaScale;
		c.rotated = rotated;
		c.valid = true;
		entry.failed = false;
		pasted(entry, captureBlockStart >> 2, paintRecord < 0 && featherRecord < 0 && !hasDark && polygonRecord < 0);
		float[] quads = c.quads, blockData = c.block;
		int gaps = 0;
		for (int i = 0, qn = c.quadsSize; i < qn; i += 8) {
			int record = (int)quads[i + 6], o = record << 2, head = o;
			if (record < 0) {
				o = -o;
				head = o - 4;
				gaps++;
			}
			blockData[head + SLAB_LIST] = 0;
			blockData[o + SLAB_COLOR] = 0;
			blockData[o + SLAB_APPEARANCE] = 0;
			// The list's padding, unwritten: a capture mustn't depend on what a reused arena held.
			for (int p = head - (-(int)quads[i + 7] & 3); p < head; p++)
				blockData[p] = 0;
		}
		c.gaps = gaps;
	}

	private void pasted (BinCacheEntry c, int baseOffset, boolean plain) {
		c.pasteBase = baseOffset;
		c.pastePageId = dataPageId;
		c.pastePlain = plain;
		c.pasteR = finalR;
		c.pasteG = finalG;
		c.pasteB = finalB;
		c.pasteA = finalA;
	}

	/** Floats a cache hit will append, excluding paint and feather records.
	 * @param records True when the hit writes paint or feather records or maps through a polygon record: it can't reuse the
	 *           paste's records. */
	int pasteFloats (BinCacheEntry c, boolean records, float r, float g, float b, float a) {
		if (c.pastePageId != dataPageId) return c.capture.blockSize + COLOR_FLOATS;
		if (!records && !hasDark && c.pastePlain && pasteMatches(c, r, g, b, a)) return 0;
		return COLOR_FLOATS + (c.capture.quadsSize >> 1) + (c.capture.gaps << 2);
	}

	private boolean pasteMatches (BinCacheEntry c, float r, float g, float b, float a) {
		r *= a;
		g *= a;
		b *= a;
		if (blendMode == BLEND_ADDITIVE) a = additive(a);
		return r == c.pasteR && g == c.pasteG && b == c.pasteB && a == c.pasteA;
	}

	/** Replays a cached shape into the {@link #pasteFloats} the caller reserved, or in path mode fills its segments. */
	void emitCached (BinCacheEntry c, Space bone, float r, float g, float b, float a, int paintRecord, int featherRecord,
		float slideX, float slideY) {
		if (pathEmitter != null) {
			begin(bone, r, g, b, a, paintRecord, featherRecord);
			pathEmitter.fill(this, c.capture.block, c.capture.blockSize);
			if (RENDER_METRICS) metrics.cacheHits++;
			return;
		}
		long time = RENDER_METRICS && DEBUG_PROFILE ? System.nanoTime() : 0;
		this.bone = bone;
		BinCapture cached = c.capture;
		if (!bone.degenerate && a > 0 && cached.quadsSize > 0) {
			binTransform(bone);
			float worldX = bone.worldX + ba * slideX + bb * slideY, worldY = bone.worldY + bc * slideX + bd * slideY;
			viewRange(worldX, worldY);
			float viewLoY = this.viewLoY, viewHiY = this.viewHiY;
			float[] q = cached.quads;
			bworldX = worldX;
			bworldY = worldY;
			shapeR = r;
			shapeG = g;
			shapeB = b;
			shapeA = a;
			this.paintRecord = paintRecord;
			this.featherRecord = featherRecord;
			aaScale = cached.aaScale;
			if (RENDER_METRICS) {
				shapeSlabSegments = shapeMaxSegmentsPerPixel = shapeBinnedSegments = 0;
				shapePixels = shapeSegmentChecks = 0;
			}
			float pad = 0;
			if (RENDER_METRICS) pad = gapPad();
			boolean plain = paintRecord < 0 && featherRecord < 0 && !hasDark && polygonRecord < 0, records = false;
			int baseOffset, qn = cached.quadsSize;
			boolean gapped = cached.gaps > 0, fresh = false;
			if (c.pastePageId == dataPageId) {
				baseOffset = c.pasteBase;
				if (plain && c.pastePlain && pasteMatches(c, r, g, b, a))
					splitRun();
				else {
					writeColorRecord();
					int floats = (qn >> 1) + (cached.gaps << 2);
					if (data.length < dataSize + floats) data = grow(data, dataSize, floats);
					records = true;
				}
			} else {
				writeColorRecord();
				baseOffset = dataSize >> 2;
				float[] items = data;
				if (items.length < dataSize + cached.blockSize) data = items = grow(items, dataSize, cached.blockSize);
				System.arraycopy(cached.block, 0, items, dataSize, cached.blockSize);
				dataSize += cached.blockSize;
				fresh = true;
				pasted(c, baseOffset, plain);
			}
			// quad(), inlined.
			int vi = verticesSize;
			float[] v = vertices;
			if (v.length < vi + (qn >> 3) * (MESH_VERTEX_SIZE * 4)) vertices = v = grow(v, vi, (qn >> 3) * (MESH_VERTEX_SIZE * 4));
			float pa = ba, pb = bb, pc = bc, pd = bd;
			boolean bounded = this.bounded;
			int start = vi;
			float[] items = data;
			float color = colorRecord, appearance = this.appearance;
			for (int i = 0; i < qn; i += 8) {
				float y0 = q[i], y1 = q[i + 1];
				if (y1 < viewLoY || y0 > viewHiY) {
					if (fresh) { // A later reuse may draw the quad.
						int relative = (int)q[i + 6], sign = relative >> 31;
						int head = baseOffset + (relative ^ sign), o = head - sign << 2;
						items[(head << 2) + SLAB_LIST] = head - (((int)q[i + 7] + 3) >> 2);
						items[o + SLAB_COLOR] = color;
						items[o + SLAB_APPEARANCE] = appearance;
					}
					continue;
				}
				float minBottom = q[i + 2], maxBottom = q[i + 3], minTop = q[i + 4], maxTop = q[i + 5];
				int count = (int)q[i + 7], record = baseOffset + (int)q[i + 6], sign = 0;
				if (gapped) {
					int relative = (int)q[i + 6];
					sign = relative >> 31;
					record = baseOffset + ((relative ^ sign) - sign);
				}
				if (fresh) {
					int head = record + sign, o = record << 2;
					items[(head << 2) + SLAB_LIST] = head - ((count + 3) >> 2);
					items[o + SLAB_COLOR] = color;
					items[o + SLAB_APPEARANCE] = appearance;
				}
				if (records) {
					int d = dataSize, o = record << 2;
					// Branchless: a gapless record overwrites the header. First two floats: pasted A, B, else list and count.
					items[d + SLAB_LIST] = items[((record + sign) << 2) + SLAB_LIST];
					items[d + SLAB_COUNT] = count;
					items[d + 2] = 0;
					items[d + 3] = 0;
					d += sign & 4;
					items[d] = items[o];
					items[d + 1] = items[o + 1];
					items[d + SLAB_COLOR] = color;
					items[d + SLAB_APPEARANCE] = appearance;
					record = d >> 2;
					dataSize = d + 4;
				}
				float rec = (record ^ sign) - sign;
				float x0 = pb * y0 + worldX, y0w = pd * y0 + worldY;
				float x1 = pb * y1 + worldX, y1w = pd * y1 + worldY;
				float ax = pa * minBottom + x0, ay = pc * minBottom + y0w;
				float bx = pa * maxBottom + x0, by = pc * maxBottom + y0w;
				float cx = pa * maxTop + x1, cy = pc * maxTop + y1w;
				float dx = pa * minTop + x1, dy = pc * minTop + y1w;
				if (RENDER_METRICS) {
					float gapWidth = 0;
					if (sign < 0) gapWidth = Math.abs(data[(record << 2) + 1] - data[record << 2]) - 2 * pad;
					quadMetrics(y0, y1, minBottom, maxBottom, minTop, maxTop, count, gapWidth, ax, ay, bx, by, cx, cy, dx, dy);
					shapeSlabSegments += count;
					if (count > shapeMaxSegmentsPerPixel) shapeMaxSegmentsPerPixel = count;
				}
				if (bounded) bound(ax, ay, bx, by, cx, cy, dx, dy);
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
				vi += MESH_VERTEX_SIZE * 4;
			}
			verticesSize = vi;
			slabs += (vi - start) / (MESH_VERTEX_SIZE * 4);
			if (RENDER_METRICS) {
				commitStats();
				metrics.cacheHits++;
			}
			recordMark = -1;
		} else if (RENDER_METRICS && cached.quadsSize == 0) //
			metrics.cacheHits++;
		reclaim();
		if (RENDER_METRICS && DEBUG_PROFILE) metrics.cacheNanos += System.nanoTime() - time;
	}

	void compositeColor (float r, float g, float b, float a) {
		float lightA = a;
		r *= a;
		g *= a;
		b *= a;
		if (hasDark) {
			float sa = styleA, sr = styleR * sa, sg = styleG * sa, sb = styleB * sa;
			r = darkR * lightA * (sa - sr) + r * sr;
			g = darkG * lightA * (sa - sg) + g * sg;
			b = darkB * lightA * (sa - sb) + b * sb;
			a *= sa;
		}
		if (blendMode == BLEND_ADDITIVE) a = additive(a);
		compositeR = r;
		compositeG = g;
		compositeB = b;
		compositeA = a;
	}

	/** A color record's alpha for additive drawn with normal blending. vector.frag needs the alpha to convert colors, so
	 * {@link #linearColorSpace} adds twice {@link #additive} instead of scaling. */
	private float additive (float alpha) {
		return linearColorSpace ? alpha + (additive << 1) : alpha * (255 - additive) * (1 / 255f);
	}

	boolean compositeFits (int count) {
		return dataSize + count * 12 <= maxDataFloats && featherSlabs + slabs + count <= maxBatchSlabs;
	}

	/** Emits a world space quad and returns its mapping texel. Requires {@link #compositeFits(int)}. */
	int composite (float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3) {
		int key = blendBits() | polygonPageBits;
		if (key != blendRunKey) {
			blendRunKey = key;
			addRun(slabs, key);
		}
		int d = dataSize, record = d >> 2;
		float[] data = this.data;
		if (data.length < d + 12) this.data = data = grow(data, d, 12);
		data[d] = 0; // Patched at produce.
		data[d + 1] = 0;
		data[d + 2] = 0;
		data[d + 3] = 0;
		data[d + 4] = record; // Slab record: x mapping texel, y < 0 marks a composite, z polygon record or -1.
		data[d + 5] = -1;
		data[d + 6] = polygonRecord;
		data[d + 7] = 0;
		data[d + 8] = compositeR;
		data[d + 9] = compositeG;
		data[d + 10] = compositeB;
		data[d + 11] = compositeA;
		dataSize = d + 12;
		if (bounded) {
			float lo = Math.min(Math.min(x0, x1), Math.min(x2, x3)), hi = Math.max(Math.max(x0, x1), Math.max(x2, x3));
			if (lo < boundsMinX) boundsMinX = lo;
			if (hi > boundsMaxX) boundsMaxX = hi;
			lo = Math.min(Math.min(y0, y1), Math.min(y2, y3));
			hi = Math.max(Math.max(y0, y1), Math.max(y2, y3));
			if (lo < boundsMinY) boundsMinY = lo;
			if (hi > boundsMaxY) boundsMaxY = hi;
		}
		float[] v = vertices;
		if (v.length < verticesSize + MESH_VERTEX_SIZE * 4) vertices = v = grow(v, verticesSize, MESH_VERTEX_SIZE * 4);
		int i = verticesSize;
		float rec = record + 1;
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
		verticesSize += MESH_VERTEX_SIZE * 4;
		slabs++;
		return record;
	}

	void fill (float[] points, int[] contours, int contourCount, @Null int[] list, int controlLength) {
		boolean rotated = this.rotated;
		float dropLocal = this.dropLocal;
		for (int ci = 0, cn = list == null ? contourCount : list.length; ci < cn; ci++) {
			int c = list == null ? ci : list[ci];
			int entry = contours[c], p = entry >> 1;
			int n = ((c + 1 < contourCount ? contours[c + 1] >> 1 : controlLength) - p - 2) >> 2;
			if (n == 0) continue;
			float[] items = segments;
			if (items.length < segmentsSize + n * 6 + 6) {
				items = growSegments(n * 6 + 6);
				if (items == null) break;
			}
			int start = segmentsSize, i = start;
			float sx = points[p], sy = points[p + 1];
			float minX, maxX, minY, maxY;
			if (rotated) {
				minX = maxX = sy;
				minY = maxY = -sx;
				for (int wn = i + n * 6; i < wn; p += 4, i += 6) {
					float bcx = points[p + 3], bcy = -points[p + 2], bx = points[p + 5], by = -points[p + 4];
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
				for (int wn = i + n * 6; i < wn; p += 4, i += 6) {
					float bcx = points[p + 2], bcy = points[p + 3], bx = points[p + 4], by = points[p + 5];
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
			float ex = points[p], ey = points[p + 1];
			if (ex != sx || ey != sy) {
				float mx = (ex + sx) * 0.5f, my = (ey + sy) * 0.5f;
				float bcx, bcy, bx, by;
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
			segmentsSize = i;
			// dropContour, inlined.
			float width = maxX - minX, height = maxY - minY;
			if ((width > height ? width : height) < dropLocal)
				segmentsSize = start;
			else {
				if (minX < sminX) sminX = minX;
				if (maxX > smaxX) smaxX = maxX;
				if (minY < sminY) sminY = minY;
				if (maxY > smaxY) smaxY = maxY;
			}
		}
		cstart = segmentsSize;
		end();
	}

	/** @param record Negated when gapped. */
	private void quad (float y0, float y1, float minBottom, float maxBottom, float minTop, float maxTop, int record, int count) {
		if (capture != null) captureQuad(y0, y1, minBottom, maxBottom, minTop, maxTop, record, count);
		int i = verticesSize;
		float[] v = vertices;
		if (v.length < i + 4 * MESH_VERTEX_SIZE) vertices = v = grow(v, i, 4 * MESH_VERTEX_SIZE);
		float pa = this.ba, pb = this.bb, pc = this.bc, pd = this.bd, rec = record;
		float x0 = pb * y0 + bworldX, y0w = pd * y0 + bworldY;
		float x1 = pb * y1 + bworldX, y1w = pd * y1 + bworldY;
		float ax = pa * minBottom + x0, ay = pc * minBottom + y0w;
		float bx = pa * maxBottom + x0, by = pc * maxBottom + y0w;
		float cx = pa * maxTop + x1, cy = pc * maxTop + y1w;
		float dx = pa * minTop + x1, dy = pc * minTop + y1w;
		if (RENDER_METRICS) {
			float gapWidth = 0;
			if (record < 0) gapWidth = Math.abs(data[(-record << 2) + 1] - data[-record << 2]) - 2 * gapPad();
			quadMetrics(y0, y1, minBottom, maxBottom, minTop, maxTop, count, gapWidth, ax, ay, bx, by, cx, cy, dx, dy);
		}
		if (bounded) bound(ax, ay, bx, by, cx, cy, dx, dy);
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
		verticesSize = i + MESH_VERTEX_SIZE * 4;
		slabs++;
	}

	private void captureQuad (float y0, float y1, float minBottom, float maxBottom, float minTop, float maxTop, int record,
		int count) {
		int ci = captureQuadsSize;
		float[] cq = captureQuads = grow(captureQuads, ci, 8);
		cq[ci] = y0;
		cq[ci + 1] = y1;
		cq[ci + 2] = minBottom;
		cq[ci + 3] = maxBottom;
		cq[ci + 4] = minTop;
		cq[ci + 5] = maxTop;
		int base = captureBlockStart >> 2;
		cq[ci + 6] = record < 0 ? record + base : record - base;
		cq[ci + 7] = count;
		captureQuadsSize = ci + 8;
	}

	private void quadMetrics (float y0, float y1, float minBottom, float maxBottom, float minTop, float maxTop, int count,
		float gapWidth, float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy) {
		float area = (y1 - y0) * ((maxBottom - minBottom) + (maxTop - minTop)) * pixelAreaScale;
		float gap = gapWidth > 0 ? (y1 - y0) * gapWidth * 2 * pixelAreaScale : 0;
		if (!insideView) {
			float fraction = viewFraction(ax, ay, bx, by, cx, cy, dx, dy);
			area *= fraction;
			gap *= fraction;
		}
		shapePixels += area;
		shapeSegmentChecks += (area - gap) * count;
	}

	private void bound (float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy) {
		float lo = Math.min(Math.min(ax, bx), Math.min(cx, dx)), hi = Math.max(Math.max(ax, bx), Math.max(cx, dx));
		if (lo < boundsMinX) boundsMinX = lo;
		if (hi > boundsMaxX) boundsMaxX = hi;
		lo = Math.min(Math.min(ay, by), Math.min(cy, dy));
		hi = Math.max(Math.max(ay, by), Math.max(cy, dy));
		if (lo < boundsMinY) boundsMinY = lo;
		if (hi > boundsMaxY) boundsMaxY = hi;
	}

	boolean culled (float a, float b, float c, float d, float worldX, float worldY, float minX, float minY, float maxX,
		float maxY) {
		float ax = a * minX, bx = a * maxX, ay = b * minY, by = b * maxY;
		float wMaxX = (ax > bx ? ax : bx) + (ay > by ? ay : by) + worldX;
		if (wMaxX < viewX) return true;
		float wMinX = (ax < bx ? ax : bx) + (ay < by ? ay : by) + worldX;
		if (wMinX > viewX + viewWidth) return true;
		float cx = c * minX, dx = c * maxX, cy = d * minY, dy = d * maxY;
		float wMaxY = (cx > dx ? cx : dx) + (cy > dy ? cy : dy) + worldY;
		if (wMaxY < viewY) return true;
		float wMinY = (cx < dx ? cx : dx) + (cy < dy ? cy : dy) + worldY;
		if (wMinY > viewY + viewHeight) return true;
		if (RENDER_METRICS)
			insideView = wMinX >= viewX && wMaxX <= viewX + viewWidth && wMinY >= viewY && wMaxY <= viewY + viewHeight;
		return false;
	}

	private void dropShape () {
		dataSize = recordMark;
		verticesSize = markVertices;
		slabs = markSlabs;
	}

	private float viewFraction (float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy) {
		float minX = Math.min(Math.min(ax, bx), Math.min(cx, dx)), maxX = Math.max(Math.max(ax, bx), Math.max(cx, dx));
		float minY = Math.min(Math.min(ay, by), Math.min(cy, dy)), maxY = Math.max(Math.max(ay, by), Math.max(cy, dy));
		float w = Math.min(maxX, viewX + viewWidth) - Math.max(minX, viewX);
		float h = Math.min(maxY, viewY + viewHeight) - Math.max(minY, viewY);
		return w > 0 && h > 0 ? w * h / ((maxX - minX) * (maxY - minY)) : 0;
	}

	static private void sort (float[] keys, int[] values, int lo, int hi) {
		while (lo < hi) {
			if (hi - lo < 48) { // Measured.
				for (int i = lo + 1; i <= hi; i++) {
					float k = keys[i];
					int v = values[i], j = i - 1;
					for (; j >= lo && keys[j] > k; j--) {
						keys[j + 1] = keys[j];
						values[j + 1] = values[j];
					}
					keys[j + 1] = k;
					values[j + 1] = v;
				}
				return;
			}
			float p = keys[(lo + hi) >>> 1];
			int i = lo - 1, j = hi + 1;
			while (true) {
				do {
					i++;
				} while (keys[i] < p);
				do {
					j--;
				} while (keys[j] > p);
				if (i >= j) break;
				float k = keys[i];
				keys[i] = keys[j];
				keys[j] = k;
				int v = values[i];
				values[i] = values[j];
				values[j] = v;
			}
			if (j - lo < hi - j) {
				sort(keys, values, lo, j);
				lo = j + 1;
			} else {
				sort(keys, values, j + 1, hi);
				hi = j;
			}
		}
	}
}
