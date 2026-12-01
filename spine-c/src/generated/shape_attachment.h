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

#ifndef SPINE_SPINE_SHAPE_ATTACHMENT_H
#define SPINE_SPINE_SHAPE_ATTACHMENT_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_shape_attachment spine_shape_attachment_create(const char *name);
/**
 * The shape takes ownership of the styles.
 */
SPINE_C_API spine_shape_attachment spine_shape_attachment_create2(const char *name, spine_array_style styles);

SPINE_C_API void spine_shape_attachment_dispose(spine_shape_attachment self);

SPINE_C_API spine_rtti spine_shape_attachment_get_rtti(spine_shape_attachment self);
/**
 * Call after changing the style structure to rebuild the setup block from the
 * styles.
 */
SPINE_C_API void spine_shape_attachment_update_style_block(spine_shape_attachment self);
/**
 * Call after changing the vertices or topology to derive the geometry caches
 * and style bounds, then call it on each linked shape, which copies the
 * source's geometry. Required before the shape is used again: getters don't
 * sync (they may be called from multiple threads), debug builds assert, and the
 * reference runtime throws.
 */
SPINE_C_API void spine_shape_attachment_modified(spine_shape_attachment self);
/**
 * The geometry version, unique across attachments, changed by modified(). A
 * linked shape has its source's version.
 */
SPINE_C_API int spine_shape_attachment_get_version(spine_shape_attachment self);
/**
 * The color the attachment is tinted, to be combined with SlotPose::getColor().
 */
SPINE_C_API spine_color spine_shape_attachment_get_color(spine_shape_attachment self);
/**
 * The source shape if this is a linked shape, else NULL.
 */
SPINE_C_API /*@null*/ spine_shape_attachment spine_shape_attachment_get_source_shape(spine_shape_attachment self);
/**
 * Sets the source shape, sharing its geometry. Call modified() after.
 */
SPINE_C_API void spine_shape_attachment_set_source_shape(spine_shape_attachment self, /*@null*/ spine_shape_attachment sourceShape);
/**
 * Returns a new shape with copies of this shape's styles and the source shape
 * set to this shape's source shape, or this shape if it has none.
 */
SPINE_C_API spine_shape_attachment spine_shape_attachment_new_linked_shape(spine_shape_attachment self);
/**
 * The first style with the specified name, or NULL.
 */
SPINE_C_API /*@null*/ spine_style spine_shape_attachment_find_style(spine_shape_attachment self, const char *name);
/**
 * Ordered fill and stroke styles, owned by the shape. Call updateStyleBlock()
 * after changing.
 */
SPINE_C_API spine_array_style spine_shape_attachment_get_styles(spine_shape_attachment self);
/**
 * Contours as quadratic Beziers: one entry per contour, its first vertex's
 * index < < 1, with bit 0 set when closed.
 */
SPINE_C_API spine_array_int spine_shape_attachment_get_contours(spine_shape_attachment self);
SPINE_C_API void spine_shape_attachment_set_contours(spine_shape_attachment self, spine_array_int contours);
/**
 * The number of getVertices() entries that are control points. Anchor points
 * follow them.
 */
SPINE_C_API int spine_shape_attachment_get_control_length(spine_shape_attachment self);
SPINE_C_API void spine_shape_attachment_set_control_length(spine_shape_attachment self, int controlLength);
/**
 * Contours of cubics, converted to quadratics each frame: ascending, unique
 * indices into getContours(). Empty if none.
 */
SPINE_C_API spine_array_int spine_shape_attachment_get_split_contours(spine_shape_attachment self);
SPINE_C_API void spine_shape_attachment_set_split_contours(spine_shape_attachment self, spine_array_int splitContours);
/**
 * The setup values of the styles' keyable properties.
 */
SPINE_C_API spine_array_float spine_shape_attachment_get_setup_block(spine_shape_attachment self);
SPINE_C_API bool spine_shape_attachment_has_setup_block(spine_shape_attachment self);
/**
 * Contours only rigid styles paint: ascending, unique indices into
 * getContours(). Empty if none.
 */
SPINE_C_API spine_array_int spine_shape_attachment_get_rigid_contours(spine_shape_attachment self);
SPINE_C_API void spine_shape_attachment_set_rigid_contours(spine_shape_attachment self, spine_array_int rigidContours);
/**
 * The number of styles with a bone (Style::getBone() >= 0).
 */
SPINE_C_API int spine_shape_attachment_get_rigid_style_count(spine_shape_attachment self);
/**
 * True if a style has a blend mode.
 */
