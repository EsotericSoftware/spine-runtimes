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

#ifndef SPINE_SPINE_STYLE_SEQUENCE_TIMELINE_H
#define SPINE_SPINE_STYLE_SEQUENCE_TIMELINE_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 *
 * @param blockIndex The block index of the sequence frame index.
 */
SPINE_C_API spine_style_sequence_timeline spine_style_sequence_timeline_create(size_t frameCount, int slotIndex, spine_shape_attachment attachment,
																			   int blockIndex);

SPINE_C_API void spine_style_sequence_timeline_dispose(spine_style_sequence_timeline self);

SPINE_C_API spine_rtti spine_style_sequence_timeline_get_rtti(spine_style_sequence_timeline self);
SPINE_C_API int spine_style_sequence_timeline_get_slot_index(spine_style_sequence_timeline self);
SPINE_C_API spine_shape_attachment spine_style_sequence_timeline_get_attachment(spine_style_sequence_timeline self);
SPINE_C_API int spine_style_sequence_timeline_get_block_index(spine_style_sequence_timeline self);
/**
 * Sets the time, mode, index, and frame time for the specified frame.
 *
 * @param frame Between 0 and frameCount, inclusive.
 * @param delay Seconds between frames.
 */
SPINE_C_API void spine_style_sequence_timeline_set_frame(spine_style_sequence_timeline self, int frame, float time, spine_sequence_mode mode,
														 int index, float delay);
SPINE_C_API int spine_style_sequence_timeline_apply(spine_style_sequence_timeline self, spine_skeleton skeleton, float lastTime, float time,
													/*@null*/ spine_array_event events, float alpha, spine_mix_from from, bool add, bool mixOut,
													bool constrained, int lastFrame);
/**
 * True if this timeline supports being applied additively.
 */
SPINE_C_API bool spine_style_sequence_timeline_get_additive(spine_style_sequence_timeline self);
/**
 * True if this timeline sets values instantaneously and does not support
 * interpolation between frames.
 */
SPINE_C_API bool spine_style_sequence_timeline_get_instant(spine_style_sequence_timeline self);
/**
 * The number of values stored per frame.
 */
SPINE_C_API size_t spine_style_sequence_timeline_get_frame_entries(spine_style_sequence_timeline self);
/**
 * The number of frames in this timeline.
 */
SPINE_C_API size_t spine_style_sequence_timeline_get_frame_count(spine_style_sequence_timeline self);
/**
 * The time in seconds and any other values for each frame.
 */
SPINE_C_API spine_array_float spine_style_sequence_timeline_get_frames(spine_style_sequence_timeline self);
/**
 * The duration of the timeline in seconds, which is usually the highest time of
 * all frames in the timeline.
 */
SPINE_C_API float spine_style_sequence_timeline_get_duration(spine_style_sequence_timeline self);
/**
 * Uniquely encodes both the type of this timeline and the skeleton properties
 * that it affects.
 */
SPINE_C_API spine_array_property_id spine_style_sequence_timeline_get_property_ids(spine_style_sequence_timeline self);
/**
 * Linear search using a stride of 1.
 *
 * @param time Must be >= the first value in frames.
 * @param last A value previously returned by this method for these frames to resume the search, or 0.
 *
 * @return The index of the last value < = time.
 */
SPINE_C_API int spine_style_sequence_timeline_search_1(spine_array_float frames, float time, int last);
/**
 * Linear search using the specified stride.
 *
 * @param time Must be >= the first value in frames.
 * @param last A value previously returned by this method for these frames to resume the search, or 0.
 *
 * @return The index of the last value < = time.
 */
SPINE_C_API int spine_style_sequence_timeline_search_2(spine_array_float frames, float time, int step, int last);
SPINE_C_API spine_rtti spine_style_sequence_timeline_rtti(void);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_STYLE_SEQUENCE_TIMELINE_H */
