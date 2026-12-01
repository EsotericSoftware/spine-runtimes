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

#ifndef SPINE_SPINE_TRANSFORM_CONSTRAINT_DATA_H
#define SPINE_SPINE_TRANSFORM_CONSTRAINT_DATA_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_transform_constraint_data spine_transform_constraint_data_create(const char *name);

SPINE_C_API void spine_transform_constraint_data_dispose(spine_transform_constraint_data self);

SPINE_C_API spine_rtti spine_transform_constraint_data_get_rtti(spine_transform_constraint_data self);
SPINE_C_API spine_constraint spine_transform_constraint_data_create_method(spine_transform_constraint_data self, spine_skeleton skeleton);
/**
 * The bones that will be modified by this transform constraint.
 */
SPINE_C_API spine_array_bone_data spine_transform_constraint_data_get_bones(spine_transform_constraint_data self);
/**
 * The bone whose world transform will be copied to the constrained bones, or
 * NULL when the getVertexSource() is used.
 */
SPINE_C_API /*@null*/ spine_bone_data spine_transform_constraint_data_get_source(spine_transform_constraint_data self);
SPINE_C_API void spine_transform_constraint_data_set_source(spine_transform_constraint_data self, /*@null*/ spine_bone_data source);
/**
 * When set, the world transform is read from vertices instead of the source
 * bone. Owned by this data.
 */
SPINE_C_API /*@null*/ spine_vertex_source spine_transform_constraint_data_get_vertex_source(spine_transform_constraint_data self);
SPINE_C_API void spine_transform_constraint_data_set_vertex_source(spine_transform_constraint_data self, /*@null*/ spine_vertex_source vertexSource);
/**
 * When set, the source bone is read relative to this bone, see
 * getLocalSource(). Otherwise distance and direction are relative to the source
 * bone's parent or the skeleton origin.
 */
SPINE_C_API /*@null*/ spine_bone_data spine_transform_constraint_data_get_relative_source(spine_transform_constraint_data self);
SPINE_C_API void spine_transform_constraint_data_set_relative_source(spine_transform_constraint_data self, /*@null*/ spine_bone_data relativeSource);
/**
 * When set, the constrained bones are set relative to this bone, see
 * getLocalTarget(). Otherwise distance and direction are relative to each
 * constrained bone's parent or the skeleton origin.
 */
SPINE_C_API /*@null*/ spine_bone_data spine_transform_constraint_data_get_relative_target(spine_transform_constraint_data self);
SPINE_C_API void spine_transform_constraint_data_set_relative_target(spine_transform_constraint_data self, /*@null*/ spine_bone_data relativeTarget);
/**
 * An offset added to the constrained bone rotation.
 */
SPINE_C_API float spine_transform_constraint_data_get_offset_rotation(spine_transform_constraint_data self);
SPINE_C_API void spine_transform_constraint_data_set_offset_rotation(spine_transform_constraint_data self, float offsetRotation);
/**
 * An offset added to the constrained bone X translation.
 */
SPINE_C_API float spine_transform_constraint_data_get_offset_x(spine_transform_constraint_data self);
SPINE_C_API void spine_transform_constraint_data_set_offset_x(spine_transform_constraint_data self, float offsetX);
/**
 * An offset added to the constrained bone Y translation.
 */
SPINE_C_API float spine_transform_constraint_data_get_offset_y(spine_transform_constraint_data self);
SPINE_C_API void spine_transform_constraint_data_set_offset_y(spine_transform_constraint_data self, float offsetY);
/**
 * An offset added to the constrained bone scaleX.
 */
SPINE_C_API float spine_transform_constraint_data_get_offset_scale_x(spine_transform_constraint_data self);
SPINE_C_API void spine_transform_constraint_data_set_offset_scale_x(spine_transform_constraint_data self, float offsetScaleX);
/**
 * An offset added to the constrained bone scaleY.
 */
SPINE_C_API float spine_transform_constraint_data_get_offset_scale_y(spine_transform_constraint_data self);
SPINE_C_API void spine_transform_constraint_data_set_offset_scale_y(spine_transform_constraint_data self, float offsetScaleY);
/**
 * An offset added to the constrained bone shearY.
 */
