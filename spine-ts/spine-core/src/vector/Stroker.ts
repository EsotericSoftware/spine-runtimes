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

import { RenderSettings } from "../render/RenderSettings.js";
import { Utils } from "../Utils.js";
import type { Binner } from "./Binner.js";
import { Quadratic } from "./Quadratic.js";
import { ShapeCompiler } from "./ShapeCompiler.js";
import { Sink } from "./Sink.js";
import { Cap, Join } from "./Stroke.js";

/** taperSegments per segment. CUT_START is 0 without a start cut, CUT_END is CUT_START without an end cut. */
const ARC = 0, SAMPLES = 1, CUT_START = SAMPLES + RenderSettings.VECTOR_ARC_SAMPLES + 1, CUT_END = CUT_START + 1,
	STRIDE = CUT_END + 1;

/** Converts strokes to fill outlines, resolved by nonzero.
 * @internal */
export class Stroker extends Sink {
	/** Must be set before the sink is used. */
	binner!: Binner;

	private leftWidth = 0;
	private rightWidth = 0;
	private miterLimit = 0;
	private tolerance = 0;
	private stop2 = 0;
	private leftCos2 = 0;
	private rightCos2 = 0;
	private zeroWidth = 0;
	private speck2 = 0;
	private tangent2 = 0;
	private gap2 = 0;
	private leftRoundArcMax = 0;
	private rightRoundArcMax = 0;
	private leftCuspArcMax = 0;
	private rightCuspArcMax = 0;
	private join = Join.Bevel;
	private cap = Cap.Butt;

	private contour: Float32Array = Utils.emptyf;
	private contourSize = 0;
	private closed = false;

	private sideHasIn = false;
	private sideHasOut = false;
	private sideVX = 0;
	private sideVY = 0;
	private sideInX = 0;
	private sideInY = 0;
	private sideOutX = 0;
	private sideOutY = 0;
	private capX = 0;
	private capY = 0;

	private tapered = false;
	private taperLeft = false;
	private taperRight = false;
	private taperRelative = false;
	private strokeWidth = 0;
	private readonly taperStart = new TaperEnd();
	private readonly taperEnd = new TaperEnd();
	private zonesLength = 0;
	private taperSegments: Float32Array = Utils.emptyf;
	private spanStart = 0;
	private spanLength = 0;
	private spanTotal = 0;
	private sourceLength = 0;

	/** @param miterLimit A multiple of the side's width. */
	begin (leftWidth: number, rightWidth: number, join: Join, cap: Cap, miterLimit: number, pixelSize: number) {
		this.leftWidth = leftWidth;
		this.rightWidth = rightWidth;
		this.join = join;
		this.cap = cap;
		this.miterLimit = miterLimit;

		const pixelSize2 = pixelSize * pixelSize;
		const zeroWidth = this.zeroWidth = ShapeCompiler.E4 * pixelSize;
		const tolerance = this.tolerance = RenderSettings.VECTOR_STROKE_TOLERANCE * pixelSize;
		this.speck2 = ShapeCompiler.E8 * pixelSize2;
		this.tangent2 = ShapeCompiler.E6 * pixelSize2;
		this.gap2 = ShapeCompiler.E4 * pixelSize2;
		this.stop2 = Math.max(tolerance * tolerance, this.gap2);

		if (join === Join.Round) {
			this.leftRoundArcMax = leftWidth < zeroWidth ? 0 : this.arcMax(leftWidth);
			this.rightRoundArcMax = rightWidth < zeroWidth ? 0 : this.arcMax(rightWidth);
		}
		this.leftCuspArcMax = this.rightCuspArcMax = this.spanTotal = this.sourceLength = 0;
		this.leftCos2 = leftWidth < zeroWidth ? 0 : this.turnCos2(leftWidth);
		this.rightCos2 = rightWidth < zeroWidth ? 0 : this.turnCos2(rightWidth);
		this.contourSize = 0;
		this.tapered = false;
		this.closed = false;
		this.x = this.y = this.startX = this.startY = 0;
	}

	/** Returns false when the taper changes nothing. */
	taper (width: number, startLength: number, startWidth: number, startEase: number, endLength: number, endWidth: number,
		endEase: number, relative: boolean, left: boolean, right: boolean): boolean {
		this.taperStart.set(startLength, startWidth, startEase);
		this.taperEnd.set(endLength, endWidth, endEase);
		this.strokeWidth = width;
		this.taperRelative = relative;
		this.taperLeft = left;
		this.taperRight = right;
		this.zonesLength = -1;
		return this.tapered = (left || right) && ((startWidth < 1 && startLength > 0) || (endWidth < 1 && endLength > 0));
	}

	moveTo (x: number, y: number) {
		this.flush();
		this.closed = false;
		this.startX = this.x = x;
		this.startY = this.y = y;
	}

