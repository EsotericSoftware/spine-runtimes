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

#pragma once

#include "SpineCommon.h"
#include "SpineSkeleton.h"

class SpineController;
class SpineTrackEntry;

class SpineAnimationState : public REFCOUNTED {
	GDCLASS(SpineAnimationState, REFCOUNTED)

protected:
	static void _bind_methods();

private:
	spine::AnimationState *animation_state;
	SpineController *controller;

public:
	SpineAnimationState();
	~SpineAnimationState();

	spine::AnimationState *get_spine_object() {
		return animation_state;
	}

	void set_spine_controller(SpineController *controller);
	void clear_spine_controller();

	void update(float delta);

	bool apply(Ref<SpineSkeleton> skeleton);

	void clear_tracks();

	void clear_track(int track_id);

	int get_num_tracks();

	Ref<SpineTrackEntry> set_animation(const String &animation_name, bool loop, int track_id);

	Ref<SpineTrackEntry> add_animation(const String &animation_name, float delay, bool loop, int track_id);

	Ref<SpineTrackEntry> set_empty_animation(int track_id, float mix_duration);

	Ref<SpineTrackEntry> add_empty_animation(int track_id, float mix_duration, float delay);

	void set_empty_animations(float mix_duration);

	Ref<SpineTrackEntry> get_track(int track_index);

	float get_time_scale();

	void set_time_scale(float time_scale);

	void disable_queue();

	void enable_queue();
};
