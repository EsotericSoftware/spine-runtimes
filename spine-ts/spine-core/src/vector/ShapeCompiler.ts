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
import { Matrix4 } from "../Matrix4.js";
import type { Metrics } from "../render/Metrics.js";
import { RenderSettings } from "../render/RenderSettings.js";
import { RenderSnapshot } from "../render/RenderSnapshot.js";
import type { Texture, TextureRegion } from "../Texture.js";
import { MathUtils, type NumberArrayLike, Utils } from "../Utils.js";
import type { BinCache, SharedShape } from "./BinCache.js";
import { BinCacheEntry } from "./BinCacheEntry.js";
import { BinCapture } from "./BinCapture.js";
import type { Binner } from "./Binner.js";
import { Cubic } from "./Cubic.js";
import { Dasher } from "./Dasher.js";
import type { Feather } from "./Feather.js";
import { Hash64 } from "./Hash64.js";
import type { Paint } from "./Paint.js";
import { Painter } from "./Painter.js";
import { ShapeAttachment } from "./ShapeAttachment.js";
import { Sink } from "./Sink.js";
import { SlabPainter } from "./SlabPainter.js";
import { Space } from "./Space.js";
import { Align, Stroke } from "./Stroke.js";
import { Stroker } from "./Stroker.js";
import { Style } from "./Style.js";
import { TransformSink } from "./TransformSink.js";
import { Trimmer } from "./Trimmer.js";

const ALIGN_OVERLAP = 1.3, FEATHER_CULL = 0.02;
/** {@link BinCache}'s free captures per compiler. */
const COMPILER_FREE = 16;
const FLOAT_MAX = MathUtils.floatMax, INT_MAX = 2147483647, INT_MIN = -2147483648;

const {
	ENTRY_STATE, ENTRY_FLAGS, ENTRY_OBJECT, ENTRY_TINT, ENTRY_BLEND, ENTRY_OFFSET, ENTRY_COUNT, ENTRY_BLOCK, ENTRY_BLOCK_LENGTH,
	VECTOR_STATE_LIGHT, VECTOR_STATE_DARK, VECTOR_STATE_TRANSFORM, VECTOR_STATE_RIGID, VECTOR_FLAG_DARK, VECTOR_FLAG_STATIC,
	VECTOR_FLAG_SPLIT, VECTOR_FLAG_RIGID, VECTOR_FLAG_ANCHORS, VECTOR_FLAG_BLENDS, VECTOR_ADDITIVE_SHIFT, TINT_ALPHA, TINT_MUL, TINT_ADD
} = RenderSnapshot;

/** Shape compilation shared by {@link SlabCompiler} (GPU slabs) and {@link PathEmitter} (fill paths for canvas backends): decodes
 * a {@link RenderSnapshot} shape entry, culls its styles against the view, selects bin cache entries, and streams each style
 * through the stroke pipeline into the {@link Binner}. Bin caches carry across plans.
 * @internal */
export abstract class ShapeCompiler {
	static readonly E3 = 1e-3;
	static readonly E4 = 1e-4;
	static readonly E5 = 1e-5;
	static readonly E6 = 1e-6;
	static readonly E8 = 1e-8;
	static readonly E30 = 1e-30;

	static readonly CACHE_HIT = 0;
	static readonly CACHE_CAPTURE = 1;
	static readonly CACHE_BIN = 2;
	static readonly CACHE_DROP = 3;

	readonly binner: Binner;
	readonly painter: Painter;
	readonly metrics: Metrics;
	/** Path mode: no bin rotation, only strokes cache, and captures hold segments, which feathers neither key nor slide. */
	readonly paths: boolean;
	private readonly stroker = new Stroker();
	private readonly dasher = new Dasher();
	private readonly trimmer = new Trimmer();
	private readonly strokeTransform = new TransformSink();
	private readonly fillBuffer = new FillBuffer();
	private fillCut = false;
	private fillWorld = false;
	private fillBuffered = false;
	private fillSequential = false;
	private fillStart = 0;
	private fillEnd = 0;
	private fillOffset = 0;
	private readonly strokeSpace = new Space();
	private readonly frozenSpace = new Space();
	private readonly rigidSpace = new Space();

	/** World to clip space. */
	readonly combined = new Matrix4();
	projective = false;
	flipped = false;
	shapeGx = 0;
	shapeGy = 0;
	shapeWmin = 0;
	shapeWmax = 0;
	viewportX = 0;
	viewportY = 0;
	viewportWidth = 0;
	viewportHeight = 0;
	readonly inverse: Float32Array = new Float32Array(9);
	readonly corners: Float32Array = new Float32Array(12);
	frameId = -1;
	covering = false;
	coverageColor = false;
	omitFeathers = false;
	omitted = false;
	featherJob = false;
	/** The styles {@link compile} compiles, from start to before end. */
	styleStart = 0;
	styleEnd = INT_MAX;

	readonly caches = new Map<ShapeAttachment, ShapeCaches>();
	cacheUses = 0;
	cacheFrame = 0;
	cachePrevFrame = 0;
	binCache: BinCache | null = null;
	mergedFrame = INT_MIN;
	readonly touched: ShapeCaches[] = [];
	readonly freeCaptures: BinCapture[] = [];
	/** Cache use counts: the current compile's start, and the range of one a budget cut discarded, whose uses don't count as
	 * shared. */
	compileUses = 0;
	abortedFrom = 0;
	abortedTo = 0;
	cacheToleranceCount = 0;
	readonly cacheTolerance: Float32Array = new Float32Array(9);
	readonly visibleBounds: Float32Array = new Float32Array(4);
	private readonly key = new Hash64();
	private readonly temp: Float32Array = new Float32Array(6);
	private readonly hullBounds: Float32Array = new Float32Array(4);
	private readonly styleBounds: Float32Array = new Float32Array(4);
	private shapeHull: NumberArrayLike | null = null;
	private styleHull: NumberArrayLike | null = null;
	anchors: NumberArrayLike = Utils.emptyf;
	private resolvedAnchors: Float32Array = Utils.emptyf;
	private contourHulls: Float32Array = Utils.emptyf;

	private rigidState: Float32Array | null = null;
	private rigidTransforms = 0;
	rigid = false;
	rigidPending = false;
	staticShape = false;
	private readonly rigidS: Float32Array = new Float32Array(4);
	private readonly rigidHull: Float32Array = new Float32Array(4);
	private frameUX = 0;
	private frameUY = 0;
	private frameVX = 0;
	private frameVY = 0;
	private rigidBin: Float32Array = Utils.emptyf;

	private entryPoints: Float32Array = new Float32Array(32);
	private entryBlock: Float32Array = new Float32Array(32);
	entryContours: ArrayLike<number> = Utils.emptyi;
	/** Quadratic contour records by contour count: consumers take the length as the count. */
	private quadContours: (Int32Array | undefined)[] = [];
	entryControlLength = 0;
	private splits: Float32Array = Utils.emptyf;

	constructor (binner: Binner, painter: Painter, metrics: Metrics, paths: boolean) {
		this.binner = binner;
		this.painter = painter;
		this.metrics = metrics;
		this.paths = paths;
		binner.metrics = metrics;
		this.stroker.binner = binner;
		this.dasher.binner = binner;
	}

	/** Tries to bin a feathered style's blur at reduced resolution and draw with it.
	 * @returns False when it didn't, so the style bins at full resolution. */
	bufferFeather (shape: ShapeAttachment, style: Style, styleIndex: number, points: NumberArrayLike, block: NumberArrayLike,
		shapeCaches: ShapeCaches | null, space: Space, bone: Space, world: boolean, stroke: Stroke | null, pad: number,
		feather: Feather, featherStrength: number, r: number, g: number, b: number, a: number): boolean {
		return false;
	}

	/** Called with a texture paint's texture before its style's cache selection. */
	paintTexture (texture: Texture) {
	}

	/** Reserves room for a cache hit's replay.
	 * @param span True when {@link beginStyle} follows.
	 * @returns False to bin instead. */
	reserveHit (cache: BinCacheEntry, recordFloats: number, span: boolean, r: number, g: number, b: number, a: number): boolean {
		return true;
	}

	/** Reserves room for binning a style, returning false to drop it. */
	reserve (): boolean {
		return true;
	}

	/** Called once a style draws, after the last point it may split the output at and before its records. */
	beginStyle (texturePaint: boolean, gradient: boolean, innerFeather: boolean) {
	}

