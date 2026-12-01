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

#include "event_data.h"
#include <spine/spine.h>

using namespace spine;

spine_event_data spine_event_data_create(const char *name) {
	return (spine_event_data) new (__FILE__, __LINE__) EventData(String(name));
}

void spine_event_data_dispose(spine_event_data self) {
	delete (EventData *) self;
}

const char *spine_event_data_get_name(spine_event_data self) {
	EventData *_self = (EventData *) self;
	return _self->getName().buffer();
}

spine_event spine_event_data_get_setup_pose_1(spine_event_data self) {
	EventData *_self = (EventData *) self;
	return (spine_event) &_self->getSetupPose();
}

spine_event spine_event_data_get_setup_pose_2(spine_event_data self) {
	EventData *_self = (EventData *) self;
	return (spine_event) &_self->getSetupPose();
}

const char *spine_event_data_get_audio_path(spine_event_data self) {
	EventData *_self = (EventData *) self;
	return _self->getAudioPath().buffer();
}

void spine_event_data_set_audio_path(spine_event_data self, const char *inValue) {
	EventData *_self = (EventData *) self;
	_self->setAudioPath(String(inValue));
}

bool spine_event_data_has_audio_path(spine_event_data self) {
	EventData *_self = (EventData *) self;
	return _self->hasAudioPath();
}

void spine_event_data_set_has_audio_path(spine_event_data self, bool hasAudioPath) {
	EventData *_self = (EventData *) self;
	_self->setHasAudioPath(hasAudioPath);
}
