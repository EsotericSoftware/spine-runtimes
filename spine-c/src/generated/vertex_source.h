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

#ifndef SPINE_SPINE_VERTEX_SOURCE_H
#define SPINE_SPINE_VERTEX_SOURCE_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_vertex_source spine_vertex_source_create(spine_slot_data slot, spine_vertex_attachment attachment);

SPINE_C_API void spine_vertex_source_dispose(spine_vertex_source self);

/**
 * Sets out's world transform from the vertices, validating the bones that are
 * read: the slot bone and the vertices' bones.
 *
 * @param world Scratch for the 3 world vertices, length >= 6.
 *
 * @return False if the slot's applied attachment doesn't match (see matches()), else true.
 */
SPINE_C_API bool spine_vertex_source_world_transform(spine_vertex_source self, spine_skeleton skeleton, spine_slot slot, spine_bone_pose out,
													 /*@null*/ float *world);
/**
 * Returns true if the attachment is the getAttachment() attachment or a linked
 * mesh or shape of it.
 */
SPINE_C_API bool spine_vertex_source_matches(spine_vertex_source self, /*@null*/ spine_attachment attachment);
/**
 * Computes derived data. Call after changing the attachment, the getVertices()
 * vertices, or the attachment's vertices.
 */
SPINE_C_API void spine_vertex_source_update(spine_vertex_source self);
/**
 * The slot whose attachment provides the vertices.
 */
SPINE_C_API spine_slot_data spine_vertex_source_get_slot(spine_vertex_source self);
/**
 * The attachment providing the vertices. Call update() after changing.
 */
SPINE_C_API spine_vertex_attachment spine_vertex_source_get_attachment(spine_vertex_source self);
SPINE_C_API void spine_vertex_source_set_attachment(spine_vertex_source self, spine_vertex_attachment attachment);
/**
 * The indices of the 3 vertices. Call update() after changing.
 */
SPINE_C_API spine_array_int spine_vertex_source_get_vertices(spine_vertex_source self);
/**
 * The weight of the first vertex for the position.
 */
SPINE_C_API float spine_vertex_source_get_weight1(spine_vertex_source self);
/**
 * The weight of the second vertex for the position. The third vertex has the
 * remaining weight.
 */
SPINE_C_API float spine_vertex_source_get_weight2(spine_vertex_source self);
SPINE_C_API void spine_vertex_source_set_weights(spine_vertex_source self, float weight1, float weight2);
/**
 * The edges from the first vertex to the second and third that give the slot
 * bone's transform, in its coordinate system: x1,y1,x2,y2.
 */
SPINE_C_API spine_array_float spine_vertex_source_get_reference(spine_vertex_source self);
SPINE_C_API void spine_vertex_source_set_reference(spine_vertex_source self, float x1, float y1, float x2, float y2);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_VERTEX_SOURCE_H */
