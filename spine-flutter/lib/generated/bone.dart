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
import 'arrays.dart';
import 'bone_data.dart';
import 'bone_pose.dart';
import 'posed.dart';
import 'posed_active.dart';
import 'skeleton.dart';

/// A node in a skeleton's hierarchy with a transform that affects its children
/// and their attachments. A bone has a number of poses: - getData(): The setup
/// pose data. - getPose(): The unconstrained local pose. Set by animations and
/// application code. - getAppliedPose(): The local pose to use for rendering.
/// Possibly modified by constraints. - World transform: the local pose combined
/// with the parent world transform. Computed on a pose by
/// BonePose::updateWorldTransform(Skeleton) and
/// Skeleton::updateWorldTransform(Physics).
class Bone extends PosedActive implements Posed {
  final Pointer<spine_bone_wrapper> _ptr;

  Bone.fromPointer(this._ptr) : super.fromPointer(SpineBindings.bindings.spine_bone_cast_to_posed_active(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_bone
  Pointer<spine_bone_wrapper> get boneNativePtr => _ptr;

  @override
  Pointer<spine_posed_wrapper> get posedNativePtr => SpineBindings.bindings.spine_bone_cast_to_posed(_ptr);

  /// [parent] May be NULL.
  factory Bone(BoneData data, Bone? parent) {
    final ptr = SpineBindings.bindings
        .spine_bone_create(data.boneDataNativePtr, parent?.boneNativePtr ?? Pointer.fromAddress(0));
    return Bone.fromPointer(ptr);
  }

  /// Copy constructor. Does not copy the child bones.
  factory Bone.from(Bone bone, Bone? parent) {
    final ptr =
        SpineBindings.bindings.spine_bone_create2(bone.boneNativePtr, parent?.boneNativePtr ?? Pointer.fromAddress(0));
    return Bone.fromPointer(ptr);
  }

  @override
  void dispose() {
    SpineBindings.bindings.spine_bone_dispose(_ptr);
  }

  Rtti get rtti {
    final result = SpineBindings.bindings.spine_bone_get_rtti(_ptr);
    return Rtti.fromPointer(result);
  }

  /// The parent bone, or null if this is the root bone.
  Bone? get parent {
    final result = SpineBindings.bindings.spine_bone_get_parent(_ptr);
    return result.address == 0 ? null : Bone.fromPointer(result);
  }

  /// The immediate children of this bone.
  ArrayBone get children {
    final result = SpineBindings.bindings.spine_bone_get_children(_ptr);
    return ArrayBone.fromPointer(result);
  }

  static bool isYDown() {
    final result = SpineBindings.bindings.spine_bone_is_y_down();
    return result;
  }

  static void setYDown(bool value) {
    SpineBindings.bindings.spine_bone_set_y_down(value);
  }

  @override
  void resetConstrained(Skeleton skeleton) {
    SpineBindings.bindings.spine_bone_reset_constrained(_ptr, skeleton.skeletonNativePtr);
  }

  /// Returns the constrained pose after calling BonePose::modifyLocal(Skeleton
  /// & ).
  BonePose modifyLocal(Skeleton skeleton) {
    final result = SpineBindings.bindings.spine_bone_modify_local(_ptr, skeleton.skeletonNativePtr);
    return BonePose.fromPointer(result);
  }

  /// The setup pose data. May be shared with multiple instances.
  BoneData get data {
    final result = SpineBindings.bindings.spine_bone_get_data(_ptr);
    return BoneData.fromPointer(result);
  }

  /// The unconstrained pose for this object, set by animations and application
  /// code.
  BonePose get pose {
    final result = SpineBindings.bindings.spine_bone_get_pose(_ptr);
    return BonePose.fromPointer(result);
  }

  /// The pose to use for rendering. If no constraints modified this pose during
  /// the last Skeleton::updateWorldTransform(Physics), this is the same as
  /// getPose(). Otherwise it is a copy of getPose() modified by constraints.
  /// Which pose is applied can change each time the world transform is updated,
  /// so the applied pose should not be kept across updates.
  BonePose get appliedPose {
    final result = SpineBindings.bindings.spine_bone_get_applied_pose(_ptr);
    return BonePose.fromPointer(result);
  }

  /// Returns the constrained pose for a constraint to modify. The first time
  /// this is called after Skeleton::updateWorldTransform(Physics), the
  /// unconstrained pose is copied to the constrained pose, which becomes the
  /// applied pose.
  BonePose constrain(Skeleton skeleton) {
    final result = SpineBindings.bindings.spine_bone_constrain(_ptr, skeleton.skeletonNativePtr);
    return BonePose.fromPointer(result);
  }

  /// Sets the applied pose to the unconstrained pose.
  @override
  void unconstrained() {
    SpineBindings.bindings.spine_bone_unconstrained(_ptr);
  }

  /// Sets the unconstrained pose to the setup pose.
  @override
  void setupPose() {
    SpineBindings.bindings.spine_bone_setup_pose(_ptr);
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_bone_rtti();
    return Rtti.fromPointer(result);
  }
}
