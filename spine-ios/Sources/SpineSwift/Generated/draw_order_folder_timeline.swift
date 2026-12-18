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

/// Changes a subset of the Skeleton::getDrawOrder() draw order.
@objc(SpineDrawOrderFolderTimeline)
@objcMembers
public class DrawOrderFolderTimeline: Timeline {
    public let _drawOrderFolderTimelinePtr: spine_draw_order_folder_timeline

    @nonobjc
    public init(fromPointer ptr: spine_draw_order_folder_timeline) {
        self._drawOrderFolderTimelinePtr = ptr
        super.init(fromPointer: spine_draw_order_folder_timeline_cast_to_timeline(ptr)!)
    }

    /// - Parameter slots: Skeleton::getSlots() indices controlled by this timeline, in setup order.
    /// - Parameter slotCount: The maximum number of slots in the skeleton.
    public convenience init(_ frameCount: Int, _ slots: ArrayInt, _ slotCount: Int) {
        let ptr = spine_draw_order_folder_timeline_create(frameCount, slots._ptr.assumingMemoryBound(to: spine_array_int_wrapper.self), slotCount)
        self.init(fromPointer: ptr!)
    }

    /// The Skeleton::getSlots() indices that this timeline affects, in setup order.
    public var slots: ArrayInt {
        let result = spine_draw_order_folder_timeline_get_slots(_drawOrderFolderTimelinePtr)
        return ArrayInt(fromPointer: result!)
    }

    /// Sets the time and draw order for the specified frame.
    ///
    /// - Parameter frame: Between 0 and frameCount, inclusive.
    /// - Parameter time: The frame time in seconds.
    /// - Parameter drawOrder: Ordered getSlots() indices, or NULL to use setup pose order.
    public func setFrame(_ frame: Int, _ time: Float, _ drawOrder: ArrayInt?) {
        spine_draw_order_folder_timeline_set_frame(_drawOrderFolderTimelinePtr, frame, time, drawOrder?._ptr.assumingMemoryBound(to: spine_array_int_wrapper.self))
    }

    override public class func rttiStatic() -> Rtti {
        let result = spine_draw_order_folder_timeline_rtti()
        return Rtti(fromPointer: result!)
    }

    /// Linear search using a stride of 1.
    ///
    /// - Parameter time: Must be >= the first value in frames.
    /// - Parameter last: A value previously returned by this method for these frames to resume the search, or 0.
    ///
    /// - Returns: The index of the last value < = time.
    override public class func search(_ frames: ArrayFloat, _ time: Float, _ last: Int32) -> Int32 {
        let result = spine_draw_order_folder_timeline_search_1(frames._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self), time, last)
        return result
    }

    /// Linear search using the specified stride.
    ///
    /// - Parameter time: Must be >= the first value in frames.
    /// - Parameter last: A value previously returned by this method for these frames to resume the search, or 0.
    ///
    /// - Returns: The index of the last value < = time.
    override public class func search2(_ frames: ArrayFloat, _ time: Float, _ step: Int32, _ last: Int32) -> Int32 {
        let result = spine_draw_order_folder_timeline_search_2(frames._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self), time, step, last)
        return result
    }

    public func dispose() {
        spine_draw_order_folder_timeline_dispose(_drawOrderFolderTimelinePtr)
    }
}