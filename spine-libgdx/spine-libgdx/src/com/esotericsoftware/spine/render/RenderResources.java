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

package com.esotericsoftware.spine.render;

import static com.esotericsoftware.spine.render.RenderPlan.*;
import static com.esotericsoftware.spine.render.RenderSettings.*;
import static com.esotericsoftware.spine.utils.SpineUtils.*;

import com.badlogic.gdx.utils.IntArray;
import com.badlogic.gdx.utils.LongArray;

/** The persistent table of resources that commands reference by id. Ids stay stable across sections and resets, so backends keep
 * an object per id: recreate it when its generation changes, dispose it when the id is released. Each product (the sections
 * between {@link RenderCompiler#reset() resets}) regenerates the GPU content it samples, so a backend may recreate objects
 * between products, eg after a context loss, but not within one: a later section may sample what an earlier one uploaded or
 * produced. */
public class RenderResources {
	/** Kinds: RGBA32F data pages ({@code DATA_WIDTH} x the table's rows: size storage from the table, an upload may write fewer
	 * floats), vector meshes (width = slab capacity), polygon clip meshes (width x height = vec2 vertex x uint16 index capacity),
	 * coverage targets (R8 when {@link Capabilities#r8Target}, else RGBA8), and color targets. */
	static public final int DATA = 0, MESH = 1, POLYGON_MESH = 2, COVERAGE = 3, COLOR = 4;
	static final int RESOURCE_KIND = 0, RESOURCE_WIDTH = 1, RESOURCE_HEIGHT = 2, RESOURCE_GENERATION = 3, RESOURCE_FLAGS = 4,
		RESOURCE_SIZE = 5;
	/** Flags:
	 * <ul>
	 * <li>RELEASED: the id is released.
	 * <li>LINEAR: the target samples with linear filtering, other targets sample 1:1 so any filter works.
	 * </ul>
	 * Every target and data page clamps to edge, data pages sample nearest. */
	static public final int RELEASED = 1, LINEAR = 2;
	static public final int ID_BITS = 20, ID_MASK = (1 << ID_BITS) - 1;

	/** The first id, {@code compilerIndex << ID_BITS}. */
	public final int idBase;
	int[] table = emptyi;
	int slots, maxDataPageRows = 1;
	boolean r8Target;

	private final IntArray clipPages = new IntArray(), clipPageUse = new IntArray();
	final LongArray clipPageTimes = new LongArray();
	long lastTime;
	private int planPages;

	private final IntArray buffers = new IntArray(8), deferred = new IntArray(8); // Oldest first.
	private final IntArray composited = new IntArray(8); // Freed since the reset: earlier draws computed UVs from their size.
	final LongArray bufferTimes = new LongArray(8);

	RenderResources (int compilerIndex) {
		if (compilerIndex < 0 || compilerIndex > Integer.MAX_VALUE >> ID_BITS)
			throw new IllegalArgumentException("compilerIndex out of range: " + compilerIndex);
		idBase = compilerIndex << ID_BITS;
	}

	/** The number of slots: ids are {@link #idBase} plus 0 to slots - 1. */
	public int slots () {
		return slots;
	}

	/** True when {@link #COVERAGE} targets are R8, else RGBA8: the compiler's latched capabilities. */
	public boolean r8Target () {
		return r8Target;
	}

	/** The cap on a {@link #DATA} resource's rows, fixed at construction, for storage sized ahead of the table. */
	public int maxDataPageRows () {
		return maxDataPageRows;
	}

	public int kind (int id) {
		return table[(id & ID_MASK) * RESOURCE_SIZE + RESOURCE_KIND];
	}

	public int width (int id) {
		return table[(id & ID_MASK) * RESOURCE_SIZE + RESOURCE_WIDTH];
	}

	public int height (int id) {
		return table[(id & ID_MASK) * RESOURCE_SIZE + RESOURCE_HEIGHT];
	}

