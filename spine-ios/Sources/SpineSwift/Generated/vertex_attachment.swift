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

/// Base class for an attachment with vertices that are transformed by one or more bones and can be
/// deformed by SlotPose::getDeform().
@objc(SpineVertexAttachment)
@objcMembers
open class VertexAttachment: Attachment {
    public let _vertexAttachmentPtr: spine_vertex_attachment

    @nonobjc
    public init(fromPointer ptr: spine_vertex_attachment) {
        self._vertexAttachmentPtr = ptr
        super.init(fromPointer: spine_vertex_attachment_cast_to_attachment(ptr)!)
    }

    /// The bones that affect weighted vertices. Empty when getWeightedVertexCount() is zero.
    public var bones: ArrayInt {
        get {
            let result = spine_vertex_attachment_get_bones(_vertexAttachmentPtr)
        return ArrayInt(fromPointer: result!)
        }
        set {
            spine_vertex_attachment_set_bones(_vertexAttachmentPtr, newValue._ptr.assumingMemoryBound(to: spine_array_int_wrapper.self))
        }
    }

    /// First getUnweightedVertexCount() values are x,y pairs. Remaining values are x,y,weight
    /// influence triplets.
    public var vertices: ArrayFloat {
        get {
            let result = spine_vertex_attachment_get_vertices(_vertexAttachmentPtr)
        return ArrayFloat(fromPointer: result!)
        }
        set {
            spine_vertex_attachment_set_vertices(_vertexAttachmentPtr, newValue._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self))
        }
    }

    public var worldVerticesLength: Int {
        get {
            let result = spine_vertex_attachment_get_world_vertices_length(_vertexAttachmentPtr)
        return result
        }
        set {
            spine_vertex_attachment_set_world_vertices_length(_vertexAttachmentPtr, newValue)
        }
    }

    public var weightedVertexCount: Int {
        get {
            let result = spine_vertex_attachment_get_weighted_vertex_count(_vertexAttachmentPtr)
        return result
        }
        set {
            spine_vertex_attachment_set_weighted_vertex_count(_vertexAttachmentPtr, newValue)
        }
    }

    public var unweightedVertexCount: Int {
        let result = spine_vertex_attachment_get_unweighted_vertex_count(_vertexAttachmentPtr)
        return result
    }

    /// The number of deform values required by this attachment.
    public var deformLength: Int {
        let result = spine_vertex_attachment_get_deform_length(_vertexAttachmentPtr)
        return result
    }

    public func copyTo(_ other: VertexAttachment) {
        spine_vertex_attachment_copy_to(_vertexAttachmentPtr, other._vertexAttachmentPtr)
    }

    override public class func rttiStatic() -> Rtti {
        let result = spine_vertex_attachment_rtti()
        return Rtti(fromPointer: result!)
    }

    public func computeWorldVertices(_ skeleton: Skeleton, _ slot: Slot, _ worldVertices: ArrayFloat, _ offset: Int32) {
        spine_vertex_attachment_compute_world_vertices_2(_vertexAttachmentPtr, skeleton._skeletonPtr, slot._slotPtr, worldVertices._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self), offset)
    }

    public func computeWorldVertices2(_ skeleton: Skeleton, _ slot: Slot, _ start: Int32, _ count: Int32, _ worldVertices: ArrayFloat, _ offset: Int32) {
        spine_vertex_attachment_compute_world_vertices_4(_vertexAttachmentPtr, skeleton._skeletonPtr, slot._slotPtr, start, count, worldVertices._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self), offset)
    }

    public func computeWorldVertices3(_ skeleton: Skeleton, _ slot: Slot, _ start: Int, _ count: Int, _ worldVertices: ArrayFloat, _ offset: Int, _ stride: Int) {
        spine_vertex_attachment_compute_world_vertices_7(_vertexAttachmentPtr, skeleton._skeletonPtr, slot._slotPtr, start, count, worldVertices._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self), offset, stride)
    }

}