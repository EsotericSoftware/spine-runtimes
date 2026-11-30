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

#include "event_queue_entry.h"
#include <spine/spine.h>

using namespace spine;

spine_event_queue_entry spine_event_queue_entry_create(spine_event_type eventType, /*@null*/ spine_track_entry trackEntry,
													   /*@null*/ spine_event event) {
	return (spine_event_queue_entry) new (__FILE__, __LINE__) EventQueueEntry((EventType) eventType, (TrackEntry *) trackEntry, (Event *) event);
}

void spine_event_queue_entry_dispose(spine_event_queue_entry self) {
	delete (EventQueueEntry *) self;
}

spine_event_type spine_event_queue_entry_get__type(spine_event_queue_entry self) {
	EventQueueEntry *_self = (EventQueueEntry *) self;
	return (spine_event_type) _self->_type;
}

void spine_event_queue_entry_set__type(spine_event_queue_entry self, spine_event_type value) {
	EventQueueEntry *_self = (EventQueueEntry *) self;
	_self->_type = (EventType) value;
}

/*@null*/ spine_track_entry spine_event_queue_entry_get__entry(spine_event_queue_entry self) {
	EventQueueEntry *_self = (EventQueueEntry *) self;
	return (spine_track_entry) _self->_entry;
}

void spine_event_queue_entry_set__entry(spine_event_queue_entry self, /*@null*/ spine_track_entry value) {
	EventQueueEntry *_self = (EventQueueEntry *) self;
	_self->_entry = (TrackEntry *) value;
}

/*@null*/ spine_event spine_event_queue_entry_get__event(spine_event_queue_entry self) {
	EventQueueEntry *_self = (EventQueueEntry *) self;
	return (spine_event) _self->_event;
}

void spine_event_queue_entry_set__event(spine_event_queue_entry self, /*@null*/ spine_event value) {
	EventQueueEntry *_self = (EventQueueEntry *) self;
	_self->_event = (Event *) value;
}
