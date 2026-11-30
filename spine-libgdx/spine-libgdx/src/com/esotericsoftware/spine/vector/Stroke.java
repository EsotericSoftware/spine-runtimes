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

import java.util.Arrays;

import com.badlogic.gdx.utils.Null;

/** A {@link ShapeAttachment} style that strokes the shape's contours. Open contours get caps, closed contours stroke the loop. */
public class Stroke extends Style {
	/** Block offsets of the stroke's keyable properties, relative to {@link #getOffset()}, after the common properties. */
	static public final int WIDTH = 5, MITER_LIMIT = 6;
	/** Block offsets relative to {@link #getDashOffset()}: the phase, then the pattern lengths. */
	static public final int DASH_PHASE = 0, DASH_PATTERN = 1;
	/** Block offsets relative to {@link #getTrimOffset()}. */
	static public final int TRIM_START = 0, TRIM_END = 1, TRIM_OFFSET = 2;
	/** Block offsets relative to {@link #getTaperOffset()}: the lengths, then the widths, then the eases. */
	static public final int TAPER_START_LENGTH = 0, TAPER_END_LENGTH = 1, TAPER_START_WIDTH = 2, TAPER_END_WIDTH = 3,
		TAPER_START_EASE = 4, TAPER_END_EASE = 5;

	float width = 1;
	Join join = Join.miter;
	Cap cap = Cap.butt;
	Align align = Align.center;
	float miterLimit = 4;
	boolean local = true;
	@Null Dash dash;
	@Null Trim trim;
	@Null Taper taper;

	int dashOffset = -1, trimOffset = -1, taperOffset = -1;

	public Stroke () {
	}

	public Stroke (Stroke other) {
		super(other);
		width = other.width;
		join = other.join;
		cap = other.cap;
		align = other.align;
		miterLimit = other.miterLimit;
		local = other.local;
		dash = other.dash == null ? null : new Dash(other.dash);
		trim = other.trim == null ? null : new Trim(other.trim);
		taper = other.taper == null ? null : new Taper(other.taper);
	}

	int layout (int offset) {
		super.layout(offset);
		offset += MITER_LIMIT + 1;
		if (dash != null) {
			dashOffset = offset;
			offset += DASH_PATTERN + dash.pattern.length;
		} else
			dashOffset = -1;
		if (trim != null) {
			trimOffset = offset;
			offset += TRIM_OFFSET + 1;
		} else
			trimOffset = -1;
		if (taper != null) {
			taperOffset = offset;
			offset += TAPER_END_EASE + 1;
		} else
			taperOffset = -1;
		return layoutTail(offset);
	}

	void write (float[] block) {
		super.write(block);
		block[offset + WIDTH] = width;
		block[offset + MITER_LIMIT] = miterLimit;
		if (dashOffset != -1) {
			block[dashOffset + DASH_PHASE] = dash.phase;
			System.arraycopy(dash.pattern, 0, block, dashOffset + DASH_PATTERN, dash.pattern.length);
		}
		if (trimOffset != -1) {
			block[trimOffset + TRIM_START] = trim.start;
			block[trimOffset + TRIM_END] = trim.end;
			block[trimOffset + TRIM_OFFSET] = trim.offset;
		}
		if (taperOffset != -1) {
			block[taperOffset + TAPER_START_LENGTH] = taper.startLength;
			block[taperOffset + TAPER_END_LENGTH] = taper.endLength;
			block[taperOffset + TAPER_START_WIDTH] = taper.startWidth;
			block[taperOffset + TAPER_END_WIDTH] = taper.endWidth;
			block[taperOffset + TAPER_START_EASE] = taper.startEase;
			block[taperOffset + TAPER_END_EASE] = taper.endEase;
		}
	}

	/** The stroke width. For a {@link #getLocal()} stroke in the shape's coordinates, else in world coordinates. */
	public float getWidth () {
		return width;
	}

	public void setWidth (float width) {
		this.width = width;
		if (offset != -1) attachment.styleBlock[offset + WIDTH] = width;
	}

	public Join getJoin () {
		return join;
	}

	public void setJoin (Join join) {
		this.join = join;
	}

	public Cap getCap () {
		return cap;
	}

	public void setCap (Cap cap) {
		this.cap = cap;
	}

	public Align getAlign () {
		return align;
	}

	public void setAlign (Align align) {
		this.align = align;
	}

	/** Maximum miter or miter-clip length in stroke widths, 1 or more. */
	public float getMiterLimit () {
		return miterLimit;
	}

