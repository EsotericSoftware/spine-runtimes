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

#ifndef SPINE_SPINE_RANGE_CONSTRAINT_POSE_H
#define SPINE_SPINE_RANGE_CONSTRAINT_POSE_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_range_constraint_pose spine_range_constraint_pose_create(void);

SPINE_C_API void spine_range_constraint_pose_dispose(spine_range_constraint_pose self);

SPINE_C_API void spine_range_constraint_pose_set(spine_range_constraint_pose self, spine_range_constraint_pose pose);
/**
 * A percentage (unbounded) that controls the mix between the constrained and
 * unconstrained poses.
 */
SPINE_C_API float spine_range_constraint_pose_get_mix(spine_range_constraint_pose self);
SPINE_C_API void spine_range_constraint_pose_set_mix(spine_range_constraint_pose self, float mix);
/**
 * A percentage (0-1) of half of each property's range, the distance from the
 * minimum or maximum where the value begins to slow.
 */
SPINE_C_API float spine_range_constraint_pose_get_softness(spine_range_constraint_pose self);
SPINE_C_API void spine_range_constraint_pose_set_softness(spine_range_constraint_pose self, float softness);
/**
 * The minimum and maximum for each of the RangeConstraintData::getProperties().
 */
SPINE_C_API spine_array_float spine_range_constraint_pose_get_limits(spine_range_constraint_pose self);
SPINE_C_API void spine_range_constraint_pose_set_limits(spine_range_constraint_pose self, spine_array_float limits);
/**
 * The minimum value for the property at the specified index.
 */
SPINE_C_API float spine_range_constraint_pose_get_min(spine_range_constraint_pose self, int property);
SPINE_C_API void spine_range_constraint_pose_set_min(spine_range_constraint_pose self, int property, float min);
/**
 * The maximum value for the property at the specified index.
 */
SPINE_C_API float spine_range_constraint_pose_get_max(spine_range_constraint_pose self, int property);
SPINE_C_API void spine_range_constraint_pose_set_max(spine_range_constraint_pose self, int property, float max);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_RANGE_CONSTRAINT_POSE_H */
