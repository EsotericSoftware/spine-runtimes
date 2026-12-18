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

/// The applied local pose and world transform for a bone. This is the bone's unconstrained pose
/// with constraints applied and the world transform computed by
/// Skeleton::updateWorldTransform(Physics) and updateWorldTransform(Skeleton).
///
/// If the world transform is changed, call updateLocalTransform(Skeleton) before using the local
/// transform. The local transform may be needed by other code (eg to apply another constraint).
///
/// After changing the world transform, call updateWorldTransform(Skeleton) on every descendant
/// bone. It may be more convenient to modify the local transform instead, then call
/// Skeleton::updateWorldTransform(Physics) to update the world transforms for all bones and apply
/// constraints.
@objc(SpineBonePose)
@objcMembers
public class BonePose: BoneLocal {
    public let _bonePosePtr: spine_bone_pose

    @nonobjc
    public init(fromPointer ptr: spine_bone_pose) {
        self._bonePosePtr = ptr
        super.init(fromPointer: spine_bone_pose_cast_to_bone_local(ptr)!)
    }

    public convenience init() {
        let ptr = spine_bone_pose_create()
        self.init(fromPointer: ptr!)
    }

    /// The world transform [a b][c d] x-axis x component.
    public var a: Float {
        get {
            let result = spine_bone_pose_get_a(_bonePosePtr)
        return result
        }
        set {
            spine_bone_pose_set_a(_bonePosePtr, newValue)
        }
    }

    /// The world transform [a b][c d] y-axis x component.
    public var b: Float {
        get {
            let result = spine_bone_pose_get_b(_bonePosePtr)
        return result
        }
        set {
            spine_bone_pose_set_b(_bonePosePtr, newValue)
        }
    }

    /// The world transform [a b][c d] x-axis y component.
    public var c: Float {
        get {
            let result = spine_bone_pose_get_c(_bonePosePtr)
        return result
        }
        set {
            spine_bone_pose_set_c(_bonePosePtr, newValue)
        }
    }

    /// The world transform [a b][c d] y-axis y component.
    public var d: Float {
        get {
            let result = spine_bone_pose_get_d(_bonePosePtr)
        return result
        }
        set {
            spine_bone_pose_set_d(_bonePosePtr, newValue)
        }
    }

    /// The world X position.
    public var worldX: Float {
        get {
            let result = spine_bone_pose_get_world_x(_bonePosePtr)
        return result
        }
        set {
            spine_bone_pose_set_world_x(_bonePosePtr, newValue)
        }
    }

    /// The world Y position.
    public var worldY: Float {
        get {
            let result = spine_bone_pose_get_world_y(_bonePosePtr)
        return result
        }
        set {
            spine_bone_pose_set_world_y(_bonePosePtr, newValue)
        }
    }

    /// The world rotation for the X axis, calculated using a and c. This is the direction the bone
    /// is pointing.
    public var worldRotationX: Float {
        let result = spine_bone_pose_get_world_rotation_x(_bonePosePtr)
        return result
    }

    /// The world rotation for the Y axis, calculated using b and d.
    public var worldRotationY: Float {
        let result = spine_bone_pose_get_world_rotation_y(_bonePosePtr)
        return result
    }

    /// The magnitude (always positive) of the world scale X, calculated using a and c.
    public var worldScaleX: Float {
        let result = spine_bone_pose_get_world_scale_x(_bonePosePtr)
        return result
    }

    /// The magnitude (always positive) of the world scale Y, calculated using b and d.
    public var worldScaleY: Float {
        let result = spine_bone_pose_get_world_scale_y(_bonePosePtr)
        return result
    }

    /// Called by Skeleton::updateCache() to compute the world transform, if needed. Computes the
    /// world transform if it is not current, first computing parent world transforms as needed.
    /// Must be called on the applied pose before reading world values during
    /// Skeleton::updateWorldTransform(Physics), eg by constraints.
    public func validateWorldTransform(_ skeleton: Skeleton) {
        spine_bone_pose_validate_world_transform(_bonePosePtr, skeleton._skeletonPtr)
    }

    /// Computes the world transform using the parent bone's world transform and this applied local
    /// pose. Child bones are not updated.
    ///
    /// See World transforms in the Spine Runtimes Guide.
    public func updateWorldTransform(_ skeleton: Skeleton) {
        spine_bone_pose_update_world_transform(_bonePosePtr, skeleton._skeletonPtr)
    }

    /// Computes the local transform values from the world transform.
    ///
    /// Some information is ambiguous in the world transform, such as -1,-1 scale versus 180
    /// rotation. The local transform after calling this method is equivalent to the local transform
    /// used to compute the world transform, but may not be identical.
    public func updateLocalTransform(_ skeleton: Skeleton) {
        spine_bone_pose_update_local_transform(_bonePosePtr, skeleton._skeletonPtr)
    }

    /// If the world transform has been modified by constraints and the local transform no longer
    /// matches, updateLocalTransform() is called. Call this after
    /// Skeleton::updateWorldTransform(Physics) before using the applied local transform.
    public func validateLocalTransform(_ skeleton: Skeleton) {
        spine_bone_pose_validate_local_transform(_bonePosePtr, skeleton._skeletonPtr)
    }

    /// Validates the local transform and marks the world transform of this bone and its descendants
    /// as not current. Must be called on the applied pose before modifying local values during
    /// Skeleton::updateWorldTransform(Physics).
    public func modifyLocal(_ skeleton: Skeleton) {
        spine_bone_pose_modify_local(_bonePosePtr, skeleton._skeletonPtr)
    }

    /// Computes stale bones between bones whose world values were written after
    /// modifyWorld(Skeleton & , Array <Bone *> & , size_t).
    public class func validateParents(_ skeleton: Skeleton, _ bones: ArrayBone, _ count: Int) {
        spine_bone_pose_validate_parents(skeleton._skeletonPtr, bones._ptr.assumingMemoryBound(to: spine_array_bone_wrapper.self), count)
    }

    /// Transforms a world rotation to a local rotation.
    public func worldToLocalRotation(_ worldRotation: Float) -> Float {
        let result = spine_bone_pose_world_to_local_rotation(_bonePosePtr, worldRotation)
        return result
    }

    /// Transforms a local rotation to a world rotation.
    public func localToWorldRotation(_ localRotation: Float) -> Float {
        let result = spine_bone_pose_local_to_world_rotation(_bonePosePtr, localRotation)
        return result
    }

    /// Rotates the world transform the specified amount.
    public func rotateWorld(_ degrees: Float) {
        spine_bone_pose_rotate_world(_bonePosePtr, degrees)
    }

    /// Validates the parent world transform, marks the local transform stale and the world
    /// transforms of descendants as not current. Must be called on the applied pose before
    /// modifying world values during Skeleton::updateWorldTransform(Physics).
    public func modifyWorld(_ skeleton: Skeleton) {
        spine_bone_pose_modify_world_1(_bonePosePtr, skeleton._skeletonPtr)
    }

    /// modifyWorld(Skeleton & ) for bones that may be descendants of each other, so a bone's new
    /// world transform isn't reset by an ancestor's. Call validateParents() after the world values
    /// were written.
    public class func modifyWorld2(_ skeleton: Skeleton, _ bones: ArrayBone, _ count: Int) {
        spine_bone_pose_modify_world_2(skeleton._skeletonPtr, bones._ptr.assumingMemoryBound(to: spine_array_bone_wrapper.self), count)
    }

    public override func dispose() {
        spine_bone_pose_dispose(_bonePosePtr)
    }
}