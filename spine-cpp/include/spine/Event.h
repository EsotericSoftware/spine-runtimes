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

#ifndef Spine_Event_h
#define Spine_Event_h

#include <spine/SpineObject.h>
#include <spine/SpineString.h>

namespace spine {
	class EventData;

	/// Fired by EventTimeline when specific animation times are reached.
	///
	/// See Timeline::apply(), AnimationStateListener::event(), and
	/// https://esotericsoftware.com/spine-events Events in the Spine User Guide.
	class SP_API Event : public SpineObject {
		friend class SkeletonBinary;

		friend class SkeletonJson;

		friend class AnimationState;

	public:
		Event(float time, const EventData &data);

		/// The event's setup pose data.
		const EventData &getData();

		/// The animation time this event was keyed, or -1 for the setup pose.
		float getTime();

		/// The integer payload for this event.
		int getInt();

		void setInt(int inValue);

		/// The float payload for this event.
		float getFloat();

		void setFloat(float inValue);

		/// The string payload for this event.
		const String &getString();

		void setString(const String &inValue);

		/// If an audio path is set, the volume for the audio.
		float getVolume();

		void setVolume(float inValue);

		/// If an audio path is set, the left/right balance for the audio.
		float getBalance();

		void setBalance(float inValue);

	private:
		const EventData &_data;
		const float _time;
		int _intValue;
		float _floatValue;
		String _stringValue;
		float _volume;
		float _balance;
	};
}

#endif /* Spine_Event_h */
