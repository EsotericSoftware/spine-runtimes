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

/// The base class for timelines that interpolate between frame values using stepped, linear, or a
/// Bezier curve.
@objc(SpineCurveTimeline)
@objcMembers
open class CurveTimeline: Timeline {
    public let _curveTimelinePtr: spine_curve_timeline

    @nonobjc
    public init(fromPointer ptr: spine_curve_timeline) {
        self._curveTimelinePtr = ptr
        super.init(fromPointer: spine_curve_timeline_cast_to_timeline(ptr)!)
    }

    /// Sets the specified frame to linear interpolation.
    ///
    /// - Parameter newValue: Between 0 and frameCount - 1, inclusive.
    public var linear: Int {
        get { fatalError("Setter-only property") }
        set(newValue) {
            spine_curve_timeline_set_linear(_curveTimelinePtr, newValue)
        }
    }

    /// Sets the specified frame to stepped interpolation.
    ///
    /// - Parameter newValue: Between 0 and frameCount - 1, inclusive.
    public var stepped: Int {
        get { fatalError("Setter-only property") }
        set(newValue) {
            spine_curve_timeline_set_stepped(_curveTimelinePtr, newValue)
        }
    }

    public var curves: ArrayFloat {
        let result = spine_curve_timeline_get_curves(_curveTimelinePtr)
        return ArrayFloat(fromPointer: result!)
    }

    /// Returns the interpolation type for the specified frame.
    ///
    /// - Parameter frame: Between 0 and frameCount - 1, inclusive.
    ///
    /// - Returns: LINEAR, STEPPED, or BEZIER + the index of the Bezier segments.
    public func getCurveType(_ frame: Int) -> Int32 {
        let result = spine_curve_timeline_get_curve_type(_curveTimelinePtr, frame)
        return result
    }

    /// Shrinks the storage for Bezier curves, for use when bezierCount (specified in the
    /// constructor) was larger than the actual number of Bezier curves.
    public func shrink(_ bezierCount: Int) {
        spine_curve_timeline_shrink(_curveTimelinePtr, bezierCount)
    }

    /// Stores the segments for the specified Bezier curve. For timelines that modify multiple
    /// values, there may be more than one curve per frame.
    ///
    /// - Parameter bezier: The ordinal of this Bezier curve for this timeline, between 0 and bezierCount - 1 (specified in the constructor), inclusive.
    /// - Parameter frame: Between 0 and frameCount - 1, inclusive.
    /// - Parameter value: The index of the value for the frame this curve is used for.
    /// - Parameter time1: The time for the first key.
    /// - Parameter value1: The value for the first key.
    /// - Parameter cx1: The time for the first Bezier handle.
    /// - Parameter cy1: The value for the first Bezier handle.
    /// - Parameter cx2: The time of the second Bezier handle.
    /// - Parameter cy2: The value for the second Bezier handle.
    /// - Parameter time2: The time for the second key.
    /// - Parameter value2: The value for the second key.
    public func setBezier(_ bezier: Int, _ frame: Int, _ value: Float, _ time1: Float, _ value1: Float, _ cx1: Float, _ cy1: Float, _ cx2: Float, _ cy2: Float, _ time2: Float, _ value2: Float) {
        spine_curve_timeline_set_bezier(_curveTimelinePtr, bezier, frame, value, time1, value1, cx1, cy1, cx2, cy2, time2, value2)
    }

    /// Returns the Bezier interpolated value for the specified time.
    ///
    /// - Parameter frameIndex: The index into getFrames() for the values of the frame before time.
    /// - Parameter valueOffset: The offset from frameIndex to the value this curve is used for.
    /// - Parameter i: The index of the Bezier segments. See getCurveType(int).
    public func getBezierValue(_ time: Float, _ frameIndex: Int, _ valueOffset: Int, _ i: Int) -> Float {
        let result = spine_curve_timeline_get_bezier_value(_curveTimelinePtr, time, frameIndex, valueOffset, i)
        return result
    }

    override public class func rttiStatic() -> Rtti {
        let result = spine_curve_timeline_rtti()
        return Rtti(fromPointer: result!)
    }

    /// Linear search using a stride of 1.
    ///
    /// - Parameter time: Must be >= the first value in frames.
    /// - Parameter last: A value previously returned by this method for these frames to resume the search, or 0.
    ///
    /// - Returns: The index of the last value < = time.
    override public class func search(_ frames: ArrayFloat, _ time: Float, _ last: Int32) -> Int32 {
        let result = spine_curve_timeline_search_1(frames._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self), time, last)
        return result
    }

    /// Linear search using the specified stride.
    ///
    /// - Parameter time: Must be >= the first value in frames.
    /// - Parameter last: A value previously returned by this method for these frames to resume the search, or 0.
    ///
    /// - Returns: The index of the last value < = time.
    override public class func search2(_ frames: ArrayFloat, _ time: Float, _ step: Int32, _ last: Int32) -> Int32 {
        let result = spine_curve_timeline_search_2(frames._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self), time, step, last)
        return result
    }

}