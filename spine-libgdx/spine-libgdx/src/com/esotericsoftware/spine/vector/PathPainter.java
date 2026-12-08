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

import static com.esotericsoftware.spine.utils.SpineUtils.*;
import static com.esotericsoftware.spine.vector.ShapeCompiler.*;

import com.badlogic.gdx.graphics.g2d.TextureRegion;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.render.CommandWriter;
import com.esotericsoftware.spine.render.RenderCommands;
import com.esotericsoftware.spine.vector.Paint.Tile;

/** Writes paint and feather records into the values for {@link PathEmitter} in bin space, which the fill maps to world. */
class PathPainter extends Painter {
	/** The paint space to world 2x3, after a paint's kind. */
	static final int MATRIX = 1, MATRIX_SIZE = 6;
	/** The most bin units a linear offset translates the 2x3, for float precision. The rest moves the points. */
	static final float MAX_TRANSLATION = 65536;

	CommandWriter out;
	/** The last IMAGE paint's texture as {@code ~object}. */
	int texture = RenderCommands.NONE;
	/** The IMAGE paint chained to the last gradient. */
	int image = -1;

	private final float[] stops = new float[MAX_GRADIENT_STOPS * 5], doubled = new float[MAX_GRADIENT_STOPS * 10],
		ramp = new float[RenderCommands.MAX_PAINT_STOPS * 5];
	private int stopCount, rampCount, rampTile;

	PathPainter (Binner binner) {
		super(binner);
	}

	int chain (int gradient, int texture) {
		image = texture;
		float[] v = out.values;
		int i = texture + MATRIX + MATRIX_SIZE + 12; // The gradient's stops carry the dark path's style color.
		v[i] = 1;
		v[i + 1] = 1;
		v[i + 2] = 1;
		v[i + 3] = 1;
		return gradient;
	}

