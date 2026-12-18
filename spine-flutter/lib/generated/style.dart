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
import 'rtti.dart';
import 'arrays.dart';
import 'blend_mode.dart';
import 'color.dart';
import 'feather.dart';
import 'fill.dart';
import 'paint.dart';
import 'stroke.dart';
import 'trim.dart';

/// Base fill or stroke style, drawn in attachment order. Setters update setup
/// data and, for keyable values, the style block.
abstract class Style {
  final Pointer<spine_style_wrapper> _ptr;

  Style.fromPointer(this._ptr);

  /// Get the native pointer for FFI calls
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_style
  Pointer<spine_style_wrapper> get styleNativePtr => _ptr;

  Rtti get rtti {
    final result = SpineBindings.bindings.spine_style_get_rtti(_ptr);
    return Rtti.fromPointer(result);
  }

  /// The style name, unique within the attachment.
  String get name {
    final result = SpineBindings.bindings.spine_style_get_name(_ptr);
    return result.cast<Utf8>().toDartString();
  }

  set name(String value) {
    SpineBindings.bindings.spine_style_set_name(_ptr, value.toNativeUtf8().cast<Char>());
  }

  bool get visible {
    final result = SpineBindings.bindings.spine_style_get_visible(_ptr);
    return result;
  }

  set visible(bool value) {
    SpineBindings.bindings.spine_style_set_visible(_ptr, value);
  }

  /// The style's setup color, multiplied by the paints. Mutations don't reach
  /// the style block, use setColor().
  Color get color {
    final result = SpineBindings.bindings.spine_style_get_color(_ptr);
    return Color.fromPointer(result);
  }

  void setColor(double r, double g, double b, double a) {
    SpineBindings.bindings.spine_style_set_color(_ptr, r, g, b, a);
  }

  /// The blend mode used instead of the slot's BlendPose::getBlendMode(), a
  /// simple mode. Not keyable. Only valid if hasBlend() is true.
  BlendMode get blend {
    final result = SpineBindings.bindings.spine_style_get_blend(_ptr);
    return BlendMode.fromValue(result);
  }

  /// False if the slot's blend mode is used.
  bool get hasBlend {
    final result = SpineBindings.bindings.spine_style_has_blend(_ptr);
    return result;
  }

  /// Returns false and changes nothing unless the blend mode is simple: special
  /// blend modes and BlendMode_Hidden are for slots and groups (the reference
  /// runtime throws).
  bool setBlend(BlendMode blend) {
    final result = SpineBindings.bindings.spine_style_set_blend(_ptr, blend.value);
    return result;
  }

  void clearBlend() {
    SpineBindings.bindings.spine_style_clear_blend(_ptr);
  }

  /// The linear, radial, focal radial, or conic paint multiplied with the color
  /// and texture, or NULL. Owned by the style.
  Paint? get gradient {
    final result = SpineBindings.bindings.spine_style_get_gradient(_ptr);
    return result.address == 0 ? null : Paint.fromPointer(result);
  }

  /// Changes the style block layout: call ShapeAttachment::updateStyleBlock()
  /// after. Takes ownership of the paint, except for a texture paint, which is
  /// rejected: returns false, changes nothing and the caller keeps ownership
  /// (the reference runtime throws).
  bool setGradient(Paint? gradient) {
    final result =
        SpineBindings.bindings.spine_style_set_gradient(_ptr, gradient?.paintNativePtr ?? Pointer.fromAddress(0));
    return result;
  }

  /// The texture paint multiplied with the color and gradient, or NULL. Owned
  /// by the style.
  Paint? get texture {
    final result = SpineBindings.bindings.spine_style_get_texture(_ptr);
    return result.address == 0 ? null : Paint.fromPointer(result);
  }

  /// Changes the style block layout: call ShapeAttachment::updateStyleBlock()
  /// after. Takes ownership of the paint, except for a paint that isn't a
  /// texture paint, which is rejected: returns false, changes nothing and the
  /// caller keeps ownership (the reference runtime throws).
  bool setTexture(Paint? texture) {
    final result =
        SpineBindings.bindings.spine_style_set_texture(_ptr, texture?.paintNativePtr ?? Pointer.fromAddress(0));
    return result;
  }

  /// The trim window, or NULL for the whole contours. Owned by the style.
  Trim? get trim {
    final result = SpineBindings.bindings.spine_style_get_trim(_ptr);
    return result.address == 0 ? null : Trim.fromPointer(result);
  }

  /// Changes the style block layout: call ShapeAttachment::updateStyleBlock()
  /// after.
  set trim(Trim? value) {
    SpineBindings.bindings.spine_style_set_trim(_ptr, value?.trimNativePtr ?? Pointer.fromAddress(0));
  }

  /// The feather blur, or NULL for crisp edges. Owned by the style.
  Feather? get feather {
    final result = SpineBindings.bindings.spine_style_get_feather(_ptr);
    return result.address == 0 ? null : Feather.fromPointer(result);
  }

