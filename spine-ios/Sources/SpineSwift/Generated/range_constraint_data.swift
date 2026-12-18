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

/// Stores the setup pose for a RangeConstraint.
@objc(SpineRangeConstraintData)
@objcMembers
public class RangeConstraintData: PosedData, ConstraintData {
    public let _rangeConstraintDataPtr: spine_range_constraint_data
    public var _constraintDataPtr: spine_constraint_data { spine_range_constraint_data_cast_to_constraint_data(_rangeConstraintDataPtr)! }

    @nonobjc
    public init(fromPointer ptr: spine_range_constraint_data) {
        self._rangeConstraintDataPtr = ptr
        super.init(fromPointer: spine_range_constraint_data_cast_to_posed_data(ptr)!)
    }

    public convenience init(_ name: String) {
        let ptr = spine_range_constraint_data_create(name)
        self.init(fromPointer: ptr!)
    }

    public var rtti: Rtti {
        let result = spine_range_constraint_data_get_rtti(_rangeConstraintDataPtr)
        return Rtti(fromPointer: result!)
    }

    /// The bones that will be limited by this range constraint.
    public var bones: ArrayBoneData {
        let result = spine_range_constraint_data_get_bones(_rangeConstraintDataPtr)
        return ArrayBoneData(fromPointer: result!)
    }

    /// When set, the constrained bones are limited relative to this bone, see getLocal(). Otherwise
    /// distance and direction are relative to each constrained bone's parent or the skeleton
    /// origin.
    public var relative: BoneData? {
        get {
            let result = spine_range_constraint_data_get_relative(_rangeConstraintDataPtr)
        return result.map { BoneData(fromPointer: $0) }
        }
        set {
            spine_range_constraint_data_set_relative(_rangeConstraintDataPtr, newValue?._boneDataPtr)
        }
    }

    /// Limits the constrained bones' local transforms instead of their world transforms.
    public var local: Bool {
        get {
            let result = spine_range_constraint_data_get_local(_rangeConstraintDataPtr)
        return result
        }
        set {
            spine_range_constraint_data_set_local(_rangeConstraintDataPtr, newValue)
        }
    }

    /// The limited properties. Each has a minimum and maximum in the
    /// RangeConstraintPose::getLimits().
    public var properties: ArrayRangeProperty {
        let result = spine_range_constraint_data_get_properties(_rangeConstraintDataPtr)
        return ArrayRangeProperty(fromPointer: result!)
    }

    /// The setup pose that most animations are relative to.
    public var setupPose: RangeConstraintPose {
        let result = spine_range_constraint_data_get_setup_pose(_rangeConstraintDataPtr)
        return RangeConstraintPose(fromPointer: result!)
    }

    public func createMethod(_ skeleton: Skeleton) -> Constraint {
        let result = spine_range_constraint_data_create_method(_rangeConstraintDataPtr, skeleton._skeletonPtr)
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
        let result = spine_range_constraint_data_rtti()
        return Rtti(fromPointer: result!)
    }

    public override func dispose() {
        spine_range_constraint_data_dispose(_rangeConstraintDataPtr)
    }
}