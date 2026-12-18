//
// Spine Runtimes License Agreement
// Last updated November 14, 2026. Replaces all prior versions.
//
// Copyright (c) 2013-2026, Esoteric Software LLC
//
// You may integrate the Spine Runtimes into software or otherwise create
// derivative works of the Spine Runtimes (collectively, "Products"), provided
// that:
//   (a) each user of the Products obtains their own Spine Editor license, unless
//   you have licensed the Spine Editor and comply with Section 2 of the Spine
//   Editor License Agreement (https://esotericsoftware.com/spine-editor-license);
//   (b) Products made available to others do not substitute for the Spine Editor
//   in creating or editing skeletons or animations for the Spine Runtimes; and
//   (c) redistribution of the Products in any form includes this license and
//   copyright notice.
// A user is any person or entity that uses a Product other than to integrate
// or evaluate the Spine Runtimes.
//
// THE SPINE RUNTIMES ARE PROVIDED BY ESOTERIC SOFTWARE LLC "AS IS" AND ANY
// EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
// WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
// DISCLAIMED. IN NO EVENT SHALL ESOTERIC SOFTWARE LLC BE LIABLE FOR ANY
// DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
// (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES,
// BUSINESS INTERRUPTION, OR LOSS OF USE, DATA, OR PROFITS) HOWEVER CAUSED AND
// ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THE
// SPINE RUNTIMES, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
//

// AUTO GENERATED FILE, DO NOT EDIT.

import 'package:universal_ffi/ffi.dart';

import 'generated/spine_dart_bindings_generated.dart';

DynamicLibrary? dylibInstance;

class SpineDartFFI {
  final DynamicLibrary dylib;
  final Allocator allocator;

  SpineDartFFI(this.dylib, this.allocator);
}

