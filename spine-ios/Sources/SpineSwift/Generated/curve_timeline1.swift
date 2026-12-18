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

/// The base class for a CurveTimeline that sets one property with a curve.
@objc(SpineCurveTimeline1)
@objcMembers
open class CurveTimeline1: CurveTimeline {
    public let _curveTimeline1Ptr: spine_curve_timeline1

    @nonobjc
    public init(fromPointer ptr: spine_curve_timeline1) {
        self._curveTimeline1Ptr = ptr
        super.init(fromPointer: spine_curve_timeline1_cast_to_curve_timeline(ptr)!)
    }

    /// Sets the time and value for the specified frame.
    ///
    /// - Parameter frame: Between 0 and frameCount, inclusive.
    /// - Parameter time: The frame time in seconds.
    public func setFrame(_ frame: Int, _ time: Float, _ value: Float) {
        spine_curve_timeline1_set_frame(_curveTimeline1Ptr, frame, time, value)
    }

    /// The getFrames() index for the specified time, or -1 before the first frame.
    ///
    /// - Parameter lastFrame: The frame index used when this timeline was last applied, or 0.
    public func frame(_ time: Float, _ lastFrame: Int32) -> Int32 {
        let result = spine_curve_timeline1_frame(_curveTimeline1Ptr, time, lastFrame)
        return result
    }

    /// Returns the interpolated value for properties relative to the setup value. The timeline
    /// value is added to the setup value, rather than replacing it.
    ///
    /// - Parameter frame: The frame before time or -1 before the first frame. See frame(float, int).
    /// - Parameter current: The current value for the property.
    /// - Parameter setup: The setup value for the property.
    public func getRelativeValue(_ time: Float, _ frame: Int32, _ alpha: Float, _ from: MixFrom, _ add: Bool, _ current: Float, _ setup: Float) -> Float {
        let result = spine_curve_timeline1_get_relative_value(_curveTimeline1Ptr, time, frame, alpha, spine_mix_from(rawValue: UInt32(from.rawValue)), add, current, setup)
        return result
    }

    /// Returns the interpolated value for scale properties. The timeline and setup values are
    /// multiplied and sign adjusted.
    ///
    /// - Parameter frame: The frame before time or -1 before the first frame. See frame(float, int).
    /// - Parameter current: The current value for the property.
    /// - Parameter setup: The setup value for the property.
    public func getScaleValue(_ time: Float, _ frame: Int32, _ alpha: Float, _ from: MixFrom, _ add: Bool, _ mixOut: Bool, _ current: Float, _ setup: Float) -> Float {
        let result = spine_curve_timeline1_get_scale_value(_curveTimeline1Ptr, time, frame, alpha, spine_mix_from(rawValue: UInt32(from.rawValue)), add, mixOut, current, setup)
        return result
    }

    override public class func rttiStatic() -> Rtti {
        let result = spine_curve_timeline1_rtti()
        return Rtti(fromPointer: result!)
    }

    /// Returns the interpolated value for the specified time.
    public func getCurveValue(_ time: Float) -> Float {
        let result = spine_curve_timeline1_get_curve_value_1(_curveTimeline1Ptr, time)
        return result
    }

    /// Returns the interpolated value for the specified time.
    ///
    /// - Parameter frame: The frame before time.
    public func getCurveValue2(_ time: Float, _ frame: Int32) -> Float {
        let result = spine_curve_timeline1_get_curve_value_2(_curveTimeline1Ptr, time, frame)
        return result
    }

    /// Returns the interpolated value for properties set as absolute values. The timeline value
    /// replaces the setup value, rather than being relative to it.
    ///
    /// - Parameter frame: The frame before time or -1 before the first frame. See frame(float, int).
    /// - Parameter current: The current value for the property.
    /// - Parameter setup: The setup value for the property.
    public func getAbsoluteValue(_ time: Float, _ frame: Int32, _ alpha: Float, _ from: MixFrom, _ add: Bool, _ current: Float, _ setup: Float) -> Float {
        let result = spine_curve_timeline1_get_absolute_value_1(_curveTimeline1Ptr, time, frame, alpha, spine_mix_from(rawValue: UInt32(from.rawValue)), add, current, setup)
        return result
    }

    /// Returns the interpolated value for properties set as absolute values, using the specified
    /// timeline value rather than calling getCurveValue(float).
    ///
    /// - Parameter frame: The frame before time or -1 before the first frame. See frame(float, int).
    /// - Parameter current: The current value for the property.
    /// - Parameter setup: The setup value for the property.
    /// - Parameter value: The timeline value to apply.
    public func getAbsoluteValue2(_ time: Float, _ frame: Int32, _ alpha: Float, _ from: MixFrom, _ add: Bool, _ current: Float, _ setup: Float, _ value: Float) -> Float {
        let result = spine_curve_timeline1_get_absolute_value_2(_curveTimeline1Ptr, time, frame, alpha, spine_mix_from(rawValue: UInt32(from.rawValue)), add, current, setup, value)
        return result
    }

    /// Linear search using a stride of 1.
    ///
    /// - Parameter time: Must be >= the first value in frames.
    /// - Parameter last: A value previously returned by this method for these frames to resume the search, or 0.
    ///
    /// - Returns: The index of the last value < = time.
    override public class func search(_ frames: ArrayFloat, _ time: Float, _ last: Int32) -> Int32 {
        let result = spine_curve_timeline1_search_1(frames._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self), time, last)
        return result
    }

    /// Linear search using the specified stride.
    ///
    /// - Parameter time: Must be >= the first value in frames.
    /// - Parameter last: A value previously returned by this method for these frames to resume the search, or 0.
    ///
    /// - Returns: The index of the last value < = time.
    override public class func search2(_ frames: ArrayFloat, _ time: Float, _ step: Int32, _ last: Int32) -> Int32 {
        let result = spine_curve_timeline1_search_2(frames._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self), time, step, last)
        return result
    }

}