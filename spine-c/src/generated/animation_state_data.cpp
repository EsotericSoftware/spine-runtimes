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

#include "animation_state_data.h"
#include <spine/spine.h>

using namespace spine;

spine_animation_state_data spine_animation_state_data_create(spine_skeleton_data skeletonData) {
	return (spine_animation_state_data) new (__FILE__, __LINE__) AnimationStateData(*((SkeletonData *) skeletonData));
}

void spine_animation_state_data_dispose(spine_animation_state_data self) {
	delete (AnimationStateData *) self;
}

spine_skeleton_data spine_animation_state_data_get_skeleton_data(spine_animation_state_data self) {
	AnimationStateData *_self = (AnimationStateData *) self;
	return (spine_skeleton_data) &_self->getSkeletonData();
}

float spine_animation_state_data_get_default_mix(spine_animation_state_data self) {
	AnimationStateData *_self = (AnimationStateData *) self;
	return _self->getDefaultMix();
}

void spine_animation_state_data_set_default_mix(spine_animation_state_data self, float inValue) {
	AnimationStateData *_self = (AnimationStateData *) self;
	_self->setDefaultMix(inValue);
}

void spine_animation_state_data_set_mix_1(spine_animation_state_data self, const char *fromName, const char *toName, float duration) {
	AnimationStateData *_self = (AnimationStateData *) self;
	_self->setMix(String(fromName), String(toName), duration);
}

void spine_animation_state_data_set_mix_2(spine_animation_state_data self, spine_animation from, spine_animation to, float duration) {
	AnimationStateData *_self = (AnimationStateData *) self;
	_self->setMix(*((Animation *) from), *((Animation *) to), duration);
}

float spine_animation_state_data_get_mix(spine_animation_state_data self, spine_animation from, spine_animation to) {
	AnimationStateData *_self = (AnimationStateData *) self;
	return _self->getMix(*((Animation *) from), *((Animation *) to));
}

void spine_animation_state_data_clear(spine_animation_state_data self) {
	AnimationStateData *_self = (AnimationStateData *) self;
	_self->clear();
}
