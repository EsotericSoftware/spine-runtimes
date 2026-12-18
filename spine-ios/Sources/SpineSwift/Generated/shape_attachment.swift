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

/// An attachment with contours of quadratic Bezier segments, rendered with fill and stroke styles.
///
/// TODO(render): the renderer side (shape compiling, binning, caches) is not ported. The data
/// model, style block, derived geometry and world bounds are.
@objc(SpineShapeAttachment)
@objcMembers
public class ShapeAttachment: VertexAttachment {
    public let _shapeAttachmentPtr: spine_shape_attachment

    @nonobjc
    public init(fromPointer ptr: spine_shape_attachment) {
        self._shapeAttachmentPtr = ptr
        super.init(fromPointer: spine_shape_attachment_cast_to_vertex_attachment(ptr)!)
    }

    public convenience init(_ name: String) {
        let ptr = spine_shape_attachment_create(name)
        self.init(fromPointer: ptr!)
    }

    /// The shape takes ownership of the styles.
    public class func variant2(_ name: String, _ styles: ArrayStyle) -> ShapeAttachment {
        let ptr = spine_shape_attachment_create2(name, styles._ptr.assumingMemoryBound(to: spine_array_style_wrapper.self))
        return ShapeAttachment(fromPointer: ptr!)
    }

    /// The geometry version, unique across attachments, changed by modified(). A linked shape has
    /// its source's version.
    public var version: Int32 {
        let result = spine_shape_attachment_get_version(_shapeAttachmentPtr)
        return result
    }

    /// The color the attachment is tinted, to be combined with SlotPose::getColor().
    public var color: Color {
        let result = spine_shape_attachment_get_color(_shapeAttachmentPtr)
        return Color(fromPointer: result!)
    }

    /// The source shape if this is a linked shape, else NULL.
    public var sourceShape: ShapeAttachment? {
        get {
            let result = spine_shape_attachment_get_source_shape(_shapeAttachmentPtr)
        return result.map { ShapeAttachment(fromPointer: $0) }
        }
        set {
            spine_shape_attachment_set_source_shape(_shapeAttachmentPtr, newValue?._shapeAttachmentPtr)
        }
    }

    /// Ordered fill and stroke styles, owned by the shape. Call updateStyleBlock() after changing.
    public var styles: ArrayStyle {
        let result = spine_shape_attachment_get_styles(_shapeAttachmentPtr)
        return ArrayStyle(fromPointer: result!)
    }

    /// Contours as quadratic Beziers: one entry per contour, its first vertex's index < < 1, with
    /// bit 0 set when closed.
    public var contours: ArrayInt {
        get {
            let result = spine_shape_attachment_get_contours(_shapeAttachmentPtr)
        return ArrayInt(fromPointer: result!)
        }
        set {
            spine_shape_attachment_set_contours(_shapeAttachmentPtr, newValue._ptr.assumingMemoryBound(to: spine_array_int_wrapper.self))
        }
    }

    /// The number of getVertices() entries that are control points. Anchor points follow them.
    public var controlLength: Int32 {
        get {
            let result = spine_shape_attachment_get_control_length(_shapeAttachmentPtr)
        return result
        }
        set {
            spine_shape_attachment_set_control_length(_shapeAttachmentPtr, newValue)
        }
    }

    /// Contours of cubics, converted to quadratics each frame: ascending, unique indices into
    /// getContours(). Empty if none.
    public var splitContours: ArrayInt {
        get {
            let result = spine_shape_attachment_get_split_contours(_shapeAttachmentPtr)
        return ArrayInt(fromPointer: result!)
        }
        set {
            spine_shape_attachment_set_split_contours(_shapeAttachmentPtr, newValue._ptr.assumingMemoryBound(to: spine_array_int_wrapper.self))
        }
    }

    /// Contours only rigid styles paint: ascending, unique indices into getContours(). Empty if
    /// none.
    public var rigidContours: ArrayInt {
        get {
            let result = spine_shape_attachment_get_rigid_contours(_shapeAttachmentPtr)
        return ArrayInt(fromPointer: result!)
        }
        set {
            spine_shape_attachment_set_rigid_contours(_shapeAttachmentPtr, newValue._ptr.assumingMemoryBound(to: spine_array_int_wrapper.self))
        }
    }

    /// The number of styles with a bone (Style::getBone() >= 0).
    public var rigidStyleCount: Int32 {
        let result = spine_shape_attachment_get_rigid_style_count(_shapeAttachmentPtr)
        return result
    }

