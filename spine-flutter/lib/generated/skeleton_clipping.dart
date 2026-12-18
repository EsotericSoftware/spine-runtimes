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
import 'clipping_attachment.dart';
import 'skeleton.dart';
import 'slot.dart';

/// Clips triangles to a clipping attachment's polygon, or to outside of it for
/// inverse clipping.
class SkeletonClipping {
  final Pointer<spine_skeleton_clipping_wrapper> _ptr;

  SkeletonClipping.fromPointer(this._ptr);

  /// Get the native pointer for FFI calls
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_skeleton_clipping
  Pointer<spine_skeleton_clipping_wrapper> get skeletonClippingNativePtr => _ptr;

  factory SkeletonClipping() {
    final ptr = SpineBindings.bindings.spine_skeleton_clipping_create();
    return SkeletonClipping.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_skeleton_clipping_dispose(_ptr);
  }

  /// Starts clipping with the clipping attachment's world vertices, if clipping
  /// is not already active.
  ///
  /// Returns The number of convex polygons the clip is decomposed into, 0 if clipping did not start. Unlike the reference runtime, which prepares the clip lazily on first use, this prepares (and for concave clips triangulates and decomposes) the clip immediately to return the count.
  int clipStart(Skeleton skeleton, Slot slot, ClippingAttachment? clip) {
    final result = SpineBindings.bindings.spine_skeleton_clipping_clip_start(_ptr, skeleton.skeletonNativePtr,
        slot.slotNativePtr, clip?.clippingAttachmentNativePtr ?? Pointer.fromAddress(0));
    return result;
  }

  bool get isClipping {
    final result = SpineBindings.bindings.spine_skeleton_clipping_is_clipping(_ptr);
    return result;
  }

  /// The active clipping attachment, or NULL.
  ClippingAttachment? get clipAttachment {
    final result = SpineBindings.bindings.spine_skeleton_clipping_get_clip_attachment(_ptr);
    return result.address == 0 ? null : ClippingAttachment.fromPointer(result);
  }

  /// Incremented each time clipping starts.
  int get version {
    final result = SpineBindings.bindings.spine_skeleton_clipping_get_version(_ptr);
    return result;
  }

  /// Inverse set when clipping started.
  bool get inverse {
    final result = SpineBindings.bindings.spine_skeleton_clipping_get_inverse(_ptr);
    return result;
  }

  /// The world space clip polygon, made convex for non-convex inverse clips.
  ArrayFloat get polygon {
    final result = SpineBindings.bindings.spine_skeleton_clipping_get_polygon(_ptr);
    return ArrayFloat.fromPointer(result);
  }

  /// Triangulates getPolygon(), once per clip. The returned array is reused.
  ArrayInt triangulate() {
    final result = SpineBindings.bindings.spine_skeleton_clipping_triangulate(_ptr);
    return ArrayInt.fromPointer(result);
  }

  /// Conservative maximum vertices the clipTriangles methods can output per
  /// source triangle for the active clip. Requires isClipping().
  int maxClippedVertices() {
    final result = SpineBindings.bindings.spine_skeleton_clipping_max_clipped_vertices(_ptr);
    return result;
  }

  ArrayFloat get clippedVertices {
    final result = SpineBindings.bindings.spine_skeleton_clipping_get_clipped_vertices(_ptr);
    return ArrayFloat.fromPointer(result);
  }

  ArrayUnsignedShort get clippedTriangles {
    final result = SpineBindings.bindings.spine_skeleton_clipping_get_clipped_triangles(_ptr);
    return ArrayUnsignedShort.fromPointer(result);
  }

  ArrayFloat get clippedUVs {
    final result = SpineBindings.bindings.spine_skeleton_clipping_get_clipped_u_vs(_ptr);
    return ArrayFloat.fromPointer(result);
  }

  void clipEnd(Slot slot) {
    SpineBindings.bindings.spine_skeleton_clipping_clip_end_1(_ptr, slot.slotNativePtr);
  }

  void clipEnd2() {
    SpineBindings.bindings.spine_skeleton_clipping_clip_end_2(_ptr);
  }

  bool clipTriangles(ArrayFloat vertices, ArrayUnsignedShort triangles, ArrayFloat uvs, int stride) {
    final result = SpineBindings.bindings.spine_skeleton_clipping_clip_triangles_3(
        _ptr, vertices.nativePtr.cast(), triangles.nativePtr.cast(), uvs.nativePtr.cast(), stride);
    return result;
  }
}
