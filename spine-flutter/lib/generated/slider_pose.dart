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

/// Stores a pose for a slider.
class SliderPose {
  final Pointer<spine_slider_pose_wrapper> _ptr;

  SliderPose.fromPointer(this._ptr);

  /// Get the native pointer for FFI calls
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_slider_pose
  Pointer<spine_slider_pose_wrapper> get sliderPoseNativePtr => _ptr;

  factory SliderPose() {
    final ptr = SpineBindings.bindings.spine_slider_pose_create();
    return SliderPose.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_slider_pose_dispose(_ptr);
  }

  void set(SliderPose pose) {
    SpineBindings.bindings.spine_slider_pose_set(_ptr, pose.sliderPoseNativePtr);
  }

  /// The time in SliderData::getAnimation() to apply the animation.
  double get time {
    final result = SpineBindings.bindings.spine_slider_pose_get_time(_ptr);
    return result;
  }

  set time(double value) {
    SpineBindings.bindings.spine_slider_pose_set_time(_ptr, value);
  }

  /// A percentage (unbounded) that controls the mix between the constrained and
  /// unconstrained poses.
  double get mix {
    final result = SpineBindings.bindings.spine_slider_pose_get_mix(_ptr);
    return result;
  }

  set mix(double value) {
    SpineBindings.bindings.spine_slider_pose_set_mix(_ptr, value);
  }
}
