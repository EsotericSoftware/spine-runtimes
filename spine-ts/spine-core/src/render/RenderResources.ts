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

import { IntArray, LongArray } from "../Arrays.js";
import { Utils } from "../Utils.js";
import type { RenderPlan } from "./RenderPlan.js";
import { RenderSettings } from "./RenderSettings.js";

const INT_MAX = 2147483647;
/** {@link RenderPlan}'s clip page record, here so this module doesn't import the plan at load. */
const CLIP_PAGE_WIDTH = 0, CLIP_PAGE_HEIGHT = 1, CLIP_PAGE_SIZE = 5;

/** The persistent table of resources that commands reference by id. Ids stay stable across sections and resets, so backends keep
 * an object per id: recreate it when its generation changes, dispose it when the id is released. Each product (the sections
 * between {@link RenderCompiler.reset | resets}) regenerates the GPU content it samples, so a backend may recreate objects
 * between products, eg after a context loss, but not within one: a later section may sample what an earlier one uploaded or
 * produced. */
export class RenderResources {
	/** Kinds: RGBA32F data pages (`DATA_WIDTH` x the table's rows: size storage from the table, an upload may write fewer floats),
	 * vector meshes (width = slab capacity), polygon clip meshes (width x height = vec2 vertex x uint16 index capacity), coverage
	 * targets (R8 when {@link Capabilities.r8Target}, else RGBA8), and color targets. */
	static readonly DATA = 0;
	static readonly MESH = 1;
	static readonly POLYGON_MESH = 2;
	static readonly COVERAGE = 3;
	static readonly COLOR = 4;
	/** @internal */
	static readonly RESOURCE_KIND = 0;
	/** @internal */
	static readonly RESOURCE_WIDTH = 1;
	/** @internal */
	static readonly RESOURCE_HEIGHT = 2;
	/** @internal */
	static readonly RESOURCE_GENERATION = 3;
	/** @internal */
	static readonly RESOURCE_FLAGS = 4;
	/** @internal */
	static readonly RESOURCE_SIZE = 5;
	/** Flags:
	 * - RELEASED: the id is released.
	 * - LINEAR: the target samples with linear filtering, other targets sample 1:1 so any filter works.
	 *
	 * Every target and data page clamps to edge, data pages sample nearest. */
	static readonly RELEASED = 1;
	static readonly LINEAR = 2;
	static readonly ID_BITS = 20;
	static readonly ID_MASK = (1 << RenderResources.ID_BITS) - 1;

	/** The first id, `compilerIndex << ID_BITS`. */
	readonly idBase: number;
	/** @internal */
	table: Int32Array = Utils.emptyi;
	/** @internal */
	_slots = 0;
	/** @internal */
	_maxDataPageRows = 1;
	/** @internal */
	_r8Target = false;

	private readonly clipPages = new IntArray();
	private readonly clipPageUse = new IntArray();
	/** @internal */
	readonly clipPageTimes = new LongArray();
	/** @internal */
	lastTime = 0;
	private planPages = 0;

	private readonly buffers = new IntArray(8); // Oldest first.
	private readonly deferred = new IntArray(8);
	private readonly composited = new IntArray(8); // Freed since the reset: earlier draws computed UVs from their size.
	/** @internal */
	readonly bufferTimes = new LongArray(8);

	/** @internal */
	constructor (compilerIndex: number) {
		if (compilerIndex < 0 || compilerIndex > INT_MAX >> RenderResources.ID_BITS)
			throw new Error(`compilerIndex out of range: ${compilerIndex}`);
		this.idBase = compilerIndex << RenderResources.ID_BITS;
	}

	/** The number of slots: ids are {@link idBase} plus 0 to slots - 1. */
	slots (): number {
		return this._slots;
	}

	/** True when {@link COVERAGE} targets are R8, else RGBA8: the compiler's latched capabilities. */
	r8Target (): boolean {
		return this._r8Target;
	}

	/** The cap on a {@link DATA} resource's rows, fixed at construction, for storage sized ahead of the table. */
	maxDataPageRows (): number {
		return this._maxDataPageRows;
	}

	kind (id: number): number {
		return this.table[(id & RenderResources.ID_MASK) * RenderResources.RESOURCE_SIZE + RenderResources.RESOURCE_KIND];
	}

	width (id: number): number {
		return this.table[(id & RenderResources.ID_MASK) * RenderResources.RESOURCE_SIZE + RenderResources.RESOURCE_WIDTH];
	}

	height (id: number): number {
		return this.table[(id & RenderResources.ID_MASK) * RenderResources.RESOURCE_SIZE + RenderResources.RESOURCE_HEIGHT];
	}

