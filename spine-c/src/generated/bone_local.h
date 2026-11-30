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

#ifndef SPINE_SPINE_BONE_LOCAL_H
#define SPINE_SPINE_BONE_LOCAL_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_bone_local spine_bone_local_create(void);

SPINE_C_API void spine_bone_local_dispose(spine_bone_local self);

SPINE_C_API void spine_bone_local_set(spine_bone_local self, spine_bone_local pose);
/**
 * The local x translation.
 */
SPINE_C_API float spine_bone_local_get_x(spine_bone_local self);
SPINE_C_API void spine_bone_local_set_x(spine_bone_local self, float x);
/**
 * The local y translation.
 */
SPINE_C_API float spine_bone_local_get_y(spine_bone_local self);
SPINE_C_API void spine_bone_local_set_y(spine_bone_local self, float y);
/**
 * Sets local x and y translation.
 */
SPINE_C_API void spine_bone_local_set_position(spine_bone_local self, float x, float y);
/**
 * The local rotation in degrees, counter clockwise.
 */
SPINE_C_API float spine_bone_local_get_rotation(spine_bone_local self);
SPINE_C_API void spine_bone_local_set_rotation(spine_bone_local self, float rotation);
/**
 * The local scaleX.
 */
SPINE_C_API float spine_bone_local_get_scale_x(spine_bone_local self);
SPINE_C_API void spine_bone_local_set_scale_x(spine_bone_local self, float scaleX);
/**
 * The local scaleY.
 */
SPINE_C_API float spine_bone_local_get_scale_y(spine_bone_local self);
SPINE_C_API void spine_bone_local_set_scale_y(spine_bone_local self, float scaleY);
/**
 * Sets local scaleX and scaleY.
 */
SPINE_C_API void spine_bone_local_set_scale_1(spine_bone_local self, float scaleX, float scaleY);
/**
 * Sets local scaleX and scaleY to the same value.
 */
SPINE_C_API void spine_bone_local_set_scale_2(spine_bone_local self, float scale);
/**
 * The local shearX.
 */
SPINE_C_API float spine_bone_local_get_shear_x(spine_bone_local self);
SPINE_C_API void spine_bone_local_set_shear_x(spine_bone_local self, float shearX);
/**
 * The local shearY.
 */
SPINE_C_API float spine_bone_local_get_shear_y(spine_bone_local self);
SPINE_C_API void spine_bone_local_set_shear_y(spine_bone_local self, float shearY);
/**
 * Determines how parent world transforms affect this bone.
 */
SPINE_C_API spine_inherit spine_bone_local_get_inherit(spine_bone_local self);
SPINE_C_API void spine_bone_local_set_inherit(spine_bone_local self, spine_inherit inherit);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_BONE_LOCAL_H */
