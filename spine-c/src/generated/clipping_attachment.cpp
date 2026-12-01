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

#include "clipping_attachment.h"
#include <spine/spine.h>

using namespace spine;

spine_clipping_attachment spine_clipping_attachment_create(const char *name) {
	return (spine_clipping_attachment) new (__FILE__, __LINE__) ClippingAttachment(String(name));
}

void spine_clipping_attachment_dispose(spine_clipping_attachment self) {
	delete (ClippingAttachment *) self;
}

spine_rtti spine_clipping_attachment_get_rtti(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return (spine_rtti) &_self->getRTTI();
}

/*@null*/ spine_slot_data spine_clipping_attachment_get_end_slot(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return (spine_slot_data) _self->getEndSlot();
}

void spine_clipping_attachment_set_end_slot(spine_clipping_attachment self, /*@null*/ spine_slot_data inValue) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->setEndSlot((SlotData *) inValue);
}

bool spine_clipping_attachment_get_convex(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return _self->getConvex();
}

void spine_clipping_attachment_set_convex(spine_clipping_attachment self, bool convex) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->setConvex(convex);
}

bool spine_clipping_attachment_get_inverse(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return _self->getInverse();
}

void spine_clipping_attachment_set_inverse(spine_clipping_attachment self, bool inverse) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->setInverse(inverse);
}

spine_color spine_clipping_attachment_get_color(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return (spine_color) &_self->getColor();
}

spine_attachment spine_clipping_attachment_copy(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return (spine_attachment) &_self->copy();
}

void spine_clipping_attachment_compute_world_vertices_1(spine_clipping_attachment self, spine_skeleton skeleton, spine_slot slot,
														/*@null*/ float *worldVertices, int offset) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), worldVertices, offset);
}

void spine_clipping_attachment_compute_world_vertices_2(spine_clipping_attachment self, spine_skeleton skeleton, spine_slot slot,
														spine_array_float worldVertices, int offset) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), *((Array<float> *) worldVertices), offset);
}

void spine_clipping_attachment_compute_world_vertices_3(spine_clipping_attachment self, spine_skeleton skeleton, spine_slot slot, int start,
														int count, /*@null*/ float *worldVertices, int offset) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), start, count, worldVertices, offset);
}

void spine_clipping_attachment_compute_world_vertices_4(spine_clipping_attachment self, spine_skeleton skeleton, spine_slot slot, int start,
														int count, spine_array_float worldVertices, int offset) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), start, count, *((Array<float> *) worldVertices), offset);
}

void spine_clipping_attachment_compute_world_vertices_5(spine_clipping_attachment self, spine_array_bone skeletonBones, spine_slot slot, int start,
														int count, /*@null*/ float *worldVertices, int offset) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->computeWorldVertices(*((Array<Bone *> *) skeletonBones), *((Slot *) slot), start, count, worldVertices, offset);
}

void spine_clipping_attachment_compute_world_vertices_6(spine_clipping_attachment self, spine_skeleton skeleton, spine_slot slot, size_t start,
														size_t count, /*@null*/ float *worldVertices, size_t offset, size_t stride) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), start, count, worldVertices, offset, stride);
}

void spine_clipping_attachment_compute_world_vertices_7(spine_clipping_attachment self, spine_skeleton skeleton, spine_slot slot, size_t start,
														size_t count, spine_array_float worldVertices, size_t offset, size_t stride) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), start, count, *((Array<float> *) worldVertices), offset, stride);
}

void spine_clipping_attachment_compute_weighted_vertices(spine_clipping_attachment self, spine_array_bone skeletonBones, int bonesOffset,
														 int verticesOffset, int count, /*@null*/ float *worldVertices, int offset) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->computeWeightedVertices(*((Array<Bone *> *) skeletonBones), bonesOffset, verticesOffset, count, worldVertices, offset);
}

spine_array_int spine_clipping_attachment_get_bones(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return (spine_array_int) &_self->getBones();
}

void spine_clipping_attachment_set_bones(spine_clipping_attachment self, spine_array_int bones) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->setBones(*((Array<int> *) bones));
}

spine_array_float spine_clipping_attachment_get_vertices(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return (spine_array_float) &_self->getVertices();
}

void spine_clipping_attachment_set_vertices(spine_clipping_attachment self, spine_array_float vertices) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->setVertices(*((Array<float> *) vertices));
}

size_t spine_clipping_attachment_get_world_vertices_length(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return _self->getWorldVerticesLength();
}

void spine_clipping_attachment_set_world_vertices_length(spine_clipping_attachment self, size_t value) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->setWorldVerticesLength(value);
}

size_t spine_clipping_attachment_get_weighted_vertex_count(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return _self->getWeightedVertexCount();
}

void spine_clipping_attachment_set_weighted_vertex_count(spine_clipping_attachment self, size_t value) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->setWeightedVertexCount(value);
}

size_t spine_clipping_attachment_get_unweighted_vertex_count(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return _self->getUnweightedVertexCount();
}

size_t spine_clipping_attachment_get_deform_length(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return _self->getDeformLength();
}

void spine_clipping_attachment_copy_to(spine_clipping_attachment self, spine_vertex_attachment other) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->copyTo(*((VertexAttachment *) other));
}

spine_array_group_data spine_clipping_attachment_get_groups(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return (spine_array_group_data) &_self->getGroups();
}

bool spine_clipping_attachment_has_groups(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return _self->hasGroups();
}

void spine_clipping_attachment_set_groups(spine_clipping_attachment self, spine_array_group_data groups) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->setGroups(*((Array<GroupData *> *) groups));
}

void spine_clipping_attachment_clear_groups(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->clearGroups();
}

const char *spine_clipping_attachment_get_name(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return _self->getName().buffer();
}

int spine_clipping_attachment_get_id(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return _self->getId();
}

/*@null*/ spine_attachment spine_clipping_attachment_get_timeline_attachment(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return (spine_attachment) _self->getTimelineAttachment();
}

void spine_clipping_attachment_set_timeline_attachment(spine_clipping_attachment self, /*@null*/ spine_attachment attachment) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->setTimelineAttachment((Attachment *) attachment);
}

spine_array_int spine_clipping_attachment_get_timeline_slots(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return (spine_array_int) &_self->getTimelineSlots();
}

void spine_clipping_attachment_set_timeline_slots(spine_clipping_attachment self, spine_array_int timelineSlots) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->setTimelineSlots(*((Array<int> *) timelineSlots));
}

bool spine_clipping_attachment_is_timeline_active(spine_clipping_attachment self, spine_array_slot slots, int slotIndex, bool appliedPose) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return _self->isTimelineActive(*((Array<Slot *> *) slots), slotIndex, appliedPose);
}

spine_array_float spine_clipping_attachment_get_setup_block(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return (spine_array_float) &_self->getSetupBlock();
}

bool spine_clipping_attachment_has_setup_block(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return _self->hasSetupBlock();
}

int spine_clipping_attachment_get_ref_count(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	return _self->getRefCount();
}

void spine_clipping_attachment_reference(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->reference();
}

void spine_clipping_attachment_dereference(spine_clipping_attachment self) {
	ClippingAttachment *_self = (ClippingAttachment *) self;
	_self->dereference();
}

spine_rtti spine_clipping_attachment_rtti(void) {
	return (spine_rtti) &ClippingAttachment::rtti;
}
