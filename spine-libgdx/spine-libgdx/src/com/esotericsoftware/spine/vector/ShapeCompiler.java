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
import static com.esotericsoftware.spine.render.RenderSettings.*;
import static com.esotericsoftware.spine.render.RenderSnapshot.*;
import static com.esotericsoftware.spine.utils.SpineUtils.*;
import static com.esotericsoftware.spine.vector.BinCacheEntry.*;
import static com.esotericsoftware.spine.vector.ShapeAttachment.*;

import java.util.Arrays;

import com.badlogic.gdx.graphics.Texture;
import com.badlogic.gdx.graphics.g2d.TextureRegion;
import com.badlogic.gdx.math.Matrix4;
import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.Null;
import com.badlogic.gdx.utils.ObjectMap;
import com.badlogic.gdx.utils.ObjectMap.Entries;
import com.badlogic.gdx.utils.ObjectMap.Entry;

import com.esotericsoftware.spine.render.Metrics;
import com.esotericsoftware.spine.render.RenderSnapshot;
import com.esotericsoftware.spine.vector.BinCache.SharedShape;
import com.esotericsoftware.spine.vector.Stroke.Align;
import com.esotericsoftware.spine.vector.Stroke.Dash;
import com.esotericsoftware.spine.vector.Stroke.Taper;

/** Shape compilation shared by {@link SlabCompiler} (GPU slabs) and {@link PathEmitter} (fill paths for canvas backends): decodes
 * a {@link RenderSnapshot} shape entry, culls its styles against the view, selects bin cache entries, and streams each style
 * through the stroke pipeline into the {@link Binner}. Bin caches carry across plans. */
abstract class ShapeCompiler {
	static final float E3 = 1e-3f, E4 = 1e-4f, E5 = 1e-5f, E6 = 1e-6f, E8 = 1e-8f, E30 = 1e-30f;

	static final int CACHE_HIT = 0, CACHE_CAPTURE = 1, CACHE_BIN = 2, CACHE_DROP = 3;
	static private final float ALIGN_OVERLAP = 1.3f, FEATHER_CULL = 0.02f;

	final Binner binner;
	final Painter painter;
	final Metrics metrics;
	/** Path mode: no bin rotation, only strokes cache, and captures hold segments, which feathers neither key nor slide. */
	final boolean paths;
	private final Stroker stroker = new Stroker();
	private final Dasher dasher = new Dasher();
	private final Trimmer trimmer = new Trimmer();
	private final TransformSink strokeTransform = new TransformSink();
	private final FillBuffer fillBuffer = new FillBuffer();
	private boolean fillCut, fillWorld, fillBuffered, fillSequential;
	private float fillStart, fillEnd, fillOffset;
	private final Space strokeSpace = new Space(), frozenSpace = new Space(), rigidSpace = new Space();

	/** World to clip space. */
	final Matrix4 combined = new Matrix4();
	boolean projective; // Ports: can be hardcoded false, requiring M30 = M31 = 0.
	boolean flipped;
	float shapeGx, shapeGy, shapeWmin, shapeWmax;
	int viewportX, viewportY, viewportWidth, viewportHeight;
	final float[] inverse = new float[9], corners = new float[12];
	int frameId = -1;
	boolean covering, coverageColor, omitFeathers, omitted, featherJob;
	/** The styles {@link #compile(RenderSnapshot, int)} compiles, from start to before end. */
	int styleStart, styleEnd = Integer.MAX_VALUE;

	final ObjectMap<ShapeAttachment, ShapeCaches> caches = new ObjectMap();
	long cacheUses, cacheFrame, cachePrevFrame;
	@Null BinCache binCache;
	int mergedFrame = Integer.MIN_VALUE;
	final Array<ShapeCaches> touched = new Array(ShapeCaches[]::new);
	final Array<BinCapture> freeCaptures = new Array(BinCapture[]::new);
	/** Cache use counts: the current compile's start, and the range of one a budget cut discarded, whose uses don't count as
	 * shared. */
	long compileUses, abortedFrom, abortedTo;
	int cacheToleranceCount;
	final float[] cacheTolerance = new float[9], visibleBounds = new float[4];
	private final float[] temp = new float[6], hullBounds = new float[4], styleBounds = new float[4];
	private float[] shapeHull, styleHull;
	float[] anchors = emptyf;
	private float[] resolvedAnchors = emptyf, contourHulls = emptyf;

	private @Null float[] rigidState;
	private int rigidTransforms;
	boolean rigid, rigidPending, staticShape;
	private final float[] rigidS = new float[4], rigidHull = new float[4];
	private float frameUX, frameUY, frameVX, frameVY;
	private float[] rigidBin = emptyf;

	private float[] entryPoints = new float[32], entryBlock = new float[32];
	int[] entryContours = emptyi;
	/** Quadratic contour records by contour count: consumers take the length as the count. */
	private int[][] quadContours = new int[16][];
	int entryControlLength;
	private float[] splits = emptyf;

	ShapeCompiler (Binner binner, Painter painter, Metrics metrics, boolean paths) {
		this.binner = binner;
		this.painter = painter;
		this.metrics = metrics;
		this.paths = paths;
		binner.metrics = metrics;
		stroker.binner = binner;
		dasher.binner = binner;
	}

	/** Tries to bin a feathered style's blur at reduced resolution and draw with it.
	 * @return False when it didn't, so the style bins at full resolution. */
	boolean bufferFeather (ShapeAttachment shape, Style style, int styleIndex, float[] points, float[] block,
		@Null ShapeCaches shapeCaches, Space space, Space bone, boolean world, @Null Stroke stroke, float pad, Feather feather,
		float featherStrength, float r, float g, float b, float a) {
		return false;
	}

	/** Called with a texture paint's texture before its style's cache selection. */
	void paintTexture (Texture texture) {
	}

	/** Reserves room for a cache hit's replay.
	 * @param span True when {@link #beginStyle(boolean, boolean, boolean)} follows.
	 * @return False to bin instead. */
	boolean reserveHit (BinCacheEntry cache, int recordFloats, boolean span, float r, float g, float b, float a) {
		return true;
	}

	/** Reserves room for binning a style, returning false to drop it. */
	boolean reserve () {
		return true;
	}

	/** Called once a style draws, after the last point it may split the output at and before its records. */
	void beginStyle (boolean texturePaint, boolean gradient, boolean innerFeather) {
	}

	/** Called at the end of {@link #compileCoverage(RenderSnapshot, int, boolean)}, while covering. */
	void endCoverage () {
	}

	void beginFrame (int frameId) {
		if (touched.size > 0) throw new IllegalStateException("Merge the shared bin cache before the next frame.");
		this.frameId = frameId;
		binner.beginFrame();
		cachePrevFrame = cacheFrame;
		cacheFrame = cacheUses;
	}

	void evict (int frameId) {
		Entries<ShapeAttachment, ShapeCaches> entries = caches.entries();
		while (entries.hasNext()) {
			Entry<ShapeAttachment, ShapeCaches> entry = entries.next();
			if (frameId - entry.value.lastUsed > EVICT_IDLE_FRAMES && !entry.value.touched) {
				if (binCache != null) freePrivate(entry.value);
				entries.remove();
			}
		}
	}

	void clear () {
		caches.clear();
		touched.clear();
		freeCaptures.clear();
		anchors = emptyf;
		shapeHull = null;
		styleHull = null;
		entryContours = emptyi;
	}

