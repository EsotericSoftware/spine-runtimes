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

#include <spine/MathUtil.h>
#include <math.h>
#include <stdlib.h>
#include <cmath>

// Required for division by 0 in _isNaN on MSVC
#ifdef _MSC_VER
#pragma warning(disable : 4723)
#endif

using namespace spine;

const float MathUtil::Epsilon = 0.00001f;
const float MathUtil::EpsilonSq = MathUtil::Epsilon * MathUtil::Epsilon;
const float MathUtil::Pi = 3.1415926535897932385f;
const float MathUtil::Pi_2 = 3.1415926535897932385f * 2;
const float MathUtil::InvPi_2 = 1 / MathUtil::Pi_2;
const float MathUtil::Deg_Rad = (3.1415926535897932385f / 180.0f);
const float MathUtil::Rad_Deg = (180.0f / 3.1415926535897932385f);

float MathUtil::abs(float v) {
	return ((v) < 0 ? -(v) : (v));
}

float MathUtil::sign(float v) {
	return ((v) < 0 ? -1.0f : (v) > 0 ? 1.0f : 0.0f);
}

float MathUtil::clamp(float x, float min, float max) {
	return ((x) < (min) ? (min) : ((x) > (max) ? (max) : (x)));
}

float MathUtil::fmod(float a, float b) {
	return (float) ::fmod(a, b);
}

// With SPINE_STRICT_MATH the trigonometric functions and pow compute in double precision and round to float, like the reference
// runtime, for bit-identical snapshot tests. By default they use the faster float functions, which can differ in the last bit.
#ifdef SPINE_STRICT_MATH
#define SPINE_MATH1(f, ff, x) ((float) ::f((double) (x)))
#define SPINE_MATH2(f, ff, x, y) ((float) ::f((double) (x), (double) (y)))
#else
#define SPINE_MATH1(f, ff, x) (::ff(x))
#define SPINE_MATH2(f, ff, x, y) (::ff(x, y))
#endif

float MathUtil::atan2(float y, float x) {
	return SPINE_MATH2(atan2, atan2f, y, x);
}

float MathUtil::atan2Deg(float y, float x) {
	return MathUtil::atan2(y, x) * MathUtil::Rad_Deg;
}

float MathUtil::cos(float radians) {
	return SPINE_MATH1(cos, cosf, radians);
}

float MathUtil::sin(float radians) {
	return SPINE_MATH1(sin, sinf, radians);
}

float MathUtil::sqrt(float v) {
	return ::sqrtf(v);// Correctly rounded, so the same as the double result rounded to float.
}

float MathUtil::acos(float v) {
	return SPINE_MATH1(acos, acosf, v);
}

float MathUtil::sinDeg(float degrees) {
	return SPINE_MATH1(sin, sinf, degrees * MathUtil::Deg_Rad);
}

float MathUtil::cosDeg(float degrees) {
	return SPINE_MATH1(cos, cosf, degrees * MathUtil::Deg_Rad);
}

bool MathUtil::isNan(float v) {
	return std::isnan(v);
}

float MathUtil::quietNan() {
	return std::nan("");
}

float MathUtil::random() {
	return ::rand() / (float) RAND_MAX;
}

float MathUtil::softClamp(float value, float min, float max, float softness) {
	if (min > max) {
		float temp = min;
		min = max;
		max = temp;
	}
	softness = MathUtil::min(softness, (max - min) * 0.5f);
	if (softness <= 0) return value < min ? min : value > max ? max : value;
	float d = value - max + softness;
	if (d > 0) return d >= softness * 2 ? max : value - d * d / (softness * 4);
	d = min + softness - value;
	if (d > 0) return d >= softness * 2 ? min : value + d * d / (softness * 4);
	return value;
}

float MathUtil::randomTriangular(float min, float max) {
	return randomTriangular(min, max, (min + max) * 0.5f);
}

float MathUtil::randomTriangular(float min, float max, float mode) {
	float u = random();
	float d = max - min;
	if (u <= (mode - min) / d) return min + sqrt(u * d * (mode - min));
	return max - sqrt((1 - u) * d * (max - mode));
}

float MathUtil::pow(float a, float b) {
	return SPINE_MATH2(pow, powf, a, b);
}

float MathUtil::ceil(float v) {
	return ::ceil(v);
}
