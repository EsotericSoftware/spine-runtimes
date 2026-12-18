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
import 'group_pose.dart';
import 'posed_data.dart';
import 'slot_data.dart';

/// Stores the setup pose for a Group.
class GroupData extends PosedData {
  final Pointer<spine_group_data_wrapper> _ptr;

  GroupData.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_group_data_cast_to_posed_data(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_group_data
  Pointer<spine_group_data_wrapper> get groupDataNativePtr => _ptr;

  factory GroupData(int index, String name) {
    final ptr = SpineBindings.bindings.spine_group_data_create(index, name.toNativeUtf8().cast<Char>());
    return GroupData.fromPointer(ptr);
  }

  @override
  void dispose() {
    SpineBindings.bindings.spine_group_data_dispose(_ptr);
  }

  /// The SkeletonData::getGroups() and Skeleton::getGroups() index of this
  /// group.
  int get index {
    final result = SpineBindings.bindings.spine_group_data_get_index(_ptr);
    return result;
  }

  /// The slot used as this group's clip source, or NULL if clipping is disabled
  /// or getClipGroup() is the source. The slot's attachment is also drawn
  /// unless it is hidden (Slot::isHidden()).
  SlotData? get clipSlot {
    final result = SpineBindings.bindings.spine_group_data_get_clip_slot(_ptr);
    return result.address == 0 ? null : SlotData.fromPointer(result);
  }

  /// Also clears the clip group.
  set clipSlot(SlotData? value) {
    SpineBindings.bindings.spine_group_data_set_clip_slot(_ptr, value?.slotDataNativePtr ?? Pointer.fromAddress(0));
  }

  /// The group used as this group's clip source, or NULL if clipping is
  /// disabled or getClipSlot() is the source. The source is all slots or
  /// attachments in the clip group. Members are also drawn unless they are
  /// hidden (Slot::isHidden()), eg by the clip group's blend mode.
  GroupData? get clipGroup {
    final result = SpineBindings.bindings.spine_group_data_get_clip_group(_ptr);
    return result.address == 0 ? null : GroupData.fromPointer(result);
  }

  /// Also clears the clip slot.
  set clipGroup(GroupData? value) {
    SpineBindings.bindings.spine_group_data_set_clip_group(_ptr, value?.groupDataNativePtr ?? Pointer.fromAddress(0));
  }

  /// When true, the group's slots are rendered to a buffer and combined so
  /// tinting, opacity, and clipping apply to the group as a whole. The buffer
  /// is drawn with the GroupPose blend mode.
  bool get combine {
    final result = SpineBindings.bindings.spine_group_data_get_combine(_ptr);
    return result;
  }

  set combine(bool value) {
    SpineBindings.bindings.spine_group_data_set_combine(_ptr, value);
  }

  /// When true, pixels outside the clip source are kept instead of pixels
  /// inside it.
  bool get clipInverse {
    final result = SpineBindings.bindings.spine_group_data_get_clip_inverse(_ptr);
    return result;
  }

  set clipInverse(bool value) {
    SpineBindings.bindings.spine_group_data_set_clip_inverse(_ptr, value);
  }

  /// When true, the clip source's luminance is the coverage instead of its
  /// alpha.
  bool get clipLuminance {
    final result = SpineBindings.bindings.spine_group_data_get_clip_luminance(_ptr);
    return result;
  }

  set clipLuminance(bool value) {
    SpineBindings.bindings.spine_group_data_set_clip_luminance(_ptr, value);
  }

  /// False if the group was hidden in Spine and nonessential data was exported.
  /// Does not affect runtime rendering.
  bool get visible {
    final result = SpineBindings.bindings.spine_group_data_get_visible(_ptr);
    return result;
  }

  set visible(bool value) {
    SpineBindings.bindings.spine_group_data_set_visible(_ptr, value);
  }

  /// The setup pose that most animations are relative to.
  GroupPose get setupPose {
    final result = SpineBindings.bindings.spine_group_data_get_setup_pose(_ptr);
    return GroupPose.fromPointer(result);
  }
}
