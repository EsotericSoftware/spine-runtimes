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

#ifndef SPINE_SPINE_SKELETON_H
#define SPINE_SPINE_SKELETON_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_skeleton spine_skeleton_create(spine_skeleton_data skeletonData);
/**
 * Copies the skeleton's bones, groups, slots, draw order and constraints with
 * their current poses, and its skin, color, position, scale, time, wind and
 * gravity.
 */
SPINE_C_API spine_skeleton spine_skeleton_create2(spine_skeleton skeleton);

SPINE_C_API void spine_skeleton_dispose(spine_skeleton self);

/**
 * Caches information about bones and constraints. Must be called if the active
 * skin is modified or if bones, constraints, or weighted path attachments are
 * added or removed. Determines which bones and constraints are active. Must be
 * called if the skin is modified or if bones or constraints are added or
 * removed. Deferred until the next updateWorldTransform() when called while
 * constraints are applied.
 */
SPINE_C_API void spine_skeleton_update_active(spine_skeleton self);
/**
 * Updates the world transform for each bone and applies all constraints.
 *
 * See [World
 * transforms](http://esotericsoftware.com/spine-runtime-skeletons#World-transforms)
 * in the Spine Runtimes Guide.
 */
SPINE_C_API void spine_skeleton_update_world_transform(spine_skeleton self, spine_physics physics);
/**
 * Sets the bones, constraints, and slots to their setup pose values.
 */
SPINE_C_API void spine_skeleton_setup_pose(spine_skeleton self);
/**
 * Sets the bones and constraints to their setup pose values.
 */
SPINE_C_API void spine_skeleton_setup_pose_bones(spine_skeleton self);
SPINE_C_API void spine_skeleton_setup_pose_slots(spine_skeleton self);
/**
 * Sets the groups to their setup pose values.
 */
SPINE_C_API void spine_skeleton_setup_pose_groups(spine_skeleton self);
/**
 * The skeleton's groups.
 */
SPINE_C_API spine_array_group spine_skeleton_get_groups(spine_skeleton self);
/**
 * Finds a group by comparing each group's name. It is more efficient to cache
 * the results of this method than to call it multiple times.
 *
 * @return May be NULL.
 */
SPINE_C_API /*@null*/ spine_group spine_skeleton_find_group(spine_skeleton self, const char *groupName);
SPINE_C_API spine_skeleton_data spine_skeleton_get_data(spine_skeleton self);
SPINE_C_API spine_array_bone spine_skeleton_get_bones(spine_skeleton self);
SPINE_C_API /*@null*/ spine_bone spine_skeleton_get_root_bone(spine_skeleton self);
/**
 *
 * @return May be NULL.
 */
SPINE_C_API /*@null*/ spine_bone spine_skeleton_find_bone(spine_skeleton self, const char *boneName);
/**
 * The skeleton's slots in setup pose order. To change the order use
 * DrawOrder::getPose(). For rendering use DrawOrder::getAppliedPose().
 */
SPINE_C_API spine_array_slot spine_skeleton_get_slots(spine_skeleton self);
/**
 *
 * @return May be NULL.
 */
SPINE_C_API /*@null*/ spine_slot spine_skeleton_find_slot(spine_skeleton self, const char *slotName);
/**
 * The skeleton's draw order. Use DrawOrder::getAppliedPose() for rendering and
 * DrawOrder::getPose() for changing the draw order.
 */
SPINE_C_API spine_draw_order spine_skeleton_get_draw_order(spine_skeleton self);
SPINE_C_API /*@null*/ spine_skin spine_skeleton_get_skin(spine_skeleton self);
/**
 * Sets a skin by name (see setSkin).
 */
SPINE_C_API void spine_skeleton_set_skin_1(spine_skeleton self, const char *skinName);
/**
 * Sets the skin used to look up attachments before looking in
 * SkeletonData::getDefaultSkin(). If the skin is changed, updateCache() is
 * called.
 *
 * Attachments from the new skin are attached if the corresponding attachment
 * from the old skin was attached. If there was no old skin, each slot's setup
 * pose placeholder attachment is attached from the new skin.
 *
 * After changing the skin, the visible attachments can be reset to those
 * attached in the setup pose by calling setupPoseSlots(). Also,
 * AnimationState::apply(Skeleton & ) is often called before the next time the
 * skeleton is rendered so attachment keys in the current animation(s) can hide
 * or show attachments from the new skin.
 *
 * @param newSkin May be NULL.
 */
SPINE_C_API void spine_skeleton_set_skin_2(spine_skeleton self, /*@null*/ spine_skin newSkin);
/**
 * Finds an attachment by looking in getSkin() and
 * SkeletonData::getDefaultSkin() using the slot name and skin placeholder name.
 * First the skin is checked and if the attachment was not found, the default
 * skin is checked.
 *
 * @return May be NULL.
 */
SPINE_C_API /*@null*/ spine_attachment spine_skeleton_get_attachment_1(spine_skeleton self, const char *slotName, const char *placeholder);
/**
 * Finds an attachment by looking in getSkin() and
 * SkeletonData::getDefaultSkin() using the slot index and skin placeholder
 * name. First the skin is checked and if the attachment was not found, the
 * default skin is checked.
 *
 * @return May be NULL.
 */
SPINE_C_API /*@null*/ spine_attachment spine_skeleton_get_attachment_2(spine_skeleton self, int slotIndex, const char *placeholder);
/**
 * A convenience method to set an attachment by finding the slot with
 * findSlot(String), finding the attachment with getAttachment(int, String),
 * then setting the slot's SlotPose::getAttachment().
 *
 * @param placeholder May be empty.
 */
