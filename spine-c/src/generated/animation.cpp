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

#include "animation.h"
#include <spine/spine.h>

using namespace spine;

spine_animation spine_animation_create(const char *name) {
	return (spine_animation) new (__FILE__, __LINE__) Animation(String(name));
}

void spine_animation_dispose(spine_animation self) {
	delete (Animation *) self;
}

spine_array_timeline spine_animation_get_timelines(spine_animation self) {
	Animation *_self = (Animation *) self;
	return (spine_array_timeline) &_self->getTimelines();
}

void spine_animation_set_timelines(spine_animation self, spine_array_timeline timelines, spine_array_int bones) {
	Animation *_self = (Animation *) self;
	_self->setTimelines(*((Array<Timeline *> *) timelines), *((Array<int> *) bones));
}

bool spine_animation_has_timeline(spine_animation self, spine_array_property_id ids) {
	Animation *_self = (Animation *) self;
	return _self->hasTimeline(*((Array<PropertyId> *) ids));
}

float spine_animation_get_duration(spine_animation self) {
	Animation *_self = (Animation *) self;
	return _self->getDuration();
}

void spine_animation_set_duration(spine_animation self, float inValue) {
	Animation *_self = (Animation *) self;
	_self->setDuration(inValue);
}

void spine_animation_apply(spine_animation self, spine_skeleton skeleton, float lastTime, float time, bool loop, /*@null*/ spine_array_event events,
						   float alpha, spine_mix_from from, bool add, bool out, bool appliedPose) {
	Animation *_self = (Animation *) self;
	_self->apply(*((Skeleton *) skeleton), lastTime, time, loop, (Array<Event *> *) events, alpha, (MixFrom) from, add, out, appliedPose);
}

const char *spine_animation_get_name(spine_animation self) {
	Animation *_self = (Animation *) self;
	return _self->getName().buffer();
}

spine_array_int spine_animation_get_bones(spine_animation self) {
	Animation *_self = (Animation *) self;
	return (spine_array_int) &_self->getBones();
}

spine_color spine_animation_get_color(spine_animation self) {
	Animation *_self = (Animation *) self;
	return (spine_color) &_self->getColor();
}

int spine_animation_search_1(spine_array_float values, float target) {
	return Animation::search(*((Array<float> *) values), target);
}

int spine_animation_search_2(spine_array_float values, float target, int step) {
	return Animation::search(*((Array<float> *) values), target, step);
}
