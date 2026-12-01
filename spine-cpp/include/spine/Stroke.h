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

#ifndef Spine_Stroke_h
#define Spine_Stroke_h

#include <spine/Style.h>

namespace spine {
	/// How stroke segments connect at corners.
	enum Join {
		Join_Bevel = 0,
		Join_None,
		Join_Scallop,
		Join_Miter,
		Join_MiterClip,
		Join_Arc,
		Join_Round
	};

	/// How open stroke ends are capped.
	enum Cap {
		Cap_Butt = 0,
		Cap_Square,
		Cap_Triangle,
		Cap_Round,
		Cap_Arc
	};

	/// Stroke placement relative to the path. Open paths align by orientation, the filled side is left of travel.
	enum Align {
		Align_Center = 0,
		Align_Inside,
		Align_Outside
	};

	/// A dash pattern: alternating on/off lengths walked along each contour, odd counts flipping parity per cycle.
	class SP_API Dash : public SpineObject {
		friend class SkeletonJson;
		friend class SkeletonBinary;
		friend class Stroke;

	public:
		Dash();
		Dash(const Dash &other);

		/// Alternating on/off lengths. Zero lengths render as dots (the cap shape).
		Array<float> &getPattern();
		void setPattern(Array<float> &pattern);

		/// Distance into the pattern where dashing starts.
		float getPhase();
		void setPhase(float phase);

		/// When true the pattern is scaled per contour so whole periods meet at the seam.
		bool getFit();
		void setFit(bool fit);

	private:
		Array<float> _pattern;
		float _phase;
		bool _fit;
	};

	/// Keeps a normalized arc-length window [start, end], shifted by offset, before any Dash.
	class SP_API Trim : public SpineObject {
		friend class SkeletonJson;
		friend class SkeletonBinary;
		friend class Stroke;

	public:
		Trim();
		Trim(const Trim &other);

		float getStart();
		void setStart(float start);

		float getEnd();
		void setEnd(float end);

		float getOffset();
		void setOffset(float offset);

		/// When true all contours are measured as one length, the window can span contours.
		bool getSequential();
		void setSequential(bool sequential);

	private:
		float _start, _end, _offset;
		bool _sequential;
	};

	/// Narrows the stroke toward both ends of each open contour it draws, including trim pieces.
	class SP_API Taper : public SpineObject {
		friend class SkeletonJson;
		friend class SkeletonBinary;
		friend class Stroke;

	public:
		Taper();
		Taper(const Taper &other);

		float getStartLength();
		void setStartLength(float startLength);

		float getEndLength();
		void setEndLength(float endLength);

		/// The width at the start, as a fraction of the stroke width from 0 to 1.
		float getStartWidth();
		void setStartWidth(float startWidth);

		/// The width at the end, as a fraction of the stroke width from 0 to 1.
		float getEndWidth();
		void setEndWidth(float endWidth);

		/// How the start narrows, from -1 to 1: -1 is pointy, 0 linear, and 1 round.
		float getStartEase();
		void setStartEase(float startEase);

		/// How the end narrows, from -1 to 1: -1 is pointy, 0 linear, and 1 round.
		float getEndEase();
		void setEndEase(float endEase);

		/// When true, the lengths are fractions of each contour's length from 0 to 1, else stroke units.
		bool getRelative();
		void setRelative(bool relative);

	private:
		float _startLength, _endLength, _startWidth, _endWidth, _startEase, _endEase;
		bool _relative;
	};

	/// A ShapeAttachment style that strokes the shape's contours. Open contours get caps, closed contours stroke the loop.
	class SP_API Stroke : public Style {
		friend class SkeletonJson;
		friend class SkeletonBinary;
		friend class ShapeAttachment;

		RTTI_DECL

	public:
		/// Block offsets of the stroke's keyable properties, relative to getOffset(), after the common properties.
		static const int WIDTH = 5, MITER_LIMIT = 6;
		/// Block offsets relative to getDashOffset(): the phase, then the pattern lengths.
		static const int DASH_PHASE = 0, DASH_PATTERN = 1;
		/// Block offsets relative to getTrimOffset().
		static const int TRIM_START = 0, TRIM_END = 1, TRIM_OFFSET = 2;
		/// Block offsets relative to getTaperOffset(): the lengths, then the widths, then the eases.
		static const int TAPER_START_LENGTH = 0, TAPER_END_LENGTH = 1, TAPER_START_WIDTH = 2, TAPER_END_WIDTH = 3, TAPER_START_EASE = 4,
						 TAPER_END_EASE = 5;

		Stroke();
		Stroke(const Stroke &other);
		virtual ~Stroke();

		/// The stroke width. For a getLocal() stroke in the shape's coordinates, else in world coordinates.
		float getWidth();
		void setWidth(float width);

		Join getJoin();
		void setJoin(Join join);

		Cap getCap();
		void setCap(Cap cap);

		Align getAlign();
		void setAlign(Align align);

		/// Maximum miter or miter-clip length in stroke widths.
		float getMiterLimit();
		void setMiterLimit(float miterLimit);

		/// True if stroking occurs in shape space, where bone scale affects width.
		bool getLocal();
		void setLocal(bool local);

		/// The dash pattern, or NULL for a solid stroke. Owned by the stroke.
		Dash *getDash();
		/// Changes the style block layout: call ShapeAttachment::updateStyleBlock() after.
		void setDash(Dash *dash);

		/// The trim window, or NULL for the whole path. Owned by the stroke.
		Trim *getTrim();
		/// Changes the style block layout: call ShapeAttachment::updateStyleBlock() after.
		void setTrim(Trim *trim);

		/// The taper, or NULL for a uniform width. Owned by the stroke.
		Taper *getTaper();
		/// Changes the style block layout: call ShapeAttachment::updateStyleBlock() after.
		void setTaper(Taper *taper);

		/// The dash properties offset in the style block, or -1.
		int getDashOffset();

		/// The trim properties offset in the style block, or -1.
		int getTrimOffset();

		/// The taper properties offset in the style block, or -1.
		int getTaperOffset();

		void setDashPhase(float phase);

		/// Sets a dash length. The pattern count is not keyable.
		void setDashLength(int index, float length);

		void setTrimStart(float start);
		void setTrimEnd(float end);
		void setTrimOffset(float offset);

		void setTaperStart(float length, float width, float ease);
		void setTaperEnd(float length, float width, float ease);

		virtual Style *copy() override;

		static float reach(float width, Join join, float miterLimit);

	protected:
		virtual int layout(int offset) override;
		virtual void write(Array<float> &block) override;

	private:
		float _width;
		Join _join;
		Cap _cap;
		Align _align;
		float _miterLimit;
		bool _local;
		Dash *_dash;
		Trim *_trim;
		Taper *_taper;
		int _dashOffset, _trimOffset, _taperOffset;
	};
}

#endif /* Spine_Stroke_h */
