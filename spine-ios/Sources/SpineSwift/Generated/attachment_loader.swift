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

/// Creates attachments for SkeletonJson and SkeletonBinary.
///
/// A method may return NULL to decline the attachment: it is not loaded. If it returns NULL after
/// setting an error with setError(), loading fails with that error instead. When NULL is returned,
/// ownership of the sequence or styles passed to the method stays with the caller, which deletes
/// them: the attachment loader must not keep or delete them. Otherwise ownership passes to the
/// returned attachment.
@objc(SpineAttachmentLoader)
@objcMembers
open class AttachmentLoader: NSObject {
    public let _ptr: UnsafeMutableRawPointer
    public let _attachmentLoaderPtr: spine_attachment_loader

    public init(fromPointer ptr: spine_attachment_loader) {
        self._attachmentLoaderPtr = ptr
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    /// The error set by the last failed new*() call, or empty. The skeleton loaders clear it before
    /// each attachment, so only an error set during that attachment's new*() call (with NULL
    /// returned) fails loading.
    public var error: String {
        get {
            let result = spine_attachment_loader_get_error(_attachmentLoaderPtr)
        return String(cString: result!)
        }
        set {
            spine_attachment_loader_set_error(_attachmentLoaderPtr, newValue)
        }
    }

    public func clearError() {
        spine_attachment_loader_clear_error(_attachmentLoaderPtr)
    }

    /// - Returns: May be NULL to not load any attachment.
    public func newRegionAttachment(_ skin: Skin, _ placeholder: String, _ name: String, _ path: String, _ sequence: Sequence?) -> RegionAttachment? {
        let result = spine_attachment_loader_new_region_attachment(_attachmentLoaderPtr, skin._skinPtr, placeholder, name, path, sequence?._sequencePtr)
        return result.map { RegionAttachment(fromPointer: $0) }
    }

    /// - Returns: May be NULL to not load any attachment.
    public func newMeshAttachment(_ skin: Skin, _ placeholder: String, _ name: String, _ path: String, _ sequence: Sequence?) -> MeshAttachment? {
        let result = spine_attachment_loader_new_mesh_attachment(_attachmentLoaderPtr, skin._skinPtr, placeholder, name, path, sequence?._sequencePtr)
        return result.map { MeshAttachment(fromPointer: $0) }
    }

    /// - Returns: May be NULL to not load any attachment.
    public func newBoundingBoxAttachment(_ skin: Skin, _ placeholder: String, _ name: String) -> BoundingBoxAttachment? {
        let result = spine_attachment_loader_new_bounding_box_attachment(_attachmentLoaderPtr, skin._skinPtr, placeholder, name)
        return result.map { BoundingBoxAttachment(fromPointer: $0) }
    }

    /// - Returns: May be NULL to not load any attachment
    public func newPathAttachment(_ skin: Skin, _ placeholder: String, _ name: String) -> PathAttachment? {
        let result = spine_attachment_loader_new_path_attachment(_attachmentLoaderPtr, skin._skinPtr, placeholder, name)
        return result.map { PathAttachment(fromPointer: $0) }
    }

    public func newPointAttachment(_ skin: Skin, _ placeholder: String, _ name: String) -> PointAttachment? {
        let result = spine_attachment_loader_new_point_attachment(_attachmentLoaderPtr, skin._skinPtr, placeholder, name)
        return result.map { PointAttachment(fromPointer: $0) }
    }

    public func newClippingAttachment(_ skin: Skin, _ placeholder: String, _ name: String) -> ClippingAttachment? {
        let result = spine_attachment_loader_new_clipping_attachment(_attachmentLoaderPtr, skin._skinPtr, placeholder, name)
        return result.map { ClippingAttachment(fromPointer: $0) }
    }

    /// - Parameter styles: The Sequence regions for each texture Paint may be resolved. Ownership of the styles passes to the returned shape, else the caller deletes them.
    ///
    /// - Returns: May be NULL to not load the attachment. In that case NULL should also be returned for linked shapes.
    public func newShapeAttachment(_ skin: Skin, _ placeholder: String, _ name: String, _ styles: ArrayStyle) -> ShapeAttachment? {
        let result = spine_attachment_loader_new_shape_attachment(_attachmentLoaderPtr, skin._skinPtr, placeholder, name, styles._ptr.assumingMemoryBound(to: spine_array_style_wrapper.self))
        return result.map { ShapeAttachment(fromPointer: $0) }
    }

    /// - Returns: May be NULL to not load the attachment.
    public func newScissorAttachment(_ skin: Skin, _ placeholder: String, _ name: String) -> ScissorAttachment? {
        let result = spine_attachment_loader_new_scissor_attachment(_attachmentLoaderPtr, skin._skinPtr, placeholder, name)
        return result.map { ScissorAttachment(fromPointer: $0) }
    }

}