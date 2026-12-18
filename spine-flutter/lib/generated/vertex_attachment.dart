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
import 'attachment.dart';
import 'skeleton.dart';
import 'slot.dart';

/// Base class for an attachment with vertices that are transformed by one or
/// more bones and can be deformed by SlotPose::getDeform().
abstract class VertexAttachment extends Attachment {
  final Pointer<spine_vertex_attachment_wrapper> _ptr;

  VertexAttachment.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_vertex_attachment_cast_to_attachment(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_vertex_attachment
  Pointer<spine_vertex_attachment_wrapper> get vertexAttachmentNativePtr => _ptr;

  /// The bones that affect weighted vertices. Empty when
  /// getWeightedVertexCount() is zero.
  ArrayInt get bones {
    final result = SpineBindings.bindings.spine_vertex_attachment_get_bones(_ptr);
    return ArrayInt.fromPointer(result);
  }

  set bones(ArrayInt value) {
    SpineBindings.bindings.spine_vertex_attachment_set_bones(_ptr, value.nativePtr.cast());
  }

  /// First getUnweightedVertexCount() values are x,y pairs. Remaining values
  /// are x,y,weight influence triplets.
  ArrayFloat get vertices {
    final result = SpineBindings.bindings.spine_vertex_attachment_get_vertices(_ptr);
    return ArrayFloat.fromPointer(result);
  }

  set vertices(ArrayFloat value) {
    SpineBindings.bindings.spine_vertex_attachment_set_vertices(_ptr, value.nativePtr.cast());
  }

  int get worldVerticesLength {
    final result = SpineBindings.bindings.spine_vertex_attachment_get_world_vertices_length(_ptr);
    return result;
  }

  set worldVerticesLength(int value) {
    SpineBindings.bindings.spine_vertex_attachment_set_world_vertices_length(_ptr, value);
  }

  int get weightedVertexCount {
    final result = SpineBindings.bindings.spine_vertex_attachment_get_weighted_vertex_count(_ptr);
    return result;
  }

  set weightedVertexCount(int value) {
    SpineBindings.bindings.spine_vertex_attachment_set_weighted_vertex_count(_ptr, value);
  }

  int get unweightedVertexCount {
    final result = SpineBindings.bindings.spine_vertex_attachment_get_unweighted_vertex_count(_ptr);
    return result;
  }

  /// The number of deform values required by this attachment.
  int get deformLength {
    final result = SpineBindings.bindings.spine_vertex_attachment_get_deform_length(_ptr);
    return result;
  }

  void copyTo(VertexAttachment other) {
    SpineBindings.bindings.spine_vertex_attachment_copy_to(_ptr, other.vertexAttachmentNativePtr);
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_vertex_attachment_rtti();
    return Rtti.fromPointer(result);
  }

  void computeWorldVertices(Skeleton skeleton, Slot slot, ArrayFloat worldVertices, int offset) {
    SpineBindings.bindings.spine_vertex_attachment_compute_world_vertices_2(
        _ptr, skeleton.skeletonNativePtr, slot.slotNativePtr, worldVertices.nativePtr.cast(), offset);
  }

  void computeWorldVertices2(Skeleton skeleton, Slot slot, int start, int count, ArrayFloat worldVertices, int offset) {
    SpineBindings.bindings.spine_vertex_attachment_compute_world_vertices_4(
        _ptr, skeleton.skeletonNativePtr, slot.slotNativePtr, start, count, worldVertices.nativePtr.cast(), offset);
  }

  void computeWorldVertices3(
      Skeleton skeleton, Slot slot, int start, int count, ArrayFloat worldVertices, int offset, int stride) {
    SpineBindings.bindings.spine_vertex_attachment_compute_world_vertices_7(_ptr, skeleton.skeletonNativePtr,
        slot.slotNativePtr, start, count, worldVertices.nativePtr.cast(), offset, stride);
  }
}