	public int generation (int id) {
		return table[(id & ID_MASK) * RESOURCE_SIZE + RESOURCE_GENERATION];
	}

	public int flags (int id) {
		return table[(id & ID_MASK) * RESOURCE_SIZE + RESOURCE_FLAGS];
	}

	int create (int kind, int width, int height, int flags) {
		int[] table = this.table;
		int slot = 0, n = slots;
		for (; slot < n; slot++)
			if ((table[slot * RESOURCE_SIZE + RESOURCE_FLAGS] & RELEASED) != 0) break;
		if (slot == n) {
			if (n == ID_MASK + 1) throw new IllegalStateException("Resource ids exhausted.");
			this.table = table = grow(table, n * RESOURCE_SIZE, RESOURCE_SIZE);
			table[n * RESOURCE_SIZE + RESOURCE_GENERATION] = 0;
			slots = n + 1;
		}
		int t = slot * RESOURCE_SIZE;
		table[t + RESOURCE_KIND] = kind;
		table[t + RESOURCE_WIDTH] = width;
		table[t + RESOURCE_HEIGHT] = height;
		table[t + RESOURCE_GENERATION]++;
		table[t + RESOURCE_FLAGS] = flags;
		return idBase | slot;
	}

	void resize (int id, int width, int height) {
		int t = (id & ID_MASK) * RESOURCE_SIZE;
		int[] table = this.table;
		table[t + RESOURCE_WIDTH] = width;
		table[t + RESOURCE_HEIGHT] = height;
		table[t + RESOURCE_GENERATION]++;
	}

	void rows (int id, int rows) {
		table[(id & ID_MASK) * RESOURCE_SIZE + RESOURCE_HEIGHT] = rows;
	}

	void release (int id) {
		int t = (id & ID_MASK) * RESOURCE_SIZE;
		table[t + RESOURCE_FLAGS] = RELEASED;
		table[t + RESOURCE_WIDTH] = 0;
		table[t + RESOURCE_HEIGHT] = 0;
	}

	int clipPage (int page) {
		return clipPages.items[page];
	}

	void ensureClip (RenderPlan plan, long time) {
		int kept = plan.keptClipPages();
		boolean roll = kept == 0 && time - lastTime > EVICT_IDLE_MILLIS;
		if (roll) lastTime = time;
		planPages = plan.clipPages.size / CLIP_PAGE_SIZE;
		int[] pages = plan.clipPages.items, sizes = clipPageUse.items;
		for (int p = 0, i = 0, n = plan.clipPages.size; p < n; p += CLIP_PAGE_SIZE, i++) {
			int width = pages[p + CLIP_PAGE_WIDTH], height = pages[p + CLIP_PAGE_HEIGHT]; // From clipPageSize, as charged.
			if (i == clipPages.size) {
				clipPages.add(create(COVERAGE, width, height, 0));
				clipPageUse.add(width, height);
				clipPageTimes.add(time);
				sizes = clipPageUse.items;
			} else {
				int id = clipPages.items[i], d = i << 1;
				int usew = sizes[d], useh = sizes[d + 1];
				if (roll) {
					sizes[d] = width;
					sizes[d + 1] = height;
				} else {
					sizes[d] = Math.max(usew, width);
					sizes[d + 1] = Math.max(useh, height);
				}
				int pw = width(id), ph = height(id);
				if (i < kept) {
					if (pw < width || ph < height) throw new IllegalStateException("A kept clip page outgrew its texture.");
				} else if (pw < width || ph < height)
					resize(id, width, height);
				else if (roll && (pw > usew << 1 || ph > useh << 1)) //
					resize(id, Math.max(width, usew), Math.max(height, useh));
				clipPageTimes.items[i] = time;
			}
		}
	}

	void endClip (long time) {
		if (clipPages.size == 0) return;
		for (int i = 0; i < planPages; i++) // Markers retain plan pages until the next plan.
			clipPageTimes.items[i] = time;
		planPages = 0;
		long expired = time - EVICT_IDLE_MILLIS;
		while (clipPages.size > 0 && clipPageTimes.items[clipPages.size - 1] < expired) {
			release(clipPages.pop());
			clipPageTimes.pop();
			clipPageUse.size -= 2;
		}
	}

