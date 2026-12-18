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

/// Stores the current pose for a range constraint.
@objc(SpineRangeConstraintPose)
@objcMembers
public class RangeConstraintPose: NSObject {
    public let _ptr: UnsafeMutableRawPointer
    public let _rangeConstraintPosePtr: spine_range_constraint_pose

    public init(fromPointer ptr: spine_range_constraint_pose) {
        self._rangeConstraintPosePtr = ptr
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public override convenience init() {
        let ptr = spine_range_constraint_pose_create()
        self.init(fromPointer: ptr!)
    }

    /// A percentage (unbounded) that controls the mix between the constrained and unconstrained
    /// poses.
    public var mix: Float {
        get {
            let result = spine_range_constraint_pose_get_mix(_rangeConstraintPosePtr)
        return result
        }
        set {
            spine_range_constraint_pose_set_mix(_rangeConstraintPosePtr, newValue)
        }
    }

    /// A percentage (0-1) of half of each property's range, the distance from the minimum or
    /// maximum where the value begins to slow.
    public var softness: Float {
        get {
            let result = spine_range_constraint_pose_get_softness(_rangeConstraintPosePtr)
        return result
        }
        set {
            spine_range_constraint_pose_set_softness(_rangeConstraintPosePtr, newValue)
        }
    }

    /// The minimum and maximum for each of the RangeConstraintData::getProperties().
    public var limits: ArrayFloat {
        get {
            let result = spine_range_constraint_pose_get_limits(_rangeConstraintPosePtr)
        return ArrayFloat(fromPointer: result!)
        }
        set {
            spine_range_constraint_pose_set_limits(_rangeConstraintPosePtr, newValue._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self))
        }
    }

    public func set(_ pose: RangeConstraintPose) {
        spine_range_constraint_pose_set(_rangeConstraintPosePtr, pose._rangeConstraintPosePtr)
    }

    /// The minimum value for the property at the specified index.
    public func getMin(_ property: Int32) -> Float {
        let result = spine_range_constraint_pose_get_min(_rangeConstraintPosePtr, property)
        return result
    }

    public func setMin(_ property: Int32, _ min: Float) {
        spine_range_constraint_pose_set_min(_rangeConstraintPosePtr, property, min)
    }

    /// The maximum value for the property at the specified index.
    public func getMax(_ property: Int32) -> Float {
        let result = spine_range_constraint_pose_get_max(_rangeConstraintPosePtr, property)
        return result
    }

    public func setMax(_ property: Int32, _ max: Float) {
        spine_range_constraint_pose_set_max(_rangeConstraintPosePtr, property, max)
    }

    public func dispose() {
        spine_range_constraint_pose_dispose(_rangeConstraintPosePtr)
    }
}