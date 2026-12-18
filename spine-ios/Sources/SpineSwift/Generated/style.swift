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

import Foundation
import SpineC

/// Base fill or stroke style, drawn in attachment order. Setters update setup data and, for keyable
/// values, the style block.
@objc(SpineStyle)
@objcMembers
open class Style: NSObject {
    public let _ptr: UnsafeMutableRawPointer
    public let _stylePtr: spine_style

    public init(fromPointer ptr: spine_style) {
        self._stylePtr = ptr
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public var rtti: Rtti {
        let result = spine_style_get_rtti(_stylePtr)
        return Rtti(fromPointer: result!)
    }

    /// The style name, unique within the attachment.
    public var name: String {
        get {
            let result = spine_style_get_name(_stylePtr)
        return String(cString: result!)
        }
        set {
            spine_style_set_name(_stylePtr, newValue)
        }
    }

    public var visible: Bool {
        get {
            let result = spine_style_get_visible(_stylePtr)
        return result
        }
        set {
            spine_style_set_visible(_stylePtr, newValue)
        }
    }

    /// The style's setup color, multiplied by the paints. Mutations don't reach the style block,
    /// use setColor().
    public var color: Color {
        let result = spine_style_get_color(_stylePtr)
        return Color(fromPointer: result!)
    }

    /// The blend mode used instead of the slot's BlendPose::getBlendMode(), a simple mode. Not
    /// keyable. Only valid if hasBlend() is true.
    public var blend: BlendMode {
        let result = spine_style_get_blend(_stylePtr)
        return BlendMode(rawValue: Int32(result.rawValue))!
    }

    /// False if the slot's blend mode is used.
    public var hasBlend: Bool {
        let result = spine_style_has_blend(_stylePtr)
        return result
    }

    /// The linear, radial, focal radial, or conic paint multiplied with the color and texture, or
    /// NULL. Owned by the style.
    public var gradient: Paint? {
        let result = spine_style_get_gradient(_stylePtr)
        return result.map { Paint(fromPointer: $0) }
    }

    /// The texture paint multiplied with the color and gradient, or NULL. Owned by the style.
    public var texture: Paint? {
        let result = spine_style_get_texture(_stylePtr)
        return result.map { Paint(fromPointer: $0) }
    }

    /// The trim window, or NULL for the whole contours. Owned by the style.
    public var trim: Trim? {
        get {
            let result = spine_style_get_trim(_stylePtr)
        return result.map { Trim(fromPointer: $0) }
        }
        set {
            spine_style_set_trim(_stylePtr, newValue?._trimPtr)
        }
    }

    /// The feather blur, or NULL for crisp edges. Owned by the style.
    public var feather: Feather? {
        get {
            let result = spine_style_get_feather(_stylePtr)
        return result.map { Feather(fromPointer: $0) }
        }
        set {
            spine_style_set_feather(_stylePtr, newValue?._featherPtr)
        }
    }

    /// True if stroke widths, dash lengths, and the feather are in shape space, where bone scale
    /// affects them. Otherwise they are in world space, uniform despite bone scale or shear.
    public var local: Bool {
        get {
            let result = spine_style_get_local(_stylePtr)
        return result
        }
        set {
            spine_style_set_local(_stylePtr, newValue)
        }
    }

    /// Indices into ShapeAttachment::getContours() of the contours the style paints, ascending and
    /// unique. Only valid if hasContours() is true, else the style paints all contours.
    public var contours: ArrayInt {
        get {
            let result = spine_style_get_contours(_stylePtr)
        return ArrayInt(fromPointer: result!)
        }
        set {
            spine_style_set_contours(_stylePtr, newValue._ptr.assumingMemoryBound(to: spine_array_int_wrapper.self))
        }
    }

    public var hasContours: Bool {
        let result = spine_style_has_contours(_stylePtr)
        return result
    }

    /// True if the style bins in vertical slabs.
    public var rotated: Bool {
        get {
            let result = spine_style_get_rotated(_stylePtr)
        return result
        }
        set {
            spine_style_set_rotated(_stylePtr, newValue)
        }
    }

    /// The index of the bone the style's contours are rigidly bound to, or -1.
    public var bone: Int32 {
        get {
            let result = spine_style_get_bone(_stylePtr)
        return result
        }
        set {
            spine_style_set_bone(_stylePtr, newValue)
        }
    }

    /// The style's index in the attachment style block, assigned by
    /// ShapeAttachment::updateStyleBlock().
    public var blockIndex: Int32 {
        let result = spine_style_get_block_index(_stylePtr)
        return result
    }

    /// The trim properties' index in the style block, or -1.
    public var blockTrim: Int32 {
        let result = spine_style_get_block_trim(_stylePtr)
        return result
    }

    /// The feather strength's index in the style block, or -1 when the style has no feather.
    public var blockFeather: Int32 {
        let result = spine_style_get_block_feather(_stylePtr)
        return result
    }

    /// The gradient properties' index in the style block, or -1 when there is no gradient.
    public var blockGradient: Int32 {
        let result = spine_style_get_block_gradient(_stylePtr)
        return result
    }

    /// The texture properties' index in the style block, or -1 when there is no texture.
    public var blockTexture: Int32 {
        let result = spine_style_get_block_texture(_stylePtr)
        return result
    }

    public var trimStart: Float {
        get { fatalError("Setter-only property") }
        set(newValue) {
            spine_style_set_trim_start(_stylePtr, newValue)
        }
    }

    public var trimEnd: Float {
        get { fatalError("Setter-only property") }
        set(newValue) {
            spine_style_set_trim_end(_stylePtr, newValue)
        }
    }

    public var trimOffset: Float {
        get { fatalError("Setter-only property") }
        set(newValue) {
            spine_style_set_trim_offset(_stylePtr, newValue)
        }
    }

    public var featherStrength: Float {
        get { fatalError("Setter-only property") }
        set(newValue) {
            spine_style_set_feather_strength(_stylePtr, newValue)
        }
    }

    public var gradientOffset: Float {
        get { fatalError("Setter-only property") }
        set(newValue) {
            spine_style_set_gradient_offset(_stylePtr, newValue)
        }
    }

    public var textureOffsetX: Float {
        get { fatalError("Setter-only property") }
        set(newValue) {
            spine_style_set_texture_offset_x(_stylePtr, newValue)
        }
    }

    public var textureOffsetY: Float {
        get { fatalError("Setter-only property") }
        set(newValue) {
            spine_style_set_texture_offset_y(_stylePtr, newValue)
        }
    }

    public var sequenceIndex: Int32 {
        get { fatalError("Setter-only property") }
        set(newValue) {
            spine_style_set_sequence_index(_stylePtr, newValue)
        }
    }

    public func setColor(_ r: Float, _ g: Float, _ b: Float, _ a: Float) {
        spine_style_set_color(_stylePtr, r, g, b, a)
    }

    /// Returns false and changes nothing unless the blend mode is simple: special blend modes and
    /// BlendMode_Hidden are for slots and groups (the reference runtime throws).
    public func setBlend(_ blend: BlendMode) -> Bool {
        let result = spine_style_set_blend(_stylePtr, spine_blend_mode(rawValue: UInt32(blend.rawValue)))
        return result
    }

    public func clearBlend() {
        spine_style_clear_blend(_stylePtr)
    }

    /// Changes the style block layout: call ShapeAttachment::updateStyleBlock() after. Takes
    /// ownership of the paint, except for a texture paint, which is rejected: returns false,
    /// changes nothing and the caller keeps ownership (the reference runtime throws).
    public func setGradient(_ gradient: Paint?) -> Bool {
        let result = spine_style_set_gradient(_stylePtr, gradient?._paintPtr)
        return result
    }

    /// Changes the style block layout: call ShapeAttachment::updateStyleBlock() after. Takes
    /// ownership of the paint, except for a paint that isn't a texture paint, which is rejected:
    /// returns false, changes nothing and the caller keeps ownership (the reference runtime
    /// throws).
    public func setTexture(_ texture: Paint?) -> Bool {
        let result = spine_style_set_texture(_stylePtr, texture?._paintPtr)
        return result
    }

    public func clearContours() {
        spine_style_clear_contours(_stylePtr)
    }

    /// Sets a gradient stop. The stop count is not keyable.
    public func setStop(_ index: Int32, _ position: Float, _ r: Float, _ g: Float, _ b: Float, _ a: Float) {
        spine_style_set_stop(_stylePtr, index, position, r, g, b, a)
    }

    /// Returns a copy of this style.
    public func copyAttachment() -> Style? {
        let result = spine_style_copy(_stylePtr)
        guard let ptr = result else { return nil }
        let rtti = spine_style_get_rtti(ptr)
        let rttiClassName = String(cString: spine_rtti_get_class_name(rtti)!)
        switch rttiClassName {
        case "Fill":
            let castedPtr = spine_style_cast_to_fill(ptr)
            return Fill(fromPointer: castedPtr!)
        case "Stroke":
            let castedPtr = spine_style_cast_to_stroke(ptr)
            return Stroke(fromPointer: castedPtr!)
        default:
            fatalError("Unknown concrete type: \(rttiClassName) for abstract class Style")
        }
    }

    public class func rttiStatic() -> Rtti {
        let result = spine_style_rtti()
        return Rtti(fromPointer: result!)
    }

}