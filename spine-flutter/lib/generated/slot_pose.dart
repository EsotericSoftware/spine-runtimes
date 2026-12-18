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
import 'blend_pose.dart';
import 'bounding_box_attachment.dart';
import 'clipping_attachment.dart';
import 'color.dart';
import 'mesh_attachment.dart';
import 'path_attachment.dart';
import 'point_attachment.dart';
import 'region_attachment.dart';
import 'scissor_attachment.dart';
import 'shape_attachment.dart';

/// Stores a slot's pose.
class SlotPose extends BlendPose {
  final Pointer<spine_slot_pose_wrapper> _ptr;

  SlotPose.fromPointer(this._ptr) : super.fromPointer(SpineBindings.bindings.spine_slot_pose_cast_to_blend_pose(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_slot_pose
  Pointer<spine_slot_pose_wrapper> get slotPoseNativePtr => _ptr;

  factory SlotPose() {
    final ptr = SpineBindings.bindings.spine_slot_pose_create();
    return SlotPose.fromPointer(ptr);
  }

  @override
  void dispose() {
    SpineBindings.bindings.spine_slot_pose_dispose(_ptr);
  }

  void set(SlotPose pose) {
    SpineBindings.bindings.spine_slot_pose_set(_ptr, pose.slotPoseNativePtr);
  }

  /// The color used to tint the slot's attachment. If a dark color is set, this
  /// is used as the light color for two color tinting.
  Color get color {
    final result = SpineBindings.bindings.spine_slot_pose_get_color(_ptr);
    return Color.fromPointer(result);
  }

  /// The dark color used to tint the slot's attachment for two color tinting.
  /// The dark color's alpha is not used.
  Color get darkColor {
    final result = SpineBindings.bindings.spine_slot_pose_get_dark_color(_ptr);
    return Color.fromPointer(result);
  }

  /// Returns true if this slot has a dark color.
  bool get hasDarkColor {
    final result = SpineBindings.bindings.spine_slot_pose_has_dark_color(_ptr);
    return result;
  }

  set hasDarkColor(bool value) {
    SpineBindings.bindings.spine_slot_pose_set_has_dark_color(_ptr, value);
  }

  /// The current attachment for the slot, or null if the slot has no
  /// attachment.
  Attachment? get attachment {
    final result = SpineBindings.bindings.spine_slot_pose_get_attachment(_ptr);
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

  /// Sets the slot's attachment and, if the attachment changed, resets
  /// sequenceIndex and clears the deform. The deform is not cleared if the old
  /// attachment has the same VertexAttachment::getTimelineAttachment() as the
  /// specified attachment.
  set attachment(Attachment? value) {
    SpineBindings.bindings.spine_slot_pose_set_attachment(_ptr, value?.attachmentNativePtr ?? Pointer.fromAddress(0));
  }

  /// The index of the texture region to display when the slot's attachment has
  /// a Sequence. -1 represents the Sequence::getSetupIndex().
  int get sequenceIndex {
    final result = SpineBindings.bindings.spine_slot_pose_get_sequence_index(_ptr);
    return result;
  }

  set sequenceIndex(int value) {
    SpineBindings.bindings.spine_slot_pose_set_sequence_index(_ptr, value);
  }

  /// Values to deform the slot's attachment. For an unweighted mesh, the
  /// entries are local positions for each vertex. For a weighted mesh, the
  /// entries are an offset for each vertex which will be added to the mesh's
  /// local vertex positions.
  ///
  /// See VertexAttachment::computeWorldVertices() and DeformTimeline.
  ArrayFloat get deform {
    final result = SpineBindings.bindings.spine_slot_pose_get_deform(_ptr);
    return ArrayFloat.fromPointer(result);
  }

  /// [copy] False when all values will be replaced, so an aliased deform is not copied.
  ArrayFloat writableDeform(bool copy) {
    final result = SpineBindings.bindings.spine_slot_pose_writable_deform(_ptr, copy);
    return ArrayFloat.fromPointer(result);
  }

  /// The values of the attachment's keyable properties for this slot: the
  /// attachment's Attachment::getSetupBlock() until a value is written, then
  /// the slot's own copy. Empty when the attachment has no keyable properties
  /// (see hasBlock()). Don't modify it: use setBlockValue() or writableBlock().
  ArrayFloat get block {
    final result = SpineBindings.bindings.spine_slot_pose_get_block(_ptr);
    return ArrayFloat.fromPointer(result);
  }

  /// False when the slot has no block, ie the attachment has no keyable
  /// properties or there is no attachment.
  bool get hasBlock {
    final result = SpineBindings.bindings.spine_slot_pose_has_block(_ptr);
    return result;
  }

  /// Writes a keyable property for this slot (writableBlock()), overriding the
  /// setup value as timelines do. The block index addresses the property, eg
  /// stroke.getBlockIndex() + Stroke::WIDTH, Style::getBlockFeather(), or
  /// ScissorAttachment::WIDTH.
  void setBlockValue(int blockIndex, double value) {
    SpineBindings.bindings.spine_slot_pose_set_block_value(_ptr, blockIndex, value);
  }

  /// Ensures the block is the slot's own writable copy, copying setup values on
  /// first use (copy on write).
  ArrayFloat writableBlock() {
    final result = SpineBindings.bindings.spine_slot_pose_writable_block(_ptr);
    return ArrayFloat.fromPointer(result);
  }

  /// Sets the block to setup pose values.
  void setupPoseBlock() {
    SpineBindings.bindings.spine_slot_pose_setup_pose_block(_ptr);
  }
}
