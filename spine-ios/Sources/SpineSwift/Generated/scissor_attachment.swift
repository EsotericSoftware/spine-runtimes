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

/// An attachment that clips rendering to an axis aligned rectangle, from its slot to the end slot.
@objc(SpineScissorAttachment)
@objcMembers
public class ScissorAttachment: Attachment {
    public let _scissorAttachmentPtr: spine_scissor_attachment

    @nonobjc
    public init(fromPointer ptr: spine_scissor_attachment) {
        self._scissorAttachmentPtr = ptr
        super.init(fromPointer: spine_scissor_attachment_cast_to_attachment(ptr)!)
    }

    public convenience init(_ name: String) {
        let ptr = spine_scissor_attachment_create(name)
        self.init(fromPointer: ptr!)
    }

    /// Clipping is performed between the scissor's slot and the end slot. If NULL, clipping is done
    /// until the end of the skeleton's rendering.
    public var endSlot: SlotData? {
        get {
            let result = spine_scissor_attachment_get_end_slot(_scissorAttachmentPtr)
        return result.map { SlotData(fromPointer: $0) }
        }
        set {
            spine_scissor_attachment_set_end_slot(_scissorAttachmentPtr, newValue?._slotDataPtr)
        }
    }

    /// The bottom left corner's x position relative to the bone's world position, in skeleton axes.
    public var x: Float {
        get {
            let result = spine_scissor_attachment_get_x(_scissorAttachmentPtr)
        return result
        }
        set {
            spine_scissor_attachment_set_x(_scissorAttachmentPtr, newValue)
        }
    }

    /// The bottom left corner's y position relative to the bone's world position, in skeleton axes.
    public var y: Float {
        get {
            let result = spine_scissor_attachment_get_y(_scissorAttachmentPtr)
        return result
        }
        set {
            spine_scissor_attachment_set_y(_scissorAttachmentPtr, newValue)
        }
    }

    /// The setup pose width.
    public var width: Float {
        get {
            let result = spine_scissor_attachment_get_width(_scissorAttachmentPtr)
        return result
        }
        set {
            spine_scissor_attachment_set_width(_scissorAttachmentPtr, newValue)
        }
    }

    /// The setup pose height.
    public var height: Float {
        get {
            let result = spine_scissor_attachment_get_height(_scissorAttachmentPtr)
        return result
        }
        set {
            spine_scissor_attachment_set_height(_scissorAttachmentPtr, newValue)
        }
    }

    /// The color of the scissor attachment as it was in Spine, or a default color if nonessential
    /// data was not exported.
    public var color: Color {
        let result = spine_scissor_attachment_get_color(_scissorAttachmentPtr)
        return Color(fromPointer: result!)
    }

    override public class func rttiStatic() -> Rtti {
        let result = spine_scissor_attachment_rtti()
        return Rtti(fromPointer: result!)
    }

    public func dispose() {
        spine_scissor_attachment_dispose(_scissorAttachmentPtr)
    }
}