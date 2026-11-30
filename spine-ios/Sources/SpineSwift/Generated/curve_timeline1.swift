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

/// The base class for a CurveTimeline that sets one property.
@objc(SpineCurveTimeline1)
@objcMembers
open class CurveTimeline1: CurveTimeline {
    @nonobjc
    public init(fromPointer ptr: spine_curve_timeline1) {
        super.init(fromPointer: UnsafeMutableRawPointer(ptr).assumingMemoryBound(to: spine_curve_timeline_wrapper.self))
    }

    /// Sets the time and value for the specified frame.
    ///
    /// - Parameter frame: Between 0 and frameCount, inclusive.
    /// - Parameter time: The frame time in seconds.
    public func setFrame(_ frame: Int, _ time: Float, _ value: Float) {
        spine_curve_timeline1_set_frame(_ptr.assumingMemoryBound(to: spine_curve_timeline1_wrapper.self), frame, time, value)
    }

    /// Returns the interpolated value for the specified time.
    public func getCurveValue(_ time: Float) -> Float {
        let result = spine_curve_timeline1_get_curve_value(_ptr.assumingMemoryBound(to: spine_curve_timeline1_wrapper.self), time)
        return result
    }

    public func getRelativeValue(_ time: Float, _ alpha: Float, _ from: MixFrom, _ add: Bool, _ current: Float, _ setup: Float) -> Float {
        let result = spine_curve_timeline1_get_relative_value(_ptr.assumingMemoryBound(to: spine_curve_timeline1_wrapper.self), time, alpha, spine_mix_from(rawValue: UInt32(from.rawValue)), add, current, setup)
        return result
    }

    public func getScaleValue(_ time: Float, _ alpha: Float, _ from: MixFrom, _ add: Bool, _ out: Bool, _ current: Float, _ setup: Float) -> Float {
        let result = spine_curve_timeline1_get_scale_value(_ptr.assumingMemoryBound(to: spine_curve_timeline1_wrapper.self), time, alpha, spine_mix_from(rawValue: UInt32(from.rawValue)), add, out, current, setup)
        return result
    }

    public static func beforeFirstKey(_ from: MixFrom, _ alpha: Float, _ current: Float, _ setup: Float) -> Float {
        let result = spine_curve_timeline1_before_first_key(spine_mix_from(rawValue: UInt32(from.rawValue)), alpha, current, setup)
        return result
    }

    public func getAbsoluteValue(_ time: Float, _ alpha: Float, _ from: MixFrom, _ add: Bool, _ current: Float, _ setup: Float) -> Float {
        let result = spine_curve_timeline1_get_absolute_value_1(_ptr.assumingMemoryBound(to: spine_curve_timeline1_wrapper.self), time, alpha, spine_mix_from(rawValue: UInt32(from.rawValue)), add, current, setup)
        return result
    }

    public func getAbsoluteValue2(_ time: Float, _ alpha: Float, _ from: MixFrom, _ add: Bool, _ current: Float, _ setup: Float, _ value: Float) -> Float {
        let result = spine_curve_timeline1_get_absolute_value_2(_ptr.assumingMemoryBound(to: spine_curve_timeline1_wrapper.self), time, alpha, spine_mix_from(rawValue: UInt32(from.rawValue)), add, current, setup, value)
        return result
    }

}