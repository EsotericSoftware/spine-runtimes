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

#ifndef SPINE_SPINE_CLIPPING_ATTACHMENT_H
#define SPINE_SPINE_CLIPPING_ATTACHMENT_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_clipping_attachment spine_clipping_attachment_create(const char *name);

SPINE_C_API void spine_clipping_attachment_dispose(spine_clipping_attachment self);

SPINE_C_API spine_rtti spine_clipping_attachment_get_rtti(spine_clipping_attachment self);
/**
 * Clipping is performed between the clipping attachment's slot and the end
 * slot. If NULL, clipping is done until the end of the skeleton's rendering.
 */
SPINE_C_API /*@null*/ spine_slot_data spine_clipping_attachment_get_end_slot(spine_clipping_attachment self);
SPINE_C_API void spine_clipping_attachment_set_end_slot(spine_clipping_attachment self, /*@null*/ spine_slot_data inValue);
/**
 * When true the clipping polygon is treated as convex for more efficient
 * clipping. If the polygon deforms to concave then the convex hull is used.
 * When false the clipping polygon can be concave and if so has an additional
 * CPU cost. Inverse clipping always uses convex.
 */
SPINE_C_API bool spine_clipping_attachment_get_convex(spine_clipping_attachment self);
SPINE_C_API void spine_clipping_attachment_set_convex(spine_clipping_attachment self, bool convex);
/**
 * When false, everything inside the clipping polygon is visible. When true,
 * everything outside the clipping polygon is visible and clipping is convex.
 */
SPINE_C_API bool spine_clipping_attachment_get_inverse(spine_clipping_attachment self);
SPINE_C_API void spine_clipping_attachment_set_inverse(spine_clipping_attachment self, bool inverse);
SPINE_C_API spine_color spine_clipping_attachment_get_color(spine_clipping_attachment self);
SPINE_C_API spine_attachment spine_clipping_attachment_copy(spine_clipping_attachment self);
/**
 * Transforms the attachment's local vertices to world coordinates. If
 * SlotPose::getDeform() is not empty, it is used to deform the vertices.
 *
 * See https://esotericsoftware.com/spine-runtime-skeletons#World-transforms
 * World transforms in the Spine Runtimes Guide.
 *
 * @param start The index of the first vertices value to transform. Each vertex has 2 values, x and y.
 * @param count The number of world vertex values to output. Must be < = WorldVerticesLength - start.
 * @param worldVertices The output world vertices. Must have a length >= offset + count * stride / 2.
 * @param offset The worldVertices index to begin writing values.
 * @param stride The number of worldVertices entries between the value pairs written.
 */
SPINE_C_API void spine_clipping_attachment_compute_world_vertices_1(spine_clipping_attachment self, spine_skeleton skeleton, spine_slot slot,
																	size_t start, size_t count, /*@null*/ float *worldVertices, size_t offset,
																	size_t stride);
SPINE_C_API void spine_clipping_attachment_compute_world_vertices_2(spine_clipping_attachment self, spine_skeleton skeleton, spine_slot slot,
																	size_t start, size_t count, spine_array_float worldVertices, size_t offset,
																	size_t stride);
/**
 * Gets a unique ID for this attachment.
 */
SPINE_C_API int spine_clipping_attachment_get_id(spine_clipping_attachment self);
/**
 * The bones that affect the vertices. The entries are, for each vertex, the
 * number of bones affecting the vertex followed by that many bone indices,
 * which is Skeleton::getBones() index. Empty if this attachment has no weights.
 */
SPINE_C_API spine_array_int spine_clipping_attachment_get_bones(spine_clipping_attachment self);
SPINE_C_API void spine_clipping_attachment_set_bones(spine_clipping_attachment self, spine_array_int bones);
/**
 * The vertex positions in the bone's coordinate system. For a non-weighted
 * attachment, the values are x,y pairs for each vertex. For a weighted
 * attachment, the values are x,y,weight triplets for each bone affecting each
 * vertex.
 */
SPINE_C_API spine_array_float spine_clipping_attachment_get_vertices(spine_clipping_attachment self);
SPINE_C_API void spine_clipping_attachment_set_vertices(spine_clipping_attachment self, spine_array_float vertices);
SPINE_C_API size_t spine_clipping_attachment_get_world_vertices_length(spine_clipping_attachment self);
SPINE_C_API void spine_clipping_attachment_set_world_vertices_length(spine_clipping_attachment self, size_t inValue);
SPINE_C_API /*@null*/ spine_attachment spine_clipping_attachment_get_timeline_attachment(spine_clipping_attachment self);
SPINE_C_API void spine_clipping_attachment_set_timeline_attachment(spine_clipping_attachment self, /*@null*/ spine_attachment attachment);
SPINE_C_API void spine_clipping_attachment_copy_to(spine_clipping_attachment self, spine_vertex_attachment other);
SPINE_C_API const char *spine_clipping_attachment_get_name(spine_clipping_attachment self);
SPINE_C_API spine_array_int spine_clipping_attachment_get_timeline_slots(spine_clipping_attachment self);
SPINE_C_API void spine_clipping_attachment_set_timeline_slots(spine_clipping_attachment self, spine_array_int timelineSlots);
/**
 * Returns true if the slotIndex or any getTimelineSlots() have an attachment
 * whose getTimelineAttachment() is this attachment.
 *
 * @param slots The Skeleton::getSlots().
 * @param slotIndex The timeline's primary slot index.
 */
SPINE_C_API bool spine_clipping_attachment_is_timeline_active(spine_clipping_attachment self, spine_array_slot slots, int slotIndex,
															  bool appliedPose);
SPINE_C_API int spine_clipping_attachment_get_ref_count(spine_clipping_attachment self);
SPINE_C_API void spine_clipping_attachment_reference(spine_clipping_attachment self);
SPINE_C_API void spine_clipping_attachment_dereference(spine_clipping_attachment self);
SPINE_C_API spine_rtti spine_clipping_attachment_rtti(void);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_CLIPPING_ATTACHMENT_H */
