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

#ifndef Spine_Property_h
#define Spine_Property_h

namespace spine {
	typedef long long PropertyId;

	/// The properties timelines can change, in the same order as spine-libgdx so property IDs match.
	enum Property {
		Property_Rotate = 0,
		Property_X,
		Property_Y,
		Property_ScaleX,
		Property_ScaleY,
		Property_ShearX,
		Property_ShearY,
		Property_Inherit,
		Property_Rgb,
		Property_Alpha,
		Property_Rgb2,
		Property_SlotBlend,
		Property_GroupRgb,
		Property_GroupAlpha,
		Property_GroupRgb2,
		Property_GroupClip,
		Property_GroupBlend,
		Property_Attachment,
		Property_Deform,
		Property_Event,
		Property_DrawOrder,
		Property_DrawOrderFolder,
		Property_IkConstraint,
		Property_TransformConstraint,
		Property_PathConstraintPosition,
		Property_PathConstraintSpacing,
		Property_PathConstraintMix,
		Property_PhysicsConstraintInertia,
		Property_PhysicsConstraintStrength,
		Property_PhysicsConstraintDamping,
		Property_PhysicsConstraintMass,
		Property_PhysicsConstraintWind,
		Property_PhysicsConstraintGravity,
		Property_PhysicsConstraintMix,
		Property_PhysicsConstraintReset,
		Property_Sequence,
		Property_SliderTime,
		Property_SliderMix,
		Property_Style,
		Property_Scissor,
		Property_RangeConstraint,
		Property_RangeConstraintMix
	};
}

#endif /* Spine_Property_h */
