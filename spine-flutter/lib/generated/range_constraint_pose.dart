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
import 'arrays.dart';

/// Stores the current pose for a range constraint.
class RangeConstraintPose {
  final Pointer<spine_range_constraint_pose_wrapper> _ptr;

  RangeConstraintPose.fromPointer(this._ptr);

  /// Get the native pointer for FFI calls
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_range_constraint_pose
  Pointer<spine_range_constraint_pose_wrapper> get rangeConstraintPoseNativePtr => _ptr;

  factory RangeConstraintPose() {
    final ptr = SpineBindings.bindings.spine_range_constraint_pose_create();
    return RangeConstraintPose.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_range_constraint_pose_dispose(_ptr);
  }

  void set(RangeConstraintPose pose) {
    SpineBindings.bindings.spine_range_constraint_pose_set(_ptr, pose.rangeConstraintPoseNativePtr);
  }

  /// A percentage (unbounded) that controls the mix between the constrained and
  /// unconstrained poses.
  double get mix {
    final result = SpineBindings.bindings.spine_range_constraint_pose_get_mix(_ptr);
    return result;
  }

  set mix(double value) {
    SpineBindings.bindings.spine_range_constraint_pose_set_mix(_ptr, value);
  }

  /// A percentage (0-1) of half of each property's range, the distance from the
  /// minimum or maximum where the value begins to slow.
  double get softness {
    final result = SpineBindings.bindings.spine_range_constraint_pose_get_softness(_ptr);
    return result;
  }

  set softness(double value) {
    SpineBindings.bindings.spine_range_constraint_pose_set_softness(_ptr, value);
  }

  /// The minimum and maximum for each of the
  /// RangeConstraintData::getProperties().
  ArrayFloat get limits {
    final result = SpineBindings.bindings.spine_range_constraint_pose_get_limits(_ptr);
    return ArrayFloat.fromPointer(result);
  }

  set limits(ArrayFloat value) {
    SpineBindings.bindings.spine_range_constraint_pose_set_limits(_ptr, value.nativePtr.cast());
  }

  /// The minimum value for the property at the specified index.
  double getMin(int property) {
    final result = SpineBindings.bindings.spine_range_constraint_pose_get_min(_ptr, property);
    return result;
  }

  void setMin(int property, double min) {
    SpineBindings.bindings.spine_range_constraint_pose_set_min(_ptr, property, min);
  }

  /// The maximum value for the property at the specified index.
  double getMax(int property) {
    final result = SpineBindings.bindings.spine_range_constraint_pose_get_max(_ptr, property);
    return result;
  }

  void setMax(int property, double max) {
    SpineBindings.bindings.spine_range_constraint_pose_set_max(_ptr, property, max);
  }
}
