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
 * getClipGroup() is the source. The slot's attachment is also drawn unless it
 * is hidden (Slot::isHidden()).
 */
SPINE_C_API /*@null*/ spine_slot_data spine_group_data_get_clip_slot(spine_group_data self);
/**
 * Also clears the clip group.
 */
SPINE_C_API void spine_group_data_set_clip_slot(spine_group_data self, /*@null*/ spine_slot_data clipSlot);
/**
 * The group used as this group's clip source, or NULL if clipping is disabled
 * or getClipSlot() is the source. The source is all slots or attachments in the
 * clip group. Members are also drawn unless they are hidden (Slot::isHidden()),
 * eg by the clip group's blend mode.
 */
SPINE_C_API /*@null*/ spine_group_data spine_group_data_get_clip_group(spine_group_data self);
/**
 * Also clears the clip slot.
 */
SPINE_C_API void spine_group_data_set_clip_group(spine_group_data self, /*@null*/ spine_group_data clipGroup);
/**
 * When true, the group's slots are rendered to a buffer and combined so
 * tinting, opacity, and clipping apply to the group as a whole. The buffer is
 * drawn with the GroupPose blend mode.
 */
SPINE_C_API bool spine_group_data_get_combine(spine_group_data self);
SPINE_C_API void spine_group_data_set_combine(spine_group_data self, bool combine);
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
