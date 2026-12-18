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

/// Stores the setup pose and all of the stateless data for a skeleton.
///
/// See Data objects in the Spine Runtimes Guide.
@objc(SpineSkeletonData)
@objcMembers
public class SkeletonData: NSObject {
    public let _ptr: UnsafeMutableRawPointer
    public let _skeletonDataPtr: spine_skeleton_data

    public init(fromPointer ptr: spine_skeleton_data) {
        self._skeletonDataPtr = ptr
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public override convenience init() {
        let ptr = spine_skeleton_data_create()
        self.init(fromPointer: ptr!)
    }

    /// The skeleton's name, which by default is the name of the skeleton data file when possible,
    /// or null when a name hasn't been set.
    public var name: String {
        get {
            let result = spine_skeleton_data_get_name(_skeletonDataPtr)
        return String(cString: result!)
        }
        set {
            spine_skeleton_data_set_name(_skeletonDataPtr, newValue)
        }
    }

    /// The skeleton's bones, sorted parent first. The root bone is always the first bone.
    public var bones: ArrayBoneData {
        let result = spine_skeleton_data_get_bones(_skeletonDataPtr)
        return ArrayBoneData(fromPointer: result!)
    }

    /// The skeleton's slots in the setup pose draw order.
    public var slots: ArraySlotData {
        let result = spine_skeleton_data_get_slots(_skeletonDataPtr)
        return ArraySlotData(fromPointer: result!)
    }

    /// The skeleton's groups.
    public var groups: ArrayGroupData {
        let result = spine_skeleton_data_get_groups(_skeletonDataPtr)
        return ArrayGroupData(fromPointer: result!)
    }

    /// All skins, including the default skin.
    public var skins: ArraySkin {
        let result = spine_skeleton_data_get_skins(_skeletonDataPtr)
        return ArraySkin(fromPointer: result!)
    }

    /// The skeleton's default skin. By default this skin contains all attachments that were not in
    /// a skin in Spine.
    ///
    /// - Returns: May be NULL.
    public var defaultSkin: Skin? {
        get {
            let result = spine_skeleton_data_get_default_skin(_skeletonDataPtr)
        return result.map { Skin(fromPointer: $0) }
        }
        set {
            spine_skeleton_data_set_default_skin(_skeletonDataPtr, newValue?._skinPtr)
        }
    }

    /// The skeleton's events.
    public var events: ArrayEventData {
        let result = spine_skeleton_data_get_events(_skeletonDataPtr)
        return ArrayEventData(fromPointer: result!)
    }

    /// The skeleton's animations.
    public var animations: ArrayAnimation {
        let result = spine_skeleton_data_get_animations(_skeletonDataPtr)
        return ArrayAnimation(fromPointer: result!)
    }

    /// The skeleton's constraints.
    public var constraints: ArrayConstraintData {
        let result = spine_skeleton_data_get_constraints(_skeletonDataPtr)
        return ArrayConstraintData(fromPointer: result!)
    }

    /// The X coordinate of the skeleton's axis aligned bounding box in the setup pose.
    public var x: Float {
        get {
            let result = spine_skeleton_data_get_x(_skeletonDataPtr)
        return result
        }
        set {
            spine_skeleton_data_set_x(_skeletonDataPtr, newValue)
        }
    }

    /// The Y coordinate of the skeleton's axis aligned bounding box in the setup pose.
    public var y: Float {
        get {
            let result = spine_skeleton_data_get_y(_skeletonDataPtr)
        return result
        }
        set {
            spine_skeleton_data_set_y(_skeletonDataPtr, newValue)
        }
    }

    /// The width of the skeleton's axis aligned bounding box in the setup pose.
    public var width: Float {
        get {
            let result = spine_skeleton_data_get_width(_skeletonDataPtr)
        return result
        }
        set {
            spine_skeleton_data_set_width(_skeletonDataPtr, newValue)
        }
    }

    /// The height of the skeleton's axis aligned bounding box in the setup pose.
    public var height: Float {
        get {
            let result = spine_skeleton_data_get_height(_skeletonDataPtr)
        return result
        }
        set {
            spine_skeleton_data_set_height(_skeletonDataPtr, newValue)
        }
    }

    /// Baseline scale factor for applying physics and other effects based on distance to
    /// non-scalable properties, such as angle or scale. Default is 100.
    public var referenceScale: Float {
        get {
            let result = spine_skeleton_data_get_reference_scale(_skeletonDataPtr)
        return result
        }
        set {
            spine_skeleton_data_set_reference_scale(_skeletonDataPtr, newValue)
        }
    }

    /// The Spine version used to export this data, or NULL.
    public var version: String {
        get {
            let result = spine_skeleton_data_get_version(_skeletonDataPtr)
        return String(cString: result!)
        }
        set {
            spine_skeleton_data_set_version(_skeletonDataPtr, newValue)
        }
    }

    /// The skeleton data hash. This value will change if any of the skeleton data has changed.
    public var hashString: String {
        get {
            let result = spine_skeleton_data_get_hash(_skeletonDataPtr)
        return String(cString: result!)
        }
        set {
            spine_skeleton_data_set_hash(_skeletonDataPtr, newValue)
        }
    }

    /// The path to the images folder as defined in Spine, or null if nonessential data was not
    /// exported.
    public var imagesPath: String {
        get {
            let result = spine_skeleton_data_get_images_path(_skeletonDataPtr)
        return String(cString: result!)
        }
        set {
            spine_skeleton_data_set_images_path(_skeletonDataPtr, newValue)
        }
    }

    /// The path to the audio folder as defined in Spine, or null if nonessential data was not
    /// exported.
    public var audioPath: String {
        get {
            let result = spine_skeleton_data_get_audio_path(_skeletonDataPtr)
        return String(cString: result!)
        }
        set {
            spine_skeleton_data_set_audio_path(_skeletonDataPtr, newValue)
        }
    }

    /// The dopesheet FPS in Spine. Available only when nonessential data was exported.
    public var fps: Float {
        get {
            let result = spine_skeleton_data_get_fps(_skeletonDataPtr)
        return result
        }
        set {
            spine_skeleton_data_set_fps(_skeletonDataPtr, newValue)
        }
    }

    /// Finds a bone by comparing each bone's name. It is more efficient to cache the results of
    /// this method than to call it multiple times.
    ///
    /// - Returns: May be NULL.
    public func findBone(_ boneName: String) -> BoneData? {
        let result = spine_skeleton_data_find_bone(_skeletonDataPtr, boneName)
        return result.map { BoneData(fromPointer: $0) }
    }

    /// - Returns: May be NULL.
    public func findSlot(_ slotName: String) -> SlotData? {
        let result = spine_skeleton_data_find_slot(_skeletonDataPtr, slotName)
        return result.map { SlotData(fromPointer: $0) }
    }

    /// Finds a group by comparing each group's name. It is more efficient to cache the results of
    /// this method than to call it multiple times.
    ///
    /// - Returns: May be NULL.
    public func findGroup(_ groupName: String) -> GroupData? {
        let result = spine_skeleton_data_find_group(_skeletonDataPtr, groupName)
        return result.map { GroupData(fromPointer: $0) }
    }

    /// - Returns: May be NULL.
    public func findSkin(_ skinName: String) -> Skin? {
        let result = spine_skeleton_data_find_skin(_skeletonDataPtr, skinName)
        return result.map { Skin(fromPointer: $0) }
    }

    /// - Returns: May be NULL.
    public func findEvent(_ eventDataName: String) -> EventData? {
        let result = spine_skeleton_data_find_event(_skeletonDataPtr, eventDataName)
        return result.map { EventData(fromPointer: $0) }
    }

    /// - Returns: May be NULL.
    public func findAnimation(_ animationName: String) -> Animation? {
        let result = spine_skeleton_data_find_animation(_skeletonDataPtr, animationName)
        return result.map { Animation(fromPointer: $0) }
    }

    /// Collects animations used by slider constraints.
    public func findSliderAnimations(_ animations: ArrayAnimation) -> ArrayAnimation {
        let result = spine_skeleton_data_find_slider_animations(_skeletonDataPtr, animations._ptr.assumingMemoryBound(to: spine_array_animation_wrapper.self))
        return ArrayAnimation(fromPointer: result!)
    }

    public func dispose() {
        spine_skeleton_data_dispose(_skeletonDataPtr)
    }
}