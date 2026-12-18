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

/// The base class for all timelines.
///
/// See Applying Animations in the Spine Runtimes Guide.
@objc(SpineTimeline)
@objcMembers
open class Timeline: NSObject {
    public let _ptr: UnsafeMutableRawPointer
    public let _timelinePtr: spine_timeline

    public init(fromPointer ptr: spine_timeline) {
        self._timelinePtr = ptr
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public var rtti: Rtti {
        let result = spine_timeline_get_rtti(_timelinePtr)
        return Rtti(fromPointer: result!)
    }

    /// True if this timeline supports being applied additively.
    public var additive: Bool {
        let result = spine_timeline_get_additive(_timelinePtr)
        return result
    }

    /// True if this timeline sets values instantaneously and does not support interpolation between
    /// frames.
    public var instant: Bool {
        let result = spine_timeline_get_instant(_timelinePtr)
        return result
    }

    /// The number of values stored per frame.
    public var frameEntries: Int {
        let result = spine_timeline_get_frame_entries(_timelinePtr)
        return result
    }

    /// The number of frames in this timeline.
    public var frameCount: Int {
        let result = spine_timeline_get_frame_count(_timelinePtr)
        return result
    }

    /// The time in seconds and any other values for each frame.
    public var frames: ArrayFloat {
        let result = spine_timeline_get_frames(_timelinePtr)
        return ArrayFloat(fromPointer: result!)
    }

    /// The duration of the timeline in seconds, which is usually the highest time of all frames in
    /// the timeline.
    public var duration: Float {
        let result = spine_timeline_get_duration(_timelinePtr)
        return result
    }

    /// Uniquely encodes both the type of this timeline and the skeleton properties that it affects.
    public var propertyIds: ArrayPropertyId {
        let result = spine_timeline_get_property_ids(_timelinePtr)
        return ArrayPropertyId(fromPointer: result!)
    }

    /// Applies this timeline to the skeleton.
    ///
    /// See Applying Animations in the Spine Runtimes Guide.
    ///
    /// - Parameter skeleton: The skeleton the timeline is applied to. This provides access to the bones, slots, and other skeleton components the timelines may change.
    /// - Parameter lastTime: The last time in seconds this timeline was applied. Some timelines trigger only at discrete times, in which case all keys are triggered between lastTime (exclusive) and time (inclusive). Pass -1 the first time a timeline is applied to ensure frame 0 is triggered.
    /// - Parameter time: The time in seconds the skeleton is being posed for. Timelines find the frame before and after this time and interpolate between the frame values.
    /// - Parameter events: If any events are fired, they are added to this list. Can be NULL to ignore fired events or if no timelines fire events.
    /// - Parameter alpha: 0 applies setup or current values (depending on from), 1 uses timeline values, and intermediate values interpolate between them. Adjusting alpha over time can mix a timeline in or out.
    /// - Parameter from: Controls how alpha and add mix from current or setup pose values to timeline values.
    /// - Parameter add: If true, for timelines that support it, their values are added to the setup or current values (depending on from).
    /// - Parameter mixOut: True when the animation is mixing out, else it is mixing in. Used by timelines that perform instant transitions.
    /// - Parameter constrained: False to modify the pose, true to modify the applied pose, which first becomes a copy of the pose if it isn't one already.
    /// - Parameter lastFrame: The frame index this timeline returned when it was last applied, or 0 (the default, eg for callers of the 4.3 API calling through a Timeline pointer). Makes finding the frame before time more efficient.
    ///
    /// - Returns: The frame index used, to pass as lastFrame the next time this timeline is applied.
    public func apply(_ skeleton: Skeleton, _ lastTime: Float, _ time: Float, _ events: ArrayEvent?, _ alpha: Float, _ from: MixFrom, _ add: Bool, _ mixOut: Bool, _ constrained: Bool, _ lastFrame: Int32) -> Int32 {
        let result = spine_timeline_apply(_timelinePtr, skeleton._skeletonPtr, lastTime, time, events?._ptr.assumingMemoryBound(to: spine_array_event_wrapper.self), alpha, spine_mix_from(rawValue: UInt32(from.rawValue)), add, mixOut, constrained, lastFrame)
        return result
    }

    public class func rttiStatic() -> Rtti {
        let result = spine_timeline_rtti()
        return Rtti(fromPointer: result!)
    }

    /// Linear search using a stride of 1.
    ///
    /// - Parameter time: Must be >= the first value in frames.
    /// - Parameter last: A value previously returned by this method for these frames to resume the search, or 0.
    ///
    /// - Returns: The index of the last value < = time.
    public class func search(_ frames: ArrayFloat, _ time: Float, _ last: Int32) -> Int32 {
        let result = spine_timeline_search_1(frames._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self), time, last)
        return result
    }

    /// Linear search using the specified stride.
    ///
    /// - Parameter time: Must be >= the first value in frames.
    /// - Parameter last: A value previously returned by this method for these frames to resume the search, or 0.
    ///
    /// - Returns: The index of the last value < = time.
    public class func search2(_ frames: ArrayFloat, _ time: Float, _ step: Int32, _ last: Int32) -> Int32 {
        let result = spine_timeline_search_2(frames._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self), time, step, last)
        return result
    }

}