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

#ifndef Spine_MathUtil_h
#define Spine_MathUtil_h

#include <spine/SpineObject.h>

#include <string.h>
// Needed for older MSVC versions
#undef min
#undef max

namespace spine {

	class SP_API MathUtil : public SpineObject {
	private:
		MathUtil();

	public:
		static const float Epsilon;
		static const float EpsilonSq;
		static const float Pi;
		static const float Pi_2;
		static const float InvPi_2;
		static const float Deg_Rad;
		static const float Rad_Deg;

		template<typename T>
		static inline T min(T a, T b) {
			return a < b ? a : b;
		}

		template<typename T>
		static inline T max(T a, T b) {
			return a > b ? a : b;
		}

		static float sign(float val);

		static float clamp(float x, float lower, float upper);

		static float abs(float v);

		/// Returns the sine in radians from a lookup table.
		static float sin(float radians);

		/// Returns the cosine in radians from a lookup table.
		static float cos(float radians);

		/// Returns the sine in radians from a lookup table.
		static float sinDeg(float degrees);

		/// Returns the cosine in radians from a lookup table.
		static float cosDeg(float degrees);

		/// Returns atan2 in radians, faster but less accurate than Math.Atan2. Average error of 0.00231 radians (0.1323
		/// degrees), largest error of 0.00488 radians (0.2796 degrees).
		static float atan2(float y, float x);

		static float atan2Deg(float x, float y);

		static float acos(float v);

		static float sqrt(float v);

		static float fmod(float a, float b);

		static bool isNan(float v);

		static float quietNan();

		static float random();

		/// Clamps the value between the limits, in either order. Within the softness of a limit the value slows quadratically and
		/// reaches the limit when it is the softness past it.
		/// @param softness Reduced to half the range. 0 is a hard clamp.
		static float softClamp(float value, float min, float max, float softness);

		static float randomTriangular(float min, float max);

		static float randomTriangular(float min, float max, float mode);

		static float pow(float a, float b);

		static float ceil(float v);
	};
}

#endif /* Spine_MathUtil_h */
