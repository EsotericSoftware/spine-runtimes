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

import type { SlotPose } from "../SlotPose.js";
import type { TextureRegion } from "../Texture.js";
import { type NumberArrayLike, Utils } from "../Utils.js";
import type { HasSequence } from "./HasSequence.js";
import { MeshAttachment } from "./MeshAttachment.js";
import { RegionAttachment } from "./RegionAttachment.js";

/** Holds texture regions, UVs, and vertex offsets for rendering a region or mesh attachment. {@link regions Regions} must be
 * populated and {@link update} called before use. */
export class Sequence {
	private static _nextID = 0;

	id = Sequence.nextID();

	/** The list of texture regions this sequence will display. */
	regions: Array<TextureRegion | null>;

	readonly pathSuffix: boolean;
	uvs?: NumberArrayLike[];

	offsets?: NumberArrayLike[];

	/** The starting number for the numeric {@link getPath | path} suffix. */
	start = 0;

	/** The minimum number of digits in the numeric {@link getPath | path} suffix, for zero padding. 0 for no zero
	 * padding. */
	digits = 0;

	/** The {@link regions} index of the region to show for the setup pose. */
	setupIndex = 0;

	/** @param count The number of texture regions this sequence will display.
	 * @param pathSuffix If true, the {@link getPath | path} has a numeric suffix. If false, all regions will use the
	 * same path, so `count` should be 1. */
	constructor (count: number, pathSuffix: boolean) {
		this.regions = new Array<TextureRegion>(count);
		this.pathSuffix = pathSuffix;
	}

	/** Returns a copy of this sequence. */
	copy (): Sequence {
		const regionCount = this.regions.length;
		const copy = new Sequence(regionCount, this.pathSuffix);
		Utils.arrayCopy(this.regions, 0, copy.regions, 0, regionCount);

		copy.start = this.start;
		copy.digits = this.digits;
		copy.setupIndex = this.setupIndex;

		if (this.uvs != null) {
			copy.uvs = [];
			for (let i = 0; i < regionCount; i++) {
				const uvs = this.uvs[i];
				copy.uvs[i] = Utils.newFloatArray(uvs.length);
				Utils.arrayCopy(uvs, 0, copy.uvs[i], 0, uvs.length);
			}
		}
		if (this.offsets != null) {
			copy.offsets = [];
			for (let i = 0; i < regionCount; i++) {
				const offsets = this.offsets[i];
				copy.offsets[i] = Utils.newFloatArray(offsets.length);
				Utils.arrayCopy(offsets, 0, copy.offsets[i], 0, offsets.length);
			}
		}
		return copy;
	}

	/** Computes UVs and offsets for the specified attachment. Must be called if the regions or attachment properties are
	  * changed. */
	public update (attachment: HasSequence) {
		const regionCount = this.regions.length;
		if (attachment instanceof RegionAttachment) {
			this.uvs = [];
			this.offsets = [];
			for (let i = 0; i < regionCount; i++) {
				this.uvs[i] = Utils.newFloatArray(8);
				this.offsets[i] = Utils.newFloatArray(8);
				RegionAttachment.computeUVs(this.regions[i], attachment.x, attachment.y, attachment.scaleX, attachment.scaleY, attachment.rotation,
					attachment.width, attachment.height, this.offsets[i], this.uvs[i]);
			}
		} else if (attachment instanceof MeshAttachment) {
			const regionUVs = attachment.regionUVs;
			this.uvs = [];
			this.offsets = undefined;
			for (let i = 0; i < regionCount; i++) {
				this.uvs[i] = Utils.newFloatArray(regionUVs.length);
				MeshAttachment.computeUVs(this.regions[i], regionUVs, this.uvs[i]);
			}
		}
	}

	/** Returns the {@link regions} index for the {@link SlotPose.getSequenceIndex}. */
	resolveIndex (pose: SlotPose): number {
		let index = pose.sequenceIndex;
		if (index === -1) index = this.setupIndex;
		if (index >= this.regions.length) index = this.regions.length - 1;
		return index;
	}

	/** Returns the {@link regions} index to display for the specified time and mode.
	 * @param index The sequence index of the frame before `time`.
	 * @param beforeTime The time of the frame before `time`.
	 * @param delay Seconds between sequence frames. */
	indexAt (time: number, mode: SequenceMode, index: number, beforeTime: number, delay: number): number {
		if (mode === SequenceMode.hold) return index;
		const count = this.regions.length;
		index = (index + (time - beforeTime) / delay + 0.0001) | 0; // Truncates the sum.
		switch (mode) {
			case SequenceMode.once: index = Math.min(count - 1, index); break;
			case SequenceMode.loop: index %= count; break;
			case SequenceMode.pingpong: {
				const n = (count << 1) - 2;
				index = n === 0 ? 0 : index % n;
				if (index >= count) index = n - index;
				break;
			}
			case SequenceMode.onceReverse: index = Math.max(count - 1 - index, 0); break;
			case SequenceMode.loopReverse: index = count - 1 - (index % count); break;
			case SequenceMode.pingpongReverse: {
				const n = (count << 1) - 2;
				index = n === 0 ? 0 : (index + count - 1) % n;
				if (index >= count) index = n - index;
			}
		}
		return index;
	}

	/** Returns the texture region from {@link regions} for the specified index. */
	getRegion (index: number): TextureRegion | null {
		return this.regions[index];
	}

	/** Returns the UVs for the specified index. {@link regions Regions} must be populated and {@link update} called
	  * before calling this method. */
	getUVs (index: number): Float32Array {
		// biome-ignore lint/style/noNonNullAssertion: uvs are always defined after updateSequence
		return this.uvs![index] as Float32Array;
	}

	/** Returns vertex offsets from the center of a {@link RegionAttachment}. Invalid to call for a {@link MeshAttachment}. */
	getOffsets (index: number): NumberArrayLike {
		// biome-ignore lint/style/noNonNullAssertion: offsets are always defined after updateSequence for a region
		return this.offsets![index];
	}

	/** Returns true if the {@link getPath | path} has a numeric suffix. */
	hasPathSuffix (): boolean {
		return this.pathSuffix;
	}

	/** Returns the specified base path with an optional numeric suffix for the specified index. */
	getPath (basePath: string, index: number): string {
		if (!this.pathSuffix) return basePath;
		let result = basePath;
		const frame = (this.start + index).toString();
		for (let i = this.digits - frame.length; i > 0; i--)
			result += "0";
		result += frame;
		return result;
	}

	private static nextID (): number {
		return Sequence._nextID++;
	}
}

/** Controls how {@link Sequence.regions} are displayed over time. */
export enum SequenceMode {
	hold = 0,
	once = 1,
	loop = 2,
	pingpong = 3,
	onceReverse = 4,
	loopReverse = 5,
	pingpongReverse = 6
}

export const SequenceModeValues = [
	SequenceMode.hold,
	SequenceMode.once,
	SequenceMode.loop,
	SequenceMode.pingpong,
	SequenceMode.onceReverse,
	SequenceMode.loopReverse,
	SequenceMode.pingpongReverse
];
