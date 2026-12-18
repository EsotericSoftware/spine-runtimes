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

/// BoneData wrapper
@objc(SpineBoneData)
@objcMembers
public class BoneData: PosedData {
    public let _boneDataPtr: spine_bone_data

    @nonobjc
    public init(fromPointer ptr: spine_bone_data) {
        self._boneDataPtr = ptr
        super.init(fromPointer: spine_bone_data_cast_to_posed_data(ptr)!)
    }

    public convenience init(_ index: Int32, _ name: String, _ parent: BoneData?) {
        let ptr = spine_bone_data_create(index, name, parent?._boneDataPtr)
        self.init(fromPointer: ptr!)
    }

    /// The Skeleton::getBones() index for this bone.
    public var index: Int32 {
        let result = spine_bone_data_get_index(_boneDataPtr)
        return result
    }

    /// The parent bone, or NULL if this bone is the root.
    public var parent: BoneData? {
        let result = spine_bone_data_get_parent(_boneDataPtr)
        return result.map { BoneData(fromPointer: $0) }
    }

    public var length: Float {
        get {
            let result = spine_bone_data_get_length(_boneDataPtr)
        return result
        }
        set {
            spine_bone_data_set_length(_boneDataPtr, newValue)
        }
    }

    public var color: Color {
        let result = spine_bone_data_get_color(_boneDataPtr)
        return Color(fromPointer: result!)
    }

    /// The bone icon name as it was in Spine, or empty if nonessential data was not exported.
    public var icon: String {
        get {
            let result = spine_bone_data_get_icon(_boneDataPtr)
        return String(cString: result!)
        }
        set {
            spine_bone_data_set_icon(_boneDataPtr, newValue)
        }
    }

    /// The bone icon's display size scale, or 1 if nonessential data was not exported.
    public var iconSize: Float {
        get {
            let result = spine_bone_data_get_icon_size(_boneDataPtr)
        return result
        }
        set {
            spine_bone_data_set_icon_size(_boneDataPtr, newValue)
        }
    }

    /// The bone icon's display rotation in degrees, or 0 if nonessential data was not exported.
    public var iconRotation: Float {
        get {
            let result = spine_bone_data_get_icon_rotation(_boneDataPtr)
        return result
        }
        set {
            spine_bone_data_set_icon_rotation(_boneDataPtr, newValue)
        }
    }

    public var visible: Bool {
        get {
            let result = spine_bone_data_get_visible(_boneDataPtr)
        return result
        }
        set {
            spine_bone_data_set_visible(_boneDataPtr, newValue)
        }
    }

    /// The setup pose that most animations are relative to.
    public var setupPose: BonePose {
        let result = spine_bone_data_get_setup_pose(_boneDataPtr)
        return BonePose(fromPointer: result!)
    }

    public override func dispose() {
        spine_bone_data_dispose(_boneDataPtr)
    }
}