	/** Called at the end of {@link compileCoverage}, while covering. */
	endCoverage () {
	}

	beginFrame (frameId: number) {
		if (this.touched.length > 0) throw new Error("Merge the shared bin cache before the next frame.");
		this.frameId = frameId;
		this.binner.beginFrame();
		this.cachePrevFrame = this.cacheFrame;
		this.cacheFrame = this.cacheUses;
	}

	evict (frameId: number) {
		for (const [shape, shapeCaches] of this.caches) {
			if (frameId - shapeCaches.lastUsed > RenderSettings.EVICT_IDLE_FRAMES && !shapeCaches.touched) {
				if (this.binCache != null) this.freePrivateCaches(shapeCaches);
				this.caches.delete(shape);
			}
		}
	}

	clear () {
		this.caches.clear();
		this.touched.length = 0;
		this.freeCaptures.length = 0;
		this.anchors = Utils.emptyf;
		this.shapeHull = null;
		this.styleHull = null;
		this.entryContours = Utils.emptyi;
	}

	cacheBytes (): number {
		let bytes = 0;
		for (const shapeCaches of this.caches.values())
			bytes += shapeCaches.bytes();
		return bytes;
	}

	/** Sets the view the next compiles cull and bin for. */
	view (combined: Matrix4, viewportX: number, viewportY: number, viewportWidth: number, viewportHeight: number) {
		this.combined.set(combined);
		this.viewport(viewportX, viewportY, viewportWidth, viewportHeight);
		const binner = this.binner;
		const cm = combined.values;
		const projective = this.projective = cm[Matrix4.M30] !== 0 || cm[Matrix4.M31] !== 0;
		this.flipped = MathUtils.planeFlips(cm);
		if (viewportWidth <= 0 || viewportHeight <= 0 || (!projective && cm[Matrix4.M33] <= 0)
			|| !MathUtils.planeInverse(cm, this.inverse)) {
			binner.viewX = binner.viewY = FLOAT_MAX;
			binner.viewWidth = binner.viewHeight = 0;
			binner.pixelsPerUnit = 0;
			binner.padScale = 1;
			return;
		}
		const vw = viewportWidth, vh = viewportHeight;
		const m = this.inverse;
		if (projective) {
			binner.pixelsPerUnit = 1;
			binner.padScale = 1; // Set per shape by shapeScale.
			const w0 = MathUtils.planeW(m, -1, -1), w1 = MathUtils.planeW(m, 1, -1), w2 = MathUtils.planeW(m, 1, 1);
			const w3 = MathUtils.planeW(m, -1, 1);
			if (w0 <= 0 || w1 <= 0 || w2 <= 0 || w3 <= 0) {
				// NaN bounds disable the world pre-cull.
				binner.viewX = binner.viewY = NaN;
				binner.viewWidth = binner.viewHeight = NaN;
				return;
			}
		} else {
			const m33 = cm[Matrix4.M33];
			const a = (cm[Matrix4.M00] / m33) * vw * 0.5, b = (cm[Matrix4.M01] / m33) * vw * 0.5;
			const c = (cm[Matrix4.M10] / m33) * vh * 0.5, d = (cm[Matrix4.M11] / m33) * vh * 0.5;
			const max = Space.maxScale(a, b, c, d);
			binner.pixelsPerUnit = max;
			binner.padScale = ShapeCompiler.padScale(max, Space.minScale(a, b, c, d));
		}
		const corners = this.corners;
		corners[0] = -1;
		corners[1] = -1;
		corners[2] = -1;
		corners[3] = 1;
		corners[4] = 1;
		corners[5] = 1;
		corners[6] = 1;
		corners[7] = -1;
		MathUtils.planeUnproject(m, corners, 8);
		const minX = Math.min(Math.min(corners[0], corners[2]), Math.min(corners[4], corners[6]));
		const maxX = Math.max(Math.max(corners[0], corners[2]), Math.max(corners[4], corners[6]));
		const minY = Math.min(Math.min(corners[1], corners[3]), Math.min(corners[5], corners[7]));
		const maxY = Math.max(Math.max(corners[1], corners[3]), Math.max(corners[5], corners[7]));
		binner.viewX = minX;
		binner.viewY = minY;
		binner.viewWidth = maxX - minX;
		binner.viewHeight = maxY - minY;
	}

	private shapeScale (a: number, b: number, c: number, d: number, worldX: number, worldY: number): boolean {
		// biome-ignore lint/style/noNonNullAssertion: shapeSpace sets the hull first.
		const hull = this.shapeHull!;
		const minX = hull[0], minY = hull[1], maxX = hull[2], maxY = hull[3];
		let cx = (minX + maxX) * 0.5, cy = (minY + maxY) * 0.5;
		const m = this.combined.values;
		const m30 = m[Matrix4.M30], m31 = m[Matrix4.M31], m33 = m[Matrix4.M33];
		const m00 = m[Matrix4.M00], m01 = m[Matrix4.M01], m03 = m[Matrix4.M03];
		const m10 = m[Matrix4.M10], m11 = m[Matrix4.M11], m13 = m[Matrix4.M13];
		const gx = m30 * a + m31 * c, gy = m30 * b + m31 * d;
		const w0 = m30 * worldX + m31 * worldY + m33;
		let w = gx * cx + gy * cy + w0;
		const frontX = gx >= 0 ? maxX : minX, frontY = gy >= 0 ? maxY : minY;
		const wmax = gx * frontX + gy * frontY + w0;
		if (wmax <= 0) return false;
		this.shapeGx = gx;
		this.shapeGy = gy;
		this.shapeWmin = gx * (gx >= 0 ? minX : maxX) + gy * (gy >= 0 ? minY : maxY) + w0;
		this.shapeWmax = wmax;
		const wTarget = wmax * 0.5;
		if (w < wTarget) {
			const t = (wTarget - w) / (wmax - w);
			cx += (frontX - cx) * t;
			cy += (frontY - cy) * t;
		}
		const wx = a * cx + b * cy + worldX, wy = c * cx + d * cy + worldY;
		w = m30 * wx + m31 * wy + m33;
		if (w <= 0) return false;
		const px = m00 * wx + m01 * wy + m03;
		const py = m10 * wx + m11 * wy + m13;
		const iw2 = 1 / (w * w), sx = this.viewportWidth * 0.5, sy = this.viewportHeight * 0.5;
		const ja = sx * (m00 * w - px * m30) * iw2, jb = sx * (m01 * w - px * m31) * iw2;
		const jc = sy * (m10 * w - py * m30) * iw2, jd = sy * (m11 * w - py * m31) * iw2;
		const scale = Space.maxScale(ja, jb, jc, jd);
		if (!(scale > 0) || scale === Infinity) return false;
		this.binner.pixelsPerUnit = scale;
		this.binner.padScale = ShapeCompiler.padScale(scale, Space.minScale(ja, jb, jc, jd));
		return true;
	}

	viewport (x: number, y: number, width: number, height: number) {
		this.viewportX = x;
		this.viewportY = y;
		this.viewportWidth = width;
		this.viewportHeight = height;
	}

	compile (snapshot: RenderSnapshot, entry: number) {
		const entries = snapshot.entries;
		const state = snapshot.geometry;
		const s = entries[entry + ENTRY_STATE], flags = entries[entry + ENTRY_FLAGS];
		const shape = snapshot.objects[entries[entry + ENTRY_OBJECT]] as ShapeAttachment;
		const light = s + VECTOR_STATE_LIGHT;
		let lr = state[light], lg = state[light + 1], lb = state[light + 2], la = state[light + 3], dr = 0, dg = 0, db = 0;
		let dark = false;
		if ((flags & VECTOR_FLAG_DARK) !== 0) {
			const darkColor = s + VECTOR_STATE_DARK;
			dr = state[darkColor];
			dg = state[darkColor + 1];
			db = state[darkColor + 2];
			dark = true;
		}
		const tint = entries[entry + ENTRY_TINT];
		if (tint !== -1) {
			const ta = state[tint + TINT_ALPHA];
			if (ta === 0) return;
			const inv = 1 / ta;
			const mr = state[tint + TINT_MUL] * inv, mg = state[tint + TINT_MUL + 1] * inv, mb = state[tint + TINT_MUL + 2] * inv;
			const ar = state[tint + TINT_ADD] * inv, ag = state[tint + TINT_ADD + 1] * inv, ab = state[tint + TINT_ADD + 2] * inv;
			lr = lr * mr + ar;
			lg = lg * mg + ag;
			lb = lb * mb + ab;
			la *= ta;
			dr = dr * mr + ar;
			dg = dg * mg + ag;
			db = db * mb + ab;
			dark ||= ar !== 0 || ag !== 0 || ab !== 0;
		}
		this.compileShape(snapshot, entry, shape, entries[entry + ENTRY_BLEND], lr, lg, lb, la, dr, dg, db, dark);
	}

