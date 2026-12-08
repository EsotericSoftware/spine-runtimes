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

import { IntArray } from "../Arrays.js";
import { Utils } from "../Utils.js";

/** Shelf packs a product's regions into pages, growing the current page to a maximum before starting the next.
 * @internal */
export class Atlas {
	readonly initialSize: number;
	readonly textureSizes = new IntArray();
	sizes: Int32Array = Utils.emptyi;
	page = 0;
	x = 0;
	y = 0;
	usedPages = 0;
	usedWidth = 0;
	usedHeight = 0;

	/** Pages before it are mapped by emitted sections and grow only within their texture size. */
	frozenPages = 0;
	packed = false;
	private width = 0;
	private height = 0;
	private shelfX = 0;
	private shelfY = 0;
	private shelfHeight = 0;
	private bytes = 0;
	private markPage = 0;
	private markWidth = 0;
	private markHeight = 0;
	private markShelfX = 0;
	private markShelfY = 0;
	private markShelfHeight = 0;
	private markBytes = 0;
	private markPacked = false;

	constructor (initialSize: number) {
		this.initialSize = initialSize;
	}

	begin () {
		this.page = 0;
		this.shelfX = this.shelfY = this.shelfHeight = 0;
		this.bytes = 0;
		this.width = this.textureSize(0);
		this.height = this.textureSize(1);
		this.frozenPages = 0;
		this.packed = false;
	}

	mark () {
		this.markPage = this.page;
		this.markWidth = this.width;
		this.markHeight = this.height;
		this.markShelfX = this.shelfX;
		this.markShelfY = this.shelfY;
		this.markShelfHeight = this.shelfHeight;
		this.markBytes = this.bytes;
		this.markPacked = this.packed;
	}

	rollback () {
		this.page = this.markPage;
		this.width = this.markWidth;
		this.height = this.markHeight;
		this.shelfX = this.markShelfX;
		this.shelfY = this.markShelfY;
		this.shelfHeight = this.markShelfHeight;
		this.bytes = this.markBytes;
		this.packed = this.markPacked;
		if (this.packed) {
			this.sizes[this.page << 1] = this.width;
			this.sizes[(this.page << 1) + 1] = this.height;
		}
	}

	/** Returns the bytes charged, -1 when the budget can't hold it on an empty page, or -2 when it needs the next page. */
	pack (rw: number, rh: number, max: number, texelBytes: number, next: boolean, budget: number): number {
		let page = this.page, w = this.width, h = this.height, x = this.shelfX, y = this.shelfY, shelf = this.shelfHeight;
		let charged = this.bytes;
		if (next) {
			page++;
			w = this.textureSize(page << 1);
			h = this.textureSize((page << 1) + 1);
			x = y = shelf = 0;
			charged = 0;
		}
		if (charged === 0 && w * h * texelBytes > budget) w = h = 0;
		let maxW = max, maxH = max;
		if (page < this.frozenPages) {
			maxW = Math.min(max, this.textureSize(page << 1));
			maxH = Math.min(max, this.textureSize((page << 1) + 1));
		}
		while (true) {
			if (x + rw <= w && y + rh <= h) break;
			if (x > 0 && rw <= w && y + shelf + rh <= h) {
				y += shelf;
				x = 0;
				shelf = 0;
				continue;
			}
			if (w === 0)
				w = h = Math.min(max, this.initialSize);
			else if (w <= h && w < maxW)
				w = Math.min(maxW, w << 1);
			else if (h < maxH)
				h = Math.min(maxH, h << 1);
			else if (w < maxW)
				w = Math.min(maxW, w << 1);
			else
				return -2;
		}
		const charge = w * h * texelBytes - charged;
		if (charge > budget) return charged > 0 ? -2 : -1;
		this.bytes = charged + charge;
		this.packed = true;
		this.page = page;
		this.width = w;
		this.height = h;
		const sizes = this.sizes = Utils.grow(this.sizes, page << 1, 2);
		sizes[page << 1] = w;
		sizes[(page << 1) + 1] = h;
		this.x = x;
		this.y = y;
		this.shelfX = x + rw;
		this.shelfY = y;
		this.shelfHeight = Math.max(shelf, rh);
		if (page === 0) {
			if (this.shelfX > this.usedWidth) this.usedWidth = this.shelfX;
			if (y + rh > this.usedHeight) this.usedHeight = y + rh;
		}
		return charge;
	}

	private textureSize (index: number): number {
		return index < this.textureSizes.size ? this.textureSizes.items[index] : 0;
	}
}
