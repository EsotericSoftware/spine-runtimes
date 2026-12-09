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

#ifndef SPINE_SPINE_GROUP_POSE_H
#define SPINE_SPINE_GROUP_POSE_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_group_pose spine_group_pose_create(void);

SPINE_C_API void spine_group_pose_dispose(spine_group_pose self);

SPINE_C_API void spine_group_pose_set(spine_group_pose self, spine_group_pose pose);
/**
 * The color to tint the group. If a dark color is set, this is used as the
 * light color for tint black.
 */
SPINE_C_API spine_color spine_group_pose_get_color(spine_group_pose self);
/**
 * The dark color used to tint this group for tint black. Only valid if
 * hasDarkColor() is true. The dark color's alpha is not used.
 */
SPINE_C_API spine_color spine_group_pose_get_dark_color(spine_group_pose self);
/**
 * Returns true if this group uses tint black. All of a group's poses must agree
 * whether a dark color is used.
 */
SPINE_C_API bool spine_group_pose_has_dark_color(spine_group_pose self);
SPINE_C_API void spine_group_pose_set_has_dark_color(spine_group_pose self, bool hasDarkColor);
/**
 * How much of the clip to hide: 0 shows everything, 1 hides everything. Default
 * 0.5, which with softness 1 leaves coverage unchanged.
 */
SPINE_C_API float spine_group_pose_get_clip_threshold(spine_group_pose self);
SPINE_C_API void spine_group_pose_set_clip_threshold(spine_group_pose self, float clipThreshold);
/**
 * The width of the coverage ramp around the clip threshold's edge center.
 */
SPINE_C_API float spine_group_pose_get_clip_softness(spine_group_pose self);
SPINE_C_API void spine_group_pose_set_clip_softness(spine_group_pose self, float clipSoftness);
/**
 * The blend mode for drawing a slot's attachment, or a group when it is
 * GroupData::getCombine() combined: the group's slots are drawn with their own
 * blend modes to the group's buffer, which is drawn with this blend mode.
 *
 * BlendMode_Hidden doesn't draw the slot's attachment or, combined or not, the
 * attachments in the group, eg for a group's GroupData::getClipSlot() clip slot
 * or GroupData::getClipGroup() clip group. See Slot::isHidden().
 *
 * A special mode (BlendMode_isSpecial()) blends with what the innermost
 * combined group around the slot has drawn below it, or for a group a combined
 * group earlier in its slots' or attachments' groups, else getBlendFallback()
 * is used.
 */
SPINE_C_API spine_blend_mode spine_group_pose_get_blend_mode(spine_group_pose self);
SPINE_C_API void spine_group_pose_set_blend_mode(spine_group_pose self, spine_blend_mode blendMode);
/**
 * The blend mode used instead of a special getBlendMode() when the slot or
 * group isn't in a combined group, or the renderer doesn't support the mode or
 * combined groups: a simple mode (BlendMode_isSimple()), or BlendMode_Hidden to
 * not draw the slot's attachment or the group's slots.
 */
SPINE_C_API spine_blend_mode spine_group_pose_get_blend_fallback(spine_group_pose self);
/**
 * Returns false and changes nothing for a special blend mode (the reference
 * runtime throws).
 */
SPINE_C_API bool spine_group_pose_set_blend_fallback(spine_group_pose self, spine_blend_mode blendFallback);
/**
 * For a special getBlendMode(): when false, nothing is drawn where the combined
 * group has drawn nothing below the slot's attachment or the group. When true,
 * it is drawn as normal there. Canvas renderers always draw it there.
 */
SPINE_C_API bool spine_group_pose_get_blend_spill(spine_group_pose self);
SPINE_C_API void spine_group_pose_set_blend_spill(spine_group_pose self, bool blendSpill);
/**
 * How much of the blend mode is drawn, 0 to 1, for modes that have an amount
 * (BlendMode_hasAmount()). For BlendMode_Additive 0 draws as BlendMode_Normal:
 * renderers that can't draw in between draw fully additive unless this is 0.
 * For special modes it weakens the color within the blend, rather than fading
 * the result as alpha does: 0 leaves what is below unchanged. It doesn't change
 * getBlendSpill(). Canvas renderers may draw special modes in full. Default 1.
 */
SPINE_C_API float spine_group_pose_get_blend_amount(spine_group_pose self);
SPINE_C_API void spine_group_pose_set_blend_amount(spine_group_pose self, float blendAmount);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_GROUP_POSE_H */
