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
import 'inherit.dart';

/// Stores a bone's local pose.
class BoneLocal {
  final Pointer<spine_bone_local_wrapper> _ptr;

  BoneLocal.fromPointer(this._ptr);

  /// Get the native pointer for FFI calls
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_bone_local
  Pointer<spine_bone_local_wrapper> get boneLocalNativePtr => _ptr;

  factory BoneLocal() {
    final ptr = SpineBindings.bindings.spine_bone_local_create();
    return BoneLocal.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_bone_local_dispose(_ptr);
  }

  void set(BoneLocal pose) {
    SpineBindings.bindings.spine_bone_local_set(_ptr, pose.boneLocalNativePtr);
  }

  /// The local x translation.
  double get x {
    final result = SpineBindings.bindings.spine_bone_local_get_x(_ptr);
    return result;
  }

  set x(double value) {
    SpineBindings.bindings.spine_bone_local_set_x(_ptr, value);
  }

  /// The local y translation.
  double get y {
    final result = SpineBindings.bindings.spine_bone_local_get_y(_ptr);
    return result;
  }

  set y(double value) {
    SpineBindings.bindings.spine_bone_local_set_y(_ptr, value);
  }

  /// Sets local x and y translation.
  void setPosition(double x, double y) {
    SpineBindings.bindings.spine_bone_local_set_position(_ptr, x, y);
  }

  /// The local rotation in degrees, counter clockwise.
  double get rotation {
    final result = SpineBindings.bindings.spine_bone_local_get_rotation(_ptr);
    return result;
  }

  set rotation(double value) {
    SpineBindings.bindings.spine_bone_local_set_rotation(_ptr, value);
  }

  /// The local scaleX.
  double get scaleX {
    final result = SpineBindings.bindings.spine_bone_local_get_scale_x(_ptr);
    return result;
  }

  set scaleX(double value) {
    SpineBindings.bindings.spine_bone_local_set_scale_x(_ptr, value);
  }

  /// The local scaleY.
  double get scaleY {
    final result = SpineBindings.bindings.spine_bone_local_get_scale_y(_ptr);
    return result;
  }

  set scaleY(double value) {
    SpineBindings.bindings.spine_bone_local_set_scale_y(_ptr, value);
  }

  /// The local shearX.
  double get shearX {
    final result = SpineBindings.bindings.spine_bone_local_get_shear_x(_ptr);
    return result;
  }

  set shearX(double value) {
    SpineBindings.bindings.spine_bone_local_set_shear_x(_ptr, value);
  }

  /// The local shearY.
  double get shearY {
    final result = SpineBindings.bindings.spine_bone_local_get_shear_y(_ptr);
    return result;
  }

  set shearY(double value) {
    SpineBindings.bindings.spine_bone_local_set_shear_y(_ptr, value);
  }

  /// Determines how parent world transforms affect this bone.
  Inherit get inherit {
    final result = SpineBindings.bindings.spine_bone_local_get_inherit(_ptr);
    return Inherit.fromValue(result);
  }

  set inherit(Inherit value) {
    SpineBindings.bindings.spine_bone_local_set_inherit(_ptr, value.value);
  }

  /// Sets local scaleX and scaleY.
  void setScale(double scaleX, double scaleY) {
    SpineBindings.bindings.spine_bone_local_set_scale_1(_ptr, scaleX, scaleY);
  }

  /// Sets local scaleX and scaleY to the same value.
  set scale2(double value) {
    SpineBindings.bindings.spine_bone_local_set_scale_2(_ptr, value);
  }
}