SPINE_C_API void spine_skeleton_set_attachment(spine_skeleton self, const char *slotName, const char *placeholder);
SPINE_C_API spine_array_constraint spine_skeleton_get_constraints(spine_skeleton self);
/**
 * The skeleton's physics constraints.
 */
SPINE_C_API spine_array_physics_constraint spine_skeleton_get_physics_constraints(spine_skeleton self);
/**
 * Returns the axis aligned bounding box (AABB) of the region and mesh
 * attachments for the applied pose.
 *
 * @param outX The horizontal distance between the skeleton origin and the left side of the AABB.
 * @param outY The vertical distance between the skeleton origin and the bottom side of the AABB.
 * @param outWidth The width of the AABB
 * @param outHeight The height of the AABB.
 *
 * @return False if nothing was bounded (see the overload below).
 */
SPINE_C_API bool spine_skeleton_get_bounds_1(spine_skeleton self, float *outX, float *outY, float *outWidth, float *outHeight);
/**
 * Returns the axis aligned bounding box (AABB) of the region, mesh, and shape
 * attachments for the applied pose, except those that are hidden
 * (Slot::isHidden()). When nothing is bounded, like the reference runtime the
 * result starts from the int limits: x and y are 2147483648 and width and
 * height -4294967296.
 *
 * @param outX The horizontal distance between the skeleton origin and the left side of the AABB.
 * @param outY The vertical distance between the skeleton origin and the bottom side of the AABB.
 * @param outWidth The width of the AABB
 * @param outHeight The height of the AABB.
 * @param outVertexBuffer Reference to hold an array of floats. This method will assign it with new floats as needed.
 * @param clipping Pointer to a SkeletonClipping instance or NULL. If a clipper is given, clipping attachments will be taken into account.
 *
 * @return False if nothing was bounded, in which case the outputs are the int limits described above. The reference runtime has no return value: compare the size to 0 there.
 */
SPINE_C_API bool spine_skeleton_get_bounds_2(spine_skeleton self, float *outX, float *outY, float *outWidth, float *outHeight,
											 spine_array_float outVertexBuffer, /*@null*/ spine_skeleton_clipping clipping);
SPINE_C_API spine_color spine_skeleton_get_color(spine_skeleton self);
SPINE_C_API void spine_skeleton_set_color_1(spine_skeleton self, spine_color color);
SPINE_C_API void spine_skeleton_set_color_2(spine_skeleton self, float r, float g, float b, float a);
SPINE_C_API float spine_skeleton_get_scale_x(spine_skeleton self);
SPINE_C_API void spine_skeleton_set_scale_x(spine_skeleton self, float inValue);
SPINE_C_API float spine_skeleton_get_scale_y(spine_skeleton self);
SPINE_C_API void spine_skeleton_set_scale_y(spine_skeleton self, float inValue);
SPINE_C_API void spine_skeleton_set_scale(spine_skeleton self, float scaleX, float scaleY);
SPINE_C_API float spine_skeleton_get_x(spine_skeleton self);
SPINE_C_API void spine_skeleton_set_x(spine_skeleton self, float inValue);
SPINE_C_API float spine_skeleton_get_y(spine_skeleton self);
SPINE_C_API void spine_skeleton_set_y(spine_skeleton self, float inValue);
SPINE_C_API void spine_skeleton_set_position(spine_skeleton self, float x, float y);
SPINE_C_API void spine_skeleton_get_position(spine_skeleton self, float *x, float *y);
/**
 * The x component of a vector that defines the direction
 * PhysicsConstraintPose::getWind() is applied.
 */
SPINE_C_API float spine_skeleton_get_wind_x(spine_skeleton self);
SPINE_C_API void spine_skeleton_set_wind_x(spine_skeleton self, float windX);
/**
 * The y component of a vector that defines the direction
 * PhysicsConstraintPose::getWind() is applied.
 */
SPINE_C_API float spine_skeleton_get_wind_y(spine_skeleton self);
SPINE_C_API void spine_skeleton_set_wind_y(spine_skeleton self, float windY);
/**
 * The x component of a vector that defines the direction
 * PhysicsConstraintPose::getGravity() is applied.
 */
SPINE_C_API float spine_skeleton_get_gravity_x(spine_skeleton self);
SPINE_C_API void spine_skeleton_set_gravity_x(spine_skeleton self, float gravityX);
/**
 * The y component of a vector that defines the direction
 * PhysicsConstraintPose::getGravity() is applied.
 */
SPINE_C_API float spine_skeleton_get_gravity_y(spine_skeleton self);
SPINE_C_API void spine_skeleton_set_gravity_y(spine_skeleton self, float gravityY);
/**
 * Rotates the physics constraint so next {
 */
SPINE_C_API void spine_skeleton_physics_translate(spine_skeleton self, float x, float y);
/**
 * Calls {
 */
SPINE_C_API void spine_skeleton_physics_rotate(spine_skeleton self, float x, float y, float degrees);
/**
 * Returns the skeleton's time, used for time-based manipulations, such as
 * PhysicsConstraint.
 *
 * See update().
 */
SPINE_C_API float spine_skeleton_get_time(spine_skeleton self);
SPINE_C_API void spine_skeleton_set_time(spine_skeleton self, float time);
SPINE_C_API void spine_skeleton_update(spine_skeleton self, float delta);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_SKELETON_H */
