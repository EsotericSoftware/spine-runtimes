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
import 'arrays.dart';
import 'attachment.dart';
import 'bounding_box_attachment.dart';
import 'clipping_attachment.dart';
import 'color.dart';
import 'mesh_attachment.dart';
import 'path_attachment.dart';
import 'point_attachment.dart';
import 'region_attachment.dart';
import 'scissor_attachment.dart';
import 'shape_attachment.dart';

/// Stores attachments by slot index and placeholder name. Multiple Skeleton
/// instances can use the same skins, and lookups are safe on multiple threads
/// while the skin isn't modified.
class Skin {
  final Pointer<spine_skin_wrapper> _ptr;

  Skin.fromPointer(this._ptr);

  /// Get the native pointer for FFI calls
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_skin
  Pointer<spine_skin_wrapper> get skinNativePtr => _ptr;

  factory Skin(String name) {
    final ptr = SpineBindings.bindings.spine_skin_create(name.toNativeUtf8().cast<Char>());
    return Skin.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_skin_dispose(_ptr);
  }

  /// Adds an attachment to the skin for the specified slot index and
  /// placeholder name.
  void setAttachment(int slotIndex, String placeholder, Attachment? attachment) {
    SpineBindings.bindings.spine_skin_set_attachment(_ptr, slotIndex, placeholder.toNativeUtf8().cast<Char>(),
        attachment?.attachmentNativePtr ?? Pointer.fromAddress(0));
  }

  /// Adds all attachments, bones, and constraints from the specified skin to
  /// this skin.
  void addSkin(Skin other) {
    SpineBindings.bindings.spine_skin_add_skin(_ptr, other.skinNativePtr);
  }

  /// Adds all bones and constraints and copies of all attachments from the
  /// specified skin to this skin.
  void copySkin(Skin other) {
    SpineBindings.bindings.spine_skin_copy_skin(_ptr, other.skinNativePtr);
  }

  /// Returns the attachment for the specified slot index and placeholder name,
  /// or NULL.
  Attachment? getAttachment(int slotIndex, String placeholder) {
    final result =
        SpineBindings.bindings.spine_skin_get_attachment(_ptr, slotIndex, placeholder.toNativeUtf8().cast<Char>());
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

  /// Removes the attachment in the skin for the specified slot index and
  /// placeholder name, if any.
  void removeAttachment(int slotIndex, String placeholder) {
    SpineBindings.bindings.spine_skin_remove_attachment(_ptr, slotIndex, placeholder.toNativeUtf8().cast<Char>());
  }

  void findAttachmentsForSlot(int slotIndex, ArrayAttachment attachments) {
    SpineBindings.bindings.spine_skin_find_attachments_for_slot(_ptr, slotIndex, attachments.nativePtr.cast());
  }

  /// Clears all attachments, bones, and constraints.
  void clear() {
    SpineBindings.bindings.spine_skin_clear(_ptr);
  }

  ArrayBoneData get bones {
    final result = SpineBindings.bindings.spine_skin_get_bones(_ptr);
    return ArrayBoneData.fromPointer(result);
  }

  ArrayConstraintData get constraints {
    final result = SpineBindings.bindings.spine_skin_get_constraints(_ptr);
    return ArrayConstraintData.fromPointer(result);
  }

  String get name {
    final result = SpineBindings.bindings.spine_skin_get_name(_ptr);
    return result.cast<Utf8>().toDartString();
  }

  Color get color {
    final result = SpineBindings.bindings.spine_skin_get_color(_ptr);
    return Color.fromPointer(result);
  }

  /// Returns all attachments in insertion order.
  ArraySkinEntry get getAttachments {
    final result = SpineBindings.bindings.spine_skin_get_attachments_1(_ptr);
    return ArraySkinEntry.fromPointer(result);
  }

  /// Adds all attachments for the specified slot index to the output array.
  void getAttachments2(int slotIndex, ArraySkinEntry attachments) {
    SpineBindings.bindings.spine_skin_get_attachments_2(_ptr, slotIndex, attachments.nativePtr.cast());
  }
}
