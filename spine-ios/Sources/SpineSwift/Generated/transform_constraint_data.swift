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

/// Stores the setup pose for a TransformConstraint.
///
/// See https://esotericsoftware.com/spine-transform-constraints Transform constraints in the Spine
/// User Guide.
@objc(SpineTransformConstraintData)
@objcMembers
public class TransformConstraintData: PosedData, ConstraintData {
    public let _transformConstraintDataPtr: spine_transform_constraint_data
    public var _constraintDataPtr: spine_constraint_data { spine_transform_constraint_data_cast_to_constraint_data(_transformConstraintDataPtr)! }

    @nonobjc
    public init(fromPointer ptr: spine_transform_constraint_data) {
        self._transformConstraintDataPtr = ptr
        super.init(fromPointer: spine_transform_constraint_data_cast_to_posed_data(ptr)!)
    }

    public convenience init(_ name: String) {
        let ptr = spine_transform_constraint_data_create(name)
        self.init(fromPointer: ptr!)
    }

    public var rtti: Rtti {
        let result = spine_transform_constraint_data_get_rtti(_transformConstraintDataPtr)
        return Rtti(fromPointer: result!)
    }

    /// The bones that will be modified by this transform constraint.
    public var bones: ArrayBoneData {
        let result = spine_transform_constraint_data_get_bones(_transformConstraintDataPtr)
        return ArrayBoneData(fromPointer: result!)
    }

    /// The bone whose world transform will be copied to the constrained bones, or NULL when the
    /// getVertexSource() is used.
    public var source: BoneData? {
        get {
            let result = spine_transform_constraint_data_get_source(_transformConstraintDataPtr)
        return result.map { BoneData(fromPointer: $0) }
        }
        set {
            spine_transform_constraint_data_set_source(_transformConstraintDataPtr, newValue?._boneDataPtr)
        }
    }

    /// When set, the world transform is read from vertices instead of the source bone. Owned by
    /// this data.
    public var vertexSource: VertexSource? {
        get {
            let result = spine_transform_constraint_data_get_vertex_source(_transformConstraintDataPtr)
        return result.map { VertexSource(fromPointer: $0) }
        }
        set {
            spine_transform_constraint_data_set_vertex_source(_transformConstraintDataPtr, newValue?._vertexSourcePtr)
        }
    }

    /// When set, the source bone is read relative to this bone, see getLocalSource(). Otherwise
    /// distance and direction are relative to the source bone's parent or the skeleton origin.
    public var relativeSource: BoneData? {
        get {
            let result = spine_transform_constraint_data_get_relative_source(_transformConstraintDataPtr)
        return result.map { BoneData(fromPointer: $0) }
        }
        set {
            spine_transform_constraint_data_set_relative_source(_transformConstraintDataPtr, newValue?._boneDataPtr)
        }
    }

    /// When set, the constrained bones are set relative to this bone, see getLocalTarget().
    /// Otherwise distance and direction are relative to each constrained bone's parent or the
    /// skeleton origin.
    public var relativeTarget: BoneData? {
        get {
            let result = spine_transform_constraint_data_get_relative_target(_transformConstraintDataPtr)
        return result.map { BoneData(fromPointer: $0) }
        }
        set {
            spine_transform_constraint_data_set_relative_target(_transformConstraintDataPtr, newValue?._boneDataPtr)
        }
    }

    /// An offset added to the constrained bone rotation.
    public var offsetRotation: Float {
        get {
            let result = spine_transform_constraint_data_get_offset_rotation(_transformConstraintDataPtr)
        return result
        }
        set {
            spine_transform_constraint_data_set_offset_rotation(_transformConstraintDataPtr, newValue)
        }
    }

    /// An offset added to the constrained bone X translation.
    public var offsetX: Float {
        get {
            let result = spine_transform_constraint_data_get_offset_x(_transformConstraintDataPtr)
        return result
        }
        set {
            spine_transform_constraint_data_set_offset_x(_transformConstraintDataPtr, newValue)
        }
    }

    /// An offset added to the constrained bone Y translation.
    public var offsetY: Float {
        get {
            let result = spine_transform_constraint_data_get_offset_y(_transformConstraintDataPtr)
        return result
        }
        set {
            spine_transform_constraint_data_set_offset_y(_transformConstraintDataPtr, newValue)
        }
    }

    /// An offset added to the constrained bone scaleX.
    public var offsetScaleX: Float {
        get {
            let result = spine_transform_constraint_data_get_offset_scale_x(_transformConstraintDataPtr)
        return result
        }
        set {
            spine_transform_constraint_data_set_offset_scale_x(_transformConstraintDataPtr, newValue)
        }
    }

    /// An offset added to the constrained bone scaleY.
    public var offsetScaleY: Float {
        get {
            let result = spine_transform_constraint_data_get_offset_scale_y(_transformConstraintDataPtr)
        return result
        }
        set {
            spine_transform_constraint_data_set_offset_scale_y(_transformConstraintDataPtr, newValue)
        }
    }

