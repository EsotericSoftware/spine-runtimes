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

#ifndef Spine_BoneTimeline_h
#define Spine_BoneTimeline_h

#include <spine/dll.h>
#include <spine/CurveTimeline.h>

namespace spine {
	class Skeleton;
	class Event;
	class BonePose;

	/// An interface for timelines that change a bone's properties.
	class SP_API BoneTimeline {
		RTTI_DECL_NOPARENT

	public:
		BoneTimeline() {
		}

		virtual ~BoneTimeline() {
		}

		/// The Skeleton::getBones() index of the bone that is changed by this timeline.
		virtual int getBoneIndex() = 0;
	};

	/// The base class for timelines that change 1 bone property with a curve.
	class SP_API BoneTimeline1 : public CurveTimeline1, public BoneTimeline {
		RTTI_DECL

	public:
		BoneTimeline1(size_t frameCount, size_t bezierCount, int boneIndex, Property property);

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

		virtual int getBoneIndex() override {
			return _boneIndex;
		}

	protected:
		virtual void _apply(BonePose &pose, BonePose &setup, float time, int frame, float alpha, MixFrom from, bool add, bool mixOut) = 0;

		int _boneIndex;
	};

	/// The base class for timelines that change two bone properties with a curve.
	class SP_API BoneTimeline2 : public CurveTimeline, public BoneTimeline {
		RTTI_DECL

	public:
		static const int ENTRIES = 3;
		static const int VALUE1 = 1;
		static const int VALUE2 = 2;

		/// @param bezierCount The maximum number of Bezier curves. See shrink(int).
		BoneTimeline2(size_t frameCount, size_t bezierCount, int boneIndex, Property property1, Property property2);

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

		virtual int getBoneIndex() override {
			return _boneIndex;
		}

		/// Sets the time and values for the specified frame.
		/// @param frame Between 0 and frameCount, inclusive.
		/// @param time The frame time in seconds.
		virtual void setFrame(size_t frame, float time, float value1, float value2);

	protected:
		virtual int _apply(BonePose &pose, BonePose &setup, float time, float alpha, MixFrom from, bool add, bool mixOut, int lastFrame) = 0;

		/// Computes the two values for the specified time, returning the frame index.
		int getValues(float time, int lastFrame, float &value1, float &value2);

		int _boneIndex;
	};
}

#endif /* Spine_BoneTimeline_h */
