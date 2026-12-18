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

/// Source property for a TransformConstraint.
@objc(SpineFromProperty)
@objcMembers
open class FromProperty: NSObject {
    public let _ptr: UnsafeMutableRawPointer
    public let _fromPropertyPtr: spine_from_property

    public init(fromPointer ptr: spine_from_property) {
        self._fromPropertyPtr = ptr
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public var rtti: Rtti {
        let result = spine_from_property_get_rtti(_fromPropertyPtr)
        return Rtti(fromPointer: result!)
    }

    public var offset: Float {
        get {
            let result = spine_from_property_get__offset(_fromPropertyPtr)
        return result
        }
        set {
            spine_from_property_set__offset(_fromPropertyPtr, newValue)
        }
    }

    public var to: ArrayToProperty? {
        get {
            let result = spine_from_property_get__to(_fromPropertyPtr)
        return result.map { ArrayToProperty(fromPointer: $0) }
        }
        set {
            spine_from_property_set__to(_fromPropertyPtr, newValue?._ptr.assumingMemoryBound(to: spine_array_to_property_wrapper.self))
        }
    }

    /// When true, the value is an angle that is wrapped to within 180 degrees of the middle of the
    /// mapped range.
    public func wrap(_ local: Bool) -> Bool {
        let result = spine_from_property_wrap(_fromPropertyPtr, local)
        return result
    }

    public class func rttiStatic() -> Rtti {
        let result = spine_from_property_rtti()
        return Rtti(fromPointer: result!)
    }

}