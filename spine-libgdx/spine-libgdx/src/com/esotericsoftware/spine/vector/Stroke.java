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
	/** Block indices of the stroke's keyable properties, relative to {@link #getBlockIndex()}, after the common properties. */
	static public final int WIDTH = 5, MITER_LIMIT = 6;
	/** Block indices relative to {@link #getBlockDash()}: the phase, then the pattern lengths. */
	static public final int DASH_PHASE = 0, DASH_PATTERN = 1;
	/** Block indices relative to {@link #getBlockTaper()}: the lengths, then the widths, then the eases. */
	static public final int TAPER_START_LENGTH = 0, TAPER_END_LENGTH = 1, TAPER_START_WIDTH = 2, TAPER_END_WIDTH = 3,
		TAPER_START_EASE = 4, TAPER_END_EASE = 5;

	float width = 1;
	Join join = Join.miter;
	Cap cap = Cap.butt;
	Align align = Align.center;
	float miterLimit = 4;
	@Null Dash dash;
	@Null Taper taper;

	int blockDash = -1, blockTaper = -1;

	public Stroke () {
	}

	public Stroke (Stroke other) {
		super(other);
		width = other.width;
		join = other.join;
		cap = other.cap;
		align = other.align;
		miterLimit = other.miterLimit;
		dash = other.dash == null ? null : new Dash(other.dash);
		taper = other.taper == null ? null : new Taper(other.taper);
	}

	int layout (int blockIndex) {
		super.layout(blockIndex);
		blockIndex += MITER_LIMIT + 1;
		if (dash != null) {
			blockDash = blockIndex;
			blockIndex += DASH_PATTERN + dash.pattern.length;
		} else
			blockDash = -1;
		if (taper != null) {
			blockTaper = blockIndex;
			blockIndex += TAPER_END_EASE + 1;
		} else
			blockTaper = -1;
		return layoutTail(blockIndex);
	}

	void write (float[] block) {
		super.write(block);
		block[blockIndex + WIDTH] = width;
		block[blockIndex + MITER_LIMIT] = miterLimit;
		if (blockDash != -1) {
			block[blockDash + DASH_PHASE] = dash.phase;
			System.arraycopy(dash.pattern, 0, block, blockDash + DASH_PATTERN, dash.pattern.length);
		}
		if (blockTaper != -1) {
			block[blockTaper + TAPER_START_LENGTH] = taper.startLength;
			block[blockTaper + TAPER_END_LENGTH] = taper.endLength;
			block[blockTaper + TAPER_START_WIDTH] = taper.startWidth;
			block[blockTaper + TAPER_END_WIDTH] = taper.endWidth;
			block[blockTaper + TAPER_START_EASE] = taper.startEase;
			block[blockTaper + TAPER_END_EASE] = taper.endEase;
		}
	}

	/** The stroke width. For a {@link #getLocal()} stroke in the shape's coordinates, else in world coordinates. */
	public float getWidth () {
		return width;
	}

	public void setWidth (float width) {
		this.width = width;
		if (blockIndex != -1) attachment.styleBlock[blockIndex + WIDTH] = width;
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
		if (blockIndex != -1) attachment.styleBlock[blockIndex + MITER_LIMIT] = miterLimit;
	}

	/** The dash pattern, or null for a solid stroke. */
	public @Null Dash getDash () {
		return dash;
	}

	/** Changes the style block layout: call {@link ShapeAttachment#updateStyleBlock()} after. */
	public void setDash (@Null Dash dash) {
		this.dash = dash;
	}

	/** The taper, or null for a uniform width. */
	public @Null Taper getTaper () {
		return taper;
	}

	/** Changes the style block layout: call {@link ShapeAttachment#updateStyleBlock()} after. */
	public void setTaper (@Null Taper taper) {
		this.taper = taper;
	}

	/** The dash properties' index in the style block, or -1. */
	public int getBlockDash () {
		return blockDash;
	}

	/** The taper properties' index in the style block, or -1. */
	public int getBlockTaper () {
		return blockTaper;
	}

	public void setDashPhase (float phase) {
		dash.phase = phase;
		if (blockDash != -1) attachment.styleBlock[blockDash + DASH_PHASE] = phase;
	}

	/** Sets a dash length. The pattern count is not keyable. */
	public void setDashLength (int index, float length) {
		dash.pattern[index] = length;
		if (blockDash != -1) attachment.styleBlock[blockDash + DASH_PATTERN + index] = length;
	}

	public void setTaperStart (float length, float width, float ease) {
		taper.startLength = length;
		taper.startWidth = width;
		taper.startEase = ease;
		if (blockTaper == -1) return;
		float[] block = attachment.styleBlock;
		block[blockTaper + TAPER_START_LENGTH] = length;
		block[blockTaper + TAPER_START_WIDTH] = width;
		block[blockTaper + TAPER_START_EASE] = ease;
	}

	public void setTaperEnd (float length, float width, float ease) {
		taper.endLength = length;
		taper.endWidth = width;
		taper.endEase = ease;
		if (blockTaper == -1) return;
		float[] block = attachment.styleBlock;
		block[blockTaper + TAPER_END_LENGTH] = length;
		block[blockTaper + TAPER_END_WIDTH] = width;
		block[blockTaper + TAPER_END_EASE] = ease;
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
