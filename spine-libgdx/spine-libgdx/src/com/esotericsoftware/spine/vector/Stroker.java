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
import static com.esotericsoftware.spine.utils.SpineUtils.*;
import static com.esotericsoftware.spine.vector.ShapeCompiler.*;

import com.badlogic.gdx.math.MathUtils;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.vector.Stroke.Cap;
import com.esotericsoftware.spine.vector.Stroke.Join;

/** Converts strokes to fill outlines, resolved by nonzero. */
class Stroker extends Sink {
	/** taperSegments per segment. CUT_START is 0 without a start cut, CUT_END is CUT_START without an end cut. */
	static private final int ARC = 0, SAMPLES = 1, CUT_START = SAMPLES + VECTOR_ARC_SAMPLES + 1, CUT_END = CUT_START + 1,
		STRIDE = CUT_END + 1;

	Binner binner;

	private float leftWidth, rightWidth, miterLimit, tolerance, stop2, leftCos2, rightCos2;
	private float zeroWidth, speck2, tangent2, gap2;
	private float leftRoundArcMax, rightRoundArcMax, leftCuspArcMax, rightCuspArcMax;
	private Join join;
	private Cap cap;

	private float[] contour = emptyf;
	private int contourSize;
	private boolean closed;

	private boolean sideHasIn, sideHasOut;
	private float sideVX, sideVY, sideInX, sideInY, sideOutX, sideOutY;
	private float capX, capY;

	private boolean tapered, taperLeft, taperRight, taperRelative;
	private float strokeWidth;
	private final TaperEnd taperStart = new TaperEnd(), taperEnd = new TaperEnd();
	private float zonesLength;
	private float[] taperSegments = emptyf;
	private float spanStart, spanLength, spanTotal;
	private float sourceLength;

	/** @param miterLimit A multiple of the side's width. */
	void begin (float leftWidth, float rightWidth, Join join, Cap cap, float miterLimit, float pixelSize) {
		this.leftWidth = leftWidth;
		this.rightWidth = rightWidth;
		this.join = join;
		this.cap = cap;
		this.miterLimit = miterLimit;

		float pixelSize2 = pixelSize * pixelSize;
		zeroWidth = E4 * pixelSize;
		tolerance = VECTOR_STROKE_TOLERANCE * pixelSize;
		speck2 = E8 * pixelSize2;
		tangent2 = E6 * pixelSize2;
		gap2 = E4 * pixelSize2;
		stop2 = Math.max(tolerance * tolerance, gap2);

		if (join == Join.round) {
			leftRoundArcMax = leftWidth < zeroWidth ? 0 : arcMax(leftWidth);
			rightRoundArcMax = rightWidth < zeroWidth ? 0 : arcMax(rightWidth);
		}
		leftCuspArcMax = rightCuspArcMax = spanTotal = sourceLength = 0;
		leftCos2 = leftWidth < zeroWidth ? 0 : turnCos2(leftWidth);
		rightCos2 = rightWidth < zeroWidth ? 0 : turnCos2(rightWidth);
		contourSize = 0;
		tapered = false;
		closed = false;
		x = y = startX = startY = 0;
	}

	/** Returns false when the taper changes nothing. */
	boolean taper (float width, float startLength, float startWidth, float startEase, float endLength, float endWidth,
		float endEase, boolean relative, boolean left, boolean right) {
		taperStart.set(startLength, startWidth, startEase);
		taperEnd.set(endLength, endWidth, endEase);
		strokeWidth = width;
		taperRelative = relative;
		taperLeft = left;
		taperRight = right;
		zonesLength = -1;
		return tapered = (left || right) && ((startWidth < 1 && startLength > 0) || (endWidth < 1 && endLength > 0));
	}

	void moveTo (float x, float y) {
		flush();
		closed = false;
		startX = this.x = x;
		startY = this.y = y;
	}

	void curveTo (float cx, float cy, float x, float y) {
		float x0 = this.x, y0 = this.y;
		this.x = x;
		this.y = y;
		float dx = cx - x0, dy = cy - y0;
		if (dx * dx + dy * dy < speck2) {
			dx = x - x0;
			dy = y - y0;
			if (dx * dx + dy * dy < speck2) return;
		}
		int i = contourSize;
		float[] items = contour;
		if (items.length < i + 6) contour = items = grow(items, i, 6);
		items[i] = x0;
		items[i + 1] = y0;
		items[i + 2] = cx;
		items[i + 3] = cy;
		items[i + 4] = x;
		items[i + 5] = y;
		contourSize = i + 6;
	}

	void close () {
		if (x != startX || y != startY) lineTo(startX, startY);
		closed = true;
		flush();
	}

	void end () {
		flush();
		binner.end();
	}

	void span (float start, float length, float total) {
		flush();
		spanStart = start;
		spanLength = length;
		spanTotal = total;
	}

