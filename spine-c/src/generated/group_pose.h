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

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_GROUP_POSE_H */
