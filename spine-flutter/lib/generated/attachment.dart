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
import 'bounding_box_attachment.dart';
import 'clipping_attachment.dart';
import 'mesh_attachment.dart';
import 'path_attachment.dart';
import 'point_attachment.dart';
import 'region_attachment.dart';
import 'scissor_attachment.dart';
import 'shape_attachment.dart';

/// The base class for all attachments. Multiple Skeleton instances, slots, or
/// skins can use the same attachments.
abstract class Attachment {
  final Pointer<spine_attachment_wrapper> _ptr;

  Attachment.fromPointer(this._ptr);

  /// Get the native pointer for FFI calls
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_attachment
  Pointer<spine_attachment_wrapper> get attachmentNativePtr => _ptr;

  Rtti get rtti {
    final result = SpineBindings.bindings.spine_attachment_get_rtti(_ptr);
    return Rtti.fromPointer(result);
  }

  /// Ordered group memberships, outer to inner. Only used if hasGroups() is
  /// true, else the attachment inherits the slot's groups.
  ArrayGroupData get groups {
    final result = SpineBindings.bindings.spine_attachment_get_groups(_ptr);
    return ArrayGroupData.fromPointer(result);
  }

  /// False means the attachment inherits its slot's groups. True with an empty
  /// array means no group memberships.
  bool get hasGroups {
    final result = SpineBindings.bindings.spine_attachment_has_groups(_ptr);
    return result;
  }

  set groups(ArrayGroupData value) {
    SpineBindings.bindings.spine_attachment_set_groups(_ptr, value.nativePtr.cast());
  }

  void clearGroups() {
    SpineBindings.bindings.spine_attachment_clear_groups(_ptr);
  }

  String get name {
    final result = SpineBindings.bindings.spine_attachment_get_name(_ptr);
    return result.cast<Utf8>().toDartString();
  }

  /// Returns a unique ID for this attachment.
  int get id {
    final result = SpineBindings.bindings.spine_attachment_get_id(_ptr);
    return result;
  }

  Attachment copy() {
    final result = SpineBindings.bindings.spine_attachment_copy(_ptr);
    final rtti = SpineBindings.bindings.spine_attachment_get_rtti(result);
    final className = SpineBindings.bindings.spine_rtti_get_class_name(rtti).cast<Utf8>().toDartString();
    switch (className) {
      case 'BoundingBoxAttachment':
        final castedPtr = SpineBindings.bindings.spine_attachment_cast_to_bounding_box_attachment(result);
        return BoundingBoxAttachment.fromPointer(castedPtr);
      case 'ClippingAttachment':
        final castedPtr = SpineBindings.bindings.spine_attachment_cast_to_clipping_attachment(result);
        return ClippingAttachment.fromPointer(castedPtr);
      case 'MeshAttachment':
        final castedPtr = SpineBindings.bindings.spine_attachment_cast_to_mesh_attachment(result);
        return MeshAttachment.fromPointer(castedPtr);
      case 'PathAttachment':
        final castedPtr = SpineBindings.bindings.spine_attachment_cast_to_path_attachment(result);
        return PathAttachment.fromPointer(castedPtr);
      case 'PointAttachment':
        final castedPtr = SpineBindings.bindings.spine_attachment_cast_to_point_attachment(result);
        return PointAttachment.fromPointer(castedPtr);
      case 'RegionAttachment':
        final castedPtr = SpineBindings.bindings.spine_attachment_cast_to_region_attachment(result);
        return RegionAttachment.fromPointer(castedPtr);
      case 'ScissorAttachment':
        final castedPtr = SpineBindings.bindings.spine_attachment_cast_to_scissor_attachment(result);
        return ScissorAttachment.fromPointer(castedPtr);
      case 'ShapeAttachment':
        final castedPtr = SpineBindings.bindings.spine_attachment_cast_to_shape_attachment(result);
        return ShapeAttachment.fromPointer(castedPtr);
      default:
        throw UnsupportedError('Unknown concrete type: $className for abstract class Attachment');
    }
  }

