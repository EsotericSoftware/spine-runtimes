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

#ifndef SPINE_SPINE_ATTACHMENT_H
#define SPINE_SPINE_ATTACHMENT_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API void spine_attachment_dispose(spine_attachment self);

SPINE_C_API spine_rtti spine_attachment_get_rtti(spine_attachment self);
/**
 * Ordered group memberships, outer to inner. Only used if hasGroups() is true,
 * else the attachment inherits the slot's groups.
 */
SPINE_C_API spine_array_group_data spine_attachment_get_groups(spine_attachment self);
/**
 * False means the attachment inherits its slot's groups. True with an empty
 * array means no group memberships.
 */
SPINE_C_API bool spine_attachment_has_groups(spine_attachment self);
SPINE_C_API void spine_attachment_set_groups(spine_attachment self, spine_array_group_data groups);
SPINE_C_API void spine_attachment_clear_groups(spine_attachment self);
SPINE_C_API const char *spine_attachment_get_name(spine_attachment self);
/**
 * Returns a unique ID for this attachment.
 */
SPINE_C_API int spine_attachment_get_id(spine_attachment self);
SPINE_C_API spine_attachment spine_attachment_copy(spine_attachment self);
SPINE_C_API /*@null*/ spine_attachment spine_attachment_get_timeline_attachment(spine_attachment self);
SPINE_C_API void spine_attachment_set_timeline_attachment(spine_attachment self, /*@null*/ spine_attachment attachment);
SPINE_C_API spine_array_int spine_attachment_get_timeline_slots(spine_attachment self);
SPINE_C_API void spine_attachment_set_timeline_slots(spine_attachment self, spine_array_int timelineSlots);
/**
 * Returns true if the slotIndex or any getTimelineSlots() have an attachment
 * whose getTimelineAttachment() is this attachment.
 *
 * @param slots The Skeleton::getSlots().
 * @param slotIndex The timeline's primary slot index.
 */
SPINE_C_API bool spine_attachment_is_timeline_active(spine_attachment self, spine_array_slot slots, int slotIndex, bool appliedPose);
/**
 * The setup values of the attachment's keyable properties, or an empty array if
 * the attachment has none.
 */
SPINE_C_API spine_array_float spine_attachment_get_setup_block(spine_attachment self);
/**
 * False if the attachment has no keyable properties, in which case
 * getSetupBlock() is empty.
 */
SPINE_C_API bool spine_attachment_has_setup_block(spine_attachment self);
SPINE_C_API int spine_attachment_get_ref_count(spine_attachment self);
SPINE_C_API void spine_attachment_reference(spine_attachment self);
SPINE_C_API void spine_attachment_dereference(spine_attachment self);
SPINE_C_API spine_rtti spine_attachment_rtti(void);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_ATTACHMENT_H */
