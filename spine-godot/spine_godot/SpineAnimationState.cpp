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

#include "SpineAnimationState.h"
#include "SpineTrackEntry.h"
#include "SpineController.h"

void SpineAnimationState::_bind_methods() {
	ClassDB::bind_method(D_METHOD("update", "delta"), &SpineAnimationState::update, DEFVAL(0));
	ClassDB::bind_method(D_METHOD("apply", "skeleton"), &SpineAnimationState::apply);
	ClassDB::bind_method(D_METHOD("clear_tracks"), &SpineAnimationState::clear_tracks);
	ClassDB::bind_method(D_METHOD("clear_track"), &SpineAnimationState::clear_track);
	ClassDB::bind_method(D_METHOD("get_num_tracks"), &SpineAnimationState::get_num_tracks);
	ClassDB::bind_method(D_METHOD("set_animation", "animation_name", "loop", "track_id"), &SpineAnimationState::set_animation, DEFVAL(true),
						 DEFVAL(0));
	ClassDB::bind_method(D_METHOD("add_animation", "animation_name", "delay", "loop", "track_id"), &SpineAnimationState::add_animation, DEFVAL(0),
						 DEFVAL(true), DEFVAL(0));
	ClassDB::bind_method(D_METHOD("set_empty_animation", "track_id", "mix_duration"), &SpineAnimationState::set_empty_animation);
	ClassDB::bind_method(D_METHOD("add_empty_animation", "track_id", "mix_duration", "delay"), &SpineAnimationState::add_empty_animation);
	ClassDB::bind_method(D_METHOD("set_empty_animations", "mix_duration"), &SpineAnimationState::set_empty_animations);
	ClassDB::bind_method(D_METHOD("get_track", "track_id"), &SpineAnimationState::get_track);
	ClassDB::bind_method(D_METHOD("get_time_scale"), &SpineAnimationState::get_time_scale);
	ClassDB::bind_method(D_METHOD("set_time_scale", "time_scale"), &SpineAnimationState::set_time_scale);
	ClassDB::bind_method(D_METHOD("disable_queue"), &SpineAnimationState::disable_queue);
	ClassDB::bind_method(D_METHOD("enable_queue"), &SpineAnimationState::enable_queue);
}

SpineAnimationState::SpineAnimationState() : animation_state(nullptr), controller(nullptr) {
}

SpineAnimationState::~SpineAnimationState() {
	delete animation_state;
}

void SpineAnimationState::set_spine_controller(SpineController *_controller) {
	clear_spine_controller();
	controller = _controller;
	if (!controller || !controller->get_skeleton_data_res().is_valid() || !controller->get_skeleton_data_res()->is_skeleton_data_loaded()) return;
	animation_state = new spine::AnimationState(*controller->get_skeleton_data_res()->get_animation_state_data());
}

void SpineAnimationState::clear_spine_controller() {
	if (animation_state) animation_state->setListener((spine::AnimationStateListenerObject *) nullptr);
	delete animation_state;
	animation_state = nullptr;
	controller = nullptr;
}

void SpineAnimationState::update(float delta) {
	SPINE_CHECK(animation_state, )
	if (controller) controller->begin_native_operation();
	animation_state->update(delta);
	if (controller) controller->end_native_operation();
}

bool SpineAnimationState::apply(Ref<SpineSkeleton> skeleton) {
	SPINE_CHECK(animation_state, false)
	if (!skeleton->get_spine_object()) return false;
	if (controller) controller->begin_native_operation();
	bool result = animation_state->apply(*(skeleton->get_spine_object()));
	if (controller) controller->end_native_operation();
	return result;
}

void SpineAnimationState::clear_tracks() {
	SPINE_CHECK(animation_state, )
	if (controller) controller->begin_native_operation();
	animation_state->clearTracks();
	if (controller) controller->end_native_operation();
}

void SpineAnimationState::clear_track(int track_id) {
	SPINE_CHECK(animation_state, )
	if (controller) controller->begin_native_operation();
	animation_state->clearTrack(track_id);
	if (controller) controller->end_native_operation();
}

