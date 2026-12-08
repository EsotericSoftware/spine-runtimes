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

#ifndef SPINE_SPINE_PAINT_H
#define SPINE_SPINE_PAINT_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_paint spine_paint_create(void);
SPINE_C_API spine_paint spine_paint_create2(spine_paint other);

SPINE_C_API void spine_paint_dispose(spine_paint self);

SPINE_C_API spine_paint_type spine_paint_get_type(spine_paint self);
SPINE_C_API void spine_paint_set_type(spine_paint self, spine_paint_type type);
/**
 * Tiling for a gradient paint.
 */
SPINE_C_API spine_tile spine_paint_get_tile(spine_paint self);
SPINE_C_API void spine_paint_set_tile(spine_paint self, spine_tile tile);
/**
 * Tiling on X for a texture paint.
 */
SPINE_C_API spine_tile spine_paint_get_tile_x(spine_paint self);
SPINE_C_API void spine_paint_set_tile_x(spine_paint self, spine_tile tileX);
/**
 * Tiling on Y for a texture paint.
 */
SPINE_C_API spine_tile spine_paint_get_tile_y(spine_paint self);
SPINE_C_API void spine_paint_set_tile_y(spine_paint self, spine_tile tileY);
/**
 * Setup shift for a gradient paint before tiling, where 1 is the ramp's length.
 * Positive is toward the linear end point, outward for radial and focal radial,
 * and counterclockwise (y up) for conic.
 */
SPINE_C_API float spine_paint_get_offset(spine_paint self);
SPINE_C_API void spine_paint_set_offset(spine_paint self, float offset);
/**
 * Setup shift on X for a texture paint before tiling, where 1 is the image's
 * width. Positive is toward the U axis point.
 */
SPINE_C_API float spine_paint_get_offset_x(spine_paint self);
SPINE_C_API void spine_paint_set_offset_x(spine_paint self, float offsetX);
/**
 * Setup shift on Y for a texture paint before tiling, where 1 is the image's
 * height. Positive is toward the V axis point.
 */
SPINE_C_API float spine_paint_get_offset_y(spine_paint self);
SPINE_C_API void spine_paint_set_offset_y(spine_paint self, float offsetY);
/**
 * Setup stops of a gradient, up to 16 position,r,g,b,a groups. Positions are 0
 * to 1 and don't decrease.
 */
SPINE_C_API spine_array_float spine_paint_get_stops(spine_paint self);
/**
 * Returns false and changes nothing if the length isn't a multiple of 5 or
 * there are more than 16 stops (the reference runtime throws).
 */
SPINE_C_API bool spine_paint_set_stops(spine_paint self, spine_array_float stops);
/**
 * The offset in the ShapeAttachment world vertices of the paint's first anchor
 * point.
 */
SPINE_C_API int spine_paint_get_anchor(spine_paint self);
SPINE_C_API void spine_paint_set_anchor(spine_paint self, int anchor);
/**
 * The name used to find the getSequence() regions for PaintType_Texture.
 */
SPINE_C_API const char *spine_paint_get_path(spine_paint self);
SPINE_C_API void spine_paint_set_path(spine_paint self, const char *path);
/**
 * The sequence that provides texture regions for a texture paint, or NULL. The
 * paint owns the sequence.
 */
SPINE_C_API /*@null*/ spine_sequence spine_paint_get_sequence(spine_paint self);
SPINE_C_API void spine_paint_set_sequence(spine_paint self, /*@null*/ spine_sequence sequence);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_PAINT_H */
