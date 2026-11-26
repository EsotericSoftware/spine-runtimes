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

#ifndef Spine_Animation_h
#define Spine_Animation_h

#include <spine/Array.h>
#include <spine/Color.h>
#include <spine/Map.h>
#include <spine/SpineObject.h>
#include <spine/SpineString.h>
#include <spine/Property.h>
#include <spine/Timeline.h>

namespace spine {
	class Timeline;

	class Skeleton;

	class Event;

	/// Stores a list of timelines to animate a skeleton's pose over time.
	///
	/// See <a href='https://esotericsoftware.com/spine-applying-animations#Timeline-API'>Applying Animations</a> in the Spine
	/// Runtimes Guide.
	class SP_API Animation : public SpineObject {
	public:
		/// Creates a new animation. The timelines must be set before use.
		Animation(const String &name);

		~Animation();

		/// If this list or the timelines it contains are modified, the timelines must be set again to recompute the animation's
		/// timeline property IDs.
		///
		/// See setTimelines().
		Array<Timeline *> &getTimelines();

		/// Sets the timelines. The animation takes ownership of the timelines.
		///
		/// The lastFrames passed to apply() must be reset if timelines are changed.
		void setTimelines(Array<Timeline *> &timelines);

		/// Returns true if this animation contains a timeline with any of the specified property IDs.
		///
		/// See Timeline::getPropertyIds().
		bool hasTimeline(Array<PropertyId> &ids);

		/// The duration of the animation in seconds, which is usually the highest time of all frames in the timelines. The duration
		/// is used to know when the animation has completed and, for animations that repeat, when it should loop back to the start.
		float getDuration();

		void setDuration(float inValue);

		/// Applies the animation's timelines to the specified skeleton.
		///
		/// See Timeline::apply() and
		/// <a href='https://esotericsoftware.com/spine-applying-animations#Timeline-API'>Applying Animations</a> in the Spine
		/// Runtimes Guide.
		/// @param skeleton The skeleton the animation is applied to. This provides access to the bones, slots, and other skeleton
		///           components the timelines may change.
		/// @param lastTime The last time in seconds this animation was applied. Some timelines trigger only at discrete times, in
		///           which case all keys are triggered between lastTime (exclusive) and time (inclusive). Pass -1 the first time an
		///           animation is applied to ensure frame 0 is triggered.
		/// @param time The time in seconds the skeleton is being posed for. Timelines find the frame before and after this time and
		///           interpolate between the frame values.
		/// @param loop True if time beyond the getDuration() repeats the animation, else the last frame is used.
		/// @param events If any events are fired, they are added to this list. Can be NULL to ignore fired events or if no timelines
		///           fire events.
		/// @param alpha 0 applies setup or current values (depending on from), 1 uses timeline values, and intermediate values
		///           interpolate between them. Adjusting alpha over time can mix an animation in or out.
		/// @param from Controls how alpha and add mix from current or setup pose values to timeline values.
		/// @param add If true, for timelines that support it, their values are added to the setup or current values (depending on
		///           from).
		/// @param mixOut True when the animation is mixing out, else it is mixing in. Used by timelines that perform instant
		///           transitions.
		/// @param constrained False to modify the pose, true to modify the applied pose, which first becomes a copy of the pose if it
		///           isn't one already.
		/// @param lastFrames See lastFrame for Timeline::apply(). Can be NULL, else must hold getTimelines() size values, all 0
		///           initially and whenever the timelines change.
		void apply(Skeleton &skeleton, float lastTime, float time, bool loop, Array<Event *> *events, float alpha, MixFrom from, bool add,
				   bool mixOut, bool constrained, Array<int> *lastFrames = NULL);

		/// The animation's name, unique across all animations in the skeleton.
		///
		/// See SkeletonData::findAnimation().
		const String &getName();

		/// The color of the animation as it was in Spine, or a default color if nonessential data was not exported.
		Color &getColor();

	private:
		Array<Timeline *> _timelines;
		Map<PropertyId, bool> _timelineIds;
		float _duration;
		String _name;
		Color _color;
	};
}

#endif /* Spine_Animation_h */
