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

#include "bounding_box_attachment.h"
#include <spine/spine.h>

using namespace spine;

spine_bounding_box_attachment spine_bounding_box_attachment_create(const char *name) {
	return (spine_bounding_box_attachment) new (__FILE__, __LINE__) BoundingBoxAttachment(String(name));
}

void spine_bounding_box_attachment_dispose(spine_bounding_box_attachment self) {
	delete (BoundingBoxAttachment *) self;
}

spine_rtti spine_bounding_box_attachment_get_rtti(spine_bounding_box_attachment self) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	return (spine_rtti) &_self->getRTTI();
}

spine_color spine_bounding_box_attachment_get_color(spine_bounding_box_attachment self) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	return (spine_color) &_self->getColor();
}

spine_attachment spine_bounding_box_attachment_copy(spine_bounding_box_attachment self) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	return (spine_attachment) &_self->copy();
}

void spine_bounding_box_attachment_compute_world_vertices_1(spine_bounding_box_attachment self, spine_skeleton skeleton, spine_slot slot,
															/*@null*/ float *worldVertices, int offset) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), worldVertices, offset);
}

void spine_bounding_box_attachment_compute_world_vertices_2(spine_bounding_box_attachment self, spine_skeleton skeleton, spine_slot slot,
															spine_array_float worldVertices, int offset) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), *((Array<float> *) worldVertices), offset);
}

void spine_bounding_box_attachment_compute_world_vertices_3(spine_bounding_box_attachment self, spine_skeleton skeleton, spine_slot slot, int start,
															int count, /*@null*/ float *worldVertices, int offset) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), start, count, worldVertices, offset);
}

void spine_bounding_box_attachment_compute_world_vertices_4(spine_bounding_box_attachment self, spine_skeleton skeleton, spine_slot slot, int start,
															int count, spine_array_float worldVertices, int offset) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), start, count, *((Array<float> *) worldVertices), offset);
}

void spine_bounding_box_attachment_compute_world_vertices_5(spine_bounding_box_attachment self, spine_array_bone skeletonBones, spine_slot slot,
															int start, int count, /*@null*/ float *worldVertices, int offset) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	_self->computeWorldVertices(*((Array<Bone *> *) skeletonBones), *((Slot *) slot), start, count, worldVertices, offset);
}

void spine_bounding_box_attachment_compute_world_vertices_6(spine_bounding_box_attachment self, spine_skeleton skeleton, spine_slot slot,
															size_t start, size_t count, /*@null*/ float *worldVertices, size_t offset,
															size_t stride) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), start, count, worldVertices, offset, stride);
}

void spine_bounding_box_attachment_compute_world_vertices_7(spine_bounding_box_attachment self, spine_skeleton skeleton, spine_slot slot,
															size_t start, size_t count, spine_array_float worldVertices, size_t offset,
															size_t stride) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), start, count, *((Array<float> *) worldVertices), offset, stride);
}

void spine_bounding_box_attachment_compute_weighted_vertices(spine_bounding_box_attachment self, spine_array_bone skeletonBones, int bonesOffset,
															 int verticesOffset, int count, /*@null*/ float *worldVertices, int offset) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	_self->computeWeightedVertices(*((Array<Bone *> *) skeletonBones), bonesOffset, verticesOffset, count, worldVertices, offset);
}

spine_array_int spine_bounding_box_attachment_get_bones(spine_bounding_box_attachment self) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	return (spine_array_int) &_self->getBones();
}

void spine_bounding_box_attachment_set_bones(spine_bounding_box_attachment self, spine_array_int bones) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	_self->setBones(*((Array<int> *) bones));
}

spine_array_float spine_bounding_box_attachment_get_vertices(spine_bounding_box_attachment self) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	return (spine_array_float) &_self->getVertices();
}

void spine_bounding_box_attachment_set_vertices(spine_bounding_box_attachment self, spine_array_float vertices) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	_self->setVertices(*((Array<float> *) vertices));
}

