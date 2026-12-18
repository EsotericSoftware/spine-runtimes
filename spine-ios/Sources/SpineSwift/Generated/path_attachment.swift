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

/// PathAttachment wrapper
@objc(SpinePathAttachment)
@objcMembers
public class PathAttachment: VertexAttachment {
    public let _pathAttachmentPtr: spine_path_attachment

    @nonobjc
    public init(fromPointer ptr: spine_path_attachment) {
        self._pathAttachmentPtr = ptr
        super.init(fromPointer: spine_path_attachment_cast_to_vertex_attachment(ptr)!)
    }

    public convenience init(_ name: String) {
        let ptr = spine_path_attachment_create(name)
        self.init(fromPointer: ptr!)
    }

    /// The length in the setup pose from the start of the path to the end of each curve.
    public var lengths: ArrayFloat {
        get {
            let result = spine_path_attachment_get_lengths(_pathAttachmentPtr)
        return ArrayFloat(fromPointer: result!)
        }
        set {
            spine_path_attachment_set_lengths(_pathAttachmentPtr, newValue._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self))
        }
    }

    public var closed: Bool {
        get {
            let result = spine_path_attachment_get_closed(_pathAttachmentPtr)
        return result
        }
        set {
            spine_path_attachment_set_closed(_pathAttachmentPtr, newValue)
        }
    }

    /// If true, additional calculations are performed to make computing positions along the path
    /// more accurate so movement along the path has a constant speed.
    public var constantSpeed: Bool {
        get {
            let result = spine_path_attachment_get_constant_speed(_pathAttachmentPtr)
        return result
        }
        set {
            spine_path_attachment_set_constant_speed(_pathAttachmentPtr, newValue)
        }
    }

    public var color: Color {
        let result = spine_path_attachment_get_color(_pathAttachmentPtr)
        return Color(fromPointer: result!)
    }

    /// The distinct getBones() indices in ascending order, empty when there are no weighted
    /// vertices.
    public var influenceBones: ArrayInt {
        let result = spine_path_attachment_get_influence_bones(_pathAttachmentPtr)
        return ArrayInt(fromPointer: result!)
    }

    override public class func rttiStatic() -> Rtti {
        let result = spine_path_attachment_rtti()
        return Rtti(fromPointer: result!)
    }

    public func dispose() {
        spine_path_attachment_dispose(_pathAttachmentPtr)
    }
}