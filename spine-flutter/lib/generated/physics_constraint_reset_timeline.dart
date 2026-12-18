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
import 'constraint_timeline.dart';
import 'timeline.dart';

/// Resets a physics constraint when specific animation times are reached.
class PhysicsConstraintResetTimeline extends Timeline implements ConstraintTimeline {
  final Pointer<spine_physics_constraint_reset_timeline_wrapper> _ptr;

  PhysicsConstraintResetTimeline.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_physics_constraint_reset_timeline_cast_to_timeline(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_physics_constraint_reset_timeline
  Pointer<spine_physics_constraint_reset_timeline_wrapper> get physicsConstraintResetTimelineNativePtr => _ptr;

  @override
  Pointer<spine_constraint_timeline_wrapper> get constraintTimelineNativePtr =>
      SpineBindings.bindings.spine_physics_constraint_reset_timeline_cast_to_constraint_timeline(_ptr);

  /// [constraintIndex] -1 for all physics constraints in the skeleton.
  factory PhysicsConstraintResetTimeline(int frameCount, int constraintIndex) {
    final ptr = SpineBindings.bindings.spine_physics_constraint_reset_timeline_create(frameCount, constraintIndex);
    return PhysicsConstraintResetTimeline.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_physics_constraint_reset_timeline_dispose(_ptr);
  }

  /// The Skeleton::getConstraints() index of the physics constraint that will
  /// be reset when this timeline is applied, or -1 if all physics constraints
  /// in the skeleton will be reset.
  @override
  int get constraintIndex {
    final result = SpineBindings.bindings.spine_physics_constraint_reset_timeline_get_constraint_index(_ptr);
    return result;
  }

  /// Sets the time for the specified frame.
  ///
  /// [frame] Between 0 and frameCount, inclusive.
  void setFrame(int frame, double time) {
    SpineBindings.bindings.spine_physics_constraint_reset_timeline_set_frame(_ptr, frame, time);
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_physics_constraint_reset_timeline_rtti();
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
        SpineBindings.bindings.spine_physics_constraint_reset_timeline_search_1(frames.nativePtr.cast(), time, last);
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
        .spine_physics_constraint_reset_timeline_search_2(frames.nativePtr.cast(), time, step, last);
    return result;
  }
}
