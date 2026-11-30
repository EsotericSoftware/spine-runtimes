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

import static com.esotericsoftware.spine.render.RenderSettings.*;

import com.badlogic.gdx.utils.NumberUtils;

/** A compiler's cache entry for one style, replayed under any rigid motion and scale within {@link #SCALE_TOLERANCE}. */
class BinCacheEntry {
	static final float TOLERANCE = 1e-3f;
	static final float SCALE_TOLERANCE = Math.max(VECTOR_CACHE_SCALE_TOLERANCE, TOLERANCE);
	static final float FEATHER_HEADROOM = 1.25f;

	BinCapture capture = new BinCapture(); // Private, or published and shared with other compilers' entries.
	boolean failed;
	boolean failedTransient; // Failed only for a full mesh page: a shared bin cache doesn't publish it.
	int failedFloats; // Data pages of at most this many floats fail too: Integer.MAX_VALUE for any page.
	boolean stamped;
	long used, shared; // Last use, last use by a second instance.

	long pastePageId = -1;
	int pasteBase;
	boolean pastePlain;
	float pasteR, pasteG, pasteB, pasteA;

	/** The capture must be private. */
	void arm (long key, boolean rotated, float[] tolerance, int count) {
		capture.identity(key, rotated, tolerance, count);
		failed = false;
		failedTransient = false;
		failedFloats = 0;
	}

	void adopt (BinCapture capture) {
		this.capture = capture;
		failed = false;
		failedTransient = false;
		failedFloats = 0;
		pastePageId = -1;
	}

	boolean usable () {
		return capture.valid && !failed;
	}

	// Ports: 64-bit FNV-1a.
	static long hash (long h, float value) {
		return (h ^ (NumberUtils.floatToRawIntBits(value) & 0xffffffffL)) * 1099511628211L;
	}

	static long hashInt (long h, int value) {
		return (h ^ value) * 1099511628211L;
	}

	static long hashLong (long h, long value) {
		return (h ^ value) * 1099511628211L;
	}
}