	void source (float length) {
		if (length == sourceLength) return;
		flush();
		sourceLength = length;
		zonesLength = -1;
	}

	private void flush () {
		int count = contourSize / 6;
		if (count == 0) return;
		float[] s = contour;
		boolean taper = tapered && taperContour(s, count), left = taper && taperLeft, right = taper && taperRight;
		float first = 1, last = 1;
		if (taper) {
			first = taperAt(0, false);
			last = taperAt(count - 1, true);
		}
		if (closed) {
			loop(s, count, false, leftWidth, leftCos2, leftRoundArcMax, left, first, last);
			loop(s, count, true, rightWidth, rightCos2, rightRoundArcMax, right, last, first);
		} else {
			float leftFirst = leftWidth, leftLast = leftWidth, rightFirst = rightWidth, rightLast = rightWidth;
			if (left) {
				leftFirst *= first;
				leftLast *= last;
			}
			if (right) {
				rightFirst *= first;
				rightLast *= last;
			}
			boolean dot = count == 1 && dot(s);
			start(s, count, false, leftFirst);
			if (!dot) side(s, count, false, leftWidth, leftCos2, leftRoundArcMax, left);
			cap(s, count, false, leftLast, rightLast, false);
			if (!dot) side(s, count, true, rightWidth, rightCos2, rightRoundArcMax, right);
			cap(s, count, true, rightFirst, leftFirst, true);
			binner.close();
		}
		contourSize = 0;
		spanTotal = 0;
	}

	private boolean dot (float[] s) {
		float limit = 4 * gap2, dx = s[4] - s[0], dy = s[5] - s[1], lx = s[2] - s[0], ly = s[3] - s[1];
		return dx * dx + dy * dy < limit && lx * lx + ly * ly < limit;
	}

	private void loop (float[] s, int count, boolean reverse, float w, float turnCos2, float arcMax, boolean taper,
		float startFactor, float endFactor) {
		float startWidth = taper ? w * startFactor : w;
		start(s, count, reverse, startWidth);
		side(s, count, reverse, w, turnCos2, arcMax, taper);
		if (sideHasIn && sideHasOut) {
			if (taper && startFactor != endFactor) {
				float scale = startWidth / (float)Math.sqrt(sideInX * sideInX + sideInY * sideInY);
				binner.lineTo(sideVX - sideInY * scale, sideVY + sideInX * scale);
			}
			if (startWidth >= zeroWidth)
				join(sideVX, sideVY, sideInX, sideInY, sideOutX, sideOutY, startWidth, miterLimit * startWidth, arcMax);
		}
		binner.close();
	}

	private void start (float[] s, int count, boolean reverse, float w) {
		float x0, y0, cx, cy, x1, y1;
		if (reverse) {
			int i = (count - 1) * 6;
			x0 = s[i + 4];
			y0 = s[i + 5];
			cx = s[i + 2];
			cy = s[i + 3];
			x1 = s[i];
			y1 = s[i + 1];
		} else {
			x0 = s[0];
			y0 = s[1];
			cx = s[2];
			cy = s[3];
			x1 = s[4];
			y1 = s[5];
		}
		if (w < zeroWidth) {
			capX = x0;
			capY = y0;
			binner.moveTo(x0, y0);
			return;
		}
		float tx = cx - x0, ty = cy - y0;
		float len2 = tx * tx + ty * ty;
		if (len2 < tangent2) {
			float dx = x1 - x0, dy = y1 - y0, d2 = dx * dx + dy * dy;
			if (d2 > len2) {
				tx = dx;
				ty = dy;
				len2 = d2;
			}
		}
		float scale = w * (1 / (float)Math.sqrt(len2));
		capX = x0 - ty * scale;
		capY = y0 + tx * scale;
		binner.moveTo(capX, capY);
	}

