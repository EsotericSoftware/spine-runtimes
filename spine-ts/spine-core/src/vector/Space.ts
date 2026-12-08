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

import { Binner } from "./Binner.js";
import { ShapeCompiler } from "./ShapeCompiler.js";

/** The smallest positive normal 32-bit float. */
const MIN_NORMAL = 1.1754943508222875e-38;

/** @internal */
export class Space {
	a = 0;
	b = 0;
	c = 0;
	d = 0;
	worldX = 0;
	worldY = 0;
	private ppu = -1;
	padScale = 1; // Pads over the tolerance: the view's max over min scale.
	det = 0;
	aaPadX = 0;
	aaPadY = 0;
	pixelSize = 0;
	degenerate = false;

	/** @param pixelsPerUnit The view's maximum scale, for tolerances.
	 * @param padScale The view's maximum over minimum scale: pads cover the antialiasing on its most compressed axis. */
	set (a: number, b: number, c: number, d: number, worldX: number, worldY: number, pixelsPerUnit: number, padScale: number): Space {
		this.worldX = worldX;
		this.worldY = worldY;
		if (a !== this.a || b !== this.b || c !== this.c || d !== this.d) {
			this.a = a;
			this.b = b;
			this.c = c;
			this.d = d;
		} else if (pixelsPerUnit === this.ppu && padScale === this.padScale) //
			return this;
		this.ppu = pixelsPerUnit;
		this.padScale = padScale;

		let det = a * d - b * c;
		if (det < 0) det = -det;
		this.det = det;

		const scaleX = Math.sqrt(a * a + c * c), scaleY = Math.sqrt(b * b + d * d);
		// Inverted so NaN is degenerate. A subnormal det means the scales underflowed.
		this.degenerate = !(det >= MIN_NORMAL && det > ShapeCompiler.E6 * scaleX * scaleY);

		let pad = Binner.AA_PAD * padScale / (pixelsPerUnit * (this.degenerate ? ShapeCompiler.E6 : det)); // Exact for tiny scales too.
		this.aaPadX = pad * scaleY;
		this.aaPadY = pad * scaleX;
		if (!this.degenerate && !(this.aaPadX < Infinity && this.aaPadY < Infinity)) {
			this.degenerate = true; // Overflowed: infinite pads would match any cache tolerance.
			pad = Binner.AA_PAD * padScale / (pixelsPerUnit * ShapeCompiler.E6);
			this.aaPadX = pad * scaleY;
			this.aaPadY = pad * scaleX;
		}

		const size = pixelsPerUnit * Space.maxScale(a, b, c, d);
		this.pixelSize = size > 0 ? 1 / size : 0;
		return this;
	}

	static maxScale (a: number, b: number, c: number, d: number): number {
		const p = a + d, q = b - c, r = a - d, s = b + c;
		return (Math.sqrt(p * p + q * q) + Math.sqrt(r * r + s * s)) * 0.5;
	}

	static minScale (a: number, b: number, c: number, d: number): number {
		const p = a + d, q = b - c, r = a - d, s = b + c;
		return Math.abs(Math.sqrt(p * p + q * q) - Math.sqrt(r * r + s * s)) * 0.5;
	}
}
