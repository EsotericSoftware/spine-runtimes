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

/// Applies physics to a bone.
///
/// See https://esotericsoftware.com/spine-physics-constraints Physics constraints in the Spine User
/// Guide. Non-exported base class that inherits from the template
@objc(SpinePhysicsConstraintBase)
@objcMembers
open class PhysicsConstraintBase: PosedActive, Posed, Constraint {
    public let _physicsConstraintBasePtr: spine_physics_constraint_base
    public var _constraintPtr: spine_constraint { spine_physics_constraint_base_cast_to_constraint(_physicsConstraintBasePtr)! }
    public var _posedPtr: spine_posed { spine_physics_constraint_base_cast_to_posed(_physicsConstraintBasePtr)! }

    @nonobjc
    public init(fromPointer ptr: spine_physics_constraint_base) {
        self._physicsConstraintBasePtr = ptr
        super.init(fromPointer: spine_physics_constraint_base_cast_to_posed_active(ptr)!)
    }

    public var data: ConstraintData {
        let result = spine_physics_constraint_base_get_data(_physicsConstraintBasePtr)
        return PhysicsConstraintData(fromPointer: result!)
    }

    /// The unconstrained pose for this object, set by animations and application code.
    public var pose: PhysicsConstraintPose {
        let result = spine_physics_constraint_base_get_pose(_physicsConstraintBasePtr)
        return PhysicsConstraintPose(fromPointer: result!)
    }

    /// The pose to use for rendering. If no constraints modified this pose during the last
    /// Skeleton::updateWorldTransform(Physics), this is the same as getPose(). Otherwise it is a
    /// copy of getPose() modified by constraints. Which pose is applied can change each time the
    /// world transform is updated, so the applied pose should not be kept across updates.
    public var appliedPose: PhysicsConstraintPose {
        let result = spine_physics_constraint_base_get_applied_pose(_physicsConstraintBasePtr)
        return PhysicsConstraintPose(fromPointer: result!)
    }

    public var rtti: Rtti {
        let result = spine_physics_constraint_base_get_rtti(_physicsConstraintBasePtr)
        return Rtti(fromPointer: result!)
    }

    /// Returns false when a bone or slot the constraint reads is inactive, in which case the
    /// constraint isn't applied.
    public var isSourceActive: Bool {
        let result = spine_physics_constraint_base_is_source_active(_physicsConstraintBasePtr)
        return result
    }

    public func setupPose() {
        spine_physics_constraint_base_setup_pose(_physicsConstraintBasePtr)
    }

    /// Returns the constrained pose for a constraint to modify. The first time this is called after
    /// Skeleton::updateWorldTransform(Physics), the unconstrained pose is copied to the constrained
    /// pose, which becomes the applied pose.
    public func constrain(_ skeleton: Skeleton) -> PhysicsConstraintPose {
        let result = spine_physics_constraint_base_constrain(_physicsConstraintBasePtr, skeleton._skeletonPtr)
        return PhysicsConstraintPose(fromPointer: result!)
    }

    /// Copies the unconstrained pose to the constrained pose.
    public func resetConstrained(_ skeleton: Skeleton) {
        spine_physics_constraint_base_reset_constrained(_physicsConstraintBasePtr, skeleton._skeletonPtr)
    }

    /// Sets the applied pose to the unconstrained pose.
    public func unconstrained() {
        spine_physics_constraint_base_unconstrained(_physicsConstraintBasePtr)
    }

    /// Applies the constraint.
    ///
    /// - Parameter physics: Determines how physics and other non-deterministic updates are applied.
    public func apply(_ skeleton: Skeleton, _ physics: Physics) {
        spine_physics_constraint_base_apply(_physicsConstraintBasePtr, skeleton._skeletonPtr, spine_physics(rawValue: UInt32(physics.rawValue)))
    }

    /// Returns a copy of this constraint for the specified skeleton, which must be a copy of this
    /// constraint's skeleton.
    public func copyAttachment(_ skeleton: Skeleton) -> Constraint {
        let result = spine_physics_constraint_base_copy(_physicsConstraintBasePtr, skeleton._skeletonPtr)
        let rtti = spine_constraint_get_rtti(result!)
        let rttiClassName = String(cString: spine_rtti_get_class_name(rtti)!)
        switch rttiClassName {
        case "IkConstraint":
            let castedPtr = spine_constraint_cast_to_ik_constraint(result!)
            return IkConstraint(fromPointer: castedPtr!)
        case "PathConstraint":
            let castedPtr = spine_constraint_cast_to_path_constraint(result!)
            return PathConstraint(fromPointer: castedPtr!)
        case "PhysicsConstraint":
            let castedPtr = spine_constraint_cast_to_physics_constraint(result!)
            return PhysicsConstraint(fromPointer: castedPtr!)
        case "RangeConstraint":
            let castedPtr = spine_constraint_cast_to_range_constraint(result!)
            return RangeConstraint(fromPointer: castedPtr!)
        case "Slider":
            let castedPtr = spine_constraint_cast_to_slider(result!)
            return Slider(fromPointer: castedPtr!)
        case "TransformConstraint":
            let castedPtr = spine_constraint_cast_to_transform_constraint(result!)
            return TransformConstraint(fromPointer: castedPtr!)
        default:
            fatalError("Unknown concrete type: \(rttiClassName) for abstract class Constraint")
        }
    }

    public class func rttiStatic() -> Rtti {
        let result = spine_physics_constraint_base_rtti()
        return Rtti(fromPointer: result!)
    }

}