	private void side (float[] s, int count, boolean reverse, float w, float turnCos2, float arcMax, boolean taper) {
		sideHasIn = sideHasOut = false;
		int i, step, from, to;
		if (reverse) {
			i = (count - 1) * 6;
			step = -6;
			from = 4;
			to = 0;
		} else {
			i = 0;
			step = 6;
			from = 0;
			to = 4;
		}
		int end = i + count * step;
		Binner output = binner;
		if (w < zeroWidth) {
			for (; i != end; i += step)
				output.curveTo(s[i + 2], s[i + 3], s[i + to], s[i + to + 1]);
			return;
		}
		float miter = miterLimit * w;
		boolean first = true;
		float prevX = 0, prevY = 0;
		for (; i != end; i += step) {
			float x1 = s[i + from], y1 = s[i + from + 1], x2 = s[i + 2], y2 = s[i + 3], x3 = s[i + to], y3 = s[i + to + 1];
			float inX = x2 - x1, inY = y2 - y1, inLen2 = inX * inX + inY * inY;
			if (inLen2 < tangent2) {
				float dx = x3 - x1, dy = y3 - y1, d2 = dx * dx + dy * dy;
				if (d2 > inLen2) {
					inX = dx;
					inY = dy;
					inLen2 = d2;
				}
			}
			if (!sideHasOut && inLen2 >= speck2) {
				sideHasOut = true;
				sideVX = x1;
				sideVY = y1;
				sideOutX = inX;
				sideOutY = inY;
			}
			if (!first) {
				if (taper) {
					float wv = w * taperAt(i / 6, reverse);
					if (wv >= zeroWidth) join(x1, y1, prevX, prevY, inX, inY, wv, miterLimit * wv, arcMax);
				} else
					join(x1, y1, prevX, prevY, inX, inY, w, miter, arcMax);
			}
			first = false;
			if (taper)
				taperSegment(s, i / 6, reverse, w, turnCos2);
			else
				offset(x1, y1, x2, y2, x3, y3, w, turnCos2, 0);
			prevX = x3 - x2;
			prevY = y3 - y2;
			float prevLen2 = prevX * prevX + prevY * prevY;
			if (prevLen2 < tangent2) {
				float dx = x3 - x1, dy = y3 - y1, d2 = dx * dx + dy * dy;
				if (d2 > prevLen2) {
					prevX = dx;
					prevY = dy;
					prevLen2 = d2;
				}
			}
			if (prevLen2 >= speck2) {
				sideHasIn = true;
				sideInX = prevX;
				sideInY = prevY;
			}
		}
	}

	private void offset (float x1, float y1, float x2, float y2, float x3, float y3, float w, float turnCos2, int depth) {
		float inX = x2 - x1, inY = y2 - y1, outX = x3 - x2, outY = y3 - y2;
		float inLen2 = inX * inX + inY * inY;
		if (inLen2 < tangent2) {
			float dx = x3 - x1, dy = y3 - y1, d2 = dx * dx + dy * dy;
			if (d2 > inLen2) {
				inX = dx;
				inY = dy;
				inLen2 = d2;
			}
		}
		float outLen2 = outX * outX + outY * outY;
		if (outLen2 < tangent2) {
			float dx = x3 - x1, dy = y3 - y1, d2 = dx * dx + dy * dy;
			if (d2 > outLen2) {
				outX = dx;
				outY = dy;
				outLen2 = d2;
			}
		}
		float dot = inX * outX + inY * outY, legs2 = inLen2 * outLen2;
		if (dot < 0 || dot * dot < turnCos2 * legs2) {
			float stop2 = this.stop2;
			boolean split = depth < 24 && (inLen2 > stop2 || outLen2 > stop2);
			if (split && dot < 0) {
				// Splitting erases a short double-back.
				float chordX = x3 - x1, chordY = y3 - y1;
				if (chordX * chordX + chordY * chordY <= stop2) split = false;
			}
			if (split) {
				if (binner.drop) return;
				float m1x = (x1 + x2) * 0.5f, m1y = (y1 + y2) * 0.5f;
				float m2x = (x2 + x3) * 0.5f, m2y = (y2 + y3) * 0.5f;
				float mx = (m1x + m2x) * 0.5f, my = (m1y + m2y) * 0.5f;
				offset(x1, y1, m1x, m1y, mx, my, w, turnCos2, depth + 1);
				offset(mx, my, m2x, m2y, x3, y3, w, turnCos2, depth + 1);
				return;
			}
			float outScale = w / (float)Math.sqrt(outLen2);
			float q3x = x3 - outY * outScale, q3y = y3 + outX * outScale;
			float cross = inX * outY - inY * outX;
			if (cross <= 0) {
				float max;
				if (w == leftWidth) {
					max = leftCuspArcMax;
					if (max == 0) leftCuspArcMax = max = arcMax(w);
				} else {
					max = rightCuspArcMax;
					if (max == 0) rightCuspArcMax = max = arcMax(w);
				}
				float t = apex(x1, y1, x2, y2, x3, y3), u = 1 - t, a = u * u, b = 2 * u * t, c = t * t;
				cusp(a * x1 + b * x2 + c * x3, a * y1 + b * y2 + c * y3, inX, inY, inLen2, cross, dot, w, max);
			}
			binner.lineTo(q3x, q3y);
			return;
		}
		float outScale = w / (float)Math.sqrt(outLen2);
		float q3x = x3 - outY * outScale, q3y = y3 + outX * outScale;
		float cross = inX * outY - inY * outX;
		if (cross * cross < E8 * legs2)
			binner.lineTo(q3x, q3y);
		else {
			float inScale = w / (float)Math.sqrt(inLen2);
			float q1x = x1 - inY * inScale, q1y = y1 + inX * inScale;
			float u = ((q3x - q1x) * outY - (q3y - q1y) * outX) / cross;
			binner.curveTo(q1x + inX * u, q1y + inY * u, q3x, q3y);
		}
	}

