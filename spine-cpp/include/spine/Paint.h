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

#ifndef Spine_Paint_h
#define Spine_Paint_h

#include <spine/Array.h>
#include <spine/SpineObject.h>
#include <spine/SpineString.h>

namespace spine {
	class Sequence;

	/// The kind of paint. Anchor points:
	/// - linear: start, end.
	/// - radial: center, radius point.
	/// - focalRadial: center, radius point, focal point.
	/// - conic: center, start angle point.
	/// - texture: origin, x axis point, y axis point.
	enum PaintType {
		PaintType_Linear = 0,
		PaintType_Radial,
		PaintType_FocalRadial,
		PaintType_Conic,
		PaintType_Texture
	};

	/// How a paint continues outside its 0 to 1 range: a gradient past its end points, a texture past its edges.
	enum Tile {
		Tile_Clamp = 0,
		Tile_Repeat,
		Tile_Reflect,
		Tile_None
	};

	/// A gradient or texture paint for a Style with anchors.
	class SP_API Paint : public SpineObject {
		friend class SkeletonJson;
		friend class SkeletonBinary;
		friend class Style;

	public:
		Paint();
		Paint(const Paint &other);
		virtual ~Paint();

		PaintType getType();
		void setType(PaintType type);

		/// Tiling for a gradient paint.
		Tile getTile();
		void setTile(Tile tile);

		/// Tiling on X for a texture paint.
		Tile getTileX();
		void setTileX(Tile tileX);

		/// Tiling on Y for a texture paint.
		Tile getTileY();
		void setTileY(Tile tileY);

		/// Setup shift for a gradient paint before tiling, where 1 is the ramp's length. Positive is toward the linear end point,
		/// outward for radial and focal radial, and counterclockwise (y up) for conic.
		float getOffset();
		void setOffset(float offset);

		/// Setup shift on X for a texture paint before tiling, where 1 is the image's width. Positive is toward the U axis point.
		float getOffsetX();
		void setOffsetX(float offsetX);

		/// Setup shift on Y for a texture paint before tiling, where 1 is the image's height. Positive is toward the V axis point.
		float getOffsetY();
		void setOffsetY(float offsetY);

		/// Setup stops of a gradient, up to 16 position,r,g,b,a groups. Positions are 0 to 1 and don't decrease.
		Array<float> &getStops();
		/// Returns false and changes nothing if the length isn't a multiple of 5 or there are more than 16 stops (the reference
		/// runtime throws).
		bool setStops(Array<float> &stops);

		static const int MAX_GRADIENT_STOPS = 16;

		/// The offset in the ShapeAttachment world vertices of the paint's first anchor point.
		int getAnchor();
		void setAnchor(int anchor);

		/// The name used to find the getSequence() regions for PaintType_Texture.
		const String &getPath();
		void setPath(const String &path);

		/// The sequence that provides texture regions for a texture paint, or NULL. The paint owns the sequence.
		Sequence *getSequence();
		void setSequence(Sequence *sequence);

	private:
		PaintType _type;
		Tile _tile, _tileX, _tileY;
		float _offset, _offsetX, _offsetY;
		Array<float> _stops;
		int _anchor;
		String _path;
		Sequence *_sequence;
	};
}

#endif /* Spine_Paint_h */