  /// Changes the style block layout: call ShapeAttachment::updateStyleBlock()
  /// after.
  set feather(Feather? value) {
    SpineBindings.bindings.spine_style_set_feather(_ptr, value?.featherNativePtr ?? Pointer.fromAddress(0));
  }

  /// True if stroke widths, dash lengths, and the feather are in shape space,
  /// where bone scale affects them. Otherwise they are in world space, uniform
  /// despite bone scale or shear.
  bool get local {
    final result = SpineBindings.bindings.spine_style_get_local(_ptr);
    return result;
  }

  set local(bool value) {
    SpineBindings.bindings.spine_style_set_local(_ptr, value);
  }

  /// Indices into ShapeAttachment::getContours() of the contours the style
  /// paints, ascending and unique. Only valid if hasContours() is true, else
  /// the style paints all contours.
  ArrayInt get contours {
    final result = SpineBindings.bindings.spine_style_get_contours(_ptr);
    return ArrayInt.fromPointer(result);
  }

  bool get hasContours {
    final result = SpineBindings.bindings.spine_style_has_contours(_ptr);
    return result;
  }

  set contours(ArrayInt value) {
    SpineBindings.bindings.spine_style_set_contours(_ptr, value.nativePtr.cast());
  }

  void clearContours() {
    SpineBindings.bindings.spine_style_clear_contours(_ptr);
  }

  /// True if the style bins in vertical slabs.
  bool get rotated {
    final result = SpineBindings.bindings.spine_style_get_rotated(_ptr);
    return result;
  }

  set rotated(bool value) {
    SpineBindings.bindings.spine_style_set_rotated(_ptr, value);
  }

  /// The index of the bone the style's contours are rigidly bound to, or -1.
  int get bone {
    final result = SpineBindings.bindings.spine_style_get_bone(_ptr);
    return result;
  }

  set bone(int value) {
    SpineBindings.bindings.spine_style_set_bone(_ptr, value);
  }

  /// The style's index in the attachment style block, assigned by
  /// ShapeAttachment::updateStyleBlock().
  int get blockIndex {
    final result = SpineBindings.bindings.spine_style_get_block_index(_ptr);
    return result;
  }

  /// The trim properties' index in the style block, or -1.
  int get blockTrim {
    final result = SpineBindings.bindings.spine_style_get_block_trim(_ptr);
    return result;
  }

  /// The feather strength's index in the style block, or -1 when the style has
  /// no feather.
  int get blockFeather {
    final result = SpineBindings.bindings.spine_style_get_block_feather(_ptr);
    return result;
  }

  /// The gradient properties' index in the style block, or -1 when there is no
  /// gradient.
  int get blockGradient {
    final result = SpineBindings.bindings.spine_style_get_block_gradient(_ptr);
    return result;
  }

  /// The texture properties' index in the style block, or -1 when there is no
  /// texture.
  int get blockTexture {
    final result = SpineBindings.bindings.spine_style_get_block_texture(_ptr);
    return result;
  }

  set trimStart(double value) {
    SpineBindings.bindings.spine_style_set_trim_start(_ptr, value);
  }

  set trimEnd(double value) {
    SpineBindings.bindings.spine_style_set_trim_end(_ptr, value);
  }

  set trimOffset(double value) {
    SpineBindings.bindings.spine_style_set_trim_offset(_ptr, value);
  }

  set featherStrength(double value) {
    SpineBindings.bindings.spine_style_set_feather_strength(_ptr, value);
  }

  set gradientOffset(double value) {
    SpineBindings.bindings.spine_style_set_gradient_offset(_ptr, value);
  }

  set textureOffsetX(double value) {
    SpineBindings.bindings.spine_style_set_texture_offset_x(_ptr, value);
  }

  set textureOffsetY(double value) {
    SpineBindings.bindings.spine_style_set_texture_offset_y(_ptr, value);
  }

  set sequenceIndex(int value) {
    SpineBindings.bindings.spine_style_set_sequence_index(_ptr, value);
  }

  /// Sets a gradient stop. The stop count is not keyable.
  void setStop(int index, double position, double r, double g, double b, double a) {
    SpineBindings.bindings.spine_style_set_stop(_ptr, index, position, r, g, b, a);
  }

  /// Returns a copy of this style.
  Style? copy() {
    final result = SpineBindings.bindings.spine_style_copy(_ptr);
    if (result.address == 0) return null;
    final rtti = SpineBindings.bindings.spine_style_get_rtti(result);
    final className = SpineBindings.bindings.spine_rtti_get_class_name(rtti).cast<Utf8>().toDartString();
    switch (className) {
      case 'Fill':
        final castedPtr = SpineBindings.bindings.spine_style_cast_to_fill(result);
        return Fill.fromPointer(castedPtr);
      case 'Stroke':
        final castedPtr = SpineBindings.bindings.spine_style_cast_to_stroke(result);
        return Stroke.fromPointer(castedPtr);
      default:
        throw UnsupportedError('Unknown concrete type: $className for abstract class Style');
    }
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_style_rtti();
    return Rtti.fromPointer(result);
  }
}
