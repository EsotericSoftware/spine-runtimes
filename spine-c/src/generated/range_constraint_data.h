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

#ifndef SPINE_SPINE_RANGE_CONSTRAINT_DATA_H
#define SPINE_SPINE_RANGE_CONSTRAINT_DATA_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_range_constraint_data spine_range_constraint_data_create(const char *name);

SPINE_C_API void spine_range_constraint_data_dispose(spine_range_constraint_data self);

SPINE_C_API spine_rtti spine_range_constraint_data_get_rtti(spine_range_constraint_data self);
SPINE_C_API spine_constraint spine_range_constraint_data_create_method(spine_range_constraint_data self, spine_skeleton skeleton);
/**
 * The bones that will be limited by this range constraint.
 */
SPINE_C_API spine_array_bone_data spine_range_constraint_data_get_bones(spine_range_constraint_data self);
/**
 * When set, the constrained bones are limited relative to this bone, see
 * getLocal(). Otherwise distance and direction are relative to each constrained
 * bone's parent or the skeleton origin.
 */
SPINE_C_API /*@null*/ spine_bone_data spine_range_constraint_data_get_relative(spine_range_constraint_data self);
SPINE_C_API void spine_range_constraint_data_set_relative(spine_range_constraint_data self, /*@null*/ spine_bone_data relative);
/**
 * Limits the constrained bones' local transforms instead of their world
 * transforms.
 */
SPINE_C_API bool spine_range_constraint_data_get_local(spine_range_constraint_data self);
SPINE_C_API void spine_range_constraint_data_set_local(spine_range_constraint_data self, bool local);
/**
 * The limited properties. Each has a minimum and maximum in the
 * RangeConstraintPose::getLimits().
 */
SPINE_C_API spine_array_range_property spine_range_constraint_data_get_properties(spine_range_constraint_data self);
/**
 * Resolve ambiguity by forwarding to PosedData's implementation
 */
SPINE_C_API const char *spine_range_constraint_data_get_name(spine_range_constraint_data self);
SPINE_C_API bool spine_range_constraint_data_get_skin_required(spine_range_constraint_data self);
/**
 * The setup pose that most animations are relative to.
 */
SPINE_C_API spine_range_constraint_pose spine_range_constraint_data_get_setup_pose(spine_range_constraint_data self);
SPINE_C_API void spine_range_constraint_data_set_skin_required(spine_range_constraint_data self, bool skinRequired);
SPINE_C_API spine_rtti spine_range_constraint_data_rtti(void);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_RANGE_CONSTRAINT_DATA_H */
