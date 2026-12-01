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

#include "path_attachment.h"
#include <spine/spine.h>

using namespace spine;

spine_path_attachment spine_path_attachment_create(const char *name) {
	return (spine_path_attachment) new (__FILE__, __LINE__) PathAttachment(String(name));
}

void spine_path_attachment_dispose(spine_path_attachment self) {
	delete (PathAttachment *) self;
}

spine_rtti spine_path_attachment_get_rtti(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return (spine_rtti) &_self->getRTTI();
}

spine_array_float spine_path_attachment_get_lengths(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return (spine_array_float) &_self->getLengths();
}

void spine_path_attachment_set_lengths(spine_path_attachment self, spine_array_float inValue) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->setLengths(*((Array<float> *) inValue));
}

bool spine_path_attachment_get_closed(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return _self->getClosed();
}

void spine_path_attachment_set_closed(spine_path_attachment self, bool inValue) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->setClosed(inValue);
}

bool spine_path_attachment_get_constant_speed(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return _self->getConstantSpeed();
}

void spine_path_attachment_set_constant_speed(spine_path_attachment self, bool inValue) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->setConstantSpeed(inValue);
}

spine_color spine_path_attachment_get_color(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return (spine_color) &_self->getColor();
}

void spine_path_attachment_set_bones(spine_path_attachment self, spine_array_int bones) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->setBones(*((Array<int> *) bones));
}

spine_array_int spine_path_attachment_get_influence_bones(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return (spine_array_int) &_self->getInfluenceBones();
}

spine_attachment spine_path_attachment_copy(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return (spine_attachment) &_self->copy();
}

void spine_path_attachment_compute_world_vertices_1(spine_path_attachment self, spine_skeleton skeleton, spine_slot slot,
													/*@null*/ float *worldVertices, int offset) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), worldVertices, offset);
}

void spine_path_attachment_compute_world_vertices_2(spine_path_attachment self, spine_skeleton skeleton, spine_slot slot,
													spine_array_float worldVertices, int offset) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), *((Array<float> *) worldVertices), offset);
}

void spine_path_attachment_compute_world_vertices_3(spine_path_attachment self, spine_skeleton skeleton, spine_slot slot, int start, int count,
													/*@null*/ float *worldVertices, int offset) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), start, count, worldVertices, offset);
}

void spine_path_attachment_compute_world_vertices_4(spine_path_attachment self, spine_skeleton skeleton, spine_slot slot, int start, int count,
													spine_array_float worldVertices, int offset) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), start, count, *((Array<float> *) worldVertices), offset);
}

void spine_path_attachment_compute_world_vertices_5(spine_path_attachment self, spine_array_bone skeletonBones, spine_slot slot, int start, int count,
													/*@null*/ float *worldVertices, int offset) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->computeWorldVertices(*((Array<Bone *> *) skeletonBones), *((Slot *) slot), start, count, worldVertices, offset);
}

void spine_path_attachment_compute_world_vertices_6(spine_path_attachment self, spine_skeleton skeleton, spine_slot slot, size_t start, size_t count,
													/*@null*/ float *worldVertices, size_t offset, size_t stride) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), start, count, worldVertices, offset, stride);
}

void spine_path_attachment_compute_world_vertices_7(spine_path_attachment self, spine_skeleton skeleton, spine_slot slot, size_t start, size_t count,
													spine_array_float worldVertices, size_t offset, size_t stride) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), start, count, *((Array<float> *) worldVertices), offset, stride);
}

void spine_path_attachment_compute_weighted_vertices(spine_path_attachment self, spine_array_bone skeletonBones, int bonesOffset, int verticesOffset,
													 int count, /*@null*/ float *worldVertices, int offset) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->computeWeightedVertices(*((Array<Bone *> *) skeletonBones), bonesOffset, verticesOffset, count, worldVertices, offset);
}

spine_array_int spine_path_attachment_get_bones(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return (spine_array_int) &_self->getBones();
}

spine_array_float spine_path_attachment_get_vertices(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return (spine_array_float) &_self->getVertices();
}

void spine_path_attachment_set_vertices(spine_path_attachment self, spine_array_float vertices) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->setVertices(*((Array<float> *) vertices));
}

size_t spine_path_attachment_get_world_vertices_length(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return _self->getWorldVerticesLength();
}

void spine_path_attachment_set_world_vertices_length(spine_path_attachment self, size_t value) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->setWorldVerticesLength(value);
}

size_t spine_path_attachment_get_weighted_vertex_count(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return _self->getWeightedVertexCount();
}

void spine_path_attachment_set_weighted_vertex_count(spine_path_attachment self, size_t value) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->setWeightedVertexCount(value);
}

size_t spine_path_attachment_get_unweighted_vertex_count(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return _self->getUnweightedVertexCount();
}

size_t spine_path_attachment_get_deform_length(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return _self->getDeformLength();
}

void spine_path_attachment_copy_to(spine_path_attachment self, spine_vertex_attachment other) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->copyTo(*((VertexAttachment *) other));
}

spine_array_group_data spine_path_attachment_get_groups(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return (spine_array_group_data) &_self->getGroups();
}

bool spine_path_attachment_has_groups(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return _self->hasGroups();
}

void spine_path_attachment_set_groups(spine_path_attachment self, spine_array_group_data groups) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->setGroups(*((Array<GroupData *> *) groups));
}

void spine_path_attachment_clear_groups(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->clearGroups();
}

const char *spine_path_attachment_get_name(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return _self->getName().buffer();
}

int spine_path_attachment_get_id(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return _self->getId();
}

/*@null*/ spine_attachment spine_path_attachment_get_timeline_attachment(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return (spine_attachment) _self->getTimelineAttachment();
}

void spine_path_attachment_set_timeline_attachment(spine_path_attachment self, /*@null*/ spine_attachment attachment) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->setTimelineAttachment((Attachment *) attachment);
}

spine_array_int spine_path_attachment_get_timeline_slots(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return (spine_array_int) &_self->getTimelineSlots();
}

void spine_path_attachment_set_timeline_slots(spine_path_attachment self, spine_array_int timelineSlots) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->setTimelineSlots(*((Array<int> *) timelineSlots));
}

bool spine_path_attachment_is_timeline_active(spine_path_attachment self, spine_array_slot slots, int slotIndex, bool appliedPose) {
	PathAttachment *_self = (PathAttachment *) self;
	return _self->isTimelineActive(*((Array<Slot *> *) slots), slotIndex, appliedPose);
}

spine_array_float spine_path_attachment_get_setup_block(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return (spine_array_float) &_self->getSetupBlock();
}

bool spine_path_attachment_has_setup_block(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return _self->hasSetupBlock();
}

int spine_path_attachment_get_ref_count(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	return _self->getRefCount();
}

void spine_path_attachment_reference(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->reference();
}

void spine_path_attachment_dereference(spine_path_attachment self) {
	PathAttachment *_self = (PathAttachment *) self;
	_self->dereference();
}

spine_rtti spine_path_attachment_rtti(void) {
	return (spine_rtti) &PathAttachment::rtti;
}
