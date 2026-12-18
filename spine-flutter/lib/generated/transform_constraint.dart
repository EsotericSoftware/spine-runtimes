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
import 'bone.dart';
import 'skeleton.dart';
import 'slot.dart';
import 'transform_constraint_base.dart';
import 'transform_constraint_data.dart';

/// Adjusts the world transform of the constrained bones to match that of the
/// source bone.
///
/// See https://esotericsoftware.com/spine-transform-constraints Transform
/// constraints in the Spine User Guide.
class TransformConstraint extends TransformConstraintBase {
  final Pointer<spine_transform_constraint_wrapper> _ptr;

  TransformConstraint.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_transform_constraint_cast_to_transform_constraint_base(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_transform_constraint
  Pointer<spine_transform_constraint_wrapper> get transformConstraintNativePtr => _ptr;

  factory TransformConstraint(TransformConstraintData data, Skeleton skeleton) {
    final ptr = SpineBindings.bindings
        .spine_transform_constraint_create(data.transformConstraintDataNativePtr, skeleton.skeletonNativePtr);
    return TransformConstraint.fromPointer(ptr);
  }

  @override
  void dispose() {
    SpineBindings.bindings.spine_transform_constraint_dispose(_ptr);
  }

  /// The bones that will be modified by this transform constraint.
  ArrayBone get bones {
    final result = SpineBindings.bindings.spine_transform_constraint_get_bones(_ptr);
    return ArrayBone.fromPointer(result);
  }

  /// The bone whose world transform will be copied to the constrained bones, or
  /// NULL when the TransformConstraintData::getVertexSource() is used.
  Bone? get source {
    final result = SpineBindings.bindings.spine_transform_constraint_get_source(_ptr);
    return result.address == 0 ? null : Bone.fromPointer(result);
  }

  set source(Bone? value) {
    SpineBindings.bindings.spine_transform_constraint_set_source(_ptr, value?.boneNativePtr ?? Pointer.fromAddress(0));
  }

  /// The slot of the TransformConstraintData::getVertexSource() vertex source,
  /// else NULL. Ignored when the data has no vertex source; with neither a
  /// source bone nor a vertex source slot the constraint does nothing (the
  /// reference runtime throws).
  Slot? get sourceSlot {
    final result = SpineBindings.bindings.spine_transform_constraint_get_source_slot(_ptr);
    return result.address == 0 ? null : Slot.fromPointer(result);
  }

  set sourceSlot(Slot? value) {
    SpineBindings.bindings
        .spine_transform_constraint_set_source_slot(_ptr, value?.slotNativePtr ?? Pointer.fromAddress(0));
  }

  /// When set, the source bone is read relative to this bone.
  Bone? get relativeSource {
    final result = SpineBindings.bindings.spine_transform_constraint_get_relative_source(_ptr);
    return result.address == 0 ? null : Bone.fromPointer(result);
  }

  set relativeSource(Bone? value) {
    SpineBindings.bindings
        .spine_transform_constraint_set_relative_source(_ptr, value?.boneNativePtr ?? Pointer.fromAddress(0));
  }

  /// When set, the constrained bones are set relative to this bone.
  Bone? get relativeTarget {
    final result = SpineBindings.bindings.spine_transform_constraint_get_relative_target(_ptr);
    return result.address == 0 ? null : Bone.fromPointer(result);
  }

  set relativeTarget(Bone? value) {
    SpineBindings.bindings
        .spine_transform_constraint_set_relative_target(_ptr, value?.boneNativePtr ?? Pointer.fromAddress(0));
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_transform_constraint_rtti();
    return Rtti.fromPointer(result);
  }
}
