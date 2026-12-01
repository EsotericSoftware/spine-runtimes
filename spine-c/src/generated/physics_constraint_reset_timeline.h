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

#ifndef SPINE_SPINE_PHYSICS_CONSTRAINT_RESET_TIMELINE_H
#define SPINE_SPINE_PHYSICS_CONSTRAINT_RESET_TIMELINE_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 *
 * @param constraintIndex -1 for all physics constraints in the skeleton.
 */
SPINE_C_API spine_physics_constraint_reset_timeline spine_physics_constraint_reset_timeline_create(size_t frameCount, int constraintIndex);

SPINE_C_API void spine_physics_constraint_reset_timeline_dispose(spine_physics_constraint_reset_timeline self);

SPINE_C_API spine_rtti spine_physics_constraint_reset_timeline_get_rtti(spine_physics_constraint_reset_timeline self);
/**
 * Resets the physics constraint when frames > lastTime and < = time.
 */
SPINE_C_API int spine_physics_constraint_reset_timeline_apply(spine_physics_constraint_reset_timeline self, spine_skeleton skeleton, float lastTime,
															  float time, /*@null*/ spine_array_event events, float alpha, spine_mix_from from,
															  bool add, bool mixOut, bool constrained, int lastFrame);
SPINE_C_API int spine_physics_constraint_reset_timeline_get_frame_count(spine_physics_constraint_reset_timeline self);
/**
 * The Skeleton::getConstraints() index of the physics constraint that will be
 * reset when this timeline is applied, or -1 if all physics constraints in the
 * skeleton will be reset.
 */
SPINE_C_API int spine_physics_constraint_reset_timeline_get_constraint_index(spine_physics_constraint_reset_timeline self);
/**
 * Sets the time for the specified frame.
 *
 * @param frame Between 0 and frameCount, inclusive.
 */
SPINE_C_API void spine_physics_constraint_reset_timeline_set_frame(spine_physics_constraint_reset_timeline self, int frame, float time);
/**
 * True if this timeline supports being applied additively.
 */
SPINE_C_API bool spine_physics_constraint_reset_timeline_get_additive(spine_physics_constraint_reset_timeline self);
/**
 * True if this timeline sets values instantaneously and does not support
 * interpolation between frames.
 */
SPINE_C_API bool spine_physics_constraint_reset_timeline_get_instant(spine_physics_constraint_reset_timeline self);
/**
 * The number of values stored per frame.
 */
SPINE_C_API size_t spine_physics_constraint_reset_timeline_get_frame_entries(spine_physics_constraint_reset_timeline self);
/**
 * The time in seconds and any other values for each frame.
 */
SPINE_C_API spine_array_float spine_physics_constraint_reset_timeline_get_frames(spine_physics_constraint_reset_timeline self);
/**
 * The duration of the timeline in seconds, which is usually the highest time of
 * all frames in the timeline.
 */
SPINE_C_API float spine_physics_constraint_reset_timeline_get_duration(spine_physics_constraint_reset_timeline self);
/**
 * Uniquely encodes both the type of this timeline and the skeleton properties
 * that it affects.
 */
SPINE_C_API spine_array_property_id spine_physics_constraint_reset_timeline_get_property_ids(spine_physics_constraint_reset_timeline self);
/**
 * Linear search using a stride of 1.
 *
 * @param time Must be >= the first value in frames.
 * @param last A value previously returned by this method for these frames to resume the search, or 0.
 *
 * @return The index of the last value < = time.
 */
SPINE_C_API int spine_physics_constraint_reset_timeline_search_1(spine_array_float frames, float time, int last);
/**
 * Linear search using the specified stride.
 *
 * @param time Must be >= the first value in frames.
 * @param last A value previously returned by this method for these frames to resume the search, or 0.
 *
 * @return The index of the last value < = time.
 */
SPINE_C_API int spine_physics_constraint_reset_timeline_search_2(spine_array_float frames, float time, int step, int last);
SPINE_C_API spine_rtti spine_physics_constraint_reset_timeline_rtti(void);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_PHYSICS_CONSTRAINT_RESET_TIMELINE_H */
