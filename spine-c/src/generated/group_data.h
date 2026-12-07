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

#ifndef SPINE_SPINE_GROUP_DATA_H
#define SPINE_SPINE_GROUP_DATA_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_group_data spine_group_data_create(int index, const char *name);

SPINE_C_API void spine_group_data_dispose(spine_group_data self);

/**
 * The SkeletonData::getGroups() and Skeleton::getGroups() index of this group.
 */
SPINE_C_API int spine_group_data_get_index(spine_group_data self);
/**
 * The slot used as this group's clip source, or NULL if clipping is disabled or
 * getClipGroup() is the source.
 */
SPINE_C_API /*@null*/ spine_slot_data spine_group_data_get_clip_slot(spine_group_data self);
/**
 * Also clears the clip group.
 */
SPINE_C_API void spine_group_data_set_clip_slot(spine_group_data self, /*@null*/ spine_slot_data clipSlot);
/**
 * The group used as this group's clip source, or NULL if clipping is disabled
 * or getClipSlot() is the source.
 */
SPINE_C_API /*@null*/ spine_group_data spine_group_data_get_clip_group(spine_group_data self);
/**
 * Also clears the clip slot.
 */
SPINE_C_API void spine_group_data_set_clip_group(spine_group_data self, /*@null*/ spine_group_data clipGroup);
/**
 * When true, the group's slots are rendered to a buffer and combined so
 * tinting, opacity, and clipping apply to the group as a whole.
 */
SPINE_C_API bool spine_group_data_get_combine(spine_group_data self);
SPINE_C_API void spine_group_data_set_combine(spine_group_data self, bool combine);
/**
 * The blend mode for drawing the group when it is combined. The group's slots
 * are drawn with their own blend modes to the group's buffer, which is drawn
 * with this blend mode. A special mode blends the group with what a combined
 * group earlier in its slots' or attachments' groups has drawn below it, else
 * getBlendFallback() is used. BlendMode_Hidden doesn't draw the attachments in
 * the group, combined or not, eg for a clip group.
 */
SPINE_C_API spine_blend_mode spine_group_data_get_blend_mode(spine_group_data self);
SPINE_C_API void spine_group_data_set_blend_mode(spine_group_data self, spine_blend_mode blendMode);
/**
 * The blend mode used instead of a special getBlendMode() when the group isn't
 * in another combined group, or the renderer doesn't support the mode or
 * combined groups: a simple mode, or BlendMode_Hidden to not draw the group's
 * slots.
 */
SPINE_C_API spine_blend_mode spine_group_data_get_blend_fallback(spine_group_data self);
/**
 * Returns false and changes nothing for a special blend mode (the reference
 * runtime throws).
 */
SPINE_C_API bool spine_group_data_set_blend_fallback(spine_group_data self, spine_blend_mode blendFallback);
/**
 * For a special getBlendMode(): when false, nothing is drawn where the
 * enclosing combined group has drawn nothing below this group. When true, the
 * group is drawn as normal there. Canvas renderers always draw it there.
 */
SPINE_C_API bool spine_group_data_get_blend_spill(spine_group_data self);
SPINE_C_API void spine_group_data_set_blend_spill(spine_group_data self, bool blendSpill);
/**
 * When true, pixels outside the clip source are kept instead of pixels inside
 * it.
 */
SPINE_C_API bool spine_group_data_get_clip_inverse(spine_group_data self);
SPINE_C_API void spine_group_data_set_clip_inverse(spine_group_data self, bool clipInverse);
/**
 * When true, the clip source's luminance is the coverage instead of its alpha.
 */
SPINE_C_API bool spine_group_data_get_clip_luminance(spine_group_data self);
SPINE_C_API void spine_group_data_set_clip_luminance(spine_group_data self, bool clipLuminance);
/**
 * False if the group was hidden in Spine and nonessential data was exported.
 * Does not affect runtime rendering.
 */
SPINE_C_API bool spine_group_data_get_visible(spine_group_data self);
SPINE_C_API void spine_group_data_set_visible(spine_group_data self, bool visible);
/**
 * The setup pose that most animations are relative to.
 */
SPINE_C_API spine_group_pose spine_group_data_get_setup_pose(spine_group_data self);
SPINE_C_API const char *spine_group_data_get_name(spine_group_data self);
/**
 * When true, Skeleton::updateWorldTransform(Physics) only updates this
 * constraint if the Skeleton::getSkin() contains this constraint.
 *
 * See Skin::getConstraints().
 */
SPINE_C_API bool spine_group_data_get_skin_required(spine_group_data self);
SPINE_C_API void spine_group_data_set_skin_required(spine_group_data self, bool skinRequired);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_GROUP_DATA_H */
