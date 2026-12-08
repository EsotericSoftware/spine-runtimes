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
import { Quadratic } from "./Quadratic.js";
import { Sink } from "./Sink.js";
import type { Trim } from "./Trim.js";

/** Cuts contours to a style's {@link Trim} window. Runs before dashing, passing where each piece lies on its contour so dashes
 * keep their place.
 * @internal */
export class Trimmer extends Sink {
	/** Must be set before the sink is used. */
	output!: Sink;

	private readonly buffer = new ContourBuffer();
	private trimStart = 0;
	private trimEnd = 0;
	private offset = 0;
	private sequential = false;
	private spans = false;

	private segmentLengths: Float32Array = Utils.emptyf;
	private contourLengths: Float32Array = Utils.emptyf;
	private readonly lengths: Float32Array = new Float32Array(RenderSettings.VECTOR_ARC_SAMPLES + 1);

	begin (start: number, end: number, offset: number, sequential: boolean, spans: boolean) {
		this.trimStart = start;
		this.trimEnd = end;
		this.offset = offset;
		this.sequential = sequential;
		this.spans = spans;
		this.buffer.reset();
	}

	moveTo (x: number, y: number) {
		this.buffer.moveTo(x, y);
	}

	curveTo (cx: number, cy: number, x: number, y: number) {
		this.buffer.curveTo(cx, cy, x, y);
	}

	close () {
		this.buffer.close();
	}

	end () {
		this.trim();
		this.output.end();
	}

	private trim () {
		let start = this.trimStart, end = this.trimEnd;
		if (start < 0) start = 0;
		if (end > 1) end = 1;
		const buffer = this.buffer;
		const cn = buffer.contoursSize, totalSegments = buffer.segmentsSize / 6;
		if (totalSegments === 0 || end <= start) return;
		const length = end - start, of = this.offset - Math.floor(start + this.offset);
		let w0 = start + of, w1 = end + of;
		if (w0 >= 1) {
			w0--;
			w1--;
		}
		const s = buffer.segments;
		const segmentLengths = this.segmentLengths = Utils.size(this.segmentLengths, totalSegments);
		const contourLengths = this.contourLengths = Utils.size(this.contourLengths, cn);
		const contours = buffer.contours;
		let total = 0;
		for (let c = 0, i = 0, o = 0; c < cn; c++) {
			let contour = 0;
			for (const to = c + 1 < cn ? contours[c + 1] : totalSegments; i < to; i++, o += 6) {
				const segment = Quadratic.length(s[o], s[o + 1], s[o + 2], s[o + 3], s[o + 4], s[o + 5]);
				segmentLengths[i] = segment;
				contour += segment;
			}
			contourLengths[c] = contour;
			total += contour;
		}
		const closed = buffer.closed;
		if (length >= 1) {
			this.full(w0, w0 * total, contours, closed, cn, totalSegments);
			return;
		}
		if (this.sequential && cn > 1) {
			const a = w0 * total, b = w1 * total;
			let pos = 0;
			for (let c = 0; c < cn; c++) {
				const from = contours[c], to = c + 1 < cn ? contours[c + 1] : totalSegments;
				const contour = contourLengths[c], a1 = a - pos, b1 = b - pos, a2 = a - total - pos, b2 = b - total - pos;
				pos += contour;
				if (closed[c] && ((a1 <= 0 && b1 >= contour) || (a2 <= 0 && b2 >= contour))) {
					if (this.emit(from, to, 0, contour, false, contour)) this.output.close();
				} else if (closed[c] && a1 > 0 && a1 < contour && b1 >= contour && a2 <= 0 && b2 > 0) {
					const down = this.emit(from, to, a1, contour, false, contour);
					this.crossSeam(down);
					this.emit(from, to, 0, b2, down, contour);
				} else {
					this.emit(from, to, a1, b1, false, contour);
					if (b > total) this.emit(from, to, a2, b2, false, contour);
				}
			}
		} else {
			for (let c = 0; c < cn; c++) {
				const from = contours[c], to = c + 1 < cn ? contours[c + 1] : totalSegments;
				const contour = contourLengths[c], a = w0 * contour, b = w1 * contour;
				if (b <= contour)
					this.emit(from, to, a, b, false, contour);
				else {
					const down = this.emit(from, to, a, contour, false, contour) && closed[c];
					this.crossSeam(down);
					this.emit(from, to, 0, b - contour, down, contour);
				}
			}
		}
	}