	long cacheBytes () {
		long bytes = 0;
		for (ShapeCaches shapeCaches : caches.values())
			bytes += shapeCaches.bytes();
		return bytes;
	}

	/** Sets the view the next compiles cull and bin for. */
	void view (Matrix4 combined, int viewportX, int viewportY, int viewportWidth, int viewportHeight) {
		this.combined.set(combined);
		viewport(viewportX, viewportY, viewportWidth, viewportHeight);
		Binner binner = this.binner;
		float[] cm = combined.val;
		projective = cm[Matrix4.M30] != 0 || cm[Matrix4.M31] != 0;
		flipped = planeFlips(cm);
		if (viewportWidth <= 0 || viewportHeight <= 0 || (!projective && cm[Matrix4.M33] <= 0) || !planeInverse(cm, inverse)) {
			binner.viewX = binner.viewY = Float.MAX_VALUE;
			binner.viewWidth = binner.viewHeight = 0;
			binner.pixelsPerUnit = 0;
			binner.padScale = 1;
			return;
		}
		float vw = viewportWidth, vh = viewportHeight;
		float[] m = inverse;
		if (projective) {
			binner.pixelsPerUnit = 1;
			binner.padScale = 1; // Set per shape by shapeScale.
			float w0 = planeW(m, -1, -1), w1 = planeW(m, 1, -1), w2 = planeW(m, 1, 1), w3 = planeW(m, -1, 1);
			if (w0 <= 0 || w1 <= 0 || w2 <= 0 || w3 <= 0) {
				// NaN bounds disable the world pre-cull.
				// Ports: use a flag with fast math.
				binner.viewX = binner.viewY = Float.NaN;
				binner.viewWidth = binner.viewHeight = Float.NaN;
				return;
			}
		} else {
			float a = (cm[Matrix4.M00] / cm[Matrix4.M33]) * vw * 0.5f, b = (cm[Matrix4.M01] / cm[Matrix4.M33]) * vw * 0.5f;
			float c = (cm[Matrix4.M10] / cm[Matrix4.M33]) * vh * 0.5f, d = (cm[Matrix4.M11] / cm[Matrix4.M33]) * vh * 0.5f;
			float max = Space.maxScale(a, b, c, d);
			binner.pixelsPerUnit = max;
			binner.padScale = padScale(max, Space.minScale(a, b, c, d));
		}
		float[] corners = this.corners;
		corners[0] = -1;
		corners[1] = -1;
		corners[2] = -1;
		corners[3] = 1;
		corners[4] = 1;
		corners[5] = 1;
		corners[6] = 1;
		corners[7] = -1;
		planeUnproject(m, corners, 8);
		float minX = Math.min(Math.min(corners[0], corners[2]), Math.min(corners[4], corners[6]));
		float maxX = Math.max(Math.max(corners[0], corners[2]), Math.max(corners[4], corners[6]));
		float minY = Math.min(Math.min(corners[1], corners[3]), Math.min(corners[5], corners[7]));
		float maxY = Math.max(Math.max(corners[1], corners[3]), Math.max(corners[5], corners[7]));
		binner.viewX = minX;
		binner.viewY = minY;
		binner.viewWidth = maxX - minX;
		binner.viewHeight = maxY - minY;
	}

	private boolean shapeScale (float a, float b, float c, float d, float worldX, float worldY) {
		float[] hull = shapeHull;
		float minX = hull[0], minY = hull[1], maxX = hull[2], maxY = hull[3];
		float cx = (minX + maxX) * 0.5f, cy = (minY + maxY) * 0.5f;
		float[] m = combined.val;
		float m30 = m[Matrix4.M30], m31 = m[Matrix4.M31], m33 = m[Matrix4.M33];
		float m00 = m[Matrix4.M00], m01 = m[Matrix4.M01], m03 = m[Matrix4.M03];
		float m10 = m[Matrix4.M10], m11 = m[Matrix4.M11], m13 = m[Matrix4.M13];
		float gx = m30 * a + m31 * c, gy = m30 * b + m31 * d;
		float w0 = m30 * worldX + m31 * worldY + m33;
		float w = gx * cx + gy * cy + w0;
		float frontX = gx >= 0 ? maxX : minX, frontY = gy >= 0 ? maxY : minY;
		float wmax = gx * frontX + gy * frontY + w0;
		if (wmax <= 0) return false;
		shapeGx = gx;
		shapeGy = gy;
		shapeWmin = gx * (gx >= 0 ? minX : maxX) + gy * (gy >= 0 ? minY : maxY) + w0;
		shapeWmax = wmax;
		float wTarget = wmax * 0.5f;
		if (w < wTarget) {
			float t = (wTarget - w) / (wmax - w);
			cx += (frontX - cx) * t;
			cy += (frontY - cy) * t;
		}
		float wx = a * cx + b * cy + worldX, wy = c * cx + d * cy + worldY;
		w = m30 * wx + m31 * wy + m33;
		if (w <= 0) return false;
		float px = m00 * wx + m01 * wy + m03;
		float py = m10 * wx + m11 * wy + m13;
		float iw2 = 1 / (w * w), sx = viewportWidth * 0.5f, sy = viewportHeight * 0.5f;
		float ja = sx * (m00 * w - px * m30) * iw2, jb = sx * (m01 * w - px * m31) * iw2;
		float jc = sy * (m10 * w - py * m30) * iw2, jd = sy * (m11 * w - py * m31) * iw2;
		float scale = Space.maxScale(ja, jb, jc, jd);
		if (!(scale > 0) || Float.isInfinite(scale)) return false; // Ports: NaN test, needs a bit test with fast math.
		binner.pixelsPerUnit = scale;
		binner.padScale = padScale(scale, Space.minScale(ja, jb, jc, jd));
		return true;
	}

	void viewport (int x, int y, int width, int height) {
		viewportX = x;
		viewportY = y;
		viewportWidth = width;
		viewportHeight = height;
	}

	void compile (RenderSnapshot snapshot, int entry) {
		int[] entries = snapshot.entries;
		float[] state = snapshot.geometry;
		int s = entries[entry + ENTRY_STATE], flags = entries[entry + ENTRY_FLAGS];
		ShapeAttachment shape = (ShapeAttachment)snapshot.objects[entries[entry + ENTRY_OBJECT]];
		int light = s + VECTOR_STATE_LIGHT;
		float lr = state[light], lg = state[light + 1], lb = state[light + 2], la = state[light + 3], dr = 0, dg = 0, db = 0;
		boolean dark = false;
		if ((flags & VECTOR_FLAG_DARK) != 0) {
			int darkColor = s + VECTOR_STATE_DARK;
			dr = state[darkColor];
			dg = state[darkColor + 1];
			db = state[darkColor + 2];
			dark = true;
		}
		int tint = entries[entry + ENTRY_TINT];
		if (tint != -1) {
			float ta = state[tint + TINT_ALPHA];
			if (ta == 0) return;
			float inv = 1 / ta;
			float mr = state[tint + TINT_MUL] * inv, mg = state[tint + TINT_MUL + 1] * inv, mb = state[tint + TINT_MUL + 2] * inv;
			float ar = state[tint + TINT_ADD] * inv, ag = state[tint + TINT_ADD + 1] * inv, ab = state[tint + TINT_ADD + 2] * inv;
			lr = lr * mr + ar;
			lg = lg * mg + ag;
			lb = lb * mb + ab;
			la *= ta;
			dr = dr * mr + ar;
			dg = dg * mg + ag;
			db = db * mb + ab;
			dark |= ar != 0 || ag != 0 || ab != 0;
		}
		compileShape(snapshot, entry, shape, entries[entry + ENTRY_BLEND], lr, lg, lb, la, dr, dg, db, dark);
	}

