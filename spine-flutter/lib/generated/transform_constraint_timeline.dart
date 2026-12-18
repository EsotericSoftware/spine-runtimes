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
import 'curve_timeline.dart';

/// Changes TransformConstraintPose::getMixRotate(),
/// TransformConstraintPose::getMixX(), TransformConstraintPose::getMixY(),
/// TransformConstraintPose::getMixScaleX(),
/// TransformConstraintPose::getMixScaleY(),
/// TransformConstraintPose::getMixShearY(),
/// TransformConstraintPose::getMixDistance(), and
/// TransformConstraintPose::getMixDirection().
class TransformConstraintTimeline extends CurveTimeline implements ConstraintTimeline {
  final Pointer<spine_transform_constraint_timeline_wrapper> _ptr;

  TransformConstraintTimeline.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_transform_constraint_timeline_cast_to_curve_timeline(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_transform_constraint_timeline
  Pointer<spine_transform_constraint_timeline_wrapper> get transformConstraintTimelineNativePtr => _ptr;

  @override
  Pointer<spine_constraint_timeline_wrapper> get constraintTimelineNativePtr =>
      SpineBindings.bindings.spine_transform_constraint_timeline_cast_to_constraint_timeline(_ptr);

  factory TransformConstraintTimeline(int frameCount, int bezierCount, int constraintIndex) {
    final ptr =
        SpineBindings.bindings.spine_transform_constraint_timeline_create(frameCount, bezierCount, constraintIndex);
    return TransformConstraintTimeline.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_transform_constraint_timeline_dispose(_ptr);
  }

  @override
  int get constraintIndex {
    final result = SpineBindings.bindings.spine_transform_constraint_timeline_get_constraint_index(_ptr);
    return result;
  }

  /// SETFRAMEChanges TransformConstraintPose::getMixRotate(),
  /// TransformConstraintPose::getMixX(), TransformConstraintPose::getMixY(),
  /// TransformConstraintPose::getMixScaleX(),
  /// TransformConstraintPose::getMixScaleY(),
  /// TransformConstraintPose::getMixShearY(),
  /// TransformConstraintPose::getMixDistance(), and
  /// TransformConstraintPose::getMixDirection().
  ///
  /// [frame] Between 0 and frameCount, inclusive.
  /// [time] The frame time in seconds.
  void setFrame(int frame, double time, double mixRotate, double mixX, double mixY, double mixScaleX, double mixScaleY,
      double mixShearY, double mixDistance, double mixDirection) {
    SpineBindings.bindings.spine_transform_constraint_timeline_set_frame(
        _ptr, frame, time, mixRotate, mixX, mixY, mixScaleX, mixScaleY, mixShearY, mixDistance, mixDirection);
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_transform_constraint_timeline_rtti();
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
        SpineBindings.bindings.spine_transform_constraint_timeline_search_1(frames.nativePtr.cast(), time, last);
    return result;
  }

  /// Linear search using the specified stride.
  ///
  /// [time] Must be >= the first value in frames.
  /// [last] A value previously returned by this method for these frames to resume the search, or 0.
  ///
  /// Returns The index of the last value < = time.
  static int search2(ArrayFloat frames, double time, int step, int last) {
    final result =
        SpineBindings.bindings.spine_transform_constraint_timeline_search_2(frames.nativePtr.cast(), time, step, last);
    return result;
  }
}
