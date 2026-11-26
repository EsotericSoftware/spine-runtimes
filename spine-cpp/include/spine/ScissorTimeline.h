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

#ifndef Spine_ScissorTimeline_h
#define Spine_ScissorTimeline_h

#include <spine/CurveTimeline.h>
#include <spine/SlotTimeline.h>

namespace spine {
	class ScissorAttachment;
	class Slot;

	/// Changes the width and height in the SlotPose::getBlock() block of a slot's ScissorAttachment. Not additive.
	class SP_API ScissorTimeline : public CurveTimeline, public SlotTimeline {
		RTTI_DECL

	public:
		static const int ENTRIES = 3;

		ScissorTimeline(size_t frameCount, size_t bezierCount, int slotIndex, ScissorAttachment &attachment);

		virtual ~ScissorTimeline();

		virtual int getSlotIndex() override {
			return _slotIndex;
		}

		ScissorAttachment &getAttachment() {
			return *_attachment;
		}

		/// Sets the time, width, and height for the specified frame.
		/// @param frame Between 0 and frameCount, inclusive.
		/// @param time The frame time in seconds.
		void setFrame(int frame, float time, float width, float height);

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

	private:
		static const int WIDTH = 1, HEIGHT = 2;

		int applyToSlot(Skeleton &skeleton, Slot &slot, float time, float alpha, MixFrom from, bool constrained, int lastFrame);

		int _slotIndex;
		ScissorAttachment *_attachment;
	};
}

#endif /* Spine_ScissorTimeline_h */
