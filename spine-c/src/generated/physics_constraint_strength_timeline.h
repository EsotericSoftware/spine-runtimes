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

#ifndef SPINE_SPINE_PHYSICS_CONSTRAINT_STRENGTH_TIMELINE_H
#define SPINE_SPINE_PHYSICS_CONSTRAINT_STRENGTH_TIMELINE_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_physics_constraint_strength_timeline spine_physics_constraint_strength_timeline_create(size_t frameCount, size_t bezierCount,
																										 int constraintIndex);

SPINE_C_API void spine_physics_constraint_strength_timeline_dispose(spine_physics_constraint_strength_timeline self);

SPINE_C_API spine_rtti spine_physics_constraint_strength_timeline_get_rtti(spine_physics_constraint_strength_timeline self);
SPINE_C_API int spine_physics_constraint_strength_timeline_apply(spine_physics_constraint_strength_timeline self, spine_skeleton skeleton,
																 float lastTime, float time, /*@null*/ spine_array_event events, float alpha,
																 spine_mix_from from, bool add, bool mixOut, bool constrained, int lastFrame);
SPINE_C_API int spine_physics_constraint_strength_timeline_get_constraint_index(spine_physics_constraint_strength_timeline self);
/**
 * Sets the time and value for the specified frame.
 *
 * @param frame Between 0 and frameCount, inclusive.
 * @param time The frame time in seconds.
 */
SPINE_C_API void spine_physics_constraint_strength_timeline_set_frame(spine_physics_constraint_strength_timeline self, size_t frame, float time,
																	  float value);
/**
 * The getFrames() index for the specified time, or -1 before the first frame.
 *
 * @param lastFrame The frame index used when this timeline was last applied, or 0.
 */
SPINE_C_API int spine_physics_constraint_strength_timeline_frame(spine_physics_constraint_strength_timeline self, float time, int lastFrame);
/**
 * Returns the interpolated value for the specified time.
 */
SPINE_C_API float spine_physics_constraint_strength_timeline_get_curve_value_1(spine_physics_constraint_strength_timeline self, float time);
/**
 * Returns the interpolated value for the specified time.
 *
 * @param frame The frame before time.
 */
SPINE_C_API float spine_physics_constraint_strength_timeline_get_curve_value_2(spine_physics_constraint_strength_timeline self, float time,
																			   int frame);
/**
 * Returns the interpolated value for properties relative to the setup value.
 * The timeline value is added to the setup value, rather than replacing it.
 *
 * @param frame The frame before time or -1 before the first frame. See frame(float, int).
 * @param current The current value for the property.
 * @param setup The setup value for the property.
 */
SPINE_C_API float spine_physics_constraint_strength_timeline_get_relative_value(spine_physics_constraint_strength_timeline self, float time,
																				int frame, float alpha, spine_mix_from from, bool add, float current,
																				float setup);
/**
 * Returns the interpolated value for properties set as absolute values. The
 * timeline value replaces the setup value, rather than being relative to it.
 *
 * @param frame The frame before time or -1 before the first frame. See frame(float, int).
 * @param current The current value for the property.
 * @param setup The setup value for the property.
 */
SPINE_C_API float spine_physics_constraint_strength_timeline_get_absolute_value_1(spine_physics_constraint_strength_timeline self, float time,
																				  int frame, float alpha, spine_mix_from from, bool add,
																				  float current, float setup);
/**
 * Returns the interpolated value for properties set as absolute values, using
 * the specified timeline value rather than calling getCurveValue(float).
 *
 * @param frame The frame before time or -1 before the first frame. See frame(float, int).
 * @param current The current value for the property.
 * @param setup The setup value for the property.
 * @param value The timeline value to apply.
 */
SPINE_C_API float spine_physics_constraint_strength_timeline_get_absolute_value_2(spine_physics_constraint_strength_timeline self, float time,
																				  int frame, float alpha, spine_mix_from from, bool add,
																				  float current, float setup, float value);
/**
 * Returns the interpolated value for scale properties. The timeline and setup
 * values are multiplied and sign adjusted.
 *
 * @param frame The frame before time or -1 before the first frame. See frame(float, int).
 * @param current The current value for the property.
 * @param setup The setup value for the property.
 */
SPINE_C_API float spine_physics_constraint_strength_timeline_get_scale_value(spine_physics_constraint_strength_timeline self, float time, int frame,
																			 float alpha, spine_mix_from from, bool add, bool mixOut, float current,
																			 float setup);
/**
 * Sets the specified frame to linear interpolation.
 *
 * @param frame Between 0 and frameCount - 1, inclusive.
 */
SPINE_C_API void spine_physics_constraint_strength_timeline_set_linear(spine_physics_constraint_strength_timeline self, size_t frame);
/**
 * Sets the specified frame to stepped interpolation.
 *
 * @param frame Between 0 and frameCount - 1, inclusive.
 */