size_t spine_bounding_box_attachment_get_world_vertices_length(spine_bounding_box_attachment self) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	return _self->getWorldVerticesLength();
}

void spine_bounding_box_attachment_set_world_vertices_length(spine_bounding_box_attachment self, size_t value) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	_self->setWorldVerticesLength(value);
}

size_t spine_bounding_box_attachment_get_weighted_vertex_count(spine_bounding_box_attachment self) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	return _self->getWeightedVertexCount();
}

void spine_bounding_box_attachment_set_weighted_vertex_count(spine_bounding_box_attachment self, size_t value) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	_self->setWeightedVertexCount(value);
}

size_t spine_bounding_box_attachment_get_unweighted_vertex_count(spine_bounding_box_attachment self) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	return _self->getUnweightedVertexCount();
}

size_t spine_bounding_box_attachment_get_deform_length(spine_bounding_box_attachment self) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	return _self->getDeformLength();
}

void spine_bounding_box_attachment_copy_to(spine_bounding_box_attachment self, spine_vertex_attachment other) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	_self->copyTo(*((VertexAttachment *) other));
}

spine_array_group_data spine_bounding_box_attachment_get_groups(spine_bounding_box_attachment self) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	return (spine_array_group_data) &_self->getGroups();
}

bool spine_bounding_box_attachment_has_groups(spine_bounding_box_attachment self) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	return _self->hasGroups();
}

void spine_bounding_box_attachment_set_groups(spine_bounding_box_attachment self, spine_array_group_data groups) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	_self->setGroups(*((Array<GroupData *> *) groups));
}

void spine_bounding_box_attachment_clear_groups(spine_bounding_box_attachment self) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	_self->clearGroups();
}

const char *spine_bounding_box_attachment_get_name(spine_bounding_box_attachment self) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	return _self->getName().buffer();
}

int spine_bounding_box_attachment_get_id(spine_bounding_box_attachment self) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	return _self->getId();
}

/*@null*/ spine_attachment spine_bounding_box_attachment_get_timeline_attachment(spine_bounding_box_attachment self) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	return (spine_attachment) _self->getTimelineAttachment();
}

void spine_bounding_box_attachment_set_timeline_attachment(spine_bounding_box_attachment self, /*@null*/ spine_attachment attachment) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	_self->setTimelineAttachment((Attachment *) attachment);
}

spine_array_int spine_bounding_box_attachment_get_timeline_slots(spine_bounding_box_attachment self) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	return (spine_array_int) &_self->getTimelineSlots();
}

void spine_bounding_box_attachment_set_timeline_slots(spine_bounding_box_attachment self, spine_array_int timelineSlots) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	_self->setTimelineSlots(*((Array<int> *) timelineSlots));
}

bool spine_bounding_box_attachment_is_timeline_active(spine_bounding_box_attachment self, spine_array_slot slots, int slotIndex, bool appliedPose) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	return _self->isTimelineActive(*((Array<Slot *> *) slots), slotIndex, appliedPose);
}

spine_array_float spine_bounding_box_attachment_get_setup_block(spine_bounding_box_attachment self) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	return (spine_array_float) &_self->getSetupBlock();
}

bool spine_bounding_box_attachment_has_setup_block(spine_bounding_box_attachment self) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	return _self->hasSetupBlock();
}

int spine_bounding_box_attachment_get_ref_count(spine_bounding_box_attachment self) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	return _self->getRefCount();
}

void spine_bounding_box_attachment_reference(spine_bounding_box_attachment self) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	_self->reference();
}

void spine_bounding_box_attachment_dereference(spine_bounding_box_attachment self) {
	BoundingBoxAttachment *_self = (BoundingBoxAttachment *) self;
	_self->dereference();
}

spine_rtti spine_bounding_box_attachment_rtti(void) {
	return (spine_rtti) &BoundingBoxAttachment::rtti;
}