	/** Compiles a shape clip source entry: its styles' coverage, white at the source alpha, or in its colors for luminance.
	 * @returns False when content was dropped. */
	compileCoverage (snapshot: RenderSnapshot, entry: number, luminance: boolean): boolean {
		const binner = this.binner;
		const dropped = binner.droppedContent;
		this.covering = true;
		if (luminance) {
			this.coverageColor = true;
			this.compile(snapshot, entry);
			this.coverageColor = false;
		} else {
			binner.noDark();
			const entries = snapshot.entries;
			const shape = snapshot.objects[entries[entry + ENTRY_OBJECT]] as ShapeAttachment;
			const alpha = snapshot.geometry[entries[entry + ENTRY_STATE] + VECTOR_STATE_LIGHT + 3];
			this.compileShape(snapshot, entry, shape, BlendMode.Normal, 1, 1, 1, alpha, 0, 0, 0, false);
		}
		this.endCoverage();
		this.covering = false;
		return binner.droppedContent === dropped;
	}

	private shapeSpace (shape: ShapeAttachment, points: NumberArrayLike, offset: number, cacheable: boolean, state: Float32Array,
		transform: number): Space | null {
		const contours = shape.getContours();
		if (shape.styles.length === 0 || contours.length === 0) return null;
		if (cacheable)
			this.shapeHull = shape.getControlBounds();
		else if (this.rigidState != null)
			this.rigidHulls(shape, points, offset, state, transform);
		else {
			this.shapeHull = this.hullBounds;
			if (shape.styleContours) {
				const count = contours.length;
				const hulls = this.contourHulls = Utils.size(this.contourHulls, count << 2);
				ShapeAttachment.computeContourBounds(points, offset, contours, shape.controlLength, null, hulls);
				ShapeAttachment.contourUnion(hulls, null, count, this.hullBounds, 0);
			} else
				MathUtils.aabb(points, offset, shape.controlLength, this.hullBounds);
		}
		const a = state[transform], b = state[transform + 1], c = state[transform + 2], d = state[transform + 3];
		const worldX = state[transform + 4], worldY = state[transform + 5];
		if (this.projective && !this.shapeScale(a, b, c, d, worldX, worldY)) return null;
		const space = this.frozenSpace.set(a, b, c, d, worldX, worldY, this.binner.pixelsPerUnit, this.binner.padScale);
		return space.degenerate ? null : space;
	}

	private compileShape (snapshot: RenderSnapshot, entry: number, shape: ShapeAttachment, blendMode: number, r: number, g: number,
		b: number, a: number, darkR: number, darkG: number, darkB: number, dark: boolean) {
		const entries = snapshot.entries;
		const state = snapshot.geometry;
		const s = entries[entry + ENTRY_STATE], flags = entries[entry + ENTRY_FLAGS];
		let points = this.points(snapshot, entry, shape);
		const cacheable = (flags & VECTOR_FLAG_STATIC) !== 0, split = (flags & VECTOR_FLAG_SPLIT) !== 0;
		this.staticShape = cacheable;
		this.rigidState = (flags & VECTOR_FLAG_RIGID) !== 0 ? state : null;
		this.rigidTransforms = s + VECTOR_STATE_RIGID;
		const contoursOffset = split ? entries[entry + ENTRY_OFFSET] : 0;
		const space = this.shapeSpace(shape, split ? state : points, contoursOffset, cacheable, state, s + VECTOR_STATE_TRANSFORM);
		if (space == null) return;
		if (split)
			points = this.split(shape, state, contoursOffset, points, entries[entry + ENTRY_COUNT], space);
		else {
			this.entryContours = shape.getContours();
			this.entryControlLength = shape.controlLength;
		}
		this.anchors = (flags & VECTOR_FLAG_ANCHORS) !== 0
			? this.resolveAnchors(shape, points, state, entries[entry + ENTRY_OFFSET])
			: points;
		const block = this.block(snapshot, entry, shape);
		const caches = !this.paths || shape.strokes;
		const shapeCaches = cacheable && caches ? this.shapeCaches(shape) : null;
		const rigidCaches = this.rigidState != null && caches ? this.shapeCaches(shape) : null;

		const binner = this.binner;
		const blends = ShapeCompiler.styleBlends(entries, entry, shape), additive = flags >>> VECTOR_ADDITIVE_SHIFT & 0xff;
		binner.blendMode = blendMode;
		binner.additive = additive;
		const styles = shape.styles;
		for (let i = 0, n = Math.min(styles.length, this.styleEnd), transform = this.rigidTransforms; i < n; i++) {
			const style = styles[i];
			let boneTransform = -1;
			if (this.rigidState != null && style.getBone() >= 0) {
				boneTransform = transform;
				transform += 6;
			}
			if (i < this.styleStart) continue;
			if (blends !== -1) {
				binner.blendMode = state[blends + i];
				binner.additive = style.getBlend() == null ? additive : 255;
			}
			const bi = style.blockIndex;
			if (block[bi + Style.VISIBLE] === 0) continue;
			const sr = block[bi + Style.R], sg = block[bi + Style.G], sb = block[bi + Style.B], sa = block[bi + Style.A];
			let fr: number, fg: number, fb: number, fa: number;
			if (this.covering && !this.coverageColor) {
				fr = fg = fb = 1;
				fa = a * sa;
			} else if (dark) { // Dark tints the paint: style can't fold into light.
				fr = r;
				fg = g;
				fb = b;
				fa = a;
				binner.dark(darkR, darkG, darkB, sr, sg, sb, sa);
			} else {
				fr = r * sr;
				fg = g * sg;
				fb = b * sb;
				fa = a * sa;
				binner.noDark();
			}
			const cached = !this.paths || style instanceof Stroke;
			if (boneTransform !== -1)
				this.compileRigid(shape, style, i, boneTransform, points, block, cached ? rigidCaches : null, space, fr, fg, fb, fa);
			else
				this.compileStyle(shape, style, i, points, block, cached ? shapeCaches : null, space, fr, fg, fb, fa);
		}
	}