	private void offsetTapered (float x1, float y1, float x2, float y2, float x3, float y3, int segment, float tA, float tB,
		TaperEnd end, float w, float turnCos2, int depth) {
		float legAx = x2 - x1, legAy = y2 - y1, legBx = x3 - x2, legBy = y3 - y2, chordX = x3 - x1, chordY = y3 - y1;
		float inX = legAx, inY = legAy, inLen2 = inX * inX + inY * inY, outX = legBx, outY = legBy;
		float outLen2 = outX * outX + outY * outY;
		boolean shortA = inLen2 < tangent2, shortB = outLen2 < tangent2;
		if (shortA) {
			float d2 = chordX * chordX + chordY * chordY;
			if (d2 > inLen2) {
				inX = chordX;
				inY = chordY;
				inLen2 = d2;
			}
		}
		if (shortB) {
			float d2 = chordX * chordX + chordY * chordY;
			if (d2 > outLen2) {
				outX = chordX;
				outY = chordY;
				outLen2 = d2;
			}
		}
		float dot = inX * outX + inY * outY, stop2 = this.stop2;
		boolean splittable = depth < 24 && (inLen2 > stop2 || outLen2 > stop2);
		if (dot < 0 || dot * dot < turnCos2 * (inLen2 * outLen2)) {
			boolean split = splittable;
			// Splitting erases a short double-back.
			if (split && dot < 0 && chordX * chordX + chordY * chordY <= stop2) split = false;
			if (split) {
				splitTapered(x1, y1, x2, y2, x3, y3, segment, tA, tB, end, w, turnCos2, depth);
				return;
			}
			float outScale = w * factorAt(end, segment, tB) / (float)Math.sqrt(outLen2);
			float q3x = x3 - outY * outScale, q3y = y3 + outX * outScale;
			float cross = inX * outY - inY * outX;
			if (cross <= 0) {
				float t = apex(x1, y1, x2, y2, x3, y3), apexWidth = w * factorAt(end, segment, tA + (tB - tA) * t);
				if (apexWidth >= zeroWidth) {
					float u = 1 - t, a = u * u, b = 2 * u * t, c = t * t;
					cusp(a * x1 + b * x2 + c * x3, a * y1 + b * y2 + c * y3, inX, inY, inLen2, cross, dot, apexWidth,
						arcMax(apexWidth));
				}
			}
			binner.lineTo(q3x, q3y);
			return;
		}
		float uA = end.progress(taperDistance(end, segment, tA)), uB = end.progress(taperDistance(end, segment, tB));
		float travel = (tB > tA) == (end == taperStart) ? w : -w;
		float wA = w * end.factor(uA), slopeA = travel * end.slope(uA);
		float wB = w * end.factor(uB), slopeB = travel * end.slope(uB);
		float inScale = 1 / (float)Math.sqrt(inLen2), outScale = 1 / (float)Math.sqrt(outLen2);
		float ax = inX * inScale, ay = inY * inScale, bx = outX * outScale, by = outY * outScale;
		float qax = x1 - ay * wA, qay = y1 + ax * wA, qbx = x3 - by * wB, qby = y3 + bx * wB;
		// Offset tangent: (1 - w k) T + w' N
		float halfCross = (legAx * legBy - legAy * legBx) * 0.5f;
		float ca = shortA ? 1 : 1 - wA * halfCross * inScale * inScale * inScale;
		float cb = shortB ? 1 : 1 - wB * halfCross * outScale * outScale * outScale;
		float dax = ax * ca - ay * slopeA, day = ay * ca + ax * slopeA, dbx = bx * cb - by * slopeB, dby = by * cb + bx * slopeB;
		float da2 = dax * dax + day * day, db2 = dbx * dbx + dby * dby;
		if (da2 < E8) {
			dax = ax;
			day = ay;
			da2 = ax * ax + ay * ay;
		}
		if (db2 < E8) {
			dbx = bx;
			dby = by;
			db2 = bx * bx + by * by;
		}
		float cross = dax * dby - day * dbx, ex = qbx - qax, ey = qby - qay, chord2 = ex * ex + ey * ey;
		float u = 0, cx, cy;
		if (cross * cross * chord2 < 4 * tolerance * tolerance * (da2 * db2)) {
			cx = (qax + qbx) * 0.5f;
			cy = (qay + qby) * 0.5f;
		} else {
			u = (ex * dby - ey * dbx) / cross;
			cx = qax + dax * u;
			cy = qay + day * u;
		}
		float along = (cx - qax) * ex + (cy - qay) * ey;
		float tx = chordX, ty = chordY, t2 = tx * tx + ty * ty;
		if (t2 < tangent2) {
			tx = inX;
			ty = inY;
			t2 = inLen2;
		}
		float invLength = 1 / (float)Math.sqrt(t2), width = w * factorAt(end, segment, (tA + tB) * 0.5f);
		float sx = x1 + 2 * x2 + x3, sy = y1 + 2 * y2 + y3;
		float mx = (sx - qax - 2 * cx - qbx) * 0.25f, my = (sy - qay - 2 * cy - qby) * 0.25f;
		float error = (tx * my - ty * mx) * invLength + width;
		if (!(u >= 0 && along >= 0 && along <= chord2) || error * error > stop2) {
			if (splittable) {
				splitTapered(x1, y1, x2, y2, x3, y3, segment, tA, tB, end, w, turnCos2, depth);
				return;
			}
			binner.lineTo(qbx, qby);
			return;
		}
		float midX = sx * 0.25f - ty * invLength * width, midY = sy * 0.25f + tx * invLength * width;
		binner.curveTo(2 * midX - (qax + qbx) * 0.5f, 2 * midY - (qay + qby) * 0.5f, qbx, qby);
	}

