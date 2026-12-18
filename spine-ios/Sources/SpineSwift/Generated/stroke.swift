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

/// A ShapeAttachment style that strokes the shape's contours. Open contours get caps, closed
/// contours stroke the loop.
@objc(SpineStroke)
@objcMembers
public class Stroke: Style {
    public let _strokePtr: spine_stroke

    @nonobjc
    public init(fromPointer ptr: spine_stroke) {
        self._strokePtr = ptr
        super.init(fromPointer: spine_stroke_cast_to_style(ptr)!)
    }

    public convenience init() {
        let ptr = spine_stroke_create()
        self.init(fromPointer: ptr!)
    }

    public class func from(_ other: Stroke) -> Stroke {
        let ptr = spine_stroke_create2(other._strokePtr)
        return Stroke(fromPointer: ptr!)
    }

    /// The stroke width. For a getLocal() stroke in the shape's coordinates, else in world
    /// coordinates.
    public var width: Float {
        get {
            let result = spine_stroke_get_width(_strokePtr)
        return result
        }
        set {
            spine_stroke_set_width(_strokePtr, newValue)
        }
    }

    public var join: Join {
        get {
            let result = spine_stroke_get_join(_strokePtr)
        return Join(rawValue: Int32(result.rawValue))!
        }
        set {
            spine_stroke_set_join(_strokePtr, spine_join(rawValue: UInt32(newValue.rawValue)))
        }
    }

    public var cap: Cap {
        get {
            let result = spine_stroke_get_cap(_strokePtr)
        return Cap(rawValue: Int32(result.rawValue))!
        }
        set {
            spine_stroke_set_cap(_strokePtr, spine_cap(rawValue: UInt32(newValue.rawValue)))
        }
    }

    public var align: Align {
        get {
            let result = spine_stroke_get_align(_strokePtr)
        return Align(rawValue: Int32(result.rawValue))!
        }
        set {
            spine_stroke_set_align(_strokePtr, spine_align(rawValue: UInt32(newValue.rawValue)))
        }
    }

    /// Maximum miter or miter-clip length in stroke widths.
    public var miterLimit: Float {
        get {
            let result = spine_stroke_get_miter_limit(_strokePtr)
        return result
        }
        set {
            spine_stroke_set_miter_limit(_strokePtr, newValue)
        }
    }

    /// The dash pattern, or NULL for a solid stroke. Owned by the stroke.
    public var dash: Dash? {
        get {
            let result = spine_stroke_get_dash(_strokePtr)
        return result.map { Dash(fromPointer: $0) }
        }
        set {
            spine_stroke_set_dash(_strokePtr, newValue?._dashPtr)
        }
    }

    /// The taper, or NULL for a uniform width. Owned by the stroke.
    public var taper: Taper? {
        get {
            let result = spine_stroke_get_taper(_strokePtr)
        return result.map { Taper(fromPointer: $0) }
        }
        set {
            spine_stroke_set_taper(_strokePtr, newValue?._taperPtr)
        }
    }

    /// The dash properties' index in the style block, or -1.
    public var blockDash: Int32 {
        let result = spine_stroke_get_block_dash(_strokePtr)
        return result
    }

    /// The taper properties' index in the style block, or -1.
    public var blockTaper: Int32 {
        let result = spine_stroke_get_block_taper(_strokePtr)
        return result
    }

    public var dashPhase: Float {
        get { fatalError("Setter-only property") }
        set(newValue) {
            spine_stroke_set_dash_phase(_strokePtr, newValue)
        }
    }

    /// Sets a dash length. The pattern count is not keyable.
    public func setDashLength(_ index: Int32, _ length: Float) {
        spine_stroke_set_dash_length(_strokePtr, index, length)
    }

    public func setTaperStart(_ length: Float, _ width: Float, _ ease: Float) {
        spine_stroke_set_taper_start(_strokePtr, length, width, ease)
    }

    public func setTaperEnd(_ length: Float, _ width: Float, _ ease: Float) {
        spine_stroke_set_taper_end(_strokePtr, length, width, ease)
    }

    public class func reach(_ width: Float, _ join: Join, _ miterLimit: Float) -> Float {
        let result = spine_stroke_reach(width, spine_join(rawValue: UInt32(join.rawValue)), miterLimit)
        return result
    }

    override public class func rttiStatic() -> Rtti {
        let result = spine_stroke_rtti()
        return Rtti(fromPointer: result!)
    }

    public func dispose() {
        spine_stroke_dispose(_strokePtr)
    }
}