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
import 'attachment.dart';
import 'color.dart';
import 'sequence.dart';
import 'slot.dart';
import 'slot_pose.dart';
import 'texture_region.dart';

/// Attachment that displays a texture region.
class RegionAttachment extends Attachment {
  final Pointer<spine_region_attachment_wrapper> _ptr;

  RegionAttachment.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_region_attachment_cast_to_attachment(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_region_attachment
  Pointer<spine_region_attachment_wrapper> get regionAttachmentNativePtr => _ptr;

  factory RegionAttachment(String name, Sequence? sequence) {
    final ptr = SpineBindings.bindings.spine_region_attachment_create(
        name.toNativeUtf8().cast<Char>(), sequence?.sequenceNativePtr ?? Pointer.fromAddress(0));
    return RegionAttachment.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_region_attachment_dispose(_ptr);
  }

  /// Returns the vertex offsets for the specified slot pose.
  ArrayFloat getOffsets(SlotPose pose) {
    final result = SpineBindings.bindings.spine_region_attachment_get_offsets(_ptr, pose.slotPoseNativePtr);
    return ArrayFloat.fromPointer(result);
  }

  double get x {
    final result = SpineBindings.bindings.spine_region_attachment_get_x(_ptr);
    return result;
  }

  set x(double value) {
    SpineBindings.bindings.spine_region_attachment_set_x(_ptr, value);
  }

  double get y {
    final result = SpineBindings.bindings.spine_region_attachment_get_y(_ptr);
    return result;
  }

  set y(double value) {
    SpineBindings.bindings.spine_region_attachment_set_y(_ptr, value);
  }

  double get scaleX {
    final result = SpineBindings.bindings.spine_region_attachment_get_scale_x(_ptr);
    return result;
  }

  set scaleX(double value) {
    SpineBindings.bindings.spine_region_attachment_set_scale_x(_ptr, value);
  }

  double get scaleY {
    final result = SpineBindings.bindings.spine_region_attachment_get_scale_y(_ptr);
    return result;
  }

  set scaleY(double value) {
    SpineBindings.bindings.spine_region_attachment_set_scale_y(_ptr, value);
  }

  /// The local rotation in degrees, counter clockwise.
  double get rotation {
    final result = SpineBindings.bindings.spine_region_attachment_get_rotation(_ptr);
    return result;
  }

  set rotation(double value) {
    SpineBindings.bindings.spine_region_attachment_set_rotation(_ptr, value);
  }

  double get width {
    final result = SpineBindings.bindings.spine_region_attachment_get_width(_ptr);
    return result;
  }

  set width(double value) {
    SpineBindings.bindings.spine_region_attachment_set_width(_ptr, value);
  }

  double get height {
    final result = SpineBindings.bindings.spine_region_attachment_get_height(_ptr);
    return result;
  }

  set height(double value) {
    SpineBindings.bindings.spine_region_attachment_set_height(_ptr, value);
  }

  Sequence get sequence {
    final result = SpineBindings.bindings.spine_region_attachment_get_sequence(_ptr);
    return Sequence.fromPointer(result);
  }

  void updateSequence() {
    SpineBindings.bindings.spine_region_attachment_update_sequence(_ptr);
  }

  String get path {
    final result = SpineBindings.bindings.spine_region_attachment_get_path(_ptr);
    return result.cast<Utf8>().toDartString();
  }

  set path(String value) {
    SpineBindings.bindings.spine_region_attachment_set_path(_ptr, value.toNativeUtf8().cast<Char>());
  }

  Color get color {
    final result = SpineBindings.bindings.spine_region_attachment_get_color(_ptr);
    return Color.fromPointer(result);
  }

  /// Computes UVs and offsets for a region attachment.
  ///
  /// [uvs] Output array for the computed UVs, length of 8.
  /// [offset] Output array for the computed vertex offsets, length of 8.
  static void computeUVs(TextureRegion? region, double x, double y, double scaleX, double scaleY, double rotation,
      double width, double height, ArrayFloat offset, ArrayFloat uvs) {
    SpineBindings.bindings.spine_region_attachment_compute_u_vs(
        region?.textureRegionNativePtr ?? Pointer.fromAddress(0),
        x,
        y,
        scaleX,
        scaleY,
        rotation,
        width,
        height,
        offset.nativePtr.cast(),
        uvs.nativePtr.cast());
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_region_attachment_rtti();
    return Rtti.fromPointer(result);
  }

  void computeWorldVertices(Slot slot, ArrayFloat vertexOffsets, ArrayFloat worldVertices, int offset, int stride) {
    SpineBindings.bindings.spine_region_attachment_compute_world_vertices_2(
        _ptr, slot.slotNativePtr, vertexOffsets.nativePtr.cast(), worldVertices.nativePtr.cast(), offset, stride);
  }
}