SPINE_C_API bool spine_shape_attachment_get_style_blends(spine_shape_attachment self);
/**
 * For each contour, then for the anchors at getControlLength(): the getBones()
 * and getVertices() offsets of its first weighted vertex. Derived by
 * modified().
 */
SPINE_C_API spine_array_int spine_shape_attachment_get_weighted_offsets(spine_shape_attachment self);
/**
 * The Skeleton::getBones() indices in getBones(), each once, ascending. Derived
 * by modified().
 */
SPINE_C_API spine_array_int spine_shape_attachment_get_distinct_bones(spine_shape_attachment self);
/**
 * Stroke and feather padded world AABB: minX,minY,maxX,maxY. The shape must be
 * the slot's applied attachment.
 *
 * @return False if nothing is visible.
 */
SPINE_C_API bool spine_shape_attachment_get_world_bounds(spine_shape_attachment self, spine_skeleton skeleton, spine_slot slot,
														 /*@null*/ float *bounds, spine_array_float scratch);
/**
 * Nonessential cubic contours. Empty if unavailable.
 */
SPINE_C_API spine_array_int spine_shape_attachment_get_cubic_contours(spine_shape_attachment self);
SPINE_C_API void spine_shape_attachment_set_cubic_contours(spine_shape_attachment self, spine_array_int cubicContours);
/**
 * Nonessential pinned fractional quadratic count per outgoing cubic knot. Empty
 * if unavailable.
 */
SPINE_C_API spine_array_float spine_shape_attachment_get_splits(spine_shape_attachment self);
SPINE_C_API void spine_shape_attachment_set_splits(spine_shape_attachment self, spine_array_float splits);
/**
 * Nonessential cubic contour bones for weighted vertices. Empty when
 * unavailable or no cubic vertices are weighted.
 */
SPINE_C_API spine_array_int spine_shape_attachment_get_cubic_bones(spine_shape_attachment self);
SPINE_C_API void spine_shape_attachment_set_cubic_bones(spine_shape_attachment self, spine_array_int cubicBones);
/**
 * Nonessential cubic contour vertices. Empty if unavailable.
 */
SPINE_C_API spine_array_float spine_shape_attachment_get_cubic_vertices(spine_shape_attachment self);
SPINE_C_API void spine_shape_attachment_set_cubic_vertices(spine_shape_attachment self, spine_array_float cubicVertices);
/**
 * Nonessential number of weighted vertex values at the end of
 * getCubicVertices() (2 per vertex).
 */
SPINE_C_API int spine_shape_attachment_get_cubic_weighted_vertex_count(spine_shape_attachment self);
SPINE_C_API void spine_shape_attachment_set_cubic_weighted_vertex_count(spine_shape_attachment self, int cubicWeightedVertexCount);
SPINE_C_API spine_attachment spine_shape_attachment_copy(spine_shape_attachment self);
/**
 * Transforms all local vertices to world coordinates, writing x,y pairs.
 */
SPINE_C_API void spine_shape_attachment_compute_world_vertices_1(spine_shape_attachment self, spine_skeleton skeleton, spine_slot slot,
																 /*@null*/ float *worldVertices, int offset);
SPINE_C_API void spine_shape_attachment_compute_world_vertices_2(spine_shape_attachment self, spine_skeleton skeleton, spine_slot slot,
																 spine_array_float worldVertices, int offset);
/**
 * Transforms a range of world vertex values to world coordinates, writing
 * tightly packed x,y pairs.
 */
SPINE_C_API void spine_shape_attachment_compute_world_vertices_3(spine_shape_attachment self, spine_skeleton skeleton, spine_slot slot, int start,
																 int count, /*@null*/ float *worldVertices, int offset);
SPINE_C_API void spine_shape_attachment_compute_world_vertices_4(spine_shape_attachment self, spine_skeleton skeleton, spine_slot slot, int start,
																 int count, spine_array_float worldVertices, int offset);
/**
 * Uses the specified bones for weighted vertices. Unweighted vertices always
 * use the slot's bone.
 */
SPINE_C_API void spine_shape_attachment_compute_world_vertices_5(spine_shape_attachment self, spine_array_bone skeletonBones, spine_slot slot,
																 int start, int count, /*@null*/ float *worldVertices, int offset);
/**
 * Compatibility overload for the pre-5.0 strided API.
 */