	private void splitTapered (float x1, float y1, float x2, float y2, float x3, float y3, int segment, float tA, float tB,
		TaperEnd end, float w, float turnCos2, int depth) {
		if (binner.drop) return;
		float m1x = (x1 + x2) * 0.5f, m1y = (y1 + y2) * 0.5f;
		float m2x = (x2 + x3) * 0.5f, m2y = (y2 + y3) * 0.5f;
		float mx = (m1x + m2x) * 0.5f, my = (m1y + m2y) * 0.5f, tM = (tA + tB) * 0.5f;
		offsetTapered(x1, y1, m1x, m1y, mx, my, segment, tA, tM, end, w, turnCos2, depth + 1);
		offsetTapered(mx, my, m2x, m2y, x3, y3, segment, tM, tB, end, w, turnCos2, depth + 1);
	}

	private float apex (float x1, float y1, float x2, float y2, float x3, float y3) {
		float ax = x2 - x1, ay = y2 - y1, dx = ax - x3 + x2, dy = ay - y3 + y2;
		float d2 = dx * dx + dy * dy;
		if (d2 < speck2) return 0.5f;
		float t = (ax * dx + ay * dy) / d2;
		if (t < 0) return 0;
		return t > 1 ? 1 : t;
	}

	private void cusp (float vx, float vy, float inX, float inY, float inLen2, float cross, float dot, float w, float max) {
		float invInLen = 1f / (float)Math.sqrt(inLen2);
		float nx = -inY * invInLen, ny = inX * invInLen;
		float a1x = vx + nx * w, a1y = vy + ny * w;
		float dx = a1x - binner.x, dy = a1y - binner.y;
		if (dx * dx + dy * dy > gap2) binner.lineTo(a1x, a1y);
		float a = MathUtils.atan2(cross, dot);
		if (a > 0) a = -a; // cross <= 0, but a reversal's zero cross gives +PI.
		float c = MathUtils.cos(a), sn = MathUtils.sin(a);
		arc(vx, vy, w, nx, ny, a, max, vx + (nx * c - ny * sn) * w, vy + (nx * sn + ny * c) * w);
	}

	private void join (float vx, float vy, float inX, float inY, float outX, float outY, float w, float miter, float arcMax) {
		float invOutLen = 1 / (float)Math.sqrt(outX * outX + outY * outY);
		float outScale = w * invOutLen;
		float sx = vx - outY * outScale, sy = vy + outX * outScale;
		Binner output = binner;
		float gap2 = this.gap2;
		if (join == Join.bevel) {
			float dx = sx - output.x, dy = sy - output.y;
			if (dx * dx + dy * dy > gap2) output.lineTo(sx, sy);
			return;
		}
		if (join == Join.none) {
			float dx = vx - output.x, dy = vy - output.y;
			if (dx * dx + dy * dy > gap2) output.lineTo(vx, vy);
			dx = sx - output.x;
			dy = sy - output.y;
			if (dx * dx + dy * dy > gap2) output.lineTo(sx, sy);
			return;
		}
		float inScale = 1 / (float)Math.sqrt(inX * inX + inY * inY);
		inX *= inScale;
		inY *= inScale;
		outX *= invOutLen;
		outY *= invOutLen;
		float cross = inX * outY - inY * outX, dot = inX * outX + inY * outY;
		boolean outer = cross < -E3 || (dot < 0 && cross <= 0);
		if (join == Join.round) {
			if (outer) {
				float a = MathUtils.atan2(cross, dot);
				if (a > 0) a = -a;
				arc(vx, vy, w, -inY, inX, a, arcMax, sx, sy);
			} else {
				float dx = sx - output.x, dy = sy - output.y;
				if (dx * dx + dy * dy > gap2) output.lineTo(sx, sy);
			}
			return;
		}
		if (join == Join.scallop && (cross < -E3 || dot < 0)) {
			output.curveTo(vx, vy, sx, sy);
			return;
		}
		if (join == Join.arc && outer) {
			float u = ((sx - output.x) * outY - (sy - output.y) * outX) / cross;
			if (!(u >= 0 && u <= miter)) u = miter; // Also Inf/NaN. Ports: NaN test, needs a bit test with fast math.
			output.curveTo(output.x + inX * u, output.y + inY * u, sx, sy);
			return;
		}
		if (cross >= -E3) {
			float dx = sx - output.x, dy = sy - output.y;
			if (dx * dx + dy * dy > gap2) output.lineTo(sx, sy);
			return;
		}
		if (join == Join.miter || join == Join.miterClip) {
			float u = ((sx - output.x) * outY - (sy - output.y) * outX) / cross;
			float mx = output.x + inX * u, my = output.y + inY * u;
			float dx = mx - vx, dy = my - vy;
			float len2 = dx * dx + dy * dy;
			if (len2 <= miter * miter)
				output.lineTo(mx, my);
			else if (join == Join.miterClip) {
				float len = (float)Math.sqrt(len2), invLen = 1f / len, bx = dx * invLen, by = dy * invLen;
				float d0 = (output.x - vx) * bx + (output.y - vy) * by;
				float t = (miter - d0) / (len - d0);
				if (t > 0) {
					output.lineTo(output.x + (mx - output.x) * t, output.y + (my - output.y) * t);
					float d1 = (sx - vx) * bx + (sy - vy) * by;
					float t1 = (miter - d1) / (len - d1);
					output.lineTo(sx + (mx - sx) * t1, sy + (my - sy) * t1);
				}
			}
		}
		output.lineTo(sx, sy);
	}

