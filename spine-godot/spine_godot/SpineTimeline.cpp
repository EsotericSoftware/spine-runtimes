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

#include "SpineTimeline.h"
#include "SpineSkeleton.h"
#include "SpineEvent.h"
#if VERSION_MAJOR == 3
#include "core/method_bind_ext.gen.inc"
#endif

void SpineTimeline::_bind_methods() {
	ClassDB::bind_method(D_METHOD("apply", "skeleton", "last_time", "time", "events", "alpha", "from_setup", "add", "out", "applied_pose",
								  "last_frame"),
						 &SpineTimeline::apply, DEFVAL(0));
	ClassDB::bind_method(D_METHOD("get_frame_entries"), &SpineTimeline::get_frame_entries);
	ClassDB::bind_method(D_METHOD("get_frame_count"), &SpineTimeline::get_frame_count);
	ClassDB::bind_method(D_METHOD("get_frames"), &SpineTimeline::get_frames);
	ClassDB::bind_method(D_METHOD("get_duration"), &SpineTimeline::get_duration);
	ClassDB::bind_method(D_METHOD("get_property_ids"), &SpineTimeline::get_property_ids);
	ClassDB::bind_method(D_METHOD("get_type"), &SpineTimeline::get_type);
}

int SpineTimeline::apply(Ref<SpineSkeleton> skeleton, float last_time, float time, Array events, float alpha, bool from_setup, bool add, bool out,
						 bool applied_pose, int last_frame) {
	SPINE_CHECK(get_spine_object(), 0)
	if (!skeleton.is_valid() || !skeleton->get_spine_object()) return 0;
	spine::Array<spine::Event *> spine_events;
	int frame = get_spine_object()->apply(*(skeleton->get_spine_object()), last_time, time, &spine_events, alpha,
										  from_setup ? spine::MixFrom_Setup : spine::MixFrom_Current, add, out, applied_pose, last_frame);
	// Fired events are appended to the passed array.
	for (size_t i = 0; i < spine_events.size(); ++i) {
		Ref<SpineEvent> event_ref(memnew(SpineEvent));
		event_ref->set_spine_object(skeleton->get_spine_controller(), spine_events[i]);
		events.push_back(event_ref);
	}
	return frame;
}

int SpineTimeline::get_frame_entries() {
	SPINE_CHECK(get_spine_object(), 0)
	return (int) get_spine_object()->getFrameEntries();
}

int SpineTimeline::get_frame_count() {
	SPINE_CHECK(get_spine_object(), 0)
	return (int) get_spine_object()->getFrameCount();
}

Array SpineTimeline::get_frames() {
	Array result;
	SPINE_CHECK(get_spine_object(), result)
	auto &frames = get_spine_object()->getFrames();
	result.resize((int) frames.size());
	for (int i = 0; i < result.size(); ++i) {
		result[i] = frames[i];
	}
	return result;
}

float SpineTimeline::get_duration() {
	SPINE_CHECK(get_spine_object(), 0)
	return get_spine_object()->getDuration();
}

Array SpineTimeline::get_property_ids() {
	Array result;
	SPINE_CHECK(get_spine_object(), result)
	auto &ids = get_spine_object()->getPropertyIds();
	result.resize((int) ids.size());
	for (int i = 0; i < result.size(); ++i) {
		result[i] = (int64_t) ids[i];
	}
	return result;
}

String SpineTimeline::get_type() {
	SPINE_CHECK(get_spine_object(), "")
	return get_spine_object()->getRTTI().getClassName();
}
