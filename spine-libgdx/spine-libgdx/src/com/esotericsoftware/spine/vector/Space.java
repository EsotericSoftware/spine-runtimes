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

package com.esotericsoftware.spine.vector;

import static com.esotericsoftware.spine.vector.ShapeCompiler.*;

class Space {
	float a, b, c, d, worldX, worldY;
	private float ppu = -1;
	float padScale = 1; // Pads over the tolerance: the view's max over min scale.
	float det, aaPadX, aaPadY;
	float pixelSize;
	boolean degenerate;

	/** @param pixelsPerUnit The view's maximum scale, for tolerances.
	 * @param padScale The view's maximum over minimum scale: pads cover the antialiasing on its most compressed axis. */
	Space set (float a, float b, float c, float d, float worldX, float worldY, float pixelsPerUnit, float padScale) {
		this.worldX = worldX;
		this.worldY = worldY;
		if (a != this.a || b != this.b || c != this.c || d != this.d) {
			this.a = a;
			this.b = b;
			this.c = c;
			this.d = d;
		} else if (pixelsPerUnit == ppu && padScale == this.padScale) //
			return this;
		ppu = pixelsPerUnit;
		this.padScale = padScale;

		float det = a * d - b * c;
		if (det < 0) det = -det;
		this.det = det;

		float scaleX = (float)Math.sqrt(a * a + c * c), scaleY = (float)Math.sqrt(b * b + d * d);
		// Inverted so NaN is degenerate. A subnormal det means the scales underflowed.
		// Ports: NaN test, needs a bit test with fast math.
		degenerate = !(det >= Float.MIN_NORMAL && det > E6 * scaleX * scaleY);

		float pad = Binner.AA_PAD * padScale / (pixelsPerUnit * (degenerate ? E6 : det)); // Exact for tiny scales too.
		aaPadX = pad * scaleY;
		aaPadY = pad * scaleX;
		// Ports: NaN test, needs a bit test with fast math.
		if (!degenerate && !(aaPadX < Float.POSITIVE_INFINITY && aaPadY < Float.POSITIVE_INFINITY)) {
			degenerate = true; // Overflowed: infinite pads would match any cache tolerance.
			pad = Binner.AA_PAD * padScale / (pixelsPerUnit * E6);
			aaPadX = pad * scaleY;
			aaPadY = pad * scaleX;
		}

		float size = pixelsPerUnit * maxScale(a, b, c, d);
		pixelSize = size > 0 ? 1 / size : 0;
		return this;
	}

	static float maxScale (float a, float b, float c, float d) {
		float p = a + d, q = b - c, r = a - d, s = b + c;
		return ((float)Math.sqrt(p * p + q * q) + (float)Math.sqrt(r * r + s * s)) * 0.5f;
	}

	static float minScale (float a, float b, float c, float d) {
		float p = a + d, q = b - c, r = a - d, s = b + c;
		return Math.abs((float)Math.sqrt(p * p + q * q) - (float)Math.sqrt(r * r + s * s)) * 0.5f;
	}
}
