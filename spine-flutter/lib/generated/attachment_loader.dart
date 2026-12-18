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
import 'bounding_box_attachment.dart';
import 'clipping_attachment.dart';
import 'mesh_attachment.dart';
import 'path_attachment.dart';
import 'point_attachment.dart';
import 'region_attachment.dart';
import 'scissor_attachment.dart';
import 'sequence.dart';
import 'shape_attachment.dart';
import 'skin.dart';

/// Creates attachments for SkeletonJson and SkeletonBinary.
///
/// A method may return NULL to decline the attachment: it is not loaded. If it
/// returns NULL after setting an error with setError(), loading fails with that
/// error instead. When NULL is returned, ownership of the sequence or styles
/// passed to the method stays with the caller, which deletes them: the
/// attachment loader must not keep or delete them. Otherwise ownership passes
/// to the returned attachment.
class AttachmentLoader {
  final Pointer<spine_attachment_loader_wrapper> _ptr;

  AttachmentLoader.fromPointer(this._ptr);

  /// Get the native pointer for FFI calls
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_attachment_loader
  Pointer<spine_attachment_loader_wrapper> get attachmentLoaderNativePtr => _ptr;

  /// The error set by the last failed new*() call, or empty. The skeleton
  /// loaders clear it before each attachment, so only an error set during that
  /// attachment's new*() call (with NULL returned) fails loading.
  String get error {
    final result = SpineBindings.bindings.spine_attachment_loader_get_error(_ptr);
    return result.cast<Utf8>().toDartString();
  }

  /// Sets the error to fail loading when a new*() method returns NULL.
  set error(String value) {
    SpineBindings.bindings.spine_attachment_loader_set_error(_ptr, value.toNativeUtf8().cast<Char>());
  }

  void clearError() {
    SpineBindings.bindings.spine_attachment_loader_clear_error(_ptr);
  }

  /// Returns May be NULL to not load any attachment.
  RegionAttachment? newRegionAttachment(Skin skin, String placeholder, String name, String path, Sequence? sequence) {
    final result = SpineBindings.bindings.spine_attachment_loader_new_region_attachment(
        _ptr,
        skin.skinNativePtr,
        placeholder.toNativeUtf8().cast<Char>(),
        name.toNativeUtf8().cast<Char>(),
        path.toNativeUtf8().cast<Char>(),
        sequence?.sequenceNativePtr ?? Pointer.fromAddress(0));
    return result.address == 0 ? null : RegionAttachment.fromPointer(result);
  }

  /// Returns May be NULL to not load any attachment.
  MeshAttachment? newMeshAttachment(Skin skin, String placeholder, String name, String path, Sequence? sequence) {
    final result = SpineBindings.bindings.spine_attachment_loader_new_mesh_attachment(
        _ptr,
        skin.skinNativePtr,
        placeholder.toNativeUtf8().cast<Char>(),
        name.toNativeUtf8().cast<Char>(),
        path.toNativeUtf8().cast<Char>(),
        sequence?.sequenceNativePtr ?? Pointer.fromAddress(0));
    return result.address == 0 ? null : MeshAttachment.fromPointer(result);
  }

  /// Returns May be NULL to not load any attachment.
  BoundingBoxAttachment? newBoundingBoxAttachment(Skin skin, String placeholder, String name) {
    final result = SpineBindings.bindings.spine_attachment_loader_new_bounding_box_attachment(
        _ptr, skin.skinNativePtr, placeholder.toNativeUtf8().cast<Char>(), name.toNativeUtf8().cast<Char>());
    return result.address == 0 ? null : BoundingBoxAttachment.fromPointer(result);
  }

  /// Returns May be NULL to not load any attachment
  PathAttachment? newPathAttachment(Skin skin, String placeholder, String name) {
    final result = SpineBindings.bindings.spine_attachment_loader_new_path_attachment(
        _ptr, skin.skinNativePtr, placeholder.toNativeUtf8().cast<Char>(), name.toNativeUtf8().cast<Char>());
    return result.address == 0 ? null : PathAttachment.fromPointer(result);
  }

  PointAttachment? newPointAttachment(Skin skin, String placeholder, String name) {
    final result = SpineBindings.bindings.spine_attachment_loader_new_point_attachment(
        _ptr, skin.skinNativePtr, placeholder.toNativeUtf8().cast<Char>(), name.toNativeUtf8().cast<Char>());
    return result.address == 0 ? null : PointAttachment.fromPointer(result);
  }

  ClippingAttachment? newClippingAttachment(Skin skin, String placeholder, String name) {
    final result = SpineBindings.bindings.spine_attachment_loader_new_clipping_attachment(
        _ptr, skin.skinNativePtr, placeholder.toNativeUtf8().cast<Char>(), name.toNativeUtf8().cast<Char>());
    return result.address == 0 ? null : ClippingAttachment.fromPointer(result);
  }

  /// [styles] The Sequence regions for each texture Paint may be resolved. Ownership of the styles passes to the returned shape, else the caller deletes them.
  ///
  /// Returns May be NULL to not load the attachment. In that case NULL should also be returned for linked shapes.
  ShapeAttachment? newShapeAttachment(Skin skin, String placeholder, String name, ArrayStyle styles) {
    final result = SpineBindings.bindings.spine_attachment_loader_new_shape_attachment(_ptr, skin.skinNativePtr,
        placeholder.toNativeUtf8().cast<Char>(), name.toNativeUtf8().cast<Char>(), styles.nativePtr.cast());
    return result.address == 0 ? null : ShapeAttachment.fromPointer(result);
  }

  /// Returns May be NULL to not load the attachment.
  ScissorAttachment? newScissorAttachment(Skin skin, String placeholder, String name) {
    final result = SpineBindings.bindings.spine_attachment_loader_new_scissor_attachment(
        _ptr, skin.skinNativePtr, placeholder.toNativeUtf8().cast<Char>(), name.toNativeUtf8().cast<Char>());
    return result.address == 0 ? null : ScissorAttachment.fromPointer(result);
  }
}
