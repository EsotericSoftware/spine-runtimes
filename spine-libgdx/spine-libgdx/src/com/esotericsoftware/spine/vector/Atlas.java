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

import com.badlogic.gdx.utils.IntArray;

/** Shelf packs a product's regions into pages, growing the current page to a maximum before starting the next. */
class Atlas {
	final int initialSize;
	final IntArray textureSizes = new IntArray();
	int[] sizes = emptyi;
	int page;
	int x, y;
	int usedPages, usedWidth, usedHeight;
	/** Pages before it are mapped by emitted sections and grow only within their texture size. */
	int frozenPages;
	boolean packed;
	private int width, height, shelfX, shelfY, shelfHeight;
	private long bytes;
	private int markPage, markWidth, markHeight, markShelfX, markShelfY, markShelfHeight;
	private long markBytes;
	private boolean markPacked;

	Atlas (int initialSize) {
		this.initialSize = initialSize;
	}

	void begin () {
		page = 0;
		shelfX = shelfY = shelfHeight = 0;
		bytes = 0;
		width = textureSize(0);
		height = textureSize(1);
		frozenPages = 0;
		packed = false;
	}

	void mark () {
		markPage = page;
		markWidth = width;
		markHeight = height;
		markShelfX = shelfX;
		markShelfY = shelfY;
		markShelfHeight = shelfHeight;
		markBytes = bytes;
		markPacked = packed;
	}

	void rollback () {
		page = markPage;
		width = markWidth;
		height = markHeight;
		shelfX = markShelfX;
		shelfY = markShelfY;
		shelfHeight = markShelfHeight;
		bytes = markBytes;
		packed = markPacked;
		if (packed) {
			sizes[page << 1] = width;
			sizes[(page << 1) + 1] = height;
		}
	}

	/** Returns the bytes charged, -1 when the budget can't hold it on an empty page, or -2 when it needs the next page. */
	long pack (int rw, int rh, int max, int texelBytes, boolean next, long budget) {
		int page = this.page, w = width, h = height, x = shelfX, y = shelfY, shelf = shelfHeight;
		long charged = bytes;
		if (next) {
			page++;
			w = textureSize(page << 1);
			h = textureSize((page << 1) + 1);
			x = y = shelf = 0;
			charged = 0;
		}
		if (charged == 0 && (long)w * h * texelBytes > budget) w = h = 0;
		int maxW = max, maxH = max;
		if (page < frozenPages) {
			maxW = Math.min(max, textureSize(page << 1));
			maxH = Math.min(max, textureSize((page << 1) + 1));
		}
		while (true) {
			if (x + rw <= w && y + rh <= h) break;
			if (x > 0 && rw <= w && y + shelf + rh <= h) {
				y += shelf;
				x = 0;
				shelf = 0;
				continue;
			}
			if (w == 0)
				w = h = Math.min(max, initialSize);
			else if (w <= h && w < maxW)
				w = Math.min(maxW, w << 1);
			else if (h < maxH)
				h = Math.min(maxH, h << 1);
			else if (w < maxW)
				w = Math.min(maxW, w << 1);
			else
				return -2;
		}
		long charge = (long)w * h * texelBytes - charged;
		if (charge > budget) return charged > 0 ? -2 : -1;
		bytes = charged + charge;
		packed = true;
		this.page = page;
		width = w;
		height = h;
		int[] sizes = this.sizes = grow(this.sizes, page << 1, 2);
		sizes[page << 1] = w;
		sizes[(page << 1) + 1] = h;
		this.x = x;
		this.y = y;
		shelfX = x + rw;
		shelfY = y;
		shelfHeight = Math.max(shelf, rh);
		if (page == 0) {
			if (shelfX > usedWidth) usedWidth = shelfX;
			if (y + rh > usedHeight) usedHeight = y + rh;
		}
		return charge;
	}

	private int textureSize (int index) {
		return index < textureSizes.size ? textureSizes.items[index] : 0;
	}
}
