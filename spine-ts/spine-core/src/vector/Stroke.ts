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
import { Style } from "./Style.js";

/** A {@link ShapeAttachment} style that strokes the shape's contours. Open contours get caps, closed contours stroke the loop. */
export class Stroke extends Style {
	/** Block offsets of the stroke's keyable properties, relative to {@link offset}, after the common properties. */
	static readonly WIDTH = 5;
	static readonly MITER_LIMIT = 6;
	/** Block offsets relative to {@link blockDash}: the phase, then the pattern lengths. */
	static readonly DASH_PHASE = 0;
	static readonly DASH_PATTERN = 1;
	/** Block offsets relative to {@link blockTaper}: the lengths, then the widths, then the eases. */
	static readonly TAPER_START_LENGTH = 0;
	static readonly TAPER_END_LENGTH = 1;
	static readonly TAPER_START_WIDTH = 2;
	static readonly TAPER_END_WIDTH = 3;
	static readonly TAPER_START_EASE = 4;
	static readonly TAPER_END_EASE = 5;

	private width = 1;
	join = Join.Miter;
	cap = Cap.Butt;
	align = Align.Center;
	private miterLimit = 4;

	/** The dash pattern, or null for a solid stroke. Changing it changes the style block layout: call
	 * {@link ShapeAttachment.updateStyleBlock} after. */
	dash: Dash | null = null;

	/** The taper, or null for a uniform width. Changing it changes the style block layout: call
	 * {@link ShapeAttachment.updateStyleBlock} after. */
	taper: Taper | null = null;

	/** The dash properties offset in the style block, or -1. */
	blockDash = -1;

	/** The taper properties offset in the style block, or -1. */
	blockTaper = -1;

	/** Returns a copy of this stroke. */
	copy (): Stroke {
		const copy = new Stroke();
		this.copyStyleTo(copy);
		copy.width = this.width;
		copy.join = this.join;
		copy.cap = this.cap;
		copy.align = this.align;
		copy.miterLimit = this.miterLimit;
		copy.dash = this.dash == null ? null : this.dash.copy();
		copy.taper = this.taper == null ? null : this.taper.copy();
		return copy;
	}

	override layout (offset: number): number {
		super.layout(offset);
		offset += Stroke.MITER_LIMIT + 1;
		if (this.dash != null) {
			this.blockDash = offset;
			offset += Stroke.DASH_PATTERN + this.dash.pattern.length;
		} else
			this.blockDash = -1;
		if (this.taper != null) {
			this.blockTaper = offset;
			offset += Stroke.TAPER_END_EASE + 1;
		} else
			this.blockTaper = -1;
		return this.layoutTail(offset);
	}

	override write (block: NumberArrayLike) {
		super.write(block);
		block[this.blockIndex + Stroke.WIDTH] = this.width;
		block[this.blockIndex + Stroke.MITER_LIMIT] = this.miterLimit;
		const dash = this.dash, taper = this.taper;
		if (this.blockDash !== -1 && dash != null) {
			block[this.blockDash + Stroke.DASH_PHASE] = dash.phase;
			for (let i = 0, n = dash.pattern.length; i < n; i++)
				block[this.blockDash + Stroke.DASH_PATTERN + i] = dash.pattern[i];
		}
		if (this.blockTaper !== -1 && taper != null) {
			block[this.blockTaper + Stroke.TAPER_START_LENGTH] = taper.startLength;
			block[this.blockTaper + Stroke.TAPER_END_LENGTH] = taper.endLength;
			block[this.blockTaper + Stroke.TAPER_START_WIDTH] = taper.startWidth;
			block[this.blockTaper + Stroke.TAPER_END_WIDTH] = taper.endWidth;
			block[this.blockTaper + Stroke.TAPER_START_EASE] = taper.startEase;
			block[this.blockTaper + Stroke.TAPER_END_EASE] = taper.endEase;
		}
	}

	/** The stroke width. For a {@link Style.local | local} stroke in the shape's coordinates, else in world coordinates. */
	getWidth (): number {
		return this.width;
	}

	setWidth (width: number) {
		this.width = width;
		// biome-ignore lint/style/noNonNullAssertion: the index is set only when the style is in an attachment
		if (this.blockIndex !== -1) this.attachment!.styleBlock[this.blockIndex + Stroke.WIDTH] = width;
	}

	/** Maximum miter or miter-clip length in stroke widths, 1 or more. */
	getMiterLimit (): number {
		return this.miterLimit;
	}

	setMiterLimit (miterLimit: number) {
		this.miterLimit = miterLimit;
		// biome-ignore lint/style/noNonNullAssertion: the index is set only when the style is in an attachment
		if (this.blockIndex !== -1) this.attachment!.styleBlock[this.blockIndex + Stroke.MITER_LIMIT] = miterLimit;
	}

	setDashPhase (phase: number) {
		// biome-ignore lint/style/noNonNullAssertion: requires a dash
		this.dash!.phase = phase;
		// biome-ignore lint/style/noNonNullAssertion: the index is set only when the style is in an attachment
		if (this.blockDash !== -1) this.attachment!.styleBlock[this.blockDash + Stroke.DASH_PHASE] = phase;
	}

