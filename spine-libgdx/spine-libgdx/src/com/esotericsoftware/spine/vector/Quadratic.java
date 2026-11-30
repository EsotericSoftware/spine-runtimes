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

import static com.esotericsoftware.spine.render.RenderSettings.*;
import static com.esotericsoftware.spine.vector.ShapeCompiler.*;

class Quadratic {
	static private final float STEP = 1f / VECTOR_ARC_SAMPLES, STEP2 = STEP * STEP;

	/** @param offset Where the samples start in lengths, which must be zero there. */
	static float measure (float x1, float y1, float cx, float cy, float x2, float y2, float[] lengths, int offset) {
		float ex = x2 - x1, ey = y2 - y1, chord2 = ex * ex + ey * ey;
		float mx = cx - (x1 + x2) * 0.5f, my = cy - (y1 + y2) * 0.5f;
		if (mx * mx + my * my <= E8 * chord2) {
			float length = (float)Math.sqrt(chord2), step = length * STEP;
			for (int i = 1; i <= VECTOR_ARC_SAMPLES; i++)
				lengths[offset + i] = step * i;
			return length;
		}
		float ax = x1 - 2 * cx + x2, ay = y1 - 2 * cy + y2;
		float dx = 2 * (cx - x1) * STEP + ax * STEP2, dy = 2 * (cy - y1) * STEP + ay * STEP2;
		float ddx = 2 * ax * STEP2, ddy = 2 * ay * STEP2;
		float px = x1, py = y1, x = x1, y = y1, total = 0;
		for (int i = 1; i < VECTOR_ARC_SAMPLES; i++) {
			x += dx;
			y += dy;
			dx += ddx;
			dy += ddy;
			float lx = x - px, ly = y - py;
			total += (float)Math.sqrt(lx * lx + ly * ly);
			lengths[offset + i] = total;
			px = x;
			py = y;
		}
		float lx = x2 - px, ly = y2 - py;
		total += (float)Math.sqrt(lx * lx + ly * ly);
		lengths[offset + VECTOR_ARC_SAMPLES] = total;
		return total;
	}

	static float length (float x1, float y1, float cx, float cy, float x2, float y2) {
		float ex = x2 - x1, ey = y2 - y1, chord2 = ex * ex + ey * ey;
		float mx = cx - (x1 + x2) * 0.5f, my = cy - (y1 + y2) * 0.5f;
		if (mx * mx + my * my <= E8 * chord2) return (float)Math.sqrt(chord2);
		float ax = x1 - 2 * cx + x2, ay = y1 - 2 * cy + y2;
		float dx = 2 * (cx - x1) * STEP + ax * STEP2, dy = 2 * (cy - y1) * STEP + ay * STEP2;
		float ddx = 2 * ax * STEP2, ddy = 2 * ay * STEP2;
		float px = x1, py = y1, x = x1, y = y1, total = 0;
		for (int i = 1; i < VECTOR_ARC_SAMPLES; i++) {
			x += dx;
			y += dy;
			dx += ddx;
			dy += ddy;
			float lx = x - px, ly = y - py;
			total += (float)Math.sqrt(lx * lx + ly * ly);
			px = x;
			py = y;
		}
		float lx = x2 - px, ly = y2 - py;
		return total + (float)Math.sqrt(lx * lx + ly * ly);
	}

	static float interp (float[] lengths, int offset, int k, float length) {
		float prev = lengths[offset + k - 1], span = lengths[offset + k] - prev;
		return (k - 1 + (span > 0 ? (length - prev) / span : 0)) * STEP;
	}

	static float pieceLength (float x1, float y1, float cx, float cy, float x2, float y2, float t0, float t1) {
		float u0 = 1 - t0, u1 = 1 - t1, a = u0 * u0, b = 2 * u0 * t0, c = t0 * t0;
		float px = a * x1 + b * cx + c * x2, py = a * y1 + b * cy + c * y2;
		float u = u0 * u1, m = u0 * t1 + t0 * u1, t = t0 * t1;
		a = u1 * u1;
		b = 2 * u1 * t1;
		c = t1 * t1;
		return length(px, py, u * x1 + m * cx + t * x2, u * y1 + m * cy + t * y2, a * x1 + b * cx + c * x2,
			a * y1 + b * cy + c * y2);
	}

	/** @param down True to continue the current contour, else it starts one. */
	static boolean piece (Sink output, float x1, float y1, float cx, float cy, float x2, float y2, float t0, float t1,
		boolean down) {
		if (t1 - t0 < E6) return down;
		float u0 = 1 - t0, u1 = 1 - t1;
		if (!down) {
			float a = u0 * u0, b = 2 * u0 * t0, c = t0 * t0;
			output.moveTo(a * x1 + b * cx + c * x2, a * y1 + b * cy + c * y2);
		}
		float u = u0 * u1, m = u0 * t1 + t0 * u1, t = t0 * t1, a = u1 * u1, b = 2 * u1 * t1, c = t1 * t1;
		output.curveTo(u * x1 + m * cx + t * x2, u * y1 + m * cy + t * y2, a * x1 + b * cx + c * x2, a * y1 + b * cy + c * y2);
		return true;
	}
}
