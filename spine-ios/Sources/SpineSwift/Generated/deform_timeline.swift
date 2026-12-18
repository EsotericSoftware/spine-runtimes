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

/// Changes SlotPose::getDeform() to deform a VertexAttachment.
@objc(SpineDeformTimeline)
@objcMembers
public class DeformTimeline: PercentTimeline, SlotTimeline {
    public let _deformTimelinePtr: spine_deform_timeline
    public var _slotTimelinePtr: spine_slot_timeline { spine_deform_timeline_cast_to_slot_timeline(_deformTimelinePtr)! }

    @nonobjc
    public init(fromPointer ptr: spine_deform_timeline) {
        self._deformTimelinePtr = ptr
        super.init(fromPointer: spine_deform_timeline_cast_to_percent_timeline(ptr)!)
    }

    public convenience init(_ frameCount: Int, _ bezierCount: Int, _ slotIndex: Int32, _ attachment: VertexAttachment) {
        let ptr = spine_deform_timeline_create(frameCount, bezierCount, slotIndex, attachment._vertexAttachmentPtr)
        self.init(fromPointer: ptr!)
    }

    /// The attachment that will be deformed.
    ///
    /// See VertexAttachment::getTimelineAttachment().
    public var attachment: VertexAttachment {
        let result = spine_deform_timeline_get_attachment(_deformTimelinePtr)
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

    public var slotIndex: Int32 {
        let result = spine_deform_timeline_get_slot_index(_deformTimelinePtr)
        return result
    }

    /// Sets the time and vertices for the specified frame.
    ///
    /// - Parameter frame: Between 0 and frameCount, inclusive.
    /// - Parameter time: The frame time in seconds.
    /// - Parameter vertices: Absolute vertex positions and deform offsets, VertexAttachment::getDeformLength() values.
    public func setFrame(_ frame: Int32, _ time: Float, _ vertices: ArrayFloat) {
        spine_deform_timeline_set_frame(_deformTimelinePtr, frame, time, vertices._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self))
    }

    override public class func rttiStatic() -> Rtti {
        let result = spine_deform_timeline_rtti()
        return Rtti(fromPointer: result!)
    }

    /// Linear search using a stride of 1.
    ///
    /// - Parameter time: Must be >= the first value in frames.
    /// - Parameter last: A value previously returned by this method for these frames to resume the search, or 0.
    ///
    /// - Returns: The index of the last value < = time.
    override public class func search(_ frames: ArrayFloat, _ time: Float, _ last: Int32) -> Int32 {
        let result = spine_deform_timeline_search_1(frames._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self), time, last)
        return result
    }

    /// Linear search using the specified stride.
    ///
    /// - Parameter time: Must be >= the first value in frames.
    /// - Parameter last: A value previously returned by this method for these frames to resume the search, or 0.
    ///
    /// - Returns: The index of the last value < = time.
    override public class func search2(_ frames: ArrayFloat, _ time: Float, _ step: Int32, _ last: Int32) -> Int32 {
        let result = spine_deform_timeline_search_2(frames._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self), time, step, last)
        return result
    }

    public func dispose() {
        spine_deform_timeline_dispose(_deformTimelinePtr)
    }
}