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
import 'package:universal_ffi/ffi_utils.dart';
import 'spine_dart_bindings_generated.dart';
import '../spine_bindings.dart';
import 'rtti.dart';
import 'arrays.dart';
import 'bone_data.dart';
import 'bone_pose.dart';
import 'constraint.dart';
import 'constraint_data.dart';
import 'ik_constraint.dart';
import 'path_constraint.dart';
import 'physics_constraint.dart';
import 'posed_data.dart';
import 'range_constraint.dart';
import 'skeleton.dart';
import 'slider.dart';
import 'transform_constraint.dart';
import 'transform_constraint_pose.dart';
import 'vertex_source.dart';

/// Stores the setup pose for a TransformConstraint.
///
/// See https://esotericsoftware.com/spine-transform-constraints Transform
/// constraints in the Spine User Guide.
class TransformConstraintData extends PosedData implements ConstraintData {
  final Pointer<spine_transform_constraint_data_wrapper> _ptr;

  TransformConstraintData.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_transform_constraint_data_cast_to_posed_data(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_transform_constraint_data
  Pointer<spine_transform_constraint_data_wrapper> get transformConstraintDataNativePtr => _ptr;

  @override
  Pointer<spine_constraint_data_wrapper> get constraintDataNativePtr =>
      SpineBindings.bindings.spine_transform_constraint_data_cast_to_constraint_data(_ptr);

  factory TransformConstraintData(String name) {
    final ptr = SpineBindings.bindings.spine_transform_constraint_data_create(name.toNativeUtf8().cast<Char>());
    return TransformConstraintData.fromPointer(ptr);
  }

  @override
  void dispose() {
    SpineBindings.bindings.spine_transform_constraint_data_dispose(_ptr);
  }

  @override
  Rtti get rtti {
    final result = SpineBindings.bindings.spine_transform_constraint_data_get_rtti(_ptr);
    return Rtti.fromPointer(result);
  }

  @override
  Constraint createMethod(Skeleton skeleton) {
    final result =
        SpineBindings.bindings.spine_transform_constraint_data_create_method(_ptr, skeleton.skeletonNativePtr);
    final rtti = SpineBindings.bindings.spine_constraint_get_rtti(result);
    final className = SpineBindings.bindings.spine_rtti_get_class_name(rtti).cast<Utf8>().toDartString();
    switch (className) {
      case 'IkConstraint':
        final castedPtr = SpineBindings.bindings.spine_constraint_cast_to_ik_constraint(result);
        return IkConstraint.fromPointer(castedPtr);
      case 'PathConstraint':
        final castedPtr = SpineBindings.bindings.spine_constraint_cast_to_path_constraint(result);
        return PathConstraint.fromPointer(castedPtr);
      case 'PhysicsConstraint':
        final castedPtr = SpineBindings.bindings.spine_constraint_cast_to_physics_constraint(result);
        return PhysicsConstraint.fromPointer(castedPtr);
      case 'RangeConstraint':
        final castedPtr = SpineBindings.bindings.spine_constraint_cast_to_range_constraint(result);
        return RangeConstraint.fromPointer(castedPtr);
      case 'Slider':
        final castedPtr = SpineBindings.bindings.spine_constraint_cast_to_slider(result);
        return Slider.fromPointer(castedPtr);
      case 'TransformConstraint':
        final castedPtr = SpineBindings.bindings.spine_constraint_cast_to_transform_constraint(result);
        return TransformConstraint.fromPointer(castedPtr);
      default:
        throw UnsupportedError('Unknown concrete type: $className for abstract class Constraint');
    }
  }

  /// The bones that will be modified by this transform constraint.
  ArrayBoneData get bones {
    final result = SpineBindings.bindings.spine_transform_constraint_data_get_bones(_ptr);
    return ArrayBoneData.fromPointer(result);
  }

  /// The bone whose world transform will be copied to the constrained bones, or
  /// NULL when the getVertexSource() is used.
  BoneData? get source {
    final result = SpineBindings.bindings.spine_transform_constraint_data_get_source(_ptr);
    return result.address == 0 ? null : BoneData.fromPointer(result);
  }

  set source(BoneData? value) {
    SpineBindings.bindings
        .spine_transform_constraint_data_set_source(_ptr, value?.boneDataNativePtr ?? Pointer.fromAddress(0));
  }

  /// When set, the world transform is read from vertices instead of the source
  /// bone. Owned by this data.
  VertexSource? get vertexSource {
    final result = SpineBindings.bindings.spine_transform_constraint_data_get_vertex_source(_ptr);
    return result.address == 0 ? null : VertexSource.fromPointer(result);
  }

  set vertexSource(VertexSource? value) {
    SpineBindings.bindings.spine_transform_constraint_data_set_vertex_source(
        _ptr, value?.vertexSourceNativePtr ?? Pointer.fromAddress(0));
  }

  /// When set, the source bone is read relative to this bone, see
  /// getLocalSource(). Otherwise distance and direction are relative to the
  /// source bone's parent or the skeleton origin.
  BoneData? get relativeSource {
    final result = SpineBindings.bindings.spine_transform_constraint_data_get_relative_source(_ptr);
    return result.address == 0 ? null : BoneData.fromPointer(result);
  }

  set relativeSource(BoneData? value) {
    SpineBindings.bindings
        .spine_transform_constraint_data_set_relative_source(_ptr, value?.boneDataNativePtr ?? Pointer.fromAddress(0));
  }

  /// When set, the constrained bones are set relative to this bone, see
  /// getLocalTarget(). Otherwise distance and direction are relative to each
  /// constrained bone's parent or the skeleton origin.
  BoneData? get relativeTarget {
    final result = SpineBindings.bindings.spine_transform_constraint_data_get_relative_target(_ptr);
    return result.address == 0 ? null : BoneData.fromPointer(result);
  }

  set relativeTarget(BoneData? value) {
    SpineBindings.bindings
        .spine_transform_constraint_data_set_relative_target(_ptr, value?.boneDataNativePtr ?? Pointer.fromAddress(0));
  }

  /// An offset added to the constrained bone rotation.
  double get offsetRotation {
    final result = SpineBindings.bindings.spine_transform_constraint_data_get_offset_rotation(_ptr);
    return result;
  }

  set offsetRotation(double value) {
    SpineBindings.bindings.spine_transform_constraint_data_set_offset_rotation(_ptr, value);
  }

  /// An offset added to the constrained bone X translation.
  double get offsetX {
    final result = SpineBindings.bindings.spine_transform_constraint_data_get_offset_x(_ptr);
    return result;
  }

  set offsetX(double value) {
    SpineBindings.bindings.spine_transform_constraint_data_set_offset_x(_ptr, value);
  }

  /// An offset added to the constrained bone Y translation.
  double get offsetY {
    final result = SpineBindings.bindings.spine_transform_constraint_data_get_offset_y(_ptr);
    return result;
  }

  set offsetY(double value) {
    SpineBindings.bindings.spine_transform_constraint_data_set_offset_y(_ptr, value);
  }

  /// An offset added to the constrained bone scaleX.
  double get offsetScaleX {
    final result = SpineBindings.bindings.spine_transform_constraint_data_get_offset_scale_x(_ptr);
    return result;
  }

  set offsetScaleX(double value) {
    SpineBindings.bindings.spine_transform_constraint_data_set_offset_scale_x(_ptr, value);
  }

  /// An offset added to the constrained bone scaleY.
  double get offsetScaleY {
    final result = SpineBindings.bindings.spine_transform_constraint_data_get_offset_scale_y(_ptr);
    return result;
  }

  set offsetScaleY(double value) {
    SpineBindings.bindings.spine_transform_constraint_data_set_offset_scale_y(_ptr, value);
  }

  /// An offset added to the constrained bone shearY.
  double get offsetShearY {
    final result = SpineBindings.bindings.spine_transform_constraint_data_get_offset_shear_y(_ptr);
    return result;
  }

  set offsetShearY(double value) {
    SpineBindings.bindings.spine_transform_constraint_data_set_offset_shear_y(_ptr, value);
  }

  /// Reads the source bone's local transform instead of its world transform.
  bool get localSource {
    final result = SpineBindings.bindings.spine_transform_constraint_data_get_local_source(_ptr);
    return result;
  }

  set localSource(bool value) {
    SpineBindings.bindings.spine_transform_constraint_data_set_local_source(_ptr, value);
  }

  /// Sets the constrained bones' local transforms instead of their world
  /// transforms.
  bool get localTarget {
    final result = SpineBindings.bindings.spine_transform_constraint_data_get_local_target(_ptr);
    return result;
  }

  set localTarget(bool value) {
    SpineBindings.bindings.spine_transform_constraint_data_set_local_target(_ptr, value);
  }

  /// Adds the source bone transform to the constrained bones instead of setting
  /// it absolutely.
  bool get additive {
    final result = SpineBindings.bindings.spine_transform_constraint_data_get_additive(_ptr);
    return result;
  }

  set additive(bool value) {
    SpineBindings.bindings.spine_transform_constraint_data_set_additive(_ptr, value);
  }

  /// Prevents constrained bones from exceeding the range defined by
  /// ToProperty::_offset and ToProperty::_max.
  bool get clamp {
    final result = SpineBindings.bindings.spine_transform_constraint_data_get_clamp(_ptr);
    return result;
  }

  set clamp(bool value) {
    SpineBindings.bindings.spine_transform_constraint_data_set_clamp(_ptr, value);
  }

  /// When clamped, a percentage (0-1) of half of each property's range, the
  /// distance from the limits where the value slows.
  double get softness {
    final result = SpineBindings.bindings.spine_transform_constraint_data_get_softness(_ptr);
    return result;
  }

  set softness(double value) {
    SpineBindings.bindings.spine_transform_constraint_data_set_softness(_ptr, value);
  }

  /// The mapping of transform properties to other transform properties.
  ArrayFromProperty get properties {
    final result = SpineBindings.bindings.spine_transform_constraint_data_get_properties(_ptr);
    return ArrayFromProperty.fromPointer(result);
  }

  /// Returns the angle wrapped to within 180 degrees of the center.
  static double wrap(double degrees, double center) {
    final result = SpineBindings.bindings.spine_transform_constraint_data_wrap(degrees, center);
    return result;
  }

  /// Sets out to the bone's world transform relative to another bone, so world
  /// FromProperty values and ToProperty values are relative to it.
  static void relative(
      Skeleton skeleton, BonePose bone, BonePose relative, bool local, double offsetX, double offsetY, BonePose out) {
    SpineBindings.bindings.spine_transform_constraint_data_relative(skeleton.skeletonNativePtr, bone.bonePoseNativePtr,
        relative.bonePoseNativePtr, local, offsetX, offsetY, out.bonePoseNativePtr);
  }

  /// Sets the bone's world transform from a pose relative to another bone, the
  /// inverse of relative().
  static void world(Skeleton skeleton, BonePose pose, BonePose relative, bool local, BonePose bone) {
    SpineBindings.bindings.spine_transform_constraint_data_world(
        skeleton.skeletonNativePtr, pose.bonePoseNativePtr, relative.bonePoseNativePtr, local, bone.bonePoseNativePtr);
  }

  int mapped() {
    final result = SpineBindings.bindings.spine_transform_constraint_data_mapped(_ptr);
    return result;
  }

  /// The setup pose that most animations are relative to.
  TransformConstraintPose get setupPose {
    final result = SpineBindings.bindings.spine_transform_constraint_data_get_setup_pose(_ptr);
    return TransformConstraintPose.fromPointer(result);
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_transform_constraint_data_rtti();
    return Rtti.fromPointer(result);
  }

  /// Sets the distance or direction of the bone from the origin.
  static void polar(Skeleton skeleton, BonePose bone, double value, bool local, bool relative, bool additive,
      double mix, bool distance) {
    SpineBindings.bindings.spine_transform_constraint_data_polar_2(
        skeleton.skeletonNativePtr, bone.bonePoseNativePtr, value, local, relative, additive, mix, distance);
  }
}
