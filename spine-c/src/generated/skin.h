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

#ifndef SPINE_SPINE_SKIN_H
#define SPINE_SPINE_SKIN_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_skin spine_skin_create(const char *name);

SPINE_C_API void spine_skin_dispose(spine_skin self);

/**
 * Adds an attachment to the skin for the specified slot index and placeholder
 * name. If the placeholder name already exists for the slot, the previous value
 * is replaced.
 */
SPINE_C_API void spine_skin_set_attachment(spine_skin self, size_t slotIndex, const char *placeholder, /*@null*/ spine_attachment attachment);
/**
 * Returns the attachment for the specified slot index and placeholder name, or
 * NULL.
 */
SPINE_C_API /*@null*/ spine_attachment spine_skin_get_attachment(spine_skin self, size_t slotIndex, const char *placeholder);
/**
 * Removes the attachment from the skin.
 */
SPINE_C_API void spine_skin_remove_attachment(spine_skin self, size_t slotIndex, const char *placeholder);
/**
 * Finds the attachments for a given slot. The results are added to the passed
 * array of Attachments.
 *
 * @param slotIndex The target slotIndex. To find the slot index, use SkeletonData::findSlot and SlotData::getIndex.
 * @param attachments Found Attachments will be added to this array.
 */
SPINE_C_API void spine_skin_find_attachments_for_slot(spine_skin self, size_t slotIndex, spine_array_attachment attachments);
SPINE_C_API const char *spine_skin_get_name(spine_skin self);
/**
 * Adds all attachments, bones, and constraints from the specified skin to this
 * skin.
 */
SPINE_C_API void spine_skin_add_skin(spine_skin self, spine_skin other);
/**
 * Adds all attachments, bones, and constraints from the specified skin to this
 * skin. Attachments are deep copied.
 */
SPINE_C_API void spine_skin_copy_skin(spine_skin self, spine_skin other);
SPINE_C_API spine_array_bone_data spine_skin_get_bones(spine_skin self);
SPINE_C_API spine_array_constraint_data spine_skin_get_constraints(spine_skin self);
SPINE_C_API spine_color spine_skin_get_color(spine_skin self);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_SKIN_H */