Future<SpineDartFFI> initSpineDartFFI(bool useStaticLinkage) async {
  if (dylibInstance == null) {
    // Load the wasm module first - this calls initTypes()
    dylibInstance = await DynamicLibrary.open('assets/packages/spine_flutter/lib/assets/libspine_flutter.js');

    // Now register all the opaque types
    registerOpaqueType<spine_alpha_timeline_wrapper>();
    registerOpaqueType<spine_animation_state_data_wrapper>();
    registerOpaqueType<spine_animation_state_events_wrapper>();
    registerOpaqueType<spine_animation_state_wrapper>();
    registerOpaqueType<spine_animation_wrapper>();
    registerOpaqueType<spine_array_animation_wrapper>();
    registerOpaqueType<spine_array_atlas_page_wrapper>();
    registerOpaqueType<spine_array_atlas_region_wrapper>();
    registerOpaqueType<spine_array_attachment_wrapper>();
    registerOpaqueType<spine_array_bone_data_wrapper>();
    registerOpaqueType<spine_array_bone_wrapper>();
    registerOpaqueType<spine_array_bounding_box_attachment_wrapper>();
    registerOpaqueType<spine_array_constraint_data_wrapper>();
    registerOpaqueType<spine_array_constraint_wrapper>();
    registerOpaqueType<spine_array_event_data_wrapper>();
    registerOpaqueType<spine_array_event_wrapper>();
    registerOpaqueType<spine_array_float_wrapper>();
    registerOpaqueType<spine_array_from_property_wrapper>();
    registerOpaqueType<spine_array_group_data_wrapper>();
    registerOpaqueType<spine_array_group_wrapper>();
    registerOpaqueType<spine_array_int_wrapper>();
    registerOpaqueType<spine_array_physics_constraint_wrapper>();
    registerOpaqueType<spine_array_polygon_wrapper>();
    registerOpaqueType<spine_array_property_id_wrapper>();
    registerOpaqueType<spine_array_range_property_wrapper>();
    registerOpaqueType<spine_array_skin_entry_wrapper>();
    registerOpaqueType<spine_array_skin_wrapper>();
    registerOpaqueType<spine_array_slot_data_wrapper>();
    registerOpaqueType<spine_array_slot_wrapper>();
    registerOpaqueType<spine_array_style_wrapper>();
    registerOpaqueType<spine_array_texture_region_wrapper>();
    registerOpaqueType<spine_array_timeline_wrapper>();
    registerOpaqueType<spine_array_to_property_wrapper>();
    registerOpaqueType<spine_array_track_entry_wrapper>();
    registerOpaqueType<spine_array_unsigned_short_wrapper>();
    registerOpaqueType<spine_atlas_page_wrapper>();
    registerOpaqueType<spine_atlas_region_wrapper>();
    registerOpaqueType<spine_atlas_result_wrapper>();
    registerOpaqueType<spine_atlas_wrapper>();
    registerOpaqueType<spine_attachment_loader_atlas_wrapper>();
    registerOpaqueType<spine_attachment_loader_base_wrapper>();
    registerOpaqueType<spine_attachment_loader_null_wrapper>();
    registerOpaqueType<spine_attachment_loader_wrapper>();
    registerOpaqueType<spine_attachment_timeline_wrapper>();
    registerOpaqueType<spine_attachment_wrapper>();
    registerOpaqueType<spine_blend_pose_wrapper>();
    registerOpaqueType<spine_blend_timeline_wrapper>();
    registerOpaqueType<spine_bone_data_wrapper>();
    registerOpaqueType<spine_bone_local_wrapper>();
    registerOpaqueType<spine_bone_pose_wrapper>();
    registerOpaqueType<spine_bone_timeline1_wrapper>();
    registerOpaqueType<spine_bone_timeline2_wrapper>();
    registerOpaqueType<spine_bone_timeline_wrapper>();
    registerOpaqueType<spine_bone_wrapper>();
    registerOpaqueType<spine_bounding_box_attachment_wrapper>();
    registerOpaqueType<spine_clipping_attachment_wrapper>();
    registerOpaqueType<spine_color_wrapper>();
    registerOpaqueType<spine_constraint_data_wrapper>();
    registerOpaqueType<spine_constraint_timeline1_wrapper>();
    registerOpaqueType<spine_constraint_timeline_wrapper>();
    registerOpaqueType<spine_constraint_wrapper>();
    registerOpaqueType<spine_curve_timeline1_wrapper>();
    registerOpaqueType<spine_curve_timeline_wrapper>();
    registerOpaqueType<spine_dash_wrapper>();
    registerOpaqueType<spine_deform_timeline_wrapper>();
    registerOpaqueType<spine_draw_order_folder_timeline_wrapper>();
    registerOpaqueType<spine_draw_order_timeline_wrapper>();
    registerOpaqueType<spine_draw_order_wrapper>();
    registerOpaqueType<spine_event_data_wrapper>();
    registerOpaqueType<spine_event_queue_entry_wrapper>();
    registerOpaqueType<spine_event_timeline_wrapper>();
    registerOpaqueType<spine_event_wrapper>();
    registerOpaqueType<spine_feather_wrapper>();
    registerOpaqueType<spine_fill_wrapper>();
    registerOpaqueType<spine_from_direction_wrapper>();
    registerOpaqueType<spine_from_distance_wrapper>();
    registerOpaqueType<spine_from_property_wrapper>();
    registerOpaqueType<spine_from_rotate_wrapper>();
    registerOpaqueType<spine_from_scale_x_wrapper>();
    registerOpaqueType<spine_from_scale_y_wrapper>();
    registerOpaqueType<spine_from_shear_y_wrapper>();
    registerOpaqueType<spine_from_x_wrapper>();
    registerOpaqueType<spine_from_y_wrapper>();
    registerOpaqueType<spine_group_alpha_timeline_wrapper>();
    registerOpaqueType<spine_group_blend_timeline_wrapper>();
    registerOpaqueType<spine_group_clip_timeline_wrapper>();
    registerOpaqueType<spine_group_data_wrapper>();
    registerOpaqueType<spine_group_pose_wrapper>();
    registerOpaqueType<spine_group_rgb2_timeline_wrapper>();
    registerOpaqueType<spine_group_rgb_timeline_wrapper>();
    registerOpaqueType<spine_group_rgba2_timeline_wrapper>();
    registerOpaqueType<spine_group_rgba_timeline_wrapper>();
    registerOpaqueType<spine_group_timeline_wrapper>();
    registerOpaqueType<spine_group_wrapper>();
    registerOpaqueType<spine_ik_constraint_base_wrapper>();
    registerOpaqueType<spine_ik_constraint_data_wrapper>();
    registerOpaqueType<spine_ik_constraint_pose_wrapper>();
    registerOpaqueType<spine_ik_constraint_timeline_wrapper>();
    registerOpaqueType<spine_ik_constraint_wrapper>();
    registerOpaqueType<spine_inherit_timeline_wrapper>();
    registerOpaqueType<spine_interpolation_wrapper>();
    registerOpaqueType<spine_linked_mesh_wrapper>();
    registerOpaqueType<spine_linked_shape_wrapper>();
    registerOpaqueType<spine_mesh_attachment_wrapper>();
    registerOpaqueType<spine_paint_wrapper>();
    registerOpaqueType<spine_path_attachment_wrapper>();
    registerOpaqueType<spine_path_constraint_base_wrapper>();
    registerOpaqueType<spine_path_constraint_data_wrapper>();
    registerOpaqueType<spine_path_constraint_mix_timeline_wrapper>();
    registerOpaqueType<spine_path_constraint_pose_wrapper>();
    registerOpaqueType<spine_path_constraint_position_timeline_wrapper>();
    registerOpaqueType<spine_path_constraint_spacing_timeline_wrapper>();
    registerOpaqueType<spine_path_constraint_wrapper>();
    registerOpaqueType<spine_percent_timeline_wrapper>();
    registerOpaqueType<spine_physics_constraint_base_wrapper>();
    registerOpaqueType<spine_physics_constraint_damping_timeline_wrapper>();
    registerOpaqueType<spine_physics_constraint_data_wrapper>();
    registerOpaqueType<spine_physics_constraint_gravity_timeline_wrapper>();
    registerOpaqueType<spine_physics_constraint_inertia_timeline_wrapper>();
    registerOpaqueType<spine_physics_constraint_mass_timeline_wrapper>();
    registerOpaqueType<spine_physics_constraint_mix_timeline_wrapper>();
    registerOpaqueType<spine_physics_constraint_pose_wrapper>();
    registerOpaqueType<spine_physics_constraint_reset_timeline_wrapper>();
    registerOpaqueType<spine_physics_constraint_strength_timeline_wrapper>();
    registerOpaqueType<spine_physics_constraint_timeline_wrapper>();
    registerOpaqueType<spine_physics_constraint_wind_timeline_wrapper>();
    registerOpaqueType<spine_physics_constraint_wrapper>();
    registerOpaqueType<spine_point_attachment_wrapper>();
    registerOpaqueType<spine_polygon_wrapper>();
    registerOpaqueType<spine_posed_active_wrapper>();
    registerOpaqueType<spine_posed_data_wrapper>();
    registerOpaqueType<spine_posed_wrapper>();
    registerOpaqueType<spine_range_constraint_base_wrapper>();
    registerOpaqueType<spine_range_constraint_data_wrapper>();
    registerOpaqueType<spine_range_constraint_mix_timeline_wrapper>();
    registerOpaqueType<spine_range_constraint_pose_wrapper>();
    registerOpaqueType<spine_range_constraint_timeline_wrapper>();
    registerOpaqueType<spine_range_constraint_wrapper>();
    registerOpaqueType<spine_region_attachment_wrapper>();
    registerOpaqueType<spine_render_command_wrapper>();
    registerOpaqueType<spine_rgb2_timeline_wrapper>();
    registerOpaqueType<spine_rgb_timeline_wrapper>();
    registerOpaqueType<spine_rgba2_timeline_wrapper>();
    registerOpaqueType<spine_rgba_timeline_wrapper>();
    registerOpaqueType<spine_rotate_timeline_wrapper>();
    registerOpaqueType<spine_rtti_wrapper>();
    registerOpaqueType<spine_scale_timeline_wrapper>();
    registerOpaqueType<spine_scale_x_timeline_wrapper>();
    registerOpaqueType<spine_scale_y_timeline_wrapper>();
    registerOpaqueType<spine_scissor_attachment_wrapper>();
    registerOpaqueType<spine_scissor_timeline_wrapper>();
    registerOpaqueType<spine_sequence_timeline_wrapper>();
    registerOpaqueType<spine_sequence_wrapper>();
    registerOpaqueType<spine_shape_attachment_wrapper>();
    registerOpaqueType<spine_shear_timeline_wrapper>();
    registerOpaqueType<spine_shear_x_timeline_wrapper>();
    registerOpaqueType<spine_shear_y_timeline_wrapper>();
    registerOpaqueType<spine_skeleton_binary_wrapper>();
    registerOpaqueType<spine_skeleton_bounds_wrapper>();
    registerOpaqueType<spine_skeleton_clipping_wrapper>();
    registerOpaqueType<spine_skeleton_data_result_wrapper>();
    registerOpaqueType<spine_skeleton_data_wrapper>();
    registerOpaqueType<spine_skeleton_drawable_wrapper>();
    registerOpaqueType<spine_skeleton_json_wrapper>();
    registerOpaqueType<spine_skeleton_loader_wrapper>();
    registerOpaqueType<spine_skeleton_renderer_wrapper>();
    registerOpaqueType<spine_skeleton_wrapper>();
    registerOpaqueType<spine_skin_entries_wrapper>();
    registerOpaqueType<spine_skin_entry_wrapper>();
    registerOpaqueType<spine_skin_wrapper>();
    registerOpaqueType<spine_slider_base_wrapper>();
    registerOpaqueType<spine_slider_data_wrapper>();
    registerOpaqueType<spine_slider_mix_timeline_wrapper>();
    registerOpaqueType<spine_slider_pose_wrapper>();
    registerOpaqueType<spine_slider_timeline_wrapper>();
    registerOpaqueType<spine_slider_wrapper>();
    registerOpaqueType<spine_slot_alpha_timeline_wrapper>();
    registerOpaqueType<spine_slot_blend_timeline_wrapper>();
    registerOpaqueType<spine_slot_data_wrapper>();
    registerOpaqueType<spine_slot_pose_wrapper>();
    registerOpaqueType<spine_slot_rgb2_timeline_wrapper>();
    registerOpaqueType<spine_slot_rgb_timeline_wrapper>();
    registerOpaqueType<spine_slot_rgba2_timeline_wrapper>();
    registerOpaqueType<spine_slot_rgba_timeline_wrapper>();
    registerOpaqueType<spine_slot_timeline_wrapper>();
    registerOpaqueType<spine_slot_wrapper>();
    registerOpaqueType<spine_stroke_wrapper>();
    registerOpaqueType<spine_style_array_timeline_wrapper>();
    registerOpaqueType<spine_style_bool_timeline_wrapper>();
    registerOpaqueType<spine_style_color_timeline_wrapper>();
    registerOpaqueType<spine_style_sequence_timeline_wrapper>();
    registerOpaqueType<spine_style_timeline1_wrapper>();
    registerOpaqueType<spine_style_timeline_wrapper>();
    registerOpaqueType<spine_style_wrapper>();
    registerOpaqueType<spine_taper_wrapper>();
    registerOpaqueType<spine_texture_loader_wrapper>();
    registerOpaqueType<spine_texture_region_wrapper>();
    registerOpaqueType<spine_timeline_wrapper>();
    registerOpaqueType<spine_to_direction_wrapper>();
    registerOpaqueType<spine_to_distance_wrapper>();
    registerOpaqueType<spine_to_property_wrapper>();
    registerOpaqueType<spine_to_rotate_wrapper>();
    registerOpaqueType<spine_to_scale_x_wrapper>();
    registerOpaqueType<spine_to_scale_y_wrapper>();
    registerOpaqueType<spine_to_shear_y_wrapper>();
    registerOpaqueType<spine_to_x_wrapper>();
    registerOpaqueType<spine_to_y_wrapper>();
    registerOpaqueType<spine_track_entry_wrapper>();
    registerOpaqueType<spine_transform_constraint_base_wrapper>();
    registerOpaqueType<spine_transform_constraint_data_wrapper>();
    registerOpaqueType<spine_transform_constraint_pose_wrapper>();
    registerOpaqueType<spine_transform_constraint_timeline_wrapper>();
    registerOpaqueType<spine_transform_constraint_wrapper>();
    registerOpaqueType<spine_translate_timeline_wrapper>();
    registerOpaqueType<spine_translate_x_timeline_wrapper>();
    registerOpaqueType<spine_translate_y_timeline_wrapper>();
    registerOpaqueType<spine_trim_wrapper>();
    registerOpaqueType<spine_vertex_attachment_wrapper>();
    registerOpaqueType<spine_vertex_source_wrapper>();
  }

  if (dylibInstance != null) {
    return SpineDartFFI(dylibInstance!, dylibInstance!.allocator);
  } else {
    throw Exception("Couldn't load libspine-flutter.js/.wasm");
  }
}
