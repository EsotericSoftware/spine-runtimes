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

import 'package:universal_ffi/ffi.dart';
import 'spine_dart_bindings_generated.dart';
import '../spine_bindings.dart';
import 'event.dart';
import 'event_type.dart';
import 'track_entry.dart';

/// EventQueueEntry wrapper
class EventQueueEntry {
  final Pointer<spine_event_queue_entry_wrapper> _ptr;

  EventQueueEntry.fromPointer(this._ptr);

  /// Get the native pointer for FFI calls
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_event_queue_entry
  Pointer<spine_event_queue_entry_wrapper> get eventQueueEntryNativePtr => _ptr;

  factory EventQueueEntry(EventType eventType, TrackEntry? trackEntry, Event? event) {
    final ptr = SpineBindings.bindings.spine_event_queue_entry_create(eventType.value,
        trackEntry?.trackEntryNativePtr ?? Pointer.fromAddress(0), event?.eventNativePtr ?? Pointer.fromAddress(0));
    return EventQueueEntry.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_event_queue_entry_dispose(_ptr);
  }

  EventType get type {
    final result = SpineBindings.bindings.spine_event_queue_entry_get__type(_ptr);
    return EventType.fromValue(result);
  }

  set type(EventType value) {
    SpineBindings.bindings.spine_event_queue_entry_set__type(_ptr, value.value);
  }

  TrackEntry? get entry {
    final result = SpineBindings.bindings.spine_event_queue_entry_get__entry(_ptr);
    return result.address == 0 ? null : TrackEntry.fromPointer(result);
  }

  set entry(TrackEntry? value) {
    SpineBindings.bindings
        .spine_event_queue_entry_set__entry(_ptr, value?.trackEntryNativePtr ?? Pointer.fromAddress(0));
  }

  Event? get event {
    final result = SpineBindings.bindings.spine_event_queue_entry_get__event(_ptr);
    return result.address == 0 ? null : Event.fromPointer(result);
  }

  set event(Event? value) {
    SpineBindings.bindings.spine_event_queue_entry_set__event(_ptr, value?.eventNativePtr ?? Pointer.fromAddress(0));
  }
}
