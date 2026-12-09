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

#ifndef SPINE_SPINE_SLOT_H
#define SPINE_SPINE_SLOT_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_slot spine_slot_create(spine_slot_data data, spine_skeleton skeleton);
/**
 * Copy constructor.
 */
SPINE_C_API spine_slot spine_slot_create2(spine_slot slot, spine_bone bone, spine_skeleton skeleton);

SPINE_C_API void spine_slot_dispose(spine_slot self);

/**
 * The bone this slot belongs to.
 */
SPINE_C_API spine_bone spine_slot_get_bone(spine_slot self);
/**
 * True if the slot's attachment isn't drawn because the applied blend mode of
 * the slot, or of a group the attachment is in, is BlendMode_Hidden. The groups
 * are the attachment's own (Attachment::hasGroups()), else the slot's
 * (SlotData::getGroups()).
 */
SPINE_C_API bool spine_slot_is_hidden(spine_slot self);
SPINE_C_API void spine_slot_setup_pose(spine_slot self);
SPINE_C_API void spine_slot_reset_constrained(spine_slot self, spine_skeleton skeleton);
/**
 * The setup pose data. May be shared with multiple instances.
 */
SPINE_C_API spine_slot_data spine_slot_get_data(spine_slot self);
/**
 * The unconstrained pose for this object, set by animations and application
 * code.
 */
SPINE_C_API spine_slot_pose spine_slot_get_pose(spine_slot self);
/**
 * The pose to use for rendering. If no constraints modified this pose during
 * the last Skeleton::updateWorldTransform(Physics), this is the same as
 * getPose(). Otherwise it is a copy of getPose() modified by constraints. Which
 * pose is applied can change each time the world transform is updated, so the
 * applied pose should not be kept across updates.
 */
SPINE_C_API spine_slot_pose spine_slot_get_applied_pose(spine_slot self);
/**
 * Returns the constrained pose for a constraint to modify. The first time this
 * is called after Skeleton::updateWorldTransform(Physics), the unconstrained
 * pose is copied to the constrained pose, which becomes the applied pose.
 */
SPINE_C_API spine_slot_pose spine_slot_constrain(spine_slot self, spine_skeleton skeleton);
/**
 * Sets the applied pose to the unconstrained pose.
 */
SPINE_C_API void spine_slot_unconstrained(spine_slot self);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_SLOT_H */
