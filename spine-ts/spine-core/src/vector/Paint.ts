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

import type { Sequence } from "../attachments/Sequence.js";
import { Painter } from "./Painter.js";
import type { ShapeAttachment } from "./ShapeAttachment.js";
import type { Style } from "./Style.js";

/** A {@link Style.gradient | gradient} or {@link Style.texture | texture} paint for a {@link Style} with anchors. */
export class Paint {
	private _type = PaintType.Linear;
	private _tile = Tile.Clamp;
	private _tileX = Tile.Clamp;
	private _tileY = Tile.Clamp;
	private _stops: number[] = [0, 1, 1, 1, 1, 1, 0, 0, 0, 1];

	/** Setup shift for a gradient paint before tiling, where 1 is the ramp's length. Positive is toward the linear end point,
	 * outward for radial and focal radial, and counterclockwise (y up) for conic. */
	offset = 0;

	/** Setup shift on X for a texture paint before tiling, where 1 is the image's width. Positive is toward the U axis point. */
	offsetX = 0;

	/** Setup shift on Y for a texture paint before tiling, where 1 is the image's height. Positive is toward the V axis point. */
	offsetY = 0;

	/** The offset in the {@link ShapeAttachment} world vertices of the paint's first anchor point. See {@link PaintType} for the
	 * points. */
	anchor = 0;

	/** The name used to find the {@link sequence} regions for {@link PaintType.Texture}. */
	path: string | null = null;

	/** The sequence that provides texture regions for a texture paint. */
	sequence: Sequence | null = null;

	get type (): PaintType {
		return this._type;
	}

	set type (type: PaintType) {
		if (type == null) throw new Error("type cannot be null.");
		this._type = type;
	}

	/** Tiling for a gradient paint. */
	get tile (): Tile {
		return this._tile;
	}

	set tile (tile: Tile) {
		if (tile == null) throw new Error("tile cannot be null.");
		this._tile = tile;
	}

	/** Tiling on X for a texture paint. */
	get tileX (): Tile {
		return this._tileX;
	}

	set tileX (tileX: Tile) {
		if (tileX == null) throw new Error("tileX cannot be null.");
		this._tileX = tileX;
	}

	/** Tiling on Y for a texture paint. */
	get tileY (): Tile {
		return this._tileY;
	}

	set tileY (tileY: Tile) {
		if (tileY == null) throw new Error("tileY cannot be null.");
		this._tileY = tileY;
	}

	/** Setup stops of a gradient, up to 16 position,r,g,b,a groups. Positions are 0 to 1 and don't decrease. Colors are straight
	 * alpha. Changing the count changes the style block layout. */
	get stops (): number[] {
		return this._stops;
	}

	set stops (stops: number[]) {
		if (stops == null) throw new Error("stops cannot be null.");
		if (stops.length % 5 !== 0) throw new Error(`stops length must be a multiple of 5: ${stops.length}`);
		if (stops.length > Painter.MAX_GRADIENT_STOPS * 5)
			throw new Error(`stops cannot exceed ${Painter.MAX_GRADIENT_STOPS}: ${stops.length / 5}`);
		this._stops = stops;
	}

	/** Returns a copy of the paint. */
	copy (): Paint {
		const copy = new Paint();
		copy._type = this._type;
		copy._tile = this._tile;
		copy._tileX = this._tileX;
		copy._tileY = this._tileY;
		copy.offset = this.offset;
		copy.offsetX = this.offsetX;
		copy.offsetY = this.offsetY;
		copy._stops = this._stops.slice();
		copy.anchor = this.anchor;
		copy.path = this.path;
		copy.sequence = this.sequence == null ? null : this.sequence.copy();
		return copy;
	}
}

/** Anchor points:
 * - linear start and end,
 * - radial center and a point on the radius,
 * - focal radial center, a point on the radius, and the focal point,
 * - conic center and the direction of angle 0,
 * - texture origin, U axis point, and V axis point. */
export enum PaintType { Linear, Radial, FocalRadial, Conic, Texture }

/** How a paint continues outside its 0 to 1 range: a gradient past its end points, a texture past its edges. None draws nothing
 * there, and nothing at all for degenerate anchors (coincident linear points, a zero radius, collinear texture points). */
export enum Tile { Clamp, Repeat, Reflect, None }