	private void cap (float[] s, int count, boolean reverse, float wLeft, float wRight, boolean toStart) {
		float vx, vy, cx, cy, x0, y0;
		if (reverse) {
			vx = s[0];
			vy = s[1];
			cx = s[2];
			cy = s[3];
			x0 = s[4];
			y0 = s[5];
		} else {
			int i = (count - 1) * 6;
			x0 = s[i];
			y0 = s[i + 1];
			cx = s[i + 2];
			cy = s[i + 3];
			vx = s[i + 4];
			vy = s[i + 5];
		}
		float tx = vx - cx, ty = vy - cy;
		float len2 = tx * tx + ty * ty;
		if (len2 < tangent2) {
			float dx = vx - x0, dy = vy - y0, d2 = dx * dx + dy * dy;
			if (d2 > len2) {
				tx = dx;
				ty = dy;
				len2 = d2;
			}
		}
		float invLen = 1 / (float)Math.sqrt(len2);
		float ux = tx * invLen, uy = ty * invLen;
		float nx = -uy, ny = ux;
		float sx, sy;
		if (toStart) {
			sx = capX;
			sy = capY;
		} else {
			sx = vx - nx * wRight;
			sy = vy - ny * wRight;
		}
		Binner output = binner;
		float width = wLeft + wRight;
		if (cap == Cap.butt || width < zeroWidth) {
			if (output.x != sx || output.y != sy) output.lineTo(sx, sy);
			return;
		}
		float half = width * 0.5f, center = (wLeft - wRight) * 0.5f;
		float mx = vx + nx * center, my = vy + ny * center;
		switch (cap) {
		case round -> {
			arc(mx, my, half, nx, ny, -MathUtils.PI, arcMax(half), sx, sy);
		}
		case arc -> {
			output.curveTo(mx + ux * width, my + uy * width, sx, sy);
		}
		case triangle -> {
			output.lineTo(mx + ux * half, my + uy * half);
			output.lineTo(sx, sy);
		}
		default -> {
			tx = ux * half;
			ty = uy * half;
			output.lineTo(mx + nx * half + tx, my + ny * half + ty);
			output.lineTo(sx + tx, sy + ty);
			output.lineTo(sx, sy);
		}
		}
	}

	private void arc (float cx, float cy, float r, float nx, float ny, float total, float max, float endX, float endY) {
		int k = (int)Math.ceil((total < 0 ? -total : total) / max);
		if (k < 1)
			k = 1;
		else if (k > 16) //
			k = 16;
		float step = total / k, halfStep = step * 0.5f;
		float ch = MathUtils.cos(halfStep), sh = MathUtils.sin(halfStep);
		float c = 2 * ch * ch - 1, sn = 2 * sh * ch, controlRadius = r * (2 - ch);
		float px = nx, py = ny;
		Binner output = binner;
		for (int i = 1; i < k; i++) {
			float mx = px * ch - py * sh, my = px * sh + py * ch;
			float ex = px * c - py * sn, ey = px * sn + py * c;
			output.curveTo(cx + mx * controlRadius, cy + my * controlRadius, cx + ex * r, cy + ey * r);
			px = ex;
			py = ey;
		}
		output.curveTo(cx + (px * ch - py * sh) * controlRadius, cy + (px * sh + py * ch) * controlRadius, endX, endY);
	}

