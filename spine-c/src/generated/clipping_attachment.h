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
 * Transforms all local vertices to world coordinates, writing x,y pairs.
 */
SPINE_C_API void spine_clipping_attachment_compute_world_vertices_1(spine_clipping_attachment self, spine_skeleton skeleton, spine_slot slot,
																	/*@null*/ float *worldVertices, int offset);
SPINE_C_API void spine_clipping_attachment_compute_world_vertices_2(spine_clipping_attachment self, spine_skeleton skeleton, spine_slot slot,
																	spine_array_float worldVertices, int offset);
/**
 * Transforms a range of world vertex values to world coordinates, writing
 * tightly packed x,y pairs.
 */
SPINE_C_API void spine_clipping_attachment_compute_world_vertices_3(spine_clipping_attachment self, spine_skeleton skeleton, spine_slot slot,
																	int start, int count, /*@null*/ float *worldVertices, int offset);
SPINE_C_API void spine_clipping_attachment_compute_world_vertices_4(spine_clipping_attachment self, spine_skeleton skeleton, spine_slot slot,
																	int start, int count, spine_array_float worldVertices, int offset);
/**
 * Uses the specified bones for weighted vertices. Unweighted vertices always
 * use the slot's bone.
 */
SPINE_C_API void spine_clipping_attachment_compute_world_vertices_5(spine_clipping_attachment self, spine_array_bone skeletonBones, spine_slot slot,
																	int start, int count, /*@null*/ float *worldVertices, int offset);
/**
 * Compatibility overload for the pre-5.0 strided API.
 */
SPINE_C_API void spine_clipping_attachment_compute_world_vertices_6(spine_clipping_attachment self, spine_skeleton skeleton, spine_slot slot,
																	size_t start, size_t count, /*@null*/ float *worldVertices, size_t offset,
																	size_t stride);
SPINE_C_API void spine_clipping_attachment_compute_world_vertices_7(spine_clipping_attachment self, spine_skeleton skeleton, spine_slot slot,
																	size_t start, size_t count, spine_array_float worldVertices, size_t offset,
																	size_t stride);
/**
 * Transforms weighted vertices from precomputed bones and vertices offsets,
 * without deform.
 */
SPINE_C_API void spine_clipping_attachment_compute_weighted_vertices(spine_clipping_attachment self, spine_array_bone skeletonBones, int bonesOffset,
																	 int verticesOffset, int count, /*@null*/ float *worldVertices, int offset);
/**
 * The bones that affect weighted vertices. Empty when getWeightedVertexCount()
 * is zero.
 */
SPINE_C_API spine_array_int spine_clipping_attachment_get_bones(spine_clipping_attachment self);
SPINE_C_API void spine_clipping_attachment_set_bones(spine_clipping_attachment self, spine_array_int bones);
/**
 * First getUnweightedVertexCount() values are x,y pairs. Remaining values are
 * x,y,weight influence triplets.
 */
SPINE_C_API spine_array_float spine_clipping_attachment_get_vertices(spine_clipping_attachment self);
SPINE_C_API void spine_clipping_attachment_set_vertices(spine_clipping_attachment self, spine_array_float vertices);
SPINE_C_API size_t spine_clipping_attachment_get_world_vertices_length(spine_clipping_attachment self);
SPINE_C_API void spine_clipping_attachment_set_world_vertices_length(spine_clipping_attachment self, size_t value);
SPINE_C_API size_t spine_clipping_attachment_get_weighted_vertex_count(spine_clipping_attachment self);
SPINE_C_API void spine_clipping_attachment_set_weighted_vertex_count(spine_clipping_attachment self, size_t value);
SPINE_C_API size_t spine_clipping_attachment_get_unweighted_vertex_count(spine_clipping_attachment self);
/**
 * The number of deform values required by this attachment.
 */
SPINE_C_API size_t spine_clipping_attachment_get_deform_length(spine_clipping_attachment self);
SPINE_C_API void spine_clipping_attachment_copy_to(spine_clipping_attachment self, spine_vertex_attachment other);
/**
 * Ordered group memberships, outer to inner. Only used if hasGroups() is true,
 * else the attachment inherits the slot's groups.
 */
SPINE_C_API spine_array_group_data spine_clipping_attachment_get_groups(spine_clipping_attachment self);
/**
 * False means the attachment inherits its slot's groups. True with an empty
 * array means no group memberships.
 */
SPINE_C_API bool spine_clipping_attachment_has_groups(spine_clipping_attachment self);
SPINE_C_API void spine_clipping_attachment_set_groups(spine_clipping_attachment self, spine_array_group_data groups);
SPINE_C_API void spine_clipping_attachment_clear_groups(spine_clipping_attachment self);
SPINE_C_API const char *spine_clipping_attachment_get_name(spine_clipping_attachment self);
/**
 * Returns a unique ID for this attachment.
 */
SPINE_C_API int spine_clipping_attachment_get_id(spine_clipping_attachment self);
SPINE_C_API /*@null*/ spine_attachment spine_clipping_attachment_get_timeline_attachment(spine_clipping_attachment self);
SPINE_C_API void spine_clipping_attachment_set_timeline_attachment(spine_clipping_attachment self, /*@null*/ spine_attachment attachment);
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
/**
 * The setup values of the attachment's keyable properties, or an empty array if
 * the attachment has none.
 */
SPINE_C_API spine_array_float spine_clipping_attachment_get_setup_block(spine_clipping_attachment self);
/**
 * False if the attachment has no keyable properties, in which case
 * getSetupBlock() is empty.
 */
SPINE_C_API bool spine_clipping_attachment_has_setup_block(spine_clipping_attachment self);
SPINE_C_API int spine_clipping_attachment_get_ref_count(spine_clipping_attachment self);
SPINE_C_API void spine_clipping_attachment_reference(spine_clipping_attachment self);
SPINE_C_API void spine_clipping_attachment_dereference(spine_clipping_attachment self);
SPINE_C_API spine_rtti spine_clipping_attachment_rtti(void);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_CLIPPING_ATTACHMENT_H */
