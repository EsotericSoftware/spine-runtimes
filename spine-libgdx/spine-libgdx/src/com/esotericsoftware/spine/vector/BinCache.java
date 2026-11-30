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

import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.ObjectMap;
import com.badlogic.gdx.utils.ObjectMap.Entries;
import com.badlogic.gdx.utils.ObjectMap.Entry;

import com.esotericsoftware.spine.render.Metrics;
import com.esotericsoftware.spine.render.RenderCompiler;
import com.esotericsoftware.spine.vector.ShapeCompiler.ShapeCaches;

/** Shares bin cache captures between {@link RenderCompiler}s that plan concurrently, so a crowd's shapes are binned once for
 * every compiler. A capture made on frame N replays on every compiler from frame N+1.
 * <p>
 * Each frame, call {@link RenderCompiler#beginFrame(int, long)} on every compiler, plan with the compilers for every view, then
 * call {@link #merge()} once before any compiler begins the next frame. Construct compilers with this bin cache,
 * {@link #merge()}, {@link #clear()}, {@link #remove(RenderCompiler)}, and {@link #getBytes()} run on the owner thread while none
 * of its compilers are planning. The host must synchronize the compilers' threads with the owner thread before and after
 * planning, so each sees the other's writes. */
public class BinCache { // Ports: owns published captures, recycling one at merge once no compiler references it.
	static final int COMPILER_FREE = 16, SHARED_FREE = 64;

	final ObjectMap<ShapeAttachment, SharedShape> shapes = new ObjectMap();
	final Array<ShapeCompiler> compilers = new Array(ShapeCompiler[]::new);
	private final Array<BinCapture> free = new Array(BinCapture[]::new);
	int mergeFrame = Integer.MIN_VALUE;
	private int evictFrame;
	int replacements, sightings, evictions;

	void add (ShapeCompiler compiler) {
		compilers.add(compiler);
		compiler.binCache = this;
	}

	/** Unregisters a compiler, dropping its bin caches. Does nothing for a compiler without GPU shapes, which never registers. */
	public void remove (RenderCompiler compiler) {
		Metrics metrics = compiler.getMetrics(); // Its vector compiler shares them.
		ShapeCompiler[] compilers = this.compilers.items;
		for (int i = 0, n = this.compilers.size; i < n; i++) {
			ShapeCompiler vector = compilers[i];
			if (vector.metrics != metrics) continue;
			this.compilers.removeIndex(i);
			vector.binCache = null;
			vector.clear();
			return;
		}
	}

	/** Publishes what the compilers captured in the frame and evicts idle shapes. Call once per frame, also for frames without
	 * plans, after the frame's last plan and before any compiler begins the next frame.
	 * @throws IllegalStateException When the compilers began different frames or a compiler planned after the frame's merge, then
	 *            nothing is merged. */
	public void merge () {
		ShapeCompiler[] compilers = this.compilers.items;
		int n = this.compilers.size, frame = 0;
		boolean pending = false;
		for (int i = 0; i < n; i++) {
			ShapeCompiler compiler = compilers[i];
			if (compiler.touched.size == 0) continue;
			if (compiler.mergedFrame == compiler.frameId) {
				throw new IllegalStateException(
					"A compiler planned after the frame's merge: merge once, after the frame's last plan.");
			}
			if (!pending) {
				frame = compiler.frameId;
				pending = true;
			} else if (compiler.frameId != frame) throw new IllegalStateException(
				"Compilers sharing a bin cache began different frames: " + frame + ", " + compiler.frameId);
		}
		if (!pending) { // Nothing used: idle shapes still evict on the frame cadence.
			if (n == 0) return;
			frame = compilers[0].frameId;
			for (int i = 1; i < n; i++)
				frame = Math.max(frame, compilers[i].frameId);
		}

		// Stamps every shared capture used this frame first, so no insertion replaces one.
		for (int i = 0; i < n; i++) {
			ShapeCompiler compiler = compilers[i];
			ShapeCaches[] touched = compiler.touched.items;
			for (int t = 0, tn = compiler.touched.size; t < tn; t++) {
				ShapeCaches caches = touched[t];
				SharedShape sharedShape = shapes.get(caches.shape);
				if (sharedShape == null) {
					sharedShape = new SharedShape(caches.shape);
					shapes.put(caches.shape, sharedShape);
				}
				caches.sharedShape = sharedShape;
				sharedShape.lastUsed = frame;
				stamp(compiler, caches.styles, sharedShape, false, frame);
				stamp(compiler, caches.feathers, sharedShape, true, frame);
			}
		}
		for (int i = 0; i < n; i++) {
			ShapeCompiler compiler = compilers[i];
			compiler.mergedFrame = compiler.frameId; // Idle compilers too: planning after the merge throws at the next.
			Array<ShapeCaches> touched = compiler.touched;
			if (touched.size == 0) continue;
			ShapeCaches[] items = touched.items;
			for (int t = 0, tn = touched.size; t < tn; t++) {
				ShapeCaches caches = items[t];
				caches.touched = false;
				publish(compiler, caches.styles, caches.sharedShape, false, frame);
				publish(compiler, caches.feathers, caches.sharedShape, true, frame);
			}
			touched.clear();
		}
		mergeFrame = frame;
		if (frame - evictFrame > EVICT_IDLE_FRAMES) {
			evictFrame = frame;
			evict(frame);
		}
		for (int i = 0; i < n; i++) {
			Array<BinCapture> compilerFree = compilers[i].freeCaptures;
			while (compilerFree.size < COMPILER_FREE && free.size > 0)
				compilerFree.add(free.pop());
		}
	}

