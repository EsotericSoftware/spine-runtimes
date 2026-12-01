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

#include "scissor_attachment.h"
#include <spine/spine.h>

using namespace spine;

spine_scissor_attachment spine_scissor_attachment_create(const char *name) {
	return (spine_scissor_attachment) new (__FILE__, __LINE__) ScissorAttachment(String(name));
}

void spine_scissor_attachment_dispose(spine_scissor_attachment self) {
	delete (ScissorAttachment *) self;
}

spine_rtti spine_scissor_attachment_get_rtti(spine_scissor_attachment self) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	return (spine_rtti) &_self->getRTTI();
}

void spine_scissor_attachment_compute_world_rectangle(spine_scissor_attachment self, spine_skeleton skeleton, spine_slot slot,
													  /*@null*/ float *rectangle, int offset) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	_self->computeWorldRectangle(*((Skeleton *) skeleton), *((Slot *) slot), rectangle, offset);
}

/*@null*/ spine_slot_data spine_scissor_attachment_get_end_slot(spine_scissor_attachment self) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	return (spine_slot_data) _self->getEndSlot();
}

void spine_scissor_attachment_set_end_slot(spine_scissor_attachment self, /*@null*/ spine_slot_data endSlot) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	_self->setEndSlot((SlotData *) endSlot);
}

float spine_scissor_attachment_get_x(spine_scissor_attachment self) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	return _self->getX();
}

void spine_scissor_attachment_set_x(spine_scissor_attachment self, float x) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	_self->setX(x);
}

float spine_scissor_attachment_get_y(spine_scissor_attachment self) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	return _self->getY();
}

void spine_scissor_attachment_set_y(spine_scissor_attachment self, float y) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	_self->setY(y);
}

float spine_scissor_attachment_get_width(spine_scissor_attachment self) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	return _self->getWidth();
}

void spine_scissor_attachment_set_width(spine_scissor_attachment self, float width) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	_self->setWidth(width);
}

float spine_scissor_attachment_get_height(spine_scissor_attachment self) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	return _self->getHeight();
}

void spine_scissor_attachment_set_height(spine_scissor_attachment self, float height) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	_self->setHeight(height);
}

spine_array_float spine_scissor_attachment_get_setup_block(spine_scissor_attachment self) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	return (spine_array_float) &_self->getSetupBlock();
}

bool spine_scissor_attachment_has_setup_block(spine_scissor_attachment self) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	return _self->hasSetupBlock();
}

spine_color spine_scissor_attachment_get_color(spine_scissor_attachment self) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	return (spine_color) &_self->getColor();
}

spine_attachment spine_scissor_attachment_copy(spine_scissor_attachment self) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	return (spine_attachment) &_self->copy();
}

spine_array_group_data spine_scissor_attachment_get_groups(spine_scissor_attachment self) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	return (spine_array_group_data) &_self->getGroups();
}

bool spine_scissor_attachment_has_groups(spine_scissor_attachment self) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	return _self->hasGroups();
}

void spine_scissor_attachment_set_groups(spine_scissor_attachment self, spine_array_group_data groups) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	_self->setGroups(*((Array<GroupData *> *) groups));
}

void spine_scissor_attachment_clear_groups(spine_scissor_attachment self) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	_self->clearGroups();
}

const char *spine_scissor_attachment_get_name(spine_scissor_attachment self) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	return _self->getName().buffer();
}

int spine_scissor_attachment_get_id(spine_scissor_attachment self) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	return _self->getId();
}

/*@null*/ spine_attachment spine_scissor_attachment_get_timeline_attachment(spine_scissor_attachment self) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	return (spine_attachment) _self->getTimelineAttachment();
}

void spine_scissor_attachment_set_timeline_attachment(spine_scissor_attachment self, /*@null*/ spine_attachment attachment) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	_self->setTimelineAttachment((Attachment *) attachment);
}

spine_array_int spine_scissor_attachment_get_timeline_slots(spine_scissor_attachment self) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	return (spine_array_int) &_self->getTimelineSlots();
}

void spine_scissor_attachment_set_timeline_slots(spine_scissor_attachment self, spine_array_int timelineSlots) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	_self->setTimelineSlots(*((Array<int> *) timelineSlots));
}

bool spine_scissor_attachment_is_timeline_active(spine_scissor_attachment self, spine_array_slot slots, int slotIndex, bool appliedPose) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	return _self->isTimelineActive(*((Array<Slot *> *) slots), slotIndex, appliedPose);
}

int spine_scissor_attachment_get_ref_count(spine_scissor_attachment self) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	return _self->getRefCount();
}

void spine_scissor_attachment_reference(spine_scissor_attachment self) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	_self->reference();
}

void spine_scissor_attachment_dereference(spine_scissor_attachment self) {
	ScissorAttachment *_self = (ScissorAttachment *) self;
	_self->dereference();
}

spine_rtti spine_scissor_attachment_rtti(void) {
	return (spine_rtti) &ScissorAttachment::rtti;
}
