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

/// Keeps a normalized arc length window [start, end] of a Style's contours, shifted by offset. A
/// fill closes each piece with a straight edge. A stroke is trimmed before any Dash.
@objc(SpineTrim)
@objcMembers
public class Trim: NSObject {
    public let _ptr: UnsafeMutableRawPointer
    public let _trimPtr: spine_trim

    public init(fromPointer ptr: spine_trim) {
        self._trimPtr = ptr
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public override convenience init() {
        let ptr = spine_trim_create()
        self.init(fromPointer: ptr!)
    }

    public class func from(_ other: Trim) -> Trim {
        let ptr = spine_trim_create2(other._trimPtr)
        return Trim(fromPointer: ptr!)
    }

    public var start: Float {
        get {
            let result = spine_trim_get_start(_trimPtr)
        return result
        }
        set {
            spine_trim_set_start(_trimPtr, newValue)
        }
    }

    public var end: Float {
        get {
            let result = spine_trim_get_end(_trimPtr)
        return result
        }
        set {
            spine_trim_set_end(_trimPtr, newValue)
        }
    }

    public var offset: Float {
        get {
            let result = spine_trim_get_offset(_trimPtr)
        return result
        }
        set {
            spine_trim_set_offset(_trimPtr, newValue)
        }
    }

    /// When true all contours are measured as one length, the window can span contours.
    public var sequential: Bool {
        get {
            let result = spine_trim_get_sequential(_trimPtr)
        return result
        }
        set {
            spine_trim_set_sequential(_trimPtr, newValue)
        }
    }

    public func dispose() {
        spine_trim_dispose(_trimPtr)
    }
}