	private void stamp (ShapeCompiler compiler, BinCacheEntry[][] styles, SharedShape sharedShape, boolean feather, int frame) {
		long compilerFrame = compiler.cacheFrame;
		for (int i = 0, n = styles.length; i < n; i++) {
			BinCacheEntry[] entries = styles[i];
			if (entries == null) continue;
			BinCapture[] slots = sharedShape.slots(feather, i);
			for (BinCacheEntry entry : entries) {
				if (entry == null) break;
				if (entry.used <= compilerFrame) continue;
				BinCapture capture = entry.capture;
				int slot = capture.published ? indexOf(slots, capture) : match(slots, capture);
				if (slot == -1) continue;
				stamp(slots[slot], entry, compilerFrame, frame);
				entry.stamped = true;
			}
		}
	}

	private void publish (ShapeCompiler compiler, BinCacheEntry[][] styles, SharedShape sharedShape, boolean feather, int frame) {
		long compilerFrame = compiler.cacheFrame;
		for (int i = 0, n = styles.length; i < n; i++) {
			BinCacheEntry[] entries = styles[i];
			if (entries == null) continue;
			BinCapture[] slots = sharedShape.slots(feather, i);
			for (BinCacheEntry entry : entries) {
				if (entry == null) break;
				boolean stamped = entry.stamped;
				entry.stamped = false;
				BinCapture capture = entry.capture;
				if (capture.published) continue;
				boolean used = entry.used > compilerFrame;
				if (!used && !capture.valid) continue;
				int slot = match(slots, capture);
				if (slot != -1) {
					BinCapture match = slots[slot];
					if (match.valid) { // First wins.
						entry.adopt(match);
						free(capture);
					} else if (capture.valid) {
						capture.usedFrame = match.usedFrame;
						capture.sharedFrame = match.sharedFrame;
						capture.published = true;
						slots[slot] = capture;
						free(match);
					} else if (entry.failed && !entry.failedTransient) //
						match.failedFloats = Math.max(match.failedFloats, entry.failedFloats);
				} else {
					slot = leastRecentlyUsed(slots, frame);
					if (slot == -1) continue;
					BinCapture replaced = slots[slot];
					if (replaced != null) replace(sharedShape.shape, feather, i, replaced);
					if (!capture.valid) { // A sighting: publish a copy, the entry keeps its capture to capture into.
						BinCapture copy = obtain();
						copy.identity(capture.key, capture.rotated, capture.tolerance, capture.toleranceCount);
						if (entry.failed && !entry.failedTransient) copy.failedFloats = entry.failedFloats;
						capture = copy;
						sightings++;
					}
					capture.published = true;
					slots[slot] = capture;
				}
				if (used && !stamped) stamp(slots[slot], entry, compilerFrame, frame);
			}
		}
	}

	private void replace (ShapeAttachment shape, boolean feather, int index, BinCapture replaced) {
		if (replaced.valid) { // Sightings are copies no entry references.
			ShapeCompiler[] compilers = this.compilers.items;
			for (int i = 0, n = this.compilers.size; i < n; i++) {
				ShapeCaches caches = compilers[i].caches.get(shape);
				if (caches == null) continue;
				BinCacheEntry[][] styles = feather ? caches.feathers : caches.styles;
				if (index >= styles.length || styles[index] == null) continue;
				for (BinCacheEntry entry : styles[index]) {
					if (entry == null) break;
					if (entry.capture != replaced) continue;
					entry.adopt(obtain());
					entry.used = 0;
					entry.shared = 0;
				}
			}
			replacements++;
		}
		free(replaced);
	}

