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
import 'group_data.dart';
import 'group_pose.dart';
import 'posed.dart';
import 'skeleton.dart';

/// Configures slot/attachment render effects.
class Group implements Posed {
  final Pointer<spine_group_wrapper> _ptr;

  Group.fromPointer(this._ptr);

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_group
  Pointer<spine_group_wrapper> get groupNativePtr => _ptr;

  @override
  Pointer<spine_posed_wrapper> get posedNativePtr => SpineBindings.bindings.spine_group_cast_to_posed(_ptr);

  factory Group(GroupData data) {
    final ptr = SpineBindings.bindings.spine_group_create(data.groupDataNativePtr);
    return Group.fromPointer(ptr);
  }

  /// Copy constructor.
  factory Group.from(Group group) {
    final ptr = SpineBindings.bindings.spine_group_create2(group.groupNativePtr);
    return Group.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_group_dispose(_ptr);
  }

  Rtti get rtti {
    final result = SpineBindings.bindings.spine_group_get_rtti(_ptr);
    return Rtti.fromPointer(result);
  }

  /// The setup pose data. May be shared with multiple instances.
  GroupData get data {
    final result = SpineBindings.bindings.spine_group_get_data(_ptr);
    return GroupData.fromPointer(result);
  }

  /// The unconstrained pose for this object, set by animations and application
  /// code.
  GroupPose get pose {
    final result = SpineBindings.bindings.spine_group_get_pose(_ptr);
    return GroupPose.fromPointer(result);
  }

  /// The pose to use for rendering. If no constraints modified this pose during
  /// the last Skeleton::updateWorldTransform(Physics), this is the same as
  /// getPose(). Otherwise it is a copy of getPose() modified by constraints.
  /// Which pose is applied can change each time the world transform is updated,
  /// so the applied pose should not be kept across updates.
  GroupPose get appliedPose {
    final result = SpineBindings.bindings.spine_group_get_applied_pose(_ptr);
    return GroupPose.fromPointer(result);
  }

  /// Returns the constrained pose for a constraint to modify. The first time
  /// this is called after Skeleton::updateWorldTransform(Physics), the
  /// unconstrained pose is copied to the constrained pose, which becomes the
  /// applied pose.
  GroupPose constrain(Skeleton skeleton) {
    final result = SpineBindings.bindings.spine_group_constrain(_ptr, skeleton.skeletonNativePtr);
    return GroupPose.fromPointer(result);
  }

  /// Copies the unconstrained pose to the constrained pose.
  @override
  void resetConstrained(Skeleton skeleton) {
    SpineBindings.bindings.spine_group_reset_constrained(_ptr, skeleton.skeletonNativePtr);
  }

  /// Sets the applied pose to the unconstrained pose.
  @override
  void unconstrained() {
    SpineBindings.bindings.spine_group_unconstrained(_ptr);
  }

  /// Sets the unconstrained pose to the setup pose.
  @override
  void setupPose() {
    SpineBindings.bindings.spine_group_setup_pose(_ptr);
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_group_rtti();
    return Rtti.fromPointer(result);
  }
}
