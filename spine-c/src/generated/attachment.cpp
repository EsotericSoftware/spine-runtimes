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

#include "attachment.h"
#include <spine/spine.h>

using namespace spine;

void spine_attachment_dispose(spine_attachment self) {
	delete (Attachment *) self;
}

spine_rtti spine_attachment_get_rtti(spine_attachment self) {
	Attachment *_self = (Attachment *) self;
	return (spine_rtti) &_self->getRTTI();
}

spine_array_group_data spine_attachment_get_groups(spine_attachment self) {
	Attachment *_self = (Attachment *) self;
	return (spine_array_group_data) &_self->getGroups();
}

bool spine_attachment_has_groups(spine_attachment self) {
	Attachment *_self = (Attachment *) self;
	return _self->hasGroups();
}

void spine_attachment_set_groups(spine_attachment self, spine_array_group_data groups) {
	Attachment *_self = (Attachment *) self;
	_self->setGroups(*((Array<GroupData *> *) groups));
}

void spine_attachment_clear_groups(spine_attachment self) {
	Attachment *_self = (Attachment *) self;
	_self->clearGroups();
}

const char *spine_attachment_get_name(spine_attachment self) {
	Attachment *_self = (Attachment *) self;
	return _self->getName().buffer();
}

int spine_attachment_get_id(spine_attachment self) {
	Attachment *_self = (Attachment *) self;
	return _self->getId();
}

spine_attachment spine_attachment_copy(spine_attachment self) {
	Attachment *_self = (Attachment *) self;
	return (spine_attachment) &_self->copy();
}

/*@null*/ spine_attachment spine_attachment_get_timeline_attachment(spine_attachment self) {
	Attachment *_self = (Attachment *) self;
	return (spine_attachment) _self->getTimelineAttachment();
}

void spine_attachment_set_timeline_attachment(spine_attachment self, /*@null*/ spine_attachment attachment) {
	Attachment *_self = (Attachment *) self;
	_self->setTimelineAttachment((Attachment *) attachment);
}

spine_array_int spine_attachment_get_timeline_slots(spine_attachment self) {
	Attachment *_self = (Attachment *) self;
	return (spine_array_int) &_self->getTimelineSlots();
}

void spine_attachment_set_timeline_slots(spine_attachment self, spine_array_int timelineSlots) {
	Attachment *_self = (Attachment *) self;
	_self->setTimelineSlots(*((Array<int> *) timelineSlots));
}

bool spine_attachment_is_timeline_active(spine_attachment self, spine_array_slot slots, int slotIndex, bool appliedPose) {
	Attachment *_self = (Attachment *) self;
	return _self->isTimelineActive(*((Array<Slot *> *) slots), slotIndex, appliedPose);
}

spine_array_float spine_attachment_get_setup_block(spine_attachment self) {
	Attachment *_self = (Attachment *) self;
	return (spine_array_float) &_self->getSetupBlock();
}

bool spine_attachment_has_setup_block(spine_attachment self) {
	Attachment *_self = (Attachment *) self;
	return _self->hasSetupBlock();
}

int spine_attachment_get_ref_count(spine_attachment self) {
	Attachment *_self = (Attachment *) self;
	return _self->getRefCount();
}

void spine_attachment_reference(spine_attachment self) {
	Attachment *_self = (Attachment *) self;
	_self->reference();
}

void spine_attachment_dereference(spine_attachment self) {
	Attachment *_self = (Attachment *) self;
	_self->dereference();
}

spine_rtti spine_attachment_rtti(void) {
	return (spine_rtti) &Attachment::rtti;
}
