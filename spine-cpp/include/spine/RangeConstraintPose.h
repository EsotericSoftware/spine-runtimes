/******************************************************************************
 * Spine Runtimes License Agreement
 * Last updated April 5, 2025. Replaces all prior versions.
 *
 * Copyright (c) 2013-2025, Esoteric Software LLC
 *
 * Integration of the Spine Runtimes into software or otherwise creating
 * derivative works of the Spine Runtimes is permitted under the terms and
 * conditions of Section 2 of the Spine Editor License Agreement:
 * http://esotericsoftware.com/spine-editor-license
 *
 * Otherwise, it is permitted to integrate the Spine Runtimes into software
 * or otherwise create derivative works of the Spine Runtimes (collectively,
 * "Products"), provided that each user of the Products must obtain their own
 * Spine Editor license and redistribution of the Products in any form must
 * include this license and copyright notice.
 *
 * THE SPINE RUNTIMES ARE PROVIDED BY ESOTERIC SOFTWARE LLC "AS IS" AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL ESOTERIC SOFTWARE LLC BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES,
 * BUSINESS INTERRUPTION, OR LOSS OF USE, DATA, OR PROFITS) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THE SPINE RUNTIMES, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *****************************************************************************/

#ifndef Spine_RangeConstraintPose_h
#define Spine_RangeConstraintPose_h

#include <spine/Array.h>
#include <spine/Pose.h>

namespace spine {
	/// Stores the current pose for a range constraint.
	class SP_API RangeConstraintPose : public Pose<RangeConstraintPose> {
		friend class RangeConstraint;
		friend class RangeConstraintTimeline;
		friend class RangeConstraintMixTimeline;
		friend class SkeletonJson;
		friend class SkeletonBinary;

	public:
		RangeConstraintPose();
		virtual ~RangeConstraintPose();

		virtual void set(RangeConstraintPose &pose) override;

		/// A percentage (unbounded) that controls the mix between the constrained and unconstrained poses.
		float getMix();
		void setMix(float mix);

		/// A percentage (0-1) of half of each property's range, the distance from the minimum or maximum where the value begins to
		/// slow.
		float getSoftness();
		void setSoftness(float softness);

		/// The minimum and maximum for each of the RangeConstraintData::getProperties().
		Array<float> &getLimits();
		void setLimits(Array<float> &limits);

		/// The minimum value for the property at the specified index.
		float getMin(int property);
		void setMin(int property, float min);

		/// The maximum value for the property at the specified index.
		float getMax(int property);
		void setMax(int property, float max);

	private:
		float _mix, _softness;
		Array<float> _limits;
	};
}

#endif /* Spine_RangeConstraintPose_h */
