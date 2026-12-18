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

/// Stores a pose for a transform constraint.
@objc(SpineTransformConstraintPose)
@objcMembers
public class TransformConstraintPose: NSObject {
    public let _ptr: UnsafeMutableRawPointer
    public let _transformConstraintPosePtr: spine_transform_constraint_pose

    public init(fromPointer ptr: spine_transform_constraint_pose) {
        self._transformConstraintPosePtr = ptr
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public override convenience init() {
        let ptr = spine_transform_constraint_pose_create()
        self.init(fromPointer: ptr!)
    }

    /// A percentage (unbounded) that controls the mix between the constrained and unconstrained
    /// rotation.
    public var mixRotate: Float {
        get {
            let result = spine_transform_constraint_pose_get_mix_rotate(_transformConstraintPosePtr)
        return result
        }
        set {
            spine_transform_constraint_pose_set_mix_rotate(_transformConstraintPosePtr, newValue)
        }
    }

    /// A percentage (unbounded) that controls the mix between the constrained and unconstrained
    /// translation X.
    public var mixX: Float {
        get {
            let result = spine_transform_constraint_pose_get_mix_x(_transformConstraintPosePtr)
        return result
        }
        set {
            spine_transform_constraint_pose_set_mix_x(_transformConstraintPosePtr, newValue)
        }
    }

    /// A percentage (unbounded) that controls the mix between the constrained and unconstrained
    /// translation Y.
    public var mixY: Float {
        get {
            let result = spine_transform_constraint_pose_get_mix_y(_transformConstraintPosePtr)
        return result
        }
        set {
            spine_transform_constraint_pose_set_mix_y(_transformConstraintPosePtr, newValue)
        }
    }

    /// A percentage (unbounded) that controls the mix between the constrained and unconstrained
    /// scale X.
    public var mixScaleX: Float {
        get {
            let result = spine_transform_constraint_pose_get_mix_scale_x(_transformConstraintPosePtr)
        return result
        }
        set {
            spine_transform_constraint_pose_set_mix_scale_x(_transformConstraintPosePtr, newValue)
        }
    }

    /// A percentage (unbounded) that controls the mix between the constrained and unconstrained
    /// scale Y.
    public var mixScaleY: Float {
        get {
            let result = spine_transform_constraint_pose_get_mix_scale_y(_transformConstraintPosePtr)
        return result
        }
        set {
            spine_transform_constraint_pose_set_mix_scale_y(_transformConstraintPosePtr, newValue)
        }
    }

    /// A percentage (unbounded) that controls the mix between the constrained and unconstrained
    /// shear Y.
    public var mixShearY: Float {
        get {
            let result = spine_transform_constraint_pose_get_mix_shear_y(_transformConstraintPosePtr)
        return result
        }
        set {
            spine_transform_constraint_pose_set_mix_shear_y(_transformConstraintPosePtr, newValue)
        }
    }

    /// A percentage (unbounded) that controls the mix between the constrained and unconstrained
    /// distance.
    public var mixDistance: Float {
        get {
            let result = spine_transform_constraint_pose_get_mix_distance(_transformConstraintPosePtr)
        return result
        }
        set {
            spine_transform_constraint_pose_set_mix_distance(_transformConstraintPosePtr, newValue)
        }
    }

    /// A percentage (unbounded) that controls the mix between the constrained and unconstrained
    /// direction.
    public var mixDirection: Float {
        get {
            let result = spine_transform_constraint_pose_get_mix_direction(_transformConstraintPosePtr)
        return result
        }
        set {
            spine_transform_constraint_pose_set_mix_direction(_transformConstraintPosePtr, newValue)
        }
    }

    public func set(_ pose: TransformConstraintPose) {
        spine_transform_constraint_pose_set(_transformConstraintPosePtr, pose._transformConstraintPosePtr)
    }

    public func dispose() {
        spine_transform_constraint_pose_dispose(_transformConstraintPosePtr)
    }
}