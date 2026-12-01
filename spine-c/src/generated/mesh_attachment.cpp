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

#include "mesh_attachment.h"
#include <spine/spine.h>

using namespace spine;

spine_mesh_attachment spine_mesh_attachment_create(const char *name, /*@null*/ spine_sequence sequence) {
	return (spine_mesh_attachment) new (__FILE__, __LINE__) MeshAttachment(String(name), (Sequence *) sequence);
}

void spine_mesh_attachment_dispose(spine_mesh_attachment self) {
	delete (MeshAttachment *) self;
}

spine_rtti spine_mesh_attachment_get_rtti(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return (spine_rtti) &_self->getRTTI();
}

void spine_mesh_attachment_compute_world_vertices_1(spine_mesh_attachment self, spine_skeleton skeleton, spine_slot slot, size_t start, size_t count,
													/*@null*/ float *worldVertices, size_t offset, size_t stride) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), start, count, worldVertices, offset, stride);
}

void spine_mesh_attachment_compute_world_vertices_2(spine_mesh_attachment self, spine_skeleton skeleton, spine_slot slot,
													/*@null*/ float *worldVertices, int offset) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), worldVertices, offset);
}

void spine_mesh_attachment_compute_world_vertices_3(spine_mesh_attachment self, spine_skeleton skeleton, spine_slot slot,
													spine_array_float worldVertices, int offset) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), *((Array<float> *) worldVertices), offset);
}

void spine_mesh_attachment_compute_world_vertices_4(spine_mesh_attachment self, spine_skeleton skeleton, spine_slot slot, int start, int count,
													/*@null*/ float *worldVertices, int offset) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), start, count, worldVertices, offset);
}

void spine_mesh_attachment_compute_world_vertices_5(spine_mesh_attachment self, spine_skeleton skeleton, spine_slot slot, int start, int count,
													spine_array_float worldVertices, int offset) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), start, count, *((Array<float> *) worldVertices), offset);
}

void spine_mesh_attachment_compute_world_vertices_6(spine_mesh_attachment self, spine_array_bone skeletonBones, spine_slot slot, int start, int count,
													/*@null*/ float *worldVertices, int offset) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->computeWorldVertices(*((Array<Bone *> *) skeletonBones), *((Slot *) slot), start, count, worldVertices, offset);
}

void spine_mesh_attachment_compute_world_vertices_7(spine_mesh_attachment self, spine_skeleton skeleton, spine_slot slot, size_t start, size_t count,
													spine_array_float worldVertices, size_t offset, size_t stride) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->computeWorldVertices(*((Skeleton *) skeleton), *((Slot *) slot), start, count, *((Array<float> *) worldVertices), offset, stride);
}

spine_array_float spine_mesh_attachment_get_region_u_vs(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return (spine_array_float) &_self->getRegionUVs();
}

void spine_mesh_attachment_set_region_u_vs(spine_mesh_attachment self, spine_array_float inValue) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->setRegionUVs(*((Array<float> *) inValue));
}

spine_array_unsigned_short spine_mesh_attachment_get_triangles(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return (spine_array_unsigned_short) &_self->getTriangles();
}

void spine_mesh_attachment_set_triangles(spine_mesh_attachment self, spine_array_unsigned_short inValue) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->setTriangles(*((Array<unsigned short> *) inValue));
}

int spine_mesh_attachment_get_hull_length(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return _self->getHullLength();
}

void spine_mesh_attachment_set_hull_length(spine_mesh_attachment self, int inValue) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->setHullLength(inValue);
}

spine_sequence spine_mesh_attachment_get_sequence(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return (spine_sequence) &_self->getSequence();
}

void spine_mesh_attachment_update_sequence(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->updateSequence();
}

const char *spine_mesh_attachment_get_path(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return _self->getPath().buffer();
}

void spine_mesh_attachment_set_path(spine_mesh_attachment self, const char *inValue) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->setPath(String(inValue));
}

spine_color spine_mesh_attachment_get_color(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return (spine_color) &_self->getColor();
}

/*@null*/ spine_mesh_attachment spine_mesh_attachment_get_source_mesh(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return (spine_mesh_attachment) _self->getSourceMesh();
}

void spine_mesh_attachment_set_source_mesh(spine_mesh_attachment self, /*@null*/ spine_mesh_attachment inValue) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->setSourceMesh((MeshAttachment *) inValue);
}

spine_array_unsigned_short spine_mesh_attachment_get_edges(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return (spine_array_unsigned_short) &_self->getEdges();
}

void spine_mesh_attachment_set_edges(spine_mesh_attachment self, spine_array_unsigned_short inValue) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->setEdges(*((Array<unsigned short> *) inValue));
}

float spine_mesh_attachment_get_width(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return _self->getWidth();
}

