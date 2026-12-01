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

#ifndef SPINE_SPINE_SLIDER_DATA_H
#define SPINE_SPINE_SLIDER_DATA_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_slider_data spine_slider_data_create(const char *name);

SPINE_C_API void spine_slider_data_dispose(spine_slider_data self);

SPINE_C_API spine_rtti spine_slider_data_get_rtti(spine_slider_data self);
/**
 * Creates a slider instance.
 */
SPINE_C_API spine_constraint spine_slider_data_create_method(spine_slider_data self, spine_skeleton skeleton);
/**
 * The animation the slider will apply.
 */
SPINE_C_API spine_animation spine_slider_data_get_animation(spine_slider_data self);
SPINE_C_API void spine_slider_data_set_animation(spine_slider_data self, spine_animation animation);
/**
 * When true, the animation is applied by adding it to the current pose rather
 * than overwriting it.
 */
SPINE_C_API bool spine_slider_data_get_additive(spine_slider_data self);
SPINE_C_API void spine_slider_data_set_additive(spine_slider_data self, bool additive);
/**
 * When true, the animation repeats after its duration, otherwise the last frame
 * is used.
 */
SPINE_C_API bool spine_slider_data_get_loop(spine_slider_data self);
SPINE_C_API void spine_slider_data_set_loop(spine_slider_data self, bool loop);
/**
 * When set, the bone's transform property is used to set the slider's
 * SliderPose::getTime().
 */
SPINE_C_API /*@null*/ spine_bone_data spine_slider_data_get_bone(spine_slider_data self);
SPINE_C_API void spine_slider_data_set_bone(spine_slider_data self, /*@null*/ spine_bone_data bone);
/**
 * When a bone is set, the specified transform property is used to set the
 * slider's SliderPose::getTime(). When set, the world transform read from the
 * vertices is used to set the slider's time. Owned by this data.
 */
SPINE_C_API /*@null*/ spine_vertex_source spine_slider_data_get_vertex_source(spine_slider_data self);
SPINE_C_API void spine_slider_data_set_vertex_source(spine_slider_data self, /*@null*/ spine_vertex_source vertexSource);
/**
 * When a bone is set, the bone is read relative to this bone.
 */
SPINE_C_API /*@null*/ spine_bone_data spine_slider_data_get_relative(spine_slider_data self);
SPINE_C_API void spine_slider_data_set_relative(spine_slider_data self, /*@null*/ spine_bone_data relative);
SPINE_C_API /*@null*/ spine_from_property spine_slider_data_get_property(spine_slider_data self);
SPINE_C_API void spine_slider_data_set_property(spine_slider_data self, /*@null*/ spine_from_property property);
/**
 * When a bone is set, this is the scale of the property value in relation to
 * the slider time.
 */
SPINE_C_API float spine_slider_data_get_scale(spine_slider_data self);
SPINE_C_API void spine_slider_data_set_scale(spine_slider_data self, float scale);
/**
 * When a bone is set, the offset is added to the property.
 */
SPINE_C_API float spine_slider_data_get_offset(spine_slider_data self);
SPINE_C_API void spine_slider_data_set_offset(spine_slider_data self, float offset);
/**
 * When a bone is set, the maximum slider time for the bone property range, or 0
 * if nonessential data was not exported.
 */
SPINE_C_API float spine_slider_data_get_max(spine_slider_data self);
SPINE_C_API void spine_slider_data_set_max(spine_slider_data self, float max);
/**
 * When true and a bone is set, the bone's local transform property is read
 * instead of its world transform. When a bone is set and not looping, a
 * percentage (0-1) of half of the time range from the offset to the max where
 * the time slows.
 */
SPINE_C_API float spine_slider_data_get_softness(spine_slider_data self);
SPINE_C_API void spine_slider_data_set_softness(spine_slider_data self, float softness);
SPINE_C_API bool spine_slider_data_get_local(spine_slider_data self);
SPINE_C_API void spine_slider_data_set_local(spine_slider_data self, bool local);
/**
 * Resolve ambiguity by forwarding to PosedData's implementation
 */
SPINE_C_API const char *spine_slider_data_get_name(spine_slider_data self);
SPINE_C_API bool spine_slider_data_get_skin_required(spine_slider_data self);
/**
 * The setup pose that most animations are relative to.
 */
SPINE_C_API spine_slider_pose spine_slider_data_get_setup_pose(spine_slider_data self);
SPINE_C_API void spine_slider_data_set_skin_required(spine_slider_data self, bool skinRequired);
SPINE_C_API spine_rtti spine_slider_data_rtti(void);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_SLIDER_DATA_H */
