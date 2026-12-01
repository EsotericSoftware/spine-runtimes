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

#include "skeleton_clipping.h"
#include <spine/spine.h>

using namespace spine;

spine_skeleton_clipping spine_skeleton_clipping_create(void) {
	return (spine_skeleton_clipping) new (__FILE__, __LINE__) SkeletonClipping();
}

void spine_skeleton_clipping_dispose(spine_skeleton_clipping self) {
	delete (SkeletonClipping *) self;
}

size_t spine_skeleton_clipping_clip_start(spine_skeleton_clipping self, spine_skeleton skeleton, spine_slot slot,
										  /*@null*/ spine_clipping_attachment clip) {
	SkeletonClipping *_self = (SkeletonClipping *) self;
	return _self->clipStart(*((Skeleton *) skeleton), *((Slot *) slot), (ClippingAttachment *) clip);
}

void spine_skeleton_clipping_clip_start_vertices(spine_skeleton_clipping self, /*@null*/ spine_clipping_attachment clip, /*@null*/ float *vertices,
												 int offset, int count) {
	SkeletonClipping *_self = (SkeletonClipping *) self;
	_self->clipStartVertices((ClippingAttachment *) clip, vertices, offset, count);
}

void spine_skeleton_clipping_clip_end_1(spine_skeleton_clipping self, spine_slot slot) {
	SkeletonClipping *_self = (SkeletonClipping *) self;
	_self->clipEnd(*((Slot *) slot));
}

void spine_skeleton_clipping_clip_end_2(spine_skeleton_clipping self) {
	SkeletonClipping *_self = (SkeletonClipping *) self;
	_self->clipEnd();
}

bool spine_skeleton_clipping_is_clipping(spine_skeleton_clipping self) {
	SkeletonClipping *_self = (SkeletonClipping *) self;
	return _self->isClipping();
}

/*@null*/ spine_clipping_attachment spine_skeleton_clipping_get_clip_attachment(spine_skeleton_clipping self) {
	SkeletonClipping *_self = (SkeletonClipping *) self;
	return (spine_clipping_attachment) _self->getClipAttachment();
}

int spine_skeleton_clipping_get_version(spine_skeleton_clipping self) {
	SkeletonClipping *_self = (SkeletonClipping *) self;
	return _self->getVersion();
}

bool spine_skeleton_clipping_get_inverse(spine_skeleton_clipping self) {
	SkeletonClipping *_self = (SkeletonClipping *) self;
	return _self->getInverse();
}

spine_array_float spine_skeleton_clipping_get_polygon(spine_skeleton_clipping self) {
	SkeletonClipping *_self = (SkeletonClipping *) self;
	return (spine_array_float) &_self->getPolygon();
}

spine_array_int spine_skeleton_clipping_triangulate(spine_skeleton_clipping self) {
	SkeletonClipping *_self = (SkeletonClipping *) self;
	return (spine_array_int) &_self->triangulate();
}

spine_clipping_visibility spine_skeleton_clipping_visibility(spine_skeleton_clipping self, /*@null*/ float *vertices, int offset, int vertexCount) {
	SkeletonClipping *_self = (SkeletonClipping *) self;
	return (spine_clipping_visibility) _self->visibility(vertices, offset, vertexCount);
}

int spine_skeleton_clipping_max_clipped_vertices(spine_skeleton_clipping self) {
	SkeletonClipping *_self = (SkeletonClipping *) self;
	return _self->maxClippedVertices();
}

bool spine_skeleton_clipping_clip_triangles_1(spine_skeleton_clipping self, /*@null*/ float *vertices, /*@null*/ unsigned short *triangles,
											  size_t trianglesLength) {
	SkeletonClipping *_self = (SkeletonClipping *) self;
	return _self->clipTriangles(vertices, triangles, trianglesLength);
}

bool spine_skeleton_clipping_clip_triangles_2(spine_skeleton_clipping self, /*@null*/ float *vertices, /*@null*/ unsigned short *triangles,
											  size_t trianglesLength, /*@null*/ float *uvs, size_t stride) {
	SkeletonClipping *_self = (SkeletonClipping *) self;
	return _self->clipTriangles(vertices, triangles, trianglesLength, uvs, stride);
}

bool spine_skeleton_clipping_clip_triangles_3(spine_skeleton_clipping self, spine_array_float vertices, spine_array_unsigned_short triangles,
											  spine_array_float uvs, size_t stride) {
	SkeletonClipping *_self = (SkeletonClipping *) self;
	return _self->clipTriangles(*((Array<float> *) vertices), *((Array<unsigned short> *) triangles), *((Array<float> *) uvs), stride);
}

spine_array_float spine_skeleton_clipping_get_clipped_vertices(spine_skeleton_clipping self) {
	SkeletonClipping *_self = (SkeletonClipping *) self;
	return (spine_array_float) &_self->getClippedVertices();
}

spine_array_unsigned_short spine_skeleton_clipping_get_clipped_triangles(spine_skeleton_clipping self) {
	SkeletonClipping *_self = (SkeletonClipping *) self;
	return (spine_array_unsigned_short) &_self->getClippedTriangles();
}

spine_array_float spine_skeleton_clipping_get_clipped_u_vs(spine_skeleton_clipping self) {
	SkeletonClipping *_self = (SkeletonClipping *) self;
	return (spine_array_float) &_self->getClippedUVs();
}
