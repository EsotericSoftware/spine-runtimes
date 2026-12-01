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

#ifndef SPINE_SPINE_DEFORM_TIMELINE_H
#define SPINE_SPINE_DEFORM_TIMELINE_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_deform_timeline spine_deform_timeline_create(size_t frameCount, size_t bezierCount, int slotIndex,
															   spine_vertex_attachment attachment);

SPINE_C_API void spine_deform_timeline_dispose(spine_deform_timeline self);

SPINE_C_API spine_rtti spine_deform_timeline_get_rtti(spine_deform_timeline self);
SPINE_C_API int spine_deform_timeline_apply(spine_deform_timeline self, spine_skeleton skeleton, float lastTime, float time,
											/*@null*/ spine_array_event events, float alpha, spine_mix_from from, bool add, bool mixOut,
											bool constrained, int lastFrame);
/**
 * Sets the time and vertices for the specified frame.
 *
 * @param frame Between 0 and frameCount, inclusive.
 * @param time The frame time in seconds.
 * @param vertices Absolute vertex positions and deform offsets, VertexAttachment::getDeformLength() values.
 */
SPINE_C_API void spine_deform_timeline_set_frame(spine_deform_timeline self, int frame, float time, spine_array_float vertices);
/**
 * The attachment that will be deformed.
 *
 * See VertexAttachment::getTimelineAttachment().
 */
SPINE_C_API spine_vertex_attachment spine_deform_timeline_get_attachment(spine_deform_timeline self);
SPINE_C_API int spine_deform_timeline_get_slot_index(spine_deform_timeline self);
/**
 *
 * @param value1 Ignored, 0 is used.
 * @param value2 Ignored, 1 is used.
 */
SPINE_C_API void spine_deform_timeline_set_bezier(spine_deform_timeline self, size_t bezier, size_t frame, float value, float time1, float value1,
												  float cx1, float cy1, float cx2, float cy2, float time2, float value2);
/**
 * Returns the interpolated percentage for the specified time.
 *
 * @param frame The frame before time.
 */
SPINE_C_API float spine_deform_timeline_get_curve_percent(spine_deform_timeline self, float time, int frame);
/**
 * Sets the specified frame to linear interpolation.
 *
 * @param frame Between 0 and frameCount - 1, inclusive.
 */
SPINE_C_API void spine_deform_timeline_set_linear(spine_deform_timeline self, size_t frame);
/**
 * Sets the specified frame to stepped interpolation.
 *
 * @param frame Between 0 and frameCount - 1, inclusive.
 */
SPINE_C_API void spine_deform_timeline_set_stepped(spine_deform_timeline self, size_t frame);
/**
 * Returns the interpolation type for the specified frame.
 *
 * @param frame Between 0 and frameCount - 1, inclusive.
 *
 * @return LINEAR, STEPPED, or BEZIER + the index of the Bezier segments.
 */
SPINE_C_API int spine_deform_timeline_get_curve_type(spine_deform_timeline self, size_t frame);
/**
 * Shrinks the storage for Bezier curves, for use when bezierCount (specified in
 * the constructor) was larger than the actual number of Bezier curves.
 */
SPINE_C_API void spine_deform_timeline_shrink(spine_deform_timeline self, size_t bezierCount);
/**
 * Returns the Bezier interpolated value for the specified time.
 *
 * @param frameIndex The index into getFrames() for the values of the frame before time.
 * @param valueOffset The offset from frameIndex to the value this curve is used for.
 * @param i The index of the Bezier segments. See getCurveType(int).
 */
SPINE_C_API float spine_deform_timeline_get_bezier_value(spine_deform_timeline self, float time, size_t frameIndex, size_t valueOffset, size_t i);
SPINE_C_API spine_array_float spine_deform_timeline_get_curves(spine_deform_timeline self);
/**
 * True if this timeline supports being applied additively.
 */
SPINE_C_API bool spine_deform_timeline_get_additive(spine_deform_timeline self);
/**
 * True if this timeline sets values instantaneously and does not support
 * interpolation between frames.
 */
SPINE_C_API bool spine_deform_timeline_get_instant(spine_deform_timeline self);
/**
 * The number of values stored per frame.
 */
SPINE_C_API size_t spine_deform_timeline_get_frame_entries(spine_deform_timeline self);
/**
 * The number of frames in this timeline.
 */
SPINE_C_API size_t spine_deform_timeline_get_frame_count(spine_deform_timeline self);
/**
 * The time in seconds and any other values for each frame.
 */
SPINE_C_API spine_array_float spine_deform_timeline_get_frames(spine_deform_timeline self);
/**
 * The duration of the timeline in seconds, which is usually the highest time of
 * all frames in the timeline.
 */
SPINE_C_API float spine_deform_timeline_get_duration(spine_deform_timeline self);
/**
 * Uniquely encodes both the type of this timeline and the skeleton properties
 * that it affects.
 */
SPINE_C_API spine_array_property_id spine_deform_timeline_get_property_ids(spine_deform_timeline self);
/**
 * Linear search using a stride of 1.
 *
 * @param time Must be >= the first value in frames.
 * @param last A value previously returned by this method for these frames to resume the search, or 0.
 *
 * @return The index of the last value < = time.
 */
SPINE_C_API int spine_deform_timeline_search_1(spine_array_float frames, float time, int last);
/**
 * Linear search using the specified stride.
 *
 * @param time Must be >= the first value in frames.
 * @param last A value previously returned by this method for these frames to resume the search, or 0.
 *
 * @return The index of the last value < = time.
 */
SPINE_C_API int spine_deform_timeline_search_2(spine_array_float frames, float time, int step, int last);
SPINE_C_API spine_rtti spine_deform_timeline_rtti(void);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_DEFORM_TIMELINE_H */
