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

/// Limits bone transform properties to a range.
@objc(SpineRangeConstraint)
@objcMembers
public class RangeConstraint: RangeConstraintBase {
    public let _rangeConstraintPtr: spine_range_constraint

    @nonobjc
    public init(fromPointer ptr: spine_range_constraint) {
        self._rangeConstraintPtr = ptr
        super.init(fromPointer: spine_range_constraint_cast_to_range_constraint_base(ptr)!)
    }

    public convenience init(_ data: RangeConstraintData, _ skeleton: Skeleton) {
        let ptr = spine_range_constraint_create(data._rangeConstraintDataPtr, skeleton._skeletonPtr)
        self.init(fromPointer: ptr!)
    }

    /// The bones that will be limited by this range constraint.
    public var bones: ArrayBone {
        let result = spine_range_constraint_get_bones(_rangeConstraintPtr)
        return ArrayBone(fromPointer: result!)
    }

    /// When set, the constrained bones are limited relative to this bone.
    public var relative: Bone? {
        get {
            let result = spine_range_constraint_get_relative(_rangeConstraintPtr)
        return result.map { Bone(fromPointer: $0) }
        }
        set {
            spine_range_constraint_set_relative(_rangeConstraintPtr, newValue?._bonePtr)
        }
    }

    override public class func rttiStatic() -> Rtti {
        let result = spine_range_constraint_rtti()
        return Rtti(fromPointer: result!)
    }

    public override func dispose() {
        spine_range_constraint_dispose(_rangeConstraintPtr)
    }
}