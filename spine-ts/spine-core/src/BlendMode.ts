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

import type { BlendPose } from "./BlendPose.js";
import type { GroupData } from "./GroupData.js";
import type { Slot } from "./Slot.js";

/** Determines how images are blended with existing pixels when drawn. Modes other than normal preserve the destination alpha, so
 * never change coverage, eg when rendering to a transparent target. Darken and lighten need min and max blending, else they blend
 * as normal. Linear burn needs the shader to invert its output. Multiply2 multiplies by twice the color, so 50% gray has no
 * effect, and needs the shader to output its color over 50% gray, halved.
 *
 * The modes from darkerColor to luminosity are {@link BlendMode.isSpecial | special}: they read the pixels they draw over, so a
 * slot or {@link GroupData.combine | combined group} with one is rendered to a buffer and blended as a whole with what its
 * enclosing combined group has drawn below it. Without an enclosing combined group, or where the mode isn't supported, the
 * fallback blend mode is used instead ({@link BlendPose.blendFallback}).
 *
 * Hidden doesn't draw a slot's attachment or, combined or not, the attachments in a group ({@link Slot.isHidden}). They can
 * still be a group's clip source, and attachments that aren't drawn, such as clipping and scissor, still apply. */
export enum BlendMode {
	Normal, Additive, Multiply, Multiply2, Screen, Darken, Lighten, Subtract, Exclusion, LinearBurn,
	DarkerColor, ColorBurn, LighterColor, ColorDodge, Overlay, SoftLight, HardLight, VividLight, LinearLight, PinLight, HardMix, Difference, Divide, Hue, Saturation, Color, Luminosity,
	Hidden
}

const AMOUNTS = 1 << BlendMode.Additive | 1 << BlendMode.ColorBurn | 1 << BlendMode.ColorDodge
	| 1 << BlendMode.VividLight | 1 << BlendMode.LinearLight | 1 << BlendMode.PinLight | 1 << BlendMode.HardMix | 1 << BlendMode.Difference
	| 1 << BlendMode.Divide;

/** {@link BlendMode} functions, eg `BlendMode.isSpecial(mode)`. */
export namespace BlendMode {
	/** True for the modes that read the pixels they draw over: darkerColor to luminosity. */
	export function isSpecial (mode: BlendMode): boolean {
		return mode >= BlendMode.DarkerColor && mode < BlendMode.Hidden;
	}

	/** True for the modes {@link BlendPose.blendAmount} changes: additive, color burn, color dodge, vivid light, linear light, pin
	 * light, hard mix, difference, and divide. */
	export function hasAmount (mode: BlendMode): boolean {
		return (AMOUNTS >> mode & 1) !== 0;
	}

	/** True for the modes a fixed blend state draws: normal to linear burn. */
	export function isSimple (mode: BlendMode): boolean {
		return mode < BlendMode.DarkerColor;
	}
}
