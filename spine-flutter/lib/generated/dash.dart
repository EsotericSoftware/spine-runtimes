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
import 'arrays.dart';

/// A dash pattern: alternating on/off lengths walked along each contour, odd
/// counts flipping parity per cycle.
class Dash {
  final Pointer<spine_dash_wrapper> _ptr;

  Dash.fromPointer(this._ptr);

  /// Get the native pointer for FFI calls
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_dash
  Pointer<spine_dash_wrapper> get dashNativePtr => _ptr;

  factory Dash() {
    final ptr = SpineBindings.bindings.spine_dash_create();
    return Dash.fromPointer(ptr);
  }

  factory Dash.from(Dash other) {
    final ptr = SpineBindings.bindings.spine_dash_create2(other.dashNativePtr);
    return Dash.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_dash_dispose(_ptr);
  }

  /// Alternating on/off lengths. Zero lengths render as dots (the cap shape).
  ArrayFloat get pattern {
    final result = SpineBindings.bindings.spine_dash_get_pattern(_ptr);
    return ArrayFloat.fromPointer(result);
  }

  set pattern(ArrayFloat value) {
    SpineBindings.bindings.spine_dash_set_pattern(_ptr, value.nativePtr.cast());
  }

  /// Distance into the pattern where dashing starts.
  double get phase {
    final result = SpineBindings.bindings.spine_dash_get_phase(_ptr);
    return result;
  }

  set phase(double value) {
    SpineBindings.bindings.spine_dash_set_phase(_ptr, value);
  }

  /// When true the pattern is scaled per contour so whole periods meet at the
  /// seam.
  bool get fit {
    final result = SpineBindings.bindings.spine_dash_get_fit(_ptr);
    return result;
  }

  set fit(bool value) {
    SpineBindings.bindings.spine_dash_set_fit(_ptr, value);
  }
}
