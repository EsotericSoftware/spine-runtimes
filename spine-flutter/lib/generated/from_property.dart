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

/// Source property for a TransformConstraint.
abstract class FromProperty {
  final Pointer<spine_from_property_wrapper> _ptr;

  FromProperty.fromPointer(this._ptr);

  /// Get the native pointer for FFI calls
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_from_property
  Pointer<spine_from_property_wrapper> get fromPropertyNativePtr => _ptr;

  Rtti get rtti {
    final result = SpineBindings.bindings.spine_from_property_get_rtti(_ptr);
    return Rtti.fromPointer(result);
  }

  /// When true, the value is an angle that is wrapped to within 180 degrees of
  /// the middle of the mapped range.
  bool wrap(bool local) {
    final result = SpineBindings.bindings.spine_from_property_wrap(_ptr, local);
    return result;
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_from_property_rtti();
    return Rtti.fromPointer(result);
  }

  double get offset {
    final result = SpineBindings.bindings.spine_from_property_get__offset(_ptr);
    return result;
  }

  set offset(double value) {
    SpineBindings.bindings.spine_from_property_set__offset(_ptr, value);
  }

  ArrayToProperty? get to {
    final result = SpineBindings.bindings.spine_from_property_get__to(_ptr);
    return result.address == 0 ? null : ArrayToProperty.fromPointer(result);
  }

  set to(ArrayToProperty? value) {
    SpineBindings.bindings.spine_from_property_set__to(_ptr, value?.nativePtr.cast() ?? Pointer.fromAddress(0));
  }
}
