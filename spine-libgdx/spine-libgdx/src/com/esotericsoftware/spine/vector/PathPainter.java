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

import static com.esotericsoftware.spine.vector.ShapeCompiler.*;

import com.badlogic.gdx.graphics.g2d.TextureRegion;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.render.CommandWriter;
import com.esotericsoftware.spine.render.RenderCommands;

/** Writes paint and feather records into the values for {@link PathEmitter} in bin space, which the fill maps to world. */
class PathPainter extends Painter {
	/** Floats after a paint's kind for the paint space to world 2x3. */
	static final int MATRIX = 1, MATRIX_SIZE = 6;

	CommandWriter out;
	/** The paint texture of the last IMAGE paint as {@code ~object}, else {@link RenderCommands#NONE}. */
	int texture = RenderCommands.NONE;
	/** The IMAGE paint multiplying the last chained gradient, else -1. */
	int image = -1;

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

	int paint (Paint paint, @Null TextureRegion region, float[] points, int p, float[] block, int stopsOffset) {
		Binner binner = this.binner;
		CommandWriter out = this.out;
		float ax = points[p], ay = points[p + 1];
		int o;
		switch (paint.type) {
		case linear -> {
			o = begin(out, RenderCommands.PAINT_LINEAR, 4);
			float[] v = out.values;
			int i = o + MATRIX + MATRIX_SIZE;
			v[i] = ax;
			v[i + 1] = ay;
			v[i + 2] = points[p + 2];
			v[i + 3] = points[p + 3];
			stops(out, paint, block, stopsOffset, true);
		}
		case radial -> {
			float dx = points[p + 2] - ax, dy = points[p + 3] - ay;
			o = radial(out, ax, ay, (float)Math.sqrt(dx * dx + dy * dy), paint, block, stopsOffset);
		}
		case focalRadial -> {
			float dx = points[p + 2] - ax, dy = points[p + 3] - ay;
			float radius = (float)Math.sqrt(dx * dx + dy * dy);
			float fx = points[p + 4], fy = points[p + 5];
			if (!(radius > E30) || (fx == ax && fy == ay)) {
				o = radial(out, ax, ay, radius, paint, block, stopsOffset);
				break;
			}
			float ex = (ax - fx) / radius, ey = (ay - fy) / radius, e2 = ex * ex + ey * ey;
			if (e2 > 1 - E4) {
				float s = (float)Math.sqrt((1 - E4) / e2);
				fx = ax - ex * s * radius;
				fy = ay - ey * s * radius;
			}
			o = begin(out, RenderCommands.PAINT_FOCAL, 5);
			float[] v = out.values;
			int i = o + MATRIX + MATRIX_SIZE;
			v[i] = ax;
			v[i + 1] = ay;
			v[i + 2] = radius;
			v[i + 3] = fx;
			v[i + 4] = fy;
			stops(out, paint, block, stopsOffset, true);
		}
		case conic -> {
			o = begin(out, RenderCommands.PAINT_CONIC, 4);
			float[] v = out.values;
			int i = o + MATRIX + MATRIX_SIZE;
			v[i] = ax;
			v[i + 1] = ay;
			v[i + 2] = points[p + 2] - ax;
			v[i + 3] = points[p + 3] - ay;
			stops(out, paint, block, stopsOffset, false);
		}
		default -> { // texture
			float a = points[p + 2] - ax, c = points[p + 3] - ay;
			float b = points[p + 4] - ax, d = points[p + 5] - ay;
			float det = a * d - b * c, invDet = Math.abs(det) > E30 ? 1 / det : 0;
			float ia = d * invDet, ib = -b * invDet, ic = -c * invDet, id = a * invDet;
			// V flipped: shape space is y-up, region v is the image top.
			float s0 = region.getU(), s1 = region.getU2();
			int tileS = paint.tileX.ordinal(), tileT = paint.tileY.ordinal();
			if (rotated(region)) { // s is the image's t, along u from u2.
				float t = ia;
				ia = ic;
				ic = t;
				t = ib;
				ib = id;
				id = t;
				s0 = s1;
				s1 = region.getU();
				tileS = tileT;
				tileT = paint.tileX.ordinal();
			}
			o = begin(out, RenderCommands.PAINT_IMAGE, 16);
			float[] v = out.values;
			int i = o + MATRIX + MATRIX_SIZE;
			v[i] = ia;
			v[i + 1] = ib;
			v[i + 2] = ic;
			v[i + 3] = id;
			v[i + 4] = -ia * ax - ib * ay;
			v[i + 5] = -ic * ax - id * ay;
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

	private int radial (CommandWriter out, float cx, float cy, float radius, Paint paint, float[] block, int stopsOffset) {
		int o = begin(out, RenderCommands.PAINT_RADIAL, 3);
		float[] v = out.values;
		int i = o + MATRIX + MATRIX_SIZE;
		v[i] = cx;
		v[i + 1] = cy;
		v[i + 2] = radius;
		stops(out, paint, block, stopsOffset, true);
		return o;
	}

	private void stops (CommandWriter out, Paint paint, float[] block, int offset, boolean tile) {
		Binner binner = this.binner;
		int count = stopCount(paint);
		int o = out.values((tile ? 2 : 1) + count * 5);
		float[] v = out.values;
		if (tile) v[o++] = paint.tile.ordinal();
		v[o++] = count;
		float sr = 1, sg = 1, sb = 1, sa = 1;
		if (binner.hasDark) {
			sr = binner.styleR;
			sg = binner.styleG;
			sb = binner.styleB;
			sa = binner.styleA;
		}
		float position = 0;
		for (int i = 0; i < count; i++, o += 5) {
			int s = offset + i * 5;
			position = Math.max(unit(block[s]), position);
			v[o] = position;
			v[o + 1] = unit(block[s + 1]) * sr;
			v[o + 2] = unit(block[s + 2]) * sg;
			v[o + 3] = unit(block[s + 3]) * sb;
			v[o + 4] = unit(block[s + 4]) * sa;
		}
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
		out.values[o] = kind;
		return o;
	}
}
