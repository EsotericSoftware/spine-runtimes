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

/// Slider wrapper
@objc(SpineSlider)
@objcMembers
public class Slider: SliderBase {
    public let _sliderPtr: spine_slider

    @nonobjc
    public init(fromPointer ptr: spine_slider) {
        self._sliderPtr = ptr
        super.init(fromPointer: spine_slider_cast_to_slider_base(ptr)!)
    }

    public convenience init(_ data: SliderData, _ skeleton: Skeleton) {
        let ptr = spine_slider_create(data._sliderDataPtr, skeleton._skeletonPtr)
        self.init(fromPointer: ptr!)
    }

    /// When set, the bone's transform property is used to set the slider's SliderPose::getTime().
    public var bone: Bone? {
        get {
            let result = spine_slider_get_bone(_sliderPtr)
        return result.map { Bone(fromPointer: $0) }
        }
        set {
            spine_slider_set_bone(_sliderPtr, newValue?._bonePtr)
        }
    }

    /// The slot of the SliderData::getVertexSource() vertex source, else NULL. Ignored when the
    /// data has no vertex source (the reference runtime throws when applying), then the bone is
    /// used.
    public var slot: Slot? {
        get {
            let result = spine_slider_get_slot(_sliderPtr)
        return result.map { Slot(fromPointer: $0) }
        }
        set {
            spine_slider_set_slot(_sliderPtr, newValue?._slotPtr)
        }
    }

    /// When set, the bone is read relative to this bone.
    public var relative: Bone? {
        get {
            let result = spine_slider_get_relative(_sliderPtr)
        return result.map { Bone(fromPointer: $0) }
        }
        set {
            spine_slider_set_relative(_sliderPtr, newValue?._bonePtr)
        }
    }

    override public class func rttiStatic() -> Rtti {
        let result = spine_slider_rtti()
        return Rtti(fromPointer: result!)
    }

    public override func dispose() {
        spine_slider_dispose(_sliderPtr)
    }
}