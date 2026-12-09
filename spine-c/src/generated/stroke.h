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

#ifndef SPINE_SPINE_STROKE_H
#define SPINE_SPINE_STROKE_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_stroke spine_stroke_create(void);
SPINE_C_API spine_stroke spine_stroke_create2(spine_stroke other);

SPINE_C_API void spine_stroke_dispose(spine_stroke self);

SPINE_C_API spine_rtti spine_stroke_get_rtti(spine_stroke self);
/**
 * The stroke width. For a getLocal() stroke in the shape's coordinates, else in
 * world coordinates.
 */
SPINE_C_API float spine_stroke_get_width(spine_stroke self);
SPINE_C_API void spine_stroke_set_width(spine_stroke self, float width);
SPINE_C_API spine_join spine_stroke_get_join(spine_stroke self);
SPINE_C_API void spine_stroke_set_join(spine_stroke self, spine_join join);
SPINE_C_API spine_cap spine_stroke_get_cap(spine_stroke self);
SPINE_C_API void spine_stroke_set_cap(spine_stroke self, spine_cap cap);
SPINE_C_API spine_align spine_stroke_get_align(spine_stroke self);
SPINE_C_API void spine_stroke_set_align(spine_stroke self, spine_align align);
/**
 * Maximum miter or miter-clip length in stroke widths.
 */
SPINE_C_API float spine_stroke_get_miter_limit(spine_stroke self);
SPINE_C_API void spine_stroke_set_miter_limit(spine_stroke self, float miterLimit);
/**
 * The dash pattern, or NULL for a solid stroke. Owned by the stroke.
 */
SPINE_C_API /*@null*/ spine_dash spine_stroke_get_dash(spine_stroke self);
/**
 * Changes the style block layout: call ShapeAttachment::updateStyleBlock()
 * after.
 */
SPINE_C_API void spine_stroke_set_dash(spine_stroke self, /*@null*/ spine_dash dash);
/**
 * The taper, or NULL for a uniform width. Owned by the stroke.
 */
SPINE_C_API /*@null*/ spine_taper spine_stroke_get_taper(spine_stroke self);
/**
 * Changes the style block layout: call ShapeAttachment::updateStyleBlock()
 * after.
 */
SPINE_C_API void spine_stroke_set_taper(spine_stroke self, /*@null*/ spine_taper taper);
/**
 * The dash properties' index in the style block, or -1.
 */
SPINE_C_API int spine_stroke_get_block_dash(spine_stroke self);
/**
 * The taper properties' index in the style block, or -1.
 */
SPINE_C_API int spine_stroke_get_block_taper(spine_stroke self);
SPINE_C_API void spine_stroke_set_dash_phase(spine_stroke self, float phase);
/**
 * Sets a dash length. The pattern count is not keyable.
 */
SPINE_C_API void spine_stroke_set_dash_length(spine_stroke self, int index, float length);
SPINE_C_API void spine_stroke_set_taper_start(spine_stroke self, float length, float width, float ease);
SPINE_C_API void spine_stroke_set_taper_end(spine_stroke self, float length, float width, float ease);
SPINE_C_API /*@null*/ spine_style spine_stroke_copy(spine_stroke self);
SPINE_C_API float spine_stroke_reach(float width, spine_join join, float miterLimit);
/**
 * The style name, unique within the attachment.
 */
SPINE_C_API const char *spine_stroke_get_name(spine_stroke self);
SPINE_C_API void spine_stroke_set_name(spine_stroke self, const char *name);
SPINE_C_API bool spine_stroke_get_visible(spine_stroke self);
SPINE_C_API void spine_stroke_set_visible(spine_stroke self, bool visible);
/**
 * The style's setup color, multiplied by the paints. Mutations don't reach the
 * style block, use setColor().
 */
SPINE_C_API spine_color spine_stroke_get_color(spine_stroke self);
SPINE_C_API void spine_stroke_set_color(spine_stroke self, float r, float g, float b, float a);
/**
 * The blend mode used instead of the slot's BlendPose::getBlendMode(), a simple
 * mode. Not keyable. Only valid if hasBlend() is true.
 */
SPINE_C_API spine_blend_mode spine_stroke_get_blend(spine_stroke self);
/**
 * False if the slot's blend mode is used.
 */
SPINE_C_API bool spine_stroke_has_blend(spine_stroke self);
/**
 * Returns false and changes nothing unless the blend mode is simple: special
 * blend modes and BlendMode_Hidden are for slots and groups (the reference
 * runtime throws).
 */
SPINE_C_API bool spine_stroke_set_blend(spine_stroke self, spine_blend_mode blend);
SPINE_C_API void spine_stroke_clear_blend(spine_stroke self);
/**
 * The linear, radial, focal radial, or conic paint multiplied with the color
 * and texture, or NULL. Owned by the style.
 */
