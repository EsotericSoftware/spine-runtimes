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
import 'arrays.dart';
import 'bone_local.dart';
import 'skeleton.dart';

/// The applied local pose and world transform for a bone. This is the bone's
/// unconstrained pose with constraints applied and the world transform computed
/// by Skeleton::updateWorldTransform(Physics) and
/// updateWorldTransform(Skeleton).
///
/// If the world transform is changed, call updateLocalTransform(Skeleton)
/// before using the local transform. The local transform may be needed by other
/// code (eg to apply another constraint).
///
/// After changing the world transform, call updateWorldTransform(Skeleton) on
/// every descendant bone. It may be more convenient to modify the local
/// transform instead, then call Skeleton::updateWorldTransform(Physics) to
/// update the world transforms for all bones and apply constraints.
class BonePose extends BoneLocal {
  final Pointer<spine_bone_pose_wrapper> _ptr;

  BonePose.fromPointer(this._ptr) : super.fromPointer(SpineBindings.bindings.spine_bone_pose_cast_to_bone_local(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_bone_pose
  Pointer<spine_bone_pose_wrapper> get bonePoseNativePtr => _ptr;

  factory BonePose() {
    final ptr = SpineBindings.bindings.spine_bone_pose_create();
    return BonePose.fromPointer(ptr);
  }

  @override
  void dispose() {
    SpineBindings.bindings.spine_bone_pose_dispose(_ptr);
  }

  /// Called by Skeleton::updateCache() to compute the world transform, if
  /// needed. Computes the world transform if it is not current, first computing
  /// parent world transforms as needed. Must be called on the applied pose
  /// before reading world values during
  /// Skeleton::updateWorldTransform(Physics), eg by constraints.
  void validateWorldTransform(Skeleton skeleton) {
    SpineBindings.bindings.spine_bone_pose_validate_world_transform(_ptr, skeleton.skeletonNativePtr);
  }

  /// Computes the world transform using the parent bone's world transform and
  /// this applied local pose. Child bones are not updated.
  ///
  /// See World transforms in the Spine Runtimes Guide.
  void updateWorldTransform(Skeleton skeleton) {
    SpineBindings.bindings.spine_bone_pose_update_world_transform(_ptr, skeleton.skeletonNativePtr);
  }

  /// Computes the local transform values from the world transform.
  ///
  /// Some information is ambiguous in the world transform, such as -1,-1 scale
  /// versus 180 rotation. The local transform after calling this method is
  /// equivalent to the local transform used to compute the world transform, but
  /// may not be identical.
  void updateLocalTransform(Skeleton skeleton) {
    SpineBindings.bindings.spine_bone_pose_update_local_transform(_ptr, skeleton.skeletonNativePtr);
  }

  /// If the world transform has been modified by constraints and the local
  /// transform no longer matches, updateLocalTransform() is called. Call this
  /// after Skeleton::updateWorldTransform(Physics) before using the applied
  /// local transform.
  void validateLocalTransform(Skeleton skeleton) {
    SpineBindings.bindings.spine_bone_pose_validate_local_transform(_ptr, skeleton.skeletonNativePtr);
  }

  /// Validates the local transform and marks the world transform of this bone
  /// and its descendants as not current. Must be called on the applied pose
  /// before modifying local values during
  /// Skeleton::updateWorldTransform(Physics).
  void modifyLocal(Skeleton skeleton) {
    SpineBindings.bindings.spine_bone_pose_modify_local(_ptr, skeleton.skeletonNativePtr);
  }

  /// Computes stale bones between bones whose world values were written after
  /// modifyWorld(Skeleton & , Array <Bone *> & , size_t).
  static void validateParents(Skeleton skeleton, ArrayBone bones, int count) {
    SpineBindings.bindings.spine_bone_pose_validate_parents(skeleton.skeletonNativePtr, bones.nativePtr.cast(), count);
  }

  /// The world transform [a b][c d] x-axis x component.
  double get a {
    final result = SpineBindings.bindings.spine_bone_pose_get_a(_ptr);
    return result;
  }

  set a(double value) {
    SpineBindings.bindings.spine_bone_pose_set_a(_ptr, value);
  }

  /// The world transform [a b][c d] y-axis x component.
  double get b {
    final result = SpineBindings.bindings.spine_bone_pose_get_b(_ptr);
    return result;
  }

  set b(double value) {
    SpineBindings.bindings.spine_bone_pose_set_b(_ptr, value);
  }

  /// The world transform [a b][c d] x-axis y component.
  double get c {
    final result = SpineBindings.bindings.spine_bone_pose_get_c(_ptr);
    return result;
  }

  set c(double value) {
    SpineBindings.bindings.spine_bone_pose_set_c(_ptr, value);
  }

  /// The world transform [a b][c d] y-axis y component.
  double get d {
    final result = SpineBindings.bindings.spine_bone_pose_get_d(_ptr);
    return result;
  }

  set d(double value) {
    SpineBindings.bindings.spine_bone_pose_set_d(_ptr, value);
  }

  /// The world X position.
  double get worldX {
    final result = SpineBindings.bindings.spine_bone_pose_get_world_x(_ptr);
    return result;
  }

  set worldX(double value) {
    SpineBindings.bindings.spine_bone_pose_set_world_x(_ptr, value);
  }

  /// The world Y position.
  double get worldY {
    final result = SpineBindings.bindings.spine_bone_pose_get_world_y(_ptr);
    return result;
  }

  set worldY(double value) {
    SpineBindings.bindings.spine_bone_pose_set_world_y(_ptr, value);
  }

  /// The world rotation for the X axis, calculated using a and c. This is the
  /// direction the bone is pointing.
  double get worldRotationX {
    final result = SpineBindings.bindings.spine_bone_pose_get_world_rotation_x(_ptr);
    return result;
  }

  /// The world rotation for the Y axis, calculated using b and d.
  double get worldRotationY {
    final result = SpineBindings.bindings.spine_bone_pose_get_world_rotation_y(_ptr);
    return result;
  }

  /// The magnitude (always positive) of the world scale X, calculated using a
  /// and c.
  double get worldScaleX {
    final result = SpineBindings.bindings.spine_bone_pose_get_world_scale_x(_ptr);
    return result;
  }

  /// The magnitude (always positive) of the world scale Y, calculated using b
  /// and d.
  double get worldScaleY {
    final result = SpineBindings.bindings.spine_bone_pose_get_world_scale_y(_ptr);
    return result;
  }

  /// Transforms a world rotation to a local rotation.
  double worldToLocalRotation(double worldRotation) {
    final result = SpineBindings.bindings.spine_bone_pose_world_to_local_rotation(_ptr, worldRotation);
    return result;
  }

  /// Transforms a local rotation to a world rotation.
  double localToWorldRotation(double localRotation) {
    final result = SpineBindings.bindings.spine_bone_pose_local_to_world_rotation(_ptr, localRotation);
    return result;
  }

  /// Rotates the world transform the specified amount.
  void rotateWorld(double degrees) {
    SpineBindings.bindings.spine_bone_pose_rotate_world(_ptr, degrees);
  }

  /// Validates the parent world transform, marks the local transform stale and
  /// the world transforms of descendants as not current. Must be called on the
  /// applied pose before modifying world values during
  /// Skeleton::updateWorldTransform(Physics).
  void modifyWorld(Skeleton skeleton) {
    SpineBindings.bindings.spine_bone_pose_modify_world_1(_ptr, skeleton.skeletonNativePtr);
  }

  /// modifyWorld(Skeleton & ) for bones that may be descendants of each other,
  /// so a bone's new world transform isn't reset by an ancestor's. Call
  /// validateParents() after the world values were written.
  static void modifyWorld2(Skeleton skeleton, ArrayBone bones, int count) {
    SpineBindings.bindings.spine_bone_pose_modify_world_2(skeleton.skeletonNativePtr, bones.nativePtr.cast(), count);
  }
}
