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
import 'bone.dart';
import 'physics_constraint_base.dart';
import 'physics_constraint_data.dart';
import 'skeleton.dart';

/// PhysicsConstraint wrapper
class PhysicsConstraint extends PhysicsConstraintBase {
  final Pointer<spine_physics_constraint_wrapper> _ptr;

  PhysicsConstraint.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_physics_constraint_cast_to_physics_constraint_base(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_physics_constraint
  Pointer<spine_physics_constraint_wrapper> get physicsConstraintNativePtr => _ptr;

  factory PhysicsConstraint(PhysicsConstraintData data, Skeleton skeleton) {
    final ptr = SpineBindings.bindings
        .spine_physics_constraint_create(data.physicsConstraintDataNativePtr, skeleton.skeletonNativePtr);
    return PhysicsConstraint.fromPointer(ptr);
  }

  @override
  void dispose() {
    SpineBindings.bindings.spine_physics_constraint_dispose(_ptr);
  }

  /// Resets all physics state that was the result of previous movement. Use
  /// this after moving a bone to prevent physics from reacting to the movement.
  void reset(Skeleton skeleton) {
    SpineBindings.bindings.spine_physics_constraint_reset(_ptr, skeleton.skeletonNativePtr);
  }

  /// Translates the physics constraint so the next apply() forces are applied
  /// as if the bone moved an additional amount in world space.
  void translate(double x, double y) {
    SpineBindings.bindings.spine_physics_constraint_translate(_ptr, x, y);
  }

  /// Rotates the physics constraint so the next apply() forces are applied as
  /// if the bone rotated around the specified point in world space.
  void rotate(double x, double y, double degrees) {
    SpineBindings.bindings.spine_physics_constraint_rotate(_ptr, x, y, degrees);
  }

  /// The bone constrained by this physics constraint.
  Bone get bone {
    final result = SpineBindings.bindings.spine_physics_constraint_get_bone(_ptr);
    return Bone.fromPointer(result);
  }

  set bone(Bone value) {
    SpineBindings.bindings.spine_physics_constraint_set_bone(_ptr, value.boneNativePtr);
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_physics_constraint_rtti();
    return Rtti.fromPointer(result);
  }
}
