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

#ifndef Spine_SequenceTimeline_h
#define Spine_SequenceTimeline_h

#include <spine/Timeline.h>
#include <spine/SlotTimeline.h>
#include <spine/Sequence.h>

namespace spine {
	class Attachment;
	class Slot;

	/// Changes SlotPose::getSequenceIndex() for an attachment's Sequence.
	class SP_API SequenceTimeline : public Timeline, public SlotTimeline {
		RTTI_DECL

	public:
		static const int ENTRIES = 3;

		/// @param attachment A RegionAttachment or MeshAttachment.
		explicit SequenceTimeline(size_t frameCount, int slotIndex, Attachment &attachment);

		virtual ~SequenceTimeline();

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

		/// Sets the time, mode, index, and frame time for the specified frame.
		/// @param frame Between 0 and frameCount, inclusive.
		/// @param delay Seconds between frames.
		void setFrame(int frame, float time, SequenceMode mode, int index, float delay);

		/// The attachment for which SlotPose::getSequenceIndex() will be set.
		///
		/// See VertexAttachment::getTimelineAttachment().
		Attachment &getAttachment() {
			return *_attachment;
		}

		virtual int getSlotIndex() override {
			return _slotIndex;
		}

		/// Returns the sequence of a RegionAttachment or MeshAttachment, else NULL.
		static Sequence *getSequence(Attachment *attachment);

	private:
		static const int MODE = 1;
		static const int DELAY = 2;

		void setupPose(Skeleton &skeleton, Slot &slot, bool constrained);
		void applyToSlot(Skeleton &skeleton, Slot &slot, bool constrained, float time, float before, int modeAndIndex, float delay);

		int _slotIndex;
		Attachment *_attachment;
	};
}

#endif /* Spine_SequenceTimeline_h */