	int paint (Paint paint, @Null TextureRegion region, float[] points, int p, float[] block, int blockPaint) {
		Binner binner = this.binner;
		CommandWriter out = this.out;
		float ax = points[p], ay = points[p + 1];
		int o;
		switch (paint.type) {
		case linear -> {
			float dx = points[p + 2] - ax, dy = points[p + 3] - ay;
			float offset = offset(block[blockPaint + Style.GRADIENT_OFFSET], paint.tile), fold = offset;
			float limit = 2 + MAX_TRANSLATION / (float)Math.sqrt(dx * dx + dy * dy);
			if (Math.abs(offset) > limit) fold = Math.copySign(limit, offset);
			o = begin(out, RenderCommands.PAINT_LINEAR, 4);
			float[] v = out.values;
			v[o + MATRIX + 4] = fold * dx;
			v[o + MATRIX + 5] = fold * dy;
			float bx = points[p + 2], by = points[p + 3];
			if (fold != offset) {
				float rest = offset - fold, rx = rest * dx, ry = rest * dy;
				ax += rx;
				ay += ry;
				bx += rx;
				by += ry;
			}
			int i = o + MATRIX + MATRIX_SIZE;
			v[i] = ax;
			v[i + 1] = ay;
			v[i + 2] = bx;
			v[i + 3] = by;
			stops(out, paint, block, blockPaint, true);
		}
		case radial -> {
			float dx = points[p + 2] - ax, dy = points[p + 3] - ay;
			o = radial(out, ax, ay, (float)Math.sqrt(dx * dx + dy * dy), paint, block, blockPaint);
		}
		case focalRadial -> {
			float dx = points[p + 2] - ax, dy = points[p + 3] - ay;
			float radius = (float)Math.sqrt(dx * dx + dy * dy);
			float fx = points[p + 4], fy = points[p + 5];
			if (!(radius > E30) || (fx == ax && fy == ay)) {
				o = radial(out, ax, ay, radius, paint, block, blockPaint);
				break;
			}
			float ex = (ax - fx) / radius, ey = (ay - fy) / radius, e2 = ex * ex + ey * ey;
			if (e2 > 1 - E4) {
				float s = (float)Math.sqrt((1 - E4) / e2);
				fx = ax - ex * s * radius;
				fy = ay - ey * s * radius;
			}
			float scale = ramp(paint, block, blockPaint);
			if (!(radius * scale > E30)) { // Offset past -1: degenerate.
				o = begin(out, RenderCommands.PAINT_RADIAL, 3);
				float[] v = out.values;
				int i = o + MATRIX + MATRIX_SIZE;
				v[i] = ax;
				v[i + 1] = ay;
				v[i + 2] = 0;
			} else {
				o = begin(out, RenderCommands.PAINT_FOCAL, 5);
				float[] v = out.values;
				int i = o + MATRIX + MATRIX_SIZE;
				v[i] = fx + (ax - fx) * scale;
				v[i + 1] = fy + (ay - fy) * scale;
				v[i + 2] = radius * scale;
				v[i + 3] = fx;
				v[i + 4] = fy;
			}
			writeRamp(out);
		}
		case conic -> {
			float turn = offset(block[blockPaint + Style.GRADIENT_OFFSET], Tile.repeat) * PI2;
			o = begin(out, RenderCommands.PAINT_CONIC, 4);
			float[] v = out.values;
			if (turn != 0) {
				float cos = cos(turn), sin = sin(turn);
				int m = o + MATRIX;
				v[m] = cos;
				v[m + 1] = -sin;
				v[m + 2] = sin;
				v[m + 3] = cos;
				v[m + 4] = ax - cos * ax + sin * ay;
				v[m + 5] = ay - sin * ax - cos * ay;
			}
			int i = o + MATRIX + MATRIX_SIZE;
			v[i] = ax;
			v[i + 1] = ay;
			v[i + 2] = points[p + 2] - ax;
			v[i + 3] = points[p + 3] - ay;
			stops(out, paint, block, blockPaint, false);
		}
		default -> { // texture
			float a = points[p + 2] - ax, c = points[p + 3] - ay;
			float b = points[p + 4] - ax, d = points[p + 5] - ay;
			float det = a * d - b * c, invDet = Math.abs(det) > E30 ? 1 / det : 0;
			float ia = d * invDet, ib = -b * invDet, ic = -c * invDet, id = a * invDet;
			float s0 = region.getU(), s1 = region.getU2(); // V flipped: shape space is y-up, region v is the image top.
			int tileS = paint.tileX.ordinal(), tileT = paint.tileY.ordinal();
			float s = offset(block[blockPaint + Style.TEXTURE_OFFSET_X], paint.tileX);
			float t = offset(block[blockPaint + Style.TEXTURE_OFFSET_Y], paint.tileY);
			if (rotated(region)) {
				float temp = ia;
				ia = ic;
				ic = temp;
				temp = ib;
				ib = id;
				id = temp;
				s0 = s1;
				s1 = region.getU();
				tileS = tileT;
				tileT = paint.tileX.ordinal();
				temp = s;
				s = t;
				t = temp;
			}
			o = begin(out, RenderCommands.PAINT_IMAGE, 16);
			float[] v = out.values;
			int i = o + MATRIX + MATRIX_SIZE;
			v[i] = ia;
			v[i + 1] = ib;
			v[i + 2] = ic;
			v[i + 3] = id;
			v[i + 4] = -ia * ax - ib * ay - s;
			v[i + 5] = -ic * ax - id * ay - t;
			v[i + 6] = s0;
			v[i + 7] = region.getV2();
			v[i + 8] = s1;
			v[i + 9] = region.getV();
			v[i + 10] = tileS;
			v[i + 11] = tileT;
			if (binner.hasDark) {
				v[i + 12] = binner.styleR;
				v[i + 13] = binner.styleG;
				v[i + 14] = binner.styleB;
				v[i + 15] = binner.styleA;
			} else {
				v[i + 12] = 1;
				v[i + 13] = 1;
				v[i + 14] = 1;
				v[i + 15] = 1;
			}
			texture = ~out.object(region.getTexture());
		}
		}
		return o;
	}

