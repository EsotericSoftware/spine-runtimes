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

/// Color wrapper
@objc(SpineColor)
@objcMembers
public class Color: NSObject {
    public let _ptr: UnsafeMutableRawPointer

    public init(fromPointer ptr: spine_color) {
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public override convenience init() {
        let ptr = spine_color_create()
        self.init(fromPointer: ptr!)
    }

    public static func fromRGBA(_ r: Float, _ g: Float, _ b: Float, _ a: Float) -> Color {
        let ptr = spine_color_create2(r, g, b, a)
        return Color(fromPointer: ptr!)
    }

    public var r: Float {
        get {
            let result = spine_color_get_r(_ptr.assumingMemoryBound(to: spine_color_wrapper.self))
        return result
        }
        set {
            spine_color_set_r(_ptr.assumingMemoryBound(to: spine_color_wrapper.self), newValue)
        }
    }

    public var g: Float {
        get {
            let result = spine_color_get_g(_ptr.assumingMemoryBound(to: spine_color_wrapper.self))
        return result
        }
        set {
            spine_color_set_g(_ptr.assumingMemoryBound(to: spine_color_wrapper.self), newValue)
        }
    }

    public var b: Float {
        get {
            let result = spine_color_get_b(_ptr.assumingMemoryBound(to: spine_color_wrapper.self))
        return result
        }
        set {
            spine_color_set_b(_ptr.assumingMemoryBound(to: spine_color_wrapper.self), newValue)
        }
    }

    public var a: Float {
        get {
            let result = spine_color_get_a(_ptr.assumingMemoryBound(to: spine_color_wrapper.self))
        return result
        }
        set {
            spine_color_set_a(_ptr.assumingMemoryBound(to: spine_color_wrapper.self), newValue)
        }
    }

    public func clamp() -> Color {
        let result = spine_color_clamp(_ptr.assumingMemoryBound(to: spine_color_wrapper.self))
        return Color(fromPointer: result!)
    }

    public static func parseHex(_ value: String, _ index: Int) -> Float {
        let result = spine_color_parse_hex(value, index)
        return result
    }

    /// Convert packed RGBA8888 integer to Color
    public func rgba8888ToColor(_ value: Int32) {
        spine_color_rgba8888_to_color(_ptr.assumingMemoryBound(to: spine_color_wrapper.self), value)
    }

    /// Convert packed RGB888 integer to Color (no alpha)
    public func rgb888ToColor(_ value: Int32) {
        spine_color_rgb888_to_color(_ptr.assumingMemoryBound(to: spine_color_wrapper.self), value)
    }

    public func set(_ _r: Float, _ _g: Float, _ _b: Float, _ _a: Float) -> Color {
        let result = spine_color_set_1(_ptr.assumingMemoryBound(to: spine_color_wrapper.self), _r, _g, _b, _a)
        return Color(fromPointer: result!)
    }

    public func set2(_ _r: Float, _ _g: Float, _ _b: Float) -> Color {
        let result = spine_color_set_2(_ptr.assumingMemoryBound(to: spine_color_wrapper.self), _r, _g, _b)
        return Color(fromPointer: result!)
    }

    public func set3(_ other: Color) -> Color {
        let result = spine_color_set_3(_ptr.assumingMemoryBound(to: spine_color_wrapper.self), other._ptr.assumingMemoryBound(to: spine_color_wrapper.self))
        return Color(fromPointer: result!)
    }

    public func add(_ _r: Float, _ _g: Float, _ _b: Float, _ _a: Float) -> Color {
        let result = spine_color_add_1(_ptr.assumingMemoryBound(to: spine_color_wrapper.self), _r, _g, _b, _a)
        return Color(fromPointer: result!)
    }

    public func add2(_ _r: Float, _ _g: Float, _ _b: Float) -> Color {
        let result = spine_color_add_2(_ptr.assumingMemoryBound(to: spine_color_wrapper.self), _r, _g, _b)
        return Color(fromPointer: result!)
    }

    public func add3(_ other: Color) -> Color {
        let result = spine_color_add_3(_ptr.assumingMemoryBound(to: spine_color_wrapper.self), other._ptr.assumingMemoryBound(to: spine_color_wrapper.self))
        return Color(fromPointer: result!)
    }

    public func dispose() {
        spine_color_dispose(_ptr.assumingMemoryBound(to: spine_color_wrapper.self))
    }
}