SPINE_C_API /*@null*/ spine_paint spine_stroke_get_gradient(spine_stroke self);
/**
 * Changes the style block layout: call ShapeAttachment::updateStyleBlock()
 * after. Takes ownership of the paint, except for a texture paint, which is
 * rejected: returns false, changes nothing and the caller keeps ownership (the
 * reference runtime throws).
 */
SPINE_C_API bool spine_stroke_set_gradient(spine_stroke self, /*@null*/ spine_paint gradient);
/**
 * The texture paint multiplied with the color and gradient, or NULL. Owned by
 * the style.
 */
SPINE_C_API /*@null*/ spine_paint spine_stroke_get_texture(spine_stroke self);
/**
 * Changes the style block layout: call ShapeAttachment::updateStyleBlock()
 * after. Takes ownership of the paint, except for a paint that isn't a texture
 * paint, which is rejected: returns false, changes nothing and the caller keeps
 * ownership (the reference runtime throws).
 */
SPINE_C_API bool spine_stroke_set_texture(spine_stroke self, /*@null*/ spine_paint texture);
/**
 * The trim window, or NULL for the whole contours. Owned by the style.
 */
SPINE_C_API /*@null*/ spine_trim spine_stroke_get_trim(spine_stroke self);
/**
 * Changes the style block layout: call ShapeAttachment::updateStyleBlock()
 * after.
 */
SPINE_C_API void spine_stroke_set_trim(spine_stroke self, /*@null*/ spine_trim trim);
/**
 * The feather blur, or NULL for crisp edges. Owned by the style.
 */
SPINE_C_API /*@null*/ spine_feather spine_stroke_get_feather(spine_stroke self);
/**
 * Changes the style block layout: call ShapeAttachment::updateStyleBlock()
 * after.
 */
SPINE_C_API void spine_stroke_set_feather(spine_stroke self, /*@null*/ spine_feather feather);
/**
 * True if stroke widths, dash lengths, and the feather are in shape space,
 * where bone scale affects them. Otherwise they are in world space, uniform
 * despite bone scale or shear.
 */
SPINE_C_API bool spine_stroke_get_local(spine_stroke self);
SPINE_C_API void spine_stroke_set_local(spine_stroke self, bool local);
/**
 * Indices into ShapeAttachment::getContours() of the contours the style paints,
 * ascending and unique. Only valid if hasContours() is true, else the style
 * paints all contours.
 */
SPINE_C_API spine_array_int spine_stroke_get_contours(spine_stroke self);
SPINE_C_API bool spine_stroke_has_contours(spine_stroke self);
SPINE_C_API void spine_stroke_set_contours(spine_stroke self, spine_array_int contours);
SPINE_C_API void spine_stroke_clear_contours(spine_stroke self);
/**
 * True if the style bins in vertical slabs.
 */
SPINE_C_API bool spine_stroke_get_rotated(spine_stroke self);
SPINE_C_API void spine_stroke_set_rotated(spine_stroke self, bool rotated);
/**
 * The index of the bone the style's contours are rigidly bound to, or -1.
 */
SPINE_C_API int spine_stroke_get_bone(spine_stroke self);
SPINE_C_API void spine_stroke_set_bone(spine_stroke self, int bone);
/**
 * The style's index in the attachment style block, assigned by
 * ShapeAttachment::updateStyleBlock().
 */
SPINE_C_API int spine_stroke_get_block_index(spine_stroke self);
/**
 * The trim properties' index in the style block, or -1.
 */
SPINE_C_API int spine_stroke_get_block_trim(spine_stroke self);
/**
 * The feather strength's index in the style block, or -1 when the style has no
 * feather.
 */
SPINE_C_API int spine_stroke_get_block_feather(spine_stroke self);
/**
 * The gradient properties' index in the style block, or -1 when there is no
 * gradient.
 */
SPINE_C_API int spine_stroke_get_block_gradient(spine_stroke self);
/**
 * The texture properties' index in the style block, or -1 when there is no
 * texture.
 */
SPINE_C_API int spine_stroke_get_block_texture(spine_stroke self);
SPINE_C_API void spine_stroke_set_trim_start(spine_stroke self, float start);
SPINE_C_API void spine_stroke_set_trim_end(spine_stroke self, float end);
SPINE_C_API void spine_stroke_set_trim_offset(spine_stroke self, float offset);
SPINE_C_API void spine_stroke_set_feather_strength(spine_stroke self, float strength);
SPINE_C_API void spine_stroke_set_gradient_offset(spine_stroke self, float offset);
SPINE_C_API void spine_stroke_set_texture_offset_x(spine_stroke self, float offsetX);
SPINE_C_API void spine_stroke_set_texture_offset_y(spine_stroke self, float offsetY);
SPINE_C_API void spine_stroke_set_sequence_index(spine_stroke self, int index);
/**
 * Sets a gradient stop. The stop count is not keyable.
 */
SPINE_C_API void spine_stroke_set_stop(spine_stroke self, int index, float position, float r, float g, float b, float a);
SPINE_C_API spine_rtti spine_stroke_rtti(void);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_STROKE_H */