	/** Compiles a shape clip source entry: its styles' coverage, white at the source alpha, or in its colors for luminance.
	 * @return False when content was dropped. */
	boolean compileCoverage (RenderSnapshot snapshot, int entry, boolean luminance) {
		int dropped = binner.droppedContent;
		covering = true;
		if (luminance) {
			coverageColor = true;
			compile(snapshot, entry);
			coverageColor = false;
		} else {
			binner.noDark();
			int[] entries = snapshot.entries;
			ShapeAttachment shape = (ShapeAttachment)snapshot.objects[entries[entry + ENTRY_OBJECT]];
			float alpha = snapshot.geometry[entries[entry + ENTRY_STATE] + VECTOR_STATE_LIGHT + 3];
			compileShape(snapshot, entry, shape, BLEND_NORMAL, 1, 1, 1, alpha, 0, 0, 0, false);
		}
		endCoverage();
		covering = false;
		return binner.droppedContent == dropped;
	}

	private @Null Space shapeSpace (ShapeAttachment shape, float[] points, int offset, boolean cacheable, float[] state,
		int transform) {
		if (shape.styles.size == 0 || shape.contours.length == 0) return null;
		if (cacheable)
			shapeHull = shape.getControlBounds();
		else if (rigidState != null)
			rigidHulls(shape, points, offset, state, transform);
		else {
			shapeHull = hullBounds;
			if (shape.styleContours) {
				int count = shape.contours.length;
				float[] hulls = contourHulls = size(contourHulls, count << 2);
				computeContourBounds(points, offset, shape.contours, shape.controlLength, null, hulls);
				contourUnion(hulls, null, count, hullBounds, 0);
			} else
				aabb(points, offset, shape.controlLength, hullBounds);
		}
		float a = state[transform], b = state[transform + 1], c = state[transform + 2], d = state[transform + 3];
		float worldX = state[transform + 4], worldY = state[transform + 5];
		if (projective && !shapeScale(a, b, c, d, worldX, worldY)) return null;
		Space space = frozenSpace.set(a, b, c, d, worldX, worldY, binner.pixelsPerUnit, binner.padScale);
		return space.degenerate ? null : space;
	}

