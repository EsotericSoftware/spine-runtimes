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

#ifndef SPINE_SPINE_SLIDER_H
#define SPINE_SPINE_SLIDER_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_slider spine_slider_create(spine_slider_data data, spine_skeleton skeleton);

SPINE_C_API void spine_slider_dispose(spine_slider self);

SPINE_C_API spine_rtti spine_slider_get_rtti(spine_slider self);
SPINE_C_API spine_slider spine_slider_copy(spine_slider self, spine_skeleton skeleton);
SPINE_C_API void spine_slider_apply(spine_slider self, spine_skeleton skeleton, spine_physics physics);
SPINE_C_API bool spine_slider_is_source_active(spine_slider self);
/**
 * When set, the bone's transform property is used to set the slider's
 * SliderPose::getTime().
 */
SPINE_C_API /*@null*/ spine_bone spine_slider_get_bone(spine_slider self);
SPINE_C_API void spine_slider_set_bone(spine_slider self, /*@null*/ spine_bone bone);
/**
 * The slot of the SliderData::getVertexSource() vertex source, else NULL.
 * Ignored when the data has no vertex source (the reference runtime throws when
 * applying), then the bone is used.
 */
SPINE_C_API /*@null*/ spine_slot spine_slider_get_slot(spine_slider self);
SPINE_C_API void spine_slider_set_slot(spine_slider self, /*@null*/ spine_slot slot);
/**
 * When set, the bone is read relative to this bone.
 */
SPINE_C_API /*@null*/ spine_bone spine_slider_get_relative(spine_slider self);
SPINE_C_API void spine_slider_set_relative(spine_slider self, /*@null*/ spine_bone relative);
SPINE_C_API spine_slider_data spine_slider_get_data(spine_slider self);
SPINE_C_API bool spine_slider_is_active(spine_slider self);
SPINE_C_API void spine_slider_setup_pose(spine_slider self);
/**
 * The unconstrained pose for this object, set by animations and application
 * code.
 */
SPINE_C_API spine_slider_pose spine_slider_get_pose(spine_slider self);
/**
 * The pose to use for rendering. If no constraints modified this pose during
 * the last Skeleton::updateWorldTransform(Physics), this is the same as
 * getPose(). Otherwise it is a copy of getPose() modified by constraints. Which
 * pose is applied can change each time the world transform is updated, so the
 * applied pose should not be kept across updates.
 */
SPINE_C_API spine_slider_pose spine_slider_get_applied_pose(spine_slider self);
/**
 * Returns the constrained pose for a constraint to modify. The first time this
 * is called after Skeleton::updateWorldTransform(Physics), the unconstrained
 * pose is copied to the constrained pose, which becomes the applied pose.
 */
SPINE_C_API spine_slider_pose spine_slider_constrain(spine_slider self, spine_skeleton skeleton);
/**
 * Copies the unconstrained pose to the constrained pose.
 */
SPINE_C_API void spine_slider_reset_constrained(spine_slider self, spine_skeleton skeleton);
/**
 * Sets the applied pose to the unconstrained pose.
 */
SPINE_C_API void spine_slider_unconstrained(spine_slider self);
SPINE_C_API spine_rtti spine_slider_rtti(void);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_SLIDER_H */
