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

#ifndef Spine_RangeConstraintData_h
#define Spine_RangeConstraintData_h

#include <spine/ConstraintData.h>
#include <spine/Array.h>
#include <spine/RangeConstraintPose.h>

namespace spine {
	class BoneData;
	class RangeConstraint;
	class FromProperty;
	class ToProperty;

	/// A bone property limited by a RangeConstraint.
	enum RangeProperty {
		RangeProperty_Rotate = 0,
		RangeProperty_X,
		RangeProperty_Y,
		RangeProperty_ScaleX,
		RangeProperty_ScaleY,
		RangeProperty_ShearY,
		RangeProperty_Distance,
		RangeProperty_Direction
	};

	/// Returns the transform constraint property used to read the range property.
	SP_API FromProperty &RangeProperty_from(RangeProperty property);

	/// Returns the transform constraint property used to write the range property.
	SP_API ToProperty &RangeProperty_to(RangeProperty property);

	/// True when the value is an angle that is wrapped to within 180 degrees of the middle of the range. Local rotation is not
	/// wrapped.
	SP_API bool RangeProperty_wrap(RangeProperty property, bool local);

	/// Stores the setup pose for a RangeConstraint.
	class SP_API RangeConstraintData : public ConstraintDataGeneric<RangeConstraint, RangeConstraintPose> {
		friend class SkeletonBinary;
		friend class SkeletonJson;
		friend class RangeConstraint;

	public:
		RTTI_DECL

		explicit RangeConstraintData(const String &name);
		~RangeConstraintData();

		virtual Constraint &create(Skeleton &skeleton) override;

		/// The bones that will be limited by this range constraint.
		Array<BoneData *> &getBones();

		/// When set, the constrained bones are limited relative to this bone, see getLocal(). Otherwise distance and direction are
		/// relative to each constrained bone's parent or the skeleton origin.
		BoneData *getRelative();
		void setRelative(BoneData *relative);

		/// Limits the constrained bones' local transforms instead of their world transforms.
		bool getLocal();
		void setLocal(bool local);

		/// The limited properties. Each has a minimum and maximum in the RangeConstraintPose::getLimits().
		Array<RangeProperty> &getProperties();

	private:
		Array<BoneData *> _bones;
		BoneData *_relative;
		bool _local;
		Array<RangeProperty> _properties;
	};
}

#endif /* Spine_RangeConstraintData_h */
