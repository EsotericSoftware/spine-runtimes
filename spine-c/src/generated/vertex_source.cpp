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

#include "vertex_source.h"
#include <spine/spine.h>

using namespace spine;

spine_vertex_source spine_vertex_source_create(spine_slot_data slot, spine_vertex_attachment attachment) {
	return (spine_vertex_source) new (__FILE__, __LINE__) VertexSource(*((SlotData *) slot), *((VertexAttachment *) attachment));
}

void spine_vertex_source_dispose(spine_vertex_source self) {
	delete (VertexSource *) self;
}

bool spine_vertex_source_world_transform(spine_vertex_source self, spine_skeleton skeleton, spine_slot slot, spine_bone_pose out,
										 /*@null*/ float *world) {
	VertexSource *_self = (VertexSource *) self;
	return _self->worldTransform(*((Skeleton *) skeleton), *((Slot *) slot), *((BonePose *) out), world);
}

bool spine_vertex_source_matches(spine_vertex_source self, /*@null*/ spine_attachment attachment) {
	VertexSource *_self = (VertexSource *) self;
	return _self->matches((Attachment *) attachment);
}

void spine_vertex_source_update(spine_vertex_source self) {
	VertexSource *_self = (VertexSource *) self;
	_self->update();
}

spine_slot_data spine_vertex_source_get_slot(spine_vertex_source self) {
	VertexSource *_self = (VertexSource *) self;
	return (spine_slot_data) &_self->getSlot();
}

spine_vertex_attachment spine_vertex_source_get_attachment(spine_vertex_source self) {
	VertexSource *_self = (VertexSource *) self;
	return (spine_vertex_attachment) &_self->getAttachment();
}

void spine_vertex_source_set_attachment(spine_vertex_source self, spine_vertex_attachment attachment) {
	VertexSource *_self = (VertexSource *) self;
	_self->setAttachment(*((VertexAttachment *) attachment));
}

spine_array_int spine_vertex_source_get_vertices(spine_vertex_source self) {
	VertexSource *_self = (VertexSource *) self;
	return (spine_array_int) &_self->getVertices();
}

float spine_vertex_source_get_weight1(spine_vertex_source self) {
	VertexSource *_self = (VertexSource *) self;
	return _self->getWeight1();
}

float spine_vertex_source_get_weight2(spine_vertex_source self) {
	VertexSource *_self = (VertexSource *) self;
	return _self->getWeight2();
}

void spine_vertex_source_set_weights(spine_vertex_source self, float weight1, float weight2) {
	VertexSource *_self = (VertexSource *) self;
	_self->setWeights(weight1, weight2);
}

spine_array_float spine_vertex_source_get_reference(spine_vertex_source self) {
	VertexSource *_self = (VertexSource *) self;
	return (spine_array_float) &_self->getReference();
}

void spine_vertex_source_set_reference(spine_vertex_source self, float x1, float y1, float x2, float y2) {
	VertexSource *_self = (VertexSource *) self;
	_self->setReference(x1, y1, x2, y2);
}