	private crossSeam (joined: boolean) {
		if (this.spans && joined) this.output.seam();
	}

	private full (w0: number, start: number, contours: Int32Array, closed: boolean[], cn: number, totalSegments: number) {
		const contourLengths = this.contourLengths;
		let pos = 0;
		for (let c = 0; c < cn; c++) {
			const from = contours[c], to = c + 1 < cn ? contours[c + 1] : totalSegments;
			const total = contourLengths[c], a = this.sequential ? start - pos : w0 * total;
			pos += total;
			let down: boolean;
			if (a > 0 && a < total) {
				down = this.emit(from, to, a, total, false, total) && closed[c];
				this.crossSeam(down);
				down = this.emit(from, to, 0, a, down, total);
			} else
				down = this.emit(from, to, 0, total, false, total);
			if (closed[c] && down) this.output.close();
		}
	}

	/** A span continuing past its first segment is set back from that segment's end by the length its sink measures, so later
	 * segments line up with the contour's. */
	private emit (from: number, to: number, a: number, b: number, down: boolean, contour: number): boolean {
		const s = this.buffer.segments, segmentLengths = this.segmentLengths, lengths = this.lengths;
		const output = this.output, samples = RenderSettings.VECTOR_ARC_SAMPLES;
		let dist = 0;
		for (let i = from, o = from * 6; i < to && dist < b; i++, o += 6) {
			const next = dist + segmentLengths[i];
			if (next > a) {
				let t0 = 0, t1 = 1;
				if (a > dist || b < next) {
					Quadratic.measure(s[o], s[o + 1], s[o + 2], s[o + 3], s[o + 4], s[o + 5], lengths, 0);
					let k = 1;
					if (a > dist) {
						const length = a - dist;
						while (k < samples && lengths[k] < length)
							k++;
						t0 = Quadratic.interp(lengths, 0, k, length);
					}
					if (b < next) {
						const length = b - dist;
						while (k < samples && lengths[k] < length)
							k++;
						t1 = Quadratic.interp(lengths, 0, k, length);
					}
				}
				if (!down) {
					output.source(contour);
					if (this.spans) {
						const start = t1 < 1 ? (t0 > 0 ? a : dist)
							: next - Quadratic.pieceLength(s[o], s[o + 1], s[o + 2], s[o + 3], s[o + 4], s[o + 5], t0, 1);
						output.span(start, (b < contour ? b : contour) - start, contour);
					}
				}
				down = Quadratic.piece(output, s[o], s[o + 1], s[o + 2], s[o + 3], s[o + 4], s[o + 5], t0, t1, down);
			}
			dist = next;
		}
		return down;
	}
}

class ContourBuffer extends Sink {
	segments: Float32Array = Utils.emptyf;
	contours: Int32Array = Utils.emptyi;
	segmentsSize = 0;
	contoursSize = 0;
	closed = Utils.emptyb;

	moveTo (x: number, y: number) {
		this.startX = this.x = x;
		this.startY = this.y = y;
		const s = this.segmentsSize / 6;
		let c = this.contoursSize;
		if (c === 0 || this.contours[c - 1] !== s) {
			if (this.contours.length < c + 1) this.contours = Utils.grow(this.contours, c, 1);
			if (this.closed.length < c + 1) this.closed = Utils.growBooleans(this.closed, c, 1);
			this.contours[c] = s;
			this.contoursSize = c + 1;
		} else
			c--;
		this.closed[c] = false;
	}

	curveTo (cx: number, cy: number, x: number, y: number) {
		const i = this.segmentsSize;
		let items = this.segments;
		if (items.length < i + 6) this.segments = items = Utils.grow(items, i, 6);
		items[i] = this.x;
		items[i + 1] = this.y;
		items[i + 2] = cx;
		items[i + 3] = cy;
		items[i + 4] = x;
		items[i + 5] = y;
		this.segmentsSize = i + 6;
		this.x = x;
		this.y = y;
	}

	close () {
		if (this.x !== this.startX || this.y !== this.startY) this.lineTo(this.startX, this.startY);
		this.closed[this.contoursSize - 1] = true;
	}

	end () {
	}

	reset () {
		this.segmentsSize = 0;
		this.contoursSize = 0;
		this.startX = this.startY = this.x = this.y = 0;
	}
}
