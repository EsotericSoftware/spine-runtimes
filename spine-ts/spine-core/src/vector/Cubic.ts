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

import type { NumberArrayLike } from "../Utils.js";
import type { ShapeAttachment } from "./ShapeAttachment.js";

const MAX = 64;
const MINIMUM_GROWTH = 0.01;
const LIMITS = new Float32Array(MAX + 1), GROWTHS = new Float32Array(MAX), SPANS = new Float32Array(MAX);
for (let n = 1; n <= MAX; n++) {
	const n3 = n * n * n;
	LIMITS[n] = n3 * n3;
}
for (let m = 1; m < MAX; m++) {
	GROWTHS[m] = (m + 1) / (6 * LIMITS[m]);
	SPANS[m] = 1 / (m * (m + 1));
}

/** Converts {@link ShapeAttachment.splitContours} from cubics to quadratics each frame. n quadratics are within the tolerance
 * when `x = |P3 - 3P2 + 3P1 - P0|^2 * (sqrt(3)/36 / tolerance)^2 <= n^6`. Past m^6 the last grows from zero length, linearly in
 * x, to an even share, so a changing count never pops.
 * @internal */
export class Cubic {
	private constructor () {
	}

	/** Stores the quadratic count and span h of each split contour's cubics, and returns the float length of every contour as
	 * quadratics, the skipped ones empty.
	 * @param contours The first point's float index << 1, | 1 when closed.
	 * @param split The indices of the contours of cubics, ascending.
	 * @param skip The indices of the contours to leave empty, ascending.
	 * @param splits At least controlLength / 3 floats. */
	static measure (points: NumberArrayLike, offset: number, contours: ArrayLike<number>, controlLength: number,
		split: ArrayLike<number>, skip: ArrayLike<number>, tolerance: number, splits: Float32Array): number {
		const scale = 3 / 1296 / (tolerance * tolerance);
		const limits = LIMITS;
		let length = 0, si = 0;
		for (let c = 0, cn = contours.length, s = 0, k = 0; c < cn; c++) {
			if (k < skip.length && skip[k] === c) {
				k++;
				continue;
			}
			let p = offset + (contours[c] >> 1), end = offset + (c + 1 < cn ? contours[c + 1] >> 1 : controlLength);
			if (s === split.length || split[s] !== c) {
				length += end - p;
				continue;
			}
			s++;
			length += 2;
			for (end -= 2; p < end; p += 6) {
				const x0 = points[p], y0 = points[p + 1], x1 = points[p + 2], y1 = points[p + 3];
				const x2 = points[p + 4], y2 = points[p + 5], x3 = points[p + 6], y3 = points[p + 7];
				let count = 1;
				let h = 1;
				if (x1 !== x0 || y1 !== y0 || x2 !== x3 || y2 !== y3) {
					const dx = x3 - x0 + 3 * (x1 - x2), dy = y3 - y0 + 3 * (y1 - y2), x = (dx * dx + dy * dy) * scale;
					let n = 1;
					while (n < MAX && x > limits[n]) // NaN is 1.
						n++;
					if (n > 1) {
						const m = n - 1;
						let growth = (x - limits[m]) * GROWTHS[m];
						if (growth < MINIMUM_GROWTH) {
							count = m;
							h = (m + 1) * SPANS[m];
						} else {
							if (growth > 1) growth = 1;
							count = n;
							h = (m + 1 - growth) * SPANS[m];
						}
					}
				}
				splits[si++] = count;
				splits[si++] = h;
				length += count << 2;
			}
		}
		return length;
	}

	/** Writes every contour as quadratics to output, starting at index `at`, and their records to quadContours.
	 * @param splits From {@link measure}. */
	static convert (points: NumberArrayLike, offset: number, contours: ArrayLike<number>, controlLength: number,
		split: ArrayLike<number>, skip: ArrayLike<number>, splits: Float32Array, output: Float32Array, at: number,
		quadContours: Int32Array) {
		let s = 0;
		for (let c = 0, n = contours.length, si = 0, k = 0; c < n; c++) {
			const contour = contours[c];
			let p = offset + (contour >> 1), end = offset + (c + 1 < n ? contours[c + 1] >> 1 : controlLength);
			quadContours[c] = at << 1 | (contour & 1);
			if (k < skip.length && skip[k] === c) {
				k++;
				continue;
			}
			if (si === split.length || split[si] !== c) {
				if (points instanceof Float32Array)
					output.set(points.subarray(p, end), at);
				else {
					for (let i = p; i < end; i++)
						output[at + i - p] = points[i];
				}
				at += end - p;
				continue;
			}
			si++;
			let prevX = points[p], prevY = points[p + 1];
			output[at++] = prevX;
			output[at++] = prevY;
			for (end -= 2; p < end; p += 6, s += 2) {
				const x0 = prevX, y0 = prevY, x3 = points[p + 6], y3 = points[p + 7];
				const cx = 3 * (points[p + 2] - x0), bx = 3 * (points[p + 4] - points[p + 2]) - cx, ax = x3 - x0 - cx - bx;
				const cy = 3 * (points[p + 3] - y0), by = 3 * (points[p + 5] - points[p + 3]) - cy, ay = y3 - y0 - cy - by;
				const count = splits[s] | 0;
				const h = splits[s + 1];
				let previous = 0;
				for (let i = 1; i <= count; i++) {
					const t = i === count ? 1 : i * h, tm = (previous + t) * 0.5;
					previous = t;
					let x: number, y: number;
					if (i === count) {
						x = x3;
						y = y3;
					} else {
						x = ((ax * t + bx) * t + cx) * t + x0;
						y = ((ay * t + by) * t + cy) * t + y0;
					}
					const midX = ((ax * tm + bx) * tm + cx) * tm + x0, midY = ((ay * tm + by) * tm + cy) * tm + y0;
					output[at] = 2 * midX - (prevX + x) * 0.5;
					output[at + 1] = 2 * midY - (prevY + y) * 0.5;
					output[at + 2] = x;
					output[at + 3] = y;
					at += 4;
					prevX = x;
					prevY = y;
				}
			}
		}
	}
}
