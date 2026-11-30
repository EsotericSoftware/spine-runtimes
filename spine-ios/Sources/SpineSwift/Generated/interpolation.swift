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

/// Takes a linear value in the range 0-1 and outputs a usually non-linear, interpolated value.
@objc(SpineInterpolation)
@objcMembers
public class Interpolation: NSObject {
    public let _ptr: UnsafeMutableRawPointer

    public init(fromPointer ptr: spine_interpolation) {
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public static func linear() -> Interpolation {
        let result = spine_interpolation_linear()
        return Interpolation(fromPointer: result!)
    }

    /// Aka "smoothstep".
    public static func smooth() -> Interpolation {
        let result = spine_interpolation_smooth()
        return Interpolation(fromPointer: result!)
    }

    /// Slow, then fast.
    public static func slowFast() -> Interpolation {
        let result = spine_interpolation_slow_fast()
        return Interpolation(fromPointer: result!)
    }

    /// Fast, then slow.
    public static func fastSlow() -> Interpolation {
        let result = spine_interpolation_fast_slow()
        return Interpolation(fromPointer: result!)
    }

    public static func circle() -> Interpolation {
        let result = spine_interpolation_circle()
        return Interpolation(fromPointer: result!)
    }

    /// - Parameter a: Alpha value between 0 and 1.
    public func apply(_ a: Float) -> Float {
        let result = spine_interpolation_apply_1(_ptr.assumingMemoryBound(to: spine_interpolation_wrapper.self), a)
        return result
    }

    public func apply2(_ start: Float, _ end: Float, _ a: Float) -> Float {
        let result = spine_interpolation_apply_2(_ptr.assumingMemoryBound(to: spine_interpolation_wrapper.self), start, end, a)
        return result
    }

}