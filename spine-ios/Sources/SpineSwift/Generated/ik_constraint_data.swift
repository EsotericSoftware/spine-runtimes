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

/// IkConstraintData wrapper
@objc(SpineIkConstraintData)
@objcMembers
public class IkConstraintData: PosedData, ConstraintData {
    public let _ikConstraintDataPtr: spine_ik_constraint_data
    public var _constraintDataPtr: spine_constraint_data { spine_ik_constraint_data_cast_to_constraint_data(_ikConstraintDataPtr)! }

    @nonobjc
    public init(fromPointer ptr: spine_ik_constraint_data) {
        self._ikConstraintDataPtr = ptr
        super.init(fromPointer: spine_ik_constraint_data_cast_to_posed_data(ptr)!)
    }

    public convenience init(_ name: String) {
        let ptr = spine_ik_constraint_data_create(name)
        self.init(fromPointer: ptr!)
    }

    public var rtti: Rtti {
        let result = spine_ik_constraint_data_get_rtti(_ikConstraintDataPtr)
        return Rtti(fromPointer: result!)
    }

    /// The bones that are constrained by this IK Constraint.
    public var bones: ArrayBoneData {
        let result = spine_ik_constraint_data_get_bones(_ikConstraintDataPtr)
        return ArrayBoneData(fromPointer: result!)
    }

    /// The bone that is the IK target.
    public var target: BoneData {
        get {
            let result = spine_ik_constraint_data_get_target(_ikConstraintDataPtr)
        return BoneData(fromPointer: result!)
        }
        set {
            spine_ik_constraint_data_set_target(_ikConstraintDataPtr, newValue._boneDataPtr)
        }
    }

    /// Determines how BonePose::getScaleY() changes when IkConstraintPose::getCompress() or
    /// IkConstraintPose::getStretch() sets BonePose::getScaleX().
    public var scaleYMode: ScaleYMode {
        get {
            let result = spine_ik_constraint_data_get_scale_y_mode(_ikConstraintDataPtr)
        return ScaleYMode(rawValue: Int32(result.rawValue))!
        }
        set {
            spine_ik_constraint_data_set_scale_y_mode(_ikConstraintDataPtr, spine_scale_y_mode(rawValue: UInt32(newValue.rawValue)))
        }
    }

    /// The setup pose that most animations are relative to.
    public var setupPose: IkConstraintPose {
        let result = spine_ik_constraint_data_get_setup_pose(_ikConstraintDataPtr)
        return IkConstraintPose(fromPointer: result!)
    }

    public func createMethod(_ skeleton: Skeleton) -> Constraint {
        let result = spine_ik_constraint_data_create_method(_ikConstraintDataPtr, skeleton._skeletonPtr)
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
        let result = spine_ik_constraint_data_rtti()
        return Rtti(fromPointer: result!)
    }

    public override func dispose() {
        spine_ik_constraint_data_dispose(_ikConstraintDataPtr)
    }
}