	private void compileShape (RenderSnapshot snapshot, int entry, ShapeAttachment shape, int blendMode, float r, float g, float b,
		float a, float darkR, float darkG, float darkB, boolean dark) {
		int[] entries = snapshot.entries;
		float[] state = snapshot.geometry;
		int s = entries[entry + ENTRY_STATE], flags = entries[entry + ENTRY_FLAGS];
		float[] points = points(snapshot, entry, shape);
		boolean cacheable = (flags & VECTOR_FLAG_STATIC) != 0, split = (flags & VECTOR_FLAG_SPLIT) != 0;
		staticShape = cacheable;
		rigidState = (flags & VECTOR_FLAG_RIGID) != 0 ? state : null;
		rigidTransforms = s + VECTOR_STATE_RIGID;
		int contoursOffset = split ? entries[entry + ENTRY_OFFSET] : 0;
		Space space = shapeSpace(shape, split ? state : points, contoursOffset, cacheable, state, s + VECTOR_STATE_TRANSFORM);
		if (space == null) return;
		if (split)
			points = split(shape, state, contoursOffset, points, entries[entry + ENTRY_COUNT], space);
		else {
			entryContours = shape.contours;
			entryControlLength = shape.controlLength;
		}
		anchors = (flags & VECTOR_FLAG_ANCHORS) != 0 ? resolveAnchors(shape, points, state, entries[entry + ENTRY_OFFSET]) : points;
		float[] block = block(snapshot, entry, shape);
		boolean caches = !paths || shape.strokes;
		ShapeCaches shapeCaches = cacheable && caches ? shapeCaches(shape) : null;
		ShapeCaches rigidCaches = rigidState != null && caches ? shapeCaches(shape) : null;

		int blends = PathEmitter.styleBlends(entries, entry, shape), additive = flags >>> VECTOR_ADDITIVE_SHIFT & 0xff;
		binner.blendMode = blendMode;
		binner.additive = additive;
		Style[] styles = shape.styles.items;
		for (int i = 0, n = Math.min(shape.styles.size, styleEnd), transform = rigidTransforms; i < n; i++) {
			Style style = styles[i];
			int boneTransform = -1;
			if (rigidState != null && style.bone >= 0) {
				boneTransform = transform;
				transform += 6;
			}
			if (i < styleStart) continue;
			if (blends != -1) {
				binner.blendMode = (int)state[blends + i];
				binner.additive = style.blend == null ? additive : 255;
			}
			int bi = style.blockIndex;
			if (block[bi + Style.VISIBLE] == 0) continue;
			float sr = block[bi + Style.R], sg = block[bi + Style.G], sb = block[bi + Style.B], sa = block[bi + Style.A];
			float fr, fg, fb, fa;
			if (covering && !coverageColor) {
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
			boolean cached = !paths || style instanceof Stroke;
			if (boneTransform != -1)
				compileRigid(shape, style, i, boneTransform, points, block, cached ? rigidCaches : null, space, fr, fg, fb, fa);
			else
				compileStyle(shape, style, i, points, block, cached ? shapeCaches : null, space, fr, fg, fb, fa);
		}
	}

	void compileStyle (ShapeAttachment shape, Style style, int styleIndex, float[] points, float[] block,
		@Null ShapeCaches shapeCaches, Space space, float r, float g, float b, float a) {

		if (a <= 0) return;
		int[] list = style.contours;
		if (list != null && list.length == 0) return;
		binner.rotated = style.rotated && !paths;
		Stroke stroke = style instanceof Stroke s ? s : null;
		Feather feather = style.feather;
		float featherStrength = feather == null ? 0 : block[style.blockFeather];
		Paint gradient = null, texture = null;
		if (!featherJob) {
			gradient = gradient(style);
			texture = style.texture;
		}
		TextureRegion region = null;

		Space bone = space;
		float width = 0, miterLimit = 4;
		float trimStart = 0, trimEnd = 1, trimOffset = 0;
		boolean hasTrim = false;
		Trim trim = style.trim;
		if (trim != null) {
			trimStart = block[style.blockTrim + Style.TRIM_START];
			trimEnd = block[style.blockTrim + Style.TRIM_END];
			trimOffset = block[style.blockTrim + Style.TRIM_OFFSET];
			hasTrim = Math.min(trimEnd, 1) - Math.max(trimStart, 0) < 1;
			if (hasTrim && trimEnd <= trimStart) return;
		}
		boolean world = !style.local && !rigid && (stroke != null || feather != null);
		if (world) {
			updateStrokeSpace(space);
			bone = strokeSpace;
			if (bone.degenerate) return;
		}
		if (stroke != null) {
			width = block[style.blockIndex + Stroke.WIDTH];
			if (width <= 0) return;
			miterLimit = block[style.blockIndex + Stroke.MITER_LIMIT];
			if (miterLimit < 1) miterLimit = 1;
			if ((stroke.align == Align.center ? width / 2 : width) < E4 * bone.pixelSize) return;
		} else {
			fillBuffered = false;
			fillWorld = world;
			fillCut = hasTrim || (trim != null && trimOffset % 1 != 0 && !shape.closed(list));
			if (fillCut) {
				fillStart = trimStart;
				fillEnd = trimEnd;
				fillOffset = trimOffset;
				fillSequential = trim.sequential;
			}
		}

		if (feather != null) {
			int p = feather.anchor;
			float[] anchors = this.anchors;
			boolean offset = anchors[p + 2] != anchors[p] || anchors[p + 3] != anchors[p + 1];
			if (featherStrength <= 0) {
				featherStrength = 0;
				if (!offset) {
					if (feather.inner) return;
					feather = null;
				}
			} else if (feather.inner && !offset && featherStrength < FEATHER_CULL * bone.pixelSize) //
				return;
			if (feather != null && omitFeathers) {
				omitted = true;
				if (RENDER_METRICS) metrics.unsupportedShapes++;
				return;
			}
		}
		styleHull = rigid ? rigidHull : list == null ? shapeHull : listBounds(shape, style, list, staticShape);

		float pad = stroke == null ? 0 : Stroke.reach(width, stroke.join, miterLimit);
		boolean inner = false;
		if (feather != null) {
			if (bufferFeather(shape, style, styleIndex, points, block, shapeCaches, space, bone, world, stroke, pad, feather,
				featherStrength, r, g, b, a)) {
				return;
			}
			inner = feather.inner && !featherJob;
		}
		if (!visible(world, bone, pad, inner ? null : feather, featherStrength)) return;

		if (texture != null) {
			region = region(style, texture, block);
			paintTexture(region.getTexture());
		}
		float[] anchors = this.anchors, featherPoints = feather != null && world ? mapAnchors(anchors, feather.anchor, 4) : null;
		BinCacheEntry cache = null;
		long key = 0;
		float binOffX = 0, binOffY = 0, reach = -1;
		if (shapeCaches != null) {
			key = styleKey(shape, style, stroke, block, feather, featherStrength, width, miterLimit);
			int extras = 0;
			if (world)
				extras = worldExtras();
			else if (rigid) //
				extras = rigidExtras();
			if (feather != null) {
				float ox, oy;
				if (world) {
					ox = featherPoints[2] - featherPoints[0];
					oy = featherPoints[3] - featherPoints[1];
				} else {
					int p = feather.anchor;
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
				if (inner && !paths) reach = featherStrength + (float)Math.sqrt(ox * ox + oy * oy);
			}
			cache = select(featherJob ? shapeCaches.feather(styleIndex) : shapeCaches.style(styleIndex),
				sharedCaptures(shapeCaches, featherJob, styleIndex), key, bone, extras, reach);
		}
		int recordFloats = SlabPainter.recordFloats(gradient) + SlabPainter.recordFloats(texture) + (feather == null ? 0 : 4);
		int cached = prepareCache(shapeCaches != null, cache, recordFloats, true, r, g, b, a);
		if (cached == CACHE_DROP) {
			binner.droppedContent++;
			return;
		}
		beginStyle(texture != null, gradient != null, inner);

		int featherRecord = -1, paintRecord = -1;
		float slideX = 0, slideY = 0;
		if (feather != null) {
			if (cached == CACHE_HIT && !inner && !paths) {
				BinCapture capture = cache.capture;
				slideX = binOffX - capture.featherX;
				slideY = binOffY - capture.featherY;
				featherRecord = painter.feather(featherStrength, capture.featherX, capture.featherY);
			} else {
				if (world)
					featherRecord = painter.featherAnchored(featherPoints, 0, featherStrength, inner);
				else
					featherRecord = painter.featherAnchored(anchors, feather.anchor, featherStrength, inner);
				if (cached == CACHE_CAPTURE) {
					cache.capture.featherX = binOffX;
					cache.capture.featherY = binOffY;
				}
			}
		}
		paintRecord = paints(style, gradient, texture, region, world, block);

		if (cached == CACHE_HIT) {
			binner.emitCached(cache, bone, r, g, b, a, paintRecord, featherRecord, slideX, slideY);
			return;
		}
		if (rigidPending) fillRigid(shape, list, points);
		if (cached == CACHE_CAPTURE) binner.beginCapture(cache, cacheTolerance, cacheToleranceCount, captureCapacity(cache, reach));

		binner.begin(bone, r, g, b, a, paintRecord, featherRecord);
		if (stroke == null)
			fill(shape, list, points);
		else
			stroke(shape, stroke, list, points, block, bone, world, width, miterLimit);
	}

	void stroke (ShapeAttachment shape, Stroke stroke, @Null int[] list, float[] points, float[] block, Space bone,
		boolean world, float width, float miterLimit) {
		Trim trim = stroke.trim;
		float trimStart = 0, trimEnd = 1, trimOffset = 0;
		if (trim != null) {
			trimStart = block[stroke.blockTrim + Style.TRIM_START];
			trimEnd = block[stroke.blockTrim + Style.TRIM_END];
			trimOffset = block[stroke.blockTrim + Style.TRIM_OFFSET];
		}
		boolean hasTrim = Math.min(trimEnd, 1) - Math.max(trimStart, 0) < 1;
		Align align = stroke.align;
		float overlap = align != Align.center && !hasTrim && stroke.dash == null && shape.closed(list) //
			? Math.min(width, ALIGN_OVERLAP * bone.pixelSize * binner.dropScale) // A job's blur tucks at screen pixels.
			: 0;
		float left = align == Align.outside ? overlap : align == Align.inside ? width : width / 2;
		float right = align == Align.outside ? width : align == Align.inside ? overlap : width - left;
		stroker.begin(left, right, stroke.join, stroke.cap, miterLimit, bone.pixelSize);
		Taper taper = stroke.taper;
		boolean tapered = false;
		if (taper != null) {
			int t = stroke.blockTaper;
			tapered = stroker.taper(width, block[t + Stroke.TAPER_START_LENGTH], block[t + Stroke.TAPER_START_WIDTH],
				block[t + Stroke.TAPER_START_EASE], block[t + Stroke.TAPER_END_LENGTH], block[t + Stroke.TAPER_END_WIDTH],
				block[t + Stroke.TAPER_END_EASE], taper.relative, stroke.align != Align.outside, stroke.align != Align.inside);
		}
		Sink head = stroker;
		Dash dash = stroke.dash;
		if (dash != null) {
			dasher.begin(block, stroke.blockDash + Stroke.DASH_PATTERN, dash.pattern.length,
				block[stroke.blockDash + Stroke.DASH_PHASE], dash.fit, tapered, bone.pixelSize);
			dasher.output = head;
			head = dasher;
		}
		// A full window still cuts contours at its start, where a taper narrows.
		if (hasTrim || (tapered && trimOffset % 1 != 0)) {
			trimmer.begin(trimStart, trimEnd, trimOffset, trim.sequential, dash != null);
			trimmer.output = head;
			head = trimmer;
		}
		if (world) {
			strokeTransform.output = head;
			head = strokeTransform;
		}
		stream(shape, list, points, head);
	}

	void fill (ShapeAttachment shape, @Null int[] list, float[] points) {
		int[] contours = entryContours;
		int count = contours.length, length = entryControlLength;
		if (fillCut || fillWorld) {
			FillBuffer buffer = fillBuffer;
			if (!fillBuffered) {
				fillBuffered = true;
				buffer.size = 0;
				buffer.count = 0;
				Sink head = buffer;
				if (fillCut) {
					trimmer.begin(fillStart, fillEnd, fillOffset, fillSequential, false);
					trimmer.output = head;
					head = trimmer;
				}
				if (fillWorld) {
					strokeTransform.output = head;
					head = strokeTransform;
				}
				stream(shape, list, points, head);
			}
			points = buffer.points;
			contours = buffer.contours;
			count = buffer.count;
			length = buffer.size;
			list = null;
		}
		binner.fill(points, contours, count, list, length);
	}

	private float[] points (RenderSnapshot snapshot, int entry, ShapeAttachment shape) {
		int[] entries = snapshot.entries;
		int offset = entries[entry + ENTRY_OFFSET];
		if (offset == -1 || (entries[entry + ENTRY_FLAGS] & VECTOR_FLAG_ANCHORS) != 0) return shape.getVertices();
		int count = entries[entry + ENTRY_COUNT];
		float[] points = entryPoints = size(entryPoints, count), geometry = snapshot.geometry;
		int flags = entries[entry + ENTRY_FLAGS];
		if ((flags & VECTOR_FLAG_SPLIT) != 0) {
			int controlLength = shape.controlLength;
			System.arraycopy(geometry, offset + controlLength, points, controlLength, count - controlLength);
			return points;
		}
		int[] rigid = (flags & VECTOR_FLAG_RIGID) != 0 ? shape.rigidContours : null;
		if (rigid == null) {
			System.arraycopy(geometry, offset, points, 0, count);
			return points;
		}
		int[] contours = shape.contours;
		int n = contours.length, from = 0;
		for (int i = 0, rn = rigid.length; i < rn; i++) {
			int c = rigid[i], start = contours[c] >> 1;
			System.arraycopy(geometry, offset + from, points, from, start - from);
			from = c + 1 < n ? contours[c + 1] >> 1 : shape.controlLength;
		}
		System.arraycopy(geometry, offset + from, points, from, count - from);
		return points;
	}

	/** Converts the contours to quadratics, leaving rigid contours empty. */
	private float[] split (ShapeAttachment shape, float[] source, int offset, float[] points, int count, Space space) {
		int[] contours = shape.contours, split = shape.splitContours, skip = rigidState != null ? shape.rigidContours : null;
		if (skip == null) skip = emptyi;
		float tolerance = VECTOR_CUBIC_TOLERANCE * space.pixelSize;
		float[] splits = this.splits = size(this.splits, shape.controlLength / 3);
		int length = Cubic.measure(source, offset, contours, shape.controlLength, split, skip, tolerance, splits);
		points = entryPoints = grow(points, count, length);
		int n = contours.length;
		if (n >= this.quadContours.length) this.quadContours = Arrays.copyOf(this.quadContours, n + 1);
		int[] quadContours = this.quadContours[n];
		if (quadContours == null) this.quadContours[n] = quadContours = new int[n];
		Cubic.convert(source, offset, contours, shape.controlLength, split, skip, splits, points, count, quadContours);
		entryContours = quadContours;
		entryControlLength = count + length;
		return points;
	}

	private float[] resolveAnchors (ShapeAttachment shape, float[] points, float[] resolved, int resolvedOffset) {
		int count = shape.getWorldVerticesLength(), split = shape.getUnweightedVertexCount(), controlLength = shape.controlLength;
		float[] anchors = resolvedAnchors;
		if (anchors.length < count) resolvedAnchors = anchors = new float[count];
		System.arraycopy(points, controlLength, anchors, controlLength, split - controlLength);
		System.arraycopy(resolved, resolvedOffset, anchors, split, count - split);
		return anchors;
	}

	private float[] block (RenderSnapshot snapshot, int entry, ShapeAttachment shape) {
		int[] entries = snapshot.entries;
		int offset = entries[entry + ENTRY_BLOCK];
		if (offset == -1) return shape.getSetupBlock();
		int count = entries[entry + ENTRY_BLOCK_LENGTH];
		float[] block = entryBlock = size(entryBlock, count);
		System.arraycopy(snapshot.geometry, offset, block, 0, count);
		return block;
	}

	int paints (Style style, @Null Paint gradient, @Null Paint texture, @Null TextureRegion region, boolean world, float[] block) {
		int paintRecord = -1;
		if (gradient != null) paintRecord = paint(gradient, null, world, block, style.blockGradient);
		if (texture != null) {
			int textureRecord = paint(texture, region, world, block, style.blockTexture);
			paintRecord = paintRecord == -1 ? textureRecord : painter.chain(paintRecord, textureRecord);
		}
		return paintRecord;
	}

	private int paint (Paint paint, @Null TextureRegion region, boolean world, float[] block, int blockPaint) {
		if (world) return painter.paint(paint, region, mapAnchors(anchors, paint.anchor, Painter.anchorLength(paint.type)), 0,
			block, blockPaint);
		return painter.paint(paint, region, anchors, paint.anchor, block, blockPaint);
	}

	float[] mapAnchors (float[] points, int anchor, int length) {
		TransformSink t = strokeTransform;
		float a = t.a, b = t.b, c = t.c, d = t.d, tx = t.tx, ty = t.ty;
		float[] temp = this.temp;
		for (int i = 0, p = anchor; i < length; i += 2, p += 2) {
			float x = points[p], y = points[p + 1];
			temp[i] = a * x + b * y + tx;
			temp[i + 1] = c * x + d * y + ty;
		}
		return temp;
	}

	private void stream (ShapeAttachment shape, @Null int[] list, float[] points, Sink head) {
		int[] contours = entryContours;
		int contourCount = contours.length, controlLength = entryControlLength;
		for (int ci = 0, cn = list == null ? contourCount : list.length; ci < cn; ci++) {
			int c = list == null ? ci : list[ci];
			int entry = contours[c], p = entry >> 1, end = (c + 1 < contourCount ? contours[c + 1] >> 1 : controlLength) - 2;
			if (p == end) continue;
			head.moveTo(points[p], points[p + 1]);
			for (; p < end; p += 4)
				head.curveTo(points[p + 2], points[p + 3], points[p + 4], points[p + 5]);
			if ((entry & 1) != 0) head.close();
		}
		head.end();
	}

	/** Never reads rigid contours' unskinned points. With rigid contours, only the projective scale reads the shape hull. */
	private void rigidHulls (ShapeAttachment shape, float[] points, int offset, float[] state, int transform) {
		int[] contours = shape.contours, rigid = shape.rigidContours;
		int count = contours.length, rigidCount = rigid == null ? 0 : rigid.length;
		float[] hulls = contourHulls = size(contourHulls, count << 2), hull = hullBounds;
		for (int c = 0, r = 0; c < count; c++) {
			if (r < rigidCount && rigid[r] == c) {
				r++;
				int h = c << 2;
				hulls[h] = hulls[h + 1] = Float.MAX_VALUE;
				hulls[h + 2] = hulls[h + 3] = -Float.MAX_VALUE;
			} else
				contourBounds(points, offset, contours, shape.controlLength, c, hulls);
		}
		shapeHull = hull;
		if (rigidCount > 0 && !projective) return;
		contourUnion(hulls, null, count, hull, 0);
		if (rigidCount == 0) return;
		float sa = state[transform], sb = state[transform + 1], sc = state[transform + 2], sd = state[transform + 3];
		float id = 1 / (sa * sd - sb * sc), sx = state[transform + 4], sy = state[transform + 5];
		float minX = hull[0], minY = hull[1], maxX = hull[2], maxY = hull[3];
		float[] transforms = rigidState;
		Style[] styles = shape.styles.items;
		for (int i = 0, n = shape.styles.size, o = rigidTransforms; i < n; i++) {
			Style style = styles[i];
			if (style.bone < 0) continue;
			float ba = transforms[o], bb = transforms[o + 1], bc = transforms[o + 2], bd = transforms[o + 3];
			float la = (sd * ba - sb * bc) * id, lb = (sd * bb - sb * bd) * id, lc = (sa * bc - sc * ba) * id;
			float ld = (sa * bd - sc * bb) * id, dx = transforms[o + 4] - sx, dy = transforms[o + 5] - sy;
			float tx = (sd * dx - sb * dy) * id, ty = (sa * dy - sc * dx) * id;
			o += 6;
			float[] bounds = shape.getStyleBounds(style);
			float x0 = bounds[0], y0 = bounds[1], x1 = bounds[2], y1 = bounds[3];
			if (!(x0 <= x1)) continue; // Ports: NaN test, needs a bit test with fast math.
			float ax = la * x0, bx = la * x1, ay = lb * y0, by = lb * y1, cx = lc * x0, dx1 = lc * x1, cy = ld * y0, dy1 = ld * y1;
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

	/** Bins the stretch {@code S = Q^T * M} of the bone-local controls and replays under orthonormal Q. */
	private void compileRigid (ShapeAttachment shape, Style style, int styleIndex, int transform, float[] points, float[] block,
		ShapeCaches shapeCaches, Space space, float r, float g, float b, float a) {

		if (a <= 0) return;
		int[] list = style.contours;
		if (list != null && list.length == 0) return;
		float[] state = rigidState;
		int o = transform;
		float ba = state[o], bb = state[o + 1], bc = state[o + 2], bd = state[o + 3], bx = state[o + 4], by = state[o + 5];
		float sa = space.a, sb = space.b, sc = space.c, sd = space.d, slotDet = sa * sd - sb * sc, id = 1 / slotDet;
		float dx = bx - space.worldX, dy = by - space.worldY;
		float tx = (sd * dx - sb * dy) * id, ty = (sa * dy - sc * dx) * id;
		float ma, mb, mc, md, qa, qb, qc, qd, na, nb, nc, nd;
		if (!style.local && (style instanceof Stroke || style.feather != null)) {
			ma = ba;
			mb = bb;
			mc = bc;
			md = bd;
			axes(ma, mb, mc, md, slotDet < 0 ? -1 : 1);
			float ux = frameUX, uy = frameUY, vx = frameVX, vy = frameVY;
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
			axes(ma, mb, mc, md, 1);
			float ux = frameUX, uy = frameUY, vx = frameVX, vy = frameVY;
			qa = sa * ux + sb * uy;
			qb = sa * vx + sb * vy;
			qc = sc * ux + sd * uy;
			qd = sc * vx + sd * vy;
			na = ux;
			nb = uy;
			nc = vx;
			nd = vy;
		}
		Space bin = rigidSpace.set(qa, qb, qc, qd, bx, by, binner.pixelsPerUnit, binner.padScale);
		if (bin.degenerate) return;
		float ux = frameUX, uy = frameUY, vx = frameVX, vy = frameVY;
		float s0 = ux * ma + uy * mc, s1 = ux * mb + uy * md, s2 = vx * ma + vy * mc, s3 = vx * mb + vy * md;
		float[] s = rigidS, bounds = shape.getStyleBounds(style), hull = rigidHull;
		s[0] = s0;
		s[1] = s1;
		s[2] = s2;
		s[3] = s3;
		float minX = bounds[0], minY = bounds[1], maxX = bounds[2], maxY = bounds[3];
		float ax = s0 * minX, bx1 = s0 * maxX, ay = s1 * minY, by1 = s1 * maxY;
		float cx = s2 * minX, dx1 = s2 * maxX, cy = s3 * minY, dy1 = s3 * maxY;
		hull[0] = Math.min(ax, bx1) + Math.min(ay, by1);
		hull[1] = Math.min(cx, dx1) + Math.min(cy, dy1);
		hull[2] = Math.max(ax, bx1) + Math.max(ay, by1);
		hull[3] = Math.max(cx, dx1) + Math.max(cy, dy1);
		float[] binPoints = rigidBin = size(rigidBin, shape.getWorldVerticesLength()), anchors = this.anchors;
		Feather feather = style.feather;
		for (int i = 0; i < 3; i++) {
			int p, end;
			if (i == 0) {
				if (feather == null) continue;
				p = feather.anchor;
				end = p + 4;
			} else {
				Paint paint = i == 1 ? style.gradient : style.texture;
				if (paint == null) continue;
				p = paint.anchor;
				end = p + Painter.anchorLength(paint.type);
			}
			for (; p < end; p += 2) {
				float x = anchors[p] - tx, y = anchors[p + 1] - ty;
				binPoints[p] = na * x + nb * y;
				binPoints[p + 1] = nc * x + nd * y;
			}
		}
		rigid = rigidPending = true;
		int[] contours = entryContours;
		int controlLength = entryControlLength;
		entryContours = shape.contours;
		entryControlLength = shape.controlLength;
		this.anchors = binPoints;
		compileStyle(shape, style, styleIndex, binPoints, block, shapeCaches, bin, r, g, b, a);
		entryContours = contours;
		entryControlLength = controlLength;
		this.anchors = anchors;
		rigid = rigidPending = false;
	}

	void fillRigid (ShapeAttachment shape, @Null int[] list, float[] points) {
		rigidPending = false;
		float[] vertices = shape.getVertices(), s = rigidS;
		float a = s[0], b = s[1], c = s[2], d = s[3];
		int[] contours = shape.contours, offsets = shape.getWeightedOffsets();
		int contourCount = contours.length, controlLength = shape.controlLength;
		for (int ci = 0, cn = list == null ? contourCount : list.length; ci < cn; ci++) {
			int contour = list == null ? ci : list[ci];
			for (int i = contours[contour] >> 1, v = offsets[(contour << 1) + 1],
				n = contour + 1 < contourCount ? contours[contour + 1] >> 1 : controlLength; i < n; i += 2, v += 3) {
				float x = vertices[v], y = vertices[v + 1];
				points[i] = a * x + b * y;
				points[i + 1] = c * x + d * y;
			}
		}
	}

	int rigidExtras () {
		float[] s = rigidS;
		return stretchExtras(s[0], s[1], s[2], s[3]);
	}

	int worldExtras () {
		TransformSink t = strokeTransform;
		return stretchExtras(t.a, t.b, t.c, t.d);
	}

	private int stretchExtras (float a, float b, float c, float d) {
		float[] tolerance = cacheTolerance;
		float noise = 1e-5f * (Math.abs(a) + Math.abs(d));
		tolerance[0] = a;
		tolerance[1] = Math.abs(b) < noise ? 0 : b;
		tolerance[2] = Math.abs(c) < noise ? 0 : c;
		tolerance[3] = d;
		return 4;
	}

	private float[] listBounds (ShapeAttachment shape, Style style, int[] list, boolean cacheable) {
		if (cacheable) return shape.getStyleBounds(style);
		contourUnion(contourHulls, list, list.length, styleBounds, 0);
		return styleBounds;
	}

	boolean visible (boolean world, Space bone, float pad, @Null Feather outer, float featherStrength) {
		float[] hull = styleHull;
		float minX = hull[0], minY = hull[1], maxX = hull[2], maxY = hull[3];
		if (minX > maxX) return false;
		if (world) {
			TransformSink t = strokeTransform;
			float ax = t.a * minX, bx = t.a * maxX, ay = t.b * minY, by = t.b * maxY;
			float cx = t.c * minX, dx = t.c * maxX, cy = t.d * minY, dy = t.d * maxY;
			minX = Math.min(ax, bx) + Math.min(ay, by) + t.tx;
			maxX = Math.max(ax, bx) + Math.max(ay, by) + t.tx;
			minY = Math.min(cx, dx) + Math.min(cy, dy) + t.ty;
			maxY = Math.max(cx, dx) + Math.max(cy, dy) + t.ty;
		}
		if (outer != null) {
			int p = outer.anchor;
			float[] anchors = this.anchors;
			float offX = anchors[p + 2] - anchors[p], offY = anchors[p + 3] - anchors[p + 1];
			if (world) {
				TransformSink t = strokeTransform;
				float x = t.a * offX + t.b * offY;
				offY = t.c * offX + t.d * offY;
				offX = x;
			}
			minX += offX - featherStrength;
			maxX += offX + featherStrength;
			minY += offY - featherStrength;
			maxY += offY + featherStrength;
		}
		float[] reach = visibleBounds;
		reach[0] = minX -= pad;
		reach[1] = minY -= pad;
		reach[2] = maxX += pad;
		reach[3] = maxY += pad;
		float padX = bone.aaPadX, padY = bone.aaPadY;
		return !binner.culled(bone.a, bone.b, bone.c, bone.d, bone.worldX, bone.worldY, minX - padX, minY - padY, maxX + padX,
			maxY + padY);
	}

	void updateStrokeSpace (Space bone) {
		float det = bone.a * bone.d - bone.b * bone.c;
		axes(bone.a, bone.b, bone.c, bone.d, det < 0 ? -1 : 1);
		float ux = frameUX, uy = frameUY, vx = frameVX, vy = frameVY;
		strokeTransform.set( //
			ux * bone.a + uy * bone.c, //
			ux * bone.b + uy * bone.d, //
			vx * bone.a + vy * bone.c, //
			vx * bone.b + vy * bone.d, 0, 0);
		strokeSpace.set(ux, vx, uy, vy, bone.worldX, bone.worldY, binner.pixelsPerUnit, binner.padScale);
	}

	private void axes (float a, float b, float c, float d, float sign) {
		float len = (float)Math.sqrt(a * a + c * c);
		if (len > E6) {
			float ux = a / len, uy = c / len;
			frameUX = ux;
			frameUY = uy;
			frameVX = -sign * uy;
			frameVY = sign * ux;
		} else {
			len = (float)Math.sqrt(b * b + d * d);
			if (len > E6) {
				float vx = b / len, vy = d / len;
				frameVX = vx;
				frameVY = vy;
				frameUX = sign * vy;
				frameUY = -sign * vx;
			} else {
				frameUX = 1;
				frameUY = 0;
				frameVX = 0;
				frameVY = sign;
			}
		}
	}

	// The feather offset isn't keyed: outer replays slide, inner replays gate on capacity.
	long styleKey (ShapeAttachment shape, Style style, @Null Stroke stroke, float[] block, @Null Feather feather,
		float featherStrength, float width, float miterLimit) {

		long key = hashInt(shape.getVersion(), stroke == null ? 1 : 2);
		if (style.contours != null) key = hashLong(key, style.contoursHash);
		if (style.bone >= 0) key = hashInt(key, style.bone);
		Trim trim = style.trim;
		if (trim != null) {
			key = hash(key, block[style.blockTrim]);
			key = hash(key, block[style.blockTrim + 1]);
			key = hash(key, block[style.blockTrim + 2]);
			key = hashInt(key, trim.sequential ? 1 : 0);
		}
		if (feather != null) {
			if (feather.inner && !featherJob)
				key = hashInt(key, 1);
			else if (!paths) // Path captures don't depend on outer feathers.
				key = hash(key, featherStrength);
		}
		if (stroke != null) {
			key = hash(key, width);
			key = hash(key, miterLimit);
			key = hashInt(key, stroke.join.ordinal() * 64 + stroke.cap.ordinal() * 8 + stroke.align.ordinal());
			Dash dash = stroke.dash;
			if (dash != null) {
				for (int i = 0, n = dash.pattern.length + 1; i < n; i++)
					key = hash(key, block[stroke.blockDash + i]);
				key = hashInt(key, dash.fit ? 1 : 0);
			}
			Taper taper = stroke.taper;
			if (taper != null) {
				for (int i = stroke.blockTaper, n = i + Stroke.TAPER_END_EASE + 1; i < n; i++)
					key = hash(key, block[i]);
				key = hashInt(key, taper.relative ? 1 : 0);
			}
		}
		return key;
	}

	/** Returns a matching entry, an entry to capture, or null to bin uncached.
	 * @param sharedCaptures The shared bin cache's captures for the style, read only.
	 * @param reach Inner feather reach, or -1. */
	@Null
	BinCacheEntry select (BinCacheEntry[] entries, @Null BinCapture[] sharedCaptures, long key, Space bone, int extras,
		float reach) {
		boolean rotated = binner.rotated;
		float[] tolerance = cacheTolerance;
		int count = cacheToleranceCount = tolerance(bone, extras);
		long use = ++cacheUses, frame = cacheFrame;
		BinCacheEntry lru = null;
		boolean shared = false;
		for (int i = 0, n = entries.length; i < n; i++) {
			BinCacheEntry entry = entries[i];
			if (entry == null) {
				lru = entries[i] = new BinCacheEntry();
				break;
			}
			BinCapture capture = entry.capture;
			if (capture.matches(key, rotated, tolerance, count, extras) && (reach < 0 || !entry.usable() || capture.covers(reach))) {
				// Shared, unless the first use was by a compile a plan cut discarded.
				if (entry.used > frame && (entry.used <= abortedFrom || entry.used > abortedTo)) entry.shared = use;
				entry.used = use;
				// Retries a failure for smaller data pages.
				if (entry.failed && !entry.failedTransient && entry.failedFloats < binner.maxDataFloats) entry.failed = false;
				if (sharedCaptures != null && !capture.valid) {
					BinCapture found = find(sharedCaptures, key, rotated, tolerance, count, extras, reach);
					if (found != null) {
						if (found.valid) {
							freeCapture(capture); // Invalid captures are never published.
							entry.adopt(found);
						} else if (found.failed(binner.maxDataFloats)) {
							entry.failed = true;
							entry.failedFloats = found.failedFloats;
						} else if (entry.failedTransient) entry.failed = false;
					}
				}
				return entry;
			}
			if (entry.shared > cachePrevFrame) shared = true;
			if (entry.used <= frame && (lru == null || entry.used < lru.used)) lru = entry;
		}
		if (sharedCaptures != null) {
			BinCapture found = find(sharedCaptures, key, rotated, tolerance, count, extras, reach);
			if (found != null) {
				if (lru == null) return null;
				lru.used = use;
				if (found.valid) {
					if (!lru.capture.published) freeCapture(lru.capture);
					lru.adopt(found);
				} else {
					arm(lru, key, rotated, tolerance, count);
					if (found.failed(binner.maxDataFloats)) {
						lru.failed = true;
						lru.failedFloats = found.failedFloats;
					}
				}
				return lru;
			}
			if (!shared) shared = sharedStyle(sharedCaptures);
		}
		if (lru == null) return null;
		arm(lru, key, rotated, tolerance, count);
		lru.used = use;
		return shared ? lru : null;
	}

	private void arm (BinCacheEntry entry, long key, boolean rotated, float[] tolerance, int count) {
		if (entry.capture.published) entry.capture = obtainCapture();
		entry.arm(key, rotated, tolerance, count);
	}

	@Null
	private BinCapture find (BinCapture[] sharedCaptures, long key, boolean rotated, float[] tolerance, int count, int extras,
		float reach) {
		for (int i = 0, n = sharedCaptures.length; i < n; i++) {
			BinCapture capture = sharedCaptures[i];
			if (capture != null && capture.matches(key, rotated, tolerance, count, extras)
				&& (reach < 0 || !capture.valid || capture.covers(reach))) return capture;
		}
		return null;
	}

	private boolean sharedStyle (BinCapture[] sharedCaptures) {
		int frame = binCache.mergeFrame;
		for (int i = 0, n = sharedCaptures.length; i < n; i++) {
			BinCapture capture = sharedCaptures[i];
			if (capture != null && capture.sharedFrame == frame) return true;
		}
		return false;
	}

	@Null
	BinCapture[] sharedCaptures (ShapeCaches shapeCaches, boolean feather, int index) {
		BinCache binCache = this.binCache;
		if (binCache == null) return null;
		SharedShape sharedShape = shapeCaches.sharedShape;
		if (sharedShape == null) {
			sharedShape = binCache.shapes.get(shapeCaches.shape);
			if (sharedShape == null) return null;
			shapeCaches.sharedShape = sharedShape;
		}
		BinCapture[][] styles = feather ? sharedShape.feathers : sharedShape.styles;
		return index < styles.length ? styles[index] : null;
	}

	BinCapture obtainCapture () {
		return freeCaptures.size > 0 ? freeCaptures.pop() : new BinCapture();
	}

	/** Recycles a private capture no entry references. */
	void freeCapture (BinCapture capture) {
		if (freeCaptures.size >= BinCache.COMPILER_FREE) return;
		capture.reset();
		freeCaptures.add(capture);
	}

	private void freePrivate (ShapeCaches shapeCaches) {
		freePrivate(shapeCaches.styles);
		freePrivate(shapeCaches.feathers);
	}

	private void freePrivate (BinCacheEntry[][] styles) {
		for (BinCacheEntry[] entries : styles) {
			if (entries == null) continue;
			for (BinCacheEntry entry : entries) {
				if (entry == null) break;
				if (!entry.capture.published) freeCapture(entry.capture);
			}
		}
	}

	/** @param span True when {@link #beginStyle(boolean, boolean, boolean)} follows, so a hit reserves the span record it may
	 *           write. */
	int prepareCache (boolean cacheable, @Null BinCacheEntry cache, int recordFloats, boolean span, float r, float g, float b,
		float a) {
		if (cache != null && cache.usable() && reserveHit(cache, recordFloats, span, r, g, b, a)) return CACHE_HIT;
		if (!reserve()) return CACHE_DROP;
		if (RENDER_METRICS) {
			if (cacheable)
				metrics.cacheMisses++;
			else
				metrics.dynamicStyles++;
		}
		if (cache == null) return CACHE_BIN;
		// Preserve a valid capture when this plan exhausts pages.
		return cache.failed || cache.capture.valid ? CACHE_BIN : CACHE_CAPTURE;
	}

	float captureCapacity (BinCacheEntry cache, float reach) {
		if (reach < 0) return -1;
		return cache.capture.capacity = reach * FEATHER_HEADROOM;
	}

	private int tolerance (Space bone, int extras) {
		cacheTolerance[extras] = bone.aaPadX;
		cacheTolerance[extras + 1] = bone.aaPadY;
		cacheTolerance[extras + 2] = bone.pixelSize;
		cacheTolerance[extras + 3] = bone.padScale; // The pads include it, binning reads them unscaled too.
		cacheTolerance[extras + 4] = VECTOR_CONTOUR_DROP * bone.pixelSize * binner.dropScale;
		return extras + 5;
	}

	ShapeCaches shapeCaches (ShapeAttachment shape) {
		ShapeCaches shapeCaches = caches.get(shape);
		if (shapeCaches == null) {
			shapeCaches = new ShapeCaches(shape);
			caches.put(shape, shapeCaches);
		}
		shapeCaches.lastUsed = frameId;
		if (binCache != null && !shapeCaches.touched) {
			shapeCaches.touched = true;
			touched.add(shapeCaches);
		}
		return shapeCaches;
	}

	static @Null Paint gradient (Style style) {
		Paint gradient = style.gradient;
		return gradient != null && gradient.stops.length == 0 ? null : gradient;
	}

	static TextureRegion region (Style style, Paint texture, float[] block) {
		TextureRegion[] regions = texture.sequence.getRegions();
		return regions[Math.min(Math.max((int)block[style.blockTexture + Style.TEXTURE_SEQUENCE], 0), regions.length - 1)];
	}

	/** The view's maximum over minimum scale, 1 within rounding of uniform. Capped: pads of nearly edge-on views would cover the
	 * plane. */
	static float padScale (float max, float min) {
		float ratio = max / min;
		return ratio < 1.001f ? 1 : Math.min(ratio, 16);
	}

	static class ShapeCaches {
		final ShapeAttachment shape;
		BinCacheEntry[][] styles = {}, feathers = {};
		int lastUsed;
		boolean touched;
		@Null SharedShape sharedShape;

		ShapeCaches (ShapeAttachment shape) {
			this.shape = shape;
		}

		BinCacheEntry[] style (int index) {
			if (styles.length <= index) styles = grow(styles, index);
			BinCacheEntry[] entries = styles[index];
			if (entries == null) styles[index] = entries = new BinCacheEntry[VECTOR_CACHE_ENTRIES];
			return entries;
		}

		BinCacheEntry[] feather (int index) {
			if (feathers.length <= index) feathers = grow(feathers, index);
			BinCacheEntry[] entries = feathers[index];
			if (entries == null) feathers[index] = entries = new BinCacheEntry[VECTOR_CACHE_ENTRIES];
			return entries;
		}

		long bytes () {
			return bytes(styles) + bytes(feathers);
		}

		static private BinCacheEntry[][] grow (BinCacheEntry[][] entries, int index) {
			BinCacheEntry[][] grown = new BinCacheEntry[index + 1][];
			System.arraycopy(entries, 0, grown, 0, entries.length);
			return grown;
		}

		static private long bytes (BinCacheEntry[][] entries) {
			long bytes = 0;
			for (BinCacheEntry[] style : entries) {
				if (style == null) continue;
				for (BinCacheEntry cache : style) {
					if (cache == null) break;
					if (!cache.capture.published) bytes += cache.capture.bytes();
				}
			}
			return bytes;
		}
	}

	static private class FillBuffer extends Sink {
		float[] points = emptyf;
		int[] contours = emptyi;
		int size, count;

		void moveTo (float x, float y) {
			int i = size, c = count;
			if (points.length < i + 2) points = grow(points, i, 2);
			if (contours.length < c + 1) contours = grow(contours, c, 1);
			contours[c] = i << 1;
			count = c + 1;
			points[i] = x;
			points[i + 1] = y;
			size = i + 2;
		}

		void curveTo (float cx, float cy, float x, float y) {
			int i = size;
			float[] items = points;
			if (items.length < i + 4) points = items = grow(items, i, 4);
			items[i] = cx;
			items[i + 1] = cy;
			items[i + 2] = x;
			items[i + 3] = y;
			size = i + 4;
		}

		void close () {
		}

		void end () {
		}
	}
}
