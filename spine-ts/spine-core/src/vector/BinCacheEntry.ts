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

import { RenderSettings } from "../render/RenderSettings.js";
import { BinCapture } from "./BinCapture.js";
import type { Hash64 } from "./Hash64.js";

/** A compiler's cache entry for one style, replayed under any rigid motion and scale within {@link SCALE_TOLERANCE}. Keys
 * are {@link Hash64} hashes.
 * @internal */
export class BinCacheEntry {
	static readonly TOLERANCE = 1e-3;
	static readonly SCALE_TOLERANCE = Math.max(RenderSettings.VECTOR_CACHE_SCALE_TOLERANCE, BinCacheEntry.TOLERANCE);
	static readonly FEATHER_HEADROOM = 1.25;

	/** Private, or published and shared with other compilers' entries. */
	capture = new BinCapture();
	failed = false;

	/** Failed only for a full mesh page: a shared bin cache doesn't publish it. */
	failedTransient = false;

	/** Data pages of at most this many floats fail too: 2147483647 for any page. */
	failedFloats = 0;
	stamped = false;

	/** Last use. */
	used = 0;

	/** Last use by a second instance. */
	shared = 0;

	pastePageId = -1;
	pasteBase = 0;
	pastePlain = false;
	pasteR = 0;
	pasteG = 0;
	pasteB = 0;
	pasteA = 0;

	/** The capture must be private. */
	arm (key: Hash64, rotated: boolean, tolerance: Float32Array, count: number) {
		this.capture.identity(key, rotated, tolerance, count);
		this.failed = false;
		this.failedTransient = false;
		this.failedFloats = 0;
	}

	adopt (capture: BinCapture) {
		this.capture = capture;
		this.failed = false;
		this.failedTransient = false;
		this.failedFloats = 0;
		this.pastePageId = -1;
	}

	usable (): boolean {
		return this.capture.valid && !this.failed;
	}
}