int SpineAnimationState::get_num_tracks() {
	SPINE_CHECK(animation_state, 0)
	int highest_index = -1;
	for (int i = 0; i < animation_state->getTracks().size(); i++) {
		if (animation_state->getTracks()[i]) highest_index = i;
	}
	return highest_index + 1;
}


Ref<SpineTrackEntry> SpineAnimationState::set_animation(const String &animation_name, bool loop, int track) {
	SPINE_CHECK(animation_state, nullptr)
	auto &skeleton_data = animation_state->getData().getSkeletonData();
	auto animation = skeleton_data.findAnimation(animation_name.utf8().ptr());
	if (!animation) {
		ERR_PRINT(String("Can not find animation: ") + animation_name);
		return nullptr;
	}
	if (controller) controller->begin_native_operation();
	auto track_entry = &animation_state->setAnimation(track, *animation, loop);
	Ref<SpineTrackEntry> track_entry_ref(memnew(SpineTrackEntry));
	track_entry_ref->set_spine_object(controller, track_entry);
	if (controller) controller->end_native_operation();
	return track_entry_ref;
}

Ref<SpineTrackEntry> SpineAnimationState::add_animation(const String &animation_name, float delay, bool loop, int track) {
	SPINE_CHECK(animation_state, nullptr)
	auto &skeleton_data = animation_state->getData().getSkeletonData();
	auto animation = skeleton_data.findAnimation(animation_name.utf8().ptr());
	if (!animation) {
		ERR_PRINT(String("Can not find animation: ") + animation_name);
		return nullptr;
	}
	if (controller) controller->begin_native_operation();
	auto track_entry = &animation_state->addAnimation(track, *animation, loop, delay);
	Ref<SpineTrackEntry> track_entry_ref(memnew(SpineTrackEntry));
	track_entry_ref->set_spine_object(controller, track_entry);
	if (controller) controller->end_native_operation();
	return track_entry_ref;
}

Ref<SpineTrackEntry> SpineAnimationState::set_empty_animation(int track_id, float mix_duration) {
	SPINE_CHECK(animation_state, nullptr)
	if (controller) controller->begin_native_operation();
	auto track_entry = &animation_state->setEmptyAnimation(track_id, mix_duration);
	Ref<SpineTrackEntry> track_entry_ref(memnew(SpineTrackEntry));
	track_entry_ref->set_spine_object(controller, track_entry);
	if (controller) controller->end_native_operation();
	return track_entry_ref;
}
Ref<SpineTrackEntry> SpineAnimationState::add_empty_animation(int track_id, float mix_duration, float delay) {
	SPINE_CHECK(animation_state, nullptr)
	if (controller) controller->begin_native_operation();
	auto track_entry = &animation_state->addEmptyAnimation(track_id, mix_duration, delay);
	Ref<SpineTrackEntry> track_entry_ref(memnew(SpineTrackEntry));
	track_entry_ref->set_spine_object(controller, track_entry);
	if (controller) controller->end_native_operation();
	return track_entry_ref;
}
void SpineAnimationState::set_empty_animations(float mix_duration) {
	SPINE_CHECK(animation_state, )
	if (controller) controller->begin_native_operation();
	animation_state->setEmptyAnimations(mix_duration);
	if (controller) controller->end_native_operation();
}

Ref<SpineTrackEntry> SpineAnimationState::get_track(int track_index) {
	SPINE_CHECK(animation_state, nullptr)
	auto track_entry = animation_state->getTrack(track_index);
	if (!track_entry) return nullptr;
	Ref<SpineTrackEntry> track_entry_ref(memnew(SpineTrackEntry));
	track_entry_ref->set_spine_object(controller, track_entry);
	return track_entry_ref;
}

float SpineAnimationState::get_time_scale() {
	SPINE_CHECK(animation_state, 0)
	return animation_state->getTimeScale();
}

void SpineAnimationState::set_time_scale(float time_scale) {
	SPINE_CHECK(animation_state, )
	animation_state->setTimeScale(time_scale);
}

void SpineAnimationState::disable_queue() {
	SPINE_CHECK(animation_state, )
	animation_state->disableQueue();
}

void SpineAnimationState::enable_queue() {
	SPINE_CHECK(animation_state, )
	animation_state->enableQueue();
}
