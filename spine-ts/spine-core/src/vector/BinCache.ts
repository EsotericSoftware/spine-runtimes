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

import type { Metrics } from "../render/Metrics.js";
import type { RenderCompiler } from "../render/RenderCompiler.js";
import { RenderSettings } from "../render/RenderSettings.js";
import type { BinCacheEntry } from "./BinCacheEntry.js";
import { BinCapture } from "./BinCapture.js";
import type { ShapeAttachment } from "./ShapeAttachment.js";
import type { CacheEntries, ShapeCompiler } from "./ShapeCompiler.js";

const COMPILER_FREE = 16, SHARED_FREE = 64;

/** Shares bin cache captures between {@link RenderCompiler}s that plan concurrently, so a crowd's shapes are binned once for
 * every compiler. A capture made on frame N replays on every compiler from frame N+1.
 *
 * Each frame, call {@link RenderCompiler.beginFrame} on every compiler, plan with the compilers for every view, then call
 * {@link merge} once before any compiler begins the next frame. Construct compilers with this bin cache, {@link merge},
 * {@link clear}, {@link remove}, and {@link getBytes} run on the owner thread while none of its compilers are planning. The host
 * must synchronize the compilers' threads with the owner thread before and after planning, so each sees the other's writes. */
export class BinCache {
	/** @internal */
	readonly shapes = new Map<ShapeAttachment, SharedShape>();
	/** @internal */
	readonly compilers: ShapeCompiler[] = [];
	private readonly free: BinCapture[] = [];
	/** @internal */
	mergeFrame = -2147483648;
	private evictFrame = 0;
	/** @internal */
	replacements = 0;
	/** @internal */
	sightings = 0;
	/** @internal */
	evictions = 0;

	/** @internal */
	add (compiler: ShapeCompiler) {
		this.compilers.push(compiler);
		compiler.binCache = this;
	}

	/** Unregisters a compiler, dropping its bin caches. Does nothing for a compiler without GPU shapes, which never registers. */
	remove (compiler: RenderCompiler) {
		const metrics = compiler.getMetrics(); // Its vector compiler shares them.
		const compilers = this.compilers;
		for (let i = 0, n = compilers.length; i < n; i++) {
			const vector = compilers[i];
			if (vector.metrics !== metrics) continue;
			compilers.splice(i, 1);
			vector.binCache = null;
			vector.clear();
			return;
		}
	}

	/** Publishes what the compilers captured in the frame and evicts idle shapes. Call once per frame, also for frames without
	 * plans, after the frame's last plan and before any compiler begins the next frame.
	 * @throws Error When the compilers began different frames or a compiler planned after the frame's merge, then nothing is
	 *         merged. */
	merge () {
		const compilers = this.compilers;
		const n = compilers.length;
		let frame = 0, pending = false;
		for (let i = 0; i < n; i++) {
			const compiler = compilers[i];
			if (compiler.touched.length === 0) continue;
			if (compiler.mergedFrame === compiler.frameId)
				throw new Error("A compiler planned after the frame's merge: merge once, after the frame's last plan.");
			if (!pending) {
				frame = compiler.frameId;
				pending = true;
			} else if (compiler.frameId !== frame)
				throw new Error(`Compilers sharing a bin cache began different frames: ${frame}, ${compiler.frameId}`);
		}
		if (!pending) { // Nothing used: idle shapes still evict on the frame cadence.
			if (n === 0) return;
			frame = compilers[0].frameId;
			for (let i = 1; i < n; i++)
				frame = Math.max(frame, compilers[i].frameId);
		}

		// Stamps every shared capture used this frame first, so no insertion replaces one.
		for (let i = 0; i < n; i++) {
			const compiler = compilers[i];
			const touched = compiler.touched;
			for (let t = 0, tn = touched.length; t < tn; t++) {
				const caches = touched[t];
				let sharedShape = this.shapes.get(caches.shape);
				if (sharedShape == null) {
					sharedShape = new SharedShape(caches.shape);
					this.shapes.set(caches.shape, sharedShape);
				}
				caches.sharedShape = sharedShape;
				sharedShape.lastUsed = frame;
				this.stamp(compiler, caches.styles, sharedShape, false, frame);
				this.stamp(compiler, caches.feathers, sharedShape, true, frame);
			}
		}
		for (let i = 0; i < n; i++) {
			const compiler = compilers[i];
			compiler.mergedFrame = compiler.frameId; // Idle compilers too: planning after the merge throws at the next.
			const touched = compiler.touched;
			if (touched.length === 0) continue;
			for (let t = 0, tn = touched.length; t < tn; t++) {
				const caches = touched[t];
				caches.touched = false;
				// biome-ignore lint/style/noNonNullAssertion: set by the stamping pass.
				const sharedShape = caches.sharedShape!;
				this.publish(compiler, caches.styles, sharedShape, false, frame);
				this.publish(compiler, caches.feathers, sharedShape, true, frame);
			}
			touched.length = 0;
		}
		this.mergeFrame = frame;
		if (frame - this.evictFrame > RenderSettings.EVICT_IDLE_FRAMES) {
			this.evictFrame = frame;
			this.evict(frame);
		}
		const free = this.free;
		for (let i = 0; i < n; i++) {
			const compilerFree = compilers[i].freeCaptures;
			while (compilerFree.length < COMPILER_FREE && free.length > 0)
				compilerFree.push(free.pop() as BinCapture);
		}
	}

