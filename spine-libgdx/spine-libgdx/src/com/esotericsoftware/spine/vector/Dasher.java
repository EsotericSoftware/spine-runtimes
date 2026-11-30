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

class Dasher extends Sink {
	static private final int MAX_DASHES = 1024;
	static private final float MIN_PIXELS = 0.01f;

	Sink output;
	Binner binner;

	private float[] pattern = emptyf;
	private int patternCount;
	private float period, phase;
	private final float[] lengths = new float[VECTOR_ARC_SAMPLES + 1];
	private boolean startOn;
	private int startIndex;
	private float startLeft;

	private boolean fit, spans;
	private float[] buffer = emptyf;
	private int bufferSize;
	private float[] samples = emptyf;
	private float total, arc, dashStart, dashEnd;
	private float pieceStart, pieceTotal;
	private int seamAt = -1;

	private boolean on, down;
	private int index;
	private float left;
	private float scale = 1;
	private int pieces;

	void begin (float[] pattern, int first, int count, float phase, boolean fit, boolean spans, float pixelSize) {
		patternCount = count;
		if (this.pattern.length < count) this.pattern = new float[count];
		float[] floored = this.pattern;
		float total = 0, min = MIN_PIXELS * pixelSize;
		for (int i = 0; i < count; i++) {
			float length = pattern[first + i];
			if (length < min) length = min;
			floored[i] = length;
			total += length;
		}
		period = (count & 1) == 1 ? total * 2 : total;
		if (phase < 0 || phase >= period) phase = ((phase % period) + period) % period;
		this.phase = phase;
		this.fit = fit;
		this.spans = spans;
		scale = 1;
		bufferSize = 0;
		pieceStart = pieceTotal = 0;
		seamAt = -1;
		if (!fit) {
			beginContour(1, 0);
			startOn = on;
			startIndex = index;
			startLeft = left;
		}
		pieces = 0;
	}

	private void restart () {
		on = startOn;
		down = false;
		index = startIndex;
		left = startLeft;
	}

	private void startPattern (float scale, float offset) {
		if (fit || offset > 0)
			beginContour(scale, offset);
		else
			restart();
	}

	private void beginContour (float scale, float offset) {
		this.scale = scale;
		on = true;
		down = false;
		index = 0;
		float[] pattern = this.pattern;
		int n = patternCount;
		float left = pattern[0] * scale, into = phase * scale;
		if (offset > 0) into = (into + offset) % (period * scale);
		while (into >= left) {
			into -= left;
			on = !on;
			index++;
			if (index == n) index = 0;
			left = pattern[index] * scale;
		}
		this.left = left - into;
	}

	private void flushBuffer () {
		int n = bufferSize;
		if (n == 0) return;
		float[] b = buffer;
		int stride = VECTOR_ARC_SAMPLES + 2;
		float[] samples = this.samples = size(this.samples, n / 6 * stride);
		float total = 0;
		for (int i = 0, o = 0; i < n; i += 6, o += stride) {
			samples[o + 1] = 0;
			float length = Quadratic.measure(b[i], b[i + 1], b[i + 2], b[i + 3], b[i + 4], b[i + 5], samples, o + 1);
			samples[o] = length;
			total += length;
		}
		if (total > E30) {
			float scale = 1;
			if (fit) {
				float length = pieceTotal > 0 ? pieceTotal : total;
				// Ports: keep floor(x + 0.5), round() breaks ties differently per language.
				scale = length / (Math.max(1, (int)Math.floor(length / period + 0.5)) * period);
			}
			startPattern(scale, pieceStart);
			this.total = total;
			arc = 0;
			dashStart = 0;
			dashEnd = left < total ? left : total;
			for (int i = 0, o = 0; i < n; i += 6, o += stride) {
				if (i == seamAt) {
					startPattern(scale, 0);
					dashStart = arc;
					dashEnd = arc + left;
					if (dashEnd > total) dashEnd = total;
				}
				dash(b[i], b[i + 1], b[i + 2], b[i + 3], b[i + 4], b[i + 5], samples, o + 1, samples[o]);
			}
		}
		bufferSize = 0;
		pieceStart = pieceTotal = 0;
		seamAt = -1;
	}

	void moveTo (float x, float y) {
		if (fit || spans)
			flushBuffer();
		else {
			startPattern(1, pieceStart);
			pieceStart = pieceTotal = 0;
		}
		startX = this.x = x;
		startY = this.y = y;
	}

	void curveTo (float cx, float cy, float x, float y) {
		if (fit || spans) {
			int i = bufferSize;
			float[] b = buffer;
			if (b.length < i + 6) buffer = b = grow(b, i, 6);
			b[i] = this.x;
			b[i + 1] = this.y;
			b[i + 2] = cx;
			b[i + 3] = cy;
			b[i + 4] = x;
			b[i + 5] = y;
			bufferSize = i + 6;
		} else if (!binner.drop) {
			float[] lengths = this.lengths;
			float length = Quadratic.measure(this.x, this.y, cx, cy, x, y, lengths, 0);
			dash(this.x, this.y, cx, cy, x, y, lengths, 0, length);
		}
		this.x = x;
		this.y = y;
	}

	private void dash (float x1, float y1, float cx, float cy, float x, float y, float[] lengths, int o, float length) {
		if (binner.drop) return;
		int pieces = this.pieces;
		float t0 = 0, pos = 0, left = this.left, scale = this.scale, arc = this.arc, total = this.total;
		boolean on = this.on, down = this.down, spans = this.spans;
		float[] pattern = this.pattern;
		int index = this.index, count = patternCount;
		Sink output = this.output;
		int i = 1;
		while (pos + left < length) {
			pos += left;
			while (i < VECTOR_ARC_SAMPLES && lengths[o + i] < pos)
				i++;
			float t1 = Quadratic.interp(lengths, o, i, pos);
			if (on) {
				if (!down) {
					if (pieces++ == MAX_DASHES) {
						binner.drop = true;
						return;
					}
					if (spans) output.span(dashStart, dashEnd - dashStart, total);
				}
				Quadratic.piece(output, x1, y1, cx, cy, x, y, t0, t1, down);
				down = false;
			}
			on = !on;
			index++;
			if (index == count) index = 0;
			left = pattern[index] * scale;
			if (on && spans) {
				dashStart = arc + pos;
				dashEnd = dashStart + left;
				if (dashEnd > total) dashEnd = total;
			}
			t0 = t1;
		}
		left -= length - pos;
		if (left < 0) left = 0;
		if (on && t0 < 1) {
			if (!down) {
				if (pieces++ == MAX_DASHES) {
					binner.drop = true;
					return;
				}
				if (spans) output.span(dashStart, dashEnd - dashStart, total);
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

	void close () {
		if (x != startX || y != startY) lineTo(startX, startY);
	}

	void source (float length) {
		flushBuffer();
		output.source(length);
	}

	void span (float start, float length, float total) {
		flushBuffer();
		pieceStart = start;
		pieceTotal = total;
	}

	void seam () {
		if (fit || spans)
			seamAt = bufferSize;
		else
			restart();
	}

	void end () {
		if (fit || spans) flushBuffer();
		output.end();
	}
}
