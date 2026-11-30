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

package spine;

/**
 * Various math utility functions.
 */
class MathUtils {
	static public var epsilon = 0.00001;
	static public var epsilon2 = MathUtils.epsilon * MathUtils.epsilon;
	static public var PI:Float = Math.PI;
	static public var PI2:Float = Math.PI * 2;
	static public var invPI2 = 1 / MathUtils.PI2;
	static public var radDeg:Float = 180 / Math.PI;
	static public var degRad:Float = Math.PI / 180;

	/**
	 * Returns the cosine in degrees.
	 * @param degrees The angle in degrees.
	 * @return The cosine.
	 */
	static public function cosDeg(degrees:Float):Float {
		return Math.cos(degrees * degRad);
	}

	/**
	 * Returns the sine in degrees.
	 * @param degrees The angle in degrees.
	 * @return The sine.
	 */
	static public function sinDeg(degrees:Float):Float {
		return Math.sin(degrees * degRad);
	}

	/**
	 * Returns the arc tangent in degrees.
	 * @param y The y-coordinate.
	 * @param x The x-coordinate.
	 * @return The arc tangent in degrees.
	 */
	static public function atan2Deg(y:Float, x:Float):Float {
		return Math.atan2(y, x) * MathUtils.radDeg;
	}

	/**
	 * Clamps a value between a minimum and maximum value.
	 * @param value The value to clamp.
	 * @param min The minimum value.
	 * @param max The maximum value.
	 * @return The clamped value.
	 */
	static public function clamp(value:Float, min:Float, max:Float):Float {
		if (value < min)
			return min;
		if (value > max)
			return max;
		return value;
	}

	/**
	 * Returns the signum function of the value.
	 * @param value The value.
	 * @return -1 if the value is negative, 1 if the value is positive, 0 if the value is zero.
	 */
	static public function signum(value:Float):Float {
		return value > 0 ? 1 : value < 0 ? -1 : 0;
	}

	/**
	 * Returns a random number between the specified minimum and maximum values using a triangular distribution.
	 * @param min The minimum value.
	 * @param max The maximum value.
	 * @return A random number using a triangular distribution.
	 */
	static public function randomTriangular(min:Float, max:Float):Float {
		return randomTriangularWith(min, max, (min + max) * 0.5);
	}

	/**
	 * Returns a random number between the specified minimum and maximum values using a triangular distribution.
	 * @param min The minimum value.
	 * @param max The maximum value.
	 * @param mode The mode of the triangular distribution.
	 * @return A random number using a triangular distribution.
	 */
	static public function randomTriangularWith(min:Float, max:Float, mode:Float):Float {
		var u:Float = Math.random();
		var d:Float = max - min;
		if (u <= (mode - min) / d)
			return min + Math.sqrt(u * d * (mode - min));
		return max - Math.sqrt((1 - u) * d * (max - mode));
	}
}
