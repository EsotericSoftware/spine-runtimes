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

#ifndef Spine_StyleTimeline_h
#define Spine_StyleTimeline_h

#include <spine/CurveTimeline.h>
#include <spine/SlotTimeline.h>
#include <spine/Sequence.h>

namespace spine {
	class ShapeAttachment;
	class Slot;
	class SlotPose;

	/// An interface for timelines that change a property in the SlotPose::getBlock() block of a slot's ShapeAttachment, and of the
	/// attachment's Attachment::getTimelineSlots() timeline slots. Not additive.
	class SP_API StyleTimeline : public SlotTimeline {
		RTTI_DECL

	public:
		StyleTimeline();
		virtual ~StyleTimeline();

		virtual ShapeAttachment &getAttachment() = 0;

		/// The property's offset in the block.
		virtual int getOffset() = 0;
	};

	/// Changes a float property in the SlotPose::getBlock() block of a slot's ShapeAttachment.
	class SP_API StyleTimeline1 : public CurveTimeline1, public StyleTimeline {
		RTTI_DECL

	public:
		/// @param offset The property's offset in the block.
		StyleTimeline1(size_t frameCount, size_t bezierCount, int slotIndex, ShapeAttachment &attachment, int offset);

		virtual ~StyleTimeline1();

		virtual int getSlotIndex() override {
			return _slotIndex;
		}

		virtual ShapeAttachment &getAttachment() override {
			return *_attachment;
		}

		virtual int getOffset() override {
			return _offset;
		}

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

	private:
		int applyToSlot(Skeleton &skeleton, Slot &slot, float time, float alpha, MixFrom from, bool constrained, int lastFrame);

		int _slotIndex, _offset;
		ShapeAttachment *_attachment;
	};

	/// Changes an RGBA color property in the SlotPose::getBlock() block of a slot's ShapeAttachment.
	class SP_API StyleColorTimeline : public CurveTimeline, public StyleTimeline {
		RTTI_DECL

	public:
		static const int ENTRIES = 5;

		/// @param offset The color's offset in the block.
		StyleColorTimeline(size_t frameCount, size_t bezierCount, int slotIndex, ShapeAttachment &attachment, int offset);

		virtual ~StyleColorTimeline();

		virtual int getSlotIndex() override {
			return _slotIndex;
		}

		virtual ShapeAttachment &getAttachment() override {
			return *_attachment;
		}

		virtual int getOffset() override {
			return _offset;
		}

		/// Sets the time and color for the specified frame.
		/// @param frame Between 0 and frameCount, inclusive.
		/// @param time The frame time in seconds.
		void setFrame(int frame, float time, float r, float g, float b, float a);

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

	private:
		int applyToSlot(Skeleton &skeleton, Slot &slot, float time, float alpha, MixFrom from, bool constrained, int lastFrame);

		int _slotIndex, _offset;
		ShapeAttachment *_attachment;
	};

	/// Changes consecutive float properties in the SlotPose::getBlock() block of a slot's ShapeAttachment, such as a gradient's
	/// stops or a dash pattern.
	class SP_API StyleArrayTimeline : public PercentTimeline, public StyleTimeline {
		RTTI_DECL

	public:
		/// @param offset The offset in the block of the first property.
		/// @param count The number of consecutive properties.
		StyleArrayTimeline(size_t frameCount, size_t bezierCount, int slotIndex, ShapeAttachment &attachment, int offset, int count);

		virtual ~StyleArrayTimeline();

		virtual int getSlotIndex() override {
			return _slotIndex;
		}

		virtual ShapeAttachment &getAttachment() override {
			return *_attachment;
		}

		virtual int getOffset() override {
			return _offset;
		}

		/// The number of properties the timeline changes.
		int getCount() {
			return _count;
		}

		/// The property values for each frame.
		Array<Array<float>> &getValues() {
			return _values;
		}

		/// Sets the time and values for the specified frame.
		/// @param frame Between 0 and frameCount, inclusive.
		/// @param time The frame time in seconds.
		/// @param values The values, getCount() of them.
		void setFrame(int frame, float time, Array<float> &values);

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

	private:
		int applyToSlot(Skeleton &skeleton, Slot &slot, float time, float alpha, MixFrom from, bool constrained, int lastFrame);

		int _slotIndex, _offset, _count;
		ShapeAttachment *_attachment;
		Array<Array<float>> _values;
	};

	/// Changes a boolean property in the SlotPose::getBlock() block of a slot's ShapeAttachment, such as a style's visibility.
	class SP_API StyleBoolTimeline : public Timeline, public StyleTimeline {
		RTTI_DECL

	public:
		static const int ENTRIES = 2;

		/// @param offset The property's offset in the block.
		StyleBoolTimeline(size_t frameCount, int slotIndex, ShapeAttachment &attachment, int offset);

		virtual ~StyleBoolTimeline();

		virtual int getSlotIndex() override {
			return _slotIndex;
		}

		virtual ShapeAttachment &getAttachment() override {
			return *_attachment;
		}

		virtual int getOffset() override {
			return _offset;
		}

		/// Sets the time and value for the specified frame.
		/// @param frame Between 0 and frameCount, inclusive.
		/// @param time The frame time in seconds.
		void setFrame(int frame, float time, bool value);

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

	private:
		int applyToSlot(Skeleton &skeleton, Slot &slot, float time, MixFrom from, bool mixOut, bool constrained, int lastFrame);

		int _slotIndex, _offset;
		ShapeAttachment *_attachment;
	};

	/// Changes the frame index (Style::getSequenceOffset()) for a texture Paint::getSequence() in the SlotPose::getBlock() block of a
	/// slot's ShapeAttachment.
	class SP_API StyleSequenceTimeline : public Timeline, public StyleTimeline {
		RTTI_DECL

	public:
		static const int ENTRIES = 3;

		/// @param offset The sequence frame index's offset in the block.
		StyleSequenceTimeline(size_t frameCount, int slotIndex, ShapeAttachment &attachment, int offset);

		virtual ~StyleSequenceTimeline();

		virtual int getSlotIndex() override {
			return _slotIndex;
		}

		virtual ShapeAttachment &getAttachment() override {
			return *_attachment;
		}

		virtual int getOffset() override {
			return _offset;
		}

		/// Sets the time, mode, index, and frame time for the specified frame.
		/// @param frame Between 0 and frameCount, inclusive.
		/// @param delay Seconds between frames.
		void setFrame(int frame, float time, SequenceMode mode, int index, float delay);

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

	private:
		static const int MODE = 1, DELAY = 2;

		int applyToSlot(Skeleton &skeleton, Slot &slot, float time, MixFrom from, bool mixOut, bool constrained, int lastFrame);
		Sequence *sequence(SlotPose &pose);

		int _slotIndex, _offset;
		ShapeAttachment *_attachment;
	};
}

#endif /* Spine_StyleTimeline_h */