void spine_mesh_attachment_set_width(spine_mesh_attachment self, float inValue) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->setWidth(inValue);
}

float spine_mesh_attachment_get_height(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return _self->getHeight();
}

void spine_mesh_attachment_set_height(spine_mesh_attachment self, float inValue) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->setHeight(inValue);
}

spine_attachment spine_mesh_attachment_copy(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return (spine_attachment) &_self->copy();
}

spine_mesh_attachment spine_mesh_attachment_new_linked_mesh(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return (spine_mesh_attachment) &_self->newLinkedMesh();
}

void spine_mesh_attachment_compute_u_vs(/*@null*/ spine_texture_region region, spine_array_float regionUVs, spine_array_float uvs) {
	MeshAttachment::computeUVs((TextureRegion *) region, *((Array<float> *) regionUVs), *((Array<float> *) uvs));
}

void spine_mesh_attachment_compute_weighted_vertices(spine_mesh_attachment self, spine_array_bone skeletonBones, int bonesOffset, int verticesOffset,
													 int count, /*@null*/ float *worldVertices, int offset) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->computeWeightedVertices(*((Array<Bone *> *) skeletonBones), bonesOffset, verticesOffset, count, worldVertices, offset);
}

spine_array_int spine_mesh_attachment_get_bones(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return (spine_array_int) &_self->getBones();
}

void spine_mesh_attachment_set_bones(spine_mesh_attachment self, spine_array_int bones) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->setBones(*((Array<int> *) bones));
}

spine_array_float spine_mesh_attachment_get_vertices(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return (spine_array_float) &_self->getVertices();
}

void spine_mesh_attachment_set_vertices(spine_mesh_attachment self, spine_array_float vertices) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->setVertices(*((Array<float> *) vertices));
}

size_t spine_mesh_attachment_get_world_vertices_length(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return _self->getWorldVerticesLength();
}

void spine_mesh_attachment_set_world_vertices_length(spine_mesh_attachment self, size_t value) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->setWorldVerticesLength(value);
}

size_t spine_mesh_attachment_get_weighted_vertex_count(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return _self->getWeightedVertexCount();
}

void spine_mesh_attachment_set_weighted_vertex_count(spine_mesh_attachment self, size_t value) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->setWeightedVertexCount(value);
}

size_t spine_mesh_attachment_get_unweighted_vertex_count(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return _self->getUnweightedVertexCount();
}

size_t spine_mesh_attachment_get_deform_length(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return _self->getDeformLength();
}

void spine_mesh_attachment_copy_to(spine_mesh_attachment self, spine_vertex_attachment other) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->copyTo(*((VertexAttachment *) other));
}

spine_array_group_data spine_mesh_attachment_get_groups(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return (spine_array_group_data) &_self->getGroups();
}

bool spine_mesh_attachment_has_groups(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return _self->hasGroups();
}

void spine_mesh_attachment_set_groups(spine_mesh_attachment self, spine_array_group_data groups) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->setGroups(*((Array<GroupData *> *) groups));
}

void spine_mesh_attachment_clear_groups(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->clearGroups();
}

const char *spine_mesh_attachment_get_name(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return _self->getName().buffer();
}

int spine_mesh_attachment_get_id(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return _self->getId();
}

/*@null*/ spine_attachment spine_mesh_attachment_get_timeline_attachment(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return (spine_attachment) _self->getTimelineAttachment();
}

void spine_mesh_attachment_set_timeline_attachment(spine_mesh_attachment self, /*@null*/ spine_attachment attachment) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->setTimelineAttachment((Attachment *) attachment);
}

spine_array_int spine_mesh_attachment_get_timeline_slots(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return (spine_array_int) &_self->getTimelineSlots();
}

void spine_mesh_attachment_set_timeline_slots(spine_mesh_attachment self, spine_array_int timelineSlots) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->setTimelineSlots(*((Array<int> *) timelineSlots));
}

bool spine_mesh_attachment_is_timeline_active(spine_mesh_attachment self, spine_array_slot slots, int slotIndex, bool appliedPose) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return _self->isTimelineActive(*((Array<Slot *> *) slots), slotIndex, appliedPose);
}

spine_array_float spine_mesh_attachment_get_setup_block(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return (spine_array_float) &_self->getSetupBlock();
}

bool spine_mesh_attachment_has_setup_block(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return _self->hasSetupBlock();
}

int spine_mesh_attachment_get_ref_count(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	return _self->getRefCount();
}

void spine_mesh_attachment_reference(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->reference();
}

void spine_mesh_attachment_dereference(spine_mesh_attachment self) {
	MeshAttachment *_self = (MeshAttachment *) self;
	_self->dereference();
}

spine_rtti spine_mesh_attachment_rtti(void) {
	return (spine_rtti) &MeshAttachment::rtti;
}
