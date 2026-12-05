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

/** Cuts contours to a stroke's {@link Stroke.Trim} window. Runs before dashing, passing where each piece lies on its contour so
 * dashes keep their place. */
class Trimmer extends Sink {
	Sink output;

	private final ContourBuffer buffer = new ContourBuffer();
	private float start, end, offset;
	private boolean sequential, spans;

	private float[] segmentLengths = emptyf;
	private float[] contourLengths = emptyf;
	private final float[] lengths = new float[VECTOR_ARC_SAMPLES + 1];

	void begin (float start, float end, float offset, boolean sequential, boolean spans) {
		this.start = start;
		this.end = end;
		this.offset = offset;
		this.sequential = sequential;
		this.spans = spans;
		buffer.reset();
	}

	void moveTo (float x, float y) {
		buffer.moveTo(x, y);
	}

	void curveTo (float cx, float cy, float x, float y) {
		buffer.curveTo(cx, cy, x, y);
	}

	void close () {
		buffer.close();
	}

	void end () {
		trim();
		output.end();
	}

	private void trim () {
		float start = this.start, end = this.end;
		if (start < 0) start = 0;
		if (end > 1) end = 1;
		int cn = buffer.contoursSize, totalSegments = buffer.segmentsSize / 6;
		if (totalSegments == 0 || end <= start) return;
		float length = end - start, of = offset + (float)Math.floor(start + offset), w0 = start + of, w1 = end + of;
		if (w0 >= 1) {
			w0--;
			w1--;
		}
		float[] s = buffer.segments, segmentLengths = this.segmentLengths = size(this.segmentLengths, totalSegments);
		float[] contourLengths = this.contourLengths = size(this.contourLengths, cn);
		int[] contours = buffer.contours;
		float total = 0;
		for (int c = 0, i = 0, o = 0; c < cn; c++) {
			float contour = 0;
			for (int to = c + 1 < cn ? contours[c + 1] : totalSegments; i < to; i++, o += 6) {
				float segment = Quadratic.length(s[o], s[o + 1], s[o + 2], s[o + 3], s[o + 4], s[o + 5]);
				segmentLengths[i] = segment;
				contour += segment;
			}
			contourLengths[c] = contour;
			total += contour;
		}
		boolean[] closed = buffer.closed;
		if (length >= 1) {
			full(w0, w0 * total, contours, closed, cn, totalSegments);
			return;
		}
		if (sequential && cn > 1) {
			float a = w0 * total, b = w1 * total, pos = 0;
			for (int c = 0; c < cn; c++) {
				int from = contours[c], to = c + 1 < cn ? contours[c + 1] : totalSegments;
				float contour = contourLengths[c], a1 = a - pos, b1 = b - pos, a2 = a - total - pos, b2 = b - total - pos;
				pos += contour;
				if (closed[c] && ((a1 <= 0 && b1 >= contour) || (a2 <= 0 && b2 >= contour))) {
					if (emit(from, to, 0, contour, false, contour)) output.close();
				} else if (closed[c] && a1 > 0 && a1 < contour && b1 >= contour && a2 <= 0 && b2 > 0) {
					boolean down = emit(from, to, a1, contour, false, contour);
					crossSeam(down);
					emit(from, to, 0, b2, down, contour);
				} else {
					emit(from, to, a1, b1, false, contour);
					if (b > total) emit(from, to, a2, b2, false, contour);
				}
			}
		} else {
			for (int c = 0; c < cn; c++) {
				int from = contours[c], to = c + 1 < cn ? contours[c + 1] : totalSegments;
				float contour = contourLengths[c], a = w0 * contour, b = w1 * contour;
				if (b <= contour)
					emit(from, to, a, b, false, contour);
				else {
					boolean down = emit(from, to, a, contour, false, contour) && closed[c];
					crossSeam(down);
					emit(from, to, 0, b - contour, down, contour);
				}
			}
		}
	}

	private void crossSeam (boolean joined) {
		if (spans && joined) output.seam();
	}

	private void full (float w0, float start, int[] contours, boolean[] closed, int cn, int totalSegments) {
		float[] contourLengths = this.contourLengths;
		float pos = 0;
		for (int c = 0; c < cn; c++) {
			int from = contours[c], to = c + 1 < cn ? contours[c + 1] : totalSegments;
			float total = contourLengths[c], a = sequential ? start - pos : w0 * total;
			pos += total;
			boolean down;
			if (a > 0 && a < total) {
				down = emit(from, to, a, total, false, total) && closed[c];
				crossSeam(down);
				down = emit(from, to, 0, a, down, total);
			} else
				down = emit(from, to, 0, total, false, total);
			if (closed[c] && down) output.close();
		}
	}

	/** A span continuing past its first segment is set back from that segment's end by the length its sink measures, so later
	 * segments line up with the contour's. */
	private boolean emit (int from, int to, float a, float b, boolean down, float contour) {
		float[] s = buffer.segments, segmentLengths = this.segmentLengths, lengths = this.lengths;
		Sink output = this.output;
		float dist = 0;
		for (int i = from, o = from * 6; i < to && dist < b; i++, o += 6) {
			float next = dist + segmentLengths[i];
			if (next > a) {
				float t0 = 0, t1 = 1;
				if (a > dist || b < next) {
					Quadratic.measure(s[o], s[o + 1], s[o + 2], s[o + 3], s[o + 4], s[o + 5], lengths, 0);
					int k = 1;
					if (a > dist) {
						float length = a - dist;
						while (k < VECTOR_ARC_SAMPLES && lengths[k] < length)
							k++;
						t0 = Quadratic.interp(lengths, 0, k, length);
					}
					if (b < next) {
						float length = b - dist;
						while (k < VECTOR_ARC_SAMPLES && lengths[k] < length)
							k++;
						t1 = Quadratic.interp(lengths, 0, k, length);
					}
				}
				if (!down) {
					output.source(contour);
					if (spans) {
						float start = t1 < 1 ? (t0 > 0 ? a : dist)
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

	static private class ContourBuffer extends Sink {
		float[] segments = emptyf;
		int[] contours = emptyi;
		int segmentsSize, contoursSize;
		boolean[] closed = emptyb;

		void moveTo (float x, float y) {
			startX = this.x = x;
			startY = this.y = y;
			int s = segmentsSize / 6, c = contoursSize;
			if (c == 0 || contours[c - 1] != s) {
				if (contours.length < c + 1) contours = grow(contours, c, 1);
				if (closed.length < c + 1) closed = grow(closed, c, 1);
				contours[c] = s;
				contoursSize = c + 1;
			} else
				c--;
			closed[c] = false;
		}

		void curveTo (float cx, float cy, float x, float y) {
			int i = segmentsSize;
			float[] items = segments;
			if (items.length < i + 6) segments = items = grow(items, i, 6);
			items[i] = this.x;
			items[i + 1] = this.y;
			items[i + 2] = cx;
			items[i + 3] = cy;
			items[i + 4] = x;
			items[i + 5] = y;
			segmentsSize = i + 6;
			this.x = x;
			this.y = y;
		}

		void close () {
			if (x != startX || y != startY) lineTo(startX, startY);
			closed[contoursSize - 1] = true;
		}

		void end () {
		}

		void reset () {
			segmentsSize = 0;
			contoursSize = 0;
			startX = startY = x = y = 0;
		}
	}
}