	public void setMiterLimit (float miterLimit) {
		this.miterLimit = miterLimit;
		if (offset != -1) attachment.styleBlock[offset + MITER_LIMIT] = miterLimit;
	}

	/** True if stroking occurs in shape space, where bone scale affects width. Otherwise it occurs in world space with uniform
	 * width despite bone scale or shear. */
	public boolean getLocal () {
		return local;
	}

	public void setLocal (boolean local) {
		this.local = local;
	}

	/** The dash pattern, or null for a solid stroke. */
	public @Null Dash getDash () {
		return dash;
	}

	/** Changes the style block layout: call {@link ShapeAttachment#updateStyleBlock()} after. */
	public void setDash (@Null Dash dash) {
		this.dash = dash;
	}

	/** The trim window, or null for the whole path. */
	public @Null Trim getTrim () {
		return trim;
	}

	/** Changes the style block layout: call {@link ShapeAttachment#updateStyleBlock()} after. */
	public void setTrim (@Null Trim trim) {
		this.trim = trim;
	}

	/** The taper, or null for a uniform width. */
	public @Null Taper getTaper () {
		return taper;
	}

	/** Changes the style block layout: call {@link ShapeAttachment#updateStyleBlock()} after. */
	public void setTaper (@Null Taper taper) {
		this.taper = taper;
	}

	/** The dash properties offset in the style block, or -1. */
	public int getDashOffset () {
		return dashOffset;
	}

	/** The trim properties offset in the style block, or -1. */
	public int getTrimOffset () {
		return trimOffset;
	}

	/** The taper properties offset in the style block, or -1. */
	public int getTaperOffset () {
		return taperOffset;
	}

	public void setDashPhase (float phase) {
		dash.phase = phase;
		if (dashOffset != -1) attachment.styleBlock[dashOffset + DASH_PHASE] = phase;
	}

	/** Sets a dash length. The pattern count is not keyable. */
	public void setDashLength (int index, float length) {
		dash.pattern[index] = length;
		if (dashOffset != -1) attachment.styleBlock[dashOffset + DASH_PATTERN + index] = length;
	}

	public void setTrimStart (float start) {
		trim.start = start;
		if (trimOffset != -1) attachment.styleBlock[trimOffset + TRIM_START] = start;
	}

	public void setTrimEnd (float end) {
		trim.end = end;
		if (trimOffset != -1) attachment.styleBlock[trimOffset + TRIM_END] = end;
	}

	public void setTrimOffset (float offset) {
		trim.offset = offset;
		if (trimOffset != -1) attachment.styleBlock[trimOffset + TRIM_OFFSET] = offset;
	}

	public void setTaperStart (float length, float width, float ease) {
		taper.startLength = length;
		taper.startWidth = width;
		taper.startEase = ease;
		if (taperOffset == -1) return;
		float[] block = attachment.styleBlock;
		block[taperOffset + TAPER_START_LENGTH] = length;
		block[taperOffset + TAPER_START_WIDTH] = width;
		block[taperOffset + TAPER_START_EASE] = ease;
	}

	public void setTaperEnd (float length, float width, float ease) {
		taper.endLength = length;
		taper.endWidth = width;
		taper.endEase = ease;
		if (taperOffset == -1) return;
		float[] block = attachment.styleBlock;
		block[taperOffset + TAPER_END_LENGTH] = length;
		block[taperOffset + TAPER_END_WIDTH] = width;
		block[taperOffset + TAPER_END_EASE] = ease;
	}

	static float reach (float width, Join join, float miterLimit) {
		float miter = Math.max(miterLimit, 1); // Timeline curves can take it under 1, where it draws as 1.
		if (join == Join.miter || join == Join.miterClip) return width * miter;
		if (join == Join.arc) return width * (float)Math.sqrt(1 + miter * miter);
		return width;
	}

	/** How stroke segments connect at corners. */
	static public enum Join {
		bevel, none, scallop, miter, miterClip, arc, round;

		static public final Join[] values = values();
	}

	/** How open stroke ends are capped. */
	static public enum Cap {
		butt, square, triangle, round, arc;

		static public final Cap[] values = values();
	}

	/** Stroke placement relative to the path. Open paths align by orientation, the filled side is left of travel. */
	static public enum Align {
		center, inside, outside;

		static public final Align[] values = values();
	}

