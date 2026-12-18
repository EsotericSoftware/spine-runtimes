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

/// The base class for timelines that interpolate between frame values using
/// stepped, linear, or a Bezier curve.
abstract class CurveTimeline extends Timeline {
  final Pointer<spine_curve_timeline_wrapper> _ptr;

  CurveTimeline.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_curve_timeline_cast_to_timeline(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_curve_timeline
  Pointer<spine_curve_timeline_wrapper> get curveTimelineNativePtr => _ptr;

  /// Sets the specified frame to linear interpolation.
  ///
  /// [value] Between 0 and frameCount - 1, inclusive.
  set linear(int value) {
    SpineBindings.bindings.spine_curve_timeline_set_linear(_ptr, value);
  }

  /// Sets the specified frame to stepped interpolation.
  ///
  /// [value] Between 0 and frameCount - 1, inclusive.
  set stepped(int value) {
    SpineBindings.bindings.spine_curve_timeline_set_stepped(_ptr, value);
  }

  /// Returns the interpolation type for the specified frame.
  ///
  /// [frame] Between 0 and frameCount - 1, inclusive.
  ///
  /// Returns LINEAR, STEPPED, or BEZIER + the index of the Bezier segments.
  int getCurveType(int frame) {
    final result = SpineBindings.bindings.spine_curve_timeline_get_curve_type(_ptr, frame);
    return result;
  }

  /// Shrinks the storage for Bezier curves, for use when bezierCount (specified
  /// in the constructor) was larger than the actual number of Bezier curves.
  void shrink(int bezierCount) {
    SpineBindings.bindings.spine_curve_timeline_shrink(_ptr, bezierCount);
  }

  /// Stores the segments for the specified Bezier curve. For timelines that
  /// modify multiple values, there may be more than one curve per frame.
  ///
  /// [bezier] The ordinal of this Bezier curve for this timeline, between 0 and bezierCount - 1 (specified in the constructor), inclusive.
  /// [frame] Between 0 and frameCount - 1, inclusive.
  /// [value] The index of the value for the frame this curve is used for.
  /// [time1] The time for the first key.
  /// [value1] The value for the first key.
  /// [cx1] The time for the first Bezier handle.
  /// [cy1] The value for the first Bezier handle.
  /// [cx2] The time of the second Bezier handle.
  /// [cy2] The value for the second Bezier handle.
  /// [time2] The time for the second key.
  /// [value2] The value for the second key.
  void setBezier(int bezier, int frame, double value, double time1, double value1, double cx1, double cy1, double cx2,
      double cy2, double time2, double value2) {
    SpineBindings.bindings
        .spine_curve_timeline_set_bezier(_ptr, bezier, frame, value, time1, value1, cx1, cy1, cx2, cy2, time2, value2);
  }

  /// Returns the Bezier interpolated value for the specified time.
  ///
  /// [frameIndex] The index into getFrames() for the values of the frame before time.
  /// [valueOffset] The offset from frameIndex to the value this curve is used for.
  /// [i] The index of the Bezier segments. See getCurveType(int).
  double getBezierValue(double time, int frameIndex, int valueOffset, int i) {
    final result = SpineBindings.bindings.spine_curve_timeline_get_bezier_value(_ptr, time, frameIndex, valueOffset, i);
    return result;
  }

  ArrayFloat get curves {
    final result = SpineBindings.bindings.spine_curve_timeline_get_curves(_ptr);
    return ArrayFloat.fromPointer(result);
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_curve_timeline_rtti();
    return Rtti.fromPointer(result);
  }

  /// Linear search using a stride of 1.
  ///
  /// [time] Must be >= the first value in frames.
  /// [last] A value previously returned by this method for these frames to resume the search, or 0.
  ///
  /// Returns The index of the last value < = time.
  static int search(ArrayFloat frames, double time, int last) {
    final result = SpineBindings.bindings.spine_curve_timeline_search_1(frames.nativePtr.cast(), time, last);
    return result;
  }

  /// Linear search using the specified stride.
  ///
  /// [time] Must be >= the first value in frames.
  /// [last] A value previously returned by this method for these frames to resume the search, or 0.
  ///
  /// Returns The index of the last value < = time.
  static int search2(ArrayFloat frames, double time, int step, int last) {
    final result = SpineBindings.bindings.spine_curve_timeline_search_2(frames.nativePtr.cast(), time, step, last);
    return result;
  }
}
