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

import { BlendMode } from "@esotericsoftware/spine-core";
import {
	GL_DST_COLOR, GL_FUNC_ADD, GL_FUNC_REVERSE_SUBTRACT, GL_MAX, GL_MIN, GL_ONE, GL_ONE_MINUS_DST_COLOR, GL_ONE_MINUS_SRC_ALPHA,
	GL_ONE_MINUS_SRC_COLOR, GL_SRC_ALPHA, GL_SRC_COLOR, GL_ZERO
} from "./GL.js";
import type { SpineBatch } from "./SpineBatch.js";

/** The simple modes' values, then normal's for each special mode. */
function table (...simple: number[]): readonly number[] {
	const table: number[] = [];
	for (let i = 0; i < BlendMode.Hidden; i++)
		table.push(i < simple.length ? simple[i] : simple[0]);
	return table;
}

/** GL blend factors and equations of the {@link BlendMode}s, by value. {@link BlendMode.isSpecial | Special} modes have no
 * blend state, their entries are unused. Modes other than normal preserve the destination alpha. The alpha equation is always
 * `FUNC_ADD`. `MIN` (darken) and `MAX` (lighten) ignore the factors: the source color must be premultiplied, over white (rgb +
 * 1 - alpha) for darken. Linear burn's `FUNC_REVERSE_SUBTRACT` needs the source color inverted (alpha - rgb, straight 1 - rgb).
 * Multiply2's factors double the product, so its source color must be over 50% gray, halved (rgb + (1 - alpha) / 2, straight
 * alpha * rgb + (1 - alpha) / 2). */
export class WebGLBlend {
	/** Source color factor for straight and premultiplied output. */
	static readonly SOURCE = table(GL_SRC_ALPHA, GL_SRC_ALPHA, GL_DST_COLOR, GL_DST_COLOR, GL_ONE, GL_ONE, GL_ONE, GL_SRC_ALPHA,
		GL_ONE_MINUS_DST_COLOR, GL_SRC_ALPHA);
	static readonly PMA_SOURCE = table(GL_ONE, GL_ONE, GL_DST_COLOR, GL_DST_COLOR, GL_ONE, GL_ONE, GL_ONE, GL_ONE,
		GL_ONE_MINUS_DST_COLOR, GL_ONE);
	static readonly DEST_COLOR = table(GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA, GL_SRC_COLOR, GL_ONE_MINUS_SRC_COLOR,
		GL_ONE, GL_ONE, GL_ONE, GL_ONE_MINUS_SRC_COLOR, GL_ONE);
	static readonly SOURCE_ALPHA = table(GL_ONE, GL_ZERO, GL_ZERO, GL_ZERO, GL_ZERO, GL_ZERO, GL_ZERO, GL_ZERO, GL_ZERO, GL_ZERO);
	static readonly DEST_ALPHA = table(GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE, GL_ONE, GL_ONE, GL_ONE, GL_ONE, GL_ONE, GL_ONE,
		GL_ONE);
	static readonly EQUATION = table(GL_FUNC_ADD, GL_FUNC_ADD, GL_FUNC_ADD, GL_FUNC_ADD, GL_FUNC_ADD, GL_MIN, GL_MAX,
		GL_FUNC_REVERSE_SUBTRACT, GL_FUNC_ADD, GL_FUNC_REVERSE_SUBTRACT);

	private constructor () {
	}

	static apply (batch: SpineBatch, mode: number, pmaColors: boolean) {
		batch.setBlendFunctionSeparate(pmaColors ? WebGLBlend.PMA_SOURCE[mode] : WebGLBlend.SOURCE[mode], WebGLBlend.DEST_COLOR[mode],
			WebGLBlend.SOURCE_ALPHA[mode], WebGLBlend.DEST_ALPHA[mode]);
	}
}
