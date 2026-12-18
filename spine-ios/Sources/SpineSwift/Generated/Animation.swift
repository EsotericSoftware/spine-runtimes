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

/// Stores a list of timelines to animate a skeleton's pose over time.
///
/// See Applying Animations in the Spine Runtimes Guide.
@objc(SpineAnimation)
@objcMembers
public class Animation: NSObject {
    public let _ptr: UnsafeMutableRawPointer
    public let _animationPtr: spine_animation

    public init(fromPointer ptr: spine_animation) {
        self._animationPtr = ptr
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    /// Creates a new animation. The timelines must be set before use.
    public convenience init(_ name: String) {
        let ptr = spine_animation_create(name)
        self.init(fromPointer: ptr!)
    }

    /// If this list or the timelines it contains are modified, the timelines must be set again to
    /// recompute the animation's timeline property IDs.
    ///
    /// See setTimelines().
    public var timelines: ArrayTimeline {
        get {
            let result = spine_animation_get_timelines(_animationPtr)
        return ArrayTimeline(fromPointer: result!)
        }
        set {
            spine_animation_set_timelines(_animationPtr, newValue._ptr.assumingMemoryBound(to: spine_array_timeline_wrapper.self))
        }
    }

    /// The duration of the animation in seconds, which is usually the highest time of all frames in
    /// the timelines. The duration is used to know when the animation has completed and, for
    /// animations that repeat, when it should loop back to the start.
    public var duration: Float {
        get {
            let result = spine_animation_get_duration(_animationPtr)
        return result
        }
        set {
            spine_animation_set_duration(_animationPtr, newValue)
        }
    }

    /// The animation's name, unique across all animations in the skeleton.
    ///
    /// See SkeletonData::findAnimation().
    public var name: String {
        let result = spine_animation_get_name(_animationPtr)
        return String(cString: result!)
    }

    /// The color of the animation as it was in Spine, or a default color if nonessential data was
    /// not exported.
    public var color: Color {
        let result = spine_animation_get_color(_animationPtr)
        return Color(fromPointer: result!)
    }

    /// Returns true if this animation contains a timeline with any of the specified property IDs.
    ///
    /// See Timeline::getPropertyIds().
    public func hasTimeline(_ ids: ArrayPropertyId) -> Bool {
        let result = spine_animation_has_timeline(_animationPtr, ids._ptr.assumingMemoryBound(to: spine_array_property_id_wrapper.self))
        return result
    }

    /// Applies the animation's timelines to the specified skeleton.
    ///
    /// See Timeline::apply() and Applying Animations in the Spine Runtimes Guide.
    ///
    /// - Parameter skeleton: The skeleton the animation is applied to. This provides access to the bones, slots, and other skeleton components the timelines may change.
    /// - Parameter lastTime: The last time in seconds this animation was applied. Some timelines trigger only at discrete times, in which case all keys are triggered between lastTime (exclusive) and time (inclusive). Pass -1 the first time an animation is applied to ensure frame 0 is triggered.
    /// - Parameter time: The time in seconds the skeleton is being posed for. Timelines find the frame before and after this time and interpolate between the frame values.
    /// - Parameter loop: True if time beyond the getDuration() repeats the animation, else the last frame is used.
    /// - Parameter events: If any events are fired, they are added to this list. Can be NULL to ignore fired events or if no timelines fire events.
    /// - Parameter alpha: 0 applies setup or current values (depending on from), 1 uses timeline values, and intermediate values interpolate between them. Adjusting alpha over time can mix an animation in or out.
    /// - Parameter from: Controls how alpha and add mix from current or setup pose values to timeline values.
    /// - Parameter add: If true, for timelines that support it, their values are added to the setup or current values (depending on from).
    /// - Parameter mixOut: True when the animation is mixing out, else it is mixing in. Used by timelines that perform instant transitions.
    /// - Parameter constrained: False to modify the pose, true to modify the applied pose, which first becomes a copy of the pose if it isn't one already.
    /// - Parameter lastFrames: See lastFrame for Timeline::apply(). Can be NULL, else must hold getTimelines() size values, all 0 initially and whenever the timelines change.
    public func apply(_ skeleton: Skeleton, _ lastTime: Float, _ time: Float, _ loop: Bool, _ events: ArrayEvent?, _ alpha: Float, _ from: MixFrom, _ add: Bool, _ mixOut: Bool, _ constrained: Bool, _ lastFrames: ArrayInt?) {
        spine_animation_apply(_animationPtr, skeleton._skeletonPtr, lastTime, time, loop, events?._ptr.assumingMemoryBound(to: spine_array_event_wrapper.self), alpha, spine_mix_from(rawValue: UInt32(from.rawValue)), add, mixOut, constrained, lastFrames?._ptr.assumingMemoryBound(to: spine_array_int_wrapper.self))
    }

    public func dispose() {
        spine_animation_dispose(_animationPtr)
    }
}