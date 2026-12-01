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

#ifndef SPINE_SPINE_ATTACHMENT_LOADER_BASE_H
#define SPINE_SPINE_ATTACHMENT_LOADER_BASE_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_attachment_loader_base spine_attachment_loader_base_create(void);

SPINE_C_API void spine_attachment_loader_base_dispose(spine_attachment_loader_base self);

SPINE_C_API /*@null*/ spine_region_attachment spine_attachment_loader_base_new_region_attachment(spine_attachment_loader_base self, spine_skin skin,
																								 const char *placeholder, const char *name,
																								 const char *path, /*@null*/ spine_sequence sequence);
SPINE_C_API /*@null*/ spine_mesh_attachment spine_attachment_loader_base_new_mesh_attachment(spine_attachment_loader_base self, spine_skin skin,
																							 const char *placeholder, const char *name,
																							 const char *path, /*@null*/ spine_sequence sequence);
SPINE_C_API /*@null*/ spine_bounding_box_attachment spine_attachment_loader_base_new_bounding_box_attachment(spine_attachment_loader_base self,
																											 spine_skin skin, const char *placeholder,
																											 const char *name);
SPINE_C_API /*@null*/ spine_path_attachment spine_attachment_loader_base_new_path_attachment(spine_attachment_loader_base self, spine_skin skin,
																							 const char *placeholder, const char *name);
SPINE_C_API /*@null*/ spine_point_attachment spine_attachment_loader_base_new_point_attachment(spine_attachment_loader_base self, spine_skin skin,
																							   const char *placeholder, const char *name);
SPINE_C_API /*@null*/ spine_clipping_attachment spine_attachment_loader_base_new_clipping_attachment(spine_attachment_loader_base self,
																									 spine_skin skin, const char *placeholder,
																									 const char *name);
SPINE_C_API /*@null*/ spine_shape_attachment spine_attachment_loader_base_new_shape_attachment(spine_attachment_loader_base self, spine_skin skin,
																							   const char *placeholder, const char *name,
																							   spine_array_style styles);
SPINE_C_API /*@null*/ spine_scissor_attachment spine_attachment_loader_base_new_scissor_attachment(spine_attachment_loader_base self, spine_skin skin,
																								   const char *placeholder, const char *name);
/**
 * The error set by the last failed new*() call, or empty. The skeleton loaders
 * clear it before each attachment, so only an error set during that
 * attachment's new*() call (with NULL returned) fails loading.
 */
SPINE_C_API const char *spine_attachment_loader_base_get_error(spine_attachment_loader_base self);
/**
 * Sets the error to fail loading when a new*() method returns NULL.
 */
SPINE_C_API void spine_attachment_loader_base_set_error(spine_attachment_loader_base self, const char *error);
SPINE_C_API void spine_attachment_loader_base_clear_error(spine_attachment_loader_base self);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_ATTACHMENT_LOADER_BASE_H */
