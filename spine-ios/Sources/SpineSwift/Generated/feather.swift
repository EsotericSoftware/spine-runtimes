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

/// A blur for a ShapeAttachment style, shifted by the offset from its getAnchor() origin anchor
/// point to the tip anchor point.
@objc(SpineFeather)
@objcMembers
public class Feather: NSObject {
    public let _ptr: UnsafeMutableRawPointer
    public let _featherPtr: spine_feather

    public init(fromPointer ptr: spine_feather) {
        self._featherPtr = ptr
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public override convenience init() {
        let ptr = spine_feather_create()
        self.init(fromPointer: ptr!)
    }

    public class func from(_ other: Feather) -> Feather {
        let ptr = spine_feather_create2(other._featherPtr)
        return Feather(fromPointer: ptr!)
    }

    /// Blur radius in shape coordinates, or world coordinates for a style that isn't
    /// Style::getLocal().
    public var strength: Float {
        get {
            let result = spine_feather_get_strength(_featherPtr)
        return result
        }
        set {
            spine_feather_set_strength(_featherPtr, newValue)
        }
    }

    /// True if the inverse blur is clipped by the contour.
    public var inner: Bool {
        get {
            let result = spine_feather_get_inner(_featherPtr)
        return result
        }
        set {
            spine_feather_set_inner(_featherPtr, newValue)
        }
    }

    /// The offset in the ShapeAttachment world vertices of the origin anchor point, followed by the
    /// tip.
    public var anchor: Int32 {
        get {
            let result = spine_feather_get_anchor(_featherPtr)
        return result
        }
        set {
            spine_feather_set_anchor(_featherPtr, newValue)
        }
    }

    public func dispose() {
        spine_feather_dispose(_featherPtr)
    }
}