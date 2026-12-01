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

#include "physics_constraint_reset_timeline.h"
#include <spine/spine.h>

using namespace spine;

spine_physics_constraint_reset_timeline spine_physics_constraint_reset_timeline_create(size_t frameCount, int constraintIndex) {
	return (spine_physics_constraint_reset_timeline) new (__FILE__, __LINE__) PhysicsConstraintResetTimeline(frameCount, constraintIndex);
}

void spine_physics_constraint_reset_timeline_dispose(spine_physics_constraint_reset_timeline self) {
	delete (PhysicsConstraintResetTimeline *) self;
}

spine_rtti spine_physics_constraint_reset_timeline_get_rtti(spine_physics_constraint_reset_timeline self) {
	PhysicsConstraintResetTimeline *_self = (PhysicsConstraintResetTimeline *) self;
	return (spine_rtti) &_self->getRTTI();
}

int spine_physics_constraint_reset_timeline_apply(spine_physics_constraint_reset_timeline self, spine_skeleton skeleton, float lastTime, float time,
												  /*@null*/ spine_array_event events, float alpha, spine_mix_from from, bool add, bool mixOut,
												  bool constrained, int lastFrame) {
	PhysicsConstraintResetTimeline *_self = (PhysicsConstraintResetTimeline *) self;
	return _self->apply(*((Skeleton *) skeleton), lastTime, time, (Array<Event *> *) events, alpha, (MixFrom) from, add, mixOut, constrained,
						lastFrame);
}

int spine_physics_constraint_reset_timeline_get_frame_count(spine_physics_constraint_reset_timeline self) {
	PhysicsConstraintResetTimeline *_self = (PhysicsConstraintResetTimeline *) self;
	return _self->getFrameCount();
}

int spine_physics_constraint_reset_timeline_get_constraint_index(spine_physics_constraint_reset_timeline self) {
	PhysicsConstraintResetTimeline *_self = (PhysicsConstraintResetTimeline *) self;
	return _self->getConstraintIndex();
}

void spine_physics_constraint_reset_timeline_set_frame(spine_physics_constraint_reset_timeline self, int frame, float time) {
	PhysicsConstraintResetTimeline *_self = (PhysicsConstraintResetTimeline *) self;
	_self->setFrame(frame, time);
}

bool spine_physics_constraint_reset_timeline_get_additive(spine_physics_constraint_reset_timeline self) {
	PhysicsConstraintResetTimeline *_self = (PhysicsConstraintResetTimeline *) self;
	return _self->getAdditive();
}

bool spine_physics_constraint_reset_timeline_get_instant(spine_physics_constraint_reset_timeline self) {
	PhysicsConstraintResetTimeline *_self = (PhysicsConstraintResetTimeline *) self;
	return _self->getInstant();
}

size_t spine_physics_constraint_reset_timeline_get_frame_entries(spine_physics_constraint_reset_timeline self) {
	PhysicsConstraintResetTimeline *_self = (PhysicsConstraintResetTimeline *) self;
	return _self->getFrameEntries();
}

spine_array_float spine_physics_constraint_reset_timeline_get_frames(spine_physics_constraint_reset_timeline self) {
	PhysicsConstraintResetTimeline *_self = (PhysicsConstraintResetTimeline *) self;
	return (spine_array_float) &_self->getFrames();
}

float spine_physics_constraint_reset_timeline_get_duration(spine_physics_constraint_reset_timeline self) {
	PhysicsConstraintResetTimeline *_self = (PhysicsConstraintResetTimeline *) self;
	return _self->getDuration();
}

spine_array_property_id spine_physics_constraint_reset_timeline_get_property_ids(spine_physics_constraint_reset_timeline self) {
	PhysicsConstraintResetTimeline *_self = (PhysicsConstraintResetTimeline *) self;
	return (spine_array_property_id) &_self->getPropertyIds();
}

int spine_physics_constraint_reset_timeline_search_1(spine_array_float frames, float time, int last) {
	return PhysicsConstraintResetTimeline::search(*((Array<float> *) frames), time, last);
}

int spine_physics_constraint_reset_timeline_search_2(spine_array_float frames, float time, int step, int last) {
	return PhysicsConstraintResetTimeline::search(*((Array<float> *) frames), time, step, last);
}

spine_rtti spine_physics_constraint_reset_timeline_rtti(void) {
	return (spine_rtti) &PhysicsConstraintResetTimeline::rtti;
}
