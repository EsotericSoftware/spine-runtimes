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
import 'range_constraint_base.dart';
import 'range_constraint_data.dart';
import 'skeleton.dart';

/// Limits bone transform properties to a range.
class RangeConstraint extends RangeConstraintBase {
  final Pointer<spine_range_constraint_wrapper> _ptr;

  RangeConstraint.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_range_constraint_cast_to_range_constraint_base(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_range_constraint
  Pointer<spine_range_constraint_wrapper> get rangeConstraintNativePtr => _ptr;

  factory RangeConstraint(RangeConstraintData data, Skeleton skeleton) {
    final ptr = SpineBindings.bindings
        .spine_range_constraint_create(data.rangeConstraintDataNativePtr, skeleton.skeletonNativePtr);
    return RangeConstraint.fromPointer(ptr);
  }

  @override
  void dispose() {
    SpineBindings.bindings.spine_range_constraint_dispose(_ptr);
  }

  /// The bones that will be limited by this range constraint.
  ArrayBone get bones {
    final result = SpineBindings.bindings.spine_range_constraint_get_bones(_ptr);
    return ArrayBone.fromPointer(result);
  }

  /// When set, the constrained bones are limited relative to this bone.
  Bone? get relative {
    final result = SpineBindings.bindings.spine_range_constraint_get_relative(_ptr);
    return result.address == 0 ? null : Bone.fromPointer(result);
  }

  set relative(Bone? value) {
    SpineBindings.bindings.spine_range_constraint_set_relative(_ptr, value?.boneNativePtr ?? Pointer.fromAddress(0));
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_range_constraint_rtti();
    return Rtti.fromPointer(result);
  }
}
