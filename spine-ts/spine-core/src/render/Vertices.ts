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

import type { SkeletonClipper } from "../SkeletonClipper.js";
import { MathUtils, type NumberArrayLike } from "../Utils.js";
import type { RenderConfig } from "./RenderConfig.js";
import { RenderSnapshot } from "./RenderSnapshot.js";

/** The geometry and colors of one raster draw, referencing arrays in place. Snapshot ranges are valid until the next
 * {@link RenderSnapshot.begin}, unclipped UVs and indices are the attachment's arrays.
 *
 * Before a {@link RenderSnapshot.RASTER} entry draws, apply {@link tint} with its tint state, then {@link additive} when its
 * blend mode is additive with PMA colors.
 * @internal */
export class Vertices {
	/** x,y pairs starting at {@link positionOffset}. */
	positions: NumberArrayLike | null = null;
	/** u,v pairs starting at {@link uvOffset}. */
	uvs: NumberArrayLike | null = null;
	/** Unsigned 16-bit triangle indices starting at {@link indexOffset}, relative to the draw's first vertex. */
	indices: ArrayLike<number> | null = null;
	positionOffset = 0;
	uvOffset = 0;
	indexOffset = 0;
	vertexCount = 0;
	indexCount = 0;
	/** The light color of every vertex, `0xRRGGBBAA`. */
	color = 0;
	/** The dark color of every vertex, `0xRRGGBBAA`. The dark alpha is how additive the draw is. */
	darkColor = 0;
	/** True if light and dark RGB were multiplied by source alpha. */
	pmaColors = false;

	clear () {
		this.positions = null;
		this.uvs = null;
		this.indices = null;
	}

	/** Folds the dark alpha into the light alpha, so PMA additive draws with normal blending. Not for
	 * {@link RenderConfig.linearColorSpace}, whose programs apply the dark alpha. */
	additive () {
		const light = this.color, dark = this.darkColor;
		this.color = light & 0xffffff00 | (((light & 0xff) * (255 - (dark & 0xff)) + 127) / 255 | 0);
		this.darkColor = dark & 0xffffff00;
	}

	/** Applies a frozen {@link RenderSnapshot.TINT_SIZE | tint state} to the colors. */
	tint (state: Float32Array, offset: number) {
		const TINT_MUL = RenderSnapshot.TINT_MUL, TINT_ADD = RenderSnapshot.TINT_ADD;
		if (state[offset + TINT_MUL] === 1 && state[offset + TINT_MUL + 1] === 1 && state[offset + TINT_MUL + 2] === 1
			&& state[offset + TINT_ADD] === 0 && state[offset + TINT_ADD + 1] === 0 && state[offset + TINT_ADD + 2] === 0
			&& state[offset + RenderSnapshot.TINT_ALPHA] === 1) return;
		const smulR = state[offset + TINT_MUL], smulG = state[offset + TINT_MUL + 1], smulB = state[offset + TINT_MUL + 2];
		const saddR = state[offset + TINT_ADD], saddG = state[offset + TINT_ADD + 1], saddB = state[offset + TINT_ADD + 2];
		const sa = state[offset + RenderSnapshot.TINT_ALPHA];
		const light = this.color;
		let lr = light >>> 24, lg = light >>> 16 & 0xff, lb = light >>> 8 & 0xff;
		const alpha = light & 0xff;
		const dark = this.darkColor;
		let dr = dark >>> 24, dg = dark >>> 16 & 0xff, db = dark >>> 8 & 0xff;
		if (this.pmaColors) {
			const ndr = dr * smulR + alpha * saddR;
			const ndg = dg * smulG + alpha * saddG;
			const ndb = db * smulB + alpha * saddB;
			lr = Math.max(0, (lr - dr) * smulR + ndr);
			lg = Math.max(0, (lg - dg) * smulG + ndg);
			lb = Math.max(0, (lb - db) * smulB + ndb);
			dr = Math.max(0, ndr);
			dg = Math.max(0, ndg);
			db = Math.max(0, ndb);
		} else if (sa !== 0) {
			const inv = 1 / sa, inv255 = 255 * inv;
			const mulR = smulR * inv, mulG = smulG * inv, mulB = smulB * inv;
			const addR = saddR * inv255, addG = saddG * inv255, addB = saddB * inv255;
			lr = Math.min(255, Math.max(0, lr * mulR + addR));
			lg = Math.min(255, Math.max(0, lg * mulG + addG));
			lb = Math.min(255, Math.max(0, lb * mulB + addB));
			dr = Math.min(255, Math.max(0, dr * mulR + addR));
			dg = Math.min(255, Math.max(0, dg * mulG + addG));
			db = Math.min(255, Math.max(0, db * mulB + addB));
		}
		this.color = MathUtils.rgba(lr, lg, lb, alpha * sa);
		this.darkColor = MathUtils.rgba(dr, dg, db, dark & 0xff); // Custom shaders may use dark alpha.
	}

	/** Source indices per clipTriangles call so the worst case output fits a vertex limit. At least one triangle, whose output can
	 * exceed the limit. */
	static clipChunk (clipper: SkeletonClipper, maxVertices: number): number {
		return Math.max(3, ((maxVertices / clipper.maxClippedVertices()) | 0) * 3);
	}
}
