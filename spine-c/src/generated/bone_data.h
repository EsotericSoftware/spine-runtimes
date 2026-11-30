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

#ifndef SPINE_SPINE_BONE_DATA_H
#define SPINE_SPINE_BONE_DATA_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_bone_data spine_bone_data_create(int index, const char *name, /*@null*/ spine_bone_data parent);

SPINE_C_API void spine_bone_data_dispose(spine_bone_data self);

/**
 * The Skeleton::getBones() index for this bone.
 */
SPINE_C_API int spine_bone_data_get_index(spine_bone_data self);
/**
 * The parent bone, or NULL if this bone is the root.
 */
SPINE_C_API /*@null*/ spine_bone_data spine_bone_data_get_parent(spine_bone_data self);
SPINE_C_API float spine_bone_data_get_length(spine_bone_data self);
SPINE_C_API void spine_bone_data_set_length(spine_bone_data self, float inValue);
SPINE_C_API spine_color spine_bone_data_get_color(spine_bone_data self);
/**
 * The bone icon name as it was in Spine, or empty if nonessential data was not
 * exported.
 */
SPINE_C_API const char *spine_bone_data_get_icon(spine_bone_data self);
SPINE_C_API void spine_bone_data_set_icon(spine_bone_data self, const char *icon);
/**
 * The bone icon's display size scale, or 1 if nonessential data was not
 * exported.
 */
SPINE_C_API float spine_bone_data_get_icon_size(spine_bone_data self);
SPINE_C_API void spine_bone_data_set_icon_size(spine_bone_data self, float iconSize);
/**
 * The bone icon's display rotation in degrees, or 0 if nonessential data was
 * not exported.
 */
SPINE_C_API float spine_bone_data_get_icon_rotation(spine_bone_data self);
SPINE_C_API void spine_bone_data_set_icon_rotation(spine_bone_data self, float iconRotation);
SPINE_C_API bool spine_bone_data_get_visible(spine_bone_data self);
SPINE_C_API void spine_bone_data_set_visible(spine_bone_data self, bool inValue);
/**
 * The setup pose that most animations are relative to.
 */
SPINE_C_API spine_bone_pose spine_bone_data_get_setup_pose(spine_bone_data self);
SPINE_C_API const char *spine_bone_data_get_name(spine_bone_data self);
/**
 * When true, Skeleton::updateWorldTransform(Physics) only updates this
 * constraint if the Skeleton::getSkin() contains this constraint.
 *
 * See Skin::getConstraints().
 */
SPINE_C_API bool spine_bone_data_get_skin_required(spine_bone_data self);
SPINE_C_API void spine_bone_data_set_skin_required(spine_bone_data self, bool skinRequired);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_BONE_DATA_H */
