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
import 'bounding_box_attachment.dart';
import 'clipping_attachment.dart';
import 'mesh_attachment.dart';
import 'path_attachment.dart';
import 'point_attachment.dart';
import 'region_attachment.dart';
import 'scissor_attachment.dart';
import 'sequence.dart';
import 'sequence_mode.dart';
import 'shape_attachment.dart';
import 'slot_timeline.dart';
import 'timeline.dart';

/// Changes SlotPose::getSequenceIndex() for an attachment's Sequence.
class SequenceTimeline extends Timeline implements SlotTimeline {
  final Pointer<spine_sequence_timeline_wrapper> _ptr;

  SequenceTimeline.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_sequence_timeline_cast_to_timeline(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_sequence_timeline
  Pointer<spine_sequence_timeline_wrapper> get sequenceTimelineNativePtr => _ptr;

  @override
  Pointer<spine_slot_timeline_wrapper> get slotTimelineNativePtr =>
      SpineBindings.bindings.spine_sequence_timeline_cast_to_slot_timeline(_ptr);

  /// [attachment] A RegionAttachment or MeshAttachment.
  factory SequenceTimeline(int frameCount, int slotIndex, Attachment attachment) {
    final ptr =
        SpineBindings.bindings.spine_sequence_timeline_create(frameCount, slotIndex, attachment.attachmentNativePtr);
    return SequenceTimeline.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_sequence_timeline_dispose(_ptr);
  }

  /// Sets the time, mode, index, and frame time for the specified frame.
  ///
  /// [frame] Between 0 and frameCount, inclusive.
  /// [delay] Seconds between frames.
  void setFrame(int frame, double time, SequenceMode mode, int index, double delay) {
    SpineBindings.bindings.spine_sequence_timeline_set_frame(_ptr, frame, time, mode.value, index, delay);
  }

  /// The attachment for which SlotPose::getSequenceIndex() will be set.
  ///
  /// See VertexAttachment::getTimelineAttachment().
  Attachment get attachment {
    final result = SpineBindings.bindings.spine_sequence_timeline_get_attachment(_ptr);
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

  @override
  int get slotIndex {
    final result = SpineBindings.bindings.spine_sequence_timeline_get_slot_index(_ptr);
    return result;
  }

  /// Returns the sequence of a RegionAttachment or MeshAttachment, else NULL.
  static Sequence? getSequence(Attachment? attachment) {
    final result = SpineBindings.bindings
        .spine_sequence_timeline_get_sequence(attachment?.attachmentNativePtr ?? Pointer.fromAddress(0));
    return result.address == 0 ? null : Sequence.fromPointer(result);
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_sequence_timeline_rtti();
    return Rtti.fromPointer(result);
  }

  /// Linear search using a stride of 1.
  ///
  /// [time] Must be >= the first value in frames.
  /// [last] A value previously returned by this method for these frames to resume the search, or 0.
  ///
  /// Returns The index of the last value < = time.
  static int search(ArrayFloat frames, double time, int last) {
    final result = SpineBindings.bindings.spine_sequence_timeline_search_1(frames.nativePtr.cast(), time, last);
    return result;
  }

  /// Linear search using the specified stride.
  ///
  /// [time] Must be >= the first value in frames.
  /// [last] A value previously returned by this method for these frames to resume the search, or 0.
  ///
  /// Returns The index of the last value < = time.
  static int search2(ArrayFloat frames, double time, int step, int last) {
    final result = SpineBindings.bindings.spine_sequence_timeline_search_2(frames.nativePtr.cast(), time, step, last);
    return result;
  }
}
