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

import static com.esotericsoftware.spine.utils.SpineUtils.*;
import static com.esotericsoftware.spine.vector.BinCacheEntry.*;

/** A style's binned slab lists and quads for one identity. Written only by the capturing compiler until a {@link BinCache}
 * publishes it, immutable after: every compiler's entries may reference it. */
class BinCapture {
	long key;
	boolean rotated;
	float[] tolerance = emptyf;
	int toleranceCount;
	boolean valid;

	float[] block = emptyf; // Path mode: the bin space segments.
	int blockSize;
	float[] quads = emptyf;
	int quadsSize, gaps;
	float aaScale;
	float featherX, featherY;
	float capacity = -1; // Inner feather reach capacity, else -1.

	// Shared state, written by the owner at merge.
	boolean published;
	int failedFloats; // Largest failing data page size in floats. Smaller pages fail too.
	int usedFrame = Integer.MIN_VALUE, sharedFrame = Integer.MIN_VALUE;

	void identity (long key, boolean rotated, float[] tolerance, int count) {
		this.key = key;
		this.rotated = rotated;
		valid = false;
		capacity = -1;
		if (this.tolerance.length < count) this.tolerance = new float[count];
		System.arraycopy(tolerance, 0, this.tolerance, 0, count);
		toleranceCount = count;
	}

	void reset () {
		key = 0;
		rotated = false;
		toleranceCount = 0;
		valid = false;
		blockSize = 0;
		quadsSize = 0;
		gaps = 0;
		capacity = -1;
		published = false;
		failedFloats = 0;
		usedFrame = sharedFrame = Integer.MIN_VALUE;
	}

	/** True when a shared failure applies to a compiler with the data page size. */
	boolean failed (int maxDataFloats) {
		return failedFloats >= maxDataFloats;
	}

	boolean covers (float reach) {
		return reach <= capacity && reach * (FEATHER_HEADROOM * FEATHER_HEADROOM) >= capacity;
	}

	/** @param firstScaled The first tolerance value compared with {@link BinCacheEntry#SCALE_TOLERANCE}. Earlier values only
	 *           tolerate float jitter. */
	boolean matches (long key, boolean rotated, float[] tolerance, int count, int firstScaled) {
		if (this.key != key || this.rotated != rotated || toleranceCount != count) return false;
		for (int i = 0; i < count; i++) {
			float a = this.tolerance[i], b = tolerance[i], d = a - b;
			if (d < 0) d = -d;
			float m = a < 0 ? -a : a;
			if (d > m * (i < firstScaled ? TOLERANCE : SCALE_TOLERANCE) + 1e-9f) return false;
		}
		return true;
	}

	/** True when this capture serves requests for the other's identity and inner feather reach. */
	boolean matches (BinCapture other) {
		// The last 5 tolerances are the pads, pixel size, pad scale, and contour drop size.
		if (!matches(other.key, other.rotated, other.tolerance, other.toleranceCount, other.toleranceCount - 5)) return false;
		return other.capacity < 0 || !valid || !other.valid || covers(other.capacity / FEATHER_HEADROOM);
	}

	long bytes () {
		return (long)(block.length + quads.length + tolerance.length) << 2;
	}
}