	/** A dash pattern: alternating on/off lengths walked along each contour, odd counts flipping parity per cycle. A {@link Trim}
	 * hides dashes without moving them. */
	static public class Dash {
		float[] pattern = {10, 10};
		float phase;
		boolean fit;

		public Dash () {
		}

		public Dash (Dash other) {
			pattern = Arrays.copyOf(other.pattern, other.pattern.length);
			phase = other.phase;
			fit = other.fit;
		}

		/** Alternating on/off lengths. Zero lengths render as dots (the cap shape). */
		public float[] getPattern () {
			return pattern;
		}

		public void setPattern (float[] pattern) {
			if (pattern == null) throw new IllegalArgumentException("pattern cannot be null.");
			if (pattern.length == 0) throw new IllegalArgumentException("pattern cannot be empty.");
			this.pattern = pattern;
		}

		/** Distance into the pattern where dashing starts. Any value: dashing wraps it to the period, the sum of the pattern
		 * lengths, doubled for an odd count. */
		public float getPhase () {
			return phase;
		}

		public void setPhase (float phase) {
			this.phase = phase;
		}

		/** When true the pattern is scaled per contour so whole periods meet at the seam. Trimmed pieces keep their contour's
		 * scale. */
		public boolean getFit () {
			return fit;
		}

		public void setFit (boolean fit) {
			this.fit = fit;
		}
	}

	/** Keeps a normalized arc-length window [start, end], shifted by offset, before any {@link Dash}. */
	static public class Trim {
		float start, end = 1, offset;
		boolean sequential;

		public Trim () {
		}

		public Trim (Trim other) {
			start = other.start;
			end = other.end;
			offset = other.offset;
			sequential = other.sequential;
		}

		public float getStart () {
			return start;
		}

		public void setStart (float start) {
			this.start = start;
		}

		public float getEnd () {
			return end;
		}

		public void setEnd (float end) {
			this.end = end;
		}

		public float getOffset () {
			return offset;
		}

		public void setOffset (float offset) {
			this.offset = offset;
		}

		/** When true all contours are measured as one length, the window can span contours. */
		public boolean getSequential () {
			return sequential;
		}

		public void setSequential (boolean sequential) {
			this.sequential = sequential;
		}
	}

	/** Narrows the stroke toward both ends of each open contour it draws, including trim pieces. Dashes take the widths the stroke
	 * would have without them. Closed contours narrow toward their first point. A trim showing the whole contour still cuts it at
	 * the trim's start (start + offset), where a closed contour then narrows and an open one pinches. A length shorter than half
	 * the stroke width narrows proportionally less. A relative length is a fraction of the untrimmed contour. */
	static public class Taper {
		float startLength = 0.25f, endLength = 0.25f, startWidth, endWidth, startEase = 1, endEase = 1;
		boolean relative = true;

		public Taper () {
		}

		public Taper (Taper other) {
			startLength = other.startLength;
			endLength = other.endLength;
			startWidth = other.startWidth;
			endWidth = other.endWidth;
			startEase = other.startEase;
			endEase = other.endEase;
			relative = other.relative;
		}

		public float getStartLength () {
			return startLength;
		}

		public void setStartLength (float startLength) {
			this.startLength = startLength;
		}

		public float getEndLength () {
			return endLength;
		}

		public void setEndLength (float endLength) {
			this.endLength = endLength;
		}

		/** The width at the start, as a fraction of the stroke width from 0 to 1. */
		public float getStartWidth () {
			return startWidth;
		}

		public void setStartWidth (float startWidth) {
			this.startWidth = startWidth;
		}

		/** The width at the end, as a fraction of the stroke width from 0 to 1. */
		public float getEndWidth () {
			return endWidth;
		}

		public void setEndWidth (float endWidth) {
			this.endWidth = endWidth;
		}

		/** How the start narrows, from -1 to 1: -1 is pointy, 0 linear, and 1 round, meeting the full width smoothly. */
		public float getStartEase () {
			return startEase;
		}

		public void setStartEase (float startEase) {
			this.startEase = startEase;
		}

		/** How the end narrows, from -1 to 1: -1 is pointy, 0 linear, and 1 round, meeting the full width smoothly. */
		public float getEndEase () {
			return endEase;
		}

		public void setEndEase (float endEase) {
			this.endEase = endEase;
		}

		/** When true, the lengths are fractions of each contour's length from 0 to 1, else stroke units. */
		public boolean getRelative () {
			return relative;
		}

		public void setRelative (boolean relative) {
			this.relative = relative;
		}
	}
}
