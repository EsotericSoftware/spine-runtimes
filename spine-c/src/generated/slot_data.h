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

#ifndef SPINE_SPINE_SLOT_DATA_H
#define SPINE_SPINE_SLOT_DATA_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_slot_data spine_slot_data_create(int index, const char *name, spine_bone_data boneData);

SPINE_C_API void spine_slot_data_dispose(spine_slot_data self);

/**
 * The Skeleton::getSlots() index for this slot.
 */
SPINE_C_API int spine_slot_data_get_index(spine_slot_data self);
/**
 * The bone this slot belongs to.
 */
SPINE_C_API spine_bone_data spine_slot_data_get_bone_data(spine_slot_data self);
SPINE_C_API void spine_slot_data_set_attachment_name(spine_slot_data self, const char *attachmentName);
/**
 * The name of the attachment that is visible for this slot in the setup pose,
 * or empty if no attachment is visible.
 */
SPINE_C_API const char *spine_slot_data_get_attachment_name(spine_slot_data self);
/**
 * Ordered group memberships, outer to inner.
 */
SPINE_C_API spine_array_group_data spine_slot_data_get_groups(spine_slot_data self);
/**
 * The blend mode for drawing the slot's attachment. BlendMode_Hidden doesn't
 * draw it, eg for a group's clip source. A special mode blends the attachment
 * with what the slot's innermost combined group has drawn below it, else
 * getBlendFallback() is used.
 */
SPINE_C_API spine_blend_mode spine_slot_data_get_blend_mode(spine_slot_data self);
SPINE_C_API void spine_slot_data_set_blend_mode(spine_slot_data self, spine_blend_mode blendMode);
/**
 * The blend mode used instead of a special getBlendMode() when the slot isn't
 * in a combined group, or the renderer doesn't support the mode or combined
 * groups: a simple mode, or BlendMode_Hidden to not draw the attachment.
 */
SPINE_C_API spine_blend_mode spine_slot_data_get_blend_fallback(spine_slot_data self);
/**
 * Returns false and changes nothing for a special blend mode (the reference
 * runtime throws).
 */
SPINE_C_API bool spine_slot_data_set_blend_fallback(spine_slot_data self, spine_blend_mode blendFallback);
/**
 * For a special getBlendMode(): when false, nothing is drawn where the combined
 * group has drawn nothing below the attachment. When true, the attachment is
 * drawn as normal there. Canvas renderers always draw it there.
 */
SPINE_C_API bool spine_slot_data_get_blend_spill(spine_slot_data self);
SPINE_C_API void spine_slot_data_set_blend_spill(spine_slot_data self, bool blendSpill);
/**
 * False if the slot was hidden in Spine and nonessential data was exported.
 * Does not affect runtime rendering.
 */
SPINE_C_API bool spine_slot_data_get_visible(spine_slot_data self);
SPINE_C_API void spine_slot_data_set_visible(spine_slot_data self, bool visible);
/**
 * The setup pose that most animations are relative to.
 */
SPINE_C_API spine_slot_pose spine_slot_data_get_setup_pose(spine_slot_data self);
SPINE_C_API const char *spine_slot_data_get_name(spine_slot_data self);
/**
 * When true, Skeleton::updateWorldTransform(Physics) only updates this
 * constraint if the Skeleton::getSkin() contains this constraint.
 *
 * See Skin::getConstraints().
 */
SPINE_C_API bool spine_slot_data_get_skin_required(spine_slot_data self);
SPINE_C_API void spine_slot_data_set_skin_required(spine_slot_data self, bool skinRequired);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_SLOT_DATA_H */