	generation (id: number): number {
		return this.table[(id & RenderResources.ID_MASK) * RenderResources.RESOURCE_SIZE + RenderResources.RESOURCE_GENERATION];
	}

	flags (id: number): number {
		return this.table[(id & RenderResources.ID_MASK) * RenderResources.RESOURCE_SIZE + RenderResources.RESOURCE_FLAGS];
	}

	/** @internal */
	create (kind: number, width: number, height: number, flags: number): number {
		const SIZE = RenderResources.RESOURCE_SIZE;
		let table = this.table;
		let slot = 0;
		const n = this._slots;
		for (; slot < n; slot++)
			if ((table[slot * SIZE + RenderResources.RESOURCE_FLAGS] & RenderResources.RELEASED) !== 0) break;
		if (slot === n) {
			if (n === RenderResources.ID_MASK + 1) throw new Error("Resource ids exhausted.");
			this.table = table = Utils.grow(table, n * SIZE, SIZE);
			table[n * SIZE + RenderResources.RESOURCE_GENERATION] = 0;
			this._slots = n + 1;
		}
		const t = slot * SIZE;
		table[t + RenderResources.RESOURCE_KIND] = kind;
		table[t + RenderResources.RESOURCE_WIDTH] = width;
		table[t + RenderResources.RESOURCE_HEIGHT] = height;
		table[t + RenderResources.RESOURCE_GENERATION]++;
		table[t + RenderResources.RESOURCE_FLAGS] = flags;
		return this.idBase | slot;
	}

	/** @internal */
	resize (id: number, width: number, height: number) {
		const t = (id & RenderResources.ID_MASK) * RenderResources.RESOURCE_SIZE;
		const table = this.table;
		table[t + RenderResources.RESOURCE_WIDTH] = width;
		table[t + RenderResources.RESOURCE_HEIGHT] = height;
		table[t + RenderResources.RESOURCE_GENERATION]++;
	}

	/** @internal */
	rows (id: number, rows: number) {
		this.table[(id & RenderResources.ID_MASK) * RenderResources.RESOURCE_SIZE + RenderResources.RESOURCE_HEIGHT] = rows;
	}

	/** @internal */
	release (id: number) {
		const t = (id & RenderResources.ID_MASK) * RenderResources.RESOURCE_SIZE;
		const table = this.table;
		table[t + RenderResources.RESOURCE_FLAGS] = RenderResources.RELEASED;
		table[t + RenderResources.RESOURCE_WIDTH] = 0;
		table[t + RenderResources.RESOURCE_HEIGHT] = 0;
	}

	/** @internal */
	clipPage (page: number): number {
		return this.clipPages.items[page];
	}

	/** @internal */
	ensureClip (plan: RenderPlan, time: number) {
		const kept = plan.keptClipPages();
		const roll = kept === 0 && time - this.lastTime > RenderSettings.EVICT_IDLE_MILLIS;
		if (roll) this.lastTime = time;
		this.planPages = plan.clipPages.size / CLIP_PAGE_SIZE;
		const clipPages = this.clipPages, clipPageUse = this.clipPageUse;
		const pages = plan.clipPages.items;
		let sizes = clipPageUse.items;
		for (let p = 0, i = 0, n = plan.clipPages.size; p < n; p += CLIP_PAGE_SIZE, i++) {
			const width = pages[p + CLIP_PAGE_WIDTH], height = pages[p + CLIP_PAGE_HEIGHT]; // From clipPageSize, as charged.
			if (i === clipPages.size) {
				clipPages.add(this.create(RenderResources.COVERAGE, width, height, 0));
				clipPageUse.add(width, height);
				this.clipPageTimes.add(time);
				sizes = clipPageUse.items;
			} else {
				const id = clipPages.items[i], d = i << 1;
				const usew = sizes[d], useh = sizes[d + 1];
				if (roll) {
					sizes[d] = width;
					sizes[d + 1] = height;
				} else {
					sizes[d] = Math.max(usew, width);
					sizes[d + 1] = Math.max(useh, height);
				}
				const pw = this.width(id), ph = this.height(id);
				if (i < kept) {
					if (pw < width || ph < height) throw new Error("A kept clip page outgrew its texture.");
				} else if (pw < width || ph < height)
					this.resize(id, width, height);
				else if (roll && (pw > usew << 1 || ph > useh << 1)) //
					this.resize(id, Math.max(width, usew), Math.max(height, useh));
				this.clipPageTimes.items[i] = time;
			}
		}
	}

