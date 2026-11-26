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

#ifndef Spine_DeformTimeline_h
#define Spine_DeformTimeline_h

#include <spine/CurveTimeline.h>
#include <spine/SlotTimeline.h>

namespace spine {
	class VertexAttachment;
	class Slot;

	/// Changes SlotPose::getDeform() to deform a VertexAttachment.
	class SP_API DeformTimeline : public PercentTimeline, public SlotTimeline {
		RTTI_DECL

	public:
		explicit DeformTimeline(size_t frameCount, size_t bezierCount, int slotIndex, VertexAttachment &attachment);

		virtual ~DeformTimeline();

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

		/// Sets the time and vertices for the specified frame.
		/// @param frame Between 0 and frameCount, inclusive.
		/// @param time The frame time in seconds.
		/// @param vertices Absolute vertex positions and deform offsets, VertexAttachment::getDeformLength() values.
		void setFrame(int frame, float time, Array<float> &vertices);

		/// The vertices for each frame.
		Array<Array<float>> &getVertices();

		/// The attachment that will be deformed.
		///
		/// See VertexAttachment::getTimelineAttachment().
		VertexAttachment &getAttachment();

		virtual int getSlotIndex() override {
			return _slotIndex;
		}

	private:
		void applyBeforeFirst(Skeleton &skeleton, Slot &slot, bool constrained, float alpha, MixFrom from);
		void applyToSlot(Skeleton &skeleton, Slot &slot, bool constrained, Array<float> &v1, Array<float> *v2, float percent, size_t vertexCount,
						 float alpha, MixFrom from, bool add);

		int _slotIndex;
		VertexAttachment *_attachment;
		Array<Array<float>> _vertices;
	};
}

#endif /* Spine_DeformTimeline_h */
