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
import { type NumberArrayLike, Utils } from "../Utils.js";
import type { Binner } from "./Binner.js";
import { Quadratic } from "./Quadratic.js";
import { ShapeCompiler } from "./ShapeCompiler.js";
import { Sink } from "./Sink.js";

const MAX_DASHES = 1024;
const MIN_PIXELS = 0.01;

/** @internal */
export class Dasher extends Sink {
	/** Must be set before the sink is used. */
	output!: Sink;
	/** Must be set before the sink is used. */
	binner!: Binner;

	private pattern: Float32Array = Utils.emptyf;
	private patternCount = 0;
	private period = 0;
	private phase = 0;
	private readonly lengths: Float32Array = new Float32Array(RenderSettings.VECTOR_ARC_SAMPLES + 1);
	private startOn = false;
	private startIndex = 0;
	private startLeft = 0;

	private fit = false;
	private spans = false;
	private buffer: Float32Array = Utils.emptyf;
	private bufferSize = 0;
	private samples: Float32Array = Utils.emptyf;
	private total = 0;
	private arc = 0;
	private dashStart = 0;
	private dashEnd = 0;
	private pieceStart = 0;
	private pieceTotal = 0;
	private seamAt = -1;

	private on = false;
	private down = false;
	private index = 0;
	private left = 0;
	private scale = 1;
	private pieces = 0;

	begin (pattern: NumberArrayLike, first: number, count: number, phase: number, fit: boolean, spans: boolean, pixelSize: number) {
		this.patternCount = count;
		if (this.pattern.length < count) this.pattern = new Float32Array(count);
		const floored = this.pattern;
		let total = 0;
		const min = MIN_PIXELS * pixelSize;
		for (let i = 0; i < count; i++) {
			let length = pattern[first + i];
			if (length < min) length = min;
			floored[i] = length;
			total += length;
		}
		const period = this.period = (count & 1) === 1 ? total * 2 : total;
		if (phase < 0 || phase >= period) phase = ((phase % period) + period) % period;
		this.phase = phase;
		this.fit = fit;
		this.spans = spans;
		this.scale = 1;
		this.bufferSize = 0;
		this.pieceStart = this.pieceTotal = 0;
		this.seamAt = -1;
		if (!fit) {
			this.beginContour(1, 0);
			this.startOn = this.on;
			this.startIndex = this.index;
			this.startLeft = this.left;
		}
		this.pieces = 0;
	}

	private restart () {
		this.on = this.startOn;
		this.down = false;
		this.index = this.startIndex;
		this.left = this.startLeft;
	}

	private startPattern (scale: number, offset: number) {
		if (this.fit || offset > 0)
			this.beginContour(scale, offset);
		else
			this.restart();
	}

	private beginContour (scale: number, offset: number) {
		this.scale = scale;
		let on = true, index = 0;
		this.down = false;
		const pattern = this.pattern, n = this.patternCount;
		let left = pattern[0] * scale, into = this.phase * scale;
		if (offset > 0) into = (into + offset) % (this.period * scale);
		while (into >= left) {
			into -= left;
			on = !on;
			index++;
			if (index === n) index = 0;
			left = pattern[index] * scale;
		}
		this.on = on;
		this.index = index;
		this.left = left - into;
	}

	private flushBuffer () {
		const n = this.bufferSize;
		if (n === 0) return;
		const b = this.buffer;
		const stride = RenderSettings.VECTOR_ARC_SAMPLES + 2;
		const samples = this.samples = Utils.size(this.samples, n / 6 * stride);
		let total = 0;
		for (let i = 0, o = 0; i < n; i += 6, o += stride) {
			samples[o + 1] = 0;
			const length = Quadratic.measure(b[i], b[i + 1], b[i + 2], b[i + 3], b[i + 4], b[i + 5], samples, o + 1);
			samples[o] = length;
			total += length;
		}
		if (total > ShapeCompiler.E30) {
			let scale = 1;
			if (this.fit) {
				const length = this.pieceTotal > 0 ? this.pieceTotal : total, period = this.period;
				scale = length / (Math.max(1, Math.floor(length / period + 0.5)) * period);
			}
			this.startPattern(scale, this.pieceStart);
			this.total = total;
			this.arc = 0;
			this.dashStart = 0;
			this.dashEnd = this.left < total ? this.left : total;
			for (let i = 0, o = 0; i < n; i += 6, o += stride) {
				if (i === this.seamAt) {
					this.startPattern(scale, 0);
					this.dashStart = this.arc;
					this.dashEnd = this.arc + this.left;
					if (this.dashEnd > total) this.dashEnd = total;
				}
				this.dash(b[i], b[i + 1], b[i + 2], b[i + 3], b[i + 4], b[i + 5], samples, o + 1, samples[o]);
			}
		}
		this.bufferSize = 0;
		this.pieceStart = this.pieceTotal = 0;
		this.seamAt = -1;
	}

