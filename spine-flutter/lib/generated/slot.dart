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
import 'bone.dart';
import 'posed.dart';
import 'skeleton.dart';
import 'slot_data.dart';
import 'slot_pose.dart';

/// Organizes attachments for Skeleton drawOrder purposes and provide a place to
/// store state for an attachment.
///
/// State cannot be stored in an attachment itself because attachments are
/// stateless and may be shared across multiple skeletons.
class Slot implements Posed {
  final Pointer<spine_slot_wrapper> _ptr;

  Slot.fromPointer(this._ptr);

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_slot
  Pointer<spine_slot_wrapper> get slotNativePtr => _ptr;

  @override
  Pointer<spine_posed_wrapper> get posedNativePtr => SpineBindings.bindings.spine_slot_cast_to_posed(_ptr);

  factory Slot(SlotData data, Skeleton skeleton) {
    final ptr = SpineBindings.bindings.spine_slot_create(data.slotDataNativePtr, skeleton.skeletonNativePtr);
    return Slot.fromPointer(ptr);
  }

  /// Copy constructor.
  factory Slot.from(Slot slot, Bone bone, Skeleton skeleton) {
    final ptr =
        SpineBindings.bindings.spine_slot_create2(slot.slotNativePtr, bone.boneNativePtr, skeleton.skeletonNativePtr);
    return Slot.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_slot_dispose(_ptr);
  }

  /// The bone this slot belongs to.
  Bone get bone {
    final result = SpineBindings.bindings.spine_slot_get_bone(_ptr);
    return Bone.fromPointer(result);
  }

  /// True if the slot's attachment isn't drawn because the applied blend mode
  /// of the slot, or of a group the attachment is in, is BlendMode_Hidden. The
  /// groups are the attachment's own (Attachment::hasGroups()), else the slot's
  /// (SlotData::getGroups()).
  bool get isHidden {
    final result = SpineBindings.bindings.spine_slot_is_hidden(_ptr);
    return result;
  }

  @override
  void setupPose() {
    SpineBindings.bindings.spine_slot_setup_pose(_ptr);
  }

  @override
  void resetConstrained(Skeleton skeleton) {
    SpineBindings.bindings.spine_slot_reset_constrained(_ptr, skeleton.skeletonNativePtr);
  }

  /// The setup pose data. May be shared with multiple instances.
  SlotData get data {
    final result = SpineBindings.bindings.spine_slot_get_data(_ptr);
    return SlotData.fromPointer(result);
  }

  /// The unconstrained pose for this object, set by animations and application
  /// code.
  SlotPose get pose {
    final result = SpineBindings.bindings.spine_slot_get_pose(_ptr);
    return SlotPose.fromPointer(result);
  }

  /// The pose to use for rendering. If no constraints modified this pose during
  /// the last Skeleton::updateWorldTransform(Physics), this is the same as
  /// getPose(). Otherwise it is a copy of getPose() modified by constraints.
  /// Which pose is applied can change each time the world transform is updated,
  /// so the applied pose should not be kept across updates.
  SlotPose get appliedPose {
    final result = SpineBindings.bindings.spine_slot_get_applied_pose(_ptr);
    return SlotPose.fromPointer(result);
  }

  /// Returns the constrained pose for a constraint to modify. The first time
  /// this is called after Skeleton::updateWorldTransform(Physics), the
  /// unconstrained pose is copied to the constrained pose, which becomes the
  /// applied pose.
  SlotPose constrain(Skeleton skeleton) {
    final result = SpineBindings.bindings.spine_slot_constrain(_ptr, skeleton.skeletonNativePtr);
    return SlotPose.fromPointer(result);
  }

  /// Sets the applied pose to the unconstrained pose.
  @override
  void unconstrained() {
    SpineBindings.bindings.spine_slot_unconstrained(_ptr);
  }
}
