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

package com.esotericsoftware.spine;

/** Determines how images are blended with existing pixels when drawn. Modes other than normal preserve the destination alpha, so
 * never change coverage, eg when rendering to a transparent target. Darken and lighten need min and max blending, else they blend
 * as normal. Linear burn needs the shader to invert its output. Multiply2 multiplies by twice the color, so 50% gray has no
 * effect, and needs the shader to output its color over 50% gray, halved.
 * <p>
 * The modes from darkerColor to luminosity are {@link #isSpecial() special}: they read the pixels they draw over, so a slot or
 * {@link GroupData#getCombine() combined group} with one is rendered to a buffer and blended as a whole with what its enclosing
 * combined group has drawn below it. Without an enclosing combined group, or where the mode isn't supported, the fallback blend
 * mode is used instead ({@link SlotPose#getBlendFallback()}, {@link GroupPose#getBlendFallback()}).
 * <p>
 * Hidden doesn't draw a slot's attachment or, combined or not, the attachments in a group ({@link Slot#isHidden()}). They can
 * still be a group's clip source, and attachments that aren't drawn, such as clipping and scissor, still apply. */
public enum BlendMode {
	normal, additive, multiply, multiply2, screen, darken, lighten, subtract, exclusion, linearBurn, //
	darkerColor, colorBurn, lighterColor, colorDodge, overlay, softLight, hardLight, vividLight, linearLight, pinLight, hardMix,
	difference, divide, hue, saturation, color, luminosity, //
	hidden;

	static public final BlendMode[] values = values();
	static public final int BLEND_NORMAL = normal.ordinal();
	static public final int BLEND_ADDITIVE = additive.ordinal();
	static public final int BLEND_MULTIPLY = multiply.ordinal();
	static public final int BLEND_MULTIPLY2 = multiply2.ordinal();
	static public final int BLEND_SCREEN = screen.ordinal();
	static public final int BLEND_DARKEN = darken.ordinal();
	static public final int BLEND_LIGHTEN = lighten.ordinal();
	static public final int BLEND_SUBTRACT = subtract.ordinal();
	static public final int BLEND_EXCLUSION = exclusion.ordinal();
	static public final int BLEND_LINEAR_BURN = linearBurn.ordinal();
	static public final int BLEND_DARKER_COLOR = darkerColor.ordinal();
	static public final int BLEND_COLOR_BURN = colorBurn.ordinal();
	static public final int BLEND_LIGHTER_COLOR = lighterColor.ordinal();
	static public final int BLEND_COLOR_DODGE = colorDodge.ordinal();
	static public final int BLEND_OVERLAY = overlay.ordinal();
	static public final int BLEND_SOFT_LIGHT = softLight.ordinal();
	static public final int BLEND_HARD_LIGHT = hardLight.ordinal();
	static public final int BLEND_VIVID_LIGHT = vividLight.ordinal();
	static public final int BLEND_LINEAR_LIGHT = linearLight.ordinal();
	static public final int BLEND_PIN_LIGHT = pinLight.ordinal();
	static public final int BLEND_HARD_MIX = hardMix.ordinal();
	static public final int BLEND_DIFFERENCE = difference.ordinal();
	static public final int BLEND_DIVIDE = divide.ordinal();
	static public final int BLEND_HUE = hue.ordinal();
	static public final int BLEND_SATURATION = saturation.ordinal();
	static public final int BLEND_COLOR = color.ordinal();
	static public final int BLEND_LUMINOSITY = luminosity.ordinal();
	static public final int BLEND_HIDDEN = hidden.ordinal();

	static private final int AMOUNTS = 1 << BLEND_ADDITIVE | 1 << BLEND_COLOR_BURN | 1 << BLEND_COLOR_DODGE
		| 1 << BLEND_VIVID_LIGHT | 1 << BLEND_LINEAR_LIGHT | 1 << BLEND_PIN_LIGHT | 1 << BLEND_HARD_MIX | 1 << BLEND_DIFFERENCE
		| 1 << BLEND_DIVIDE;

	/** True for the modes that read the pixels they draw over: darkerColor to luminosity. */
	public boolean isSpecial () {
		int ordinal = ordinal();
		return ordinal >= BLEND_DARKER_COLOR && ordinal < BLEND_HIDDEN;
	}

	/** True for the modes {@link BlendPose#getBlendAmount()} changes: additive, color burn, color dodge, vivid light, linear
	 * light, pin light, hard mix, difference, and divide. */
	public boolean hasAmount () {
		return (AMOUNTS >> ordinal() & 1) != 0;
	}

	/** True for the modes a fixed blend state draws: normal to linear burn. */
	public boolean isSimple () {
		return ordinal() < BLEND_DARKER_COLOR;
	}
}