	curveTo (cx: number, cy: number, x: number, y: number) {
		const x0 = this.x, y0 = this.y;
		this.x = x;
		this.y = y;
		let dx = cx - x0, dy = cy - y0;
		if (dx * dx + dy * dy < this.speck2) {
			dx = x - x0;
			dy = y - y0;
			if (dx * dx + dy * dy < this.speck2) return;
		}
		const i = this.contourSize;
		let items = this.contour;
		if (items.length < i + 6) this.contour = items = Utils.grow(items, i, 6);
		items[i] = x0;
		items[i + 1] = y0;
		items[i + 2] = cx;
		items[i + 3] = cy;
		items[i + 4] = x;
		items[i + 5] = y;
		this.contourSize = i + 6;
	}

	close () {
		if (this.x !== this.startX || this.y !== this.startY) this.lineTo(this.startX, this.startY);
		this.closed = true;
		this.flush();
	}

	end () {
		this.flush();
		this.binner.end();
	}

	override span (start: number, length: number, total: number) {
		this.flush();
		this.spanStart = start;
		this.spanLength = length;
		this.spanTotal = total;
	}

	override source (length: number) {
		if (length === this.sourceLength) return;
		this.flush();
		this.sourceLength = length;
		this.zonesLength = -1;
	}

	private flush () {
		const count = this.contourSize / 6;
		if (count === 0) return;
		const s = this.contour;
		const taper = this.tapered && this.taperContour(s, count), left = taper && this.taperLeft, right = taper && this.taperRight;
		let first = 1, last = 1;
		if (taper) {
			first = this.taperAt(0, false);
			last = this.taperAt(count - 1, true);
		}
		const leftWidth = this.leftWidth, rightWidth = this.rightWidth;
		if (this.closed) {
			this.loop(s, count, false, leftWidth, this.leftCos2, this.leftRoundArcMax, left, first, last);
			this.loop(s, count, true, rightWidth, this.rightCos2, this.rightRoundArcMax, right, last, first);
		} else {
			let leftFirst = leftWidth, leftLast = leftWidth, rightFirst = rightWidth, rightLast = rightWidth;
			if (left) {
				leftFirst *= first;
				leftLast *= last;
			}
			if (right) {
				rightFirst *= first;
				rightLast *= last;
			}
			const dot = count === 1 && this.dot(s);
			this.start(s, count, false, leftFirst);
			if (!dot) this.side(s, count, false, leftWidth, this.leftCos2, this.leftRoundArcMax, left);
			this.capEnd(s, count, false, leftLast, rightLast, false);
			if (!dot) this.side(s, count, true, rightWidth, this.rightCos2, this.rightRoundArcMax, right);
			this.capEnd(s, count, true, rightFirst, leftFirst, true);
			this.binner.close();
		}
		this.contourSize = 0;
		this.spanTotal = 0;
	}

	private dot (s: Float32Array): boolean {
		const limit = 4 * this.gap2, dx = s[4] - s[0], dy = s[5] - s[1], lx = s[2] - s[0], ly = s[3] - s[1];
		return dx * dx + dy * dy < limit && lx * lx + ly * ly < limit;
	}

	private loop (s: Float32Array, count: number, reverse: boolean, w: number, turnCos2: number, arcMax: number, taper: boolean,
		startFactor: number, endFactor: number) {
		const startWidth = taper ? w * startFactor : w;
		this.start(s, count, reverse, startWidth);
		this.side(s, count, reverse, w, turnCos2, arcMax, taper);
		if (this.sideHasIn && this.sideHasOut) {
			const sideInX = this.sideInX, sideInY = this.sideInY;
			if (taper && startFactor !== endFactor) {
				const scale = startWidth / Math.sqrt(sideInX * sideInX + sideInY * sideInY);
				this.binner.lineTo(this.sideVX - sideInY * scale, this.sideVY + sideInX * scale);
			}
			if (startWidth >= this.zeroWidth) {
				this.joinAt(this.sideVX, this.sideVY, sideInX, sideInY, this.sideOutX, this.sideOutY, startWidth,
					this.miterLimit * startWidth, arcMax);
			}
		}
		this.binner.close();
	}