	compileStyle (shape: ShapeAttachment, style: Style, styleIndex: number, points: NumberArrayLike, block: NumberArrayLike,
		shapeCaches: ShapeCaches | null, space: Space, r: number, g: number, b: number, a: number) {
		if (a <= 0) return;
		const list = style.getContours();
		if (list != null && list.length === 0) return;
		const binner = this.binner, painter = this.painter;
		binner.rotated = style.rotated && !this.paths;
		const stroke = style instanceof Stroke ? style : null;
		let feather = style.feather;
		let featherStrength = feather == null ? 0 : block[style.blockFeather];
		let gradient: Paint | null = null, texture: Paint | null = null;
		if (!this.featherJob) {
			gradient = ShapeCompiler.gradient(style);
			texture = style.texture;
		}
		let region: TextureRegion | null = null;

		let bone = space;
		let width = 0, miterLimit = 4, left = 0, right = 0;
		let trimStart = 0, trimEnd = 1, trimOffset = 0;
		let hasTrim = false;
		const trim = style.trim;
		if (trim != null) {
			trimStart = block[style.blockTrim + Style.TRIM_START];
			trimEnd = block[style.blockTrim + Style.TRIM_END];
			trimOffset = block[style.blockTrim + Style.TRIM_OFFSET];
			hasTrim = Math.min(trimEnd, 1) - Math.max(trimStart, 0) < 1;
			if (hasTrim && trimEnd <= trimStart) return;
		}
		const world = !style.local && !this.rigid && (stroke != null || feather != null);
		if (world) {
			this.updateStrokeSpace(space);
			bone = this.strokeSpace;
			if (bone.degenerate) return;
		}
		if (stroke != null) {
			width = block[style.blockIndex + Stroke.WIDTH];
			if (width <= 0) return;
			miterLimit = block[style.blockIndex + Stroke.MITER_LIMIT];
			if (miterLimit < 1) miterLimit = 1;
			const align = stroke.align;
			const overlap = align !== Align.Center && !hasTrim && stroke.dash == null && shape.closed(list) //
				? Math.min(width, ALIGN_OVERLAP * bone.pixelSize)
				: 0;
			left = align === Align.Outside ? overlap : align === Align.Inside ? width : width / 2;
			right = align === Align.Outside ? width : align === Align.Inside ? overlap : width - left;
			const zeroWidth = ShapeCompiler.E4 * bone.pixelSize;
			if (left < zeroWidth && right < zeroWidth) return;
		} else {
			this.fillBuffered = false;
			this.fillWorld = world;
			this.fillCut = hasTrim || (trim != null && trimOffset % 1 !== 0 && !shape.closed(list));
			if (this.fillCut) {
				this.fillStart = trimStart;
				this.fillEnd = trimEnd;
				this.fillOffset = trimOffset;
				// biome-ignore lint/style/noNonNullAssertion: a cut needs the trim.
				this.fillSequential = trim!.sequential;
			}
		}

		if (feather != null) {
			const p = feather.anchor;
			const anchors = this.anchors;
			const offset = anchors[p + 2] !== anchors[p] || anchors[p + 3] !== anchors[p + 1];
			if (featherStrength <= 0) {
				featherStrength = 0;
				if (!offset) {
					if (feather.inner) return;
					feather = null;
				}
			} else if (feather.inner && !offset && featherStrength < FEATHER_CULL * bone.pixelSize) //
				return;
			if (feather != null && this.omitFeathers) {
				this.omitted = true;
				if (RenderSettings.RENDER_METRICS) this.metrics.unsupportedShapes++;
				return;
			}
		}
		this.styleHull = this.rigid ? this.rigidHull : list == null ? this.shapeHull : this.listBounds(shape, style, list, this.staticShape);

		const pad = stroke == null ? 0 : Stroke.reach(width, stroke.join, miterLimit);
		let inner = false;
		if (feather != null) {
			if (this.bufferFeather(shape, style, styleIndex, points, block, shapeCaches, space, bone, world, stroke, pad, feather,
				featherStrength, r, g, b, a)) {
				return;
			}
			inner = feather.inner && !this.featherJob;
		}
		if (!this.visible(world, bone, pad, inner ? null : feather, featherStrength)) return;

		if (texture != null) {
			region = ShapeCompiler.region(style, texture, block);
			// biome-ignore lint/style/noNonNullAssertion: the loader fills every region.
			this.paintTexture(region!.texture);
		}
		const anchors = this.anchors;
		const featherPoints = feather != null && world ? this.mapAnchors(anchors, feather.anchor, 4) : null;
		let cache: BinCacheEntry | null = null;
		let binOffX = 0, binOffY = 0, reach = -1;
		if (shapeCaches != null) {
			const key = this.styleKey(shape, style, stroke, block, feather, featherStrength, width, miterLimit);
			let extras = 0;
			if (world)
				extras = this.worldExtras();
			else if (this.rigid) //
				extras = this.rigidExtras();
			if (feather != null) {
				let ox: number, oy: number;
				if (featherPoints != null) {
					ox = featherPoints[2] - featherPoints[0];
					oy = featherPoints[3] - featherPoints[1];
				} else {
					const p = feather.anchor;
					ox = anchors[p + 2] - anchors[p];
					oy = anchors[p + 3] - anchors[p + 1];
				}
				if (binner.rotated) {
					binOffX = oy;
					binOffY = -ox;
				} else {
					binOffX = ox;
					binOffY = oy;
				}
				if (inner && !this.paths) reach = featherStrength + Math.sqrt(ox * ox + oy * oy);
			}
			cache = this.select(this.featherJob ? shapeCaches.feather(styleIndex) : shapeCaches.style(styleIndex),
				this.sharedCaptures(shapeCaches, this.featherJob, styleIndex), key, bone, extras, reach);
		}
		const recordFloats = SlabPainter.recordFloats(gradient) + SlabPainter.recordFloats(texture) + (feather == null ? 0 : 4);
		const cached = this.prepareCache(shapeCaches != null, cache, recordFloats, true, r, g, b, a);
		if (cached === ShapeCompiler.CACHE_DROP) {
			binner.droppedContent++;
			return;
		}
		this.beginStyle(texture != null, gradient != null, inner);

		let featherRecord = -1, paintRecord = -1;
		let slideX = 0, slideY = 0;
		if (feather != null) {
			if (cached === ShapeCompiler.CACHE_HIT && !inner && !this.paths) {
				// biome-ignore lint/style/noNonNullAssertion: a hit has an entry.
				const capture = cache!.capture;
				slideX = binOffX - capture.featherX;
				slideY = binOffY - capture.featherY;
				featherRecord = painter.feather(featherStrength, capture.featherX, capture.featherY);
			} else {
				if (featherPoints != null)
					featherRecord = painter.featherAnchored(featherPoints, 0, featherStrength, inner);
				else
					featherRecord = painter.featherAnchored(anchors, feather.anchor, featherStrength, inner);
				if (cached === ShapeCompiler.CACHE_CAPTURE) {
					// biome-ignore lint/style/noNonNullAssertion: a capture has an entry.
					const capture = cache!.capture;
					capture.featherX = binOffX;
					capture.featherY = binOffY;
				}
			}
		}
		paintRecord = this.paints(style, gradient, texture, region, world, block);

		if (cached === ShapeCompiler.CACHE_HIT) {
			// biome-ignore lint/style/noNonNullAssertion: a hit has an entry.
			binner.emitCached(cache!, bone, r, g, b, a, paintRecord, featherRecord, slideX, slideY);
			return;
		}
		if (this.rigidPending) this.fillRigid(shape, list, points);
		if (cached === ShapeCompiler.CACHE_CAPTURE) {
			// biome-ignore lint/style/noNonNullAssertion: a capture has an entry.
			const entry = cache!;
			binner.beginCapture(entry, this.cacheTolerance, this.cacheToleranceCount, this.captureCapacity(entry, reach));
		}

		binner.begin(bone, r, g, b, a, paintRecord, featherRecord);
		if (stroke == null) {
			this.fill(shape, list, points);
			return;
		}
		const stroker = this.stroker;
		stroker.begin(left, right, stroke.join, stroke.cap, miterLimit, bone.pixelSize);
		const taper = stroke.taper;
		let tapered = false;
		if (taper != null) {
			const t = stroke.blockTaper;
			tapered = stroker.taper(width, block[t + Stroke.TAPER_START_LENGTH], block[t + Stroke.TAPER_START_WIDTH],
				block[t + Stroke.TAPER_START_EASE], block[t + Stroke.TAPER_END_LENGTH], block[t + Stroke.TAPER_END_WIDTH],
				block[t + Stroke.TAPER_END_EASE], taper.relative, stroke.align !== Align.Outside, stroke.align !== Align.Inside);
		}
		let head: Sink = stroker;
		const dash = stroke.dash;
		if (dash != null) {
			const dasher = this.dasher;
			dasher.begin(block, stroke.blockDash + Stroke.DASH_PATTERN, dash.pattern.length,
				block[stroke.blockDash + Stroke.DASH_PHASE], dash.fit, tapered, bone.pixelSize);
			dasher.output = head;
			head = dasher;
		}
		// A full window still cuts contours at its start, where a taper narrows.
		if (hasTrim || (tapered && trimOffset % 1 !== 0)) {
			const trimmer = this.trimmer;
			// biome-ignore lint/style/noNonNullAssertion: a trim or a fractional offset needs the trim.
			trimmer.begin(trimStart, trimEnd, trimOffset, trim!.sequential, dash != null);
			trimmer.output = head;
			head = trimmer;
		}
		if (world) {
			this.strokeTransform.output = head;
			head = this.strokeTransform;
		}
		this.stream(list, points, head);
	}

	/** @param inversePad Not negative to bin the inverse, padded by this. */
	fill (shape: ShapeAttachment, list: number[] | null, points: NumberArrayLike) {
		let contours = this.entryContours;
		let count = contours.length, length = this.entryControlLength;
		if (this.fillCut || this.fillWorld) {
			const buffer = this.fillBuffer;
			if (!this.fillBuffered) {
				this.fillBuffered = true;
				buffer.size = 0;
				buffer.count = 0;
				let head: Sink = buffer;
				if (this.fillCut) {
					const trimmer = this.trimmer;
					trimmer.begin(this.fillStart, this.fillEnd, this.fillOffset, this.fillSequential, false);
					trimmer.output = head;
					head = trimmer;
				}
				if (this.fillWorld) {
					this.strokeTransform.output = head;
					head = this.strokeTransform;
				}
				this.stream(list, points, head);
			}
			points = buffer.points;
			contours = buffer.contours;
			count = buffer.count;
			length = buffer.size;
			list = null;
		}
		this.binner.fill(points, contours, count, list, length);
	}

