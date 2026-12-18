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

/// Loads skeleton data in the Spine JSON format.
///
/// JSON is human readable but the binary format is much smaller on disk and faster to load. See
/// SkeletonBinary.
///
/// See [Spine JSON format](https://esotericsoftware.com/spine-json-format) and [JSON and binary
/// data](https://esotericsoftware.com/spine-loading-skeleton-data#JSON-and-binary-data) in the
/// Spine Runtimes Guide.
@objc(SpineSkeletonJson)
@objcMembers
public class SkeletonJson: SkeletonLoader {
    public let _skeletonJsonPtr: spine_skeleton_json

    @nonobjc
    public init(fromPointer ptr: spine_skeleton_json) {
        self._skeletonJsonPtr = ptr
        super.init(fromPointer: spine_skeleton_json_cast_to_skeleton_loader(ptr)!)
    }

    public convenience init(_ atlas: Atlas) {
        let ptr = spine_skeleton_json_create(atlas._atlasPtr)
        self.init(fromPointer: ptr!)
    }

    public override class func variant2(_ attachmentLoader: AttachmentLoader, _ ownsLoader: Bool) -> SkeletonJson {
        let ptr = spine_skeleton_json_create2(attachmentLoader._attachmentLoaderPtr, ownsLoader)
        return SkeletonJson(fromPointer: ptr!)
    }

    public var error: String {
        let result = spine_skeleton_json_get_error(_skeletonJsonPtr)
        return String(cString: result!)
    }

    /// Returns NULL on failure, see getError().
    public func readSkeletonDataFile(_ path: String) -> SkeletonData? {
        let result = spine_skeleton_json_read_skeleton_data_file(_skeletonJsonPtr, path)
        return result.map { SkeletonData(fromPointer: $0) }
    }

    /// Returns NULL on failure, see getError().
    public func readSkeletonData(_ json: String) -> SkeletonData? {
        let result = spine_skeleton_json_read_skeleton_data(_skeletonJsonPtr, json)
        return result.map { SkeletonData(fromPointer: $0) }
    }

    public override func dispose() {
        spine_skeleton_json_dispose(_skeletonJsonPtr)
    }
}