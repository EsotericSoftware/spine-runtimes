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
import 'package:universal_ffi/ffi_utils.dart';
import 'spine_dart_bindings_generated.dart';
import '../spine_bindings.dart';
import 'rtti.dart';
import 'attachment.dart';
import 'color.dart';
import 'slot_data.dart';

/// An attachment that clips rendering to an axis aligned rectangle, from its
/// slot to the end slot.
class ScissorAttachment extends Attachment {
  final Pointer<spine_scissor_attachment_wrapper> _ptr;

  ScissorAttachment.fromPointer(this._ptr)
      : super.fromPointer(SpineBindings.bindings.spine_scissor_attachment_cast_to_attachment(_ptr));

  /// Get the native pointer for FFI calls
  @override
  Pointer get nativePtr => _ptr;

  /// The native pointer for the C type spine_scissor_attachment
  Pointer<spine_scissor_attachment_wrapper> get scissorAttachmentNativePtr => _ptr;

  factory ScissorAttachment(String name) {
    final ptr = SpineBindings.bindings.spine_scissor_attachment_create(name.toNativeUtf8().cast<Char>());
    return ScissorAttachment.fromPointer(ptr);
  }

  void dispose() {
    SpineBindings.bindings.spine_scissor_attachment_dispose(_ptr);
  }

  /// Clipping is performed between the scissor's slot and the end slot. If
  /// NULL, clipping is done until the end of the skeleton's rendering.
  SlotData? get endSlot {
    final result = SpineBindings.bindings.spine_scissor_attachment_get_end_slot(_ptr);
    return result.address == 0 ? null : SlotData.fromPointer(result);
  }

  set endSlot(SlotData? value) {
    SpineBindings.bindings
        .spine_scissor_attachment_set_end_slot(_ptr, value?.slotDataNativePtr ?? Pointer.fromAddress(0));
  }

  /// The bottom left corner's x position relative to the bone's world position,
  /// in skeleton axes.
  double get x {
    final result = SpineBindings.bindings.spine_scissor_attachment_get_x(_ptr);
    return result;
  }

  set x(double value) {
    SpineBindings.bindings.spine_scissor_attachment_set_x(_ptr, value);
  }

  /// The bottom left corner's y position relative to the bone's world position,
  /// in skeleton axes.
  double get y {
    final result = SpineBindings.bindings.spine_scissor_attachment_get_y(_ptr);
    return result;
  }

  set y(double value) {
    SpineBindings.bindings.spine_scissor_attachment_set_y(_ptr, value);
  }

  /// The setup pose width.
  double get width {
    final result = SpineBindings.bindings.spine_scissor_attachment_get_width(_ptr);
    return result;
  }

  set width(double value) {
    SpineBindings.bindings.spine_scissor_attachment_set_width(_ptr, value);
  }

  /// The setup pose height.
  double get height {
    final result = SpineBindings.bindings.spine_scissor_attachment_get_height(_ptr);
    return result;
  }

  set height(double value) {
    SpineBindings.bindings.spine_scissor_attachment_set_height(_ptr, value);
  }

  /// The color of the scissor attachment as it was in Spine, or a default color
  /// if nonessential data was not exported.
  Color get color {
    final result = SpineBindings.bindings.spine_scissor_attachment_get_color(_ptr);
    return Color.fromPointer(result);
  }

  static Rtti rttiStatic() {
    final result = SpineBindings.bindings.spine_scissor_attachment_rtti();
    return Rtti.fromPointer(result);
  }
}
