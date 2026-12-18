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

/// A gradient or texture paint for a Style with anchors.
@objc(SpinePaint)
@objcMembers
public class Paint: NSObject {
    public let _ptr: UnsafeMutableRawPointer
    public let _paintPtr: spine_paint

    public init(fromPointer ptr: spine_paint) {
        self._paintPtr = ptr
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public override convenience init() {
        let ptr = spine_paint_create()
        self.init(fromPointer: ptr!)
    }

    public class func from(_ other: Paint) -> Paint {
        let ptr = spine_paint_create2(other._paintPtr)
        return Paint(fromPointer: ptr!)
    }

    public var type: PaintType {
        get {
            let result = spine_paint_get_type(_paintPtr)
        return PaintType(rawValue: Int32(result.rawValue))!
        }
        set {
            spine_paint_set_type(_paintPtr, spine_paint_type(rawValue: UInt32(newValue.rawValue)))
        }
    }

    /// Tiling for a gradient paint.
    public var tile: Tile {
        get {
            let result = spine_paint_get_tile(_paintPtr)
        return Tile(rawValue: Int32(result.rawValue))!
        }
        set {
            spine_paint_set_tile(_paintPtr, spine_tile(rawValue: UInt32(newValue.rawValue)))
        }
    }

    /// Tiling on X for a texture paint.
    public var tileX: Tile {
        get {
            let result = spine_paint_get_tile_x(_paintPtr)
        return Tile(rawValue: Int32(result.rawValue))!
        }
        set {
            spine_paint_set_tile_x(_paintPtr, spine_tile(rawValue: UInt32(newValue.rawValue)))
        }
    }

    /// Tiling on Y for a texture paint.
    public var tileY: Tile {
        get {
            let result = spine_paint_get_tile_y(_paintPtr)
        return Tile(rawValue: Int32(result.rawValue))!
        }
        set {
            spine_paint_set_tile_y(_paintPtr, spine_tile(rawValue: UInt32(newValue.rawValue)))
        }
    }

    /// Setup shift for a gradient paint before tiling, where 1 is the ramp's length. Positive is
    /// toward the linear end point, outward for radial and focal radial, and counterclockwise (y
    /// up) for conic.
    public var offset: Float {
        get {
            let result = spine_paint_get_offset(_paintPtr)
        return result
        }
        set {
            spine_paint_set_offset(_paintPtr, newValue)
        }
    }

    /// Setup shift on X for a texture paint before tiling, where 1 is the image's width. Positive
    /// is toward the U axis point.
    public var offsetX: Float {
        get {
            let result = spine_paint_get_offset_x(_paintPtr)
        return result
        }
        set {
            spine_paint_set_offset_x(_paintPtr, newValue)
        }
    }

    /// Setup shift on Y for a texture paint before tiling, where 1 is the image's height. Positive
    /// is toward the V axis point.
    public var offsetY: Float {
        get {
            let result = spine_paint_get_offset_y(_paintPtr)
        return result
        }
        set {
            spine_paint_set_offset_y(_paintPtr, newValue)
        }
    }

    /// Setup stops of a gradient, up to 16 position,r,g,b,a groups. Positions are 0 to 1 and don't
    /// decrease.
    public var stops: ArrayFloat {
        let result = spine_paint_get_stops(_paintPtr)
        return ArrayFloat(fromPointer: result!)
    }

    /// The offset in the ShapeAttachment world vertices of the paint's first anchor point.
    public var anchor: Int32 {
        get {
            let result = spine_paint_get_anchor(_paintPtr)
        return result
        }
        set {
            spine_paint_set_anchor(_paintPtr, newValue)
        }
    }

    /// The name used to find the getSequence() regions for PaintType_Texture.
    public var path: String {
        get {
            let result = spine_paint_get_path(_paintPtr)
        return String(cString: result!)
        }
        set {
            spine_paint_set_path(_paintPtr, newValue)
        }
    }

    /// The sequence that provides texture regions for a texture paint, or NULL. The paint owns the
    /// sequence.
    public var sequence: Sequence? {
        get {
            let result = spine_paint_get_sequence(_paintPtr)
        return result.map { Sequence(fromPointer: $0) }
        }
        set {
            spine_paint_set_sequence(_paintPtr, newValue?._sequencePtr)
        }
    }

    /// Returns false and changes nothing if the length isn't a multiple of 5 or there are more than
    /// 16 stops (the reference runtime throws).
    public func setStops(_ stops: ArrayFloat) -> Bool {
        let result = spine_paint_set_stops(_paintPtr, stops._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self))
        return result
    }

    public func dispose() {
        spine_paint_dispose(_paintPtr)
    }
}