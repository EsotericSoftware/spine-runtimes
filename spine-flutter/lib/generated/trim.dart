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

/// Keeps a normalized arc length window [start, end] of a Style's contours,
/// shifted by offset. A fill closes each piece with a straight edge. A stroke
/// is trimmed before any Dash.
class Trim {
  final Pointer<spine_trim_wrapper> _ptr;

  Trim.fromPointer(this._ptr);

  /// Get the native pointer for FFI calls
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_trim
  Pointer<spine_trim_wrapper> get trimNativePtr => _ptr;

  factory Trim() {
    final ptr = SpineBindings.bindings.spine_trim_create();
    return Trim.fromPointer(ptr);
  }

  factory Trim.from(Trim other) {
    final ptr = SpineBindings.bindings.spine_trim_create2(other.trimNativePtr);
    return Trim.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_trim_dispose(_ptr);
  }

  double get start {
    final result = SpineBindings.bindings.spine_trim_get_start(_ptr);
    return result;
  }

  set start(double value) {
    SpineBindings.bindings.spine_trim_set_start(_ptr, value);
  }

  double get end {
    final result = SpineBindings.bindings.spine_trim_get_end(_ptr);
    return result;
  }

  set end(double value) {
    SpineBindings.bindings.spine_trim_set_end(_ptr, value);
  }

  double get offset {
    final result = SpineBindings.bindings.spine_trim_get_offset(_ptr);
    return result;
  }

  set offset(double value) {
    SpineBindings.bindings.spine_trim_set_offset(_ptr, value);
  }

  /// When true all contours are measured as one length, the window can span
  /// contours.
  bool get sequential {
    final result = SpineBindings.bindings.spine_trim_get_sequential(_ptr);
    return result;
  }

  set sequential(bool value) {
    SpineBindings.bindings.spine_trim_set_sequential(_ptr, value);
  }
}
