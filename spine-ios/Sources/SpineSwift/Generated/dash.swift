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

/// A dash pattern: alternating on/off lengths walked along each contour, odd counts flipping parity
/// per cycle.
@objc(SpineDash)
@objcMembers
public class Dash: NSObject {
    public let _ptr: UnsafeMutableRawPointer
    public let _dashPtr: spine_dash

    public init(fromPointer ptr: spine_dash) {
        self._dashPtr = ptr
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public override convenience init() {
        let ptr = spine_dash_create()
        self.init(fromPointer: ptr!)
    }

    public class func from(_ other: Dash) -> Dash {
        let ptr = spine_dash_create2(other._dashPtr)
        return Dash(fromPointer: ptr!)
    }

    /// Alternating on/off lengths. Zero lengths render as dots (the cap shape).
    public var pattern: ArrayFloat {
        get {
            let result = spine_dash_get_pattern(_dashPtr)
        return ArrayFloat(fromPointer: result!)
        }
        set {
            spine_dash_set_pattern(_dashPtr, newValue._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self))
        }
    }

    /// Distance into the pattern where dashing starts.
    public var phase: Float {
        get {
            let result = spine_dash_get_phase(_dashPtr)
        return result
        }
        set {
            spine_dash_set_phase(_dashPtr, newValue)
        }
    }

    /// When true the pattern is scaled per contour so whole periods meet at the seam.
    public var fit: Bool {
        get {
            let result = spine_dash_get_fit(_dashPtr)
        return result
        }
        set {
            spine_dash_set_fit(_dashPtr, newValue)
        }
    }

    public func dispose() {
        spine_dash_dispose(_dashPtr)
    }
}