SPINE_C_API float spine_transform_constraint_data_get_offset_shear_y(spine_transform_constraint_data self);
SPINE_C_API void spine_transform_constraint_data_set_offset_shear_y(spine_transform_constraint_data self, float offsetShearY);
/**
 * Reads the source bone's local transform instead of its world transform.
 */
SPINE_C_API bool spine_transform_constraint_data_get_local_source(spine_transform_constraint_data self);
SPINE_C_API void spine_transform_constraint_data_set_local_source(spine_transform_constraint_data self, bool localSource);
/**
 * Sets the constrained bones' local transforms instead of their world
 * transforms.
 */
SPINE_C_API bool spine_transform_constraint_data_get_local_target(spine_transform_constraint_data self);
SPINE_C_API void spine_transform_constraint_data_set_local_target(spine_transform_constraint_data self, bool localTarget);
/**
 * Adds the source bone transform to the constrained bones instead of setting it
 * absolutely.
 */
SPINE_C_API bool spine_transform_constraint_data_get_additive(spine_transform_constraint_data self);
SPINE_C_API void spine_transform_constraint_data_set_additive(spine_transform_constraint_data self, bool additive);
/**
 * Prevents constrained bones from exceeding the range defined by
 * ToProperty::_offset and ToProperty::_max.
 */
SPINE_C_API bool spine_transform_constraint_data_get_clamp(spine_transform_constraint_data self);
SPINE_C_API void spine_transform_constraint_data_set_clamp(spine_transform_constraint_data self, bool clamp);
/**
 * When clamped, a percentage (0-1) of half of each property's range, the
 * distance from the limits where the value slows.
 */
SPINE_C_API float spine_transform_constraint_data_get_softness(spine_transform_constraint_data self);
SPINE_C_API void spine_transform_constraint_data_set_softness(spine_transform_constraint_data self, float softness);
/**
 * The mapping of transform properties to other transform properties.
 */
SPINE_C_API spine_array_from_property spine_transform_constraint_data_get_properties(spine_transform_constraint_data self);
/**
 * Returns the angle wrapped to within 180 degrees of the center.
 */
SPINE_C_API float spine_transform_constraint_data_wrap(float degrees, float center);
/**
 * Sets out to the bone's world transform relative to another bone, so world
 * FromProperty values and ToProperty values are relative to it.
 */
SPINE_C_API void spine_transform_constraint_data_relative(spine_skeleton skeleton, spine_bone_pose bone, spine_bone_pose relative, bool local,
														  float offsetX, float offsetY, spine_bone_pose out);
/**
 * Sets the bone's world transform from a pose relative to another bone, the
 * inverse of relative().
 */
SPINE_C_API void spine_transform_constraint_data_world(spine_skeleton skeleton, spine_bone_pose pose, spine_bone_pose relative, bool local,
													   spine_bone_pose bone);
/**
 * Returns the distance or direction of the source bone from the origin.
 */
SPINE_C_API float spine_transform_constraint_data_polar_1(spine_skeleton skeleton, spine_bone_pose source, bool local, bool relative,
														  /*@null*/ spine_bone_pose origin, /*@null*/ float *offsets, bool distance);
/**
 * Sets the distance or direction of the bone from the origin.
 */
SPINE_C_API void spine_transform_constraint_data_polar_2(spine_skeleton skeleton, spine_bone_pose bone, float value, bool local, bool relative,
														 bool additive, float mix, bool distance);
SPINE_C_API int spine_transform_constraint_data_mapped(spine_transform_constraint_data self);
/**
 * Resolve ambiguity by forwarding to PosedData's implementation
 */
SPINE_C_API const char *spine_transform_constraint_data_get_name(spine_transform_constraint_data self);
SPINE_C_API bool spine_transform_constraint_data_get_skin_required(spine_transform_constraint_data self);
/**
 * The setup pose that most animations are relative to.
 */
SPINE_C_API spine_transform_constraint_pose spine_transform_constraint_data_get_setup_pose(spine_transform_constraint_data self);
SPINE_C_API void spine_transform_constraint_data_set_skin_required(spine_transform_constraint_data self, bool skinRequired);
SPINE_C_API spine_rtti spine_transform_constraint_data_rtti(void);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_TRANSFORM_CONSTRAINT_DATA_H */