    /// True if a style has a blend mode.
    public var styleBlends: Bool {
        let result = spine_shape_attachment_get_style_blends(_shapeAttachmentPtr)
        return result
    }

    /// For each contour, then for the anchors at getControlLength(): the getBones() and
    /// getVertices() offsets of its first weighted vertex. Derived by modified().
    public var weightedOffsets: ArrayInt {
        let result = spine_shape_attachment_get_weighted_offsets(_shapeAttachmentPtr)
        return ArrayInt(fromPointer: result!)
    }

    /// The Skeleton::getBones() indices in getBones(), each once, ascending. Derived by modified().
    public var distinctBones: ArrayInt {
        let result = spine_shape_attachment_get_distinct_bones(_shapeAttachmentPtr)
        return ArrayInt(fromPointer: result!)
    }

    /// Nonessential cubic contours. Empty if unavailable.
    public var cubicContours: ArrayInt {
        get {
            let result = spine_shape_attachment_get_cubic_contours(_shapeAttachmentPtr)
        return ArrayInt(fromPointer: result!)
        }
        set {
            spine_shape_attachment_set_cubic_contours(_shapeAttachmentPtr, newValue._ptr.assumingMemoryBound(to: spine_array_int_wrapper.self))
        }
    }

    /// Nonessential pinned fractional quadratic count per outgoing cubic knot. Empty if
    /// unavailable.
    public var splits: ArrayFloat {
        get {
            let result = spine_shape_attachment_get_splits(_shapeAttachmentPtr)
        return ArrayFloat(fromPointer: result!)
        }
        set {
            spine_shape_attachment_set_splits(_shapeAttachmentPtr, newValue._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self))
        }
    }

    /// Nonessential cubic contour bones for weighted vertices. Empty when unavailable or no cubic
    /// vertices are weighted.
    public var cubicBones: ArrayInt {
        get {
            let result = spine_shape_attachment_get_cubic_bones(_shapeAttachmentPtr)
        return ArrayInt(fromPointer: result!)
        }
        set {
            spine_shape_attachment_set_cubic_bones(_shapeAttachmentPtr, newValue._ptr.assumingMemoryBound(to: spine_array_int_wrapper.self))
        }
    }

    /// Nonessential cubic contour vertices. Empty if unavailable.
    public var cubicVertices: ArrayFloat {
        get {
            let result = spine_shape_attachment_get_cubic_vertices(_shapeAttachmentPtr)
        return ArrayFloat(fromPointer: result!)
        }
        set {
            spine_shape_attachment_set_cubic_vertices(_shapeAttachmentPtr, newValue._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self))
        }
    }

    /// Nonessential number of weighted vertex values at the end of getCubicVertices() (2 per
    /// vertex).
    public var cubicWeightedVertexCount: Int32 {
        get {
            let result = spine_shape_attachment_get_cubic_weighted_vertex_count(_shapeAttachmentPtr)
        return result
        }
        set {
            spine_shape_attachment_set_cubic_weighted_vertex_count(_shapeAttachmentPtr, newValue)
        }
    }

    /// Call after changing the style structure to rebuild the setup block from the styles.
    public func updateStyleBlock() {
        spine_shape_attachment_update_style_block(_shapeAttachmentPtr)
    }

    /// Call after changing the vertices or topology to derive the geometry caches and style bounds,
    /// then call it on each linked shape, which copies the source's geometry. Required before the
    /// shape is used again: getters don't sync (they may be called from multiple threads), debug
    /// builds assert, and the reference runtime throws.
    public func modified() {
        spine_shape_attachment_modified(_shapeAttachmentPtr)
    }

    /// Returns a new shape with copies of this shape's styles and the source shape set to this
    /// shape's source shape, or this shape if it has none.
    public func newLinkedShape() -> ShapeAttachment {
        let result = spine_shape_attachment_new_linked_shape(_shapeAttachmentPtr)
        return ShapeAttachment(fromPointer: result!)
    }

    /// The first style with the specified name, or NULL.
    public func findStyle(_ name: String) -> Style? {
        let result = spine_shape_attachment_find_style(_shapeAttachmentPtr, name)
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

    override public class func rttiStatic() -> Rtti {
        let result = spine_shape_attachment_rtti()
        return Rtti(fromPointer: result!)
    }

    public func dispose() {
        spine_shape_attachment_dispose(_shapeAttachmentPtr)
    }
}