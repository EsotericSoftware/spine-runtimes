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

/// Stores a slot's pose.
@objc(SpineSlotPose)
@objcMembers
public class SlotPose: BlendPose {
    public let _slotPosePtr: spine_slot_pose

    @nonobjc
    public init(fromPointer ptr: spine_slot_pose) {
        self._slotPosePtr = ptr
        super.init(fromPointer: spine_slot_pose_cast_to_blend_pose(ptr)!)
    }

    public convenience init() {
        let ptr = spine_slot_pose_create()
        self.init(fromPointer: ptr!)
    }

    /// The color used to tint the slot's attachment. If a dark color is set, this is used as the
    /// light color for two color tinting.
    public var color: Color {
        let result = spine_slot_pose_get_color(_slotPosePtr)
        return Color(fromPointer: result!)
    }

    /// The dark color used to tint the slot's attachment for two color tinting. The dark color's
    /// alpha is not used.
    public var darkColor: Color {
        let result = spine_slot_pose_get_dark_color(_slotPosePtr)
        return Color(fromPointer: result!)
    }

    /// Returns true if this slot has a dark color.
    public var hasDarkColor: Bool {
        get {
            let result = spine_slot_pose_has_dark_color(_slotPosePtr)
        return result
        }
        set {
            spine_slot_pose_set_has_dark_color(_slotPosePtr, newValue)
        }
    }

    /// The current attachment for the slot, or null if the slot has no attachment.
    public var attachment: Attachment? {
        get {
            let result = spine_slot_pose_get_attachment(_slotPosePtr)
        guard let ptr = result else { return nil }
        let rtti = spine_attachment_get_rtti(ptr)
        let rttiClassName = String(cString: spine_rtti_get_class_name(rtti)!)
        switch rttiClassName {
        case "BoundingBoxAttachment":
            let castedPtr = spine_attachment_cast_to_bounding_box_attachment(ptr)
            return BoundingBoxAttachment(fromPointer: castedPtr!)
        case "ClippingAttachment":
            let castedPtr = spine_attachment_cast_to_clipping_attachment(ptr)
            return ClippingAttachment(fromPointer: castedPtr!)
        case "MeshAttachment":
            let castedPtr = spine_attachment_cast_to_mesh_attachment(ptr)
            return MeshAttachment(fromPointer: castedPtr!)
        case "PathAttachment":
            let castedPtr = spine_attachment_cast_to_path_attachment(ptr)
            return PathAttachment(fromPointer: castedPtr!)
        case "PointAttachment":
            let castedPtr = spine_attachment_cast_to_point_attachment(ptr)
            return PointAttachment(fromPointer: castedPtr!)
        case "RegionAttachment":
            let castedPtr = spine_attachment_cast_to_region_attachment(ptr)
            return RegionAttachment(fromPointer: castedPtr!)
        case "ScissorAttachment":
            let castedPtr = spine_attachment_cast_to_scissor_attachment(ptr)
            return ScissorAttachment(fromPointer: castedPtr!)
        case "ShapeAttachment":
            let castedPtr = spine_attachment_cast_to_shape_attachment(ptr)
            return ShapeAttachment(fromPointer: castedPtr!)
        default:
            fatalError("Unknown concrete type: \(rttiClassName) for abstract class Attachment")
        }
        }
        set {
            spine_slot_pose_set_attachment(_slotPosePtr, newValue?._attachmentPtr)
        }
    }

    /// The index of the texture region to display when the slot's attachment has a Sequence. -1
    /// represents the Sequence::getSetupIndex().
    public var sequenceIndex: Int32 {
        get {
            let result = spine_slot_pose_get_sequence_index(_slotPosePtr)
        return result
        }
        set {
            spine_slot_pose_set_sequence_index(_slotPosePtr, newValue)
        }
    }

    /// Values to deform the slot's attachment. For an unweighted mesh, the entries are local
    /// positions for each vertex. For a weighted mesh, the entries are an offset for each vertex
    /// which will be added to the mesh's local vertex positions.
    ///
    /// See VertexAttachment::computeWorldVertices() and DeformTimeline.
    public var deform: ArrayFloat {
        let result = spine_slot_pose_get_deform(_slotPosePtr)
        return ArrayFloat(fromPointer: result!)
    }

    /// The values of the attachment's keyable properties for this slot: the attachment's
    /// Attachment::getSetupBlock() until a value is written, then the slot's own copy. Empty when
    /// the attachment has no keyable properties (see hasBlock()). Don't modify it: use
    /// setBlockValue() or writableBlock().
    public var block: ArrayFloat {
        let result = spine_slot_pose_get_block(_slotPosePtr)
        return ArrayFloat(fromPointer: result!)
    }

    /// False when the slot has no block, ie the attachment has no keyable properties or there is no
    /// attachment.
    public var hasBlock: Bool {
        let result = spine_slot_pose_has_block(_slotPosePtr)
        return result
    }

    public func set(_ pose: SlotPose) {
        spine_slot_pose_set(_slotPosePtr, pose._slotPosePtr)
    }

    /// - Parameter copy: False when all values will be replaced, so an aliased deform is not copied.
    public func writableDeform(_ copy: Bool) -> ArrayFloat {
        let result = spine_slot_pose_writable_deform(_slotPosePtr, copy)
        return ArrayFloat(fromPointer: result!)
    }

    /// Writes a keyable property for this slot (writableBlock()), overriding the setup value as
    /// timelines do. The block index addresses the property, eg stroke.getBlockIndex() +
    /// Stroke::WIDTH, Style::getBlockFeather(), or ScissorAttachment::WIDTH.
    public func setBlockValue(_ blockIndex: Int32, _ value: Float) {
        spine_slot_pose_set_block_value(_slotPosePtr, blockIndex, value)
    }

    /// Ensures the block is the slot's own writable copy, copying setup values on first use (copy
    /// on write).
    public func writableBlock() -> ArrayFloat {
        let result = spine_slot_pose_writable_block(_slotPosePtr)
        return ArrayFloat(fromPointer: result!)
    }

    /// Sets the block to setup pose values.
    public func setupPoseBlock() {
        spine_slot_pose_setup_pose_block(_slotPosePtr)
    }

    public override func dispose() {
        spine_slot_pose_dispose(_slotPosePtr)
    }
}