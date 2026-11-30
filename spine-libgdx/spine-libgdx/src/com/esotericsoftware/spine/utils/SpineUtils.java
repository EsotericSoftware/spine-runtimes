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

package com.esotericsoftware.spine.utils;

import java.util.Arrays;

import com.badlogic.gdx.math.Matrix4;

public class SpineUtils {
	static public final float epsilon = 0.00001f, epsilonSq = epsilon * epsilon;
	static public final float PI = 3.1415927f, PI2 = PI * 2, invPI2 = 1 / PI2;
	static public final float radiansToDegrees = 180f / PI, radDeg = radiansToDegrees;
	static public final float degreesToRadians = PI / 180, degRad = degreesToRadians;

	static public final int[] emptyi = {};
	static public final float[] emptyf = {};
	static public final short[] emptys = {};
	static public final boolean[] emptyb = {};

	static public float cosDeg (float degrees) {
		return (float)Math.cos(degrees * degRad);
	}

	static public float sinDeg (float degrees) {
		return (float)Math.sin(degrees * degRad);
	}

	static public float cos (float radians) {
		return (float)Math.cos(radians);
	}

	static public float sin (float radians) {
		return (float)Math.sin(radians);
	}

	static public float atan2Deg (float y, float x) {
		return (float)Math.atan2(y, x) * radDeg;
	}

	static public float atan2 (float y, float x) {
		return (float)Math.atan2(y, x);
	}

	static public int rgba (float r, float g, float b, float a) {
		return (int)r << 24 | (int)g << 16 | (int)b << 8 | (int)a;
	}

	/** Clamps the value between the limits, in either order. Within the softness of a limit the value slows quadratically and
	 * reaches the limit when it is the softness past it.
	 * @param softness Reduced to half the range. 0 is a hard clamp. */
	static public float softClamp (float value, float min, float max, float softness) {
		if (min > max) {
			float temp = min;
			min = max;
			max = temp;
		}
		softness = Math.min(softness, (max - min) * 0.5f);
		if (softness <= 0) return value < min ? min : value > max ? max : value;
		float d = value - max + softness;
		if (d > 0) return d >= softness * 2 ? max : value - d * d / (softness * 4);
		d = min + softness - value;
		if (d > 0) return d >= softness * 2 ? min : value + d * d / (softness * 4);
		return value;
	}

	/** Returns a linear 0-1 value as sRGB. */
	static public float linearToSrgb (float value) {
		return value <= 0.0031308f ? value * 12.92f : 1.055f * (float)Math.pow(value, 1 / 2.4) - 0.055f;
	}

	/** Returns 0-1 as 0-255, truncated and clamped. */
	static public int pack255 (float value) {
		return Math.min(255, Math.max(0, (int)(value * 255)));
	}

	static public float[] size (float[] array, int needed) {
		return array.length < needed ? new float[needed] : array;
	}

	static public int[] size (int[] array, int needed) {
		return array.length < needed ? new int[needed] : array;
	}

	static public short[] size (short[] array, int needed) {
		return array.length < needed ? new short[needed] : array;
	}

	static public boolean[] size (boolean[] array, int needed) {
		return array.length < needed ? new boolean[needed] : array;
	}

	static public int[] grow (int[] array, int size, int additional) {
		int needed = size + additional;
		if (array.length >= needed) return array;
		return Arrays.copyOf(array, Math.max(needed, Math.max(8, array.length + (array.length >> 1))));
	}

	static public float[] grow (float[] array, int size, int additional) {
		int needed = size + additional;
		if (array.length >= needed) return array;
		return Arrays.copyOf(array, Math.max(needed, Math.max(8, array.length + (array.length >> 1))));
	}

	static public short[] grow (short[] array, int size, int additional) {
		int needed = size + additional;
		if (array.length >= needed) return array;
		return Arrays.copyOf(array, Math.max(needed, Math.max(8, array.length + (array.length >> 1))));
	}

	static public boolean[] grow (boolean[] array, int size, int additional) {
		int needed = size + additional;
		if (array.length >= needed) return array;
		return Arrays.copyOf(array, Math.max(needed, Math.max(8, array.length + (array.length >> 1))));
	}

	static public <T> T[] grow (T[] array, int size, int additional) {
		int needed = size + additional;
		if (array.length >= needed) return array;
		return Arrays.copyOf(array, Math.max(needed, Math.max(8, array.length + (array.length >> 1))));
	}

	static public void aabb (float[] points, int count, float[] output) {
		aabb(points, 0, count, output);
	}

	static public void aabb (float[] points, int offset, int count, float[] output) {
		float minX = Float.MAX_VALUE, minY = Float.MAX_VALUE, maxX = -Float.MAX_VALUE, maxY = -Float.MAX_VALUE;
		for (int i = offset, n = offset + count; i < n; i += 2) {
			float x = points[i], y = points[i + 1];
			if (x < minX) minX = x;
			if (x > maxX) maxX = x;
			if (y < minY) minY = y;
			if (y > maxY) maxY = y;
		}
		output[0] = minX; // minX > maxX when count is 0.
		output[1] = minY;
		output[2] = maxX;
		output[3] = maxY;
	}

