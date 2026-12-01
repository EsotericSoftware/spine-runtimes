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
	/// blend as normal. Linear burn needs the shader to invert its output.
	///
	/// Hidden is for slots only: the slot's attachment isn't drawn, but can still be a group's clip source. Its other attachments,
	/// such as clipping and scissor, still apply.
	enum BlendMode {
		BlendMode_Normal = 0,
		BlendMode_Additive,
		BlendMode_Multiply,
		BlendMode_Screen,
		BlendMode_Darken,
		BlendMode_Lighten,
		BlendMode_Subtract,
		BlendMode_Exclusion,
		BlendMode_LinearBurn,
		BlendMode_Hidden
	};

	inline BlendMode BlendMode_valueOf(const char *value) {
		if (strcmp(value, "normal") == 0)
			return BlendMode_Normal;
		else if (strcmp(value, "additive") == 0)
			return BlendMode_Additive;
		else if (strcmp(value, "multiply") == 0)
			return BlendMode_Multiply;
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
		else if (strcmp(value, "hidden") == 0)
			return BlendMode_Hidden;
		else
			return BlendMode_Normal;// default
	}
}

#endif /* Spine_BlendMode_h */
