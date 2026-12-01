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

#ifndef SPINE_SPINE_SKELETON_CLIPPING_H
#define SPINE_SPINE_SKELETON_CLIPPING_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_skeleton_clipping spine_skeleton_clipping_create(void);

SPINE_C_API void spine_skeleton_clipping_dispose(spine_skeleton_clipping self);

/**
 * Starts clipping with the clipping attachment's world vertices, if clipping is
 * not already active.
 *
 * @return The number of convex polygons the clip is decomposed into, 0 if clipping did not start. Unlike the reference runtime, which prepares the clip lazily on first use, this prepares (and for concave clips triangulates and decomposes) the clip immediately to return the count.
 */
SPINE_C_API size_t spine_skeleton_clipping_clip_start(spine_skeleton_clipping self, spine_skeleton skeleton, spine_slot slot,
													  /*@null*/ spine_clipping_attachment clip);
/**
 * Starts clipping with precomputed clip polygon world vertices, x,y pairs. The
 * clip is prepared lazily. Named clipStart in the reference runtime: a distinct
 * name keeps the C API's clip_start function name for the overload above.
 */
SPINE_C_API void spine_skeleton_clipping_clip_start_vertices(spine_skeleton_clipping self, /*@null*/ spine_clipping_attachment clip,
															 /*@null*/ float *vertices, int offset, int count);
SPINE_C_API void spine_skeleton_clipping_clip_end_1(spine_skeleton_clipping self, spine_slot slot);
SPINE_C_API void spine_skeleton_clipping_clip_end_2(spine_skeleton_clipping self);
SPINE_C_API bool spine_skeleton_clipping_is_clipping(spine_skeleton_clipping self);
/**
 * The active clipping attachment, or NULL.
 */
SPINE_C_API /*@null*/ spine_clipping_attachment spine_skeleton_clipping_get_clip_attachment(spine_skeleton_clipping self);
/**
 * Incremented each time clipping starts.
 */
SPINE_C_API int spine_skeleton_clipping_get_version(spine_skeleton_clipping self);
/**
 * Inverse set when clipping started.
 */
SPINE_C_API bool spine_skeleton_clipping_get_inverse(spine_skeleton_clipping self);
/**
 * The world space clip polygon, made convex for non-convex inverse clips.
 */
SPINE_C_API spine_array_float spine_skeleton_clipping_get_polygon(spine_skeleton_clipping self);
/**
 * Triangulates getPolygon(), once per clip. The returned array is reused.
 */
SPINE_C_API spine_array_int spine_skeleton_clipping_triangulate(spine_skeleton_clipping self);
/**
 * Classifies x,y vertices against the active clip by their bounds: visible when
 * no triangle needs clipping, hidden when clipping removes them all, else
 * partial. Requires isClipping().
 */
SPINE_C_API spine_clipping_visibility spine_skeleton_clipping_visibility(spine_skeleton_clipping self, /*@null*/ float *vertices, int offset,
																		 int vertexCount);
/**
 * Conservative maximum vertices the clipTriangles methods can output per source
 * triangle for the active clip. Requires isClipping().
 */
SPINE_C_API int spine_skeleton_clipping_max_clipped_vertices(spine_skeleton_clipping self);
/**
 * Clips x,y positions into getClippedVertices() and getClippedTriangles().
 * Triangles are uint16: output over 65,536 vertices (maxClippedVertices() per
 * triangle) wraps them.
 *
 * @return False when no triangle crossed or was hidden by the clip, so the source can be drawn unchanged.
 */
SPINE_C_API bool spine_skeleton_clipping_clip_triangles_1(spine_skeleton_clipping self, /*@null*/ float *vertices,
														  /*@null*/ unsigned short *triangles, size_t trianglesLength);
/**
 * Clips positions with the given stride and UVs into getClippedVertices(),
 * getClippedUVs() and getClippedTriangles(). Unclipped triangles are copied.
 *
 * @return False when no triangle crossed or was hidden by the clip, so the source can be drawn unchanged.
 */
SPINE_C_API bool spine_skeleton_clipping_clip_triangles_2(spine_skeleton_clipping self, /*@null*/ float *vertices,
														  /*@null*/ unsigned short *triangles, size_t trianglesLength, /*@null*/ float *uvs,
														  size_t stride);
SPINE_C_API bool spine_skeleton_clipping_clip_triangles_3(spine_skeleton_clipping self, spine_array_float vertices,
														  spine_array_unsigned_short triangles, spine_array_float uvs, size_t stride);
SPINE_C_API spine_array_float spine_skeleton_clipping_get_clipped_vertices(spine_skeleton_clipping self);
SPINE_C_API spine_array_unsigned_short spine_skeleton_clipping_get_clipped_triangles(spine_skeleton_clipping self);
SPINE_C_API spine_array_float spine_skeleton_clipping_get_clipped_u_vs(spine_skeleton_clipping self);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_SKELETON_CLIPPING_H */