	private points (snapshot: RenderSnapshot, entry: number, shape: ShapeAttachment): NumberArrayLike {
		const entries = snapshot.entries;
		const offset = entries[entry + ENTRY_OFFSET];
		const flags = entries[entry + ENTRY_FLAGS];
		if (offset === -1 || (flags & VECTOR_FLAG_ANCHORS) !== 0) return shape.vertices;
		const count = entries[entry + ENTRY_COUNT];
		const points = this.entryPoints = Utils.size(this.entryPoints, count), geometry = snapshot.geometry;
		if ((flags & VECTOR_FLAG_SPLIT) !== 0) {
			const controlLength = shape.controlLength;
			points.set(geometry.subarray(offset + controlLength, offset + count), controlLength);
			return points;
		}
		const rigid = (flags & VECTOR_FLAG_RIGID) !== 0 ? shape.rigidContours : null;
		if (rigid == null) {
			points.set(geometry.subarray(offset, offset + count));
			return points;
		}
		const contours = shape.getContours();
		const n = contours.length;
		let from = 0;
		for (let i = 0, rn = rigid.length; i < rn; i++) {
			const c = rigid[i], start = contours[c] >> 1;
			points.set(geometry.subarray(offset + from, offset + start), from);
			from = c + 1 < n ? contours[c + 1] >> 1 : shape.controlLength;
		}
		points.set(geometry.subarray(offset + from, offset + count), from);
		return points;
	}

	/** Converts the contours to quadratics, leaving rigid contours empty. */
	private split (shape: ShapeAttachment, source: Float32Array, offset: number, points: NumberArrayLike, count: number,
		space: Space): Float32Array {
		const contours = shape.getContours(), split = shape.splitContours as number[];
		const skip: ArrayLike<number> = (this.rigidState != null ? shape.rigidContours : null) ?? Utils.emptyi;
		const tolerance = RenderSettings.VECTOR_CUBIC_TOLERANCE * space.pixelSize;
		const splits = this.splits = Utils.size(this.splits, (shape.controlLength / 3) | 0);
		const length = Cubic.measure(source, offset, contours, shape.controlLength, split, skip, tolerance, splits);
		let output: Float32Array;
		if (points instanceof Float32Array)
			output = Utils.grow(points, count, length);
		else { // The attachment's vertices: a copy, never written.
			output = new Float32Array(Math.max(count + length, Math.max(8, points.length + (points.length >> 1))));
			output.set(points);
		}
		this.entryPoints = output;
		const n = contours.length;
		let quadContours = this.quadContours[n];
		if (quadContours == null) this.quadContours[n] = quadContours = new Int32Array(n);
		Cubic.convert(source, offset, contours, shape.controlLength, split, skip, splits, output, count, quadContours);
		this.entryContours = quadContours;
		this.entryControlLength = count + length;
		return output;
	}

	private resolveAnchors (shape: ShapeAttachment, points: NumberArrayLike, resolved: Float32Array, resolvedOffset: number)
		: Float32Array {
		const count = shape.worldVerticesLength, split = shape.unweightedVertexCount, controlLength = shape.controlLength;
		let anchors = this.resolvedAnchors;
		if (anchors.length < count) this.resolvedAnchors = anchors = new Float32Array(count);
		anchors.set(points instanceof Float32Array ? points.subarray(controlLength, split) : Array.prototype.slice.call(points,
			controlLength, split), controlLength);
		anchors.set(resolved.subarray(resolvedOffset, resolvedOffset + count - split), split);
		return anchors;
	}

	private block (snapshot: RenderSnapshot, entry: number, shape: ShapeAttachment): NumberArrayLike {
		const entries = snapshot.entries;
		const offset = entries[entry + ENTRY_BLOCK];
		if (offset === -1) return shape.getSetupBlock();
		const count = entries[entry + ENTRY_BLOCK_LENGTH];
		const block = this.entryBlock = Utils.size(this.entryBlock, count);
		block.set(snapshot.geometry.subarray(offset, offset + count));
		return block;
	}

	paints (style: Style, gradient: Paint | null, texture: Paint | null, region: TextureRegion | null, world: boolean,
		block: NumberArrayLike): number {
		let paintRecord = -1;
		if (gradient != null) paintRecord = this.paint(gradient, null, world, block, style.blockGradient);
		if (texture != null) {
			const textureRecord = this.paint(texture, region, world, block, style.blockTexture);
			paintRecord = paintRecord === -1 ? textureRecord : this.painter.chain(paintRecord, textureRecord);
		}
		return paintRecord;
	}

	private paint (paint: Paint, region: TextureRegion | null, world: boolean, block: NumberArrayLike, blockPaint: number): number {
		if (world) {
			return this.painter.paint(paint, region, this.mapAnchors(this.anchors, paint.anchor, Painter.anchorLength(paint.type)), 0,
				block, blockPaint);
		}
		return this.painter.paint(paint, region, this.anchors, paint.anchor, block, blockPaint);
	}

	mapAnchors (points: NumberArrayLike, anchor: number, length: number): Float32Array {
		const t = this.strokeTransform;
		const a = t.a, b = t.b, c = t.c, d = t.d, tx = t.tx, ty = t.ty;
		const temp = this.temp;
		for (let i = 0, p = anchor; i < length; i += 2, p += 2) {
			const x = points[p], y = points[p + 1];
			temp[i] = a * x + b * y + tx;
			temp[i + 1] = c * x + d * y + ty;
		}
		return temp;
	}

	private stream (list: number[] | null, points: NumberArrayLike, head: Sink) {
		const contours = this.entryContours;
		const contourCount = contours.length, controlLength = this.entryControlLength;
		for (let ci = 0, cn = list == null ? contourCount : list.length; ci < cn; ci++) {
			const c = list == null ? ci : list[ci];
			const entry = contours[c], end = (c + 1 < contourCount ? contours[c + 1] >> 1 : controlLength) - 2;
			let p = entry >> 1;
			if (p === end) continue;
			head.moveTo(points[p], points[p + 1]);
			for (; p < end; p += 4)
				head.curveTo(points[p + 2], points[p + 3], points[p + 4], points[p + 5]);
			if ((entry & 1) !== 0) head.close();
		}
		head.end();
	}

	/** Never reads rigid contours' unskinned points. With rigid contours, only the projective scale reads the shape hull. */
	private rigidHulls (shape: ShapeAttachment, points: NumberArrayLike, offset: number, state: Float32Array, transform: number) {
		const contours = shape.getContours(), rigid = shape.rigidContours;
		const count = contours.length, rigidCount = rigid == null ? 0 : rigid.length;
		const hulls = this.contourHulls = Utils.size(this.contourHulls, count << 2), hull = this.hullBounds;
		for (let c = 0, r = 0; c < count; c++) {
			// biome-ignore lint/style/noNonNullAssertion: rigidCount is 0 without rigid contours.
			if (r < rigidCount && rigid![r] === c) {
				r++;
				const h = c << 2;
				hulls[h] = hulls[h + 1] = FLOAT_MAX;
				hulls[h + 2] = hulls[h + 3] = -FLOAT_MAX;
			} else
				ShapeAttachment.contourBounds(points, offset, contours, shape.controlLength, c, hulls);
		}
		this.shapeHull = hull;
		if (rigidCount > 0 && !this.projective) return;
		ShapeAttachment.contourUnion(hulls, null, count, hull, 0);
		if (rigidCount === 0) return;
		const sa = state[transform], sb = state[transform + 1], sc = state[transform + 2], sd = state[transform + 3];
		const id = 1 / (sa * sd - sb * sc), sx = state[transform + 4], sy = state[transform + 5];
		let minX = hull[0], minY = hull[1], maxX = hull[2], maxY = hull[3];
		// biome-ignore lint/style/noNonNullAssertion: set for rigid shapes.
		const transforms = this.rigidState!;
		const styles = shape.styles;
		for (let i = 0, n = styles.length, o = this.rigidTransforms; i < n; i++) {
			const style = styles[i];
			if (style.getBone() < 0) continue;
			const ba = transforms[o], bb = transforms[o + 1], bc = transforms[o + 2], bd = transforms[o + 3];
			const la = (sd * ba - sb * bc) * id, lb = (sd * bb - sb * bd) * id, lc = (sa * bc - sc * ba) * id;
			const ld = (sa * bd - sc * bb) * id, dx = transforms[o + 4] - sx, dy = transforms[o + 5] - sy;
			const tx = (sd * dx - sb * dy) * id, ty = (sa * dy - sc * dx) * id;
			o += 6;
			const bounds = shape.getStyleBounds(style);
			const x0 = bounds[0], y0 = bounds[1], x1 = bounds[2], y1 = bounds[3];
			if (!(x0 <= x1)) continue;
			const ax = la * x0, bx = la * x1, ay = lb * y0, by = lb * y1, cx = lc * x0, dx1 = lc * x1, cy = ld * y0, dy1 = ld * y1;
			minX = Math.min(minX, Math.min(ax, bx) + Math.min(ay, by) + tx);
			maxX = Math.max(maxX, Math.max(ax, bx) + Math.max(ay, by) + tx);
			minY = Math.min(minY, Math.min(cx, dx1) + Math.min(cy, dy1) + ty);
			maxY = Math.max(maxY, Math.max(cx, dx1) + Math.max(cy, dy1) + ty);
		}
		hull[0] = minX;
		hull[1] = minY;
		hull[2] = maxX;
		hull[3] = maxY;
	}