SPINE_C_API void spine_shape_attachment_compute_world_vertices_6(spine_shape_attachment self, spine_skeleton skeleton, spine_slot slot, size_t start,
																 size_t count, /*@null*/ float *worldVertices, size_t offset, size_t stride);
SPINE_C_API void spine_shape_attachment_compute_world_vertices_7(spine_shape_attachment self, spine_skeleton skeleton, spine_slot slot, size_t start,
																 size_t count, spine_array_float worldVertices, size_t offset, size_t stride);
/**
 * Transforms weighted vertices from precomputed bones and vertices offsets,
 * without deform.
 */
SPINE_C_API void spine_shape_attachment_compute_weighted_vertices(spine_shape_attachment self, spine_array_bone skeletonBones, int bonesOffset,
																  int verticesOffset, int count, /*@null*/ float *worldVertices, int offset);
/**
 * The bones that affect weighted vertices. Empty when getWeightedVertexCount()
 * is zero.
 */
SPINE_C_API spine_array_int spine_shape_attachment_get_bones(spine_shape_attachment self);
SPINE_C_API void spine_shape_attachment_set_bones(spine_shape_attachment self, spine_array_int bones);
/**
 * First getUnweightedVertexCount() values are x,y pairs. Remaining values are
 * x,y,weight influence triplets.
 */
SPINE_C_API spine_array_float spine_shape_attachment_get_vertices(spine_shape_attachment self);
SPINE_C_API void spine_shape_attachment_set_vertices(spine_shape_attachment self, spine_array_float vertices);
SPINE_C_API size_t spine_shape_attachment_get_world_vertices_length(spine_shape_attachment self);
SPINE_C_API void spine_shape_attachment_set_world_vertices_length(spine_shape_attachment self, size_t value);
SPINE_C_API size_t spine_shape_attachment_get_weighted_vertex_count(spine_shape_attachment self);
SPINE_C_API void spine_shape_attachment_set_weighted_vertex_count(spine_shape_attachment self, size_t value);
SPINE_C_API size_t spine_shape_attachment_get_unweighted_vertex_count(spine_shape_attachment self);
/**
 * The number of deform values required by this attachment.
 */
SPINE_C_API size_t spine_shape_attachment_get_deform_length(spine_shape_attachment self);
SPINE_C_API void spine_shape_attachment_copy_to(spine_shape_attachment self, spine_vertex_attachment other);
/**
 * Ordered group memberships, outer to inner. Only used if hasGroups() is true,
 * else the attachment inherits the slot's groups.
 */
SPINE_C_API spine_array_group_data spine_shape_attachment_get_groups(spine_shape_attachment self);
/**
 * False means the attachment inherits its slot's groups. True with an empty
 * array means no group memberships.
 */
SPINE_C_API bool spine_shape_attachment_has_groups(spine_shape_attachment self);
SPINE_C_API void spine_shape_attachment_set_groups(spine_shape_attachment self, spine_array_group_data groups);
SPINE_C_API void spine_shape_attachment_clear_groups(spine_shape_attachment self);
SPINE_C_API const char *spine_shape_attachment_get_name(spine_shape_attachment self);
/**
 * Returns a unique ID for this attachment.
 */
SPINE_C_API int spine_shape_attachment_get_id(spine_shape_attachment self);
SPINE_C_API /*@null*/ spine_attachment spine_shape_attachment_get_timeline_attachment(spine_shape_attachment self);
SPINE_C_API void spine_shape_attachment_set_timeline_attachment(spine_shape_attachment self, /*@null*/ spine_attachment attachment);
SPINE_C_API spine_array_int spine_shape_attachment_get_timeline_slots(spine_shape_attachment self);
SPINE_C_API void spine_shape_attachment_set_timeline_slots(spine_shape_attachment self, spine_array_int timelineSlots);
/**
 * Returns true if the slotIndex or any getTimelineSlots() have an attachment
 * whose getTimelineAttachment() is this attachment.
 *
 * @param slots The Skeleton::getSlots().
 * @param slotIndex The timeline's primary slot index.
 */
SPINE_C_API bool spine_shape_attachment_is_timeline_active(spine_shape_attachment self, spine_array_slot slots, int slotIndex, bool appliedPose);
SPINE_C_API int spine_shape_attachment_get_ref_count(spine_shape_attachment self);
SPINE_C_API void spine_shape_attachment_reference(spine_shape_attachment self);
SPINE_C_API void spine_shape_attachment_dereference(spine_shape_attachment self);
SPINE_C_API spine_rtti spine_shape_attachment_rtti(void);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_SHAPE_ATTACHMENT_H */
