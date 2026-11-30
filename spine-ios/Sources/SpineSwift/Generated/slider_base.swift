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

/// Applies an animation based on either the slider's SliderPose::getTime() or a bone's transform
/// property.
///
/// See https://esotericsoftware.com/spine-sliders Sliders in the Spine User Guide. Non-exported
/// base class that inherits from the template
@objc(SpineSliderBase)
@objcMembers
open class SliderBase: PosedActive, Posed, Constraint {
    @nonobjc
    public init(fromPointer ptr: spine_slider_base) {
        super.init(fromPointer: UnsafeMutableRawPointer(ptr).assumingMemoryBound(to: spine_posed_active_wrapper.self))
    }

    public var data: ConstraintData {
        let result = spine_slider_base_get_data(_ptr.assumingMemoryBound(to: spine_slider_base_wrapper.self))
        return SliderData(fromPointer: result!)
    }

    /// The unconstrained pose for this object, set by animations and application code.
    public var pose: SliderPose {
        let result = spine_slider_base_get_pose(_ptr.assumingMemoryBound(to: spine_slider_base_wrapper.self))
        return SliderPose(fromPointer: result!)
    }

    /// The pose to use for rendering. If no constraints modify this pose, this is the same as
    /// getPose(). Otherwise it is a copy of getPose() modified by constraints.
    public var appliedPose: SliderPose {
        let result = spine_slider_base_get_applied_pose(_ptr.assumingMemoryBound(to: spine_slider_base_wrapper.self))
        return SliderPose(fromPointer: result!)
    }

    public var isPoseEqualToApplied: Bool {
        let result = spine_slider_base_is_pose_equal_to_applied(_ptr.assumingMemoryBound(to: spine_slider_base_wrapper.self))
        return result
    }

    public var rtti: Rtti {
        let result = spine_slider_base_get_rtti(_ptr.assumingMemoryBound(to: spine_slider_base_wrapper.self))
        return Rtti(fromPointer: result!)
    }

    public var isSourceActive: Bool {
        let result = spine_slider_base_is_source_active(_ptr.assumingMemoryBound(to: spine_slider_base_wrapper.self))
        return result
    }

    /// Sets the constrained pose to the unconstrained pose, as a starting point for constraints to
    /// be applied.
    public func resetConstrained() {
        spine_slider_base_reset_constrained(_ptr.assumingMemoryBound(to: spine_slider_base_wrapper.self))
    }

    /// Sets the applied pose to the constrained pose, in anticipation of the applied pose being
    /// modified by constraints.
    public func constrained() {
        spine_slider_base_constrained(_ptr.assumingMemoryBound(to: spine_slider_base_wrapper.self))
    }

    public func sort(_ skeleton: Skeleton) {
        spine_slider_base_sort(_ptr.assumingMemoryBound(to: spine_slider_base_wrapper.self), skeleton._ptr.assumingMemoryBound(to: spine_skeleton_wrapper.self))
    }

    /// Inherited from Update
    public func update(_ skeleton: Skeleton, _ physics: Physics) {
        spine_slider_base_update(_ptr.assumingMemoryBound(to: spine_slider_base_wrapper.self), skeleton._ptr.assumingMemoryBound(to: spine_skeleton_wrapper.self), spine_physics(rawValue: UInt32(physics.rawValue)))
    }

    public static func rttiStatic() -> Rtti {
        let result = spine_slider_base_rtti()
        return Rtti(fromPointer: result!)
    }

}