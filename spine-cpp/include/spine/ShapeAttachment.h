/******************************************************************************
 * Spine Runtimes License Agreement
 * Last updated November 14, 2026. Replaces all prior versions.
 *
 * Copyright (c) 2013-2026, Esoteric Software LLC
 *
 * You may integrate the Spine Runtimes into software or otherwise create
 * derivative works of the Spine Runtimes (collectively, "Products"), provided
 * that:
 *   (a) each user of the Products obtains their own Spine Editor license, unless
 *   you have licensed the Spine Editor and comply with Section 2 of the Spine
 *   Editor License Agreement (https://esotericsoftware.com/spine-editor-license);
 *   (b) Products made available to others do not substitute for the Spine Editor
 *   in creating or editing skeletons or animations for the Spine Runtimes; and
 *   (c) redistribution of the Products in any form includes this license and
 *   copyright notice.
 * A user is any person or entity that uses a Product other than to integrate
 * or evaluate the Spine Runtimes.
 *
 * THE SPINE RUNTIMES ARE PROVIDED BY ESOTERIC SOFTWARE LLC "AS IS" AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL ESOTERIC SOFTWARE LLC BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES,
 * BUSINESS INTERRUPTION, OR LOSS OF USE, DATA, OR PROFITS) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THE
 * SPINE RUNTIMES, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *****************************************************************************/

#ifndef Spine_ShapeAttachment_h
#define Spine_ShapeAttachment_h

#include <spine/VertexAttachment.h>
#include <spine/Color.h>

namespace spine {
	class Style;

	/// An attachment with contours of quadratic Bezier segments, rendered with fill and stroke styles.
	///
	/// TODO(render): the renderer side (shape compiling, binning, caches) is not ported. The data model, style block, derived
	/// geometry and world bounds are.
	class SP_API ShapeAttachment : public VertexAttachment {
		friend class SkeletonBinary;
		friend class SkeletonJson;
		friend class Style;
		friend class Stroke;

		RTTI_DECL

	public:
		explicit ShapeAttachment(const String &name);

		/// The shape takes ownership of the styles.
		ShapeAttachment(const String &name, Array<Style *> &styles);

		virtual ~ShapeAttachment();

		/// Call after changing the style structure to rebuild the setup block from the styles.
		void updateStyleBlock();

		/// Call after changing the vertices or topology to derive the geometry caches and style bounds, then call it on each linked
		/// shape, which copies the source's geometry. Required before the shape is used again: getters don't sync (they may be called
		/// from multiple threads), debug builds assert, and the reference runtime throws.
		void modified();

		/// The geometry version, unique across attachments, changed by modified(). A linked shape has its source's version.
		int getVersion();

		/// The color the attachment is tinted, to be combined with SlotPose::getColor().
		Color &getColor();

		/// The source shape if this is a linked shape, else NULL.
		ShapeAttachment *getSourceShape();

		/// Sets the source shape, sharing its geometry. Call modified() after.
		void setSourceShape(ShapeAttachment *sourceShape);

		/// Returns a new shape with copies of this shape's styles and the source shape set to this shape's source shape, or this
		/// shape if it has none.
		ShapeAttachment &newLinkedShape();

		/// The first style with the specified name, or NULL.
		Style *findStyle(const String &name);

		/// Ordered fill and stroke styles, owned by the shape. Call updateStyleBlock() after changing.
		Array<Style *> &getStyles();

		/// Contours as quadratic Beziers: one entry per contour, its first vertex's index << 1, with bit 0 set when closed.
		Array<int> &getContours();
		void setContours(Array<int> &contours);

		/// The number of getVertices() entries that are control points. Anchor points follow them.
		int getControlLength();
		void setControlLength(int controlLength);

		/// Contours of cubics, converted to quadratics each frame: ascending, unique indices into getContours(). Empty if none.
		Array<int> &getSplitContours();
		void setSplitContours(Array<int> &splitContours);

		/// The setup values of the styles' keyable properties.
		virtual Array<float> &getSetupBlock() override;
		virtual bool hasSetupBlock() override;

		/// Contours only rigid styles paint: ascending, unique indices into getContours(). Empty if none.
		Array<int> &getRigidContours();
		void setRigidContours(Array<int> &rigidContours);

		/// The number of styles with a bone (Style::getBone() >= 0).
		int getRigidStyleCount();

		/// True if a style has a blend mode.
		bool getStyleBlends();

		/// For each contour, then for the anchors at getControlLength(): the getBones() and getVertices() offsets of its first
		/// weighted vertex. Derived by modified().
		Array<int> &getWeightedOffsets();

		/// The Skeleton::getBones() indices in getBones(), each once, ascending. Derived by modified().
		Array<int> &getDistinctBones();

		/// Stroke and feather padded world AABB: minX,minY,maxX,maxY. The shape must be the slot's applied attachment.
		/// @return False if nothing is visible.
		bool getWorldBounds(Skeleton &skeleton, Slot &slot, float *bounds, Array<float> &scratch);

		/// Nonessential cubic contours. Empty if unavailable.
		Array<int> &getCubicContours();
		void setCubicContours(Array<int> &cubicContours);

		/// Nonessential pinned fractional quadratic count per outgoing cubic knot. Empty if unavailable.
		Array<float> &getSplits();
		void setSplits(Array<float> &splits);

		/// Nonessential cubic contour bones for weighted vertices. Empty when unavailable or no cubic vertices are weighted.
		Array<int> &getCubicBones();
		void setCubicBones(Array<int> &cubicBones);

		/// Nonessential cubic contour vertices. Empty if unavailable.
		Array<float> &getCubicVertices();
		void setCubicVertices(Array<float> &cubicVertices);

		/// Nonessential number of weighted vertex values at the end of getCubicVertices() (2 per vertex).
		int getCubicWeightedVertexCount();
		void setCubicWeightedVertexCount(int cubicWeightedVertexCount);

		virtual Attachment &copy() override;

	private:
		void updateStyle(Style &style);
		void updateStyleFlags();
		void updateStyleBounds();
		void updateStyleBounds(Style &style);
		void rigidBounds(Array<int> *list, float *bounds);
		void deriveWeightedOffsets();
		void deriveDistinctBones();
		void copySourceGeometry();
		ShapeAttachment *derived();
		int visibleLength(Slot &slot);
		bool pad(Skeleton *skeleton, Slot &slot, float *world, float *local, int localOffset, int localLength, float minX, float minY, float maxX,
				 float maxY, float *bounds, Array<float> *scratch);

		static int nextVersion();
		static void copyStyles(Array<Style *> &styles, Array<Style *> &copies);
		static void computeContourBounds(float *points, int offset, Array<int> &contours, int controlLength, Array<int> *list, Array<float> &bounds);
		static void contourBounds(float *points, int offset, Array<int> &contours, int controlLength, int c, Array<float> &bounds);
		static void contourUnion(Array<float> &bounds, Array<int> *list, int count, float *output);

		Color _color;
		Array<Style *> _styles;
		Array<int> _contours;
		int _controlLength;
		Array<int> _splitContours;
		int _version;
		Array<float> _styleBlock;
		ShapeAttachment *_sourceShape;
		bool _styleContours, _strokes, _styleBlends;
		int _rigidStyles;
		Array<int> _rigidContours;

		Array<int> _cubicContours, _cubicBones;
		Array<float> _splits, _cubicVertices;
		int _cubicWeightedVertexCount;

		int _derivedVersion;
		float _controlBounds[4];
		Array<float> _contourBounds;
		Array<int> _weightedOffsets, _distinctBones;
	};
}

#endif /* Spine_ShapeAttachment_h */
