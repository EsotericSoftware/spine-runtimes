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

/// Narrows the stroke toward both ends of each open contour it draws, including trim pieces.
@objc(SpineTaper)
@objcMembers
public class Taper: NSObject {
    public let _ptr: UnsafeMutableRawPointer
    public let _taperPtr: spine_taper

    public init(fromPointer ptr: spine_taper) {
        self._taperPtr = ptr
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public override convenience init() {
        let ptr = spine_taper_create()
        self.init(fromPointer: ptr!)
    }

    public class func from(_ other: Taper) -> Taper {
        let ptr = spine_taper_create2(other._taperPtr)
        return Taper(fromPointer: ptr!)
    }

    public var startLength: Float {
        get {
            let result = spine_taper_get_start_length(_taperPtr)
        return result
        }
        set {
            spine_taper_set_start_length(_taperPtr, newValue)
        }
    }

    public var endLength: Float {
        get {
            let result = spine_taper_get_end_length(_taperPtr)
        return result
        }
        set {
            spine_taper_set_end_length(_taperPtr, newValue)
        }
    }

    /// The width at the start, as a fraction of the stroke width from 0 to 1.
    public var startWidth: Float {
        get {
            let result = spine_taper_get_start_width(_taperPtr)
        return result
        }
        set {
            spine_taper_set_start_width(_taperPtr, newValue)
        }
    }

    /// The width at the end, as a fraction of the stroke width from 0 to 1.
    public var endWidth: Float {
        get {
            let result = spine_taper_get_end_width(_taperPtr)
        return result
        }
        set {
            spine_taper_set_end_width(_taperPtr, newValue)
        }
    }

    /// How the start narrows, from -1 to 1: -1 is pointy, 0 linear, and 1 round.
    public var startEase: Float {
        get {
            let result = spine_taper_get_start_ease(_taperPtr)
        return result
        }
        set {
            spine_taper_set_start_ease(_taperPtr, newValue)
        }
    }

    /// How the end narrows, from -1 to 1: -1 is pointy, 0 linear, and 1 round.
    public var endEase: Float {
        get {
            let result = spine_taper_get_end_ease(_taperPtr)
        return result
        }
        set {
            spine_taper_set_end_ease(_taperPtr, newValue)
        }
    }

    /// When true, the lengths are fractions of each contour's length from 0 to 1, else stroke
    /// units.
    public var relative: Bool {
        get {
            let result = spine_taper_get_relative(_taperPtr)
        return result
        }
        set {
            spine_taper_set_relative(_taperPtr, newValue)
        }
    }

    public func dispose() {
        spine_taper_dispose(_taperPtr)
    }
}