	private int radial (CommandWriter out, float cx, float cy, float radius, Paint paint, float[] block, int blockPaint) {
		float scale = ramp(paint, block, blockPaint);
		int o = begin(out, RenderCommands.PAINT_RADIAL, 3);
		float[] v = out.values;
		int i = o + MATRIX + MATRIX_SIZE;
		v[i] = cx;
		v[i + 1] = cy;
		v[i + 2] = radius * scale;
		writeRamp(out);
		return o;
	}

	private void stops (CommandWriter out, Paint paint, float[] block, int blockPaint, boolean tile) {
		limitStops(paint, block, blockPaint);
		int count = stopCount;
		int o = out.values((tile ? 2 : 1) + count * 5);
		float[] v = out.values;
		if (tile) v[o++] = paint.tile.ordinal();
		v[o++] = count;
		System.arraycopy(stops, 0, v, o, count * 5);
	}

	private void limitStops (Paint paint, float[] block, int blockPaint) {
		Binner binner = this.binner;
		float[] stops = this.stops;
		int count = stopCount(paint);
		float sr = 1, sg = 1, sb = 1, sa = 1;
		if (binner.hasDark) {
			sr = binner.styleR;
			sg = binner.styleG;
			sb = binner.styleB;
			sa = binner.styleA;
		}
		float position = 0;
		for (int i = 0, s = 0; i < count; i++, s += 5) {
			int b = blockPaint + Style.GRADIENT_STOPS + i * 5;
			position = Math.max(unit(block[b]), position);
			stops[s] = position;
			stops[s + 1] = unit(block[b + 1]) * sr;
			stops[s + 2] = unit(block[b + 2]) * sg;
			stops[s + 3] = unit(block[b + 3]) * sb;
			stops[s + 4] = unit(block[b + 4]) * sa;
		}
		stopCount = count;
	}

	/** Rewrites a radial or focal ramp for its offset into {@link #ramp}, returning the scale for the end circle. Inserted stops
	 * interpolate straight colors, as canvases do. */
	private float ramp (Paint paint, float[] block, int blockPaint) {
		limitStops(paint, block, blockPaint);
		float[] stops = this.stops, ramp = this.ramp;
		int n = stopCount;
		Tile tile = paint.tile;
		float offset = offset(block[blockPaint + Style.GRADIENT_OFFSET], tile);
		rampTile = tile.ordinal();
		if (offset == 0) {
			System.arraycopy(stops, 0, ramp, 0, n * 5);
			rampCount = n;
			return 1;
		}
		rampCount = 0;
		switch (tile) {
		case clamp, none -> {
			if (offset <= -1) {
				System.arraycopy(stops, 0, ramp, 0, n * 5);
				rampCount = n;
				return 0;
			}
			float scale = 1 + offset, inverse = 1 / scale;
			if (offset > 0) {
				if (tile == Tile.none) { // The hole.
					float hole = offset * inverse;
					add(hole, stops[1], stops[2], stops[3], 0);
					add(hole, stops[1], stops[2], stops[3], stops[4]);
				}
				for (int i = 0; i < n; i++)
					add((stops[i * 5] + offset) * inverse, stops, i * 5);
			} else {
				addColor(0, -offset, true);
				for (int i = 0; i < n; i++)
					if (stops[i * 5] > -offset) add((stops[i * 5] + offset) * inverse, stops, i * 5);
			}
			return scale;
		}
		case repeat -> {
			rotate(stops, n, offset, true);
			return 1;
		}
		default -> { // reflect
			float[] doubled = this.doubled;
			for (int i = 0; i < n; i++) {
				int s = i * 5, d = (n * 2 - 1 - i) * 5;
				System.arraycopy(stops, s, doubled, s, 5);
				doubled[s] = stops[s] * 0.5f;
				System.arraycopy(stops, s, doubled, d, 5);
				doubled[d] = 1 - stops[s] * 0.5f;
			}
			rampTile = Tile.repeat.ordinal();
			rotate(doubled, n * 2, offset * 0.5f, false);
			return 2;
		}
		}
	}