	private start (s: Float32Array, count: number, reverse: boolean, w: number) {
		let x0: number, y0: number, cx: number, cy: number, x1: number, y1: number;
		if (reverse) {
			const i = (count - 1) * 6;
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
		if (w < this.zeroWidth) {
			this.capX = x0;
			this.capY = y0;
			this.binner.moveTo(x0, y0);
			return;
		}
		let tx = cx - x0, ty = cy - y0;
		let len2 = tx * tx + ty * ty;
		if (len2 < this.tangent2) {
			const dx = x1 - x0, dy = y1 - y0, d2 = dx * dx + dy * dy;
			if (d2 > len2) {
				tx = dx;
				ty = dy;
				len2 = d2;
			}
		}
		const scale = w * (1 / Math.sqrt(len2));
		this.capX = x0 - ty * scale;
		this.capY = y0 + tx * scale;
		this.binner.moveTo(this.capX, this.capY);
	}

	private side (s: Float32Array, count: number, reverse: boolean, w: number, turnCos2: number, arcMax: number, taper: boolean) {
		this.sideHasIn = this.sideHasOut = false;
		let i: number, step: number, from: number, to: number;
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
		const end = i + count * step;
		const output = this.binner;
		if (w < this.zeroWidth) {
			for (; i !== end; i += step)
				output.curveTo(s[i + 2], s[i + 3], s[i + to], s[i + to + 1]);
			return;
		}
		const miter = this.miterLimit * w, tangent2 = this.tangent2, speck2 = this.speck2;
		let first = true;
		let prevX = 0, prevY = 0;
		for (; i !== end; i += step) {
			const x1 = s[i + from], y1 = s[i + from + 1], x2 = s[i + 2], y2 = s[i + 3], x3 = s[i + to], y3 = s[i + to + 1];
			let inX = x2 - x1, inY = y2 - y1, inLen2 = inX * inX + inY * inY;
			if (inLen2 < tangent2) {
				const dx = x3 - x1, dy = y3 - y1, d2 = dx * dx + dy * dy;
				if (d2 > inLen2) {
					inX = dx;
					inY = dy;
					inLen2 = d2;
				}
			}
			if (!this.sideHasOut && inLen2 >= speck2) {
				this.sideHasOut = true;
				this.sideVX = x1;
				this.sideVY = y1;
				this.sideOutX = inX;
				this.sideOutY = inY;
			}
			if (!first) {
				if (taper) {
					const wv = w * this.taperAt(i / 6, reverse);
					if (wv >= this.zeroWidth) this.joinAt(x1, y1, prevX, prevY, inX, inY, wv, this.miterLimit * wv, arcMax);
				} else
					this.joinAt(x1, y1, prevX, prevY, inX, inY, w, miter, arcMax);
			}
			first = false;
			if (taper)
				this.taperSegment(s, i / 6, reverse, w, turnCos2);
			else
				this.offset(x1, y1, x2, y2, x3, y3, w, turnCos2, 0);
			prevX = x3 - x2;
			prevY = y3 - y2;
			let prevLen2 = prevX * prevX + prevY * prevY;
			if (prevLen2 < tangent2) {
				const dx = x3 - x1, dy = y3 - y1, d2 = dx * dx + dy * dy;
				if (d2 > prevLen2) {
					prevX = dx;
					prevY = dy;
					prevLen2 = d2;
				}
			}
			if (prevLen2 >= speck2) {
				this.sideHasIn = true;
				this.sideInX = prevX;
				this.sideInY = prevY;
			}
		}
	}

	private offset (x1: number, y1: number, x2: number, y2: number, x3: number, y3: number, w: number, turnCos2: number,
		depth: number) {
		const tangent2 = this.tangent2;
		let inX = x2 - x1, inY = y2 - y1, outX = x3 - x2, outY = y3 - y2;
		let inLen2 = inX * inX + inY * inY;
		if (inLen2 < tangent2) {
			const dx = x3 - x1, dy = y3 - y1, d2 = dx * dx + dy * dy;
			if (d2 > inLen2) {
				inX = dx;
				inY = dy;
				inLen2 = d2;
			}
		}
		let outLen2 = outX * outX + outY * outY;
		if (outLen2 < tangent2) {
			const dx = x3 - x1, dy = y3 - y1, d2 = dx * dx + dy * dy;
			if (d2 > outLen2) {
				outX = dx;
				outY = dy;
				outLen2 = d2;
			}
		}
		const dot = inX * outX + inY * outY, legs2 = inLen2 * outLen2;
		if (dot < 0 || dot * dot < turnCos2 * legs2) {
			const stop2 = this.stop2;
			let split = depth < 24 && (inLen2 > stop2 || outLen2 > stop2);
			if (split && dot < 0) {
				// Splitting erases a short double-back.
				const chordX = x3 - x1, chordY = y3 - y1;
				if (chordX * chordX + chordY * chordY <= stop2) split = false;
			}
			if (split) {
				if (this.binner.drop) return;
				const m1x = (x1 + x2) * 0.5, m1y = (y1 + y2) * 0.5;
				const m2x = (x2 + x3) * 0.5, m2y = (y2 + y3) * 0.5;
				const mx = (m1x + m2x) * 0.5, my = (m1y + m2y) * 0.5;
				this.offset(x1, y1, m1x, m1y, mx, my, w, turnCos2, depth + 1);
				this.offset(mx, my, m2x, m2y, x3, y3, w, turnCos2, depth + 1);
				return;
			}
			const outScale = w / Math.sqrt(outLen2);
			const q3x = x3 - outY * outScale, q3y = y3 + outX * outScale;
			const cross = inX * outY - inY * outX;
			if (cross <= 0) {
				let max: number;
				if (w === this.leftWidth) {
					max = this.leftCuspArcMax;
					if (max === 0) this.leftCuspArcMax = max = this.arcMax(w);
				} else {
					max = this.rightCuspArcMax;
					if (max === 0) this.rightCuspArcMax = max = this.arcMax(w);
				}
				const t = this.apex(x1, y1, x2, y2, x3, y3), u = 1 - t, a = u * u, b = 2 * u * t, c = t * t;
				this.cusp(a * x1 + b * x2 + c * x3, a * y1 + b * y2 + c * y3, inX, inY, inLen2, cross, dot, w, max);
			}
			this.binner.lineTo(q3x, q3y);
			return;
		}
		const outScale = w / Math.sqrt(outLen2);
		const q3x = x3 - outY * outScale, q3y = y3 + outX * outScale;
		const cross = inX * outY - inY * outX;
		if (cross * cross < ShapeCompiler.E8 * legs2)
			this.binner.lineTo(q3x, q3y);
		else {
			const inScale = w / Math.sqrt(inLen2);
			const q1x = x1 - inY * inScale, q1y = y1 + inX * inScale;
			const u = ((q3x - q1x) * outY - (q3y - q1y) * outX) / cross;
			this.binner.curveTo(q1x + inX * u, q1y + inY * u, q3x, q3y);
		}
	}

	private offsetTapered (x1: number, y1: number, x2: number, y2: number, x3: number, y3: number, segment: number, tA: number,
		tB: number, end: TaperEnd, w: number, turnCos2: number, depth: number) {
		const tangent2 = this.tangent2;
		const legAx = x2 - x1, legAy = y2 - y1, legBx = x3 - x2, legBy = y3 - y2, chordX = x3 - x1, chordY = y3 - y1;
		let inX = legAx, inY = legAy, inLen2 = inX * inX + inY * inY, outX = legBx, outY = legBy;
		let outLen2 = outX * outX + outY * outY;
		const shortA = inLen2 < tangent2, shortB = outLen2 < tangent2;
		if (shortA) {
			const d2 = chordX * chordX + chordY * chordY;
			if (d2 > inLen2) {
				inX = chordX;
				inY = chordY;
				inLen2 = d2;
			}
		}
		if (shortB) {
			const d2 = chordX * chordX + chordY * chordY;
			if (d2 > outLen2) {
				outX = chordX;
				outY = chordY;
				outLen2 = d2;
			}
		}
		const dot = inX * outX + inY * outY, stop2 = this.stop2;
		const splittable = depth < 24 && (inLen2 > stop2 || outLen2 > stop2);
		if (dot < 0 || dot * dot < turnCos2 * (inLen2 * outLen2)) {
			let split = splittable;
			// Splitting erases a short double-back.
			if (split && dot < 0 && chordX * chordX + chordY * chordY <= stop2) split = false;
			if (split) {
				this.splitTapered(x1, y1, x2, y2, x3, y3, segment, tA, tB, end, w, turnCos2, depth);
				return;
			}
			const outScale = w * this.factorAt(end, segment, tB) / Math.sqrt(outLen2);
			const q3x = x3 - outY * outScale, q3y = y3 + outX * outScale;
			const cross = inX * outY - inY * outX;
			if (cross <= 0) {
				const t = this.apex(x1, y1, x2, y2, x3, y3), apexWidth = w * this.factorAt(end, segment, tA + (tB - tA) * t);
				if (apexWidth >= this.zeroWidth) {
					const u = 1 - t, a = u * u, b = 2 * u * t, c = t * t;
					this.cusp(a * x1 + b * x2 + c * x3, a * y1 + b * y2 + c * y3, inX, inY, inLen2, cross, dot, apexWidth,
						this.arcMax(apexWidth));
				}
			}
			this.binner.lineTo(q3x, q3y);
			return;
		}
		const uA = end.progress(this.taperDistance(end, segment, tA)), uB = end.progress(this.taperDistance(end, segment, tB));
		const travel = (tB > tA) === (end === this.taperStart) ? w : -w;
		const wA = w * end.factor(uA), slopeA = travel * end.slope(uA);
		const wB = w * end.factor(uB), slopeB = travel * end.slope(uB);
		const inScale = 1 / Math.sqrt(inLen2), outScale = 1 / Math.sqrt(outLen2);
		const ax = inX * inScale, ay = inY * inScale, bx = outX * outScale, by = outY * outScale;
		const qax = x1 - ay * wA, qay = y1 + ax * wA, qbx = x3 - by * wB, qby = y3 + bx * wB;
		// Offset tangent: (1 - w k) T + w' N
		const halfCross = (legAx * legBy - legAy * legBx) * 0.5;
		const ca = shortA ? 1 : 1 - wA * halfCross * inScale * inScale * inScale;
		const cb = shortB ? 1 : 1 - wB * halfCross * outScale * outScale * outScale;
		let dax = ax * ca - ay * slopeA, day = ay * ca + ax * slopeA, dbx = bx * cb - by * slopeB, dby = by * cb + bx * slopeB;
		let da2 = dax * dax + day * day, db2 = dbx * dbx + dby * dby;
		if (da2 < ShapeCompiler.E8) {
			dax = ax;
			day = ay;
			da2 = ax * ax + ay * ay;
		}
		if (db2 < ShapeCompiler.E8) {
			dbx = bx;
			dby = by;
			db2 = bx * bx + by * by;
		}
		const cross = dax * dby - day * dbx, ex = qbx - qax, ey = qby - qay, chord2 = ex * ex + ey * ey;
		let u = 0, cx: number, cy: number;
		if (cross * cross * chord2 < 4 * this.tolerance * this.tolerance * (da2 * db2)) {
			cx = (qax + qbx) * 0.5;
			cy = (qay + qby) * 0.5;
		} else {
			u = (ex * dby - ey * dbx) / cross;
			cx = qax + dax * u;
			cy = qay + day * u;
		}
		const along = (cx - qax) * ex + (cy - qay) * ey;
		let tx = chordX, ty = chordY, t2 = tx * tx + ty * ty;
		if (t2 < tangent2) {
			tx = inX;
			ty = inY;
			t2 = inLen2;
		}
		const invLength = 1 / Math.sqrt(t2), width = w * this.factorAt(end, segment, (tA + tB) * 0.5);
		const sx = x1 + 2 * x2 + x3, sy = y1 + 2 * y2 + y3;
		const mx = (sx - qax - 2 * cx - qbx) * 0.25, my = (sy - qay - 2 * cy - qby) * 0.25;
		const error = (tx * my - ty * mx) * invLength + width;
		if (!(u >= 0 && along >= 0 && along <= chord2) || error * error > stop2) {
			if (splittable) {
				this.splitTapered(x1, y1, x2, y2, x3, y3, segment, tA, tB, end, w, turnCos2, depth);
				return;
			}
			this.binner.lineTo(qbx, qby);
			return;
		}
		const midX = sx * 0.25 - ty * invLength * width, midY = sy * 0.25 + tx * invLength * width;
		this.binner.curveTo(2 * midX - (qax + qbx) * 0.5, 2 * midY - (qay + qby) * 0.5, qbx, qby);
	}

	private splitTapered (x1: number, y1: number, x2: number, y2: number, x3: number, y3: number, segment: number, tA: number,
		tB: number, end: TaperEnd, w: number, turnCos2: number, depth: number) {
		if (this.binner.drop) return;
		const m1x = (x1 + x2) * 0.5, m1y = (y1 + y2) * 0.5;
		const m2x = (x2 + x3) * 0.5, m2y = (y2 + y3) * 0.5;
		const mx = (m1x + m2x) * 0.5, my = (m1y + m2y) * 0.5, tM = (tA + tB) * 0.5;
		this.offsetTapered(x1, y1, m1x, m1y, mx, my, segment, tA, tM, end, w, turnCos2, depth + 1);
		this.offsetTapered(mx, my, m2x, m2y, x3, y3, segment, tM, tB, end, w, turnCos2, depth + 1);
	}

	private apex (x1: number, y1: number, x2: number, y2: number, x3: number, y3: number): number {
		const ax = x2 - x1, ay = y2 - y1, dx = ax - x3 + x2, dy = ay - y3 + y2;
		const d2 = dx * dx + dy * dy;
		if (d2 < this.speck2) return 0.5;
		const t = (ax * dx + ay * dy) / d2;
		if (t < 0) return 0;
		return t > 1 ? 1 : t;
	}

	private cusp (vx: number, vy: number, inX: number, inY: number, inLen2: number, cross: number, dot: number, w: number,
		max: number) {
		const invInLen = 1 / Math.sqrt(inLen2);
		const nx = -inY * invInLen, ny = inX * invInLen;
		const a1x = vx + nx * w, a1y = vy + ny * w;
		const dx = a1x - this.binner.x, dy = a1y - this.binner.y;
		if (dx * dx + dy * dy > this.gap2) this.binner.lineTo(a1x, a1y);
		let a = Math.atan2(cross, dot);
		if (a > 0) a = -a; // cross <= 0, but a reversal's zero cross gives +PI.
		const c = Math.cos(a), sn = Math.sin(a);
		this.arc(vx, vy, w, nx, ny, a, max, vx + (nx * c - ny * sn) * w, vy + (nx * sn + ny * c) * w);
	}

	private joinAt (vx: number, vy: number, inX: number, inY: number, outX: number, outY: number, w: number, miter: number,
		arcMax: number) {
		const invOutLen = 1 / Math.sqrt(outX * outX + outY * outY);
		const outScale = w * invOutLen;
		const sx = vx - outY * outScale, sy = vy + outX * outScale;
		const output = this.binner;
		const gap2 = this.gap2, join = this.join;
		if (join === Join.Bevel) {
			const dx = sx - output.x, dy = sy - output.y;
			if (dx * dx + dy * dy > gap2) output.lineTo(sx, sy);
			return;
		}
		if (join === Join.None) {
			let dx = vx - output.x, dy = vy - output.y;
			if (dx * dx + dy * dy > gap2) output.lineTo(vx, vy);
			dx = sx - output.x;
			dy = sy - output.y;
			if (dx * dx + dy * dy > gap2) output.lineTo(sx, sy);
			return;
		}
		const inScale = 1 / Math.sqrt(inX * inX + inY * inY);
		inX *= inScale;
		inY *= inScale;
		outX *= invOutLen;
		outY *= invOutLen;
		const cross = inX * outY - inY * outX, dot = inX * outX + inY * outY;
		const outer = cross < -ShapeCompiler.E3 || (dot < 0 && cross <= 0);
		if (join === Join.Round) {
			if (outer) {
				let a = Math.atan2(cross, dot);
				if (a > 0) a = -a;
				this.arc(vx, vy, w, -inY, inX, a, arcMax, sx, sy);
			} else {
				const dx = sx - output.x, dy = sy - output.y;
				if (dx * dx + dy * dy > gap2) output.lineTo(sx, sy);
			}
			return;
		}
		if (join === Join.Scallop && (cross < -ShapeCompiler.E3 || dot < 0)) {
			output.curveTo(vx, vy, sx, sy);
			return;
		}
		if (join === Join.Arc && outer) {
			let u = ((sx - output.x) * outY - (sy - output.y) * outX) / cross;
			if (!(u >= 0 && u <= miter)) u = miter; // Also Inf/NaN.
			output.curveTo(output.x + inX * u, output.y + inY * u, sx, sy);
			return;
		}
		if (cross >= -ShapeCompiler.E3) {
			const dx = sx - output.x, dy = sy - output.y;
			if (dx * dx + dy * dy > gap2) output.lineTo(sx, sy);
			return;
		}
		if (join === Join.Miter || join === Join.MiterClip) {
			const u = ((sx - output.x) * outY - (sy - output.y) * outX) / cross;
			const mx = output.x + inX * u, my = output.y + inY * u;
			const dx = mx - vx, dy = my - vy;
			const len2 = dx * dx + dy * dy;
			if (len2 <= miter * miter)
				output.lineTo(mx, my);
			else if (join === Join.MiterClip) {
				const len = Math.sqrt(len2), invLen = 1 / len, bx = dx * invLen, by = dy * invLen;
				const d0 = (output.x - vx) * bx + (output.y - vy) * by;
				const t = (miter - d0) / (len - d0);
				if (t > 0) {
					output.lineTo(output.x + (mx - output.x) * t, output.y + (my - output.y) * t);
					const d1 = (sx - vx) * bx + (sy - vy) * by;
					const t1 = (miter - d1) / (len - d1);
					output.lineTo(sx + (mx - sx) * t1, sy + (my - sy) * t1);
				}
			}
		}
		output.lineTo(sx, sy);
	}

	private capEnd (s: Float32Array, count: number, reverse: boolean, wLeft: number, wRight: number, toStart: boolean) {
		let vx: number, vy: number, cx: number, cy: number, x0: number, y0: number;
		if (reverse) {
			vx = s[0];
			vy = s[1];
			cx = s[2];
			cy = s[3];
			x0 = s[4];
			y0 = s[5];
		} else {
			const i = (count - 1) * 6;
			x0 = s[i];
			y0 = s[i + 1];
			cx = s[i + 2];
			cy = s[i + 3];
			vx = s[i + 4];
			vy = s[i + 5];
		}
		let tx = vx - cx, ty = vy - cy;
		let len2 = tx * tx + ty * ty;
		if (len2 < this.tangent2) {
			const dx = vx - x0, dy = vy - y0, d2 = dx * dx + dy * dy;
			if (d2 > len2) {
				tx = dx;
				ty = dy;
				len2 = d2;
			}
		}
		const invLen = 1 / Math.sqrt(len2);
		const ux = tx * invLen, uy = ty * invLen;
		const nx = -uy, ny = ux;
		let sx: number, sy: number;
		if (toStart) {
			sx = this.capX;
			sy = this.capY;
		} else {
			sx = vx - nx * wRight;
			sy = vy - ny * wRight;
		}
		const output = this.binner, cap = this.cap;
		const width = wLeft + wRight;
		if (cap === Cap.Butt || width < this.zeroWidth) {
			if (output.x !== sx || output.y !== sy) output.lineTo(sx, sy);
			return;
		}
		const half = width * 0.5, center = (wLeft - wRight) * 0.5;
		const mx = vx + nx * center, my = vy + ny * center;
		switch (cap) {
			case Cap.Round:
				this.arc(mx, my, half, nx, ny, -Math.PI, this.arcMax(half), sx, sy);
				break;
			case Cap.Arc:
				output.curveTo(mx + ux * width, my + uy * width, sx, sy);
				break;
			case Cap.Triangle:
				output.lineTo(mx + ux * half, my + uy * half);
				output.lineTo(sx, sy);
				break;
			default:
				tx = ux * half;
				ty = uy * half;
				output.lineTo(mx + nx * half + tx, my + ny * half + ty);
				output.lineTo(sx + tx, sy + ty);
				output.lineTo(sx, sy);
		}
	}

	private arc (cx: number, cy: number, r: number, nx: number, ny: number, total: number, max: number, endX: number,
		endY: number) {
		let k = Math.ceil((total < 0 ? -total : total) / max);
		if (!(k >= 1)) // NaN for 0 / 0.
			k = 1;
		else if (k > 16) //
			k = 16;
		const step = total / k, halfStep = step * 0.5;
		const ch = Math.cos(halfStep), sh = Math.sin(halfStep);
		const c = 2 * ch * ch - 1, sn = 2 * sh * ch, controlRadius = r * (2 - ch);
		let px = nx, py = ny;
		const output = this.binner;
		for (let i = 1; i < k; i++) {
			const mx = px * ch - py * sh, my = px * sh + py * ch;
			const ex = px * c - py * sn, ey = px * sn + py * c;
			output.curveTo(cx + mx * controlRadius, cy + my * controlRadius, cx + ex * r, cy + ey * r);
			px = ex;
			py = ey;
		}
		output.curveTo(cx + (px * ch - py * sh) * controlRadius, cy + (px * sh + py * ch) * controlRadius, endX, endY);
	}

	private arcMax (r: number): number {
		const tolerance = this.tolerance;
		if (r <= 54 * tolerance) return 2;
		return 2 * Math.sqrt(Math.sqrt(54 * tolerance / r));
	}

	private turnCos2 (w: number): number {
		const turn = Math.sqrt(8 * this.tolerance / w);
		const c = Math.cos(turn < 0.7 ? turn : 0.7);
		return c * c;
	}

	private taperContour (s: Float32Array, count: number): boolean {
		const total = this.spanTotal, start = this.taperStart, end = this.taperEnd;
		let length = 0;
		if (total > 0) {
			if (total !== this.zonesLength) this.taperZones(total);
			if (start.zone === 0 && end.zone === 0) return false;
			length = this.spanStart;
			if (length >= start.cut && length + this.spanLength <= end.cut) return false;
		}
		const segments = this.taperSegments = Utils.size(this.taperSegments, count * STRIDE + 1);
		for (let i = 0, o = 0, p = 0; i < count; i++, o += 6, p += STRIDE) {
			segments[p + ARC] = length;
			segments[p + SAMPLES] = 0;
			length += Quadratic.measure(s[o], s[o + 1], s[o + 2], s[o + 3], s[o + 4], s[o + 5], segments, p + SAMPLES);
		}
		segments[count * STRIDE] = length;
		if (total <= 0) {
			if (length !== this.zonesLength) this.taperZones(length);
			if (start.zone === 0 && end.zone === 0) return false;
		}

		const a = start.cut, b = end.cut, margin = this.zeroWidth;
		let s0 = segments[ARC];
		for (let i = 0, p = 0; i < count; i++, p += STRIDE) {
			const s1 = segments[p + STRIDE + ARC];
			let from = s0, cut = 0;
			if (a - s0 > margin && s1 - a > margin) {
				cut = this.taperT(i, a - s0);
				from = a;
			}
			segments[p + CUT_START] = cut;
			segments[p + CUT_END] = b - from > margin && s1 - b > margin ? this.taperT(i, b - s0) : cut;
			s0 = s1;
		}
		return true;
	}

	private taperZones (length: number) {
		this.zonesLength = length;
		const start = this.taperStart, end = this.taperEnd;
		let startZone = start.length, endZone = end.length;
		if (this.taperRelative) {
			startZone *= length;
			endZone *= length;
		}
		if (startZone < this.zeroWidth) startZone = 0;
		if (endZone < this.zeroWidth) endZone = 0;
		let fade = this.strokeWidth * 0.5;
		if (this.taperRelative && this.sourceLength > 0) fade *= length / this.sourceLength;
		start.depth = (1 - start.width) * Math.min(1, startZone / fade);
		end.depth = (1 - end.width) * Math.min(1, endZone / fade);
		if (start.depth <= 0) start.depth = startZone = 0;
		if (end.depth <= 0) end.depth = endZone = 0;
		start.zone = startZone;
		end.zone = endZone;
		start.invZone = startZone > 0 ? 1 / startZone : 0;
		end.invZone = endZone > 0 ? 1 / endZone : 0;
		if (startZone === 0 && endZone === 0) return;

		let a = startZone, b = length - endZone;
		if (startZone > 0 && endZone > 0 && startZone + endZone > length) {
			let lo = length - endZone, hi = startZone;
			for (let i = 0; i < 24; i++) {
				const mid = (lo + hi) * 0.5;
				if (start.factor(start.progress(mid)) < end.factor(end.progress(length - mid)))
					lo = mid;
				else
					hi = mid;
			}
			a = b = (lo + hi) * 0.5;
		}
		start.cut = a;
		end.cut = b;
	}

	private taperSegment (s: Float32Array, segment: number, reverse: boolean, w: number, turnCos2: number) {
		const segments = this.taperSegments;
		const p = segment * STRIDE;
		const first = this.firstEnd(p), last = this.lastEnd(p);
		const tA = segments[p + CUT_START], tB = segments[p + CUT_END], cut = tA > 0 ? tA : tB;
		if (cut === 0)
			this.taperPiece(s, segment, reverse, 0, 1, first, w, turnCos2);
		else if (reverse) {
			this.taperPiece(s, segment, true, tB, 1, last, w, turnCos2);
			if (tB > cut) this.taperPiece(s, segment, true, cut, tB, null, w, turnCos2);
			this.taperPiece(s, segment, true, 0, cut, first, w, turnCos2);
		} else {
			this.taperPiece(s, segment, false, 0, cut, first, w, turnCos2);
			if (tB > cut) this.taperPiece(s, segment, false, cut, tB, null, w, turnCos2);
			this.taperPiece(s, segment, false, tB, 1, last, w, turnCos2);
		}
	}

	private firstEnd (p: number): TaperEnd | null {
		const segments = this.taperSegments;
		if (segments[p + CUT_START] > 0) return this.taperStart;
		const to = segments[p + CUT_END] > 0 ? this.taperEnd.cut : segments[p + STRIDE + ARC];
		return this.pieceEnd(segments[p + ARC], to);
	}

	private lastEnd (p: number): TaperEnd | null {
		const segments = this.taperSegments;
		const tA = segments[p + CUT_START], tB = segments[p + CUT_END];
		let from: number;
		if (tB > tA)
			from = this.taperEnd.cut;
		else if (tA > 0)
			from = this.taperStart.cut;
		else
			from = segments[p + ARC];
		return this.pieceEnd(from, segments[p + STRIDE + ARC]);
	}

	private taperPiece (s: Float32Array, segment: number, reverse: boolean, t0: number, t1: number, end: TaperEnd | null,
		w: number, turnCos2: number) {
		const o = segment * 6;
		const x1 = s[o], y1 = s[o + 1], cx = s[o + 2], cy = s[o + 3], x2 = s[o + 4], y2 = s[o + 5];
		let ax = x1, ay = y1, px = cx, py = cy, bx = x2, by = y2;
		if (t0 !== 0 || t1 !== 1) {
			const u0 = 1 - t0, u1 = 1 - t1, u = u0 * u1, m = u0 * t1 + t0 * u1, t = t0 * t1;
			const a0 = u0 * u0, b0 = 2 * u0 * t0, c0 = t0 * t0, a1 = u1 * u1, b1 = 2 * u1 * t1, c1 = t1 * t1;
			ax = a0 * x1 + b0 * cx + c0 * x2;
			ay = a0 * y1 + b0 * cy + c0 * y2;
			px = u * x1 + m * cx + t * x2;
			py = u * y1 + m * cy + t * y2;
			bx = a1 * x1 + b1 * cx + c1 * x2;
			by = a1 * y1 + b1 * cy + c1 * y2;
			const dx = px - ax, dy = py - ay, ex = bx - ax, ey = by - ay;
			if (dx * dx + dy * dy < this.speck2 && ex * ex + ey * ey < this.speck2) return;
		}
		if (reverse) {
			if (end == null)
				this.offset(bx, by, px, py, ax, ay, w, turnCos2, 0);
			else
				this.offsetTapered(bx, by, px, py, ax, ay, segment, t1, t0, end, w, turnCos2, 0);
		} else if (end == null)
			this.offset(ax, ay, px, py, bx, by, w, turnCos2, 0);
		else
			this.offsetTapered(ax, ay, px, py, bx, by, segment, t0, t1, end, w, turnCos2, 0);
	}

	private taperFactor (end: TaperEnd | null, arc: number): number {
		if (end == null) return 1;
		return end.factor(end.progress(end === this.taperStart ? arc : this.zonesLength - arc));
	}

	private factorAt (end: TaperEnd, segment: number, t: number): number {
		return end.factor(end.progress(this.taperDistance(end, segment, t)));
	}

	private taperDistance (end: TaperEnd, segment: number, t: number): number {
		const samples = RenderSettings.VECTOR_ARC_SAMPLES;
		const x = t * samples;
		let k = x | 0;
		if (k > samples - 1) k = samples - 1;
		const p = segment * STRIDE, i = p + SAMPLES + k;
		const segments = this.taperSegments;
		const arc = segments[p + ARC] + segments[i] + (x - k) * (segments[i + 1] - segments[i]);
		return end === this.taperStart ? arc : this.zonesLength - arc;
	}

	private taperAt (segment: number, last: boolean): number {
		const segments = this.taperSegments;
		const p = segment * STRIDE;
		if (last) return this.taperFactor(this.lastEnd(p), segments[p + STRIDE + ARC]);
		return this.taperFactor(this.firstEnd(p), segments[p + ARC]);
	}

	private pieceEnd (from: number, to: number): TaperEnd | null {
		const middle = (from + to) * 0.5, a = this.taperStart.cut, b = this.taperEnd.cut;
		if (middle < a) return this.taperStart;
		return middle > b || a === b ? this.taperEnd : null;
	}

	private taperT (segment: number, length: number): number {
		const segments = this.taperSegments, samples = RenderSettings.VECTOR_ARC_SAMPLES;
		const o = segment * STRIDE + SAMPLES;
		let k = 1;
		while (k < samples && segments[o + k] < length)
			k++;
		return Quadratic.interp(segments, o, k, length);
	}
}

class TaperEnd {
	length = 0;
	width = 0;
	ease = 0;
	zone = 0;
	depth = 0;
	cut = 0;
	invZone = 0;

	/** Limits the width and ease, which timeline curves can take past their keys: out of range the taper would widen. */
	set (length: number, width: number, ease: number) {
		this.length = length;
		this.width = width < 0 ? 0 : width;
		this.ease = ease < -1 ? -1 : ease > 1 ? 1 : ease;
	}

	progress (distance: number): number {
		const u = distance * this.invZone;
		if (u < 0) return 0;
		return u > 1 ? 1 : u;
	}

	factor (u: number): number {
		return 1 - this.depth * (1 - u) * (1 - this.ease * u);
	}

	slope (u: number): number {
		return this.depth * (1 + this.ease - 2 * this.ease * u) * this.invZone;
	}
}