	private stamp (compiler: ShapeCompiler, styles: CacheEntries[], sharedShape: SharedShape, feather: boolean,
		frame: number) {
		const compilerFrame = compiler.cacheFrame;
		for (let i = 0, n = styles.length; i < n; i++) {
			const entries = styles[i];
			if (entries == null) continue;
			const slots = sharedShape.slots(feather, i);
			for (const entry of entries) {
				if (entry == null) break;
				if (entry.used <= compilerFrame) continue;
				const capture = entry.capture;
				const slot = capture.published ? BinCache.indexOf(slots, capture) : BinCache.match(slots, capture);
				if (slot === -1) continue;
				// biome-ignore lint/style/noNonNullAssertion: a matched slot holds a capture.
				BinCache.stampCapture(slots[slot]!, entry, compilerFrame, frame);
				entry.stamped = true;
			}
		}
	}

	private publish (compiler: ShapeCompiler, styles: CacheEntries[], sharedShape: SharedShape, feather: boolean,
		frame: number) {
		const compilerFrame = compiler.cacheFrame;
		for (let i = 0, n = styles.length; i < n; i++) {
			const entries = styles[i];
			if (entries == null) continue;
			const slots = sharedShape.slots(feather, i);
			for (const entry of entries) {
				if (entry == null) break;
				const stamped = entry.stamped;
				entry.stamped = false;
				let capture = entry.capture;
				if (capture.published) continue;
				const used = entry.used > compilerFrame;
				if (!used && !capture.valid) continue;
				let slot = BinCache.match(slots, capture);
				if (slot !== -1) {
					// biome-ignore lint/style/noNonNullAssertion: a matched slot holds a capture.
					const match = slots[slot]!;
					if (match.valid) { // First wins.
						entry.adopt(match);
						this.freeCapture(capture);
					} else if (capture.valid) {
						capture.usedFrame = match.usedFrame;
						capture.sharedFrame = match.sharedFrame;
						capture.published = true;
						slots[slot] = capture;
						this.freeCapture(match);
					} else if (entry.failed && !entry.failedTransient) //
						match.failedFloats = Math.max(match.failedFloats, entry.failedFloats);
				} else {
					slot = BinCache.leastRecentlyUsed(slots, frame);
					if (slot === -1) continue;
					const replaced = slots[slot];
					if (replaced != null) this.replace(sharedShape.shape, feather, i, replaced);
					if (!capture.valid) { // A sighting: publish a copy, the entry keeps its capture to capture into.
						const copy = this.obtain();
						copy.identity(capture.key, capture.rotated, capture.tolerance, capture.toleranceCount);
						if (entry.failed && !entry.failedTransient) copy.failedFloats = entry.failedFloats;
						capture = copy;
						this.sightings++;
					}
					capture.published = true;
					slots[slot] = capture;
				}
				// biome-ignore lint/style/noNonNullAssertion: the slot was just filled.
				if (used && !stamped) BinCache.stampCapture(slots[slot]!, entry, compilerFrame, frame);
			}
		}
	}

	private replace (shape: ShapeAttachment, feather: boolean, index: number, replaced: BinCapture) {
		if (replaced.valid) { // Sightings are copies no entry references.
			const compilers = this.compilers;
			for (let i = 0, n = compilers.length; i < n; i++) {
				const caches = compilers[i].caches.get(shape);
				if (caches == null) continue;
				const styles = feather ? caches.feathers : caches.styles;
				const entries = index < styles.length ? styles[index] : null;
				if (entries == null) continue;
				for (const entry of entries) {
					if (entry == null) break;
					if (entry.capture !== replaced) continue;
					entry.adopt(this.obtain());
					entry.used = 0;
					entry.shared = 0;
				}
			}
			this.replacements++;
		}
		this.freeCapture(replaced);
	}

