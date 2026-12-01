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

#ifndef Spine_RangeConstraint_h
#define Spine_RangeConstraint_h

#include <spine/Constraint.h>
#include <spine/BonePose.h>
#include <spine/RangeConstraintData.h>
#include <spine/RangeConstraintPose.h>

namespace spine {
	class Bone;
	class Skeleton;

	// Non-exported base class that inherits from the template
	class RangeConstraintBase : public ConstraintGeneric<RangeConstraint, RangeConstraintData, RangeConstraintPose> {
	public:
		RangeConstraintBase(RangeConstraintData &data) : ConstraintGeneric<RangeConstraint, RangeConstraintData, RangeConstraintPose>(data) {
		}
	};

	/// Limits bone transform properties to a range.
	class SP_API RangeConstraint : public RangeConstraintBase {
		friend class Skeleton;
		friend class RangeConstraintTimeline;
		friend class RangeConstraintMixTimeline;

		RTTI_DECL

	public:
		RangeConstraint(RangeConstraintData &data, Skeleton &skeleton);

		virtual RangeConstraint &copy(Skeleton &skeleton) override;

		/// Applies the constraint to the constrained bones.
		virtual void apply(Skeleton &skeleton, Physics physics) override;

		virtual bool isSourceActive() override;

		/// The bones that will be limited by this range constraint.
		Array<Bone *> &getBones();

		/// When set, the constrained bones are limited relative to this bone.
		Bone *getRelative();
		void setRelative(Bone *relative);

	private:
		Array<Bone *> _bones;
		Bone *_relative;
		BonePose _relativePose;
		static float _offsets[6];
	};
}

#endif /* Spine_RangeConstraint_h */
