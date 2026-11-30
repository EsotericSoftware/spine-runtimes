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

/// Atlas wrapper
@objc(SpineAtlas)
@objcMembers
public class Atlas: NSObject {
    public let _ptr: UnsafeMutableRawPointer

    public init(fromPointer ptr: spine_atlas) {
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public var pages: ArrayAtlasPage {
        let result = spine_atlas_get_pages(_ptr.assumingMemoryBound(to: spine_atlas_wrapper.self))
        return ArrayAtlasPage(fromPointer: result!)
    }

    public var regions: ArrayAtlasRegion {
        let result = spine_atlas_get_regions(_ptr.assumingMemoryBound(to: spine_atlas_wrapper.self))
        return ArrayAtlasRegion(fromPointer: result!)
    }

    public func flipV() {
        spine_atlas_flip_v(_ptr.assumingMemoryBound(to: spine_atlas_wrapper.self))
    }

    /// Returns the first region found with the specified name. This method uses String comparison
    /// to find the region, so the result should be cached rather than calling this method multiple
    /// times.
    ///
    /// - Returns: The region, or nullptr.
    public func findRegion(_ name: String) -> AtlasRegion? {
        let result = spine_atlas_find_region(_ptr.assumingMemoryBound(to: spine_atlas_wrapper.self), name)
        return result.map { AtlasRegion(fromPointer: $0) }
    }

    public func dispose() {
        spine_atlas_dispose(_ptr.assumingMemoryBound(to: spine_atlas_wrapper.self))
    }
}