	/** Sets a dash length. The pattern count is not keyable. */
	setDashLength (index: number, length: number) {
		// biome-ignore lint/style/noNonNullAssertion: requires a dash
		this.dash!.pattern[index] = length;
		// biome-ignore lint/style/noNonNullAssertion: the index is set only when the style is in an attachment
		if (this.blockDash !== -1) this.attachment!.styleBlock[this.blockDash + Stroke.DASH_PATTERN + index] = length;
	}

	setTaperStart (length: number, width: number, ease: number) {
		// biome-ignore lint/style/noNonNullAssertion: requires a taper
		const taper = this.taper!;
		taper.startLength = length;
		taper.startWidth = width;
		taper.startEase = ease;
		if (this.blockTaper === -1) return;
		// biome-ignore lint/style/noNonNullAssertion: the index is set only when the style is in an attachment
		const block = this.attachment!.styleBlock;
		block[this.blockTaper + Stroke.TAPER_START_LENGTH] = length;
		block[this.blockTaper + Stroke.TAPER_START_WIDTH] = width;
		block[this.blockTaper + Stroke.TAPER_START_EASE] = ease;
	}

	setTaperEnd (length: number, width: number, ease: number) {
		// biome-ignore lint/style/noNonNullAssertion: requires a taper
		const taper = this.taper!;
		taper.endLength = length;
		taper.endWidth = width;
		taper.endEase = ease;
		if (this.blockTaper === -1) return;
		// biome-ignore lint/style/noNonNullAssertion: the index is set only when the style is in an attachment
		const block = this.attachment!.styleBlock;
		block[this.blockTaper + Stroke.TAPER_END_LENGTH] = length;
		block[this.blockTaper + Stroke.TAPER_END_WIDTH] = width;
		block[this.blockTaper + Stroke.TAPER_END_EASE] = ease;
	}

	/** The distance the stroke reaches from the path, for a width, join, and miter limit. */
	static reach (width: number, join: Join, miterLimit: number): number {
		const miter = Math.max(miterLimit, 1); // Timeline curves can take it under 1, where it draws as 1.
		if (join === Join.Miter || join === Join.MiterClip) return width * miter;
		if (join === Join.Arc) return width * Math.sqrt(1 + miter * miter);
		return width;
	}
}

/** How stroke segments connect at corners. */
export enum Join { Bevel, None, Scallop, Miter, MiterClip, Arc, Round }

/** How open stroke ends are capped. */
export enum Cap { Butt, Square, Triangle, Round, Arc }

/** Stroke placement relative to the path. Open paths align by orientation, the filled side is left of travel. */
export enum Align { Center, Inside, Outside }

/** A dash pattern: alternating on/off lengths walked along each contour, odd counts flipping parity per cycle. A
 * {@link Style.trim | trim} hides dashes without moving them. */
export class Dash {
	private _pattern: number[] = [10, 10];

	/** Distance into the pattern where dashing starts. Any value: dashing wraps it to the period, the sum of the pattern lengths,
	 * doubled for an odd count. */
	phase = 0;

	/** When true the pattern is scaled per contour so whole periods meet at the seam. Trimmed pieces keep their contour's scale. */
	fit = false;

	/** Alternating on/off lengths. Zero lengths render as dots (the cap shape). */
	get pattern (): number[] {
		return this._pattern;
	}

	set pattern (pattern: number[]) {
		if (pattern == null) throw new Error("pattern cannot be null.");
		if (pattern.length === 0) throw new Error("pattern cannot be empty.");
		this._pattern = pattern;
	}

	/** Returns a copy of this dash. */
	copy (): Dash {
		const copy = new Dash();
		copy._pattern = this._pattern.slice();
		copy.phase = this.phase;
		copy.fit = this.fit;
		return copy;
	}
}

/** Narrows the stroke toward both ends of each open contour it draws, including trim pieces. Dashes take the widths the stroke
 * would have without them. Closed contours narrow toward their first point. A trim showing the whole contour still cuts it at
 * the trim's start (start + offset), where a closed contour then narrows and an open one pinches. A length shorter than half the
 * stroke width narrows proportionally less. A relative length is a fraction of the untrimmed contour. */
export class Taper {
	startLength = 0.25;
	endLength = 0.25;

	/** The width at the start, as a fraction of the stroke width from 0 to 1. */
	startWidth = 0;

	/** The width at the end, as a fraction of the stroke width from 0 to 1. */
	endWidth = 0;

	/** How the start narrows, from -1 to 1: -1 is pointy, 0 linear, and 1 round, meeting the full width smoothly. */
	startEase = 1;

	/** How the end narrows, from -1 to 1: -1 is pointy, 0 linear, and 1 round, meeting the full width smoothly. */
	endEase = 1;

	/** When true, the lengths are fractions of each contour's length from 0 to 1, else stroke units. */
	relative = true;

	/** Returns a copy of this taper. */
	copy (): Taper {
		const copy = new Taper();
		copy.startLength = this.startLength;
		copy.endLength = this.endLength;
		copy.startWidth = this.startWidth;
		copy.endWidth = this.endWidth;
		copy.startEase = this.startEase;
		copy.endEase = this.endEase;
		copy.relative = this.relative;
		return copy;
	}
}
