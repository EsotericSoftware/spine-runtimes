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

/// The base class for timelines that change two bone properties with a curve.
@objc(SpineBoneTimeline2)
@objcMembers
open class BoneTimeline2: CurveTimeline, BoneTimeline {
    public let _boneTimeline2Ptr: spine_bone_timeline2
    public var _boneTimelinePtr: spine_bone_timeline { spine_bone_timeline2_cast_to_bone_timeline(_boneTimeline2Ptr)! }

    @nonobjc
    public init(fromPointer ptr: spine_bone_timeline2) {
        self._boneTimeline2Ptr = ptr
        super.init(fromPointer: spine_bone_timeline2_cast_to_curve_timeline(ptr)!)
    }

    public var boneIndex: Int32 {
        let result = spine_bone_timeline2_get_bone_index(_boneTimeline2Ptr)
        return result
    }

    /// Sets the time and values for the specified frame.
    ///
    /// - Parameter frame: Between 0 and frameCount, inclusive.
    /// - Parameter time: The frame time in seconds.
    public func setFrame(_ frame: Int, _ time: Float, _ value1: Float, _ value2: Float) {
        spine_bone_timeline2_set_frame(_boneTimeline2Ptr, frame, time, value1, value2)
    }

    override public class func rttiStatic() -> Rtti {
        let result = spine_bone_timeline2_rtti()
        return Rtti(fromPointer: result!)
    }

    /// Linear search using a stride of 1.
    ///
    /// - Parameter time: Must be >= the first value in frames.
    /// - Parameter last: A value previously returned by this method for these frames to resume the search, or 0.
    ///
    /// - Returns: The index of the last value < = time.
    override public class func search(_ frames: ArrayFloat, _ time: Float, _ last: Int32) -> Int32 {
        let result = spine_bone_timeline2_search_1(frames._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self), time, last)
        return result
    }

    /// Linear search using the specified stride.
    ///
    /// - Parameter time: Must be >= the first value in frames.
    /// - Parameter last: A value previously returned by this method for these frames to resume the search, or 0.
    ///
    /// - Returns: The index of the last value < = time.
    override public class func search2(_ frames: ArrayFloat, _ time: Float, _ step: Int32, _ last: Int32) -> Int32 {
        let result = spine_bone_timeline2_search_2(frames._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self), time, step, last)
        return result
    }

}