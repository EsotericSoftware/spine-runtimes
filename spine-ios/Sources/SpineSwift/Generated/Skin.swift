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

/// Stores attachments by slot index and placeholder name. Multiple Skeleton instances can use the
/// same skins, and lookups are safe on multiple threads while the skin isn't modified.
@objc(SpineSkin)
@objcMembers
public class Skin: NSObject {
    public let _ptr: UnsafeMutableRawPointer
    public let _skinPtr: spine_skin

    public init(fromPointer ptr: spine_skin) {
        self._skinPtr = ptr
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public convenience init(_ name: String) {
        let ptr = spine_skin_create(name)
        self.init(fromPointer: ptr!)
    }

    public var bones: ArrayBoneData {
        let result = spine_skin_get_bones(_skinPtr)
        return ArrayBoneData(fromPointer: result!)
    }

    public var constraints: ArrayConstraintData {
        let result = spine_skin_get_constraints(_skinPtr)
        return ArrayConstraintData(fromPointer: result!)
    }

    public var name: String {
        let result = spine_skin_get_name(_skinPtr)
        return String(cString: result!)
    }

    public var color: Color {
        let result = spine_skin_get_color(_skinPtr)
        return Color(fromPointer: result!)
    }

    /// Returns all attachments in insertion order.
    public var getAttachments: ArraySkinEntry {
        let result = spine_skin_get_attachments_1(_skinPtr)
        return ArraySkinEntry(fromPointer: result!)
    }

    /// Adds an attachment to the skin for the specified slot index and placeholder name.
    public func setAttachment(_ slotIndex: Int, _ placeholder: String, _ attachment: Attachment?) {
        spine_skin_set_attachment(_skinPtr, slotIndex, placeholder, attachment?._attachmentPtr)
    }

    /// Adds all attachments, bones, and constraints from the specified skin to this skin.
    public func addSkin(_ other: Skin) {
        spine_skin_add_skin(_skinPtr, other._skinPtr)
    }

    /// Adds all bones and constraints and copies of all attachments from the specified skin to this
    /// skin.
    public func copySkin(_ other: Skin) {
        spine_skin_copy_skin(_skinPtr, other._skinPtr)
    }

    /// Returns the attachment for the specified slot index and placeholder name, or NULL.
    public func getAttachment(_ slotIndex: Int, _ placeholder: String) -> Attachment? {
        let result = spine_skin_get_attachment(_skinPtr, slotIndex, placeholder)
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

    /// Removes the attachment in the skin for the specified slot index and placeholder name, if
    /// any.
    public func removeAttachment(_ slotIndex: Int, _ placeholder: String) {
        spine_skin_remove_attachment(_skinPtr, slotIndex, placeholder)
    }

    public func findAttachmentsForSlot(_ slotIndex: Int, _ attachments: ArrayAttachment) {
        spine_skin_find_attachments_for_slot(_skinPtr, slotIndex, attachments._ptr.assumingMemoryBound(to: spine_array_attachment_wrapper.self))
    }

    /// Clears all attachments, bones, and constraints.
    public func clear() {
        spine_skin_clear(_skinPtr)
    }

    /// Adds all attachments for the specified slot index to the output array.
    public func getAttachments2(_ slotIndex: Int, _ attachments: ArraySkinEntry) {
        spine_skin_get_attachments_2(_skinPtr, slotIndex, attachments._ptr.assumingMemoryBound(to: spine_array_skin_entry_wrapper.self))
    }

    public func dispose() {
        spine_skin_dispose(_skinPtr)
    }
}