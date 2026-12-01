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

#include "shape_attachment.h"
#include <spine/spine.h>

using namespace spine;

spine_shape_attachment spine_shape_attachment_create(const char *name) {
	return (spine_shape_attachment) new (__FILE__, __LINE__) ShapeAttachment(String(name));
}

spine_shape_attachment spine_shape_attachment_create2(const char *name, spine_array_style styles) {
	return (spine_shape_attachment) new (__FILE__, __LINE__) ShapeAttachment(String(name), *((Array<Style *> *) styles));
}

void spine_shape_attachment_dispose(spine_shape_attachment self) {
	delete (ShapeAttachment *) self;
}

spine_rtti spine_shape_attachment_get_rtti(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_rtti) &_self->getRTTI();
}

void spine_shape_attachment_update_style_block(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->updateStyleBlock();
}

void spine_shape_attachment_modified(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->modified();
}

int spine_shape_attachment_get_version(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return _self->getVersion();
}

spine_color spine_shape_attachment_get_color(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_color) &_self->getColor();
}

/*@null*/ spine_shape_attachment spine_shape_attachment_get_source_shape(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_shape_attachment) _self->getSourceShape();
}

void spine_shape_attachment_set_source_shape(spine_shape_attachment self, /*@null*/ spine_shape_attachment sourceShape) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->setSourceShape((ShapeAttachment *) sourceShape);
}

spine_shape_attachment spine_shape_attachment_new_linked_shape(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_shape_attachment) &_self->newLinkedShape();
}

/*@null*/ spine_style spine_shape_attachment_find_style(spine_shape_attachment self, const char *name) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_style) _self->findStyle(String(name));
}

spine_array_style spine_shape_attachment_get_styles(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_array_style) &_self->getStyles();
}

spine_array_int spine_shape_attachment_get_contours(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_array_int) &_self->getContours();
}

void spine_shape_attachment_set_contours(spine_shape_attachment self, spine_array_int contours) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->setContours(*((Array<int> *) contours));
}

int spine_shape_attachment_get_control_length(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return _self->getControlLength();
}

void spine_shape_attachment_set_control_length(spine_shape_attachment self, int controlLength) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->setControlLength(controlLength);
}

spine_array_int spine_shape_attachment_get_split_contours(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_array_int) &_self->getSplitContours();
}

void spine_shape_attachment_set_split_contours(spine_shape_attachment self, spine_array_int splitContours) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->setSplitContours(*((Array<int> *) splitContours));
}

spine_array_float spine_shape_attachment_get_setup_block(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_array_float) &_self->getSetupBlock();
}

bool spine_shape_attachment_has_setup_block(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return _self->hasSetupBlock();
}

spine_array_int spine_shape_attachment_get_rigid_contours(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_array_int) &_self->getRigidContours();
}

void spine_shape_attachment_set_rigid_contours(spine_shape_attachment self, spine_array_int rigidContours) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->setRigidContours(*((Array<int> *) rigidContours));
}

int spine_shape_attachment_get_rigid_style_count(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return _self->getRigidStyleCount();
}

bool spine_shape_attachment_get_style_blends(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return _self->getStyleBlends();
}

spine_array_int spine_shape_attachment_get_weighted_offsets(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_array_int) &_self->getWeightedOffsets();
}

spine_array_int spine_shape_attachment_get_distinct_bones(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_array_int) &_self->getDistinctBones();
}

bool spine_shape_attachment_get_world_bounds(spine_shape_attachment self, spine_skeleton skeleton, spine_slot slot, /*@null*/ float *bounds,
											 spine_array_float scratch) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return _self->getWorldBounds(*((Skeleton *) skeleton), *((Slot *) slot), bounds, *((Array<float> *) scratch));
}

spine_array_int spine_shape_attachment_get_cubic_contours(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_array_int) &_self->getCubicContours();
}

void spine_shape_attachment_set_cubic_contours(spine_shape_attachment self, spine_array_int cubicContours) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->setCubicContours(*((Array<int> *) cubicContours));
}

spine_array_float spine_shape_attachment_get_splits(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_array_float) &_self->getSplits();
}

void spine_shape_attachment_set_splits(spine_shape_attachment self, spine_array_float splits) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->setSplits(*((Array<float> *) splits));
}

spine_array_int spine_shape_attachment_get_cubic_bones(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_array_int) &_self->getCubicBones();
}

void spine_shape_attachment_set_cubic_bones(spine_shape_attachment self, spine_array_int cubicBones) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->setCubicBones(*((Array<int> *) cubicBones));
}

spine_array_float spine_shape_attachment_get_cubic_vertices(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_array_float) &_self->getCubicVertices();
}

void spine_shape_attachment_set_cubic_vertices(spine_shape_attachment self, spine_array_float cubicVertices) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->setCubicVertices(*((Array<float> *) cubicVertices));
}

int spine_shape_attachment_get_cubic_weighted_vertex_count(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return _self->getCubicWeightedVertexCount();
}

void spine_shape_attachment_set_cubic_weighted_vertex_count(spine_shape_attachment self, int cubicWeightedVertexCount) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->setCubicWeightedVertexCount(cubicWeightedVertexCount);
}

spine_attachment spine_shape_attachment_copy(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_attachment) &_self->copy();
}

void spine_shape_attachment_compute_world_vertices_1(spine_shape_attachment self, spine_skeleton skeleton, spine_slot slot,
													 /*@null*/ float *worldVertices, int offset) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), worldVertices, offset);
}

