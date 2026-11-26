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

#ifndef Spine_TransformConstraintTimeline_h
#define Spine_TransformConstraintTimeline_h

#include <spine/ConstraintTimeline.h>
#include <spine/CurveTimeline.h>

namespace spine {
	/// Changes TransformConstraintPose::getMixRotate(), TransformConstraintPose::getMixX(),
	/// TransformConstraintPose::getMixY(), TransformConstraintPose::getMixScaleX(), TransformConstraintPose::getMixScaleY(),
	/// TransformConstraintPose::getMixShearY(), TransformConstraintPose::getMixDistance(), and
	/// TransformConstraintPose::getMixDirection().
	class SP_API TransformConstraintTimeline : public CurveTimeline, public ConstraintTimeline {
		RTTI_DECL

	public:
		static const int ENTRIES = 9;

		explicit TransformConstraintTimeline(size_t frameCount, size_t bezierCount, int constraintIndex);

		virtual ~TransformConstraintTimeline();

		virtual int getConstraintIndex() override {
			return _constraintIndex;
		}

		/// SETFRAMEChanges TransformConstraintPose::getMixRotate(), TransformConstraintPose::getMixX(),
		/// TransformConstraintPose::getMixY(), TransformConstraintPose::getMixScaleX(), TransformConstraintPose::getMixScaleY(),
		/// TransformConstraintPose::getMixShearY(), TransformConstraintPose::getMixDistance(), and
		/// TransformConstraintPose::getMixDirection().
		/// @param frame Between 0 and frameCount, inclusive.
		/// @param time The frame time in seconds.
		void setFrame(int frame, float time, float mixRotate, float mixX, float mixY, float mixScaleX, float mixScaleY, float mixShearY,
					  float mixDistance, float mixDirection);

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

	private:
		int _constraintIndex;
	};
}

#endif /* Spine_TransformConstraintTimeline_h */
