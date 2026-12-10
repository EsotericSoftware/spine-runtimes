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

import com.esotericsoftware.spine.vector.Paint.Tile;

/** Writes paint and feather records into the data page, in bin space, for the vector shader. */
class SlabPainter extends Painter {
	/** A record's second texel links the record multiplying it, by texel offset: a gradient's w, a texture's x / 16, above the
	 * tiles. A feather page record's x is 16 when inverted (inner). */
	static final int RECORD_LINEAR = 0, RECORD_RADIAL = 1, RECORD_FOCAL = 2, RECORD_CONIC = 3, RECORD_TEXTURE = 4,
		RECORD_FEATHER = 5, RECORD_FEATHER_WINDOW = 6;
	static final int TEXTURE_FLOATS = 12;

	SlabPainter (Binner binner) {
		super(binner);
	}

	int paint (Paint paint, @Null TextureRegion region, float[] points, int anchor, float[] block, int blockPaint) {
		int p = anchor;
		float ax = points[p], ay = points[p + 1];
		return switch (paint.type) {
		case linear -> {
			float dx = points[p + 2] - ax, dy = points[p + 3] - ay, len2 = dx * dx + dy * dy;
			float invLen2 = len2 > E30 ? 1 / len2 : 0, offset = offset(block[blockPaint + Style.GRADIENT_OFFSET], paint.tile);
			ax += offset * dx;
			ay += offset * dy;
			int texel = binner.record();
			if (binner.rotated)
				binner.addData(ay, -ax, dy * invLen2, -dx * invLen2);
			else
				binner.addData(ax, ay, dx * invLen2, dy * invLen2);
			stops(RECORD_LINEAR, paint, block, blockPaint);
			yield texel;
		}
		case radial -> {
			float dx = points[p + 2] - ax, dy = points[p + 3] - ay;
			yield radial(ax, ay, (float)Math.sqrt(dx * dx + dy * dy), paint, block, blockPaint);
		}
		case focalRadial -> {
			float dx = points[p + 2] - ax, dy = points[p + 3] - ay;
			float radius = (float)Math.sqrt(dx * dx + dy * dy);
			float fx = points[p + 4], fy = points[p + 5];
			if (!(radius > E30) || (fx == ax && fy == ay)) yield radial(ax, ay, radius, paint, block, blockPaint);
			int texel = binner.record();
			float invR = 1 / radius;
			float ex = (ax - fx) * invR, ey = (ay - fy) * invR, e2 = ex * ex + ey * ey;
			if (e2 > 1 - E4) {
				float s = (float)Math.sqrt((1 - E4) / e2);
				ex *= s;
				ey *= s;
				fx = ax - ex * radius;
				fy = ay - ey * radius;
				e2 = 1 - E4;
			}
			float k = 1 - e2, offset = offset(block[blockPaint + Style.GRADIENT_OFFSET], paint.tile);
			if (binner.rotated)
				binner.addData(fy, -fx, invR, offset);
			else
				binner.addData(fx, fy, invR, offset);
			binner.addData(stopCount(paint) - 1, RECORD_FOCAL, paint.tile.ordinal(), 0);
			if (binner.rotated)
				binner.addData(ey, -ex, 1 / k, k);
			else
				binner.addData(ex, ey, 1 / k, k);
			ramp(block, blockPaint + Style.GRADIENT_STOPS, stopCount(paint));
			yield texel;
		}
		case conic -> {
			float dx = points[p + 2] - ax, dy = points[p + 3] - ay;
			float turn = offset(block[blockPaint + Style.GRADIENT_OFFSET], Tile.repeat) * PI2;
			if (turn != 0) {
				float cos = cos(turn), sin = sin(turn), x = dx;
				dx = x * cos - dy * sin;
				dy = x * sin + dy * cos;
			}
			int texel = binner.record();
			if (binner.rotated)
				binner.addData(ay, -ax, dy, -dx);
			else
				binner.addData(ax, ay, dx, dy);
			stops(RECORD_CONIC, paint, block, blockPaint);
			yield texel;
		}
		case texture -> {
			float a = points[p + 2] - ax, c = points[p + 3] - ay;
			float b = points[p + 4] - ax, d = points[p + 5] - ay;
			float tx = ax, ty = ay;
			if (binner.rotated) {
				float ta = a, tb = b, ttx = tx;
				a = c;
				b = d;
				c = -ta;
				d = -tb;
				tx = ty;
				ty = -ttx;
			}
			float det = a * d - b * c, invDet = Math.abs(det) > E30 ? 1 / det : 0;
			float ia = d * invDet, ib = -b * invDet, ic = -c * invDet, id = a * invDet;
			// V flipped: shape space is y-up, region v is the image top.
			float u = region.getU(), v = region.getV2(), du = region.getU2() - u, dv = region.getV() - v;
			int tile = paint.tileX.ordinal() + paint.tileY.ordinal() * 4;
			float s = offset(block[blockPaint + Style.TEXTURE_OFFSET_X], paint.tileX);
			float t = offset(block[blockPaint + Style.TEXTURE_OFFSET_Y], paint.tileY);
			if (rotated(region)) {
				float temp = ia;
				ia = ic;
				ic = temp;
				temp = ib;
				ib = id;
				id = temp;
				u = region.getU2();
				du = -du;
				tile = paint.tileY.ordinal() + paint.tileX.ordinal() * 4;
				temp = s;
				s = t;
				t = temp;
			}
			int texel = binner.record();
			binner.addData2(ia, ib, ic, id, tile, RECORD_TEXTURE, u, v);
			binner.addData(du, dv, -ia * tx - ib * ty - s, -ic * tx - id * ty - t);
			yield texel;
		}
		};
	}

