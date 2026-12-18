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

/// A blur for a ShapeAttachment style, shifted by the offset from its
/// getAnchor() origin anchor point to the tip anchor point.
class Feather {
  final Pointer<spine_feather_wrapper> _ptr;

  Feather.fromPointer(this._ptr);

  /// Get the native pointer for FFI calls
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_feather
  Pointer<spine_feather_wrapper> get featherNativePtr => _ptr;

  factory Feather() {
    final ptr = SpineBindings.bindings.spine_feather_create();
    return Feather.fromPointer(ptr);
  }

  factory Feather.from(Feather other) {
    final ptr = SpineBindings.bindings.spine_feather_create2(other.featherNativePtr);
    return Feather.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_feather_dispose(_ptr);
  }

  /// Blur radius in shape coordinates, or world coordinates for a style that
  /// isn't Style::getLocal().
  double get strength {
    final result = SpineBindings.bindings.spine_feather_get_strength(_ptr);
    return result;
  }

  set strength(double value) {
    SpineBindings.bindings.spine_feather_set_strength(_ptr, value);
  }

  /// True if the inverse blur is clipped by the contour.
  bool get inner {
    final result = SpineBindings.bindings.spine_feather_get_inner(_ptr);
    return result;
  }

  set inner(bool value) {
    SpineBindings.bindings.spine_feather_set_inner(_ptr, value);
  }

  /// The offset in the ShapeAttachment world vertices of the origin anchor
  /// point, followed by the tip.
  int get anchor {
    final result = SpineBindings.bindings.spine_feather_get_anchor(_ptr);
    return result;
  }

  set anchor(int value) {
    SpineBindings.bindings.spine_feather_set_anchor(_ptr, value);
  }
}