    /// An offset added to the constrained bone shearY.
    public var offsetShearY: Float {
        get {
            let result = spine_transform_constraint_data_get_offset_shear_y(_transformConstraintDataPtr)
        return result
        }
        set {
            spine_transform_constraint_data_set_offset_shear_y(_transformConstraintDataPtr, newValue)
        }
    }

    /// Reads the source bone's local transform instead of its world transform.
    public var localSource: Bool {
        get {
            let result = spine_transform_constraint_data_get_local_source(_transformConstraintDataPtr)
        return result
        }
        set {
            spine_transform_constraint_data_set_local_source(_transformConstraintDataPtr, newValue)
        }
    }

    /// Sets the constrained bones' local transforms instead of their world transforms.
    public var localTarget: Bool {
        get {
            let result = spine_transform_constraint_data_get_local_target(_transformConstraintDataPtr)
        return result
        }
        set {
            spine_transform_constraint_data_set_local_target(_transformConstraintDataPtr, newValue)
        }
    }

    /// Adds the source bone transform to the constrained bones instead of setting it absolutely.
    public var additive: Bool {
        get {
            let result = spine_transform_constraint_data_get_additive(_transformConstraintDataPtr)
        return result
        }
        set {
            spine_transform_constraint_data_set_additive(_transformConstraintDataPtr, newValue)
        }
    }

    /// Prevents constrained bones from exceeding the range defined by ToProperty::_offset and
    /// ToProperty::_max.
    public var clamp: Bool {
        get {
            let result = spine_transform_constraint_data_get_clamp(_transformConstraintDataPtr)
        return result
        }
        set {
            spine_transform_constraint_data_set_clamp(_transformConstraintDataPtr, newValue)
        }
    }

    /// When clamped, a percentage (0-1) of half of each property's range, the distance from the
    /// limits where the value slows.
    public var softness: Float {
        get {
            let result = spine_transform_constraint_data_get_softness(_transformConstraintDataPtr)
        return result
        }
        set {
            spine_transform_constraint_data_set_softness(_transformConstraintDataPtr, newValue)
        }
    }

    /// The mapping of transform properties to other transform properties.
    public var properties: ArrayFromProperty {
        let result = spine_transform_constraint_data_get_properties(_transformConstraintDataPtr)
        return ArrayFromProperty(fromPointer: result!)
    }

    /// The setup pose that most animations are relative to.
    public var setupPose: TransformConstraintPose {
        let result = spine_transform_constraint_data_get_setup_pose(_transformConstraintDataPtr)
        return TransformConstraintPose(fromPointer: result!)
    }

    public func createMethod(_ skeleton: Skeleton) -> Constraint {
        let result = spine_transform_constraint_data_create_method(_transformConstraintDataPtr, skeleton._skeletonPtr)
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

    /// Returns the angle wrapped to within 180 degrees of the center.
    public class func wrap(_ degrees: Float, _ center: Float) -> Float {
        let result = spine_transform_constraint_data_wrap(degrees, center)
        return result
    }

    /// Sets out to the bone's world transform relative to another bone, so world FromProperty
    /// values and ToProperty values are relative to it.
    public class func relative(_ skeleton: Skeleton, _ bone: BonePose, _ relative: BonePose, _ local: Bool, _ offsetX: Float, _ offsetY: Float, _ out: BonePose) {
        spine_transform_constraint_data_relative(skeleton._skeletonPtr, bone._bonePosePtr, relative._bonePosePtr, local, offsetX, offsetY, out._bonePosePtr)
    }

    /// Sets the bone's world transform from a pose relative to another bone, the inverse of
    /// relative().
    public class func world(_ skeleton: Skeleton, _ pose: BonePose, _ relative: BonePose, _ local: Bool, _ bone: BonePose) {
        spine_transform_constraint_data_world(skeleton._skeletonPtr, pose._bonePosePtr, relative._bonePosePtr, local, bone._bonePosePtr)
    }

    public func mapped() -> Int32 {
        let result = spine_transform_constraint_data_mapped(_transformConstraintDataPtr)
        return result
    }

    public class func rttiStatic() -> Rtti {
        let result = spine_transform_constraint_data_rtti()
        return Rtti(fromPointer: result!)
    }

    /// Sets the distance or direction of the bone from the origin.
    public class func polar(_ skeleton: Skeleton, _ bone: BonePose, _ value: Float, _ local: Bool, _ relative: Bool, _ additive: Bool, _ mix: Float, _ distance: Bool) {
        spine_transform_constraint_data_polar_2(skeleton._skeletonPtr, bone._bonePosePtr, value, local, relative, additive, mix, distance)
    }

    public override func dispose() {
        spine_transform_constraint_data_dispose(_transformConstraintDataPtr)
    }
}