	private void evict (int frame) {
		ShapeCompiler[] compilers = this.compilers.items;
		int n = this.compilers.size;
		Entries<ShapeAttachment, SharedShape> entries = shapes.entries();
		while (entries.hasNext()) {
			Entry<ShapeAttachment, SharedShape> entry = entries.next();
			if (frame - entry.value.lastUsed <= EVICT_IDLE_FRAMES) continue;
			for (int i = 0; i < n; i++) {
				ShapeCaches caches = compilers[i].caches.remove(entry.key);
				if (caches != null) {
					freePrivate(caches.styles);
					freePrivate(caches.feathers);
				}
			}
			freeAll(entry.value.styles);
			freeAll(entry.value.feathers);
			entries.remove();
			evictions++;
		}
	}

	private void freePrivate (BinCacheEntry[][] styles) {
		for (BinCacheEntry[] entries : styles) {
			if (entries == null) continue;
			for (BinCacheEntry entry : entries) {
				if (entry == null) break;
				if (!entry.capture.published) free(entry.capture);
			}
		}
	}

	private void freeAll (BinCapture[][] styles) {
		for (BinCapture[] slots : styles) {
			if (slots == null) continue;
			for (BinCapture capture : slots)
				if (capture != null) free(capture);
		}
	}

	private BinCapture obtain () {
		return free.size > 0 ? free.pop() : new BinCapture();
	}

	private void free (BinCapture capture) {
		if (free.size >= SHARED_FREE) return;
		capture.reset();
		free.add(capture);
	}

	/** Drops every capture and the bin caches of every compiler sharing the shared bin cache. */
	public void clear () {
		ShapeCompiler[] compilers = this.compilers.items;
		for (int i = 0, n = this.compilers.size; i < n; i++)
			compilers[i].clear();
		shapes.clear();
		free.clear();
	}

	/** Bytes of the published captures. Private captures are counted per compiler by {@link Metrics#cacheBytes}. */
	public long getBytes () {
		long bytes = 0;
		for (SharedShape sharedShape : shapes.values())
			bytes += bytes(sharedShape.styles) + bytes(sharedShape.feathers);
		return bytes;
	}

	static private void stamp (BinCapture capture, BinCacheEntry entry, long compilerFrame, int frame) {
		if (entry.shared > compilerFrame || capture.usedFrame == frame) capture.sharedFrame = frame;
		capture.usedFrame = frame;
	}

	static private long bytes (BinCapture[][] styles) {
		long bytes = 0;
		for (BinCapture[] slots : styles) {
			if (slots == null) continue;
			for (BinCapture capture : slots)
				if (capture != null) bytes += capture.bytes();
		}
		return bytes;
	}

	static private int indexOf (BinCapture[] slots, BinCapture capture) {
		for (int i = 0, n = slots.length; i < n; i++)
			if (slots[i] == capture) return i;
		throw new IllegalStateException("Published capture not in the shared bin cache.");
	}

	static private int match (BinCapture[] slots, BinCapture capture) {
		for (int i = 0, n = slots.length; i < n; i++) {
			BinCapture slot = slots[i];
			if (slot != null && slot.matches(capture)) return i;
		}
		return -1;
	}

	static private int leastRecentlyUsed (BinCapture[] slots, int frame) {
		int lru = -1;
		for (int i = 0, n = slots.length; i < n; i++) {
			BinCapture slot = slots[i];
			if (slot == null) return i;
			if (slot.usedFrame != frame && (lru == -1 || slot.usedFrame < slots[lru].usedFrame)) lru = i;
		}
		return lru;
	}

	static class SharedShape {
		final ShapeAttachment shape;
		BinCapture[][] styles = {}, feathers = {};
		int lastUsed;

		SharedShape (ShapeAttachment shape) {
			this.shape = shape;
		}

		BinCapture[] slots (boolean feather, int index) {
			BinCapture[][] styles = feather ? feathers : this.styles;
			if (styles.length <= index) {
				BinCapture[][] grown = new BinCapture[index + 1][];
				System.arraycopy(styles, 0, grown, 0, styles.length);
				if (feather)
					feathers = grown;
				else
					this.styles = grown;
				styles = grown;
			}
			BinCapture[] slots = styles[index];
			if (slots == null) styles[index] = slots = new BinCapture[VECTOR_CACHE_ENTRIES];
			return slots;
		}
	}
}
