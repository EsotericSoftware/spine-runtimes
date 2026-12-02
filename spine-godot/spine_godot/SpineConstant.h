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

#pragma once

#include "SpineCommon.h"

class SpineConstant : public Object {
	GDCLASS(SpineConstant, Object);

protected:
	static void _bind_methods();

public:
	enum PropertyId {
		Property_Rotate = 1 << 0,
		Property_X = 1 << 1,
		Property_Y = 1 << 2,
		Property_ScaleX = 1 << 3,
		Property_ScaleY = 1 << 4,
		Property_ShearX = 1 << 5,
		Property_ShearY = 1 << 6,
		Property_Rgb = 1 << 7,
		Property_Alpha = 1 << 8,
		Property_Rgb2 = 1 << 9,
		Property_Attachment = 1 << 10,
		Property_Deform = 1 << 11,
		Property_Event = 1 << 12,
		Property_DrawOrder = 1 << 13,
		Property_IkConstraint = 1 << 14,
		Property_TransformConstraint = 1 << 15,
		Property_PathConstraintPosition = 1 << 16,
		Property_PathConstraintSpacing = 1 << 17,
		Property_PathConstraintMix = 1 << 18,
		Property_Sequence = 1 << 19
	};

	enum Inherit {
		Inherit_Normal = 0,
		Inherit_OnlyTranslation,
		Inherit_NoRotationOrReflection,
		Inherit_NoScale,
		Inherit_NoScaleOrReflection
	};

	enum PositionMode {
		PositionMode_Fixed = 0,
		PositionMode_Percent
	};

	enum SpacingMode {
		SpacingMode_Length = 0,
		SpacingMode_Fixed,
		SpacingMode_Percent
	};

	enum RotateMode {
		RotateMode_Tangent = 0,
		RotateMode_Chain,
		RotateMode_ChainScale
	};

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

	enum ScaleYMode {
		ScaleYMode_None = 0,
		ScaleYMode_Uniform,
		ScaleYMode_Volume
	};

	enum UpdateMode {
		UpdateMode_Process,
		UpdateMode_Physics,
		UpdateMode_Manual
	};

	enum BoneMode {
		BoneMode_Follow,
		BoneMode_Drive
	};

	enum Physics {
		Physics_None,
		Physics_Reset,
		Physics_Update,
		Physics_Pose
	};

	enum MixInterpolation {
		MixInterpolation_Linear,
		MixInterpolation_Smooth,
		MixInterpolation_SlowFast,
		MixInterpolation_FastSlow,
		MixInterpolation_Circle
	};
};

VARIANT_ENUM_CAST(SpineConstant::PropertyId)
VARIANT_ENUM_CAST(SpineConstant::Inherit)
VARIANT_ENUM_CAST(SpineConstant::PositionMode)
VARIANT_ENUM_CAST(SpineConstant::SpacingMode)
VARIANT_ENUM_CAST(SpineConstant::RotateMode)
VARIANT_ENUM_CAST(SpineConstant::BlendMode)
VARIANT_ENUM_CAST(SpineConstant::ScaleYMode)
VARIANT_ENUM_CAST(SpineConstant::UpdateMode)
VARIANT_ENUM_CAST(SpineConstant::BoneMode)
VARIANT_ENUM_CAST(SpineConstant::Physics)
VARIANT_ENUM_CAST(SpineConstant::MixInterpolation)