	private evict (frame: number) {
		const compilers = this.compilers;
		const n = compilers.length;
		for (const [shape, sharedShape] of this.shapes) {
			if (frame - sharedShape.lastUsed <= RenderSettings.EVICT_IDLE_FRAMES) continue;
			for (let i = 0; i < n; i++) {
				const map = compilers[i].caches, caches = map.get(shape);
				if (caches != null) {
					map.delete(shape);
					this.freePrivate(caches.styles);
					this.freePrivate(caches.feathers);
				}
			}
			this.freeAll(sharedShape.styles);
			this.freeAll(sharedShape.feathers);
			this.shapes.delete(shape);
			this.evictions++;
		}
	}

	private freePrivate (styles: CacheEntries[]) {
		for (const entries of styles) {
			if (entries == null) continue;
			for (const entry of entries) {
				if (entry == null) break;
				if (!entry.capture.published) this.freeCapture(entry.capture);
			}
		}
	}

	private freeAll (styles: Slots[]) {
		for (const slots of styles) {
			if (slots == null) continue;
			for (const capture of slots)
				if (capture != null) this.freeCapture(capture);
		}
	}

	private obtain (): BinCapture {
		return this.free.length > 0 ? this.free.pop() as BinCapture : new BinCapture();
	}

	private freeCapture (capture: BinCapture) {
		if (this.free.length >= SHARED_FREE) return;
		capture.reset();
		this.free.push(capture);
	}

	/** Drops every capture and the bin caches of every compiler sharing the shared bin cache. */
	clear () {
		const compilers = this.compilers;
		for (let i = 0, n = compilers.length; i < n; i++)
			compilers[i].clear();
		this.shapes.clear();
		this.free.length = 0;
	}

	/** Bytes of the published captures. Private captures are counted per compiler by {@link Metrics.cacheBytes}. */
	getBytes (): number {
		let bytes = 0;
		for (const sharedShape of this.shapes.values())
			bytes += BinCache.bytes(sharedShape.styles) + BinCache.bytes(sharedShape.feathers);
		return bytes;
	}

	private static stampCapture (capture: BinCapture, entry: BinCacheEntry, compilerFrame: number, frame: number) {
		if (entry.shared > compilerFrame || capture.usedFrame === frame) capture.sharedFrame = frame;
		capture.usedFrame = frame;
	}

	private static bytes (styles: Slots[]): number {
		let bytes = 0;
		for (const slots of styles) {
			if (slots == null) continue;
			for (const capture of slots)
				if (capture != null) bytes += capture.bytes();
		}
		return bytes;
	}

	private static indexOf (slots: (BinCapture | null)[], capture: BinCapture): number {
		for (let i = 0, n = slots.length; i < n; i++)
			if (slots[i] === capture) return i;
		throw new Error("Published capture not in the shared bin cache.");
	}

	private static match (slots: (BinCapture | null)[], capture: BinCapture): number {
		for (let i = 0, n = slots.length; i < n; i++) {
			const slot = slots[i];
			if (slot?.matchesCapture(capture)) return i;
		}
		return -1;
	}

	private static leastRecentlyUsed (slots: (BinCapture | null)[], frame: number): number {
		let lru = -1;
		for (let i = 0, n = slots.length; i < n; i++) {
			const slot = slots[i];
			if (slot == null) return i;
			// biome-ignore lint/style/noNonNullAssertion: lru indexes a filled slot.
			if (slot.usedFrame !== frame && (lru === -1 || slot.usedFrame < slots[lru]!.usedFrame)) lru = i;
		}
		return lru;
	}
}

/** A style's capture slots, null until the style is used. */
type Slots = (BinCapture | null)[] | null;

/** @internal */
export class SharedShape {
	readonly shape: ShapeAttachment;
	styles: Slots[] = [];
	feathers: Slots[] = [];
	lastUsed = 0;

	constructor (shape: ShapeAttachment) {
		this.shape = shape;
	}

	slots (feather: boolean, index: number): (BinCapture | null)[] {
		const styles = feather ? this.feathers : this.styles;
		while (styles.length <= index)
			styles.push(null);
		let slots = styles[index];
		if (slots == null) styles[index] = slots = new Array<BinCapture | null>(RenderSettings.VECTOR_CACHE_ENTRIES).fill(null);
		return slots;
	}
}
