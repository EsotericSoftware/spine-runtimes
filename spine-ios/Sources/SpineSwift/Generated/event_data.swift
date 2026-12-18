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

/// Stores the setup pose values for an Event.
@objc(SpineEventData)
@objcMembers
public class EventData: NSObject {
    public let _ptr: UnsafeMutableRawPointer
    public let _eventDataPtr: spine_event_data

    public init(fromPointer ptr: spine_event_data) {
        self._eventDataPtr = ptr
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public convenience init(_ name: String) {
        let ptr = spine_event_data_create(name)
        self.init(fromPointer: ptr!)
    }

    /// The name of the event, unique across all events in the skeleton.
    public var name: String {
        let result = spine_event_data_get_name(_eventDataPtr)
        return String(cString: result!)
    }

    /// Path to an audio file relative to the audio folder as defined in Spine.
    public var audioPath: String {
        get {
            let result = spine_event_data_get_audio_path(_eventDataPtr)
        return String(cString: result!)
        }
        set {
            spine_event_data_set_audio_path(_eventDataPtr, newValue)
        }
    }

    /// True if the event has an audio path, even an empty one. Events with audio have a volume and
    /// balance.
    public var hasAudioPath: Bool {
        get {
            let result = spine_event_data_has_audio_path(_eventDataPtr)
        return result
        }
        set {
            spine_event_data_set_has_audio_path(_eventDataPtr, newValue)
        }
    }

    /// The setup values that are shared by all events with this data.
    public var getSetupPose: Event {
        let result = spine_event_data_get_setup_pose_1(_eventDataPtr)
        return Event(fromPointer: result!)
    }

    public var setupPose2: Event {
        let result = spine_event_data_get_setup_pose_2(_eventDataPtr)
        return Event(fromPointer: result!)
    }

    public func dispose() {
        spine_event_data_dispose(_eventDataPtr)
    }
}