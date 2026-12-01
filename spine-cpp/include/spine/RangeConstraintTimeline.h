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

#ifndef Spine_RangeConstraintTimeline_h
#define Spine_RangeConstraintTimeline_h

#include <spine/ConstraintTimeline.h>
#include <spine/ConstraintTimeline1.h>
#include <spine/CurveTimeline.h>

namespace spine {
	/// Changes RangeConstraintPose::getSoftness() and the RangeConstraintPose::getLimits() limits of all properties.
	class SP_API RangeConstraintTimeline : public CurveTimeline, public ConstraintTimeline {
		RTTI_DECL

	public:
		/// @param bezierCount The maximum number of Bezier curves, up to the number of frames times the number of values per frame
		///           (excluding the time). See shrink(int).
		/// @param propertyCount The number of RangeConstraintData::getProperties() properties.
		RangeConstraintTimeline(size_t frameCount, size_t bezierCount, int constraintIndex, int propertyCount);

		virtual ~RangeConstraintTimeline();

		virtual int getConstraintIndex() override {
			return _constraintIndex;
		}

		/// Sets the time and softness for the specified frame. See setLimits().
		/// @param frame Between 0 and frameCount, inclusive.
		/// @param time The frame time in seconds.
		void setFrame(int frame, float time, float softness);

		/// Sets the minimum and maximum of a property for the specified frame.
		/// @param frame Between 0 and frameCount, inclusive.
		/// @param property The index of the property in RangeConstraintData::getProperties().
		void setLimits(int frame, int property, float min, float max);

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

	private:
		static const int SOFTNESS = 1, LIMITS = 2;

		int _constraintIndex;
	};

	/// Changes RangeConstraintPose::getMix().
	class SP_API RangeConstraintMixTimeline : public ConstraintTimeline1 {
		RTTI_DECL

	public:
		RangeConstraintMixTimeline(size_t frameCount, size_t bezierCount, int constraintIndex);

		virtual ~RangeConstraintMixTimeline();

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;
	};
}

#endif /* Spine_RangeConstraintTimeline_h */