	/** Restricts a combined matrix to the Spine XY plane (world [x,y,1] to clip [x,y,w]) and writes the true inverse plane
	 * homography: rows x,y then the denominator row, where w' > 0 is the visible side of the plane.
	 * @param inv Length 9, unchanged when degenerate.
	 * @return False when degenerate. */
	static public boolean planeInverse (float[] m, float[] inv) {
		float xx = m[Matrix4.M00], xy = m[Matrix4.M01], xw = m[Matrix4.M03];
		float yx = m[Matrix4.M10], yy = m[Matrix4.M11], yw = m[Matrix4.M13];
		float wx = m[Matrix4.M30], wy = m[Matrix4.M31], ww = m[Matrix4.M33];
		float c00 = yy * ww - yw * wy, c10 = yw * wx - yx * ww, c20 = yx * wy - yy * wx;
		float det = xx * c00 + xy * c10 + xw * c20;
		float id = 1 / det;
		if (id - id != 0 || det - det != 0) return false; // Ports: Inf/NaN test, needs a bit test with fast math.
		inv[0] = c00 * id;
		inv[1] = (xw * wy - xy * ww) * id;
		inv[2] = (xy * yw - xw * yy) * id;
		inv[3] = c10 * id;
		inv[4] = (xx * ww - xw * wx) * id;
		inv[5] = (xw * yx - xx * yw) * id;
		inv[6] = c20 * id;
		inv[7] = (xy * wx - xx * wy) * id;
		inv[8] = (xx * yy - xy * yx) * id;
		return true;
	}

	/** True when a combined matrix mirrors the Spine XY plane: world clockwise is counterclockwise on screen, on the visible side
	 * of the plane. */
	static public boolean planeFlips (float[] m) {
		float xx = m[Matrix4.M00], xy = m[Matrix4.M01], xw = m[Matrix4.M03];
		float yx = m[Matrix4.M10], yy = m[Matrix4.M11], yw = m[Matrix4.M13];
		float wx = m[Matrix4.M30], wy = m[Matrix4.M31], ww = m[Matrix4.M33];
		return xx * (yy * ww - yw * wy) + xy * (yw * wx - yx * ww) + xw * (yx * wy - yy * wx) < 0;
	}

	/** Unprojection denominator of an NDC position: positive on the visible side of the plane, zero at the horizon. */
	static public float planeW (float[] inv, float x, float y) {
		return inv[6] * x + inv[7] * y + inv[8];
	}

	/** Clips an NDC rect at the visible horizon, inset 2 window pixels.
	 * @param polygon At least 10 floats: a clockwise convex polygon of up to 5 NDC vertices.
	 * @return The polygon float count, less than 6 when nothing is visible. */
	static public int planeClipHorizon (float[] inv, float x0, float y0, float x1, float y1, float viewportWidth,
		float viewportHeight, float[] polygon) {
		float w6 = inv[6], w7 = inv[7], w8 = inv[8];
		float eps = 2 * (Math.abs(w6) * 2 / viewportWidth + Math.abs(w7) * 2 / viewportHeight);
		float f0 = w6 * x0 + w7 * y0 + w8 - eps, f1 = w6 * x0 + w7 * y1 + w8 - eps;
		float f2 = w6 * x1 + w7 * y1 + w8 - eps, f3 = w6 * x1 + w7 * y0 + w8 - eps;
		int n = 0;
		if (f0 >= 0) {
			polygon[0] = x0;
			polygon[1] = y0;
			n = 2;
		}
		if ((f0 >= 0) != (f1 >= 0)) {
			polygon[n] = x0;
			polygon[n + 1] = y0 + (y1 - y0) * (f0 / (f0 - f1));
			n += 2;
		}
		if (f1 >= 0) {
			polygon[n] = x0;
			polygon[n + 1] = y1;
			n += 2;
		}
		if ((f1 >= 0) != (f2 >= 0)) {
			polygon[n] = x0 + (x1 - x0) * (f1 / (f1 - f2));
			polygon[n + 1] = y1;
			n += 2;
		}
		if (f2 >= 0) {
			polygon[n] = x1;
			polygon[n + 1] = y1;
			n += 2;
		}
		if ((f2 >= 0) != (f3 >= 0)) {
			polygon[n] = x1;
			polygon[n + 1] = y1 + (y0 - y1) * (f2 / (f2 - f3));
			n += 2;
		}
		if (f3 >= 0) {
			polygon[n] = x1;
			polygon[n + 1] = y0;
			n += 2;
		}
		if ((f3 >= 0) != (f0 >= 0)) {
			polygon[n] = x1 + (x0 - x1) * (f3 / (f3 - f0));
			polygon[n + 1] = y0;
			n += 2;
		}
		return n;
	}

	/** Unprojects NDC positions onto the plane in place. */
	static public void planeUnproject (float[] inv, float[] polygon, int n) {
		float m0 = inv[0], m1 = inv[1], m2 = inv[2];
		float m3 = inv[3], m4 = inv[4], m5 = inv[5];
		float m6 = inv[6], m7 = inv[7], m8 = inv[8];
		for (int i = 0; i < n; i += 2) {
			float x = polygon[i], y = polygon[i + 1], w = 1.0f / (m6 * x + m7 * y + m8);
			polygon[i] = (m0 * x + m1 * y + m2) * w;
			polygon[i + 1] = (m3 * x + m4 * y + m5) * w;
		}
	}

	static public boolean isInstance (Class type, Object object) { // Ports: type.isInstance(object), this is GWT compatibility.
		for (Class c = object.getClass(); c != null; c = c.getSuperclass())
			if (c == type) return true;
		return false;
	}
}
