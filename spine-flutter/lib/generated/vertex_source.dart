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
import 'mesh_attachment.dart';
import 'path_attachment.dart';
import 'shape_attachment.dart';
import 'slot_data.dart';
import 'vertex_attachment.dart';

/// Provides a world transform from 3 vertices of a slot's attachment, for
/// constraints that read a transform from vertices instead of a bone.
class VertexSource {
  final Pointer<spine_vertex_source_wrapper> _ptr;

  VertexSource.fromPointer(this._ptr);

  /// Get the native pointer for FFI calls
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_vertex_source
  Pointer<spine_vertex_source_wrapper> get vertexSourceNativePtr => _ptr;

  factory VertexSource(SlotData slot, VertexAttachment attachment) {
    final ptr =
        SpineBindings.bindings.spine_vertex_source_create(slot.slotDataNativePtr, attachment.vertexAttachmentNativePtr);
    return VertexSource.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_vertex_source_dispose(_ptr);
  }

  /// Returns true if the attachment is the getAttachment() attachment or a
  /// linked mesh or shape of it.
  bool matches(Attachment? attachment) {
    final result = SpineBindings.bindings
        .spine_vertex_source_matches(_ptr, attachment?.attachmentNativePtr ?? Pointer.fromAddress(0));
    return result;
  }

  /// Computes derived data. Call after changing the attachment, the
  /// getVertices() vertices, or the attachment's vertices.
  void update() {
    SpineBindings.bindings.spine_vertex_source_update(_ptr);
  }

  /// The slot whose attachment provides the vertices.
  SlotData get slot {
    final result = SpineBindings.bindings.spine_vertex_source_get_slot(_ptr);
    return SlotData.fromPointer(result);
  }

  /// The attachment providing the vertices. Call update() after changing.
  VertexAttachment get attachment {
    final result = SpineBindings.bindings.spine_vertex_source_get_attachment(_ptr);
    final rtti = SpineBindings.bindings.spine_vertex_attachment_get_rtti(result);
    final className = SpineBindings.bindings.spine_rtti_get_class_name(rtti).cast<Utf8>().toDartString();
    switch (className) {
      case 'BoundingBoxAttachment':
        final castedPtr = SpineBindings.bindings.spine_vertex_attachment_cast_to_bounding_box_attachment(result);
        return BoundingBoxAttachment.fromPointer(castedPtr);
      case 'ClippingAttachment':
        final castedPtr = SpineBindings.bindings.spine_vertex_attachment_cast_to_clipping_attachment(result);
        return ClippingAttachment.fromPointer(castedPtr);
      case 'MeshAttachment':
        final castedPtr = SpineBindings.bindings.spine_vertex_attachment_cast_to_mesh_attachment(result);
        return MeshAttachment.fromPointer(castedPtr);
      case 'PathAttachment':
        final castedPtr = SpineBindings.bindings.spine_vertex_attachment_cast_to_path_attachment(result);
        return PathAttachment.fromPointer(castedPtr);
      case 'ShapeAttachment':
        final castedPtr = SpineBindings.bindings.spine_vertex_attachment_cast_to_shape_attachment(result);
        return ShapeAttachment.fromPointer(castedPtr);
      default:
        throw UnsupportedError('Unknown concrete type: $className for abstract class VertexAttachment');
    }
  }

  set attachment(VertexAttachment value) {
    SpineBindings.bindings.spine_vertex_source_set_attachment(_ptr, value.vertexAttachmentNativePtr);
  }

  /// The indices of the 3 vertices. Call update() after changing.
  ArrayInt get vertices {
    final result = SpineBindings.bindings.spine_vertex_source_get_vertices(_ptr);
    return ArrayInt.fromPointer(result);
  }

  /// The weight of the first vertex for the position.
  double get weight1 {
    final result = SpineBindings.bindings.spine_vertex_source_get_weight1(_ptr);
    return result;
  }

  /// The weight of the second vertex for the position. The third vertex has the
  /// remaining weight.
  double get weight2 {
    final result = SpineBindings.bindings.spine_vertex_source_get_weight2(_ptr);
    return result;
  }

  void setWeights(double weight1, double weight2) {
    SpineBindings.bindings.spine_vertex_source_set_weights(_ptr, weight1, weight2);
  }

  /// The edges from the first vertex to the second and third that give the slot
  /// bone's transform, in its coordinate system: x1,y1,x2,y2.
  ArrayFloat get reference {
    final result = SpineBindings.bindings.spine_vertex_source_get_reference(_ptr);
    return ArrayFloat.fromPointer(result);
  }

  void setReference(double x1, double y1, double x2, double y2) {
    SpineBindings.bindings.spine_vertex_source_set_reference(_ptr, x1, y1, x2, y2);
  }
}