	/** @internal */
	endClip (time: number) {
		const clipPages = this.clipPages, clipPageTimes = this.clipPageTimes;
		if (clipPages.size === 0) return;
		for (let i = 0; i < this.planPages; i++) // Markers retain plan pages until the next plan.
			clipPageTimes.items[i] = time;
		this.planPages = 0;
		const expired = time - RenderSettings.EVICT_IDLE_MILLIS;
		while (clipPages.size > 0 && clipPageTimes.items[clipPages.size - 1] < expired) {
			this.release(clipPages.pop());
			clipPageTimes.pop();
			this.clipPageUse.size -= 2;
		}
	}

	/** @param exact The buffer has exactly the size, to be sampled with the texture coordinates of another of that size.
	 * @internal */
	obtainBuffer (width: number, height: number, exact: boolean): number {
		width = RenderResources.bufferSize(width);
		height = RenderResources.bufferSize(height);
		let best = -1, bestArea = INT_MAX;
		const buffers = this.buffers.items;
		for (let i = this.buffers.size - 1; i >= 0; i--) {
			const id = buffers[i], w = this.width(id);
			if (w < width) continue;
			const h = this.height(id);
			if (h < height) continue;
			const area = w * h;
			if (area < bestArea) {
				if (w === width && h === height) return this.removeBuffer(i);
				bestArea = area;
				best = i;
			}
		}
		if (exact) return this.create(RenderResources.COLOR, width, height, 0);
		if (best !== -1) return this.removeBuffer(best);
		const requestArea = width * height;
		let unionArea = Number.MAX_VALUE;
		for (let i = this.buffers.size - 1; i >= 0; i--) {
			const id = buffers[i];
			if (this.composited.contains(id)) continue;
			const w = this.width(id), h = this.height(id), area = Math.max(w, width) * Math.max(h, height);
			if (area < unionArea && area <= (w * h + requestArea) * 2) {
				unionArea = area;
				best = i;
			}
		}
		if (best === -1) return this.create(RenderResources.COLOR, width, height, 0);
		const id = this.removeBuffer(best);
		this.resize(id, Math.max(width, this.width(id)), Math.max(height, this.height(id)));
		return id;
	}

	private removeBuffer (index: number): number {
		this.bufferTimes.removeIndex(index);
		return this.buffers.removeIndex(index);
	}

	/** Deferred buffers return to the pool at {@link endBuffers}, after every section's main pass composited them.
	 * @internal */
	freeBuffer (id: number, time: number, deferred: boolean) {
		if (deferred)
			this.deferred.add(id);
		else {
			this.buffers.add(id);
			this.bufferTimes.add(time);
			this.composited.add(id);
		}
	}

	/** @internal */
	endBuffers (time: number) {
		const deferred = this.deferred, buffers = this.buffers, bufferTimes = this.bufferTimes;
		for (let i = 0, n = deferred.size; i < n; i++) {
			buffers.add(deferred.items[i]);
			bufferTimes.add(time);
		}
		deferred.clear();
		this.composited.clear();
		const expired = time - RenderSettings.EVICT_IDLE_MILLIS;
		while (bufferTimes.size > 0 && bufferTimes.items[0] < expired) {
			this.release(buffers.removeIndex(0));
			bufferTimes.removeIndex(0);
		}
	}

	/** @internal */
	releaseAll () {
		for (let slot = 0; slot < this._slots; slot++)
			this.release(this.idBase | slot);
		this.clipPages.clear();
		this.clipPageUse.clear();
		this.clipPageTimes.clear();
		this.planPages = 0;
		this.buffers.clear();
		this.deferred.clear();
		this.composited.clear();
		this.bufferTimes.clear();
	}

	/** @internal */
	clipPageBytes (): number {
		let pixels = 0;
		for (let i = 0, n = this.clipPages.size; i < n; i++) {
			const id = this.clipPages.items[i];
			pixels += this.width(id) * this.height(id);
		}
		return pixels * (this._r8Target ? 1 : 4);
	}

	/** @internal */
	bufferTexels (): number {
		let pixels = 0;
		for (let i = 0, n = this.buffers.size; i < n; i++) {
			const id = this.buffers.items[i];
			pixels += this.width(id) * this.height(id);
		}
		return pixels;
	}

	/** A clip page side for a need: the current size if it fits, else a multiple of 256 at least 25% over it, up to max. The plan
	 * charges and grows pages by these sizes, as do the textures.
	 * @internal */
	static clipPageSize (need: number, current: number, max: number): number {
		if (need <= current) return current;
		return Math.min(max, (Math.max(need, current + (current >> 2)) + 255) & ~255);
	}

	/** The size of a scope buffer's side, which the plan charges.
	 * @internal */
	static bufferSize (size: number): number {
		return (Math.max(size, 1) + 127) & ~127;
	}
}