void spine_shape_attachment_compute_world_vertices_2(spine_shape_attachment self, spine_skeleton skeleton, spine_slot slot,
													 spine_array_float worldVertices, int offset) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), *((Array<float> *) worldVertices), offset);
}

void spine_shape_attachment_compute_world_vertices_3(spine_shape_attachment self, spine_skeleton skeleton, spine_slot slot, int start, int count,
													 /*@null*/ float *worldVertices, int offset) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), start, count, worldVertices, offset);
}

void spine_shape_attachment_compute_world_vertices_4(spine_shape_attachment self, spine_skeleton skeleton, spine_slot slot, int start, int count,
													 spine_array_float worldVertices, int offset) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), start, count, *((Array<float> *) worldVertices), offset);
}

void spine_shape_attachment_compute_world_vertices_5(spine_shape_attachment self, spine_array_bone skeletonBones, spine_slot slot, int start,
													 int count, /*@null*/ float *worldVertices, int offset) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->computeWorldVertices(*((Array<Bone *> *) skeletonBones), *((Slot *) slot), start, count, worldVertices, offset);
}

void spine_shape_attachment_compute_world_vertices_6(spine_shape_attachment self, spine_skeleton skeleton, spine_slot slot, size_t start,
													 size_t count, /*@null*/ float *worldVertices, size_t offset, size_t stride) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), start, count, worldVertices, offset, stride);
}

void spine_shape_attachment_compute_world_vertices_7(spine_shape_attachment self, spine_skeleton skeleton, spine_slot slot, size_t start,
													 size_t count, spine_array_float worldVertices, size_t offset, size_t stride) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), start, count, *((Array<float> *) worldVertices), offset, stride);
}

void spine_shape_attachment_compute_weighted_vertices(spine_shape_attachment self, spine_array_bone skeletonBones, int bonesOffset,
													  int verticesOffset, int count, /*@null*/ float *worldVertices, int offset) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->computeWeightedVertices(*((Array<Bone *> *) skeletonBones), bonesOffset, verticesOffset, count, worldVertices, offset);
}

spine_array_int spine_shape_attachment_get_bones(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_array_int) &_self->getBones();
}

void spine_shape_attachment_set_bones(spine_shape_attachment self, spine_array_int bones) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->setBones(*((Array<int> *) bones));
}

spine_array_float spine_shape_attachment_get_vertices(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_array_float) &_self->getVertices();
}

void spine_shape_attachment_set_vertices(spine_shape_attachment self, spine_array_float vertices) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->setVertices(*((Array<float> *) vertices));
}

size_t spine_shape_attachment_get_world_vertices_length(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return _self->getWorldVerticesLength();
}

void spine_shape_attachment_set_world_vertices_length(spine_shape_attachment self, size_t value) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->setWorldVerticesLength(value);
}

size_t spine_shape_attachment_get_weighted_vertex_count(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return _self->getWeightedVertexCount();
}

void spine_shape_attachment_set_weighted_vertex_count(spine_shape_attachment self, size_t value) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->setWeightedVertexCount(value);
}

size_t spine_shape_attachment_get_unweighted_vertex_count(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return _self->getUnweightedVertexCount();
}

size_t spine_shape_attachment_get_deform_length(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return _self->getDeformLength();
}

void spine_shape_attachment_copy_to(spine_shape_attachment self, spine_vertex_attachment other) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->copyTo(*((VertexAttachment *) other));
}

spine_array_group_data spine_shape_attachment_get_groups(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_array_group_data) &_self->getGroups();
}

bool spine_shape_attachment_has_groups(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return _self->hasGroups();
}

void spine_shape_attachment_set_groups(spine_shape_attachment self, spine_array_group_data groups) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->setGroups(*((Array<GroupData *> *) groups));
}

void spine_shape_attachment_clear_groups(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->clearGroups();
}

const char *spine_shape_attachment_get_name(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return _self->getName().buffer();
}

int spine_shape_attachment_get_id(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return _self->getId();
}

/*@null*/ spine_attachment spine_shape_attachment_get_timeline_attachment(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_attachment) _self->getTimelineAttachment();
}

void spine_shape_attachment_set_timeline_attachment(spine_shape_attachment self, /*@null*/ spine_attachment attachment) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->setTimelineAttachment((Attachment *) attachment);
}

spine_array_int spine_shape_attachment_get_timeline_slots(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return (spine_array_int) &_self->getTimelineSlots();
}

void spine_shape_attachment_set_timeline_slots(spine_shape_attachment self, spine_array_int timelineSlots) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->setTimelineSlots(*((Array<int> *) timelineSlots));
}

bool spine_shape_attachment_is_timeline_active(spine_shape_attachment self, spine_array_slot slots, int slotIndex, bool appliedPose) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return _self->isTimelineActive(*((Array<Slot *> *) slots), slotIndex, appliedPose);
}

int spine_shape_attachment_get_ref_count(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	return _self->getRefCount();
}

void spine_shape_attachment_reference(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->reference();
}

void spine_shape_attachment_dereference(spine_shape_attachment self) {
	ShapeAttachment *_self = (ShapeAttachment *) self;
	_self->dereference();
}

spine_rtti spine_shape_attachment_rtti(void) {
	return (spine_rtti) &ShapeAttachment::rtti;
}
