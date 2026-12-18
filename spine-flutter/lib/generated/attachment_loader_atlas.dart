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
import 'atlas.dart';
import 'atlas_region.dart';
import 'attachment_loader_base.dart';

/// An AttachmentLoader that configures attachments using texture regions from
/// an Atlas.
///
/// See
/// https://esotericsoftware.com/spine-loading-skeleton-data#JSON-and-binary-data
/// Loading skeleton data in the Spine Runtimes Guide.
class AttachmentLoaderAtlas extends AttachmentLoaderBase {
  final Pointer<spine_attachment_loader_atlas_wrapper> _ptr;

  AttachmentLoaderAtlas.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_attachment_loader_atlas_cast_to_attachment_loader_base(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_attachment_loader_atlas
  Pointer<spine_attachment_loader_atlas_wrapper> get attachmentLoaderAtlasNativePtr => _ptr;

  factory AttachmentLoaderAtlas(Atlas atlas, bool allowMissingRegions) {
    final ptr = SpineBindings.bindings.spine_attachment_loader_atlas_create(atlas.atlasNativePtr, allowMissingRegions);
    return AttachmentLoaderAtlas.fromPointer(ptr);
  }

  @override
  void dispose() {
    SpineBindings.bindings.spine_attachment_loader_atlas_dispose(_ptr);
  }

  /// If true, findRegion() may return NULL and attachments without regions are
  /// loaded. If false (the default), loading fails with "Region not found in
  /// atlas" when a texture region is missing.
  bool get allowMissingRegions {
    final result = SpineBindings.bindings.spine_attachment_loader_atlas_get_allow_missing_regions(_ptr);
    return result;
  }

  set allowMissingRegions(bool value) {
    SpineBindings.bindings.spine_attachment_loader_atlas_set_allow_missing_regions(_ptr, value);
  }

  /// Compatibility overload that looks up a region by path.
  AtlasRegion? findRegion(String path) {
    final result =
        SpineBindings.bindings.spine_attachment_loader_atlas_find_region(_ptr, path.toNativeUtf8().cast<Char>());
    return result.address == 0 ? null : AtlasRegion.fromPointer(result);
  }
}