	int chain (int gradient, int texture) {
		binner.data[((gradient + 1) << 2) + 3] = texture - gradient;
		return gradient;
	}

	private int radial (float cx, float cy, float radius, Paint paint, float[] block, int blockPaint) {
		int texel = binner.record();
		float invR = 1 / Math.max(radius, E30), offset = offset(block[blockPaint + Style.GRADIENT_OFFSET], paint.tile);
		if (binner.rotated)
			binner.addData(cy, -cx, invR, offset);
		else
			binner.addData(cx, cy, invR, offset);
		stops(RECORD_RADIAL, paint, block, blockPaint);
		return texel;
	}

	private void stops (int type, Paint paint, float[] block, int blockPaint) {
		int count = stopCount(paint);
		// Conic t is always 0 to 1, where every mode is clamp: none must not fade its seam.
		binner.addData(count - 1, type, type == RECORD_CONIC ? Tile.clamp.ordinal() : paint.tile.ordinal(), 0);
		ramp(block, blockPaint + Style.GRADIENT_STOPS, count);
	}

	private void ramp (float[] block, int index, int count) {
		float position = unit(block[index]), a = unit(block[index + 4]), m = a;
		float r = unit(block[index + 1]) * m, g = unit(block[index + 2]) * m, b = unit(block[index + 3]) * m;
		binner.addData(r, g, b, a);
		for (int i = 1; i < count; i++) {
			int o = index + i * 5;
			float position1 = Math.max(unit(block[o]), position), a1 = unit(block[o + 4]);
			m = a1;
			float r1 = unit(block[o + 1]) * m, g1 = unit(block[o + 2]) * m, b1 = unit(block[o + 3]) * m;
			float span = position1 - position;
			binner.addData2(position, 1 / (span > E6 ? span : E6), 0, 0, //
				r1 - r, g1 - g, b1 - b, a1 - a);
			position = position1;
			r = r1;
			g = g1;
			b = b1;
			a = a1;
		}
	}

	/** Writes a feather page record, mapped by {@link SlabCompiler#resolvePages()}, ending the paint record's chain.
	 * @param paintRecord -1 for none. */
	int featherPage (int paintRecord, boolean inner) {
		Binner binner = this.binner;
		int texel = binner.record();
		binner.addData(0, 0, 0, 0);
		binner.addData2(inner ? 16 : 0, 0, 0, 0, 0, 0, 0, 0);
		if (paintRecord != -1) {
			float[] data = binner.data;
			int record = paintRecord;
			if (data[((record + 1) << 2) + 1] < RECORD_TEXTURE) { // A gradient.
				int link = (record + 1 << 2) + 3;
				if (data[link] == 0) {
					data[link] = texel - record;
					return texel;
				}
				record += (int)data[link];
			}
			data[(record + 1) << 2] += (texel - record) * 16;
		}
		return texel;
	}

	int feather (float strength, float binX, float binY) {
		int texel = binner.record();
		binner.addData(strength, binX, binY, 0);
		return texel;
	}

	int featherAnchored (float[] points, int anchor, float strength, boolean inner) {
		int p = anchor;
		float offsetX = points[p + 2] - points[p], offsetY = points[p + 3] - points[p + 1];
		int texel = binner.record();
		if (binner.rotated)
			binner.addData(strength, offsetY, -offsetX, inner ? 1 : 0);
		else
			binner.addData(strength, offsetX, offsetY, inner ? 1 : 0);
		return texel;
	}

	/** The data floats of the paint's record. */
	static int recordFloats (@Null Paint paint) {
		if (paint == null) return 0;
		if (paint.type == Paint.PaintType.texture) return TEXTURE_FLOATS;
		int texels = stopCount(paint) * 2 + 1;
		if (paint.type == Paint.PaintType.focalRadial) texels++;
		return texels * 4;
	}
}