	/** Bins the stretch `S = Q^T * M` of the bone-local controls and replays under orthonormal Q. */
	private compileRigid (shape: ShapeAttachment, style: Style, styleIndex: number, transform: number, points: NumberArrayLike,
		block: NumberArrayLike, shapeCaches: ShapeCaches | null, space: Space, r: number, g: number, b: number, a: number) {
		if (a <= 0) return;
		const list = style.getContours();
		if (list != null && list.length === 0) return;
		// biome-ignore lint/style/noNonNullAssertion: set for rigid shapes.
		const state = this.rigidState!;
		const o = transform;
		const ba = state[o], bb = state[o + 1], bc = state[o + 2], bd = state[o + 3], bx = state[o + 4], by = state[o + 5];
		const sa = space.a, sb = space.b, sc = space.c, sd = space.d, slotDet = sa * sd - sb * sc, id = 1 / slotDet;
		const dx = bx - space.worldX, dy = by - space.worldY;
		const tx = (sd * dx - sb * dy) * id, ty = (sa * dy - sc * dx) * id;
		let ma: number, mb: number, mc: number, md: number, qa: number, qb: number, qc: number, qd: number;
		let na: number, nb: number, nc: number, nd: number;
		if (!style.local && (style instanceof Stroke || style.feather != null)) {
			ma = ba;
			mb = bb;
			mc = bc;
			md = bd;
			this.axes(ma, mb, mc, md, slotDet < 0 ? -1 : 1);
			const ux = this.frameUX, uy = this.frameUY, vx = this.frameVX, vy = this.frameVY;
			qa = ux;
			qb = vx;
			qc = uy;
			qd = vy;
			na = ux * sa + uy * sc;
			nb = ux * sb + uy * sd;
			nc = vx * sa + vy * sc;
			nd = vx * sb + vy * sd;
		} else { // Q is a rotation, not a reflection: bin space keeps slot winding.
			ma = (sd * ba - sb * bc) * id;
			mb = (sd * bb - sb * bd) * id;
			mc = (sa * bc - sc * ba) * id;
			md = (sa * bd - sc * bb) * id;
			this.axes(ma, mb, mc, md, 1);
			const ux = this.frameUX, uy = this.frameUY, vx = this.frameVX, vy = this.frameVY;
			qa = sa * ux + sb * uy;
			qb = sa * vx + sb * vy;
			qc = sc * ux + sd * uy;
			qd = sc * vx + sd * vy;
			na = ux;
			nb = uy;
			nc = vx;
			nd = vy;
		}
		const bin = this.rigidSpace.set(qa, qb, qc, qd, bx, by, this.binner.pixelsPerUnit, this.binner.padScale);
		if (bin.degenerate) return;
		const ux = this.frameUX, uy = this.frameUY, vx = this.frameVX, vy = this.frameVY;
		const s0 = ux * ma + uy * mc, s1 = ux * mb + uy * md, s2 = vx * ma + vy * mc, s3 = vx * mb + vy * md;
		const s = this.rigidS, bounds = shape.getStyleBounds(style), hull = this.rigidHull;
		s[0] = s0;
		s[1] = s1;
		s[2] = s2;
		s[3] = s3;
		const minX = bounds[0], minY = bounds[1], maxX = bounds[2], maxY = bounds[3];
		const ax = s0 * minX, bx1 = s0 * maxX, ay = s1 * minY, by1 = s1 * maxY;
		const cx = s2 * minX, dx1 = s2 * maxX, cy = s3 * minY, dy1 = s3 * maxY;
		hull[0] = Math.min(ax, bx1) + Math.min(ay, by1);
		hull[1] = Math.min(cx, dx1) + Math.min(cy, dy1);
		hull[2] = Math.max(ax, bx1) + Math.max(ay, by1);
		hull[3] = Math.max(cx, dx1) + Math.max(cy, dy1);
		const binPoints = this.rigidBin = Utils.size(this.rigidBin, shape.worldVerticesLength), anchors = this.anchors;
		const feather = style.feather;
		for (let i = 0; i < 3; i++) {
			let p: number, end: number;
			if (i === 0) {
				if (feather == null) continue;
				p = feather.anchor;
				end = p + 4;
			} else {
				const paint = i === 1 ? style.gradient : style.texture;
				if (paint == null) continue;
				p = paint.anchor;
				end = p + Painter.anchorLength(paint.type);
			}
			for (; p < end; p += 2) {
				const x = anchors[p] - tx, y = anchors[p + 1] - ty;
				binPoints[p] = na * x + nb * y;
				binPoints[p + 1] = nc * x + nd * y;
			}
		}
		this.rigid = this.rigidPending = true;
		const contours = this.entryContours;
		const controlLength = this.entryControlLength;
		this.entryContours = shape.getContours();
		this.entryControlLength = shape.controlLength;
		this.anchors = binPoints;
		this.compileStyle(shape, style, styleIndex, binPoints, block, shapeCaches, bin, r, g, b, a);
		this.entryContours = contours;
		this.entryControlLength = controlLength;
		this.anchors = anchors;
		this.rigid = this.rigidPending = false;
	}

	fillRigid (shape: ShapeAttachment, list: number[] | null, points: NumberArrayLike) {
		this.rigidPending = false;
		const vertices = shape.vertices, s = this.rigidS;
		const a = s[0], b = s[1], c = s[2], d = s[3];
		const contours = shape.getContours(), offsets = shape.getWeightedOffsets();
		const contourCount = contours.length, controlLength = shape.controlLength;
		for (let ci = 0, cn = list == null ? contourCount : list.length; ci < cn; ci++) {
			const contour = list == null ? ci : list[ci];
			for (let i = contours[contour] >> 1, v = offsets[(contour << 1) + 1],
				n = contour + 1 < contourCount ? contours[contour + 1] >> 1 : controlLength; i < n; i += 2, v += 3) {
				const x = vertices[v], y = vertices[v + 1];
				points[i] = a * x + b * y;
				points[i + 1] = c * x + d * y;
			}
		}
	}

	worldExtras (): number {
		const t = this.strokeTransform;
		return this.stretchExtras(t.a, t.b, t.c, t.d);
	}

	rigidExtras (): number {
		const s = this.rigidS;
		return this.stretchExtras(s[0], s[1], s[2], s[3]);
	}

	private stretchExtras (a: number, b: number, c: number, d: number): number {
		const tolerance = this.cacheTolerance;
		const noise = 1e-5 * (Math.abs(a) + Math.abs(d));
		tolerance[0] = a;
		tolerance[1] = Math.abs(b) < noise ? 0 : b;
		tolerance[2] = Math.abs(c) < noise ? 0 : c;
		tolerance[3] = d;
		return 4;
	}

	private listBounds (shape: ShapeAttachment, style: Style, list: number[], cacheable: boolean): NumberArrayLike {
		if (cacheable) return shape.getStyleBounds(style);
		ShapeAttachment.contourUnion(this.contourHulls, list, list.length, this.styleBounds, 0);
		return this.styleBounds;
	}

