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
import 'timeline.dart';

/// Changes a subset of the Skeleton::getDrawOrder() draw order.
class DrawOrderFolderTimeline extends Timeline {
  final Pointer<spine_draw_order_folder_timeline_wrapper> _ptr;

  DrawOrderFolderTimeline.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_draw_order_folder_timeline_cast_to_timeline(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_draw_order_folder_timeline
  Pointer<spine_draw_order_folder_timeline_wrapper> get drawOrderFolderTimelineNativePtr => _ptr;

  /// [slots] Skeleton::getSlots() indices controlled by this timeline, in setup order.
  /// [slotCount] The maximum number of slots in the skeleton.
  factory DrawOrderFolderTimeline(int frameCount, ArrayInt slots, int slotCount) {
    final ptr =
        SpineBindings.bindings.spine_draw_order_folder_timeline_create(frameCount, slots.nativePtr.cast(), slotCount);
    return DrawOrderFolderTimeline.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_draw_order_folder_timeline_dispose(_ptr);
  }

  /// The Skeleton::getSlots() indices that this timeline affects, in setup
  /// order.
  ArrayInt get slots {
    final result = SpineBindings.bindings.spine_draw_order_folder_timeline_get_slots(_ptr);
    return ArrayInt.fromPointer(result);
  }

  /// Sets the time and draw order for the specified frame.
  ///
  /// [frame] Between 0 and frameCount, inclusive.
  /// [time] The frame time in seconds.
  /// [drawOrder] Ordered getSlots() indices, or NULL to use setup pose order.
  void setFrame(int frame, double time, ArrayInt? drawOrder) {
    SpineBindings.bindings.spine_draw_order_folder_timeline_set_frame(
        _ptr, frame, time, drawOrder?.nativePtr.cast() ?? Pointer.fromAddress(0));
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_draw_order_folder_timeline_rtti();
    return Rtti.fromPointer(result);
  }

  /// Linear search using a stride of 1.
  ///
  /// [time] Must be >= the first value in frames.
  /// [last] A value previously returned by this method for these frames to resume the search, or 0.
  ///
  /// Returns The index of the last value < = time.
  static int search(ArrayFloat frames, double time, int last) {
    final result =
        SpineBindings.bindings.spine_draw_order_folder_timeline_search_1(frames.nativePtr.cast(), time, last);
    return result;
  }

  /// Linear search using the specified stride.
  ///
  /// [time] Must be >= the first value in frames.
  /// [last] A value previously returned by this method for these frames to resume the search, or 0.
  ///
  /// Returns The index of the last value < = time.
  static int search2(ArrayFloat frames, double time, int step, int last) {
    final result =
        SpineBindings.bindings.spine_draw_order_folder_timeline_search_2(frames.nativePtr.cast(), time, step, last);
    return result;
  }
}
