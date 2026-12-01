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

#ifndef SPINE_SPINE_SCISSOR_ATTACHMENT_H
#define SPINE_SPINE_SCISSOR_ATTACHMENT_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_scissor_attachment spine_scissor_attachment_create(const char *name);

SPINE_C_API void spine_scissor_attachment_dispose(spine_scissor_attachment self);

SPINE_C_API spine_rtti spine_scissor_attachment_get_rtti(spine_scissor_attachment self);
/**
 * Computes the world rectangle for the slot's pose. The slot's attachment must
 * be this attachment.
 *
 * @param rectangle Receives the corners x1, y1, x2, y2 at the offset. A negative skeleton scale gives x1 > x2 or y1 > y2.
 */
SPINE_C_API void spine_scissor_attachment_compute_world_rectangle(spine_scissor_attachment self, spine_skeleton skeleton, spine_slot slot,
																  /*@null*/ float *rectangle, int offset);
/**
 * Clipping is performed between the scissor's slot and the end slot. If NULL,
 * clipping is done until the end of the skeleton's rendering.
 */
SPINE_C_API /*@null*/ spine_slot_data spine_scissor_attachment_get_end_slot(spine_scissor_attachment self);
SPINE_C_API void spine_scissor_attachment_set_end_slot(spine_scissor_attachment self, /*@null*/ spine_slot_data endSlot);
/**
 * The bottom left corner's x position relative to the bone's world position, in
 * skeleton axes.
 */
SPINE_C_API float spine_scissor_attachment_get_x(spine_scissor_attachment self);
SPINE_C_API void spine_scissor_attachment_set_x(spine_scissor_attachment self, float x);
/**
 * The bottom left corner's y position relative to the bone's world position, in
 * skeleton axes.
 */
SPINE_C_API float spine_scissor_attachment_get_y(spine_scissor_attachment self);
SPINE_C_API void spine_scissor_attachment_set_y(spine_scissor_attachment self, float y);
/**
 * The setup pose width.
 */
SPINE_C_API float spine_scissor_attachment_get_width(spine_scissor_attachment self);
SPINE_C_API void spine_scissor_attachment_set_width(spine_scissor_attachment self, float width);
/**
 * The setup pose height.
 */
SPINE_C_API float spine_scissor_attachment_get_height(spine_scissor_attachment self);
SPINE_C_API void spine_scissor_attachment_set_height(spine_scissor_attachment self, float height);
/**
 * The setup width and height.
 */
SPINE_C_API spine_array_float spine_scissor_attachment_get_setup_block(spine_scissor_attachment self);
SPINE_C_API bool spine_scissor_attachment_has_setup_block(spine_scissor_attachment self);
/**
 * The color of the scissor attachment as it was in Spine, or a default color if
 * nonessential data was not exported.
 */
SPINE_C_API spine_color spine_scissor_attachment_get_color(spine_scissor_attachment self);
SPINE_C_API spine_attachment spine_scissor_attachment_copy(spine_scissor_attachment self);
/**
 * Ordered group memberships, outer to inner. Only used if hasGroups() is true,
 * else the attachment inherits the slot's groups.
 */
SPINE_C_API spine_array_group_data spine_scissor_attachment_get_groups(spine_scissor_attachment self);
/**
 * False means the attachment inherits its slot's groups. True with an empty
 * array means no group memberships.
 */
SPINE_C_API bool spine_scissor_attachment_has_groups(spine_scissor_attachment self);
SPINE_C_API void spine_scissor_attachment_set_groups(spine_scissor_attachment self, spine_array_group_data groups);
SPINE_C_API void spine_scissor_attachment_clear_groups(spine_scissor_attachment self);
SPINE_C_API const char *spine_scissor_attachment_get_name(spine_scissor_attachment self);
/**
 * Returns a unique ID for this attachment.
 */
SPINE_C_API int spine_scissor_attachment_get_id(spine_scissor_attachment self);
SPINE_C_API /*@null*/ spine_attachment spine_scissor_attachment_get_timeline_attachment(spine_scissor_attachment self);
SPINE_C_API void spine_scissor_attachment_set_timeline_attachment(spine_scissor_attachment self, /*@null*/ spine_attachment attachment);
SPINE_C_API spine_array_int spine_scissor_attachment_get_timeline_slots(spine_scissor_attachment self);
SPINE_C_API void spine_scissor_attachment_set_timeline_slots(spine_scissor_attachment self, spine_array_int timelineSlots);
/**
 * Returns true if the slotIndex or any getTimelineSlots() have an attachment
 * whose getTimelineAttachment() is this attachment.
 *
 * @param slots The Skeleton::getSlots().
 * @param slotIndex The timeline's primary slot index.
 */
SPINE_C_API bool spine_scissor_attachment_is_timeline_active(spine_scissor_attachment self, spine_array_slot slots, int slotIndex, bool appliedPose);
SPINE_C_API int spine_scissor_attachment_get_ref_count(spine_scissor_attachment self);
SPINE_C_API void spine_scissor_attachment_reference(spine_scissor_attachment self);
SPINE_C_API void spine_scissor_attachment_dereference(spine_scissor_attachment self);
SPINE_C_API spine_rtti spine_scissor_attachment_rtti(void);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_SCISSOR_ATTACHMENT_H */
