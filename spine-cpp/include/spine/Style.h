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

#ifndef Spine_Style_h
#define Spine_Style_h

#include <spine/Array.h>
#include <spine/BlendMode.h>
#include <spine/Color.h>
#include <spine/RTTI.h>
#include <spine/SpineObject.h>
#include <spine/SpineString.h>

namespace spine {
	class Paint;
	class Trim;
	class Feather;
	class ShapeAttachment;

	/// Base fill or stroke style, drawn in attachment order. Setters update setup data and, for keyable values, the style block.
	class SP_API Style : public SpineObject {
		friend class SkeletonJson;
		friend class SkeletonBinary;
		friend class ShapeAttachment;

		RTTI_DECL_NOPARENT

	public:
		/// Block indices of the keyable properties common to all styles, relative to getBlockIndex().
		static const int VISIBLE = 0, R = 1, G = 2, B = 3, A = 4;
		/// Block indices relative to getBlockTrim().
		static const int TRIM_START = 0, TRIM_END = 1, TRIM_OFFSET = 2;
		/// Block indices relative to getBlockGradient().
		static const int GRADIENT_OFFSET = 0, GRADIENT_STOPS = 1;
		/// Block indices relative to getBlockTexture().
		static const int TEXTURE_OFFSET_X = 0, TEXTURE_OFFSET_Y = 1, TEXTURE_SEQUENCE = 2;

		Style();
		Style(const Style &other);
		virtual ~Style();

		/// The style name, unique within the attachment.
		const String &getName();
		void setName(const String &name);

		bool getVisible();
		void setVisible(bool visible);

		/// The style's setup color, multiplied by the paints. Mutations don't reach the style block, use setColor().
		Color &getColor();
		void setColor(float r, float g, float b, float a);

		/// The blend mode used instead of the slot's BlendPose::getBlendMode(), a simple mode. Not keyable. Only valid if hasBlend() is
		/// true.
		BlendMode getBlend();

		/// False if the slot's blend mode is used.
		bool hasBlend();
		/// Returns false and changes nothing unless the blend mode is simple: special blend modes and BlendMode_Hidden are for
		/// slots and groups (the reference runtime throws).
		bool setBlend(BlendMode blend);
		void clearBlend();

		/// The linear, radial, focal radial, or conic paint multiplied with the color and texture, or NULL. Owned by the style.
		Paint *getGradient();

		/// Changes the style block layout: call ShapeAttachment::updateStyleBlock() after. Takes ownership of the paint, except for
		/// a texture paint, which is rejected: returns false, changes nothing and the caller keeps ownership (the reference runtime
		/// throws).
		bool setGradient(Paint *gradient);

		/// The texture paint multiplied with the color and gradient, or NULL. Owned by the style.
		Paint *getTexture();

		/// Changes the style block layout: call ShapeAttachment::updateStyleBlock() after. Takes ownership of the paint, except for
		/// a paint that isn't a texture paint, which is rejected: returns false, changes nothing and the caller keeps ownership (the
		/// reference runtime throws).
		bool setTexture(Paint *texture);

		/// The trim window, or NULL for the whole contours. Owned by the style.
		Trim *getTrim();

		/// Changes the style block layout: call ShapeAttachment::updateStyleBlock() after.
		void setTrim(Trim *trim);

		/// The feather blur, or NULL for crisp edges. Owned by the style.
		Feather *getFeather();

		/// Changes the style block layout: call ShapeAttachment::updateStyleBlock() after.
		void setFeather(Feather *feather);

		/// True if stroke widths, dash lengths, and the feather are in shape space, where bone scale affects them. Otherwise they
		/// are in world space, uniform despite bone scale or shear.
		bool getLocal();
		void setLocal(bool local);

		/// Indices into ShapeAttachment::getContours() of the contours the style paints, ascending and unique. Only valid if
		/// hasContours() is true, else the style paints all contours.
		Array<int> &getContours();
		bool hasContours();
		void setContours(Array<int> &contours);
		void clearContours();

		/// True if the style bins in vertical slabs.
		bool getRotated();
		void setRotated(bool rotated);

		/// The index of the bone the style's contours are rigidly bound to, or -1.
		int getBone();
		void setBone(int bone);

		/// The style's index in the attachment style block, assigned by ShapeAttachment::updateStyleBlock().
		int getBlockIndex();

		/// The trim properties' index in the style block, or -1.
		int getBlockTrim();

		/// The feather strength's index in the style block, or -1 when the style has no feather.
		int getBlockFeather();

		/// The gradient properties' index in the style block, or -1 when there is no gradient.
		int getBlockGradient();

		/// The texture properties' index in the style block, or -1 when there is no texture.
		int getBlockTexture();

		void setTrimStart(float start);
		void setTrimEnd(float end);
		void setTrimOffset(float offset);

		void setFeatherStrength(float strength);

		void setGradientOffset(float offset);
		void setTextureOffsetX(float offsetX);
		void setTextureOffsetY(float offsetY);

		void setSequenceIndex(int index);

		/// Sets a gradient stop. The stop count is not keyable.
		void setStop(int index, float position, float r, float g, float b, float a);

		/// Returns a copy of this style.
		virtual Style *copy() = 0;

	protected:
		virtual int layout(int blockIndex);
		int layoutTail(int blockIndex);
		virtual void write(Array<float> &block);

		String _name;
		bool _visible;
		Color _color;
		BlendMode _blend;
		bool _hasBlend;
		Paint *_gradient, *_texture;
		Trim *_trim;
		Feather *_feather;
		bool _local;
		Array<int> _contours;
		bool _hasContours;
		bool _rotated;
		int _bone;

		ShapeAttachment *_attachment;
		int _blockIndex;
		int _blockTrim, _blockFeather, _blockGradient, _blockTexture;
		float _bounds[4];
	};
}

#endif /* Spine_Style_h */
