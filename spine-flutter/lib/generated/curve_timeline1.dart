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
import 'curve_timeline.dart';
import 'mix_from.dart';

/// The base class for a CurveTimeline that sets one property with a curve.
abstract class CurveTimeline1 extends CurveTimeline {
  final Pointer<spine_curve_timeline1_wrapper> _ptr;

  CurveTimeline1.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_curve_timeline1_cast_to_curve_timeline(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_curve_timeline1
  Pointer<spine_curve_timeline1_wrapper> get curveTimeline1NativePtr => _ptr;

  /// Sets the time and value for the specified frame.
  ///
  /// [frame] Between 0 and frameCount, inclusive.
  /// [time] The frame time in seconds.
  void setFrame(int frame, double time, double value) {
    SpineBindings.bindings.spine_curve_timeline1_set_frame(_ptr, frame, time, value);
  }

  /// The getFrames() index for the specified time, or -1 before the first
  /// frame.
  ///
  /// [lastFrame] The frame index used when this timeline was last applied, or 0.
  int frame(double time, int lastFrame) {
    final result = SpineBindings.bindings.spine_curve_timeline1_frame(_ptr, time, lastFrame);
    return result;
  }

  /// Returns the interpolated value for properties relative to the setup value.
  /// The timeline value is added to the setup value, rather than replacing it.
  ///
  /// [frame] The frame before time or -1 before the first frame. See frame(float, int).
  /// [current] The current value for the property.
  /// [setup] The setup value for the property.
  double getRelativeValue(double time, int frame, double alpha, MixFrom from, bool add, double current, double setup) {
    final result = SpineBindings.bindings
        .spine_curve_timeline1_get_relative_value(_ptr, time, frame, alpha, from.value, add, current, setup);
    return result;
  }

  /// Returns the interpolated value for scale properties. The timeline and
  /// setup values are multiplied and sign adjusted.
  ///
  /// [frame] The frame before time or -1 before the first frame. See frame(float, int).
  /// [current] The current value for the property.
  /// [setup] The setup value for the property.
  double getScaleValue(
      double time, int frame, double alpha, MixFrom from, bool add, bool mixOut, double current, double setup) {
    final result = SpineBindings.bindings
        .spine_curve_timeline1_get_scale_value(_ptr, time, frame, alpha, from.value, add, mixOut, current, setup);
    return result;
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_curve_timeline1_rtti();
    return Rtti.fromPointer(result);
  }

  /// Returns the interpolated value for the specified time.
  double getCurveValue(double time) {
    final result = SpineBindings.bindings.spine_curve_timeline1_get_curve_value_1(_ptr, time);
    return result;
  }

  /// Returns the interpolated value for the specified time.
  ///
  /// [frame] The frame before time.
  double getCurveValue2(double time, int frame) {
    final result = SpineBindings.bindings.spine_curve_timeline1_get_curve_value_2(_ptr, time, frame);
    return result;
  }

  /// Returns the interpolated value for properties set as absolute values. The
  /// timeline value replaces the setup value, rather than being relative to it.
  ///
  /// [frame] The frame before time or -1 before the first frame. See frame(float, int).
  /// [current] The current value for the property.
  /// [setup] The setup value for the property.
  double getAbsoluteValue(double time, int frame, double alpha, MixFrom from, bool add, double current, double setup) {
    final result = SpineBindings.bindings
        .spine_curve_timeline1_get_absolute_value_1(_ptr, time, frame, alpha, from.value, add, current, setup);
    return result;
  }

  /// Returns the interpolated value for properties set as absolute values,
  /// using the specified timeline value rather than calling
  /// getCurveValue(float).
  ///
  /// [frame] The frame before time or -1 before the first frame. See frame(float, int).
  /// [current] The current value for the property.
  /// [setup] The setup value for the property.
  /// [value] The timeline value to apply.
  double getAbsoluteValue2(
      double time, int frame, double alpha, MixFrom from, bool add, double current, double setup, double value) {
    final result = SpineBindings.bindings
        .spine_curve_timeline1_get_absolute_value_2(_ptr, time, frame, alpha, from.value, add, current, setup, value);
    return result;
  }

  /// Linear search using a stride of 1.
  ///
  /// [time] Must be >= the first value in frames.
  /// [last] A value previously returned by this method for these frames to resume the search, or 0.
  ///
  /// Returns The index of the last value < = time.
  static int search(ArrayFloat frames, double time, int last) {
    final result = SpineBindings.bindings.spine_curve_timeline1_search_1(frames.nativePtr.cast(), time, last);
    return result;
  }

  /// Linear search using the specified stride.
  ///
  /// [time] Must be >= the first value in frames.
  /// [last] A value previously returned by this method for these frames to resume the search, or 0.
  ///
  /// Returns The index of the last value < = time.
  static int search2(ArrayFloat frames, double time, int step, int last) {
    final result = SpineBindings.bindings.spine_curve_timeline1_search_2(frames.nativePtr.cast(), time, step, last);
    return result;
  }
}
