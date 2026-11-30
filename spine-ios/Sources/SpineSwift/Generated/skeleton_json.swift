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

/// SkeletonJson wrapper
@objc(SpineSkeletonJson)
@objcMembers
public class SkeletonJson: NSObject {
    public let _ptr: UnsafeMutableRawPointer

    public init(fromPointer ptr: spine_skeleton_json) {
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public convenience init(_ atlas: Atlas) {
        let ptr = spine_skeleton_json_create(atlas._ptr.assumingMemoryBound(to: spine_atlas_wrapper.self))
        self.init(fromPointer: ptr!)
    }

    public static func variant2(_ attachmentLoader: AttachmentLoader, _ ownsLoader: Bool) -> SkeletonJson {
        let ptr = spine_skeleton_json_create2(attachmentLoader._ptr.assumingMemoryBound(to: spine_attachment_loader_wrapper.self), ownsLoader)
        return SkeletonJson(fromPointer: ptr!)
    }

    public var scale: Float {
        get { fatalError("Setter-only property") }
        set(newValue) {
            spine_skeleton_json_set_scale(_ptr.assumingMemoryBound(to: spine_skeleton_json_wrapper.self), newValue)
        }
    }

    public var error: String {
        let result = spine_skeleton_json_get_error(_ptr.assumingMemoryBound(to: spine_skeleton_json_wrapper.self))
        return String(cString: result!)
    }

    public func readSkeletonDataFile(_ path: String) -> SkeletonData? {
        let result = spine_skeleton_json_read_skeleton_data_file(_ptr.assumingMemoryBound(to: spine_skeleton_json_wrapper.self), path)
        return result.map { SkeletonData(fromPointer: $0) }
    }

    public func readSkeletonData(_ json: String) -> SkeletonData? {
        let result = spine_skeleton_json_read_skeleton_data(_ptr.assumingMemoryBound(to: spine_skeleton_json_wrapper.self), json)
        return result.map { SkeletonData(fromPointer: $0) }
    }

    public func dispose() {
        spine_skeleton_json_dispose(_ptr.assumingMemoryBound(to: spine_skeleton_json_wrapper.self))
    }
}