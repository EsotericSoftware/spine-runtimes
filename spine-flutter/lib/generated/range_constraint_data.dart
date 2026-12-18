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
import 'constraint.dart';
import 'constraint_data.dart';
import 'ik_constraint.dart';
import 'path_constraint.dart';
import 'physics_constraint.dart';
import 'posed_data.dart';
import 'range_constraint.dart';
import 'range_constraint_pose.dart';
import 'skeleton.dart';
import 'slider.dart';
import 'transform_constraint.dart';

/// Stores the setup pose for a RangeConstraint.
class RangeConstraintData extends PosedData implements ConstraintData {
  final Pointer<spine_range_constraint_data_wrapper> _ptr;

  RangeConstraintData.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_range_constraint_data_cast_to_posed_data(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_range_constraint_data
  Pointer<spine_range_constraint_data_wrapper> get rangeConstraintDataNativePtr => _ptr;

  @override
  Pointer<spine_constraint_data_wrapper> get constraintDataNativePtr =>
      SpineBindings.bindings.spine_range_constraint_data_cast_to_constraint_data(_ptr);

  factory RangeConstraintData(String name) {
    final ptr = SpineBindings.bindings.spine_range_constraint_data_create(name.toNativeUtf8().cast<Char>());
    return RangeConstraintData.fromPointer(ptr);
  }

  @override
  void dispose() {
    SpineBindings.bindings.spine_range_constraint_data_dispose(_ptr);
  }

  @override
  Rtti get rtti {
    final result = SpineBindings.bindings.spine_range_constraint_data_get_rtti(_ptr);
    return Rtti.fromPointer(result);
  }

  @override
  Constraint createMethod(Skeleton skeleton) {
    final result = SpineBindings.bindings.spine_range_constraint_data_create_method(_ptr, skeleton.skeletonNativePtr);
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

  /// The bones that will be limited by this range constraint.
  ArrayBoneData get bones {
    final result = SpineBindings.bindings.spine_range_constraint_data_get_bones(_ptr);
    return ArrayBoneData.fromPointer(result);
  }

  /// When set, the constrained bones are limited relative to this bone, see
  /// getLocal(). Otherwise distance and direction are relative to each
  /// constrained bone's parent or the skeleton origin.
  BoneData? get relative {
    final result = SpineBindings.bindings.spine_range_constraint_data_get_relative(_ptr);
    return result.address == 0 ? null : BoneData.fromPointer(result);
  }

  set relative(BoneData? value) {
    SpineBindings.bindings
        .spine_range_constraint_data_set_relative(_ptr, value?.boneDataNativePtr ?? Pointer.fromAddress(0));
  }

  /// Limits the constrained bones' local transforms instead of their world
  /// transforms.
  bool get local {
    final result = SpineBindings.bindings.spine_range_constraint_data_get_local(_ptr);
    return result;
  }

  set local(bool value) {
    SpineBindings.bindings.spine_range_constraint_data_set_local(_ptr, value);
  }

  /// The limited properties. Each has a minimum and maximum in the
  /// RangeConstraintPose::getLimits().
  ArrayRangeProperty get properties {
    final result = SpineBindings.bindings.spine_range_constraint_data_get_properties(_ptr);
    return ArrayRangeProperty.fromPointer(result);
  }

  /// The setup pose that most animations are relative to.
  RangeConstraintPose get setupPose {
    final result = SpineBindings.bindings.spine_range_constraint_data_get_setup_pose(_ptr);
    return RangeConstraintPose.fromPointer(result);
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_range_constraint_data_rtti();
    return Rtti.fromPointer(result);
  }
}