	private float arcMax (float r) {
		if (r <= 54 * tolerance) return 2;
		return 2 * (float)Math.sqrt(Math.sqrt(54 * tolerance / r));
	}

	private float turnCos2 (float w) {
		float turn = (float)Math.sqrt(8 * tolerance / w);
		float c = MathUtils.cos(turn < 0.7f ? turn : 0.7f);
		return c * c;
	}

	private boolean taperContour (float[] s, int count) {
		float total = spanTotal, length = 0;
		TaperEnd start = taperStart, end = taperEnd;
		if (total > 0) {
			if (total != zonesLength) taperZones(total);
			if (start.zone == 0 && end.zone == 0) return false;
			length = spanStart;
			if (length >= start.cut && length + spanLength <= end.cut) return false;
		}
		float[] segments = taperSegments = size(taperSegments, count * STRIDE + 1);
		for (int i = 0, o = 0, p = 0; i < count; i++, o += 6, p += STRIDE) {
			segments[p + ARC] = length;
			segments[p + SAMPLES] = 0;
			length += Quadratic.measure(s[o], s[o + 1], s[o + 2], s[o + 3], s[o + 4], s[o + 5], segments, p + SAMPLES);
		}
		segments[count * STRIDE] = length;
		if (total <= 0) {
			if (length != zonesLength) taperZones(length);
			if (start.zone == 0 && end.zone == 0) return false;
		}

		float a = start.cut, b = end.cut, margin = zeroWidth, s0 = segments[ARC];
		for (int i = 0, p = 0; i < count; i++, p += STRIDE) {
			float s1 = segments[p + STRIDE + ARC], from = s0, cut = 0;
			if (a - s0 > margin && s1 - a > margin) {
				cut = taperT(i, a - s0);
				from = a;
			}
			segments[p + CUT_START] = cut;
			segments[p + CUT_END] = b - from > margin && s1 - b > margin ? taperT(i, b - s0) : cut;
			s0 = s1;
		}
		return true;
	}

	private void taperZones (float length) {
		zonesLength = length;
		TaperEnd start = taperStart, end = taperEnd;
		float startZone = start.length, endZone = end.length;
		if (taperRelative) {
			startZone *= length;
			endZone *= length;
		}
		if (startZone < zeroWidth) startZone = 0;
		if (endZone < zeroWidth) endZone = 0;
		float fade = strokeWidth * 0.5f;
		if (taperRelative && sourceLength > 0) fade *= length / sourceLength;
		start.depth = (1 - start.width) * Math.min(1, startZone / fade);
		end.depth = (1 - end.width) * Math.min(1, endZone / fade);
		if (start.depth <= 0) start.depth = startZone = 0;
		if (end.depth <= 0) end.depth = endZone = 0;
		start.zone = startZone;
		end.zone = endZone;
		start.invZone = startZone > 0 ? 1 / startZone : 0;
		end.invZone = endZone > 0 ? 1 / endZone : 0;
		if (startZone == 0 && endZone == 0) return;

		float a = startZone, b = length - endZone;
		if (startZone > 0 && endZone > 0 && startZone + endZone > length) {
			float lo = length - endZone, hi = startZone;
			for (int i = 0; i < 24; i++) {
				float mid = (lo + hi) * 0.5f;
				if (start.factor(start.progress(mid)) < end.factor(end.progress(length - mid)))
					lo = mid;
				else
					hi = mid;
			}
			a = b = (lo + hi) * 0.5f;
		}
		start.cut = a;
		end.cut = b;
	}

	private void taperSegment (float[] s, int segment, boolean reverse, float w, float turnCos2) {
		float[] segments = taperSegments;
		int p = segment * STRIDE;
		TaperEnd first = firstEnd(p), last = lastEnd(p);
		float tA = segments[p + CUT_START], tB = segments[p + CUT_END], cut = tA > 0 ? tA : tB;
		if (cut == 0)
			taperPiece(s, segment, reverse, 0, 1, first, w, turnCos2);
		else if (reverse) {
			taperPiece(s, segment, true, tB, 1, last, w, turnCos2);
			if (tB > cut) taperPiece(s, segment, true, cut, tB, null, w, turnCos2);
			taperPiece(s, segment, true, 0, cut, first, w, turnCos2);
		} else {
			taperPiece(s, segment, false, 0, cut, first, w, turnCos2);
			if (tB > cut) taperPiece(s, segment, false, cut, tB, null, w, turnCos2);
			taperPiece(s, segment, false, tB, 1, last, w, turnCos2);
		}
	}

	private @Null TaperEnd firstEnd (int p) {
		float[] segments = taperSegments;
		if (segments[p + CUT_START] > 0) return taperStart;
		float to = segments[p + CUT_END] > 0 ? taperEnd.cut : segments[p + STRIDE + ARC];
		return pieceEnd(segments[p + ARC], to);
	}

