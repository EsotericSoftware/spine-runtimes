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

#ifndef SPINE_SPINE_STYLE_H
#define SPINE_SPINE_STYLE_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API void spine_style_dispose(spine_style self);

SPINE_C_API spine_rtti spine_style_get_rtti(spine_style self);
/**
 * The style name, unique within the attachment.
 */
SPINE_C_API const char *spine_style_get_name(spine_style self);
SPINE_C_API void spine_style_set_name(spine_style self, const char *name);
SPINE_C_API bool spine_style_get_visible(spine_style self);
SPINE_C_API void spine_style_set_visible(spine_style self, bool visible);
/**
 * The style's setup color, multiplied by the paints. Mutations don't reach the
 * style block, use setColor().
 */
SPINE_C_API spine_color spine_style_get_color(spine_style self);
SPINE_C_API void spine_style_set_color(spine_style self, float r, float g, float b, float a);
/**
 * The blend mode used instead of the slot's BlendPose::getBlendMode(), a simple
 * mode. Not keyable. Only valid if hasBlend() is true.
 */
SPINE_C_API spine_blend_mode spine_style_get_blend(spine_style self);
/**
 * False if the slot's blend mode is used.
 */
SPINE_C_API bool spine_style_has_blend(spine_style self);
/**
 * Returns false and changes nothing unless the blend mode is simple: special
 * blend modes and BlendMode_Hidden are for slots and groups (the reference
 * runtime throws).
 */
SPINE_C_API bool spine_style_set_blend(spine_style self, spine_blend_mode blend);
SPINE_C_API void spine_style_clear_blend(spine_style self);
/**
 * The linear, radial, focal radial, or conic paint multiplied with the color
 * and texture, or NULL. Owned by the style.
 */
SPINE_C_API /*@null*/ spine_paint spine_style_get_gradient(spine_style self);
/**
 * Changes the style block layout: call ShapeAttachment::updateStyleBlock()
 * after. Takes ownership of the paint, except for a texture paint, which is
 * rejected: returns false, changes nothing and the caller keeps ownership (the
 * reference runtime throws).
 */
SPINE_C_API bool spine_style_set_gradient(spine_style self, /*@null*/ spine_paint gradient);
/**
 * The texture paint multiplied with the color and gradient, or NULL. Owned by
 * the style.
 */
SPINE_C_API /*@null*/ spine_paint spine_style_get_texture(spine_style self);
/**
 * Changes the style block layout: call ShapeAttachment::updateStyleBlock()
 * after. Takes ownership of the paint, except for a paint that isn't a texture
 * paint, which is rejected: returns false, changes nothing and the caller keeps
 * ownership (the reference runtime throws).
 */
SPINE_C_API bool spine_style_set_texture(spine_style self, /*@null*/ spine_paint texture);
/**
 * The trim window, or NULL for the whole contours. Owned by the style.
 */
SPINE_C_API /*@null*/ spine_trim spine_style_get_trim(spine_style self);
/**
 * Changes the style block layout: call ShapeAttachment::updateStyleBlock()
 * after.
 */
SPINE_C_API void spine_style_set_trim(spine_style self, /*@null*/ spine_trim trim);
/**
 * The feather blur, or NULL for crisp edges. Owned by the style.
 */
SPINE_C_API /*@null*/ spine_feather spine_style_get_feather(spine_style self);
/**
 * Changes the style block layout: call ShapeAttachment::updateStyleBlock()
 * after.
 */
SPINE_C_API void spine_style_set_feather(spine_style self, /*@null*/ spine_feather feather);
/**
 * True if stroke widths, dash lengths, and the feather are in shape space,
 * where bone scale affects them. Otherwise they are in world space, uniform
 * despite bone scale or shear.
 */
SPINE_C_API bool spine_style_get_local(spine_style self);
SPINE_C_API void spine_style_set_local(spine_style self, bool local);
/**
 * Indices into ShapeAttachment::getContours() of the contours the style paints,
 * ascending and unique. Only valid if hasContours() is true, else the style
 * paints all contours.
 */
SPINE_C_API spine_array_int spine_style_get_contours(spine_style self);
SPINE_C_API bool spine_style_has_contours(spine_style self);
SPINE_C_API void spine_style_set_contours(spine_style self, spine_array_int contours);
SPINE_C_API void spine_style_clear_contours(spine_style self);
/**
 * True if the style bins in vertical slabs.
 */
SPINE_C_API bool spine_style_get_rotated(spine_style self);
SPINE_C_API void spine_style_set_rotated(spine_style self, bool rotated);
/**
 * The index of the bone the style's contours are rigidly bound to, or -1.
 */
SPINE_C_API int spine_style_get_bone(spine_style self);
SPINE_C_API void spine_style_set_bone(spine_style self, int bone);
/**
 * The style's index in the attachment style block, assigned by
 * ShapeAttachment::updateStyleBlock().
 */
SPINE_C_API int spine_style_get_block_index(spine_style self);
/**
 * The trim properties' index in the style block, or -1.
 */
SPINE_C_API int spine_style_get_block_trim(spine_style self);
/**
 * The feather strength's index in the style block, or -1 when the style has no
 * feather.
 */
SPINE_C_API int spine_style_get_block_feather(spine_style self);
/**
 * The gradient properties' index in the style block, or -1 when there is no
 * gradient.
 */
SPINE_C_API int spine_style_get_block_gradient(spine_style self);
/**
 * The texture properties' index in the style block, or -1 when there is no
 * texture.
 */
SPINE_C_API int spine_style_get_block_texture(spine_style self);
SPINE_C_API void spine_style_set_trim_start(spine_style self, float start);
SPINE_C_API void spine_style_set_trim_end(spine_style self, float end);
SPINE_C_API void spine_style_set_trim_offset(spine_style self, float offset);
SPINE_C_API void spine_style_set_feather_strength(spine_style self, float strength);
SPINE_C_API void spine_style_set_gradient_offset(spine_style self, float offset);
SPINE_C_API void spine_style_set_texture_offset_x(spine_style self, float offsetX);
SPINE_C_API void spine_style_set_texture_offset_y(spine_style self, float offsetY);
SPINE_C_API void spine_style_set_sequence_index(spine_style self, int index);
/**
 * Sets a gradient stop. The stop count is not keyable.
 */
SPINE_C_API void spine_style_set_stop(spine_style self, int index, float position, float r, float g, float b, float a);
/**
 * Returns a copy of this style.
 */
SPINE_C_API /*@null*/ spine_style spine_style_copy(spine_style self);
SPINE_C_API spine_rtti spine_style_rtti(void);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_STYLE_H */
