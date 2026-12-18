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

/// Constrained property for a TransformConstraint.
@objc(SpineToProperty)
@objcMembers
open class ToProperty: NSObject {
    public let _ptr: UnsafeMutableRawPointer
    public let _toPropertyPtr: spine_to_property

    public init(fromPointer ptr: spine_to_property) {
        self._toPropertyPtr = ptr
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public var rtti: Rtti {
        let result = spine_to_property_get_rtti(_toPropertyPtr)
        return Rtti(fromPointer: result!)
    }

    public var offset: Float {
        get {
            let result = spine_to_property_get__offset(_toPropertyPtr)
        return result
        }
        set {
            spine_to_property_set__offset(_toPropertyPtr, newValue)
        }
    }

    public var max: Float {
        get {
            let result = spine_to_property_get__max(_toPropertyPtr)
        return result
        }
        set {
            spine_to_property_set__max(_toPropertyPtr, newValue)
        }
    }

    public var scale: Float {
        get {
            let result = spine_to_property_get__scale(_toPropertyPtr)
        return result
        }
        set {
            spine_to_property_set__scale(_toPropertyPtr, newValue)
        }
    }

    /// Reads the mix for this property from the specified pose.
    public func mix(_ pose: TransformConstraintPose) -> Float {
        let result = spine_to_property_mix(_toPropertyPtr, pose._transformConstraintPosePtr)
        return result
    }

    /// Applies the value to this property.
    public func apply(_ skeleton: Skeleton, _ bone: BonePose, _ value: Float, _ mix: Float, _ local: Bool, _ relative: Bool, _ additive: Bool) {
        spine_to_property_apply(_toPropertyPtr, skeleton._skeletonPtr, bone._bonePosePtr, value, mix, local, relative, additive)
    }

    public class func rttiStatic() -> Rtti {
        let result = spine_to_property_rtti()
        return Rtti(fromPointer: result!)
    }

}