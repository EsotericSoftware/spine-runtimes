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

#include "region_attachment.h"
#include <spine/spine.h>

using namespace spine;

spine_region_attachment spine_region_attachment_create(const char *name, /*@null*/ spine_sequence sequence) {
	return (spine_region_attachment) new (__FILE__, __LINE__) RegionAttachment(String(name), (Sequence *) sequence);
}

void spine_region_attachment_dispose(spine_region_attachment self) {
	delete (RegionAttachment *) self;
}

spine_rtti spine_region_attachment_get_rtti(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return (spine_rtti) &_self->getRTTI();
}

void spine_region_attachment_compute_world_vertices_1(spine_region_attachment self, spine_slot slot, /*@null*/ float *vertexOffsets,
													  /*@null*/ float *worldVertices, size_t offset, size_t stride) {
	RegionAttachment *_self = (RegionAttachment *) self;
	_self->computeWorldVertices(*((Slot *) slot), vertexOffsets, worldVertices, offset, stride);
}

void spine_region_attachment_compute_world_vertices_2(spine_region_attachment self, spine_slot slot, spine_array_float vertexOffsets,
													  spine_array_float worldVertices, size_t offset, size_t stride) {
	RegionAttachment *_self = (RegionAttachment *) self;
	_self->computeWorldVertices(*((Slot *) slot), *((Array<float> *) vertexOffsets), *((Array<float> *) worldVertices), offset, stride);
}

spine_array_float spine_region_attachment_get_offsets(spine_region_attachment self, spine_slot_pose pose) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return (spine_array_float) &_self->getOffsets(*((SlotPose *) pose));
}

float spine_region_attachment_get_x(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return _self->getX();
}

void spine_region_attachment_set_x(spine_region_attachment self, float inValue) {
	RegionAttachment *_self = (RegionAttachment *) self;
	_self->setX(inValue);
}

float spine_region_attachment_get_y(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return _self->getY();
}

void spine_region_attachment_set_y(spine_region_attachment self, float inValue) {
	RegionAttachment *_self = (RegionAttachment *) self;
	_self->setY(inValue);
}

float spine_region_attachment_get_scale_x(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return _self->getScaleX();
}

void spine_region_attachment_set_scale_x(spine_region_attachment self, float inValue) {
	RegionAttachment *_self = (RegionAttachment *) self;
	_self->setScaleX(inValue);
}

float spine_region_attachment_get_scale_y(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return _self->getScaleY();
}

void spine_region_attachment_set_scale_y(spine_region_attachment self, float inValue) {
	RegionAttachment *_self = (RegionAttachment *) self;
	_self->setScaleY(inValue);
}

float spine_region_attachment_get_rotation(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return _self->getRotation();
}

void spine_region_attachment_set_rotation(spine_region_attachment self, float inValue) {
	RegionAttachment *_self = (RegionAttachment *) self;
	_self->setRotation(inValue);
}

float spine_region_attachment_get_width(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return _self->getWidth();
}

void spine_region_attachment_set_width(spine_region_attachment self, float inValue) {
	RegionAttachment *_self = (RegionAttachment *) self;
	_self->setWidth(inValue);
}

float spine_region_attachment_get_height(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return _self->getHeight();
}

void spine_region_attachment_set_height(spine_region_attachment self, float inValue) {
	RegionAttachment *_self = (RegionAttachment *) self;
	_self->setHeight(inValue);
}

spine_sequence spine_region_attachment_get_sequence(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return (spine_sequence) &_self->getSequence();
}

void spine_region_attachment_update_sequence(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	_self->updateSequence();
}

const char *spine_region_attachment_get_path(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return _self->getPath().buffer();
}

void spine_region_attachment_set_path(spine_region_attachment self, const char *inValue) {
	RegionAttachment *_self = (RegionAttachment *) self;
	_self->setPath(String(inValue));
}

spine_color spine_region_attachment_get_color(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return (spine_color) &_self->getColor();
}

spine_attachment spine_region_attachment_copy(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return (spine_attachment) &_self->copy();
}

void spine_region_attachment_compute_u_vs(/*@null*/ spine_texture_region region, float x, float y, float scaleX, float scaleY, float rotation,
										  float width, float height, spine_array_float offset, spine_array_float uvs) {
	RegionAttachment::computeUVs((TextureRegion *) region, x, y, scaleX, scaleY, rotation, width, height, *((Array<float> *) offset),
								 *((Array<float> *) uvs));
}

spine_array_group_data spine_region_attachment_get_groups(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return (spine_array_group_data) &_self->getGroups();
}

bool spine_region_attachment_has_groups(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return _self->hasGroups();
}

void spine_region_attachment_set_groups(spine_region_attachment self, spine_array_group_data groups) {
	RegionAttachment *_self = (RegionAttachment *) self;
	_self->setGroups(*((Array<GroupData *> *) groups));
}

void spine_region_attachment_clear_groups(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	_self->clearGroups();
}

const char *spine_region_attachment_get_name(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return _self->getName().buffer();
}

int spine_region_attachment_get_id(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return _self->getId();
}

/*@null*/ spine_attachment spine_region_attachment_get_timeline_attachment(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return (spine_attachment) _self->getTimelineAttachment();
}

void spine_region_attachment_set_timeline_attachment(spine_region_attachment self, /*@null*/ spine_attachment attachment) {
	RegionAttachment *_self = (RegionAttachment *) self;
	_self->setTimelineAttachment((Attachment *) attachment);
}

spine_array_int spine_region_attachment_get_timeline_slots(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return (spine_array_int) &_self->getTimelineSlots();
}

void spine_region_attachment_set_timeline_slots(spine_region_attachment self, spine_array_int timelineSlots) {
	RegionAttachment *_self = (RegionAttachment *) self;
	_self->setTimelineSlots(*((Array<int> *) timelineSlots));
}

bool spine_region_attachment_is_timeline_active(spine_region_attachment self, spine_array_slot slots, int slotIndex, bool appliedPose) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return _self->isTimelineActive(*((Array<Slot *> *) slots), slotIndex, appliedPose);
}

spine_array_float spine_region_attachment_get_setup_block(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return (spine_array_float) &_self->getSetupBlock();
}

bool spine_region_attachment_has_setup_block(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return _self->hasSetupBlock();
}

int spine_region_attachment_get_ref_count(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	return _self->getRefCount();
}

void spine_region_attachment_reference(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	_self->reference();
}

void spine_region_attachment_dereference(spine_region_attachment self) {
	RegionAttachment *_self = (RegionAttachment *) self;
	_self->dereference();
}

spine_rtti spine_region_attachment_rtti(void) {
	return (spine_rtti) &RegionAttachment::rtti;
}
