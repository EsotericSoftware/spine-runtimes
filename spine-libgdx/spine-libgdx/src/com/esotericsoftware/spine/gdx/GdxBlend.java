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

package com.esotericsoftware.spine.gdx;

import static com.badlogic.gdx.graphics.GL20.*;
import static com.badlogic.gdx.graphics.GL30.*;

import com.badlogic.gdx.graphics.g2d.Batch;

import com.esotericsoftware.spine.BlendMode;

/** GL blend factors and equations of the {@link BlendMode}s, by ordinal. {@link BlendMode#isSpecial() Special} modes have no
 * blend state, their entries are unused. Modes other than normal preserve the destination alpha. The alpha equation is always
 * GL_FUNC_ADD. GL_MIN (darken) and GL_MAX (lighten) ignore the factors: the source color must be premultiplied, over white (rgb +
 * 1 - alpha) for darken. Linear burn's GL_FUNC_REVERSE_SUBTRACT needs the source color inverted (alpha - rgb, straight 1 - rgb).
 * Multiply2's factors double the product, so its source color must be over 50% gray, halved (rgb + (1 - alpha) / 2, straight
 * alpha * rgb + (1 - alpha) / 2). */
public final class GdxBlend {
	/** Source color factor for straight and premultiplied output. */
	static public final int[] SOURCE = table(GL_SRC_ALPHA, GL_SRC_ALPHA, GL_DST_COLOR, GL_DST_COLOR, GL_ONE, GL_ONE, GL_ONE,
		GL_SRC_ALPHA, GL_ONE_MINUS_DST_COLOR, GL_SRC_ALPHA);
	static public final int[] PMA_SOURCE = table(GL_ONE, GL_ONE, GL_DST_COLOR, GL_DST_COLOR, GL_ONE, GL_ONE, GL_ONE, GL_ONE,
		GL_ONE_MINUS_DST_COLOR, GL_ONE);
	static public final int[] DEST_COLOR = table(GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA, GL_SRC_COLOR,
		GL_ONE_MINUS_SRC_COLOR, GL_ONE, GL_ONE, GL_ONE, GL_ONE_MINUS_SRC_COLOR, GL_ONE);
	static public final int[] SOURCE_ALPHA = table(GL_ONE, GL_ZERO, GL_ZERO, GL_ZERO, GL_ZERO, GL_ZERO, GL_ZERO, GL_ZERO, GL_ZERO,
		GL_ZERO);
	static public final int[] DEST_ALPHA = table(GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE, GL_ONE, GL_ONE, GL_ONE, GL_ONE, GL_ONE,
		GL_ONE, GL_ONE);
	static public final int[] EQUATION = table(GL_FUNC_ADD, GL_FUNC_ADD, GL_FUNC_ADD, GL_FUNC_ADD, GL_FUNC_ADD, GL_MIN, GL_MAX,
		GL_FUNC_REVERSE_SUBTRACT, GL_FUNC_ADD, GL_FUNC_REVERSE_SUBTRACT);

	private GdxBlend () {
	}

	/** The simple modes' values, then normal's for each special mode. */
	static private int[] table (int... simple) {
		int[] table = new int[BlendMode.BLEND_HIDDEN];
		for (int i = 0; i < table.length; i++)
			table[i] = i < simple.length ? simple[i] : simple[0];
		return table;
	}

	static public void apply (Batch batch, int mode, boolean pmaColors) {
		batch.setBlendFunctionSeparate(pmaColors ? PMA_SOURCE[mode] : SOURCE[mode], DEST_COLOR[mode], SOURCE_ALPHA[mode],
			DEST_ALPHA[mode]);
	}
}
