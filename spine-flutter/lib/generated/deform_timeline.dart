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
import 'percent_timeline.dart';
import 'shape_attachment.dart';
import 'slot_timeline.dart';
import 'vertex_attachment.dart';

/// Changes SlotPose::getDeform() to deform a VertexAttachment.
class DeformTimeline extends PercentTimeline implements SlotTimeline {
  final Pointer<spine_deform_timeline_wrapper> _ptr;

  DeformTimeline.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_deform_timeline_cast_to_percent_timeline(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_deform_timeline
  Pointer<spine_deform_timeline_wrapper> get deformTimelineNativePtr => _ptr;

  @override
  Pointer<spine_slot_timeline_wrapper> get slotTimelineNativePtr =>
      SpineBindings.bindings.spine_deform_timeline_cast_to_slot_timeline(_ptr);

  factory DeformTimeline(int frameCount, int bezierCount, int slotIndex, VertexAttachment attachment) {
    final ptr = SpineBindings.bindings
        .spine_deform_timeline_create(frameCount, bezierCount, slotIndex, attachment.vertexAttachmentNativePtr);
    return DeformTimeline.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_deform_timeline_dispose(_ptr);
  }

  /// Sets the time and vertices for the specified frame.
  ///
  /// [frame] Between 0 and frameCount, inclusive.
  /// [time] The frame time in seconds.
  /// [vertices] Absolute vertex positions and deform offsets, VertexAttachment::getDeformLength() values.
  void setFrame(int frame, double time, ArrayFloat vertices) {
    SpineBindings.bindings.spine_deform_timeline_set_frame(_ptr, frame, time, vertices.nativePtr.cast());
  }

  /// The attachment that will be deformed.
  ///
  /// See VertexAttachment::getTimelineAttachment().
  VertexAttachment get attachment {
    final result = SpineBindings.bindings.spine_deform_timeline_get_attachment(_ptr);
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

  @override
  int get slotIndex {
    final result = SpineBindings.bindings.spine_deform_timeline_get_slot_index(_ptr);
    return result;
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_deform_timeline_rtti();
    return Rtti.fromPointer(result);
  }

  /// Linear search using a stride of 1.
  ///
  /// [time] Must be >= the first value in frames.
  /// [last] A value previously returned by this method for these frames to resume the search, or 0.
  ///
  /// Returns The index of the last value < = time.
  static int search(ArrayFloat frames, double time, int last) {
    final result = SpineBindings.bindings.spine_deform_timeline_search_1(frames.nativePtr.cast(), time, last);
    return result;
  }

  /// Linear search using the specified stride.
  ///
  /// [time] Must be >= the first value in frames.
  /// [last] A value previously returned by this method for these frames to resume the search, or 0.
  ///
  /// Returns The index of the last value < = time.
  static int search2(ArrayFloat frames, double time, int step, int last) {
    final result = SpineBindings.bindings.spine_deform_timeline_search_2(frames.nativePtr.cast(), time, step, last);
    return result;
  }
}
