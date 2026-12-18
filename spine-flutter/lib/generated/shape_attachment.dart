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
import 'color.dart';
import 'fill.dart';
import 'stroke.dart';
import 'style.dart';
import 'vertex_attachment.dart';

/// An attachment with contours of quadratic Bezier segments, rendered with fill
/// and stroke styles.
///
/// TODO(render): the renderer side (shape compiling, binning, caches) is not
/// ported. The data model, style block, derived geometry and world bounds are.
class ShapeAttachment extends VertexAttachment {
  final Pointer<spine_shape_attachment_wrapper> _ptr;

  ShapeAttachment.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_shape_attachment_cast_to_vertex_attachment(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_shape_attachment
  Pointer<spine_shape_attachment_wrapper> get shapeAttachmentNativePtr => _ptr;

  factory ShapeAttachment(String name) {
    final ptr = SpineBindings.bindings.spine_shape_attachment_create(name.toNativeUtf8().cast<Char>());
    return ShapeAttachment.fromPointer(ptr);
  }

  /// The shape takes ownership of the styles.
  factory ShapeAttachment.variant2(String name, ArrayStyle styles) {
    final ptr = SpineBindings.bindings
        .spine_shape_attachment_create2(name.toNativeUtf8().cast<Char>(), styles.nativePtr.cast());
    return ShapeAttachment.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_shape_attachment_dispose(_ptr);
  }

  /// Call after changing the style structure to rebuild the setup block from
  /// the styles.
  void updateStyleBlock() {
    SpineBindings.bindings.spine_shape_attachment_update_style_block(_ptr);
  }

  /// Call after changing the vertices or topology to derive the geometry caches
  /// and style bounds, then call it on each linked shape, which copies the
  /// source's geometry. Required before the shape is used again: getters don't
  /// sync (they may be called from multiple threads), debug builds assert, and
  /// the reference runtime throws.
  void modified() {
    SpineBindings.bindings.spine_shape_attachment_modified(_ptr);
  }

  /// The geometry version, unique across attachments, changed by modified(). A
  /// linked shape has its source's version.
  int get version {
    final result = SpineBindings.bindings.spine_shape_attachment_get_version(_ptr);
    return result;
  }

  /// The color the attachment is tinted, to be combined with
  /// SlotPose::getColor().
  Color get color {
    final result = SpineBindings.bindings.spine_shape_attachment_get_color(_ptr);
    return Color.fromPointer(result);
  }

  /// The source shape if this is a linked shape, else NULL.
  ShapeAttachment? get sourceShape {
    final result = SpineBindings.bindings.spine_shape_attachment_get_source_shape(_ptr);
    return result.address == 0 ? null : ShapeAttachment.fromPointer(result);
  }

  /// Sets the source shape, sharing its geometry. Call modified() after.
  set sourceShape(ShapeAttachment? value) {
    SpineBindings.bindings
        .spine_shape_attachment_set_source_shape(_ptr, value?.shapeAttachmentNativePtr ?? Pointer.fromAddress(0));
  }

  /// Returns a new shape with copies of this shape's styles and the source
  /// shape set to this shape's source shape, or this shape if it has none.
  ShapeAttachment newLinkedShape() {
    final result = SpineBindings.bindings.spine_shape_attachment_new_linked_shape(_ptr);
    return ShapeAttachment.fromPointer(result);
  }

  /// The first style with the specified name, or NULL.
  Style? findStyle(String name) {
    final result = SpineBindings.bindings.spine_shape_attachment_find_style(_ptr, name.toNativeUtf8().cast<Char>());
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

  /// Ordered fill and stroke styles, owned by the shape. Call
  /// updateStyleBlock() after changing.
  ArrayStyle get styles {
    final result = SpineBindings.bindings.spine_shape_attachment_get_styles(_ptr);
    return ArrayStyle.fromPointer(result);
  }

  /// Contours as quadratic Beziers: one entry per contour, its first vertex's
  /// index < < 1, with bit 0 set when closed.
  ArrayInt get contours {
    final result = SpineBindings.bindings.spine_shape_attachment_get_contours(_ptr);
    return ArrayInt.fromPointer(result);
  }

  set contours(ArrayInt value) {
    SpineBindings.bindings.spine_shape_attachment_set_contours(_ptr, value.nativePtr.cast());
  }

  /// The number of getVertices() entries that are control points. Anchor points
  /// follow them.
  int get controlLength {
    final result = SpineBindings.bindings.spine_shape_attachment_get_control_length(_ptr);
    return result;
  }

  set controlLength(int value) {
    SpineBindings.bindings.spine_shape_attachment_set_control_length(_ptr, value);
  }

  /// Contours of cubics, converted to quadratics each frame: ascending, unique
  /// indices into getContours(). Empty if none.
  ArrayInt get splitContours {
    final result = SpineBindings.bindings.spine_shape_attachment_get_split_contours(_ptr);
    return ArrayInt.fromPointer(result);
  }

  set splitContours(ArrayInt value) {
    SpineBindings.bindings.spine_shape_attachment_set_split_contours(_ptr, value.nativePtr.cast());
  }

  /// Contours only rigid styles paint: ascending, unique indices into
  /// getContours(). Empty if none.
  ArrayInt get rigidContours {
    final result = SpineBindings.bindings.spine_shape_attachment_get_rigid_contours(_ptr);
    return ArrayInt.fromPointer(result);
  }

  set rigidContours(ArrayInt value) {
    SpineBindings.bindings.spine_shape_attachment_set_rigid_contours(_ptr, value.nativePtr.cast());
  }

  /// The number of styles with a bone (Style::getBone() >= 0).
  int get rigidStyleCount {
    final result = SpineBindings.bindings.spine_shape_attachment_get_rigid_style_count(_ptr);
    return result;
  }

  /// True if a style has a blend mode.
  bool get styleBlends {
    final result = SpineBindings.bindings.spine_shape_attachment_get_style_blends(_ptr);
    return result;
  }

  /// For each contour, then for the anchors at getControlLength(): the
  /// getBones() and getVertices() offsets of its first weighted vertex. Derived
  /// by modified().
  ArrayInt get weightedOffsets {
    final result = SpineBindings.bindings.spine_shape_attachment_get_weighted_offsets(_ptr);
    return ArrayInt.fromPointer(result);
  }

  /// The Skeleton::getBones() indices in getBones(), each once, ascending.
  /// Derived by modified().
  ArrayInt get distinctBones {
    final result = SpineBindings.bindings.spine_shape_attachment_get_distinct_bones(_ptr);
    return ArrayInt.fromPointer(result);
  }

  /// Nonessential cubic contours. Empty if unavailable.
  ArrayInt get cubicContours {
    final result = SpineBindings.bindings.spine_shape_attachment_get_cubic_contours(_ptr);
    return ArrayInt.fromPointer(result);
  }

  set cubicContours(ArrayInt value) {
    SpineBindings.bindings.spine_shape_attachment_set_cubic_contours(_ptr, value.nativePtr.cast());
  }

  /// Nonessential pinned fractional quadratic count per outgoing cubic knot.
  /// Empty if unavailable.
  ArrayFloat get splits {
    final result = SpineBindings.bindings.spine_shape_attachment_get_splits(_ptr);
    return ArrayFloat.fromPointer(result);
  }

  set splits(ArrayFloat value) {
    SpineBindings.bindings.spine_shape_attachment_set_splits(_ptr, value.nativePtr.cast());
  }

  /// Nonessential cubic contour bones for weighted vertices. Empty when
  /// unavailable or no cubic vertices are weighted.
  ArrayInt get cubicBones {
    final result = SpineBindings.bindings.spine_shape_attachment_get_cubic_bones(_ptr);
    return ArrayInt.fromPointer(result);
  }

  set cubicBones(ArrayInt value) {
    SpineBindings.bindings.spine_shape_attachment_set_cubic_bones(_ptr, value.nativePtr.cast());
  }

  /// Nonessential cubic contour vertices. Empty if unavailable.
  ArrayFloat get cubicVertices {
    final result = SpineBindings.bindings.spine_shape_attachment_get_cubic_vertices(_ptr);
    return ArrayFloat.fromPointer(result);
  }

  set cubicVertices(ArrayFloat value) {
    SpineBindings.bindings.spine_shape_attachment_set_cubic_vertices(_ptr, value.nativePtr.cast());
  }

  /// Nonessential number of weighted vertex values at the end of
  /// getCubicVertices() (2 per vertex).
  int get cubicWeightedVertexCount {
    final result = SpineBindings.bindings.spine_shape_attachment_get_cubic_weighted_vertex_count(_ptr);
    return result;
  }

  set cubicWeightedVertexCount(int value) {
    SpineBindings.bindings.spine_shape_attachment_set_cubic_weighted_vertex_count(_ptr, value);
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_shape_attachment_rtti();
    return Rtti.fromPointer(result);
  }
}
