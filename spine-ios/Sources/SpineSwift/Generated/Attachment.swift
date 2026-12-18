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

/// The base class for all attachments. Multiple Skeleton instances, slots, or skins can use the
/// same attachments.
@objc(SpineAttachment)
@objcMembers
open class Attachment: NSObject {
    public let _ptr: UnsafeMutableRawPointer
    public let _attachmentPtr: spine_attachment

    public init(fromPointer ptr: spine_attachment) {
        self._attachmentPtr = ptr
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public var rtti: Rtti {
        let result = spine_attachment_get_rtti(_attachmentPtr)
        return Rtti(fromPointer: result!)
    }

    /// Ordered group memberships, outer to inner. Only used if hasGroups() is true, else the
    /// attachment inherits the slot's groups.
    public var groups: ArrayGroupData {
        get {
            let result = spine_attachment_get_groups(_attachmentPtr)
        return ArrayGroupData(fromPointer: result!)
        }
        set {
            spine_attachment_set_groups(_attachmentPtr, newValue._ptr.assumingMemoryBound(to: spine_array_group_data_wrapper.self))
        }
    }

    /// False means the attachment inherits its slot's groups. True with an empty array means no
    /// group memberships.
    public var hasGroups: Bool {
        let result = spine_attachment_has_groups(_attachmentPtr)
        return result
    }

    public var name: String {
        let result = spine_attachment_get_name(_attachmentPtr)
        return String(cString: result!)
    }

    /// Returns a unique ID for this attachment.
    public var id: Int32 {
        let result = spine_attachment_get_id(_attachmentPtr)
        return result
    }

    public var timelineAttachment: Attachment? {
        get {
            let result = spine_attachment_get_timeline_attachment(_attachmentPtr)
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
            spine_attachment_set_timeline_attachment(_attachmentPtr, newValue?._attachmentPtr)
        }
    }

    public var timelineSlots: ArrayInt {
        get {
            let result = spine_attachment_get_timeline_slots(_attachmentPtr)
        return ArrayInt(fromPointer: result!)
        }
        set {
            spine_attachment_set_timeline_slots(_attachmentPtr, newValue._ptr.assumingMemoryBound(to: spine_array_int_wrapper.self))
        }
    }

    /// The setup values of the attachment's keyable properties, or an empty array if the attachment
    /// has none.
    public var setupBlock: ArrayFloat {
        let result = spine_attachment_get_setup_block(_attachmentPtr)
        return ArrayFloat(fromPointer: result!)
    }

    /// False if the attachment has no keyable properties, in which case getSetupBlock() is empty.
    public var hasSetupBlock: Bool {
        let result = spine_attachment_has_setup_block(_attachmentPtr)
        return result
    }

    public var refCount: Int32 {
        let result = spine_attachment_get_ref_count(_attachmentPtr)
        return result
    }

    public func clearGroups() {
        spine_attachment_clear_groups(_attachmentPtr)
    }

    public func copyAttachment() -> Attachment {
        let result = spine_attachment_copy(_attachmentPtr)
        let rtti = spine_attachment_get_rtti(result!)
        let rttiClassName = String(cString: spine_rtti_get_class_name(rtti)!)
        switch rttiClassName {
        case "BoundingBoxAttachment":
            let castedPtr = spine_attachment_cast_to_bounding_box_attachment(result!)
            return BoundingBoxAttachment(fromPointer: castedPtr!)
        case "ClippingAttachment":
            let castedPtr = spine_attachment_cast_to_clipping_attachment(result!)
            return ClippingAttachment(fromPointer: castedPtr!)
        case "MeshAttachment":
            let castedPtr = spine_attachment_cast_to_mesh_attachment(result!)
            return MeshAttachment(fromPointer: castedPtr!)
        case "PathAttachment":
            let castedPtr = spine_attachment_cast_to_path_attachment(result!)
            return PathAttachment(fromPointer: castedPtr!)
        case "PointAttachment":
            let castedPtr = spine_attachment_cast_to_point_attachment(result!)
            return PointAttachment(fromPointer: castedPtr!)
        case "RegionAttachment":
            let castedPtr = spine_attachment_cast_to_region_attachment(result!)
            return RegionAttachment(fromPointer: castedPtr!)
        case "ScissorAttachment":
            let castedPtr = spine_attachment_cast_to_scissor_attachment(result!)
            return ScissorAttachment(fromPointer: castedPtr!)
        case "ShapeAttachment":
            let castedPtr = spine_attachment_cast_to_shape_attachment(result!)
            return ShapeAttachment(fromPointer: castedPtr!)
        default:
            fatalError("Unknown concrete type: \(rttiClassName) for abstract class Attachment")
        }
    }

    /// Returns true if the slotIndex or any getTimelineSlots() have an attachment whose
    /// getTimelineAttachment() is this attachment.
    ///
    /// - Parameter slots: The Skeleton::getSlots().
    /// - Parameter slotIndex: The timeline's primary slot index.
    public func isTimelineActive(_ slots: ArraySlot, _ slotIndex: Int32, _ appliedPose: Bool) -> Bool {
        let result = spine_attachment_is_timeline_active(_attachmentPtr, slots._ptr.assumingMemoryBound(to: spine_array_slot_wrapper.self), slotIndex, appliedPose)
        return result
    }

    public func reference() {
        spine_attachment_reference(_attachmentPtr)
    }

    public func dereference() {
        spine_attachment_dereference(_attachmentPtr)
    }

    public class func rttiStatic() -> Rtti {
        let result = spine_attachment_rtti()
        return Rtti(fromPointer: result!)
    }

}