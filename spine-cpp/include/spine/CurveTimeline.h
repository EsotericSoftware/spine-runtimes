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

#ifndef Spine_CurveTimeline_h
#define Spine_CurveTimeline_h

#include <spine/Timeline.h>
#include <spine/Array.h>

namespace spine {
	/// The base class for timelines that interpolate between frame values using stepped, linear, or a Bezier curve.
	class SP_API CurveTimeline : public Timeline {
		RTTI_DECL

	public:
		static const int LINEAR = 0;
		static const int STEPPED = 1;
		static const int BEZIER = 2;
		/// The number of values stored for each 10 segment Bezier curve.
		static const int BEZIER_SIZE = 18;

		/// @param bezierCount The maximum number of Bezier curves. See shrink(int).
		explicit CurveTimeline(size_t frameCount, size_t frameEntries, size_t bezierCount);

		virtual ~CurveTimeline();

		/// Sets the specified frame to linear interpolation.
		/// @param frame Between 0 and frameCount - 1, inclusive.
		void setLinear(size_t frame);

		/// Sets the specified frame to stepped interpolation.
		/// @param frame Between 0 and frameCount - 1, inclusive.
		void setStepped(size_t frame);

		/// Returns the interpolation type for the specified frame.
		/// @param frame Between 0 and frameCount - 1, inclusive.
		/// @return LINEAR, STEPPED, or BEZIER + the index of the Bezier segments.
		int getCurveType(size_t frame);

		/// Shrinks the storage for Bezier curves, for use when bezierCount (specified in the constructor) was larger than the
		/// actual number of Bezier curves.
		void shrink(size_t bezierCount);

		/// Stores the segments for the specified Bezier curve. For timelines that modify multiple values, there may be more than one
		/// curve per frame.
		/// @param bezier The ordinal of this Bezier curve for this timeline, between 0 and bezierCount - 1 (specified in the
		///           constructor), inclusive.
		/// @param frame Between 0 and frameCount - 1, inclusive.
		/// @param value The index of the value for the frame this curve is used for.
		/// @param time1 The time for the first key.
		/// @param value1 The value for the first key.
		/// @param cx1 The time for the first Bezier handle.
		/// @param cy1 The value for the first Bezier handle.
		/// @param cx2 The time of the second Bezier handle.
		/// @param cy2 The value for the second Bezier handle.
		/// @param time2 The time for the second key.
		/// @param value2 The value for the second key.
		virtual void setBezier(size_t bezier, size_t frame, float value, float time1, float value1, float cx1, float cy1, float cx2, float cy2,
							   float time2, float value2);

		/// Returns the Bezier interpolated value for the specified time.
		/// @param frameIndex The index into getFrames() for the values of the frame before time.
		/// @param valueOffset The offset from frameIndex to the value this curve is used for.
		/// @param i The index of the Bezier segments. See getCurveType(int).
		float getBezierValue(float time, size_t frameIndex, size_t valueOffset, size_t i);

		Array<float> &getCurves();

	protected:
		Array<float> _curves;// type, x, y, ...
	};

	/// The base class for timelines that use stepped, linear, or a Bezier curve to interpolate a percentage from 0 to 1 between
	/// frames.
	class SP_API PercentTimeline : public CurveTimeline {
		RTTI_DECL

	public:
		/// @param bezierCount The maximum number of Bezier curves. See shrink(int).
		explicit PercentTimeline(size_t frameCount, size_t bezierCount);

		virtual ~PercentTimeline();

		/// @param value1 Ignored, 0 is used.
		/// @param value2 Ignored, 1 is used.
		virtual void setBezier(size_t bezier, size_t frame, float value, float time1, float value1, float cx1, float cy1, float cx2, float cy2,
							   float time2, float value2) override;

		/// Returns the interpolated percentage for the specified time.
		/// @param frame The frame before time.
		float getCurvePercent(float time, int frame);
	};

	/// The base class for a CurveTimeline that sets one property with a curve.
	class SP_API CurveTimeline1 : public CurveTimeline {
		RTTI_DECL

	public:
		static const int ENTRIES = 2;
		static const int VALUE = 1;

		/// @param bezierCount The maximum number of Bezier curves. See shrink(int).
		explicit CurveTimeline1(size_t frameCount, size_t bezierCount);

		virtual ~CurveTimeline1();

		/// Sets the time and value for the specified frame.
		/// @param frame Between 0 and frameCount, inclusive.
		/// @param time The frame time in seconds.
		void setFrame(size_t frame, float time, float value);

		/// The getFrames() index for the specified time, or -1 before the first frame.
		/// @param lastFrame The frame index used when this timeline was last applied, or 0.
		int frame(float time, int lastFrame);

		/// Returns the interpolated value for the specified time.
		float getCurveValue(float time);

		/// Returns the interpolated value for the specified time.
		/// @param frame The frame before time.
		float getCurveValue(float time, int frame);

		/// Returns the interpolated value for properties relative to the setup value. The timeline value is added to the setup value,
		/// rather than replacing it.
		/// @param frame The frame before time or -1 before the first frame. See frame(float, int).
		/// @param current The current value for the property.
		/// @param setup The setup value for the property.
		float getRelativeValue(float time, int frame, float alpha, MixFrom from, bool add, float current, float setup);

		/// Returns the interpolated value for properties set as absolute values. The timeline value replaces the setup value, rather
		/// than being relative to it.
		/// @param frame The frame before time or -1 before the first frame. See frame(float, int).
		/// @param current The current value for the property.
		/// @param setup The setup value for the property.
		float getAbsoluteValue(float time, int frame, float alpha, MixFrom from, bool add, float current, float setup);

		/// Returns the interpolated value for properties set as absolute values, using the specified timeline value rather than
		/// calling getCurveValue(float).
		/// @param frame The frame before time or -1 before the first frame. See frame(float, int).
		/// @param current The current value for the property.
		/// @param setup The setup value for the property.
		/// @param value The timeline value to apply.
		float getAbsoluteValue(float time, int frame, float alpha, MixFrom from, bool add, float current, float setup, float value);

		/// Returns the interpolated value for scale properties. The timeline and setup values are multiplied and sign adjusted.
		/// @param frame The frame before time or -1 before the first frame. See frame(float, int).
		/// @param current The current value for the property.
		/// @param setup The setup value for the property.
		float getScaleValue(float time, int frame, float alpha, MixFrom from, bool add, bool mixOut, float current, float setup);

	private:
		static float beforeFirstKey(MixFrom from, float alpha, float current, float setup);
	};
}

#endif /* Spine_CurveTimeline_h */
