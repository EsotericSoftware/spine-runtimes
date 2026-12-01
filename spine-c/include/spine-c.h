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

#ifndef SPINE_C_H
#define SPINE_C_H

// Base definitions
#include "../src/base.h"

// All type declarations and enum includes
#include "../src/generated/types.h"

// Extension types & functions
#include "../src/extensions.h"

// Cast functions for type conversions
#include "../src/generated/casts.h"

// Generated class types
#include "../src/generated/alpha_timeline.h"
#include "../src/generated/animation.h"
#include "../src/generated/animation_state.h"
#include "../src/generated/animation_state_data.h"
#include "../src/generated/atlas.h"
#include "../src/generated/atlas_page.h"
#include "../src/generated/atlas_region.h"
#include "../src/generated/attachment.h"
#include "../src/generated/attachment_loader.h"
#include "../src/generated/attachment_loader_atlas.h"
#include "../src/generated/attachment_loader_base.h"
#include "../src/generated/attachment_loader_null.h"
#include "../src/generated/attachment_timeline.h"
#include "../src/generated/bone.h"
#include "../src/generated/bone_data.h"
#include "../src/generated/bone_local.h"
#include "../src/generated/bone_pose.h"
#include "../src/generated/bone_timeline.h"
#include "../src/generated/bone_timeline1.h"
#include "../src/generated/bone_timeline2.h"
#include "../src/generated/bounding_box_attachment.h"
#include "../src/generated/clipping_attachment.h"
#include "../src/generated/color.h"
#include "../src/generated/constraint.h"
#include "../src/generated/constraint_data.h"
#include "../src/generated/constraint_timeline.h"
#include "../src/generated/constraint_timeline1.h"
#include "../src/generated/curve_timeline.h"
#include "../src/generated/curve_timeline1.h"
#include "../src/generated/dash.h"
#include "../src/generated/deform_timeline.h"
#include "../src/generated/draw_order.h"
#include "../src/generated/draw_order_folder_timeline.h"
#include "../src/generated/draw_order_timeline.h"
#include "../src/generated/event.h"
#include "../src/generated/event_data.h"
#include "../src/generated/event_queue_entry.h"
#include "../src/generated/event_timeline.h"
#include "../src/generated/feather.h"
#include "../src/generated/fill.h"
#include "../src/generated/from_direction.h"
#include "../src/generated/from_distance.h"
#include "../src/generated/from_property.h"
#include "../src/generated/from_rotate.h"
#include "../src/generated/from_scale_x.h"
#include "../src/generated/from_scale_y.h"
#include "../src/generated/from_shear_y.h"
#include "../src/generated/from_x.h"
#include "../src/generated/from_y.h"
#include "../src/generated/group.h"
#include "../src/generated/group_alpha_timeline.h"
#include "../src/generated/group_clip_timeline.h"
#include "../src/generated/group_data.h"
#include "../src/generated/group_pose.h"
#include "../src/generated/group_rgb2_timeline.h"
#include "../src/generated/group_rgba2_timeline.h"
#include "../src/generated/group_rgba_timeline.h"
#include "../src/generated/group_rgb_timeline.h"
#include "../src/generated/group_timeline.h"
#include "../src/generated/ik_constraint.h"
#include "../src/generated/ik_constraint_base.h"
#include "../src/generated/ik_constraint_data.h"
#include "../src/generated/ik_constraint_pose.h"
#include "../src/generated/ik_constraint_timeline.h"
#include "../src/generated/inherit_timeline.h"
#include "../src/generated/interpolation.h"
#include "../src/generated/linked_mesh.h"
#include "../src/generated/linked_shape.h"
#include "../src/generated/mesh_attachment.h"
#include "../src/generated/paint.h"
#include "../src/generated/path_attachment.h"
#include "../src/generated/path_constraint.h"
#include "../src/generated/path_constraint_base.h"
#include "../src/generated/path_constraint_data.h"
#include "../src/generated/path_constraint_mix_timeline.h"
#include "../src/generated/path_constraint_pose.h"
#include "../src/generated/path_constraint_position_timeline.h"
#include "../src/generated/path_constraint_spacing_timeline.h"
#include "../src/generated/percent_timeline.h"
#include "../src/generated/physics_constraint.h"
#include "../src/generated/physics_constraint_base.h"
#include "../src/generated/physics_constraint_damping_timeline.h"
#include "../src/generated/physics_constraint_data.h"
#include "../src/generated/physics_constraint_gravity_timeline.h"
#include "../src/generated/physics_constraint_inertia_timeline.h"
#include "../src/generated/physics_constraint_mass_timeline.h"
#include "../src/generated/physics_constraint_mix_timeline.h"
#include "../src/generated/physics_constraint_pose.h"
#include "../src/generated/physics_constraint_reset_timeline.h"
#include "../src/generated/physics_constraint_strength_timeline.h"
#include "../src/generated/physics_constraint_timeline.h"
#include "../src/generated/physics_constraint_wind_timeline.h"
#include "../src/generated/point_attachment.h"
#include "../src/generated/polygon.h"
#include "../src/generated/posed.h"
#include "../src/generated/posed_active.h"
#include "../src/generated/posed_data.h"
#include "../src/generated/range_constraint.h"
#include "../src/generated/range_constraint_base.h"
#include "../src/generated/range_constraint_data.h"
#include "../src/generated/range_constraint_mix_timeline.h"
#include "../src/generated/range_constraint_pose.h"
#include "../src/generated/range_constraint_timeline.h"
#include "../src/generated/region_attachment.h"
#include "../src/generated/render_command.h"
#include "../src/generated/rgb2_timeline.h"
#include "../src/generated/rgba2_timeline.h"
#include "../src/generated/rgba_timeline.h"
#include "../src/generated/rgb_timeline.h"
#include "../src/generated/rotate_timeline.h"
#include "../src/generated/rtti.h"
#include "../src/generated/scale_timeline.h"
#include "../src/generated/scale_x_timeline.h"
#include "../src/generated/scale_y_timeline.h"
#include "../src/generated/scissor_attachment.h"
#include "../src/generated/scissor_timeline.h"
#include "../src/generated/sequence.h"
#include "../src/generated/sequence_timeline.h"
#include "../src/generated/shape_attachment.h"
#include "../src/generated/shear_timeline.h"
#include "../src/generated/shear_x_timeline.h"
#include "../src/generated/shear_y_timeline.h"
#include "../src/generated/skeleton.h"
#include "../src/generated/skeleton_binary.h"
#include "../src/generated/skeleton_bounds.h"
#include "../src/generated/skeleton_clipping.h"
#include "../src/generated/skeleton_data.h"
#include "../src/generated/skeleton_json.h"
#include "../src/generated/skeleton_loader.h"
#include "../src/generated/skeleton_renderer.h"
#include "../src/generated/skin.h"
#include "../src/generated/skin_entry.h"
#include "../src/generated/slider.h"
#include "../src/generated/slider_base.h"
#include "../src/generated/slider_data.h"
#include "../src/generated/slider_mix_timeline.h"
#include "../src/generated/slider_pose.h"
#include "../src/generated/slider_timeline.h"
#include "../src/generated/slot.h"
#include "../src/generated/slot_alpha_timeline.h"
#include "../src/generated/slot_data.h"
#include "../src/generated/slot_pose.h"
#include "../src/generated/slot_rgb2_timeline.h"
#include "../src/generated/slot_rgba2_timeline.h"
#include "../src/generated/slot_rgba_timeline.h"
#include "../src/generated/slot_rgb_timeline.h"
#include "../src/generated/slot_timeline.h"
#include "../src/generated/stroke.h"
#include "../src/generated/style.h"
#include "../src/generated/style_array_timeline.h"
#include "../src/generated/style_bool_timeline.h"
#include "../src/generated/style_color_timeline.h"
#include "../src/generated/style_sequence_timeline.h"
#include "../src/generated/style_timeline.h"
#include "../src/generated/style_timeline1.h"
#include "../src/generated/taper.h"
#include "../src/generated/texture_region.h"
#include "../src/generated/timeline.h"
#include "../src/generated/to_direction.h"
#include "../src/generated/to_distance.h"
#include "../src/generated/to_property.h"
#include "../src/generated/to_rotate.h"
#include "../src/generated/to_scale_x.h"
#include "../src/generated/to_scale_y.h"
#include "../src/generated/to_shear_y.h"
#include "../src/generated/to_x.h"
#include "../src/generated/to_y.h"
#include "../src/generated/track_entry.h"
#include "../src/generated/transform_constraint.h"
#include "../src/generated/transform_constraint_base.h"
#include "../src/generated/transform_constraint_data.h"
#include "../src/generated/transform_constraint_pose.h"
#include "../src/generated/transform_constraint_timeline.h"
#include "../src/generated/translate_timeline.h"
#include "../src/generated/translate_x_timeline.h"
#include "../src/generated/translate_y_timeline.h"
#include "../src/generated/trim.h"
#include "../src/generated/vertex_attachment.h"
#include "../src/generated/vertex_source.h"

#endif// SPINE_C_H
