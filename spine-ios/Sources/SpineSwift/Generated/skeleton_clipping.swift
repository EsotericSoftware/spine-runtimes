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

import Foundation
import SpineC

/// Clips triangles to a clipping attachment's polygon, or to outside of it for inverse clipping.
@objc(SpineSkeletonClipping)
@objcMembers
public class SkeletonClipping: NSObject {
    public let _ptr: UnsafeMutableRawPointer
    public let _skeletonClippingPtr: spine_skeleton_clipping

    public init(fromPointer ptr: spine_skeleton_clipping) {
        self._skeletonClippingPtr = ptr
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public override convenience init() {
        let ptr = spine_skeleton_clipping_create()
        self.init(fromPointer: ptr!)
    }

    public var isClipping: Bool {
        let result = spine_skeleton_clipping_is_clipping(_skeletonClippingPtr)
        return result
    }

    /// The active clipping attachment, or NULL.
    public var clipAttachment: ClippingAttachment? {
        let result = spine_skeleton_clipping_get_clip_attachment(_skeletonClippingPtr)
        return result.map { ClippingAttachment(fromPointer: $0) }
    }

    /// Incremented each time clipping starts.
    public var version: Int32 {
        let result = spine_skeleton_clipping_get_version(_skeletonClippingPtr)
        return result
    }

    /// Inverse set when clipping started.
    public var inverse: Bool {
        let result = spine_skeleton_clipping_get_inverse(_skeletonClippingPtr)
        return result
    }

    /// The world space clip polygon, made convex for non-convex inverse clips.
    public var polygon: ArrayFloat {
        let result = spine_skeleton_clipping_get_polygon(_skeletonClippingPtr)
        return ArrayFloat(fromPointer: result!)
    }

    public var clippedVertices: ArrayFloat {
        let result = spine_skeleton_clipping_get_clipped_vertices(_skeletonClippingPtr)
        return ArrayFloat(fromPointer: result!)
    }

    public var clippedTriangles: ArrayUnsignedShort {
        let result = spine_skeleton_clipping_get_clipped_triangles(_skeletonClippingPtr)
        return ArrayUnsignedShort(fromPointer: result!)
    }

    public var clippedUVs: ArrayFloat {
        let result = spine_skeleton_clipping_get_clipped_u_vs(_skeletonClippingPtr)
        return ArrayFloat(fromPointer: result!)
    }

    /// Starts clipping with the clipping attachment's world vertices, if clipping is not already
    /// active.
    ///
    /// - Returns: The number of convex polygons the clip is decomposed into, 0 if clipping did not start. Unlike the reference runtime, which prepares the clip lazily on first use, this prepares (and for concave clips triangulates and decomposes) the clip immediately to return the count.
    public func clipStart(_ skeleton: Skeleton, _ slot: Slot, _ clip: ClippingAttachment?) -> Int {
        let result = spine_skeleton_clipping_clip_start(_skeletonClippingPtr, skeleton._skeletonPtr, slot._slotPtr, clip?._clippingAttachmentPtr)
        return result
    }

    /// Triangulates getPolygon(), once per clip. The returned array is reused.
    public func triangulate() -> ArrayInt {
        let result = spine_skeleton_clipping_triangulate(_skeletonClippingPtr)
        return ArrayInt(fromPointer: result!)
    }

    /// Conservative maximum vertices the clipTriangles methods can output per source triangle for
    /// the active clip. Requires isClipping().
    public func maxClippedVertices() -> Int32 {
        let result = spine_skeleton_clipping_max_clipped_vertices(_skeletonClippingPtr)
        return result
    }

    public func clipEnd(_ slot: Slot) {
        spine_skeleton_clipping_clip_end_1(_skeletonClippingPtr, slot._slotPtr)
    }

    public func clipEnd2() {
        spine_skeleton_clipping_clip_end_2(_skeletonClippingPtr)
    }

    public func clipTriangles(_ vertices: ArrayFloat, _ triangles: ArrayUnsignedShort, _ uvs: ArrayFloat, _ stride: Int) -> Bool {
        let result = spine_skeleton_clipping_clip_triangles_3(_skeletonClippingPtr, vertices._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self), triangles._ptr.assumingMemoryBound(to: spine_array_unsigned_short_wrapper.self), uvs._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self), stride)
        return result
    }

    public func dispose() {
        spine_skeleton_clipping_dispose(_skeletonClippingPtr)
    }
}