	moveTo (x: number, y: number) {
		if (this.fit || this.spans)
			this.flushBuffer();
		else {
			this.startPattern(1, this.pieceStart);
			this.pieceStart = this.pieceTotal = 0;
		}
		this.startX = this.x = x;
		this.startY = this.y = y;
	}

	curveTo (cx: number, cy: number, x: number, y: number) {
		if (this.fit || this.spans) {
			const i = this.bufferSize;
			let b = this.buffer;
			if (b.length < i + 6) this.buffer = b = Utils.grow(b, i, 6);
			b[i] = this.x;
			b[i + 1] = this.y;
			b[i + 2] = cx;
			b[i + 3] = cy;
			b[i + 4] = x;
			b[i + 5] = y;
			this.bufferSize = i + 6;
		} else if (!this.binner.drop) {
			const lengths = this.lengths;
			const length = Quadratic.measure(this.x, this.y, cx, cy, x, y, lengths, 0);
			this.dash(this.x, this.y, cx, cy, x, y, lengths, 0, length);
		}
		this.x = x;
		this.y = y;
	}

	private dash (x1: number, y1: number, cx: number, cy: number, x: number, y: number, lengths: NumberArrayLike, o: number,
		length: number) {
		const binner = this.binner;
		if (binner.drop) return;
		let pieces = this.pieces, t0 = 0, pos = 0, left = this.left;
		const scale = this.scale, arc = this.arc, total = this.total;
		let on = this.on, down = this.down;
		const spans = this.spans, pattern = this.pattern;
		let index = this.index;
		const count = this.patternCount, output = this.output, samples = RenderSettings.VECTOR_ARC_SAMPLES;
		let i = 1;
		while (pos + left < length) {
			pos += left;
			while (i < samples && lengths[o + i] < pos)
				i++;
			const t1 = Quadratic.interp(lengths, o, i, pos);
			if (on) {
				if (!down) {
					if (pieces++ === MAX_DASHES) {
						binner.drop = true;
						return;
					}
					if (spans) output.span(this.dashStart, this.dashEnd - this.dashStart, total);
				}
				Quadratic.piece(output, x1, y1, cx, cy, x, y, t0, t1, down);
				down = false;
			}
			on = !on;
			index++;
			if (index === count) index = 0;
			left = pattern[index] * scale;
			if (on && spans) {
				this.dashStart = arc + pos;
				this.dashEnd = this.dashStart + left;
				if (this.dashEnd > total) this.dashEnd = total;
			}
			t0 = t1;
		}
		left -= length - pos;
		if (left < 0) left = 0;
		if (on && t0 < 1) {
			if (!down) {
				if (pieces++ === MAX_DASHES) {
					binner.drop = true;
					return;
				}
				if (spans) output.span(this.dashStart, this.dashEnd - this.dashStart, total);
			}
			down = Quadratic.piece(output, x1, y1, cx, cy, x, y, t0, 1, down);
		}
		this.arc = arc + length;
		this.pieces = pieces;
		this.left = left;
		this.on = on;
		this.down = down;
		this.index = index;
	}

	close () {
		if (this.x !== this.startX || this.y !== this.startY) this.lineTo(this.startX, this.startY);
	}

	override source (length: number) {
		this.flushBuffer();
		this.output.source(length);
	}

	override span (start: number, length: number, total: number) {
		this.flushBuffer();
		this.pieceStart = start;
		this.pieceTotal = total;
	}

	override seam () {
		if (this.fit || this.spans)
			this.seamAt = this.bufferSize;
		else
			this.restart();
	}

	end () {
		if (this.fit || this.spans) this.flushBuffer();
		this.output.end();
	}
}
