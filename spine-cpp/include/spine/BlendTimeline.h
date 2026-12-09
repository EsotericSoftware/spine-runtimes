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

#ifndef Spine_BlendTimeline_h
#define Spine_BlendTimeline_h

#include <spine/CurveTimeline.h>
#include <spine/SlotTimeline.h>
#include <spine/GroupTimeline.h>
#include <spine/BlendMode.h>

namespace spine {
	class BlendPose;

	/// The base class for timelines that change a blend mode, fallback, spill, and amount. The blend mode, fallback, and spill are
	/// stepped. The blend amount isn't comparable between blend modes, so it is held when the next frame has a different blend mode
	/// and set rather than mixed when the pose has a different blend mode.
	class SP_API BlendTimeline : public CurveTimeline {
		RTTI_DECL

	public:
		static const int ENTRIES = 3;

		BlendTimeline(size_t frameCount, size_t bezierCount);

		virtual ~BlendTimeline();

		/// Sets the time, blend mode, blend fallback, blend spill, and blend amount for the specified frame. Returns false and
		/// changes nothing when the fallback is a special blend mode (the reference runtime throws), see
		/// BlendPose::setBlendFallback().
		/// @param frame Between 0 and frameCount, inclusive.
		/// @param time The frame time in seconds.
		bool setFrame(int frame, float time, BlendMode mode, BlendMode fallback, bool spill, float amount);

	protected:
		static const int AMOUNT = 1, BLEND = 2;// Blend: mode | fallback << 5 | spill << 10.

		int _apply(BlendPose &pose, BlendPose &setup, float time, float alpha, MixFrom from, bool mixOut, int lastFrame);

	private:
		float amount(float time, int frame);
	};

	/// Changes the SlotPose blend mode, fallback, spill, and amount (BlendPose).
	class SP_API SlotBlendTimeline : public BlendTimeline, public SlotTimeline {
		RTTI_DECL

	public:
		SlotBlendTimeline(size_t frameCount, size_t bezierCount, int slotIndex);

		virtual ~SlotBlendTimeline();

		virtual int getSlotIndex() override {
			return _slotIndex;
		}

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

	private:
		int _slotIndex;
	};

	/// Changes the GroupPose blend mode, fallback, spill, and amount (BlendPose).
	class SP_API GroupBlendTimeline : public BlendTimeline, public GroupTimeline {
		RTTI_DECL

	public:
		GroupBlendTimeline(size_t frameCount, size_t bezierCount, int groupIndex);

		virtual ~GroupBlendTimeline();

		virtual int getGroupIndex() override {
			return _groupIndex;
		}

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

	private:
		int _groupIndex;
	};
}

#endif /* Spine_BlendTimeline_h */
