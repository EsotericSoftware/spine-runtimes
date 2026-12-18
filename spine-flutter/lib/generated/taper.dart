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

/// Narrows the stroke toward both ends of each open contour it draws, including
/// trim pieces.
class Taper {
  final Pointer<spine_taper_wrapper> _ptr;

  Taper.fromPointer(this._ptr);

  /// Get the native pointer for FFI calls
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_taper
  Pointer<spine_taper_wrapper> get taperNativePtr => _ptr;

  factory Taper() {
    final ptr = SpineBindings.bindings.spine_taper_create();
    return Taper.fromPointer(ptr);
  }

  factory Taper.from(Taper other) {
    final ptr = SpineBindings.bindings.spine_taper_create2(other.taperNativePtr);
    return Taper.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_taper_dispose(_ptr);
  }

  double get startLength {
    final result = SpineBindings.bindings.spine_taper_get_start_length(_ptr);
    return result;
  }

  set startLength(double value) {
    SpineBindings.bindings.spine_taper_set_start_length(_ptr, value);
  }

  double get endLength {
    final result = SpineBindings.bindings.spine_taper_get_end_length(_ptr);
    return result;
  }

  set endLength(double value) {
    SpineBindings.bindings.spine_taper_set_end_length(_ptr, value);
  }

  /// The width at the start, as a fraction of the stroke width from 0 to 1.
  double get startWidth {
    final result = SpineBindings.bindings.spine_taper_get_start_width(_ptr);
    return result;
  }

  set startWidth(double value) {
    SpineBindings.bindings.spine_taper_set_start_width(_ptr, value);
  }

  /// The width at the end, as a fraction of the stroke width from 0 to 1.
  double get endWidth {
    final result = SpineBindings.bindings.spine_taper_get_end_width(_ptr);
    return result;
  }

  set endWidth(double value) {
    SpineBindings.bindings.spine_taper_set_end_width(_ptr, value);
  }

  /// How the start narrows, from -1 to 1: -1 is pointy, 0 linear, and 1 round.
  double get startEase {
    final result = SpineBindings.bindings.spine_taper_get_start_ease(_ptr);
    return result;
  }

  set startEase(double value) {
    SpineBindings.bindings.spine_taper_set_start_ease(_ptr, value);
  }

  /// How the end narrows, from -1 to 1: -1 is pointy, 0 linear, and 1 round.
  double get endEase {
    final result = SpineBindings.bindings.spine_taper_get_end_ease(_ptr);
    return result;
  }

  set endEase(double value) {
    SpineBindings.bindings.spine_taper_set_end_ease(_ptr, value);
  }

  /// When true, the lengths are fractions of each contour's length from 0 to 1,
  /// else stroke units.
  bool get relative {
    final result = SpineBindings.bindings.spine_taper_get_relative(_ptr);
    return result;
  }

  set relative(bool value) {
    SpineBindings.bindings.spine_taper_set_relative(_ptr, value);
  }
}
