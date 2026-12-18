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

/// Sequence wrapper
@objc(SpineSequence)
@objcMembers
public class Sequence: NSObject {
    public let _ptr: UnsafeMutableRawPointer
    public let _sequencePtr: spine_sequence

    public init(fromPointer ptr: spine_sequence) {
        self._sequencePtr = ptr
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    /// - Parameter count: The number of texture regions this sequence will display.
    /// - Parameter pathSuffix: If true, getPath(String, int) has a numeric suffix. If false, all regions will use the same path, so count should be 1.
    public convenience init(_ count: Int32, _ pathSuffix: Bool) {
        let ptr = spine_sequence_create(count, pathSuffix)
        self.init(fromPointer: ptr!)
    }

    /// Copy constructor.
    public class func from(_ other: Sequence) -> Sequence {
        let ptr = spine_sequence_create2(other._sequencePtr)
        return Sequence(fromPointer: ptr!)
    }

    /// The list of texture regions this sequence will display.
    public var regions: ArrayTextureRegion {
        let result = spine_sequence_get_regions(_sequencePtr)
        return ArrayTextureRegion(fromPointer: result!)
    }

    /// The starting number for the numeric getPath(String, int) suffix.
    public var start: Int32 {
        get {
            let result = spine_sequence_get_start(_sequencePtr)
        return result
        }
        set {
            spine_sequence_set_start(_sequencePtr, newValue)
        }
    }

    /// The minimum number of digits in the numeric getPath(String, int) suffix, for zero padding. 0
    /// for no zero padding.
    public var digits: Int32 {
        get {
            let result = spine_sequence_get_digits(_sequencePtr)
        return result
        }
        set {
            spine_sequence_set_digits(_sequencePtr, newValue)
        }
    }

    /// The index of the region to show for the setup pose.
    public var setupIndex: Int32 {
        get {
            let result = spine_sequence_get_setup_index(_sequencePtr)
        return result
        }
        set {
            spine_sequence_set_setup_index(_sequencePtr, newValue)
        }
    }

    /// Returns true if getPath(String, int) has a numeric suffix.
    public var hasPathSuffix: Bool {
        let result = spine_sequence_has_path_suffix(_sequencePtr)
        return result
    }

    /// Returns a unique ID for this sequence.
    public var id: Int32 {
        let result = spine_sequence_get_id(_sequencePtr)
        return result
    }

    /// Returns the getRegions() index for SlotPose::getSequenceIndex().
    public func resolveIndex(_ pose: SlotPose) -> Int32 {
        let result = spine_sequence_resolve_index(_sequencePtr, pose._slotPosePtr)
        return result
    }

    /// Returns the regions index to display for the specified time and mode.
    ///
    /// - Parameter index: The index at beforeTime.
    /// - Parameter beforeTime: The time of the frame that set the index.
    /// - Parameter delay: The time between regions.
    public func indexAt(_ time: Float, _ mode: SequenceMode, _ index: Int32, _ beforeTime: Float, _ delay: Float) -> Int32 {
        let result = spine_sequence_index_at(_sequencePtr, time, spine_sequence_mode(rawValue: UInt32(mode.rawValue)), index, beforeTime, delay)
        return result
    }

    /// Returns the texture region from getRegions() for the specified index.
    public func getRegion(_ index: Int32) -> TextureRegion? {
        let result = spine_sequence_get_region(_sequencePtr, index)
        return result.map { TextureRegion(fromPointer: $0) }
    }

    /// Returns the UVs for the specified index. getRegions() must be populated and update() called
    /// before calling this method.
    public func getUVs(_ index: Int32) -> ArrayFloat {
        let result = spine_sequence_get_u_vs(_sequencePtr, index)
        return ArrayFloat(fromPointer: result!)
    }

    /// Returns vertex offsets from the center of a RegionAttachment. Invalid to call for a
    /// MeshAttachment.
    public func getOffsets(_ index: Int32) -> ArrayFloat {
        let result = spine_sequence_get_offsets(_sequencePtr, index)
        return ArrayFloat(fromPointer: result!)
    }

    /// Returns the specified base path with an optional numeric suffix for the specified index.
    public func getPath(_ basePath: String, _ index: Int32) -> String {
        let result = spine_sequence_get_path(_sequencePtr, basePath, index)
        return String(cString: result!)
    }

    /// Computes UVs and offsets for the specified attachment. Must be called if the regions or
    /// attachment properties are changed.
    public func update(_ attachment: RegionAttachment) {
        spine_sequence_update_1(_sequencePtr, attachment._regionAttachmentPtr)
    }

    public func update2(_ attachment: MeshAttachment) {
        spine_sequence_update_2(_sequencePtr, attachment._meshAttachmentPtr)
    }

    public func dispose() {
        spine_sequence_dispose(_sequencePtr)
    }
}