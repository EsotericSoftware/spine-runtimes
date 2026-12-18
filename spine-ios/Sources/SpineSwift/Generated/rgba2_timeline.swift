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

/// The base class for timelines that change a light Color, alpha, and the RGB of a dark Color for
/// tint black.
@objc(SpineRgba2Timeline)
@objcMembers
open class Rgba2Timeline: CurveTimeline {
    public let _rgba2TimelinePtr: spine_rgba2_timeline

    @nonobjc
    public init(fromPointer ptr: spine_rgba2_timeline) {
        self._rgba2TimelinePtr = ptr
        super.init(fromPointer: spine_rgba2_timeline_cast_to_curve_timeline(ptr)!)
    }

    /// Sets the time and color for the specified frame.
    ///
    /// - Parameter frame: Between 0 and frameCount, inclusive.
    /// - Parameter time: The frame time in seconds.
    public func setFrame(_ frame: Int32, _ time: Float, _ r: Float, _ g: Float, _ b: Float, _ a: Float, _ r2: Float, _ g2: Float, _ b2: Float) {
        spine_rgba2_timeline_set_frame(_rgba2TimelinePtr, frame, time, r, g, b, a, r2, g2, b2)
    }

    override public class func rttiStatic() -> Rtti {
        let result = spine_rgba2_timeline_rtti()
        return Rtti(fromPointer: result!)
    }

    /// Linear search using a stride of 1.
    ///
    /// - Parameter time: Must be >= the first value in frames.
    /// - Parameter last: A value previously returned by this method for these frames to resume the search, or 0.
    ///
    /// - Returns: The index of the last value < = time.
    override public class func search(_ frames: ArrayFloat, _ time: Float, _ last: Int32) -> Int32 {
        let result = spine_rgba2_timeline_search_1(frames._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self), time, last)
        return result
    }

    /// Linear search using the specified stride.
    ///
    /// - Parameter time: Must be >= the first value in frames.
    /// - Parameter last: A value previously returned by this method for these frames to resume the search, or 0.
    ///
    /// - Returns: The index of the last value < = time.
    override public class func search2(_ frames: ArrayFloat, _ time: Float, _ step: Int32, _ last: Int32) -> Int32 {
        let result = spine_rgba2_timeline_search_2(frames._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self), time, step, last)
        return result
    }

}