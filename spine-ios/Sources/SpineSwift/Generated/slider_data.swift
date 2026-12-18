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

/// Stores the setup pose for a Slider
@objc(SpineSliderData)
@objcMembers
public class SliderData: PosedData, ConstraintData {
    public let _sliderDataPtr: spine_slider_data
    public var _constraintDataPtr: spine_constraint_data { spine_slider_data_cast_to_constraint_data(_sliderDataPtr)! }

    @nonobjc
    public init(fromPointer ptr: spine_slider_data) {
        self._sliderDataPtr = ptr
        super.init(fromPointer: spine_slider_data_cast_to_posed_data(ptr)!)
    }

    public convenience init(_ name: String) {
        let ptr = spine_slider_data_create(name)
        self.init(fromPointer: ptr!)
    }

    public var rtti: Rtti {
        let result = spine_slider_data_get_rtti(_sliderDataPtr)
        return Rtti(fromPointer: result!)
    }

    /// The animation the slider will apply.
    public var animation: Animation {
        get {
            let result = spine_slider_data_get_animation(_sliderDataPtr)
        return Animation(fromPointer: result!)
        }
        set {
            spine_slider_data_set_animation(_sliderDataPtr, newValue._animationPtr)
        }
    }

    /// When true, the animation is applied by adding it to the current pose rather than overwriting
    /// it.
    public var additive: Bool {
        get {
            let result = spine_slider_data_get_additive(_sliderDataPtr)
        return result
        }
        set {
            spine_slider_data_set_additive(_sliderDataPtr, newValue)
        }
    }

    /// When true, the animation repeats after its duration, otherwise the last frame is used.
    public var loop: Bool {
        get {
            let result = spine_slider_data_get_loop(_sliderDataPtr)
        return result
        }
        set {
            spine_slider_data_set_loop(_sliderDataPtr, newValue)
        }
    }

    /// When set, the bone's transform property is used to set the slider's SliderPose::getTime().
    public var bone: BoneData? {
        get {
            let result = spine_slider_data_get_bone(_sliderDataPtr)
        return result.map { BoneData(fromPointer: $0) }
        }
        set {
            spine_slider_data_set_bone(_sliderDataPtr, newValue?._boneDataPtr)
        }
    }

    /// When a bone is set, the specified transform property is used to set the slider's
    /// SliderPose::getTime(). When set, the world transform read from the vertices is used to set
    /// the slider's time. Owned by this data.
    public var vertexSource: VertexSource? {
        get {
            let result = spine_slider_data_get_vertex_source(_sliderDataPtr)
        return result.map { VertexSource(fromPointer: $0) }
        }
        set {
            spine_slider_data_set_vertex_source(_sliderDataPtr, newValue?._vertexSourcePtr)
        }
    }

    /// When a bone is set, the bone is read relative to this bone.
    public var relative: BoneData? {
        get {
            let result = spine_slider_data_get_relative(_sliderDataPtr)
        return result.map { BoneData(fromPointer: $0) }
        }
        set {
            spine_slider_data_set_relative(_sliderDataPtr, newValue?._boneDataPtr)
        }
    }

    public var property: FromProperty? {
        get {
            let result = spine_slider_data_get_property(_sliderDataPtr)
        guard let ptr = result else { return nil }
        let rtti = spine_from_property_get_rtti(ptr)
        let rttiClassName = String(cString: spine_rtti_get_class_name(rtti)!)
        switch rttiClassName {
        case "FromDirection":
            let castedPtr = spine_from_property_cast_to_from_direction(ptr)
            return FromDirection(fromPointer: castedPtr!)
        case "FromDistance":
            let castedPtr = spine_from_property_cast_to_from_distance(ptr)
            return FromDistance(fromPointer: castedPtr!)
        case "FromRotate":
            let castedPtr = spine_from_property_cast_to_from_rotate(ptr)
            return FromRotate(fromPointer: castedPtr!)
        case "FromScaleX":
            let castedPtr = spine_from_property_cast_to_from_scale_x(ptr)
            return FromScaleX(fromPointer: castedPtr!)
        case "FromScaleY":
            let castedPtr = spine_from_property_cast_to_from_scale_y(ptr)
            return FromScaleY(fromPointer: castedPtr!)
        case "FromShearY":
            let castedPtr = spine_from_property_cast_to_from_shear_y(ptr)
            return FromShearY(fromPointer: castedPtr!)
        case "FromX":
            let castedPtr = spine_from_property_cast_to_from_x(ptr)
            return FromX(fromPointer: castedPtr!)
        case "FromY":
            let castedPtr = spine_from_property_cast_to_from_y(ptr)
            return FromY(fromPointer: castedPtr!)
        default:
            fatalError("Unknown concrete type: \(rttiClassName) for abstract class FromProperty")
        }
        }
        set {
            spine_slider_data_set_property(_sliderDataPtr, newValue?._fromPropertyPtr)
        }
    }

    /// When a bone is set, this is the scale of the property value in relation to the slider time.
    public var scale: Float {
        get {
            let result = spine_slider_data_get_scale(_sliderDataPtr)
        return result
        }
        set {
            spine_slider_data_set_scale(_sliderDataPtr, newValue)
        }
    }

    /// When a bone is set, the offset is added to the property.
    public var offset: Float {
        get {
            let result = spine_slider_data_get_offset(_sliderDataPtr)
        return result
        }
        set {
            spine_slider_data_set_offset(_sliderDataPtr, newValue)
        }
    }

    /// When a bone is set, the maximum slider time for the bone property range, or 0 if
    /// nonessential data was not exported.
    public var max: Float {
        get {
            let result = spine_slider_data_get_max(_sliderDataPtr)
        return result
        }
        set {
            spine_slider_data_set_max(_sliderDataPtr, newValue)
        }
    }

    /// When true and a bone is set, the bone's local transform property is read instead of its
    /// world transform. When a bone is set and not looping, a percentage (0-1) of half of the time
    /// range from the offset to the max where the time slows.
    public var softness: Float {
        get {
            let result = spine_slider_data_get_softness(_sliderDataPtr)
        return result
        }
        set {
            spine_slider_data_set_softness(_sliderDataPtr, newValue)
        }
    }

    public var local: Bool {
        get {
            let result = spine_slider_data_get_local(_sliderDataPtr)
        return result
        }
        set {
            spine_slider_data_set_local(_sliderDataPtr, newValue)
        }
    }

    /// The setup pose that most animations are relative to.
    public var setupPose: SliderPose {
        let result = spine_slider_data_get_setup_pose(_sliderDataPtr)
        return SliderPose(fromPointer: result!)
    }

    /// Creates a slider instance.
    public func createMethod(_ skeleton: Skeleton) -> Constraint {
        let result = spine_slider_data_create_method(_sliderDataPtr, skeleton._skeletonPtr)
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
        let result = spine_slider_data_rtti()
        return Rtti(fromPointer: result!)
    }

    public override func dispose() {
        spine_slider_data_dispose(_sliderDataPtr)
    }
}