SPINE_C_API void spine_physics_constraint_strength_timeline_set_stepped(spine_physics_constraint_strength_timeline self, size_t frame);
/**
 * Returns the interpolation type for the specified frame.
 *
 * @param frame Between 0 and frameCount - 1, inclusive.
 *
 * @return LINEAR, STEPPED, or BEZIER + the index of the Bezier segments.
 */
SPINE_C_API int spine_physics_constraint_strength_timeline_get_curve_type(spine_physics_constraint_strength_timeline self, size_t frame);
/**
 * Shrinks the storage for Bezier curves, for use when bezierCount (specified in
 * the constructor) was larger than the actual number of Bezier curves.
 */
SPINE_C_API void spine_physics_constraint_strength_timeline_shrink(spine_physics_constraint_strength_timeline self, size_t bezierCount);
/**
 * Stores the segments for the specified Bezier curve. For timelines that modify
 * multiple values, there may be more than one curve per frame.
 *
 * @param bezier The ordinal of this Bezier curve for this timeline, between 0 and bezierCount - 1 (specified in the constructor), inclusive.
 * @param frame Between 0 and frameCount - 1, inclusive.
 * @param value The index of the value for the frame this curve is used for.
 * @param time1 The time for the first key.
 * @param value1 The value for the first key.
 * @param cx1 The time for the first Bezier handle.
 * @param cy1 The value for the first Bezier handle.
 * @param cx2 The time of the second Bezier handle.
 * @param cy2 The value for the second Bezier handle.
 * @param time2 The time for the second key.
 * @param value2 The value for the second key.
 */
SPINE_C_API void spine_physics_constraint_strength_timeline_set_bezier(spine_physics_constraint_strength_timeline self, size_t bezier, size_t frame,
																	   float value, float time1, float value1, float cx1, float cy1, float cx2,
																	   float cy2, float time2, float value2);
/**
 * Returns the Bezier interpolated value for the specified time.
 *
 * @param frameIndex The index into getFrames() for the values of the frame before time.
 * @param valueOffset The offset from frameIndex to the value this curve is used for.
 * @param i The index of the Bezier segments. See getCurveType(int).
 */
SPINE_C_API float spine_physics_constraint_strength_timeline_get_bezier_value(spine_physics_constraint_strength_timeline self, float time,
																			  size_t frameIndex, size_t valueOffset, size_t i);
SPINE_C_API spine_array_float spine_physics_constraint_strength_timeline_get_curves(spine_physics_constraint_strength_timeline self);
/**
 * True if this timeline supports being applied additively.
 */
SPINE_C_API bool spine_physics_constraint_strength_timeline_get_additive(spine_physics_constraint_strength_timeline self);
/**
 * True if this timeline sets values instantaneously and does not support
 * interpolation between frames.
 */
SPINE_C_API bool spine_physics_constraint_strength_timeline_get_instant(spine_physics_constraint_strength_timeline self);
/**
 * The number of values stored per frame.
 */
SPINE_C_API size_t spine_physics_constraint_strength_timeline_get_frame_entries(spine_physics_constraint_strength_timeline self);
/**
 * The number of frames in this timeline.
 */
SPINE_C_API size_t spine_physics_constraint_strength_timeline_get_frame_count(spine_physics_constraint_strength_timeline self);
/**
 * The time in seconds and any other values for each frame.
 */
SPINE_C_API spine_array_float spine_physics_constraint_strength_timeline_get_frames(spine_physics_constraint_strength_timeline self);
/**
 * The duration of the timeline in seconds, which is usually the highest time of
 * all frames in the timeline.
 */
SPINE_C_API float spine_physics_constraint_strength_timeline_get_duration(spine_physics_constraint_strength_timeline self);
/**
 * Uniquely encodes both the type of this timeline and the skeleton properties
 * that it affects.
 */
SPINE_C_API spine_array_property_id spine_physics_constraint_strength_timeline_get_property_ids(spine_physics_constraint_strength_timeline self);
/**
 * Linear search using a stride of 1.
 *
 * @param time Must be >= the first value in frames.
 * @param last A value previously returned by this method for these frames to resume the search, or 0.
 *
 * @return The index of the last value < = time.
 */
SPINE_C_API int spine_physics_constraint_strength_timeline_search_1(spine_array_float frames, float time, int last);
/**
 * Linear search using the specified stride.
 *
 * @param time Must be >= the first value in frames.
 * @param last A value previously returned by this method for these frames to resume the search, or 0.
 *
 * @return The index of the last value < = time.
 */
SPINE_C_API int spine_physics_constraint_strength_timeline_search_2(spine_array_float frames, float time, int step, int last);
SPINE_C_API spine_rtti spine_physics_constraint_strength_timeline_rtti(void);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_PHYSICS_CONSTRAINT_STRENGTH_TIMELINE_H */
