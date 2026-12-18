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

/// A node in a skeleton's hierarchy with a transform that affects its children and their
/// attachments. A bone has a number of poses: - getData(): The setup pose data. - getPose(): The
/// unconstrained local pose. Set by animations and application code. - getAppliedPose(): The local
/// pose to use for rendering. Possibly modified by constraints. - World transform: the local pose
/// combined with the parent world transform. Computed on a pose by
/// BonePose::updateWorldTransform(Skeleton) and Skeleton::updateWorldTransform(Physics).
@objc(SpineBone)
@objcMembers
public class Bone: PosedActive, Posed {
    public let _bonePtr: spine_bone
    public var _posedPtr: spine_posed { spine_bone_cast_to_posed(_bonePtr)! }

    @nonobjc
    public init(fromPointer ptr: spine_bone) {
        self._bonePtr = ptr
        super.init(fromPointer: spine_bone_cast_to_posed_active(ptr)!)
    }

    /// - Parameter parent: May be NULL.
    public convenience init(_ data: BoneData, _ parent: Bone?) {
        let ptr = spine_bone_create(data._boneDataPtr, parent?._bonePtr)
        self.init(fromPointer: ptr!)
    }

    /// Copy constructor. Does not copy the child bones.
    public class func from(_ bone: Bone, _ parent: Bone?) -> Bone {
        let ptr = spine_bone_create2(bone._bonePtr, parent?._bonePtr)
        return Bone(fromPointer: ptr!)
    }

    public var rtti: Rtti {
        let result = spine_bone_get_rtti(_bonePtr)
        return Rtti(fromPointer: result!)
    }

    /// The parent bone, or null if this is the root bone.
    public var parent: Bone? {
        let result = spine_bone_get_parent(_bonePtr)
        return result.map { Bone(fromPointer: $0) }
    }

    /// The immediate children of this bone.
    public var children: ArrayBone {
        let result = spine_bone_get_children(_bonePtr)
        return ArrayBone(fromPointer: result!)
    }

    /// The setup pose data. May be shared with multiple instances.
    public var data: BoneData {
        let result = spine_bone_get_data(_bonePtr)
        return BoneData(fromPointer: result!)
    }

    /// The unconstrained pose for this object, set by animations and application code.
    public var pose: BonePose {
        let result = spine_bone_get_pose(_bonePtr)
        return BonePose(fromPointer: result!)
    }

    /// The pose to use for rendering. If no constraints modified this pose during the last
    /// Skeleton::updateWorldTransform(Physics), this is the same as getPose(). Otherwise it is a
    /// copy of getPose() modified by constraints. Which pose is applied can change each time the
    /// world transform is updated, so the applied pose should not be kept across updates.
    public var appliedPose: BonePose {
        let result = spine_bone_get_applied_pose(_bonePtr)
        return BonePose(fromPointer: result!)
    }

    public class func isYDown() -> Bool {
        let result = spine_bone_is_y_down()
        return result
    }

    public class func setYDown(_ value: Bool) {
        spine_bone_set_y_down(value)
    }

    public func resetConstrained(_ skeleton: Skeleton) {
        spine_bone_reset_constrained(_bonePtr, skeleton._skeletonPtr)
    }

    /// Returns the constrained pose after calling BonePose::modifyLocal(Skeleton & ).
    public func modifyLocal(_ skeleton: Skeleton) -> BonePose {
        let result = spine_bone_modify_local(_bonePtr, skeleton._skeletonPtr)
        return BonePose(fromPointer: result!)
    }

    /// Returns the constrained pose for a constraint to modify. The first time this is called after
    /// Skeleton::updateWorldTransform(Physics), the unconstrained pose is copied to the constrained
    /// pose, which becomes the applied pose.
    public func constrain(_ skeleton: Skeleton) -> BonePose {
        let result = spine_bone_constrain(_bonePtr, skeleton._skeletonPtr)
        return BonePose(fromPointer: result!)
    }

    /// Sets the applied pose to the unconstrained pose.
    public func unconstrained() {
        spine_bone_unconstrained(_bonePtr)
    }

    /// Sets the unconstrained pose to the setup pose.
    public func setupPose() {
        spine_bone_setup_pose(_bonePtr)
    }

    public class func rttiStatic() -> Rtti {
        let result = spine_bone_rtti()
        return Rtti(fromPointer: result!)
    }

    public override func dispose() {
        spine_bone_dispose(_bonePtr)
    }
}