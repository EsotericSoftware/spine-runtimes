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

/// An attachment which is a single point and a rotation. This can be used to spawn projectiles,
/// particles, etc. A bone can be used in similar ways, but a PointAttachment is slightly less
/// expensive to compute and can be hidden, shown, and placed in a skin.
///
/// See https://esotericsoftware.com/spine-points for Point Attachments in the Spine User Guide.
@objc(SpinePointAttachment)
@objcMembers
public class PointAttachment: Attachment {
    public let _pointAttachmentPtr: spine_point_attachment

    @nonobjc
    public init(fromPointer ptr: spine_point_attachment) {
        self._pointAttachmentPtr = ptr
        super.init(fromPointer: spine_point_attachment_cast_to_attachment(ptr)!)
    }

    public convenience init(_ name: String) {
        let ptr = spine_point_attachment_create(name)
        self.init(fromPointer: ptr!)
    }

    /// The local x position.
    public var x: Float {
        get {
            let result = spine_point_attachment_get_x(_pointAttachmentPtr)
        return result
        }
        set {
            spine_point_attachment_set_x(_pointAttachmentPtr, newValue)
        }
    }

    /// The local y position.
    public var y: Float {
        get {
            let result = spine_point_attachment_get_y(_pointAttachmentPtr)
        return result
        }
        set {
            spine_point_attachment_set_y(_pointAttachmentPtr, newValue)
        }
    }

    /// The local rotation in degrees, counter clockwise.
    public var rotation: Float {
        get {
            let result = spine_point_attachment_get_rotation(_pointAttachmentPtr)
        return result
        }
        set {
            spine_point_attachment_set_rotation(_pointAttachmentPtr, newValue)
        }
    }

    public var color: Color {
        let result = spine_point_attachment_get_color(_pointAttachmentPtr)
        return Color(fromPointer: result!)
    }

    /// Computes the world rotation from the local rotation.
    public func computeWorldRotation(_ bone: BonePose) -> Float {
        let result = spine_point_attachment_compute_world_rotation(_pointAttachmentPtr, bone._bonePosePtr)
        return result
    }

    override public class func rttiStatic() -> Rtti {
        let result = spine_point_attachment_rtti()
        return Rtti(fromPointer: result!)
    }

    public func dispose() {
        spine_point_attachment_dispose(_pointAttachmentPtr)
    }
}