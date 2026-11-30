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

#ifndef SPINE_SPINE_SKELETON_BOUNDS_H
#define SPINE_SPINE_SKELETON_BOUNDS_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_skeleton_bounds spine_skeleton_bounds_create(void);

SPINE_C_API void spine_skeleton_bounds_dispose(spine_skeleton_bounds self);

/**
 * Clears any previous polygons, finds all visible bounding box attachments, and
 * computes the world vertices for each bounding box's polygon.
 *
 * @param skeleton The skeleton.
 * @param updateAabb If true, the axis aligned bounding box containing all the polygons is computed. If false, the SkeletonBounds AABB methods will always return true.
 */
SPINE_C_API void spine_skeleton_bounds_update(spine_skeleton_bounds self, spine_skeleton skeleton, bool updateAabb);
/**
 * Returns true if the axis aligned bounding box contains the point.
 */
SPINE_C_API bool spine_skeleton_bounds_aabb_contains_point(spine_skeleton_bounds self, float x, float y);
/**
 * Returns true if the axis aligned bounding box intersects the line segment.
 */
SPINE_C_API bool spine_skeleton_bounds_aabb_intersects_segment(spine_skeleton_bounds self, float x1, float y1, float x2, float y2);
/**
 * Returns true if the axis aligned bounding box intersects the axis aligned
 * bounding box of the specified bounds.
 */
SPINE_C_API bool spine_skeleton_bounds_aabb_intersects_skeleton(spine_skeleton_bounds self, spine_skeleton_bounds bounds);
/**
 * Returns true if the polygon contains the point.
 */
SPINE_C_API bool spine_skeleton_bounds_contains_point_1(spine_skeleton_bounds self, spine_polygon polygon, float x, float y);
/**
 * Returns the first bounding box attachment that contains the point, or null.
 * When doing many checks, it is usually more efficient to only call this method
 * if aabbContainsPoint(float, float) returns true.
 */
SPINE_C_API /*@null*/ spine_bounding_box_attachment spine_skeleton_bounds_contains_point_2(spine_skeleton_bounds self, float x, float y);
/**
 * Returns the first bounding box attachment that contains any part of the line
 * segment, or null. When doing many checks, it is usually more efficient to
 * only call this method if aabbIntersectsSegment(float, float, float, float)
 * returns true.
 */
SPINE_C_API /*@null*/ spine_bounding_box_attachment spine_skeleton_bounds_intersects_segment_1(spine_skeleton_bounds self, float x1, float y1,
																							   float x2, float y2);
/**
 * Returns true if the polygon contains any part of the line segment.
 */
SPINE_C_API bool spine_skeleton_bounds_intersects_segment_2(spine_skeleton_bounds self, spine_polygon polygon, float x1, float y1, float x2,
															float y2);
/**
 * Returns the polygon for the given bounding box attachment or null if no
 * polygon can be found for the attachment. Requires a call to update() first.
 */
SPINE_C_API /*@null*/ spine_polygon spine_skeleton_bounds_get_polygon(spine_skeleton_bounds self, /*@null*/ spine_bounding_box_attachment attachment);
/**
 * Returns the bounding box for the given polygon or null. Requires a call to
 * update() first.
 */
SPINE_C_API /*@null*/ spine_bounding_box_attachment spine_skeleton_bounds_get_bounding_box(spine_skeleton_bounds self,
																						   /*@null*/ spine_polygon polygon);
/**
 * Returns all polygons or an empty array. Requires a call to update() first.
 */
SPINE_C_API spine_array_polygon spine_skeleton_bounds_get_polygons(spine_skeleton_bounds self);
/**
 * Returns all bounding boxes. Requires a call to update() first.
 */
SPINE_C_API spine_array_bounding_box_attachment spine_skeleton_bounds_get_bounding_boxes(spine_skeleton_bounds self);
/**
 * The left edge of the axis aligned bounding box.
 */
SPINE_C_API float spine_skeleton_bounds_get_min_x(spine_skeleton_bounds self);
/**
 * The bottom edge of the axis aligned bounding box.
 */
SPINE_C_API float spine_skeleton_bounds_get_min_y(spine_skeleton_bounds self);
/**
 * The right edge of the axis aligned bounding box.
 */
SPINE_C_API float spine_skeleton_bounds_get_max_x(spine_skeleton_bounds self);
/**
 * The top edge of the axis aligned bounding box.
 */
SPINE_C_API float spine_skeleton_bounds_get_max_y(spine_skeleton_bounds self);
/**
 * The width of the axis aligned bounding box.
 */
SPINE_C_API float spine_skeleton_bounds_get_width(spine_skeleton_bounds self);
/**
 * The height of the axis aligned bounding box.
 */
SPINE_C_API float spine_skeleton_bounds_get_height(spine_skeleton_bounds self);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_SKELETON_BOUNDS_H */
