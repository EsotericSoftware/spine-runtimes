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

#ifndef SPINE_SPINE_SKELETON_JSON_H
#define SPINE_SPINE_SKELETON_JSON_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_skeleton_json spine_skeleton_json_create(spine_atlas atlas);
SPINE_C_API spine_skeleton_json spine_skeleton_json_create2(spine_attachment_loader attachmentLoader, bool ownsLoader);

SPINE_C_API void spine_skeleton_json_dispose(spine_skeleton_json self);

/**
 * Returns NULL on failure, see getError().
 */
SPINE_C_API /*@null*/ spine_skeleton_data spine_skeleton_json_read_skeleton_data_file(spine_skeleton_json self, const char *path);
/**
 * Returns NULL on failure, see getError().
 */
SPINE_C_API /*@null*/ spine_skeleton_data spine_skeleton_json_read_skeleton_data(spine_skeleton_json self, /*@null*/ const char *json);
SPINE_C_API const char *spine_skeleton_json_get_error(spine_skeleton_json self);
SPINE_C_API float spine_skeleton_json_get_scale(spine_skeleton_json self);
SPINE_C_API void spine_skeleton_json_set_scale(spine_skeleton_json self, float scale);
SPINE_C_API spine_attachment_loader spine_skeleton_json_get_attachment_loader(spine_skeleton_json self);
/**
 * When true (the default), loading data exported by a Spine version whose
 * format differs from this runtime's fails. When false, any version is loaded,
 * which may fail or load incorrectly.
 */
SPINE_C_API bool spine_skeleton_json_get_version_check(spine_skeleton_json self);
SPINE_C_API void spine_skeleton_json_set_version_check(spine_skeleton_json self, bool versionCheck);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_SKELETON_JSON_H */
