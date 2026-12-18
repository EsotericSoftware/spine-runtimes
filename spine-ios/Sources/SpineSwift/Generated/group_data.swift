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

/// Stores the setup pose for a Group.
@objc(SpineGroupData)
@objcMembers
public class GroupData: PosedData {
    public let _groupDataPtr: spine_group_data

    @nonobjc
    public init(fromPointer ptr: spine_group_data) {
        self._groupDataPtr = ptr
        super.init(fromPointer: spine_group_data_cast_to_posed_data(ptr)!)
    }

    public convenience init(_ index: Int32, _ name: String) {
        let ptr = spine_group_data_create(index, name)
        self.init(fromPointer: ptr!)
    }

    /// The SkeletonData::getGroups() and Skeleton::getGroups() index of this group.
    public var index: Int32 {
        let result = spine_group_data_get_index(_groupDataPtr)
        return result
    }

    /// The slot used as this group's clip source, or NULL if clipping is disabled or getClipGroup()
    /// is the source. The slot's attachment is also drawn unless it is hidden (Slot::isHidden()).
    public var clipSlot: SlotData? {
        get {
            let result = spine_group_data_get_clip_slot(_groupDataPtr)
        return result.map { SlotData(fromPointer: $0) }
        }
        set {
            spine_group_data_set_clip_slot(_groupDataPtr, newValue?._slotDataPtr)
        }
    }

    /// The group used as this group's clip source, or NULL if clipping is disabled or getClipSlot()
    /// is the source. The source is all slots or attachments in the clip group. Members are also
    /// drawn unless they are hidden (Slot::isHidden()), eg by the clip group's blend mode.
    public var clipGroup: GroupData? {
        get {
            let result = spine_group_data_get_clip_group(_groupDataPtr)
        return result.map { GroupData(fromPointer: $0) }
        }
        set {
            spine_group_data_set_clip_group(_groupDataPtr, newValue?._groupDataPtr)
        }
    }

    /// When true, the group's slots are rendered to a buffer and combined so tinting, opacity, and
    /// clipping apply to the group as a whole. The buffer is drawn with the GroupPose blend mode.
    public var combine: Bool {
        get {
            let result = spine_group_data_get_combine(_groupDataPtr)
        return result
        }
        set {
            spine_group_data_set_combine(_groupDataPtr, newValue)
        }
    }

    /// When true, pixels outside the clip source are kept instead of pixels inside it.
    public var clipInverse: Bool {
        get {
            let result = spine_group_data_get_clip_inverse(_groupDataPtr)
        return result
        }
        set {
            spine_group_data_set_clip_inverse(_groupDataPtr, newValue)
        }
    }

    /// When true, the clip source's luminance is the coverage instead of its alpha.
    public var clipLuminance: Bool {
        get {
            let result = spine_group_data_get_clip_luminance(_groupDataPtr)
        return result
        }
        set {
            spine_group_data_set_clip_luminance(_groupDataPtr, newValue)
        }
    }

    /// False if the group was hidden in Spine and nonessential data was exported. Does not affect
    /// runtime rendering.
    public var visible: Bool {
        get {
            let result = spine_group_data_get_visible(_groupDataPtr)
        return result
        }
        set {
            spine_group_data_set_visible(_groupDataPtr, newValue)
        }
    }

    /// The setup pose that most animations are relative to.
    public var setupPose: GroupPose {
        let result = spine_group_data_get_setup_pose(_groupDataPtr)
        return GroupPose(fromPointer: result!)
    }

    public override func dispose() {
        spine_group_data_dispose(_groupDataPtr)
    }
}