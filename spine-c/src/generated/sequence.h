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

#ifndef SPINE_SPINE_SEQUENCE_H
#define SPINE_SPINE_SEQUENCE_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 *
 * @param count The number of texture regions this sequence will display.
 * @param pathSuffix If true, getPath(String, int) has a numeric suffix. If false, all regions will use the same path, so count should be 1.
 */
SPINE_C_API spine_sequence spine_sequence_create(int count, bool pathSuffix);
/**
 * Copy constructor.
 */
SPINE_C_API spine_sequence spine_sequence_create2(spine_sequence other);

SPINE_C_API void spine_sequence_dispose(spine_sequence self);

/**
 * Computes UVs and offsets for the specified attachment. Must be called if the
 * regions or attachment properties are changed.
 */
SPINE_C_API void spine_sequence_update_1(spine_sequence self, spine_region_attachment attachment);
SPINE_C_API void spine_sequence_update_2(spine_sequence self, spine_mesh_attachment attachment);
/**
 * The list of texture regions this sequence will display.
 */
SPINE_C_API spine_array_texture_region spine_sequence_get_regions(spine_sequence self);
/**
 * Returns the getRegions() index for SlotPose::getSequenceIndex().
 */
SPINE_C_API int spine_sequence_resolve_index(spine_sequence self, spine_slot_pose pose);
/**
 * Returns the regions index to display for the specified time and mode.
 *
 * @param index The index at beforeTime.
 * @param beforeTime The time of the frame that set the index.
 * @param delay The time between regions.
 */
SPINE_C_API int spine_sequence_index_at(spine_sequence self, float time, spine_sequence_mode mode, int index, float beforeTime, float delay);
/**
 * Returns the texture region from getRegions() for the specified index.
 */
SPINE_C_API /*@null*/ spine_texture_region spine_sequence_get_region(spine_sequence self, int index);
/**
 * Returns the UVs for the specified index. getRegions() must be populated and
 * update() called before calling this method.
 */
SPINE_C_API spine_array_float spine_sequence_get_u_vs(spine_sequence self, int index);
/**
 * Returns vertex offsets from the center of a RegionAttachment. Invalid to call
 * for a MeshAttachment.
 */
SPINE_C_API spine_array_float spine_sequence_get_offsets(spine_sequence self, int index);
/**
 * The starting number for the numeric getPath(String, int) suffix.
 */
SPINE_C_API int spine_sequence_get_start(spine_sequence self);
SPINE_C_API void spine_sequence_set_start(spine_sequence self, int start);
/**
 * The minimum number of digits in the numeric getPath(String, int) suffix, for
 * zero padding. 0 for no zero padding.
 */
SPINE_C_API int spine_sequence_get_digits(spine_sequence self);
SPINE_C_API void spine_sequence_set_digits(spine_sequence self, int digits);
/**
 * The index of the region to show for the setup pose.
 */
SPINE_C_API int spine_sequence_get_setup_index(spine_sequence self);
SPINE_C_API void spine_sequence_set_setup_index(spine_sequence self, int setupIndex);
/**
 * Returns true if getPath(String, int) has a numeric suffix.
 */
SPINE_C_API bool spine_sequence_has_path_suffix(spine_sequence self);
/**
 * Returns the specified base path with an optional numeric suffix for the
 * specified index.
 */
SPINE_C_API const char *spine_sequence_get_path(spine_sequence self, const char *basePath, int index);
/**
 * Returns a unique ID for this sequence.
 */
SPINE_C_API int spine_sequence_get_id(spine_sequence self);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_SEQUENCE_H */
