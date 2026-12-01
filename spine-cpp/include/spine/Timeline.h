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

#ifndef Spine_Timeline_h
#define Spine_Timeline_h

#include <spine/RTTI.h>
#include <spine/Array.h>
#include <spine/SpineObject.h>
#include <spine/Property.h>

namespace spine {
	class Skeleton;

	class Event;

	class Slot;

	class SlotPose;

	class Attachment;

	/// Controls whether alpha and add mix from current or setup pose values and what happens before the first key.
	///
	/// See Timeline::apply().
	enum MixFrom {
		/// Alpha mixes from the current pose. Before the first key, no change is made.
		MixFrom_Current = 0,
		/// Alpha mixes from the setup pose. Before the first key, the setup pose is used.
		MixFrom_Setup = 1,
		/// Alpha mixes from the current pose. Before the first key, alpha mixes from the current pose to the setup pose.
		MixFrom_First = 2
	};

	/// The base class for all timelines.
	///
	/// See <a href='https://esotericsoftware.com/spine-applying-animations#Timeline-API'>Applying Animations</a> in the Spine
	/// Runtimes Guide.
	class SP_API Timeline : public SpineObject {
		RTTI_DECL_NOPARENT

	public:
		Timeline(size_t frameCount, size_t frameEntries);

		virtual ~Timeline();

		/// Applies this timeline to the skeleton.
		///
		/// See <a href='https://esotericsoftware.com/spine-applying-animations#Timeline-API'>Applying Animations</a> in the Spine
		/// Runtimes Guide.
		/// @param skeleton The skeleton the timeline is applied to. This provides access to the bones, slots, and other skeleton
		///           components the timelines may change.
		/// @param lastTime The last time in seconds this timeline was applied. Some timelines trigger only at discrete times, in
		///           which case all keys are triggered between lastTime (exclusive) and time (inclusive). Pass -1 the first time a
		///           timeline is applied to ensure frame 0 is triggered.
		/// @param time The time in seconds the skeleton is being posed for. Timelines find the frame before and after this time and
		///           interpolate between the frame values.
		/// @param events If any events are fired, they are added to this list. Can be NULL to ignore fired events or if no timelines
		///           fire events.
		/// @param alpha 0 applies setup or current values (depending on from), 1 uses timeline values, and intermediate values
		///           interpolate between them. Adjusting alpha over time can mix a timeline in or out.
		/// @param from Controls how alpha and add mix from current or setup pose values to timeline values.
		/// @param add If true, for timelines that support it, their values are added to the setup or current values (depending on
		///           from).
		/// @param mixOut True when the animation is mixing out, else it is mixing in. Used by timelines that perform instant
		///           transitions.
		/// @param constrained False to modify the pose, true to modify the applied pose, which first becomes a copy of the pose if
		///           it isn't one already.
		/// @param lastFrame The frame index this timeline returned when it was last applied, or 0. Makes finding the frame before
		///           time more efficient.
		/// @return The frame index used, to pass as lastFrame the next time this timeline is applied.
		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) = 0;

		/// Applies the timeline without a frame hint (lastFrame 0), like the 4.3 API. Derived classes hide this overload, so call it
		/// through a Timeline pointer or reference.
		int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
				  bool constrained) {
			return apply(skeleton, lastTime, time, events, alpha, from, add, mixOut, constrained, 0);
		}

		/// True if this timeline supports being applied additively.
		bool getAdditive() {
			return _additive;
		}

		/// True if this timeline sets values instantaneously and does not support interpolation between frames.
		bool getInstant() {
			return _instant;
		}

		/// The number of values stored per frame.
		size_t getFrameEntries();

		/// The number of frames in this timeline.
		size_t getFrameCount();

		/// The time in seconds and any other values for each frame.
		Array<float> &getFrames();

		/// The duration of the timeline in seconds, which is usually the highest time of all frames in the timeline.
		float getDuration();

		/// Uniquely encodes both the type of this timeline and the skeleton properties that it affects.
		Array<PropertyId> &getPropertyIds();

		/// Linear search using a stride of 1.
		/// @param time Must be >= the first value in frames.
		/// @param last A value previously returned by this method for these frames to resume the search, or 0.
		/// @return The index of the last value <= time.
		static int search(Array<float> &frames, float time, int last);

		/// Linear search using the specified stride.
		/// @param time Must be >= the first value in frames.
		/// @param last A value previously returned by this method for these frames to resume the search, or 0.
		/// @return The index of the last value <= time.
		static int search(Array<float> &frames, float time, int step, int last);

	protected:
		void setPropertyIds(PropertyId propertyIds[], size_t propertyIdsCount);

		/// Returns property << 58 | index, with index sign extended.
		static PropertyId propertyId(Property property, int index);

		/// Returns property << 58 | (attachmentId & 0x7FFFFF) << 35 | slotIndex << 15 | offset.
		static PropertyId propertyId(Property property, int attachmentId, int slotIndex, int offset);

		/// Returns the pose of the slot to change if the slot's bone is active and the slot's attachment uses the specified timeline
		/// attachment, else NULL. When constrained is true, the applied pose first becomes a copy of the pose if it isn't one already.
		static SlotPose *timelinePose(Skeleton &skeleton, Slot &slot, Attachment *attachment, bool constrained);

		Array<PropertyId> _propertyIds;
		Array<float> _frames;
		size_t _frameEntries;
		bool _additive;
		bool _instant;
	};
}

#endif /* Spine_Timeline_h */
