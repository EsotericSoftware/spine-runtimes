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

import { Utils } from "../Utils.js";
import { BinCacheEntry } from "./BinCacheEntry.js";
import { Hash64 } from "./Hash64.js";

/** A style's binned slab lists and quads for one identity. Written only by the capturing compiler until a {@link BinCache}
 * publishes it, immutable after: every compiler's entries may reference it.
 * @internal */
export class BinCapture {
	readonly key = new Hash64();
	rotated = false;
	tolerance: Float32Array = Utils.emptyf;
	toleranceCount = 0;
	valid = false;

	/** Path mode: the bin space segments. */
	block: Float32Array = Utils.emptyf;
	blockSize = 0;
	quads: Float32Array = Utils.emptyf;
	quadsSize = 0;
	aaScale = 0;
	featherX = 0;
	featherY = 0;

	/** Inner feather reach capacity, else -1. */
	capacity = -1;

	// Shared state, written by the owner at merge.
	published = false;

	/** Largest failing data page size in floats. Smaller pages fail too. */
	failedFloats = 0;
	usedFrame = -2147483648;
	sharedFrame = -2147483648;

	identity (key: Hash64, rotated: boolean, tolerance: Float32Array, count: number) {
		this.key.setFrom(key);
		this.rotated = rotated;
		this.valid = false;
		this.capacity = -1;
		if (this.tolerance.length < count) this.tolerance = new Float32Array(count);
		this.tolerance.set(tolerance.length === count ? tolerance : tolerance.subarray(0, count));
		this.toleranceCount = count;
	}

	reset () {
		this.key.set(0, 0);
		this.rotated = false;
		this.toleranceCount = 0;
		this.valid = false;
		this.blockSize = 0;
		this.quadsSize = 0;
		this.capacity = -1;
		this.published = false;
		this.failedFloats = 0;
		this.usedFrame = this.sharedFrame = -2147483648;
	}

	/** True when a shared failure applies to a compiler with the data page size. */
	failed (maxDataFloats: number): boolean {
		return this.failedFloats >= maxDataFloats;
	}

	covers (reach: number): boolean {
		return reach <= this.capacity
			&& reach * (BinCacheEntry.FEATHER_HEADROOM * BinCacheEntry.FEATHER_HEADROOM) >= this.capacity;
	}

	/** @param firstScaled The first tolerance value compared with {@link BinCacheEntry.SCALE_TOLERANCE}. Earlier values only
	 *           tolerate float jitter. */
	matches (key: Hash64, rotated: boolean, tolerance: Float32Array, count: number, firstScaled: number): boolean {
		if (!this.key.equals(key) || this.rotated !== rotated || this.toleranceCount !== count) return false;
		for (let i = 0; i < count; i++) {
			const a = this.tolerance[i], b = tolerance[i];
			let d = a - b;
			if (d < 0) d = -d;
			const m = a < 0 ? -a : a;
			if (d > m * (i < firstScaled ? BinCacheEntry.TOLERANCE : BinCacheEntry.SCALE_TOLERANCE) + 1e-9) return false;
		}
		return true;
	}

	/** True when this capture serves requests for the other's identity and inner feather reach. */
	matchesCapture (other: BinCapture): boolean {
		// The last 5 tolerances are the pads, pixel size, pad scale, and contour drop size.
		if (!this.matches(other.key, other.rotated, other.tolerance, other.toleranceCount, other.toleranceCount - 5)) return false;
		return other.capacity < 0 || !this.valid || !other.valid
			|| this.covers(other.capacity / BinCacheEntry.FEATHER_HEADROOM);
	}

	bytes (): number {
		return (this.block.length + this.quads.length + this.tolerance.length) * 4;
	}
}
