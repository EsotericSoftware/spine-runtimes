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
import 'constraint.dart';
import 'ik_constraint.dart';
import 'path_constraint.dart';
import 'physics.dart';
import 'physics_constraint.dart';
import 'physics_constraint_data.dart';
import 'physics_constraint_pose.dart';
import 'posed.dart';
import 'posed_active.dart';
import 'range_constraint.dart';
import 'skeleton.dart';
import 'slider.dart';
import 'transform_constraint.dart';

/// Applies physics to a bone.
///
/// See https://esotericsoftware.com/spine-physics-constraints Physics
/// constraints in the Spine User Guide. Non-exported base class that inherits
/// from the template
abstract class PhysicsConstraintBase extends PosedActive implements Posed, Constraint {
  final Pointer<spine_physics_constraint_base_wrapper> _ptr;

  PhysicsConstraintBase.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_physics_constraint_base_cast_to_posed_active(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_physics_constraint_base
  Pointer<spine_physics_constraint_base_wrapper> get physicsConstraintBaseNativePtr => _ptr;

  @override
  Pointer<spine_constraint_wrapper> get constraintNativePtr =>
      SpineBindings.bindings.spine_physics_constraint_base_cast_to_constraint(_ptr);

  @override
  Pointer<spine_posed_wrapper> get posedNativePtr =>
      SpineBindings.bindings.spine_physics_constraint_base_cast_to_posed(_ptr);

  @override
  PhysicsConstraintData get data {
    final result = SpineBindings.bindings.spine_physics_constraint_base_get_data(_ptr);
    return PhysicsConstraintData.fromPointer(result);
  }

  @override
  void setupPose() {
    SpineBindings.bindings.spine_physics_constraint_base_setup_pose(_ptr);
  }

  /// The unconstrained pose for this object, set by animations and application
  /// code.
  PhysicsConstraintPose get pose {
    final result = SpineBindings.bindings.spine_physics_constraint_base_get_pose(_ptr);
    return PhysicsConstraintPose.fromPointer(result);
  }

  /// The pose to use for rendering. If no constraints modified this pose during
  /// the last Skeleton::updateWorldTransform(Physics), this is the same as
  /// getPose(). Otherwise it is a copy of getPose() modified by constraints.
  /// Which pose is applied can change each time the world transform is updated,
  /// so the applied pose should not be kept across updates.
  PhysicsConstraintPose get appliedPose {
    final result = SpineBindings.bindings.spine_physics_constraint_base_get_applied_pose(_ptr);
    return PhysicsConstraintPose.fromPointer(result);
  }

  /// Returns the constrained pose for a constraint to modify. The first time
  /// this is called after Skeleton::updateWorldTransform(Physics), the
  /// unconstrained pose is copied to the constrained pose, which becomes the
  /// applied pose.
  PhysicsConstraintPose constrain(Skeleton skeleton) {
    final result = SpineBindings.bindings.spine_physics_constraint_base_constrain(_ptr, skeleton.skeletonNativePtr);
    return PhysicsConstraintPose.fromPointer(result);
  }

  /// Copies the unconstrained pose to the constrained pose.
  @override
  void resetConstrained(Skeleton skeleton) {
    SpineBindings.bindings.spine_physics_constraint_base_reset_constrained(_ptr, skeleton.skeletonNativePtr);
  }

  /// Sets the applied pose to the unconstrained pose.
  @override
  void unconstrained() {
    SpineBindings.bindings.spine_physics_constraint_base_unconstrained(_ptr);
  }

  @override
  Rtti get rtti {
    final result = SpineBindings.bindings.spine_physics_constraint_base_get_rtti(_ptr);
    return Rtti.fromPointer(result);
  }

  /// Applies the constraint.
  ///
  /// [physics] Determines how physics and other non-deterministic updates are applied.
  @override
  void apply(Skeleton skeleton, Physics physics) {
    SpineBindings.bindings.spine_physics_constraint_base_apply(_ptr, skeleton.skeletonNativePtr, physics.value);
  }

  /// Returns false when a bone or slot the constraint reads is inactive, in
  /// which case the constraint isn't applied.
  @override
  bool get isSourceActive {
    final result = SpineBindings.bindings.spine_physics_constraint_base_is_source_active(_ptr);
    return result;
  }

  /// Returns a copy of this constraint for the specified skeleton, which must
  /// be a copy of this constraint's skeleton.
  @override
  Constraint copy(Skeleton skeleton) {
    final result = SpineBindings.bindings.spine_physics_constraint_base_copy(_ptr, skeleton.skeletonNativePtr);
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

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_physics_constraint_base_rtti();
    return Rtti.fromPointer(result);
  }
}
