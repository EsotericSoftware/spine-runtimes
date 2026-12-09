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

#ifndef Spine_BlendMode_h
#define Spine_BlendMode_h

#include <string.h>

namespace spine {
	/// Determines how images are blended with existing pixels when drawn. Modes other than normal preserve the destination alpha,
	/// so never change coverage, eg when rendering to a transparent target. Darken and lighten need min and max blending, else they
	/// blend as normal. Linear burn needs the shader to invert its output. Multiply2 multiplies by twice the color, so 50% gray has
	/// no effect, and needs the shader to output its color over 50% gray, halved.
	///
	/// The modes from darker color to luminosity are special (BlendMode_isSpecial()): they read the pixels they draw over, so a
	/// slot or combined group (GroupData::getCombine()) with one is rendered to a buffer and blended as a whole with what its
	/// enclosing combined group has drawn below it. Without an enclosing combined group, or where the mode isn't supported, the
	/// fallback blend mode is used instead (BlendPose::getBlendFallback() of the SlotPose or GroupPose).
	///
	/// Hidden doesn't draw a slot's attachment or, combined or not, the attachments in a group (Slot::isHidden()). They can still
	/// be a group's clip source, and attachments that aren't drawn, such as clipping and scissor, still apply.
	enum BlendMode {
		BlendMode_Normal = 0,
		BlendMode_Additive,
		BlendMode_Multiply,
		BlendMode_Multiply2,
		BlendMode_Screen,
		BlendMode_Darken,
		BlendMode_Lighten,
		BlendMode_Subtract,
		BlendMode_Exclusion,
		BlendMode_LinearBurn,
		BlendMode_DarkerColor,
		BlendMode_ColorBurn,
		BlendMode_LighterColor,
		BlendMode_ColorDodge,
		BlendMode_Overlay,
		BlendMode_SoftLight,
		BlendMode_HardLight,
		BlendMode_VividLight,
		BlendMode_LinearLight,
		BlendMode_PinLight,
		BlendMode_HardMix,
		BlendMode_Difference,
		BlendMode_Divide,
		BlendMode_Hue,
		BlendMode_Saturation,
		BlendMode_Color,
		BlendMode_Luminosity,
		BlendMode_Hidden
	};

	/// True for the modes that read the pixels they draw over: darker color to luminosity.
	inline bool BlendMode_isSpecial(BlendMode mode) {
		return mode >= BlendMode_DarkerColor && mode < BlendMode_Hidden;
	}

	/// True for the modes a fixed blend state draws: normal to linear burn.
	inline bool BlendMode_isSimple(BlendMode mode) {
		return mode < BlendMode_DarkerColor;
	}

	/// True for the modes a blend amount changes: additive, color burn, color dodge, vivid light, linear light, pin light, hard
	/// mix, difference, and divide.
	inline bool BlendMode_hasAmount(BlendMode mode) {
		switch (mode) {
			case BlendMode_Additive:
			case BlendMode_ColorBurn:
			case BlendMode_ColorDodge:
			case BlendMode_VividLight:
			case BlendMode_LinearLight:
			case BlendMode_PinLight:
			case BlendMode_HardMix:
			case BlendMode_Difference:
			case BlendMode_Divide:
				return true;
			default:
				return false;
		}
	}

	inline BlendMode BlendMode_valueOf(const char *value) {
		if (strcmp(value, "normal") == 0)
			return BlendMode_Normal;
		else if (strcmp(value, "additive") == 0)
			return BlendMode_Additive;
		else if (strcmp(value, "multiply") == 0)
			return BlendMode_Multiply;
		else if (strcmp(value, "multiply2") == 0)
			return BlendMode_Multiply2;
		else if (strcmp(value, "screen") == 0)
			return BlendMode_Screen;
		else if (strcmp(value, "darken") == 0)
			return BlendMode_Darken;
		else if (strcmp(value, "lighten") == 0)
			return BlendMode_Lighten;
		else if (strcmp(value, "subtract") == 0)
			return BlendMode_Subtract;
		else if (strcmp(value, "exclusion") == 0)
			return BlendMode_Exclusion;
		else if (strcmp(value, "linearBurn") == 0)
			return BlendMode_LinearBurn;
		else if (strcmp(value, "darkerColor") == 0)
			return BlendMode_DarkerColor;
		else if (strcmp(value, "colorBurn") == 0)
			return BlendMode_ColorBurn;
		else if (strcmp(value, "lighterColor") == 0)
			return BlendMode_LighterColor;
		else if (strcmp(value, "colorDodge") == 0)
			return BlendMode_ColorDodge;
		else if (strcmp(value, "overlay") == 0)
			return BlendMode_Overlay;
		else if (strcmp(value, "softLight") == 0)
			return BlendMode_SoftLight;
		else if (strcmp(value, "hardLight") == 0)
			return BlendMode_HardLight;
		else if (strcmp(value, "vividLight") == 0)
			return BlendMode_VividLight;
		else if (strcmp(value, "linearLight") == 0)
			return BlendMode_LinearLight;
		else if (strcmp(value, "pinLight") == 0)
			return BlendMode_PinLight;
		else if (strcmp(value, "hardMix") == 0)
			return BlendMode_HardMix;
		else if (strcmp(value, "difference") == 0)
			return BlendMode_Difference;
		else if (strcmp(value, "divide") == 0)
			return BlendMode_Divide;
		else if (strcmp(value, "hue") == 0)
			return BlendMode_Hue;
		else if (strcmp(value, "saturation") == 0)
			return BlendMode_Saturation;
		else if (strcmp(value, "color") == 0)
			return BlendMode_Color;
		else if (strcmp(value, "luminosity") == 0)
			return BlendMode_Luminosity;
		else if (strcmp(value, "hidden") == 0)
			return BlendMode_Hidden;
		else
			return BlendMode_Normal;// default
	}
}

#endif /* Spine_BlendMode_h */
