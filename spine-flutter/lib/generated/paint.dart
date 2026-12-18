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
import 'arrays.dart';
import 'paint_type.dart';
import 'sequence.dart';
import 'tile.dart';

/// A gradient or texture paint for a Style with anchors.
class Paint {
  final Pointer<spine_paint_wrapper> _ptr;

  Paint.fromPointer(this._ptr);

  /// Get the native pointer for FFI calls
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_paint
  Pointer<spine_paint_wrapper> get paintNativePtr => _ptr;

  factory Paint() {
    final ptr = SpineBindings.bindings.spine_paint_create();
    return Paint.fromPointer(ptr);
  }

  factory Paint.from(Paint other) {
    final ptr = SpineBindings.bindings.spine_paint_create2(other.paintNativePtr);
    return Paint.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_paint_dispose(_ptr);
  }

  PaintType get type {
    final result = SpineBindings.bindings.spine_paint_get_type(_ptr);
    return PaintType.fromValue(result);
  }

  set type(PaintType value) {
    SpineBindings.bindings.spine_paint_set_type(_ptr, value.value);
  }

  /// Tiling for a gradient paint.
  Tile get tile {
    final result = SpineBindings.bindings.spine_paint_get_tile(_ptr);
    return Tile.fromValue(result);
  }

  set tile(Tile value) {
    SpineBindings.bindings.spine_paint_set_tile(_ptr, value.value);
  }

  /// Tiling on X for a texture paint.
  Tile get tileX {
    final result = SpineBindings.bindings.spine_paint_get_tile_x(_ptr);
    return Tile.fromValue(result);
  }

  set tileX(Tile value) {
    SpineBindings.bindings.spine_paint_set_tile_x(_ptr, value.value);
  }

  /// Tiling on Y for a texture paint.
  Tile get tileY {
    final result = SpineBindings.bindings.spine_paint_get_tile_y(_ptr);
    return Tile.fromValue(result);
  }

  set tileY(Tile value) {
    SpineBindings.bindings.spine_paint_set_tile_y(_ptr, value.value);
  }

  /// Setup shift for a gradient paint before tiling, where 1 is the ramp's
  /// length. Positive is toward the linear end point, outward for radial and
  /// focal radial, and counterclockwise (y up) for conic.
  double get offset {
    final result = SpineBindings.bindings.spine_paint_get_offset(_ptr);
    return result;
  }

  set offset(double value) {
    SpineBindings.bindings.spine_paint_set_offset(_ptr, value);
  }

  /// Setup shift on X for a texture paint before tiling, where 1 is the image's
  /// width. Positive is toward the U axis point.
  double get offsetX {
    final result = SpineBindings.bindings.spine_paint_get_offset_x(_ptr);
    return result;
  }

  set offsetX(double value) {
    SpineBindings.bindings.spine_paint_set_offset_x(_ptr, value);
  }

  /// Setup shift on Y for a texture paint before tiling, where 1 is the image's
  /// height. Positive is toward the V axis point.
  double get offsetY {
    final result = SpineBindings.bindings.spine_paint_get_offset_y(_ptr);
    return result;
  }

  set offsetY(double value) {
    SpineBindings.bindings.spine_paint_set_offset_y(_ptr, value);
  }

  /// Setup stops of a gradient, up to 16 position,r,g,b,a groups. Positions are
  /// 0 to 1 and don't decrease.
  ArrayFloat get stops {
    final result = SpineBindings.bindings.spine_paint_get_stops(_ptr);
    return ArrayFloat.fromPointer(result);
  }

  /// Returns false and changes nothing if the length isn't a multiple of 5 or
  /// there are more than 16 stops (the reference runtime throws).
  bool setStops(ArrayFloat stops) {
    final result = SpineBindings.bindings.spine_paint_set_stops(_ptr, stops.nativePtr.cast());
    return result;
  }

  /// The offset in the ShapeAttachment world vertices of the paint's first
  /// anchor point.
  int get anchor {
    final result = SpineBindings.bindings.spine_paint_get_anchor(_ptr);
    return result;
  }

  set anchor(int value) {
    SpineBindings.bindings.spine_paint_set_anchor(_ptr, value);
  }

  /// The name used to find the getSequence() regions for PaintType_Texture.
  String get path {
    final result = SpineBindings.bindings.spine_paint_get_path(_ptr);
    return result.cast<Utf8>().toDartString();
  }

  set path(String value) {
    SpineBindings.bindings.spine_paint_set_path(_ptr, value.toNativeUtf8().cast<Char>());
  }

  /// The sequence that provides texture regions for a texture paint, or NULL.
  /// The paint owns the sequence.
  Sequence? get sequence {
    final result = SpineBindings.bindings.spine_paint_get_sequence(_ptr);
    return result.address == 0 ? null : Sequence.fromPointer(result);
  }

  set sequence(Sequence? value) {
    SpineBindings.bindings.spine_paint_set_sequence(_ptr, value?.sequenceNativePtr ?? Pointer.fromAddress(0));
  }
}
