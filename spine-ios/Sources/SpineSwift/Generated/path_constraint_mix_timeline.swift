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

/// Changes PathConstraintPose::getMixRotate(), PathConstraintPose::getMixX(), and
/// PathConstraintPose::getMixY().
@objc(SpinePathConstraintMixTimeline)
@objcMembers
public class PathConstraintMixTimeline: CurveTimeline, ConstraintTimeline {
    public let _pathConstraintMixTimelinePtr: spine_path_constraint_mix_timeline
    public var _constraintTimelinePtr: spine_constraint_timeline { spine_path_constraint_mix_timeline_cast_to_constraint_timeline(_pathConstraintMixTimelinePtr)! }

    @nonobjc
    public init(fromPointer ptr: spine_path_constraint_mix_timeline) {
        self._pathConstraintMixTimelinePtr = ptr
        super.init(fromPointer: spine_path_constraint_mix_timeline_cast_to_curve_timeline(ptr)!)
    }

    public convenience init(_ frameCount: Int, _ bezierCount: Int, _ constraintIndex: Int32) {
        let ptr = spine_path_constraint_mix_timeline_create(frameCount, bezierCount, constraintIndex)
        self.init(fromPointer: ptr!)
    }

    public var constraintIndex: Int32 {
        let result = spine_path_constraint_mix_timeline_get_constraint_index(_pathConstraintMixTimelinePtr)
        return result
    }

    /// SETFRAMEChanges PathConstraintPose::getMixRotate(), PathConstraintPose::getMixX(), and
    /// PathConstraintPose::getMixY().
    ///
    /// - Parameter frame: Between 0 and frameCount, inclusive.
    /// - Parameter time: The frame time in seconds.
    public func setFrame(_ frame: Int32, _ time: Float, _ mixRotate: Float, _ mixX: Float, _ mixY: Float) {
        spine_path_constraint_mix_timeline_set_frame(_pathConstraintMixTimelinePtr, frame, time, mixRotate, mixX, mixY)
    }

    override public class func rttiStatic() -> Rtti {
        let result = spine_path_constraint_mix_timeline_rtti()
        return Rtti(fromPointer: result!)
    }

    /// Linear search using a stride of 1.
    ///
    /// - Parameter time: Must be >= the first value in frames.
    /// - Parameter last: A value previously returned by this method for these frames to resume the search, or 0.
    ///
    /// - Returns: The index of the last value < = time.
    override public class func search(_ frames: ArrayFloat, _ time: Float, _ last: Int32) -> Int32 {
        let result = spine_path_constraint_mix_timeline_search_1(frames._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self), time, last)
        return result
    }

    /// Linear search using the specified stride.
    ///
    /// - Parameter time: Must be >= the first value in frames.
    /// - Parameter last: A value previously returned by this method for these frames to resume the search, or 0.
    ///
    /// - Returns: The index of the last value < = time.
    override public class func search2(_ frames: ArrayFloat, _ time: Float, _ step: Int32, _ last: Int32) -> Int32 {
        let result = spine_path_constraint_mix_timeline_search_2(frames._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self), time, step, last)
        return result
    }

    public func dispose() {
        spine_path_constraint_mix_timeline_dispose(_pathConstraintMixTimelinePtr)
    }
}