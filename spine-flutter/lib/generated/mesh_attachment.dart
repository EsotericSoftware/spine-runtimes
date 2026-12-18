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
import 'sequence.dart';
import 'texture_region.dart';
import 'vertex_attachment.dart';

/// Attachment that displays a texture region using a mesh.
class MeshAttachment extends VertexAttachment {
  final Pointer<spine_mesh_attachment_wrapper> _ptr;

  MeshAttachment.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_mesh_attachment_cast_to_vertex_attachment(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_mesh_attachment
  Pointer<spine_mesh_attachment_wrapper> get meshAttachmentNativePtr => _ptr;

  factory MeshAttachment(String name, Sequence? sequence) {
    final ptr = SpineBindings.bindings.spine_mesh_attachment_create(
        name.toNativeUtf8().cast<Char>(), sequence?.sequenceNativePtr ?? Pointer.fromAddress(0));
    return MeshAttachment.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_mesh_attachment_dispose(_ptr);
  }

  ArrayFloat get regionUVs {
    final result = SpineBindings.bindings.spine_mesh_attachment_get_region_u_vs(_ptr);
    return ArrayFloat.fromPointer(result);
  }

  set regionUVs(ArrayFloat value) {
    SpineBindings.bindings.spine_mesh_attachment_set_region_u_vs(_ptr, value.nativePtr.cast());
  }

  ArrayUnsignedShort get triangles {
    final result = SpineBindings.bindings.spine_mesh_attachment_get_triangles(_ptr);
    return ArrayUnsignedShort.fromPointer(result);
  }

  set triangles(ArrayUnsignedShort value) {
    SpineBindings.bindings.spine_mesh_attachment_set_triangles(_ptr, value.nativePtr.cast());
  }

  int get hullLength {
    final result = SpineBindings.bindings.spine_mesh_attachment_get_hull_length(_ptr);
    return result;
  }

  set hullLength(int value) {
    SpineBindings.bindings.spine_mesh_attachment_set_hull_length(_ptr, value);
  }

  Sequence get sequence {
    final result = SpineBindings.bindings.spine_mesh_attachment_get_sequence(_ptr);
    return Sequence.fromPointer(result);
  }

  void updateSequence() {
    SpineBindings.bindings.spine_mesh_attachment_update_sequence(_ptr);
  }

  String get path {
    final result = SpineBindings.bindings.spine_mesh_attachment_get_path(_ptr);
    return result.cast<Utf8>().toDartString();
  }

  set path(String value) {
    SpineBindings.bindings.spine_mesh_attachment_set_path(_ptr, value.toNativeUtf8().cast<Char>());
  }

  Color get color {
    final result = SpineBindings.bindings.spine_mesh_attachment_get_color(_ptr);
    return Color.fromPointer(result);
  }

  /// The source mesh if this is a linked mesh, else NULL. A linked mesh shares
  /// the bones, vertices, regionUVs, triangles, hullLength, edges, width, and
  /// height with the source mesh, but may have a different name or path, and
  /// therefore a different texture region.
  MeshAttachment? get sourceMesh {
    final result = SpineBindings.bindings.spine_mesh_attachment_get_source_mesh(_ptr);
    return result.address == 0 ? null : MeshAttachment.fromPointer(result);
  }

  set sourceMesh(MeshAttachment? value) {
    SpineBindings.bindings
        .spine_mesh_attachment_set_source_mesh(_ptr, value?.meshAttachmentNativePtr ?? Pointer.fromAddress(0));
  }

  /// Vertex index pairs describing edges for controlling triangulation, or
  /// empty if nonessential data was not exported. Mesh triangles do not cross
  /// edges. Triangulation is not performed at runtime.
  ArrayUnsignedShort get edges {
    final result = SpineBindings.bindings.spine_mesh_attachment_get_edges(_ptr);
    return ArrayUnsignedShort.fromPointer(result);
  }

  set edges(ArrayUnsignedShort value) {
    SpineBindings.bindings.spine_mesh_attachment_set_edges(_ptr, value.nativePtr.cast());
  }

  double get width {
    final result = SpineBindings.bindings.spine_mesh_attachment_get_width(_ptr);
    return result;
  }

  set width(double value) {
    SpineBindings.bindings.spine_mesh_attachment_set_width(_ptr, value);
  }

  double get height {
    final result = SpineBindings.bindings.spine_mesh_attachment_get_height(_ptr);
    return result;
  }

  set height(double value) {
    SpineBindings.bindings.spine_mesh_attachment_set_height(_ptr, value);
  }

  MeshAttachment newLinkedMesh() {
    final result = SpineBindings.bindings.spine_mesh_attachment_new_linked_mesh(_ptr);
    return MeshAttachment.fromPointer(result);
  }

  /// Computes UVs for a mesh attachment.
  ///
  /// [uvs] Output array for the computed UVs, same length as regionUVs.
  static void computeUVs(TextureRegion? region, ArrayFloat regionUVs, ArrayFloat uvs) {
    SpineBindings.bindings.spine_mesh_attachment_compute_u_vs(
        region?.textureRegionNativePtr ?? Pointer.fromAddress(0), regionUVs.nativePtr.cast(), uvs.nativePtr.cast());
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_mesh_attachment_rtti();
    return Rtti.fromPointer(result);
  }
}
