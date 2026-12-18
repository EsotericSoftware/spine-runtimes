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
import 'arrays.dart';
import 'physics_constraint_timeline.dart';

/// Changes PhysicsConstraintPose::getStrength().
class PhysicsConstraintStrengthTimeline extends PhysicsConstraintTimeline {
  final Pointer<spine_physics_constraint_strength_timeline_wrapper> _ptr;

  PhysicsConstraintStrengthTimeline.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings
            .spine_physics_constraint_strength_timeline_cast_to_physics_constraint_timeline(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_physics_constraint_strength_timeline
  Pointer<spine_physics_constraint_strength_timeline_wrapper> get physicsConstraintStrengthTimelineNativePtr => _ptr;

  factory PhysicsConstraintStrengthTimeline(int frameCount, int bezierCount, int constraintIndex) {
    final ptr = SpineBindings.bindings
        .spine_physics_constraint_strength_timeline_create(frameCount, bezierCount, constraintIndex);
    return PhysicsConstraintStrengthTimeline.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_physics_constraint_strength_timeline_dispose(_ptr);
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_physics_constraint_strength_timeline_rtti();
    return Rtti.fromPointer(result);
  }

  /// Linear search using a stride of 1.
  ///
  /// [time] Must be >= the first value in frames.
  /// [last] A value previously returned by this method for these frames to resume the search, or 0.
  ///
  /// Returns The index of the last value < = time.
  static int search(ArrayFloat frames, double time, int last) {
    final result =
        SpineBindings.bindings.spine_physics_constraint_strength_timeline_search_1(frames.nativePtr.cast(), time, last);
    return result;
  }

  /// Linear search using the specified stride.
  ///
  /// [time] Must be >= the first value in frames.
  /// [last] A value previously returned by this method for these frames to resume the search, or 0.
  ///
  /// Returns The index of the last value < = time.
  static int search2(ArrayFloat frames, double time, int step, int last) {
    final result = SpineBindings.bindings
        .spine_physics_constraint_strength_timeline_search_2(frames.nativePtr.cast(), time, step, last);
    return result;
  }
}