	/** The offset is 0 to 1 exclusive. Without a seam the ramp's end colors match. */
	private void rotate (float[] stops, int n, float offset, boolean seam) {
		float start = 1 - offset;
		addColor(stops, n, 0, start, true);
		for (int i = 0; i < n; i++)
			if (stops[i * 5] > start) add(stops[i * 5] - start, stops, i * 5);
		if (seam) { // The last color, then the first, where the ramp wraps.
			int last = (n - 1) * 5;
			if (stops[last] < 1) add(offset, stops, last);
			if (stops[0] > 0) add(offset, stops, 0);
		}
		for (int i = 0; i < n; i++)
			if (stops[i * 5] < start) add(stops[i * 5] + offset, stops, i * 5);
		addColor(stops, n, 1, start, false);
	}

	/** Adds a stop of the source ramp's color at t, from the right (after a hard step there) or the left. */
	private void addColor (float position, float t, boolean right) {
		addColor(stops, stopCount, position, t, right);
	}

	private void addColor (float[] stops, int n, float position, float t, boolean right) {
		int j = 0;
		while (j < n && (right ? stops[j * 5] <= t : stops[j * 5] < t))
			j++;
		if (j == 0 || j == n) {
			add(position, stops, j == 0 ? 0 : (n - 1) * 5);
			return;
		}
		int a = (j - 1) * 5, b = j * 5;
		float f = (t - stops[a]) / (stops[b] - stops[a]);
		add(position, stops[a + 1] + (stops[b + 1] - stops[a + 1]) * f, stops[a + 2] + (stops[b + 2] - stops[a + 2]) * f,
			stops[a + 3] + (stops[b + 3] - stops[a + 3]) * f, stops[a + 4] + (stops[b + 4] - stops[a + 4]) * f);
	}

	private void add (float position, float[] stops, int s) {
		add(position, stops[s + 1], stops[s + 2], stops[s + 3], stops[s + 4]);
	}

	/** Float error can put a position outside 0 to 1 or before the last stop. */
	private void add (float position, float r, float g, float b, float a) {
		float[] ramp = this.ramp;
		int o = rampCount++ * 5;
		position = unit(position);
		if (o > 0 && position < ramp[o - 5]) position = ramp[o - 5];
		ramp[o] = position;
		ramp[o + 1] = r;
		ramp[o + 2] = g;
		ramp[o + 3] = b;
		ramp[o + 4] = a;
	}

	private void writeRamp (CommandWriter out) {
		int count = rampCount;
		int o = out.values(2 + count * 5);
		float[] v = out.values;
		v[o] = rampTile;
		v[o + 1] = count;
		System.arraycopy(ramp, 0, v, o + 2, count * 5);
	}

	int featherAnchored (float[] points, int p, float strength, boolean inner) {
		CommandWriter out = this.out;
		int o = out.values(4);
		float[] v = out.values;
		v[o] = strength;
		v[o + 1] = points[p + 2] - points[p];
		v[o + 2] = points[p + 3] - points[p + 1];
		v[o + 3] = inner ? 1 : 0;
		return o;
	}

	int feather (float strength, float binX, float binY) {
		throw new IllegalStateException("Path feathers don't slide.");
	}

	static private int begin (CommandWriter out, int kind, int geometry) {
		int o = out.values(1 + MATRIX_SIZE + geometry);
		float[] v = out.values;
		v[o] = kind;
		v[o + MATRIX] = 1;
		v[o + MATRIX + 1] = 0;
		v[o + MATRIX + 2] = 0;
		v[o + MATRIX + 3] = 1;
		v[o + MATRIX + 4] = 0;
		v[o + MATRIX + 5] = 0;
		return o;
	}
}
