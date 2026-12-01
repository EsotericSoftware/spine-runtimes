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

#ifndef SPINE_SPINE_BONE_H
#define SPINE_SPINE_BONE_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 *
 * @param parent May be NULL.
 */
SPINE_C_API spine_bone spine_bone_create(spine_bone_data data, /*@null*/ spine_bone parent);
/**
 * Copy constructor. Does not copy the child bones.
 */
SPINE_C_API spine_bone spine_bone_create2(spine_bone bone, /*@null*/ spine_bone parent);

SPINE_C_API void spine_bone_dispose(spine_bone self);

SPINE_C_API spine_rtti spine_bone_get_rtti(spine_bone self);
/**
 * The parent bone, or null if this is the root bone.
 */
SPINE_C_API /*@null*/ spine_bone spine_bone_get_parent(spine_bone self);
/**
 * The immediate children of this bone.
 */
SPINE_C_API spine_array_bone spine_bone_get_children(spine_bone self);
SPINE_C_API bool spine_bone_is_y_down(void);
SPINE_C_API void spine_bone_set_y_down(bool value);
SPINE_C_API void spine_bone_reset_constrained(spine_bone self, spine_skeleton skeleton);
/**
 * Returns the constrained pose after calling BonePose::modifyLocal(Skeleton &
 * ).
 */
SPINE_C_API spine_bone_pose spine_bone_modify_local(spine_bone self, spine_skeleton skeleton);
/**
 * The setup pose data. May be shared with multiple instances.
 */
SPINE_C_API spine_bone_data spine_bone_get_data(spine_bone self);
/**
 * The unconstrained pose for this object, set by animations and application
 * code.
 */
SPINE_C_API spine_bone_pose spine_bone_get_pose(spine_bone self);
/**
 * The pose to use for rendering. If no constraints modified this pose during
 * the last Skeleton::updateWorldTransform(Physics), this is the same as
 * getPose(). Otherwise it is a copy of getPose() modified by constraints. Which
 * pose is applied can change each time the world transform is updated, so the
 * applied pose should not be kept across updates.
 */
SPINE_C_API spine_bone_pose spine_bone_get_applied_pose(spine_bone self);
/**
 * Returns the constrained pose for a constraint to modify. The first time this
 * is called after Skeleton::updateWorldTransform(Physics), the unconstrained
 * pose is copied to the constrained pose, which becomes the applied pose.
 */
SPINE_C_API spine_bone_pose spine_bone_constrain(spine_bone self, spine_skeleton skeleton);
/**
 * Sets the applied pose to the unconstrained pose.
 */
SPINE_C_API void spine_bone_unconstrained(spine_bone self);
/**
 * Sets the unconstrained pose to the setup pose.
 */
SPINE_C_API void spine_bone_setup_pose(spine_bone self);
/**
 * Returns false when this won't be updated by
 * Skeleton::updateWorldTransform(Physics) because a skin is required and the
 * active skin does not contain this item. See Skin::getBones(),
 * Skin::getConstraints(), PosedData::getSkinRequired(), and
 * Skeleton::updateActive().
 */
SPINE_C_API bool spine_bone_is_active(spine_bone self);
SPINE_C_API spine_rtti spine_bone_rtti(void);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_BONE_H */
