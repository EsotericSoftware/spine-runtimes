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
import 'bone_timeline.dart';
import 'inherit.dart';
import 'timeline.dart';

/// Changes a bone's inherit mode.
class InheritTimeline extends Timeline implements BoneTimeline {
  final Pointer<spine_inherit_timeline_wrapper> _ptr;

  InheritTimeline.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_inherit_timeline_cast_to_timeline(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  factory InheritTimeline(int frameCount, int boneIndex) {
    final ptr = SpineBindings.bindings.spine_inherit_timeline_create(frameCount, boneIndex);
    return InheritTimeline.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_inherit_timeline_dispose(_ptr);
  }

  /// Sets the inherit transform mode for the specified frame.
  ///
  /// [frame] Between 0 and frameCount, inclusive.
  /// [time] The frame time in seconds.
  void setFrame(int frame, double time, Inherit inherit) {
    SpineBindings.bindings.spine_inherit_timeline_set_frame(_ptr, frame, time, inherit.value);
  }

  @override
  int get boneIndex {
    final result = SpineBindings.bindings.spine_inherit_timeline_get_bone_index(_ptr);
    return result;
  }

  @override
  set boneIndex(int value) {
    SpineBindings.bindings.spine_inherit_timeline_set_bone_index(_ptr, value);
  }
}
