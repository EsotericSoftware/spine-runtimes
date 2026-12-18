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
import 'align.dart';
import 'cap.dart';
import 'dash.dart';
import 'join.dart';
import 'style.dart';
import 'taper.dart';

/// A ShapeAttachment style that strokes the shape's contours. Open contours get
/// caps, closed contours stroke the loop.
class Stroke extends Style {
  final Pointer<spine_stroke_wrapper> _ptr;

  Stroke.fromPointer(this._ptr) : super.fromPointer(SpineBindings.bindings.spine_stroke_cast_to_style(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_stroke
  Pointer<spine_stroke_wrapper> get strokeNativePtr => _ptr;

  factory Stroke() {
    final ptr = SpineBindings.bindings.spine_stroke_create();
    return Stroke.fromPointer(ptr);
  }

  factory Stroke.from(Stroke other) {
    final ptr = SpineBindings.bindings.spine_stroke_create2(other.strokeNativePtr);
    return Stroke.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_stroke_dispose(_ptr);
  }

  /// The stroke width. For a getLocal() stroke in the shape's coordinates, else
  /// in world coordinates.
  double get width {
    final result = SpineBindings.bindings.spine_stroke_get_width(_ptr);
    return result;
  }

  set width(double value) {
    SpineBindings.bindings.spine_stroke_set_width(_ptr, value);
  }

  Join get join {
    final result = SpineBindings.bindings.spine_stroke_get_join(_ptr);
    return Join.fromValue(result);
  }

  set join(Join value) {
    SpineBindings.bindings.spine_stroke_set_join(_ptr, value.value);
  }

  Cap get cap {
    final result = SpineBindings.bindings.spine_stroke_get_cap(_ptr);
    return Cap.fromValue(result);
  }

  set cap(Cap value) {
    SpineBindings.bindings.spine_stroke_set_cap(_ptr, value.value);
  }

  Align get align {
    final result = SpineBindings.bindings.spine_stroke_get_align(_ptr);
    return Align.fromValue(result);
  }

  set align(Align value) {
    SpineBindings.bindings.spine_stroke_set_align(_ptr, value.value);
  }

  /// Maximum miter or miter-clip length in stroke widths.
  double get miterLimit {
    final result = SpineBindings.bindings.spine_stroke_get_miter_limit(_ptr);
    return result;
  }

  set miterLimit(double value) {
    SpineBindings.bindings.spine_stroke_set_miter_limit(_ptr, value);
  }

  /// The dash pattern, or NULL for a solid stroke. Owned by the stroke.
  Dash? get dash {
    final result = SpineBindings.bindings.spine_stroke_get_dash(_ptr);
    return result.address == 0 ? null : Dash.fromPointer(result);
  }

  /// Changes the style block layout: call ShapeAttachment::updateStyleBlock()
  /// after.
  set dash(Dash? value) {
    SpineBindings.bindings.spine_stroke_set_dash(_ptr, value?.dashNativePtr ?? Pointer.fromAddress(0));
  }

  /// The taper, or NULL for a uniform width. Owned by the stroke.
  Taper? get taper {
    final result = SpineBindings.bindings.spine_stroke_get_taper(_ptr);
    return result.address == 0 ? null : Taper.fromPointer(result);
  }

  /// Changes the style block layout: call ShapeAttachment::updateStyleBlock()
  /// after.
  set taper(Taper? value) {
    SpineBindings.bindings.spine_stroke_set_taper(_ptr, value?.taperNativePtr ?? Pointer.fromAddress(0));
  }

  /// The dash properties' index in the style block, or -1.
  int get blockDash {
    final result = SpineBindings.bindings.spine_stroke_get_block_dash(_ptr);
    return result;
  }

  /// The taper properties' index in the style block, or -1.
  int get blockTaper {
    final result = SpineBindings.bindings.spine_stroke_get_block_taper(_ptr);
    return result;
  }

  set dashPhase(double value) {
    SpineBindings.bindings.spine_stroke_set_dash_phase(_ptr, value);
  }

  /// Sets a dash length. The pattern count is not keyable.
  void setDashLength(int index, double length) {
    SpineBindings.bindings.spine_stroke_set_dash_length(_ptr, index, length);
  }

  void setTaperStart(double length, double width, double ease) {
    SpineBindings.bindings.spine_stroke_set_taper_start(_ptr, length, width, ease);
  }

  void setTaperEnd(double length, double width, double ease) {
    SpineBindings.bindings.spine_stroke_set_taper_end(_ptr, length, width, ease);
  }

  static double reach(double width, Join join, double miterLimit) {
    final result = SpineBindings.bindings.spine_stroke_reach(width, join.value, miterLimit);
    return result;
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_stroke_rtti();
    return Rtti.fromPointer(result);
  }
}
