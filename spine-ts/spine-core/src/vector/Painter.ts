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

import type { TextureRegion } from "../Texture.js";
import type { NumberArrayLike } from "../Utils.js";
import type { Binner } from "./Binner.js";
import { type Paint, PaintType, Tile } from "./Paint.js";

/** Writes a style's paint and feather records for {@link Binner}: {@link SlabPainter} into the data page, {@link PathPainter}
 * into the command values.
 * @internal */
export abstract class Painter {
	static readonly MAX_GRADIENT_STOPS = 16;
	static readonly MAX_OFFSET = 1e6;

	readonly binner: Binner;

	constructor (binner: Binner) {
		this.binner = binner;
	}

	/** @param blockPaint The paint's {@link Style.blockGradient} or {@link Style.blockTexture}. */
	abstract paint (paint: Paint, region: TextureRegion | null, points: NumberArrayLike, anchor: number, block: NumberArrayLike,
		blockPaint: number): number;

	/** Multiplies a gradient's record by the texture record written right after it, returning the style's paint record. */
	abstract chain (gradient: number, texture: number): number;

	/** Returns the feather record of a cache hit, whose offset is the capture's, already in bin space. */
	abstract feather (strength: number, binX: number, binY: number): number;

	/** Returns the feather record with the offset of the anchors at `anchor`. */
	abstract featherAnchored (points: NumberArrayLike, anchor: number, strength: number, inner: boolean): number;

	static anchorLength (type: PaintType): number {
		return type === PaintType.FocalRadial || type === PaintType.Texture ? 6 : 4;
	}

	/** True when the atlas packed the region's image rotated. */
	static rotated (region: TextureRegion): boolean {
		return region.degrees === 90;
	}

	/** Limits a stop position or color to 0-1. Timeline curves can take them past their keys. */
	static unit (value: number): number {
		return value < 0 ? 0 : value > 1 ? 1 : value;
	}

	/** Limits a paint offset and wraps periodic modes. */
	static offset (offset: number, tile: Tile): number {
		if (tile === Tile.Clamp || tile === Tile.None)
			return Number.isNaN(offset) ? 0 : Math.max(-Painter.MAX_OFFSET, Math.min(offset, Painter.MAX_OFFSET));
		const period = tile === Tile.Reflect ? 2 : 1;
		offset -= Math.floor(offset / period) * period;
		return offset >= 0 && offset < period ? offset : 0; // NaN from infinity, or rounded up to the period.
	}

	static stopCount (paint: Paint): number {
		const n = paint.stops.length / 5 | 0;
		return n > Painter.MAX_GRADIENT_STOPS ? Painter.MAX_GRADIENT_STOPS : n;
	}
}
