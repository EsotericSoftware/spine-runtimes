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
import 'curve_timeline1.dart';
import 'shape_attachment.dart';
import 'style_timeline.dart';

/// Changes a float property in the SlotPose::getBlock() block of a slot's
/// ShapeAttachment.
class StyleTimeline1 extends CurveTimeline1 implements StyleTimeline {
  final Pointer<spine_style_timeline1_wrapper> _ptr;

  StyleTimeline1.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_style_timeline1_cast_to_curve_timeline1(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_style_timeline1
  Pointer<spine_style_timeline1_wrapper> get styleTimeline1NativePtr => _ptr;

  @override
  Pointer<spine_slot_timeline_wrapper> get slotTimelineNativePtr =>
      SpineBindings.bindings.spine_style_timeline1_cast_to_slot_timeline(_ptr);

  @override
  Pointer<spine_style_timeline_wrapper> get styleTimelineNativePtr =>
      SpineBindings.bindings.spine_style_timeline1_cast_to_style_timeline(_ptr);

  factory StyleTimeline1(int frameCount, int bezierCount, int slotIndex, ShapeAttachment attachment, int blockIndex) {
    final ptr = SpineBindings.bindings.spine_style_timeline1_create(
        frameCount, bezierCount, slotIndex, attachment.shapeAttachmentNativePtr, blockIndex);
    return StyleTimeline1.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_style_timeline1_dispose(_ptr);
  }

  @override
  int get slotIndex {
    final result = SpineBindings.bindings.spine_style_timeline1_get_slot_index(_ptr);
    return result;
  }

  @override
  ShapeAttachment get attachment {
    final result = SpineBindings.bindings.spine_style_timeline1_get_attachment(_ptr);
    return ShapeAttachment.fromPointer(result);
  }

  @override
  int get blockIndex {
    final result = SpineBindings.bindings.spine_style_timeline1_get_block_index(_ptr);
    return result;
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_style_timeline1_rtti();
    return Rtti.fromPointer(result);
  }

  /// Linear search using a stride of 1.
  ///
  /// [time] Must be >= the first value in frames.
  /// [last] A value previously returned by this method for these frames to resume the search, or 0.
  ///
  /// Returns The index of the last value < = time.
  static int search(ArrayFloat frames, double time, int last) {
    final result = SpineBindings.bindings.spine_style_timeline1_search_1(frames.nativePtr.cast(), time, last);
    return result;
  }

  /// Linear search using the specified stride.
  ///
  /// [time] Must be >= the first value in frames.
  /// [last] A value previously returned by this method for these frames to resume the search, or 0.
  ///
  /// Returns The index of the last value < = time.
  static int search2(ArrayFloat frames, double time, int step, int last) {
    final result = SpineBindings.bindings.spine_style_timeline1_search_2(frames.nativePtr.cast(), time, step, last);
    return result;
  }
}
