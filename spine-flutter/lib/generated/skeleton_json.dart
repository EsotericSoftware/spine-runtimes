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
import 'attachment_loader.dart';
import 'skeleton_data.dart';
import 'skeleton_loader.dart';

/// Loads skeleton data in the Spine JSON format.
///
/// JSON is human readable but the binary format is much smaller on disk and
/// faster to load. See SkeletonBinary.
///
/// See [Spine JSON format](https://esotericsoftware.com/spine-json-format) and
/// [JSON and binary
/// data](https://esotericsoftware.com/spine-loading-skeleton-data#JSON-and-binary-data)
/// in the Spine Runtimes Guide.
class SkeletonJson extends SkeletonLoader {
  final Pointer<spine_skeleton_json_wrapper> _ptr;

  SkeletonJson.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_skeleton_json_cast_to_skeleton_loader(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_skeleton_json
  Pointer<spine_skeleton_json_wrapper> get skeletonJsonNativePtr => _ptr;

  factory SkeletonJson(Atlas atlas) {
    final ptr = SpineBindings.bindings.spine_skeleton_json_create(atlas.atlasNativePtr);
    return SkeletonJson.fromPointer(ptr);
  }

  factory SkeletonJson.variant2(AttachmentLoader attachmentLoader, bool ownsLoader) {
    final ptr =
        SpineBindings.bindings.spine_skeleton_json_create2(attachmentLoader.attachmentLoaderNativePtr, ownsLoader);
    return SkeletonJson.fromPointer(ptr);
  }

  @override
  void dispose() {
    SpineBindings.bindings.spine_skeleton_json_dispose(_ptr);
  }

  /// Returns NULL on failure, see getError().
  SkeletonData? readSkeletonDataFile(String path) {
    final result =
        SpineBindings.bindings.spine_skeleton_json_read_skeleton_data_file(_ptr, path.toNativeUtf8().cast<Char>());
    return result.address == 0 ? null : SkeletonData.fromPointer(result);
  }

  /// Returns NULL on failure, see getError().
  SkeletonData? readSkeletonData(String json) {
    final result =
        SpineBindings.bindings.spine_skeleton_json_read_skeleton_data(_ptr, json.toNativeUtf8().cast<Char>());
    return result.address == 0 ? null : SkeletonData.fromPointer(result);
  }

  String get error {
    final result = SpineBindings.bindings.spine_skeleton_json_get_error(_ptr);
    return result.cast<Utf8>().toDartString();
  }
}