  Attachment? get timelineAttachment {
    final result = SpineBindings.bindings.spine_attachment_get_timeline_attachment(_ptr);
    if (result.address == 0) return null;
    final rtti = SpineBindings.bindings.spine_attachment_get_rtti(result);
    final className = SpineBindings.bindings.spine_rtti_get_class_name(rtti).cast<Utf8>().toDartString();
    switch (className) {
      case 'BoundingBoxAttachment':
        final castedPtr = SpineBindings.bindings.spine_attachment_cast_to_bounding_box_attachment(result);
        return BoundingBoxAttachment.fromPointer(castedPtr);
      case 'ClippingAttachment':
        final castedPtr = SpineBindings.bindings.spine_attachment_cast_to_clipping_attachment(result);
        return ClippingAttachment.fromPointer(castedPtr);
      case 'MeshAttachment':
        final castedPtr = SpineBindings.bindings.spine_attachment_cast_to_mesh_attachment(result);
        return MeshAttachment.fromPointer(castedPtr);
      case 'PathAttachment':
        final castedPtr = SpineBindings.bindings.spine_attachment_cast_to_path_attachment(result);
        return PathAttachment.fromPointer(castedPtr);
      case 'PointAttachment':
        final castedPtr = SpineBindings.bindings.spine_attachment_cast_to_point_attachment(result);
        return PointAttachment.fromPointer(castedPtr);
      case 'RegionAttachment':
        final castedPtr = SpineBindings.bindings.spine_attachment_cast_to_region_attachment(result);
        return RegionAttachment.fromPointer(castedPtr);
      case 'ScissorAttachment':
        final castedPtr = SpineBindings.bindings.spine_attachment_cast_to_scissor_attachment(result);
        return ScissorAttachment.fromPointer(castedPtr);
      case 'ShapeAttachment':
        final castedPtr = SpineBindings.bindings.spine_attachment_cast_to_shape_attachment(result);
        return ShapeAttachment.fromPointer(castedPtr);
      default:
        throw UnsupportedError('Unknown concrete type: $className for abstract class Attachment');
    }
  }

  set timelineAttachment(Attachment? value) {
    SpineBindings.bindings
        .spine_attachment_set_timeline_attachment(_ptr, value?.attachmentNativePtr ?? Pointer.fromAddress(0));
  }

  ArrayInt get timelineSlots {
    final result = SpineBindings.bindings.spine_attachment_get_timeline_slots(_ptr);
    return ArrayInt.fromPointer(result);
  }

  set timelineSlots(ArrayInt value) {
    SpineBindings.bindings.spine_attachment_set_timeline_slots(_ptr, value.nativePtr.cast());
  }

  /// Returns true if the slotIndex or any getTimelineSlots() have an attachment
  /// whose getTimelineAttachment() is this attachment.
  ///
  /// [slots] The Skeleton::getSlots().
  /// [slotIndex] The timeline's primary slot index.
  bool isTimelineActive(ArraySlot slots, int slotIndex, bool appliedPose) {
    final result = SpineBindings.bindings
        .spine_attachment_is_timeline_active(_ptr, slots.nativePtr.cast(), slotIndex, appliedPose);
    return result;
  }

  /// The setup values of the attachment's keyable properties, or an empty array
  /// if the attachment has none.
  ArrayFloat get setupBlock {
    final result = SpineBindings.bindings.spine_attachment_get_setup_block(_ptr);
    return ArrayFloat.fromPointer(result);
  }

  /// False if the attachment has no keyable properties, in which case
  /// getSetupBlock() is empty.
  bool get hasSetupBlock {
    final result = SpineBindings.bindings.spine_attachment_has_setup_block(_ptr);
    return result;
  }

  int get refCount {
    final result = SpineBindings.bindings.spine_attachment_get_ref_count(_ptr);
    return result;
  }

  void reference() {
    SpineBindings.bindings.spine_attachment_reference(_ptr);
  }

  void dereference() {
    SpineBindings.bindings.spine_attachment_dereference(_ptr);
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_attachment_rtti();
    return Rtti.fromPointer(result);
  }
}
