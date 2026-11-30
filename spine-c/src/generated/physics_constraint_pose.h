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

#ifndef SPINE_SPINE_PHYSICS_CONSTRAINT_POSE_H
#define SPINE_SPINE_PHYSICS_CONSTRAINT_POSE_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_physics_constraint_pose spine_physics_constraint_pose_create(void);

SPINE_C_API void spine_physics_constraint_pose_dispose(spine_physics_constraint_pose self);

SPINE_C_API void spine_physics_constraint_pose_set(spine_physics_constraint_pose self, spine_physics_constraint_pose pose);
/**
 * Controls how much bone movement is converted into physics movement.
 */
SPINE_C_API float spine_physics_constraint_pose_get_inertia(spine_physics_constraint_pose self);
SPINE_C_API void spine_physics_constraint_pose_set_inertia(spine_physics_constraint_pose self, float inertia);
/**
 * The amount of force used to return properties to the unconstrained value.
 */
SPINE_C_API float spine_physics_constraint_pose_get_strength(spine_physics_constraint_pose self);
SPINE_C_API void spine_physics_constraint_pose_set_strength(spine_physics_constraint_pose self, float strength);
/**
 * Reduces the speed of physics movements, with more of a reduction at higher
 * speeds.
 */
SPINE_C_API float spine_physics_constraint_pose_get_damping(spine_physics_constraint_pose self);
SPINE_C_API void spine_physics_constraint_pose_set_damping(spine_physics_constraint_pose self, float damping);
/**
 * Determines susceptibility to acceleration.
 */
SPINE_C_API float spine_physics_constraint_pose_get_mass_inverse(spine_physics_constraint_pose self);
SPINE_C_API void spine_physics_constraint_pose_set_mass_inverse(spine_physics_constraint_pose self, float massInverse);
/**
 * Applies a constant force along the Skeleton::getWindX(), Skeleton::getWindY()
 * vector.
 */
SPINE_C_API float spine_physics_constraint_pose_get_wind(spine_physics_constraint_pose self);
SPINE_C_API void spine_physics_constraint_pose_set_wind(spine_physics_constraint_pose self, float wind);
/**
 * Applies a constant force along the Skeleton::getGravityX(),
 * Skeleton::getGravityY() vector.
 */
SPINE_C_API float spine_physics_constraint_pose_get_gravity(spine_physics_constraint_pose self);
SPINE_C_API void spine_physics_constraint_pose_set_gravity(spine_physics_constraint_pose self, float gravity);
/**
 * A percentage (0+) that controls the mix between the constrained and
 * unconstrained poses.
 */
SPINE_C_API float spine_physics_constraint_pose_get_mix(spine_physics_constraint_pose self);
SPINE_C_API void spine_physics_constraint_pose_set_mix(spine_physics_constraint_pose self, float mix);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_PHYSICS_CONSTRAINT_POSE_H */
