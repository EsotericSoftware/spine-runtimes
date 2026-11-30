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
import 'spine_dart_bindings_generated.dart';
import '../spine_bindings.dart';
import 'rtti.dart';
import 'constraint.dart';
import 'physics.dart';
import 'posed.dart';
import 'posed_active.dart';
import 'skeleton.dart';
import 'transform_constraint_data.dart';
import 'transform_constraint_pose.dart';

/// Non-exported base class that inherits from the template
abstract class TransformConstraintBase extends PosedActive implements Posed, Constraint {
  final Pointer<spine_transform_constraint_base_wrapper> _ptr;

  TransformConstraintBase.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_transform_constraint_base_cast_to_posed_active(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  @override
  TransformConstraintData get data {
    final result = SpineBindings.bindings.spine_transform_constraint_base_get_data(_ptr);
    return TransformConstraintData.fromPointer(result);
  }

  /// The unconstrained pose for this object, set by animations and application
  /// code.
  TransformConstraintPose get pose {
    final result = SpineBindings.bindings.spine_transform_constraint_base_get_pose(_ptr);
    return TransformConstraintPose.fromPointer(result);
  }

  /// The pose to use for rendering. If no constraints modify this pose, this is
  /// the same as getPose(). Otherwise it is a copy of getPose() modified by
  /// constraints.
  TransformConstraintPose get appliedPose {
    final result = SpineBindings.bindings.spine_transform_constraint_base_get_applied_pose(_ptr);
    return TransformConstraintPose.fromPointer(result);
  }

  /// Sets the constrained pose to the unconstrained pose, as a starting point
  /// for constraints to be applied.
  @override
  void resetConstrained() {
    SpineBindings.bindings.spine_transform_constraint_base_reset_constrained(_ptr);
  }

  /// Sets the applied pose to the constrained pose, in anticipation of the
  /// applied pose being modified by constraints.
  @override
  void constrained() {
    SpineBindings.bindings.spine_transform_constraint_base_constrained(_ptr);
  }

  @override
  bool get isPoseEqualToApplied {
    final result = SpineBindings.bindings.spine_transform_constraint_base_is_pose_equal_to_applied(_ptr);
    return result;
  }

  @override
  Rtti get rtti {
    final result = SpineBindings.bindings.spine_transform_constraint_base_get_rtti(_ptr);
    return Rtti.fromPointer(result);
  }

  @override
  void sort(Skeleton skeleton) {
    SpineBindings.bindings.spine_transform_constraint_base_sort(_ptr, skeleton.nativePtr.cast());
  }

  @override
  bool get isSourceActive {
    final result = SpineBindings.bindings.spine_transform_constraint_base_is_source_active(_ptr);
    return result;
  }

  /// Inherited from Update
  @override
  void update(Skeleton skeleton, Physics physics) {
    SpineBindings.bindings.spine_transform_constraint_base_update(_ptr, skeleton.nativePtr.cast(), physics.value);
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_transform_constraint_base_rtti();
    return Rtti.fromPointer(result);
  }
}