	visible (world: boolean, bone: Space, pad: number, outer: Feather | null, featherStrength: number): boolean {
		// biome-ignore lint/style/noNonNullAssertion: compileStyle sets the hull first.
		const hull = this.styleHull!;
		let minX = hull[0], minY = hull[1], maxX = hull[2], maxY = hull[3];
		if (minX > maxX) return false;
		const t = this.strokeTransform;
		if (world) {
			const ax = t.a * minX, bx = t.a * maxX, ay = t.b * minY, by = t.b * maxY;
			const cx = t.c * minX, dx = t.c * maxX, cy = t.d * minY, dy = t.d * maxY;
			minX = Math.min(ax, bx) + Math.min(ay, by) + t.tx;
			maxX = Math.max(ax, bx) + Math.max(ay, by) + t.tx;
			minY = Math.min(cx, dx) + Math.min(cy, dy) + t.ty;
			maxY = Math.max(cx, dx) + Math.max(cy, dy) + t.ty;
		}
		if (outer != null) {
			const p = outer.anchor;
			const anchors = this.anchors;
			let offX = anchors[p + 2] - anchors[p], offY = anchors[p + 3] - anchors[p + 1];
			if (world) {
				const x = t.a * offX + t.b * offY;
				offY = t.c * offX + t.d * offY;
				offX = x;
			}
			minX += offX - featherStrength;
			maxX += offX + featherStrength;
			minY += offY - featherStrength;
			maxY += offY + featherStrength;
		}
		const reach = this.visibleBounds;
		reach[0] = minX -= pad;
		reach[1] = minY -= pad;
		reach[2] = maxX += pad;
		reach[3] = maxY += pad;
		const padX = bone.aaPadX, padY = bone.aaPadY;
		return !this.binner.culled(bone.a, bone.b, bone.c, bone.d, bone.worldX, bone.worldY, minX - padX, minY - padY, maxX + padX,
			maxY + padY);
	}

	updateStrokeSpace (bone: Space) {
		const det = bone.a * bone.d - bone.b * bone.c;
		this.axes(bone.a, bone.b, bone.c, bone.d, det < 0 ? -1 : 1);
		const ux = this.frameUX, uy = this.frameUY, vx = this.frameVX, vy = this.frameVY;
		this.strokeTransform.set( //
			ux * bone.a + uy * bone.c, //
			ux * bone.b + uy * bone.d, //
			vx * bone.a + vy * bone.c, //
			vx * bone.b + vy * bone.d, 0, 0);
		this.strokeSpace.set(ux, vx, uy, vy, bone.worldX, bone.worldY, this.binner.pixelsPerUnit, this.binner.padScale);
	}

	private axes (a: number, b: number, c: number, d: number, sign: number) {
		let len = Math.sqrt(a * a + c * c);
		if (len > ShapeCompiler.E6) {
			const ux = a / len, uy = c / len;
			this.frameUX = ux;
			this.frameUY = uy;
			this.frameVX = -sign * uy;
			this.frameVY = sign * ux;
		} else {
			len = Math.sqrt(b * b + d * d);
			if (len > ShapeCompiler.E6) {
				const vx = b / len, vy = d / len;
				this.frameVX = vx;
				this.frameVY = vy;
				this.frameUX = sign * vy;
				this.frameUY = -sign * vx;
			} else {
				this.frameUX = 1;
				this.frameUY = 0;
				this.frameVX = 0;
				this.frameVY = sign;
			}
		}
	}

	/** The feather offset isn't keyed: outer replays slide, inner replays gate on capacity. Returns a hash reused by the next
	 * call. */
	styleKey (shape: ShapeAttachment, style: Style, stroke: Stroke | null, block: NumberArrayLike, feather: Feather | null,
		featherStrength: number, width: number, miterLimit: number): Hash64 {
		const key = this.key.setInt(shape.getVersion()).hashInt(stroke == null ? 1 : 2);
		if (style.getContours() != null) key.hashLong(style.contoursHash);
		if (style.getBone() >= 0) key.hashInt(style.getBone());
		const trim = style.trim;
		if (trim != null) {
			key.hash(block[style.blockTrim]);
			key.hash(block[style.blockTrim + 1]);
			key.hash(block[style.blockTrim + 2]);
			key.hashInt(trim.sequential ? 1 : 0);
		}
		if (feather != null) {
			if (feather.inner && !this.featherJob)
				key.hashInt(1);
			else if (!this.paths) // Path captures don't depend on outer feathers.
				key.hash(featherStrength);
		}
		if (stroke != null) {
			key.hash(width);
			key.hash(miterLimit);
			key.hashInt(stroke.join * 64 + stroke.cap * 8 + stroke.align);
			const dash = stroke.dash;
			if (dash != null) {
				for (let i = 0, n = dash.pattern.length + 1; i < n; i++)
					key.hash(block[stroke.blockDash + i]);
				key.hashInt(dash.fit ? 1 : 0);
			}
			const taper = stroke.taper;
			if (taper != null) {
				for (let i = stroke.blockTaper, n = i + Stroke.TAPER_END_EASE + 1; i < n; i++)
					key.hash(block[i]);
				key.hashInt(taper.relative ? 1 : 0);
			}
		}
		return key;
	}

	/** Returns a matching entry, an entry to capture, or null to bin uncached.
	 * @param sharedCaptures The shared bin cache's captures for the style, read only.
	 * @param reach Inner feather reach, or -1. */
	select (entries: (BinCacheEntry | null)[], sharedCaptures: (BinCapture | null)[] | null, key: Hash64, bone: Space, extras: number,
		reach: number): BinCacheEntry | null {
		const binner = this.binner;
		const rotated = binner.rotated;
		const tolerance = this.cacheTolerance;
		const count = this.cacheToleranceCount = this.tolerance(bone, extras);
		const use = ++this.cacheUses, frame = this.cacheFrame;
		let lru: BinCacheEntry | null = null;
		let shared = false;
		for (let i = 0, n = entries.length; i < n; i++) {
			const entry = entries[i];
			if (entry == null) {
				lru = entries[i] = new BinCacheEntry();
				break;
			}
			const capture = entry.capture;
			if (capture.matches(key, rotated, tolerance, count, extras) && (reach < 0 || !entry.usable() || capture.covers(reach))) {
				// Shared, unless the first use was by a compile a plan cut discarded.
				if (entry.used > frame && (entry.used <= this.abortedFrom || entry.used > this.abortedTo)) entry.shared = use;
				entry.used = use;
				// Retries a failure for smaller data pages.
				if (entry.failed && !entry.failedTransient && entry.failedFloats < binner.maxDataFloats) entry.failed = false;
				if (sharedCaptures != null && !capture.valid) {
					const found = this.find(sharedCaptures, key, rotated, tolerance, count, extras, reach);
					if (found != null) {
						if (found.valid) {
							this.freeCapture(capture); // Invalid captures are never published.
							entry.adopt(found);
						} else if (found.failed(binner.maxDataFloats)) {
							entry.failed = true;
							entry.failedFloats = found.failedFloats;
						} else if (entry.failedTransient) entry.failed = false;
					}
				}
				return entry;
			}
			if (entry.shared > this.cachePrevFrame) shared = true;
			if (entry.used <= frame && (lru == null || entry.used < lru.used)) lru = entry;
		}
		if (sharedCaptures != null) {
			const found = this.find(sharedCaptures, key, rotated, tolerance, count, extras, reach);
			if (found != null) {
				if (lru == null) return null;
				lru.used = use;
				if (found.valid) {
					if (!lru.capture.published) this.freeCapture(lru.capture);
					lru.adopt(found);
				} else {
					this.arm(lru, key, rotated, tolerance, count);
					if (found.failed(binner.maxDataFloats)) {
						lru.failed = true;
						lru.failedFloats = found.failedFloats;
					}
				}
				return lru;
			}
			if (!shared) shared = this.sharedStyle(sharedCaptures);
		}
		if (lru == null) return null;
		this.arm(lru, key, rotated, tolerance, count);
		lru.used = use;
		return shared ? lru : null;
	}

	private arm (entry: BinCacheEntry, key: Hash64, rotated: boolean, tolerance: Float32Array, count: number) {
		if (entry.capture.published) entry.capture = this.obtainCapture();
		entry.arm(key, rotated, tolerance, count);
	}