	private @Null TaperEnd lastEnd (int p) {
		float[] segments = taperSegments;
		float tA = segments[p + CUT_START], tB = segments[p + CUT_END], from;
		if (tB > tA)
			from = taperEnd.cut;
		else if (tA > 0)
			from = taperStart.cut;
		else
			from = segments[p + ARC];
		return pieceEnd(from, segments[p + STRIDE + ARC]);
	}

	private void taperPiece (float[] s, int segment, boolean reverse, float t0, float t1, @Null TaperEnd end, float w,
		float turnCos2) {
		int o = segment * 6;
		float x1 = s[o], y1 = s[o + 1], cx = s[o + 2], cy = s[o + 3], x2 = s[o + 4], y2 = s[o + 5];
		float ax = x1, ay = y1, px = cx, py = cy, bx = x2, by = y2;
		if (t0 != 0 || t1 != 1) {
			float u0 = 1 - t0, u1 = 1 - t1, u = u0 * u1, m = u0 * t1 + t0 * u1, t = t0 * t1;
			float a0 = u0 * u0, b0 = 2 * u0 * t0, c0 = t0 * t0, a1 = u1 * u1, b1 = 2 * u1 * t1, c1 = t1 * t1;
			ax = a0 * x1 + b0 * cx + c0 * x2;
			ay = a0 * y1 + b0 * cy + c0 * y2;
			px = u * x1 + m * cx + t * x2;
			py = u * y1 + m * cy + t * y2;
			bx = a1 * x1 + b1 * cx + c1 * x2;
			by = a1 * y1 + b1 * cy + c1 * y2;
			float dx = px - ax, dy = py - ay, ex = bx - ax, ey = by - ay;
			if (dx * dx + dy * dy < speck2 && ex * ex + ey * ey < speck2) return;
		}
		if (reverse) {
			if (end == null)
				offset(bx, by, px, py, ax, ay, w, turnCos2, 0);
			else
				offsetTapered(bx, by, px, py, ax, ay, segment, t1, t0, end, w, turnCos2, 0);
		} else if (end == null)
			offset(ax, ay, px, py, bx, by, w, turnCos2, 0);
		else
			offsetTapered(ax, ay, px, py, bx, by, segment, t0, t1, end, w, turnCos2, 0);
	}

	private float taperFactor (@Null TaperEnd end, float arc) {
		if (end == null) return 1;
		return end.factor(end.progress(end == taperStart ? arc : zonesLength - arc));
	}

	private float factorAt (TaperEnd end, int segment, float t) {
		return end.factor(end.progress(taperDistance(end, segment, t)));
	}

	private float taperDistance (TaperEnd end, int segment, float t) {
		float x = t * VECTOR_ARC_SAMPLES;
		int k = (int)x;
		if (k > VECTOR_ARC_SAMPLES - 1) k = VECTOR_ARC_SAMPLES - 1;
		int p = segment * STRIDE, i = p + SAMPLES + k;
		float[] segments = taperSegments;
		float arc = segments[p + ARC] + segments[i] + (x - k) * (segments[i + 1] - segments[i]);
		return end == taperStart ? arc : zonesLength - arc;
	}

	private float taperAt (int segment, boolean last) {
		float[] segments = taperSegments;
		int p = segment * STRIDE;
		if (last) return taperFactor(lastEnd(p), segments[p + STRIDE + ARC]);
		return taperFactor(firstEnd(p), segments[p + ARC]);
	}

	private @Null TaperEnd pieceEnd (float from, float to) {
		float middle = (from + to) * 0.5f, a = taperStart.cut, b = taperEnd.cut;
		if (middle < a) return taperStart;
		return middle > b || a == b ? taperEnd : null;
	}

	private float taperT (int segment, float length) {
		float[] segments = taperSegments;
		int o = segment * STRIDE + SAMPLES, k = 1;
		while (k < VECTOR_ARC_SAMPLES && segments[o + k] < length)
			k++;
		return Quadratic.interp(segments, o, k, length);
	}

	static private class TaperEnd {
		float length, width, ease;
		float zone, depth, cut;
		float invZone;

		/** Limits the width and ease, which timeline curves can take past their keys: out of range the taper would widen. */
		void set (float length, float width, float ease) {
			this.length = length;
			this.width = width < 0 ? 0 : width;
			this.ease = ease < -1 ? -1 : ease > 1 ? 1 : ease;
		}

		float progress (float distance) {
			float u = distance * invZone;
			if (u < 0) return 0;
			return u > 1 ? 1 : u;
		}

		float factor (float u) {
			return 1 - depth * (1 - u) * (1 - ease * u);
		}

		float slope (float u) {
			return depth * (1 + ease - 2 * ease * u) * invZone;
		}
	}
}
