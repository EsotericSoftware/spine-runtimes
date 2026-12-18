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

/// Adjusts the world transform of the constrained bones to match that of the source bone.
///
/// See https://esotericsoftware.com/spine-transform-constraints Transform constraints in the Spine
/// User Guide.
@objc(SpineTransformConstraint)
@objcMembers
public class TransformConstraint: TransformConstraintBase {
    public let _transformConstraintPtr: spine_transform_constraint

    @nonobjc
    public init(fromPointer ptr: spine_transform_constraint) {
        self._transformConstraintPtr = ptr
        super.init(fromPointer: spine_transform_constraint_cast_to_transform_constraint_base(ptr)!)
    }

    public convenience init(_ data: TransformConstraintData, _ skeleton: Skeleton) {
        let ptr = spine_transform_constraint_create(data._transformConstraintDataPtr, skeleton._skeletonPtr)
        self.init(fromPointer: ptr!)
    }

    /// The bones that will be modified by this transform constraint.
    public var bones: ArrayBone {
        let result = spine_transform_constraint_get_bones(_transformConstraintPtr)
        return ArrayBone(fromPointer: result!)
    }

    /// The bone whose world transform will be copied to the constrained bones, or NULL when the
    /// TransformConstraintData::getVertexSource() is used.
    public var source: Bone? {
        get {
            let result = spine_transform_constraint_get_source(_transformConstraintPtr)
        return result.map { Bone(fromPointer: $0) }
        }
        set {
            spine_transform_constraint_set_source(_transformConstraintPtr, newValue?._bonePtr)
        }
    }

    /// The slot of the TransformConstraintData::getVertexSource() vertex source, else NULL. Ignored
    /// when the data has no vertex source; with neither a source bone nor a vertex source slot the
    /// constraint does nothing (the reference runtime throws).
    public var sourceSlot: Slot? {
        get {
            let result = spine_transform_constraint_get_source_slot(_transformConstraintPtr)
        return result.map { Slot(fromPointer: $0) }
        }
        set {
            spine_transform_constraint_set_source_slot(_transformConstraintPtr, newValue?._slotPtr)
        }
    }

    /// When set, the source bone is read relative to this bone.
    public var relativeSource: Bone? {
        get {
            let result = spine_transform_constraint_get_relative_source(_transformConstraintPtr)
        return result.map { Bone(fromPointer: $0) }
        }
        set {
            spine_transform_constraint_set_relative_source(_transformConstraintPtr, newValue?._bonePtr)
        }
    }

    /// When set, the constrained bones are set relative to this bone.
    public var relativeTarget: Bone? {
        get {
            let result = spine_transform_constraint_get_relative_target(_transformConstraintPtr)
        return result.map { Bone(fromPointer: $0) }
        }
        set {
            spine_transform_constraint_set_relative_target(_transformConstraintPtr, newValue?._bonePtr)
        }
    }

    override public class func rttiStatic() -> Rtti {
        let result = spine_transform_constraint_rtti()
        return Rtti(fromPointer: result!)
    }

    public override func dispose() {
        spine_transform_constraint_dispose(_transformConstraintPtr)
    }
}