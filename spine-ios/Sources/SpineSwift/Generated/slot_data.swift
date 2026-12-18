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

/// Stores the setup pose for a Slot.
@objc(SpineSlotData)
@objcMembers
public class SlotData: PosedData {
    public let _slotDataPtr: spine_slot_data

    @nonobjc
    public init(fromPointer ptr: spine_slot_data) {
        self._slotDataPtr = ptr
        super.init(fromPointer: spine_slot_data_cast_to_posed_data(ptr)!)
    }

    public convenience init(_ index: Int32, _ name: String, _ boneData: BoneData) {
        let ptr = spine_slot_data_create(index, name, boneData._boneDataPtr)
        self.init(fromPointer: ptr!)
    }

    /// The Skeleton::getSlots() index for this slot.
    public var index: Int32 {
        let result = spine_slot_data_get_index(_slotDataPtr)
        return result
    }

    /// The bone this slot belongs to.
    public var boneData: BoneData {
        let result = spine_slot_data_get_bone_data(_slotDataPtr)
        return BoneData(fromPointer: result!)
    }

    /// The name of the attachment that is visible for this slot in the setup pose, or empty if no
    /// attachment is visible.
    public var attachmentName: String {
        get {
            let result = spine_slot_data_get_attachment_name(_slotDataPtr)
        return String(cString: result!)
        }
        set {
            spine_slot_data_set_attachment_name(_slotDataPtr, newValue)
        }
    }

    /// Ordered group memberships, outer to inner.
    public var groups: ArrayGroupData {
        let result = spine_slot_data_get_groups(_slotDataPtr)
        return ArrayGroupData(fromPointer: result!)
    }

    /// False if the slot was hidden in Spine and nonessential data was exported. Does not affect
    /// runtime rendering.
    public var visible: Bool {
        get {
            let result = spine_slot_data_get_visible(_slotDataPtr)
        return result
        }
        set {
            spine_slot_data_set_visible(_slotDataPtr, newValue)
        }
    }

    /// The setup pose that most animations are relative to.
    public var setupPose: SlotPose {
        let result = spine_slot_data_get_setup_pose(_slotDataPtr)
        return SlotPose(fromPointer: result!)
    }

    public override func dispose() {
        spine_slot_data_dispose(_slotDataPtr)
    }
}