	private find (sharedCaptures: (BinCapture | null)[], key: Hash64, rotated: boolean, tolerance: Float32Array, count: number,
		extras: number, reach: number): BinCapture | null {
		for (let i = 0, n = sharedCaptures.length; i < n; i++) {
			const capture = sharedCaptures[i];
			if (capture?.matches(key, rotated, tolerance, count, extras)
				&& (reach < 0 || !capture.valid || capture.covers(reach))) return capture;
		}
		return null;
	}

	private sharedStyle (sharedCaptures: (BinCapture | null)[]): boolean {
		// biome-ignore lint/style/noNonNullAssertion: only called with shared captures, from a bin cache.
		const frame = this.binCache!.mergeFrame;
		for (let i = 0, n = sharedCaptures.length; i < n; i++) {
			const capture = sharedCaptures[i];
			if (capture != null && capture.sharedFrame === frame) return true;
		}
		return false;
	}

	sharedCaptures (shapeCaches: ShapeCaches, feather: boolean, index: number): (BinCapture | null)[] | null {
		const binCache = this.binCache;
		if (binCache == null) return null;
		let sharedShape = shapeCaches.sharedShape;
		if (sharedShape == null) {
			sharedShape = binCache.shapes.get(shapeCaches.shape) ?? null;
			if (sharedShape == null) return null;
			shapeCaches.sharedShape = sharedShape;
		}
		const styles = feather ? sharedShape.feathers : sharedShape.styles;
		return index < styles.length ? styles[index] : null;
	}

	obtainCapture (): BinCapture {
		return this.freeCaptures.length > 0 ? this.freeCaptures.pop() as BinCapture : new BinCapture();
	}

	/** Recycles a private capture no entry references. */
	freeCapture (capture: BinCapture) {
		if (this.freeCaptures.length >= COMPILER_FREE) return;
		capture.reset();
		this.freeCaptures.push(capture);
	}

	private freePrivateCaches (shapeCaches: ShapeCaches) {
		this.freePrivate(shapeCaches.styles);
		this.freePrivate(shapeCaches.feathers);
	}

	private freePrivate (styles: CacheEntries[]) {
		for (const entries of styles) {
			if (entries == null) continue;
			for (const entry of entries) {
				if (entry == null) break;
				if (!entry.capture.published) this.freeCapture(entry.capture);
			}
		}
	}

	/** @param span True when {@link beginStyle} follows, so a hit reserves the span record it may write. */
	prepareCache (cacheable: boolean, cache: BinCacheEntry | null, recordFloats: number, span: boolean, r: number, g: number,
		b: number, a: number): number {
		if (cache?.usable() && this.reserveHit(cache, recordFloats, span, r, g, b, a)) return ShapeCompiler.CACHE_HIT;
		if (!this.reserve()) return ShapeCompiler.CACHE_DROP;
		if (RenderSettings.RENDER_METRICS) {
			if (cacheable)
				this.metrics.cacheMisses++;
			else
				this.metrics.dynamicStyles++;
		}
		if (cache == null) return ShapeCompiler.CACHE_BIN;
		// Preserve a valid capture when this plan exhausts pages.
		return cache.failed || cache.capture.valid ? ShapeCompiler.CACHE_BIN : ShapeCompiler.CACHE_CAPTURE;
	}

	captureCapacity (cache: BinCacheEntry, reach: number): number {
		if (reach < 0) return -1;
		return cache.capture.capacity = reach * BinCacheEntry.FEATHER_HEADROOM;
	}

	private tolerance (bone: Space, extras: number): number {
		const cacheTolerance = this.cacheTolerance;
		cacheTolerance[extras] = bone.aaPadX;
		cacheTolerance[extras + 1] = bone.aaPadY;
		cacheTolerance[extras + 2] = bone.pixelSize;
		cacheTolerance[extras + 3] = bone.padScale; // The pads include it, binning reads them unscaled too.
		cacheTolerance[extras + 4] = RenderSettings.VECTOR_CONTOUR_DROP * bone.pixelSize * this.binner.dropScale;
		return extras + 5;
	}

	static gradient (style: Style): Paint | null {
		const gradient = style.gradient;
		return gradient != null && gradient.stops.length === 0 ? null : gradient;
	}

	static region (style: Style, texture: Paint, block: NumberArrayLike): TextureRegion {
		// biome-ignore lint/style/noNonNullAssertion: a texture paint has a sequence.
		const regions = texture.sequence!.regions;
		// biome-ignore lint/style/noNonNullAssertion: the loader fills every region.
		return regions[Math.min(Math.max(block[style.blockTexture + Style.TEXTURE_SEQUENCE] | 0, 0), regions.length - 1)]!;
	}

	shapeCaches (shape: ShapeAttachment): ShapeCaches {
		let shapeCaches = this.caches.get(shape);
		if (shapeCaches == null) {
			shapeCaches = new ShapeCaches(shape);
			this.caches.set(shape, shapeCaches);
		}
		shapeCaches.lastUsed = this.frameId;
		if (this.binCache != null && !shapeCaches.touched) {
			shapeCaches.touched = true;
			this.touched.push(shapeCaches);
		}
		return shapeCaches;
	}

	/** The state offset of the entry's style blend modes, or -1 when the styles use the entry's. */
	static styleBlends (entries: Int32Array, entry: number, shape: ShapeAttachment): number {
		const flags = entries[entry + ENTRY_FLAGS];
		if ((flags & VECTOR_FLAG_BLENDS) === 0) return -1;
		return entries[entry + ENTRY_STATE] + VECTOR_STATE_RIGID
			+ ((flags & VECTOR_FLAG_RIGID) !== 0 ? shape.getRigidStyleCount() * 6 : 0);
	}

	/** The view's maximum over minimum scale, 1 within rounding of uniform. Capped: pads of nearly edge-on views would cover the
	 * plane. */
	static padScale (max: number, min: number): number {
		const ratio = max / min;
		return ratio < 1.001 ? 1 : Math.min(ratio, 16);
	}
}

/** Collects a fill's trimmed or world space contours for binning. */
class FillBuffer extends Sink {
	points: Float32Array = Utils.emptyf;
	contours: Int32Array = Utils.emptyi;
	size = 0;
	count = 0;

	moveTo (x: number, y: number) {
		const i = this.size, c = this.count;
		if (this.points.length < i + 2) this.points = Utils.grow(this.points, i, 2);
		if (this.contours.length < c + 1) this.contours = Utils.grow(this.contours, c, 1);
		this.contours[c] = i << 1;
		this.count = c + 1;
		this.points[i] = x;
		this.points[i + 1] = y;
		this.size = i + 2;
	}

	curveTo (cx: number, cy: number, x: number, y: number) {
		const i = this.size;
		let items = this.points;
		if (items.length < i + 4) this.points = items = Utils.grow(items, i, 4);
		items[i] = cx;
		items[i + 1] = cy;
		items[i + 2] = x;
		items[i + 3] = y;
		this.size = i + 4;
	}

	close () {
	}

	end () {
	}
}

/** A style's cache entries, null until the style is cached. Entries fill from the start, null after the last.
 * @internal */
export type CacheEntries = (BinCacheEntry | null)[] | null;

/** @internal */
export class ShapeCaches {
	readonly shape: ShapeAttachment;
	styles: CacheEntries[] = [];
	feathers: CacheEntries[] = [];
	lastUsed = 0;
	touched = false;
	sharedShape: SharedShape | null = null;

	constructor (shape: ShapeAttachment) {
		this.shape = shape;
	}

	style (index: number): (BinCacheEntry | null)[] {
		return ShapeCaches.entries(this.styles, index);
	}

	feather (index: number): (BinCacheEntry | null)[] {
		return ShapeCaches.entries(this.feathers, index);
	}

	bytes (): number {
		return ShapeCaches.bytes(this.styles) + ShapeCaches.bytes(this.feathers);
	}

	private static entries (styles: CacheEntries[], index: number): (BinCacheEntry | null)[] {
		while (styles.length <= index)
			styles.push(null);
		let entries = styles[index];
		if (entries == null) styles[index] = entries = new Array<BinCacheEntry | null>(RenderSettings.VECTOR_CACHE_ENTRIES).fill(null);
		return entries;
	}

	private static bytes (entries: CacheEntries[]): number {
		let bytes = 0;
		for (const style of entries) {
			if (style == null) continue;
			for (const cache of style) {
				if (cache == null) break;
				if (!cache.capture.published) bytes += cache.capture.bytes();
			}
		}
		return bytes;
	}
}
