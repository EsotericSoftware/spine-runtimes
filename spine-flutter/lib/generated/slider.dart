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
import 'rtti.dart';
import 'bone.dart';
import 'skeleton.dart';
import 'slider_base.dart';
import 'slider_data.dart';
import 'slot.dart';

/// Slider wrapper
class Slider extends SliderBase {
  final Pointer<spine_slider_wrapper> _ptr;

  Slider.fromPointer(this._ptr) : super.fromPointer(SpineBindings.bindings.spine_slider_cast_to_slider_base(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_slider
  Pointer<spine_slider_wrapper> get sliderNativePtr => _ptr;

  factory Slider(SliderData data, Skeleton skeleton) {
    final ptr = SpineBindings.bindings.spine_slider_create(data.sliderDataNativePtr, skeleton.skeletonNativePtr);
    return Slider.fromPointer(ptr);
  }

  @override
  void dispose() {
    SpineBindings.bindings.spine_slider_dispose(_ptr);
  }

  /// When set, the bone's transform property is used to set the slider's
  /// SliderPose::getTime().
  Bone? get bone {
    final result = SpineBindings.bindings.spine_slider_get_bone(_ptr);
    return result.address == 0 ? null : Bone.fromPointer(result);
  }

  set bone(Bone? value) {
    SpineBindings.bindings.spine_slider_set_bone(_ptr, value?.boneNativePtr ?? Pointer.fromAddress(0));
  }

  /// The slot of the SliderData::getVertexSource() vertex source, else NULL.
  /// Ignored when the data has no vertex source (the reference runtime throws
  /// when applying), then the bone is used.
  Slot? get slot {
    final result = SpineBindings.bindings.spine_slider_get_slot(_ptr);
    return result.address == 0 ? null : Slot.fromPointer(result);
  }

  set slot(Slot? value) {
    SpineBindings.bindings.spine_slider_set_slot(_ptr, value?.slotNativePtr ?? Pointer.fromAddress(0));
  }

  /// When set, the bone is read relative to this bone.
  Bone? get relative {
    final result = SpineBindings.bindings.spine_slider_get_relative(_ptr);
    return result.address == 0 ? null : Bone.fromPointer(result);
  }

  set relative(Bone? value) {
    SpineBindings.bindings.spine_slider_set_relative(_ptr, value?.boneNativePtr ?? Pointer.fromAddress(0));
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_slider_rtti();
    return Rtti.fromPointer(result);
  }
}
