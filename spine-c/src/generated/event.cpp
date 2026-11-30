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

#include "event.h"
#include <spine/spine.h>

using namespace spine;

spine_event spine_event_create(float time, spine_event_data data) {
	return (spine_event) new (__FILE__, __LINE__) Event(time, *((const EventData *) data));
}

void spine_event_dispose(spine_event self) {
	delete (Event *) self;
}

spine_event_data spine_event_get_data(spine_event self) {
	Event *_self = (Event *) self;
	return (spine_event_data) &_self->getData();
}

float spine_event_get_time(spine_event self) {
	Event *_self = (Event *) self;
	return _self->getTime();
}

int spine_event_get_int(spine_event self) {
	Event *_self = (Event *) self;
	return _self->getInt();
}

void spine_event_set_int(spine_event self, int inValue) {
	Event *_self = (Event *) self;
	_self->setInt(inValue);
}

float spine_event_get_float(spine_event self) {
	Event *_self = (Event *) self;
	return _self->getFloat();
}

void spine_event_set_float(spine_event self, float inValue) {
	Event *_self = (Event *) self;
	_self->setFloat(inValue);
}

const char *spine_event_get_string(spine_event self) {
	Event *_self = (Event *) self;
	return _self->getString().buffer();
}

void spine_event_set_string(spine_event self, const char *inValue) {
	Event *_self = (Event *) self;
	_self->setString(String(inValue));
}

float spine_event_get_volume(spine_event self) {
	Event *_self = (Event *) self;
	return _self->getVolume();
}

void spine_event_set_volume(spine_event self, float inValue) {
	Event *_self = (Event *) self;
	_self->setVolume(inValue);
}

float spine_event_get_balance(spine_event self) {
	Event *_self = (Event *) self;
	return _self->getBalance();
}

void spine_event_set_balance(spine_event self, float inValue) {
	Event *_self = (Event *) self;
	_self->setBalance(inValue);
}
