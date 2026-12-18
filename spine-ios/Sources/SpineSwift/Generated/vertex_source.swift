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

/// Provides a world transform from 3 vertices of a slot's attachment, for constraints that read a
/// transform from vertices instead of a bone.
@objc(SpineVertexSource)
@objcMembers
public class VertexSource: NSObject {
    public let _ptr: UnsafeMutableRawPointer
    public let _vertexSourcePtr: spine_vertex_source

    public init(fromPointer ptr: spine_vertex_source) {
        self._vertexSourcePtr = ptr
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public convenience init(_ slot: SlotData, _ attachment: VertexAttachment) {
        let ptr = spine_vertex_source_create(slot._slotDataPtr, attachment._vertexAttachmentPtr)
        self.init(fromPointer: ptr!)
    }

    /// The slot whose attachment provides the vertices.
    public var slot: SlotData {
        let result = spine_vertex_source_get_slot(_vertexSourcePtr)
        return SlotData(fromPointer: result!)
    }

    /// The attachment providing the vertices. Call update() after changing.
    public var attachment: VertexAttachment {
        get {
            let result = spine_vertex_source_get_attachment(_vertexSourcePtr)
        let rtti = spine_vertex_attachment_get_rtti(result!)
        let rttiClassName = String(cString: spine_rtti_get_class_name(rtti)!)
        switch rttiClassName {
        case "BoundingBoxAttachment":
            let castedPtr = spine_vertex_attachment_cast_to_bounding_box_attachment(result!)
            return BoundingBoxAttachment(fromPointer: castedPtr!)
        case "ClippingAttachment":
            let castedPtr = spine_vertex_attachment_cast_to_clipping_attachment(result!)
            return ClippingAttachment(fromPointer: castedPtr!)
        case "MeshAttachment":
            let castedPtr = spine_vertex_attachment_cast_to_mesh_attachment(result!)
            return MeshAttachment(fromPointer: castedPtr!)
        case "PathAttachment":
            let castedPtr = spine_vertex_attachment_cast_to_path_attachment(result!)
            return PathAttachment(fromPointer: castedPtr!)
        case "ShapeAttachment":
            let castedPtr = spine_vertex_attachment_cast_to_shape_attachment(result!)
            return ShapeAttachment(fromPointer: castedPtr!)
        default:
            fatalError("Unknown concrete type: \(rttiClassName) for abstract class VertexAttachment")
        }
        }
        set {
            spine_vertex_source_set_attachment(_vertexSourcePtr, newValue._vertexAttachmentPtr)
        }
    }

    /// The indices of the 3 vertices. Call update() after changing.
    public var vertices: ArrayInt {
        let result = spine_vertex_source_get_vertices(_vertexSourcePtr)
        return ArrayInt(fromPointer: result!)
    }

    /// The weight of the first vertex for the position.
    public var weight1: Float {
        let result = spine_vertex_source_get_weight1(_vertexSourcePtr)
        return result
    }

    /// The weight of the second vertex for the position. The third vertex has the remaining weight.
    public var weight2: Float {
        let result = spine_vertex_source_get_weight2(_vertexSourcePtr)
        return result
    }

    /// The edges from the first vertex to the second and third that give the slot bone's transform,
    /// in its coordinate system: x1,y1,x2,y2.
    public var reference: ArrayFloat {
        let result = spine_vertex_source_get_reference(_vertexSourcePtr)
        return ArrayFloat(fromPointer: result!)
    }

    /// Returns true if the attachment is the getAttachment() attachment or a linked mesh or shape
    /// of it.
    public func matches(_ attachment: Attachment?) -> Bool {
        let result = spine_vertex_source_matches(_vertexSourcePtr, attachment?._attachmentPtr)
        return result
    }

    /// Computes derived data. Call after changing the attachment, the getVertices() vertices, or
    /// the attachment's vertices.
    public func update() {
        spine_vertex_source_update(_vertexSourcePtr)
    }

    public func setWeights(_ weight1: Float, _ weight2: Float) {
        spine_vertex_source_set_weights(_vertexSourcePtr, weight1, weight2)
    }

    public func setReference(_ x1: Float, _ y1: Float, _ x2: Float, _ y2: Float) {
        spine_vertex_source_set_reference(_vertexSourcePtr, x1, y1, x2, y2)
    }

    public func dispose() {
        spine_vertex_source_dispose(_vertexSourcePtr)
    }
}