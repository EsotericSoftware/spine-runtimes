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
import 'path_constraint_base.dart';
import 'path_constraint_data.dart';
import 'skeleton.dart';
import 'slot.dart';

/// PathConstraint wrapper
class PathConstraint extends PathConstraintBase {
  final Pointer<spine_path_constraint_wrapper> _ptr;

  PathConstraint.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_path_constraint_cast_to_path_constraint_base(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_path_constraint
  Pointer<spine_path_constraint_wrapper> get pathConstraintNativePtr => _ptr;

  factory PathConstraint(PathConstraintData data, Skeleton skeleton) {
    final ptr = SpineBindings.bindings
        .spine_path_constraint_create(data.pathConstraintDataNativePtr, skeleton.skeletonNativePtr);
    return PathConstraint.fromPointer(ptr);
  }

  @override
  void dispose() {
    SpineBindings.bindings.spine_path_constraint_dispose(_ptr);
  }

  /// The bones that will be modified by this path constraint.
  ArrayBone get bones {
    final result = SpineBindings.bindings.spine_path_constraint_get_bones(_ptr);
    return ArrayBone.fromPointer(result);
  }

  /// The slot whose path attachment will be used to constrained the bones.
  Slot get slot {
    final result = SpineBindings.bindings.spine_path_constraint_get_slot(_ptr);
    return Slot.fromPointer(result);
  }

  set slot(Slot value) {
    SpineBindings.bindings.spine_path_constraint_set_slot(_ptr, value.slotNativePtr);
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_path_constraint_rtti();
    return Rtti.fromPointer(result);
  }
}