	/** @param exact The buffer has exactly the size, to be sampled with the texture coordinates of another of that size. */
	int obtainBuffer (int width, int height, boolean exact) {
		width = bufferSize(width);
		height = bufferSize(height);
		int best = -1, bestArea = Integer.MAX_VALUE;
		int[] buffers = this.buffers.items;
		for (int i = this.buffers.size - 1; i >= 0; i--) {
			int id = buffers[i], w = width(id);
			if (w < width) continue;
			int h = height(id);
			if (h < height) continue;
			int area = w * h;
			if (area < bestArea) {
				if (w == width && h == height) return removeBuffer(i);
				bestArea = area;
				best = i;
			}
		}
		if (exact) return create(COLOR, width, height, 0);
		if (best != -1) return removeBuffer(best);
		int requestArea = width * height, unionArea = Integer.MAX_VALUE;
		for (int i = this.buffers.size - 1; i >= 0; i--) {
			int id = buffers[i];
			if (composited.contains(id)) continue;
			int w = width(id), h = height(id), area = Math.max(w, width) * Math.max(h, height);
			if (area < unionArea && area <= (w * h + requestArea) << 1) {
				unionArea = area;
				best = i;
			}
		}
		if (best == -1) return create(COLOR, width, height, 0);
		int id = removeBuffer(best);
		resize(id, Math.max(width, width(id)), Math.max(height, height(id)));
		return id;
	}

	private int removeBuffer (int index) {
		bufferTimes.removeIndex(index);
		return buffers.removeIndex(index);
	}

	/** Deferred buffers return to the pool at {@link #endBuffers(long)}, after every section's main pass composited them. */
	void freeBuffer (int id, long time, boolean deferred) {
		if (deferred)
			this.deferred.add(id);
		else {
			buffers.add(id);
			bufferTimes.add(time);
			composited.add(id);
		}
	}

	void endBuffers (long time) {
		IntArray deferred = this.deferred;
		for (int i = 0, n = deferred.size; i < n; i++) {
			buffers.add(deferred.items[i]);
			bufferTimes.add(time);
		}
		deferred.clear();
		composited.clear();
		long expired = time - EVICT_IDLE_MILLIS;
		while (bufferTimes.size > 0 && bufferTimes.items[0] < expired) {
			release(buffers.removeIndex(0));
			bufferTimes.removeIndex(0);
		}
	}

	void releaseAll () {
		for (int slot = 0; slot < slots; slot++)
			release(idBase | slot);
		clipPages.clear();
		clipPageUse.clear();
		clipPageTimes.clear();
		planPages = 0;
		buffers.clear();
		deferred.clear();
		composited.clear();
		bufferTimes.clear();
	}

	long clipPageBytes () {
		long pixels = 0;
		for (int i = 0, n = clipPages.size; i < n; i++) {
			int id = clipPages.items[i];
			pixels += (long)width(id) * height(id);
		}
		return pixels * (r8Target ? 1 : 4);
	}

	long bufferTexels () {
		long pixels = 0;
		for (int i = 0, n = buffers.size; i < n; i++) {
			int id = buffers.items[i];
			pixels += (long)width(id) * height(id);
		}
		return pixels;
	}

	/** A clip page side for a need: the current size if it fits, else a multiple of 256 at least 25% over it, up to max. The plan
	 * charges and grows pages by these sizes, as do the textures. */
	static int clipPageSize (int need, int current, int max) {
		if (need <= current) return current;
		return Math.min(max, (Math.max(need, current + (current >> 2)) + 255) & ~255);
	}

	/** The size of a scope buffer's side, which the plan charges. */
	static int bufferSize (int size) {
		return (Math.max(size, 1) + 127) & ~127;
	}
}
