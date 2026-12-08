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

import type { Bone } from "../Bone.js";
import type { Skeleton } from "../Skeleton.js";
import type { Slot } from "../Slot.js";
import type { SlotPose } from "../SlotPose.js";
import { type NumberArrayLike, Utils } from "../Utils.js";
import { Attachment } from "./Attachment.js";

/** Base class for an attachment with vertices that are transformed by one or more bones and can be deformed by
 * {@link SlotPose.deform}. */
export abstract class VertexAttachment extends Attachment {
	protected bones: Array<number> | null = null;

	/** The vertex values: first {@link unweightedVertexCount} values are `x,y` pairs for the unweighted vertices, in the slot
	 * bone's coordinate system. The remaining values are `x,y,weight` triplets for each bone affecting each weighted vertex. */
	vertices: NumberArrayLike = [];

	/** The maximum number of world vertex values that can be output by {@link computeWorldVertices} using the `count`
	 * parameter. */
	worldVerticesLength = 0;

	/** The number of weighted vertices, in world vertex values (2 per vertex). Weighted vertices are at the end of
	 * {@link vertices}, stored as influence triplets. */
	weightedVertexCount = 0;

	/** Influence count when all weighted vertices share it, else 0. Derived by {@link setBones}. */
	protected fixedInfluence = 0;

	constructor (name: string) {
		super(name);
	}

	/** Transforms all of the attachment's local {@link vertices} to world coordinates, writing x,y pairs. Equivalent to the
	 * `start`, `count` overload with the full range.
	 * @param worldVertices The output world vertices. Must have a length >= `offset` + {@link worldVerticesLength}.
	 * @param offset The `worldVertices` index to begin writing values. */
	computeWorldVertices (skeleton: Skeleton, slot: Slot, worldVertices: NumberArrayLike, offset: number): void;

	/** Transforms a range of the attachment's local {@link vertices} to world coordinates, writing x,y pairs. If
	 * {@link SlotPose.deform} is not empty, it is used to deform the vertices. To transform all vertices, use the overload
	 * without `start` and `count` instead.
	 *
	 * Passing bones instead of the skeleton transforms the weighted vertices by those bones instead of the skeleton's. Bones with
	 * transforms relative to another space give weighted vertices in that space. Unweighted vertices always use the slot's bone.
	 *
	 * See [World transforms](https://esotericsoftware.com/spine-runtime-skeletons#World-transforms) in the Spine Runtimes Guide.
	 * @param skeletonBones Indexed like {@link Skeleton.bones}.
	 * @param start The index of the first world vertex value to transform. Each vertex has 2 values, x and y.
	 * @param count The number of world vertex values to output. Must be <= {@link worldVerticesLength} - `start`.
	 * @param worldVertices The output world vertices. Must have a length >= `offset` + `count`.
	 * @param offset The `worldVertices` index to begin writing values. */
	computeWorldVertices (skeletonOrBones: Skeleton | Bone[], slot: Slot, start: number, count: number, worldVertices: NumberArrayLike,
		offset: number): void;

	computeWorldVertices (skeletonOrBones: Skeleton | Bone[], slot: Slot, startOrWorldVertices: number | NumberArrayLike,
		countOrOffset: number, worldVertices?: NumberArrayLike, offset?: number): void {
		const skeletonBones = Array.isArray(skeletonOrBones) ? skeletonOrBones : skeletonOrBones.bones;
		if (worldVertices === undefined) {
			this.computeAllWorldVertices(skeletonBones, slot, startOrWorldVertices as NumberArrayLike, countOrOffset);
			return;
		}
		// biome-ignore lint/style/noNonNullAssertion: offset is set when worldVertices is
		this.computeRangeWorldVertices(skeletonBones, slot, startOrWorldVertices as number, countOrOffset, worldVertices, offset!);
	}

	private computeAllWorldVertices (skeletonBones: Bone[], slot: Slot, worldVertices: NumberArrayLike, offset: number) {
		const deformArray = slot.appliedPose.deform;
		const unweighted = this.worldVerticesLength - this.weightedVertexCount;
		let w = offset;
		if (unweighted > 0) {
			this.unweighted(slot, deformArray, worldVertices, offset, 0, unweighted);
			if (this.weightedVertexCount === 0) return;
			w += unweighted;
		}
		const end = offset + this.worldVerticesLength;
		if (deformArray.length === 0) {
			switch (this.fixedInfluence) {
				case 1: this.fixed1(skeletonBones, worldVertices, w, end, 1, unweighted); break;
				case 2: this.fixed2(skeletonBones, worldVertices, w, end, 1, unweighted); break;
				default: this.varied(skeletonBones, worldVertices, w, end, 0, unweighted);
			}
		} else {
			const deform = deformArray;
			switch (this.fixedInfluence) {
				case 1: this.fixedDeform1(skeletonBones, deform, worldVertices, w, end, 1, unweighted, unweighted); break;
				case 2: this.fixedDeform2(skeletonBones, deform, worldVertices, w, end, 1, unweighted, unweighted); break;
				default: this.variedDeform(skeletonBones, deform, worldVertices, w, end, 0, unweighted, unweighted);
			}
		}
	}

	private computeRangeWorldVertices (skeletonBones: Bone[], slot: Slot, start: number, count: number, worldVertices: NumberArrayLike,
		offset: number) {
		const deformArray = slot.appliedPose.deform;
		const unweighted = this.worldVerticesLength - this.weightedVertexCount;
		if (start < unweighted) {
			const n = Math.min(start + count, unweighted);
			this.unweighted(slot, deformArray, worldVertices, offset, start, n);
			count -= n - start;
			if (count === 0) return;
			offset += n - start;
			start = n;
		}
		const vertex = (start - unweighted) >> 1, skip = this.influencesBefore(vertex), v = vertex + skip;
		const end = offset + count, b = unweighted + skip * 3;
		if (deformArray.length === 0) {
			switch (this.fixedInfluence) {
				case 1: this.fixed1(skeletonBones, worldVertices, offset, end, v + 1, b); break;
				case 2: this.fixed2(skeletonBones, worldVertices, offset, end, v + 1, b); break;
				default: this.varied(skeletonBones, worldVertices, offset, end, v, b);
			}
		} else {
			const deform = deformArray;
			const f = unweighted + (skip << 1);
			switch (this.fixedInfluence) {
				case 1: this.fixedDeform1(skeletonBones, deform, worldVertices, offset, end, v + 1, b, f); break;
				case 2: this.fixedDeform2(skeletonBones, deform, worldVertices, offset, end, v + 1, b, f); break;
				default: this.variedDeform(skeletonBones, deform, worldVertices, offset, end, v, b, f);
			}
		}
	}

	/** Transforms weighted vertices without deform, like {@link computeWorldVertices} with bones, but starting at a vertex's
	 * offsets that the caller computed once instead of walking the influences of every vertex before it.
	 * @param bonesOffset The {@link bones} index of the first vertex's influence count.
	 * @param verticesOffset The {@link vertices} index of the first vertex's first influence.
	 * @param count The number of world vertex values to output. */
	computeWeightedVertices (skeletonBones: Bone[], bonesOffset: number, verticesOffset: number, count: number,
		worldVertices: NumberArrayLike, offset: number) {
		const end = offset + count;
		switch (this.fixedInfluence) {
			case 1: this.fixed1(skeletonBones, worldVertices, offset, end, bonesOffset + 1, verticesOffset); break;
			case 2: this.fixed2(skeletonBones, worldVertices, offset, end, bonesOffset + 1, verticesOffset); break;
			default: this.varied(skeletonBones, worldVertices, offset, end, bonesOffset, verticesOffset);
		}
	}

	private unweighted (slot: Slot, deformArray: NumberArrayLike, worldVertices: NumberArrayLike, w: number, v: number, n: number) {
		const source = deformArray.length > 0 ? deformArray : this.vertices; // x,y transformed by slot bone, deform absolute.
		const bone = slot.bone.appliedPose;
		const x = bone.worldX, y = bone.worldY;
		const a = bone.a, b = bone.b, c = bone.c, d = bone.d;
		for (; v < n; v += 2, w += 2) {
			const vx = source[v], vy = source[v + 1];
			worldVertices[w] = vx * a + vy * b + x;
			worldVertices[w + 1] = vx * c + vy * d + y;
		}
	}

	private fixed1 (skeletonBones: Bone[], worldVertices: NumberArrayLike, w: number, end: number, v: number, b: number) {
		const vertices = this.vertices;
		// biome-ignore lint/style/noNonNullAssertion: only called for weighted vertices
		const bones = this.bones!;
		for (; w < end; w += 2, v += 2, b += 3) {
			const bone = skeletonBones[bones[v]].appliedPose;
			const vx = vertices[b], vy = vertices[b + 1], weight = vertices[b + 2];
			worldVertices[w] = (vx * bone.a + vy * bone.b + bone.worldX) * weight;
			worldVertices[w + 1] = (vx * bone.c + vy * bone.d + bone.worldY) * weight;
		}
	}

	private fixedDeform1 (skeletonBones: Bone[], deform: NumberArrayLike, worldVertices: NumberArrayLike, w: number, end: number, v: number,
		b: number, f: number) {
		const vertices = this.vertices;
		// biome-ignore lint/style/noNonNullAssertion: only called for weighted vertices
		const bones = this.bones!;
		for (; w < end; w += 2, v += 2, b += 3, f += 2) {
			const bone = skeletonBones[bones[v]].appliedPose;
			const vx = vertices[b] + deform[f], vy = vertices[b + 1] + deform[f + 1], weight = vertices[b + 2];
			worldVertices[w] = (vx * bone.a + vy * bone.b + bone.worldX) * weight;
			worldVertices[w + 1] = (vx * bone.c + vy * bone.d + bone.worldY) * weight;
		}
	}

	private fixed2 (skeletonBones: Bone[], worldVertices: NumberArrayLike, w: number, end: number, v: number, b: number) {
		const vertices = this.vertices;
		// biome-ignore lint/style/noNonNullAssertion: only called for weighted vertices
		const bones = this.bones!;
		for (; w < end; w += 2, v += 3, b += 6) {
			const bone1 = skeletonBones[bones[v]].appliedPose, bone2 = skeletonBones[bones[v + 1]].appliedPose;
			const vx1 = vertices[b], vy1 = vertices[b + 1], weight1 = vertices[b + 2];
			const vx2 = vertices[b + 3], vy2 = vertices[b + 4], weight2 = vertices[b + 5];
			worldVertices[w] = (vx1 * bone1.a + vy1 * bone1.b + bone1.worldX) * weight1
				+ (vx2 * bone2.a + vy2 * bone2.b + bone2.worldX) * weight2;
			worldVertices[w + 1] = (vx1 * bone1.c + vy1 * bone1.d + bone1.worldY) * weight1
				+ (vx2 * bone2.c + vy2 * bone2.d + bone2.worldY) * weight2;
		}
	}

	private fixedDeform2 (skeletonBones: Bone[], deform: NumberArrayLike, worldVertices: NumberArrayLike, w: number, end: number, v: number,
		b: number, f: number) {
		const vertices = this.vertices;
		// biome-ignore lint/style/noNonNullAssertion: only called for weighted vertices
		const bones = this.bones!;
		for (; w < end; w += 2, v += 3, b += 6, f += 4) {
			const bone1 = skeletonBones[bones[v]].appliedPose, bone2 = skeletonBones[bones[v + 1]].appliedPose;
			const vx1 = vertices[b] + deform[f], vy1 = vertices[b + 1] + deform[f + 1], weight1 = vertices[b + 2];
			const vx2 = vertices[b + 3] + deform[f + 2], vy2 = vertices[b + 4] + deform[f + 3], weight2 = vertices[b + 5];
			worldVertices[w] = (vx1 * bone1.a + vy1 * bone1.b + bone1.worldX) * weight1
				+ (vx2 * bone2.a + vy2 * bone2.b + bone2.worldX) * weight2;
			worldVertices[w + 1] = (vx1 * bone1.c + vy1 * bone1.d + bone1.worldY) * weight1
				+ (vx2 * bone2.c + vy2 * bone2.d + bone2.worldY) * weight2;
		}
	}

	private varied (skeletonBones: Bone[], worldVertices: NumberArrayLike, w: number, end: number, v: number, b: number) {
		const vertices = this.vertices;
		// biome-ignore lint/style/noNonNullAssertion: only called for weighted vertices
		const bones = this.bones!;
		for (; w < end; w += 2) {
			let wx: number, wy: number;
			const n = bones[v++];
			switch (n) {
				case 1: {
					const bone = skeletonBones[bones[v++]].appliedPose;
					const vx = vertices[b], vy = vertices[b + 1], weight = vertices[b + 2];
					b += 3;
					wx = (vx * bone.a + vy * bone.b + bone.worldX) * weight;
					wy = (vx * bone.c + vy * bone.d + bone.worldY) * weight;
					break;
				}
				case 2: {
					const bone1 = skeletonBones[bones[v]].appliedPose, bone2 = skeletonBones[bones[v + 1]].appliedPose;
					v += 2;
					const vx1 = vertices[b], vy1 = vertices[b + 1], weight1 = vertices[b + 2];
					const vx2 = vertices[b + 3], vy2 = vertices[b + 4], weight2 = vertices[b + 5];
					b += 6;
					wx = (vx1 * bone1.a + vy1 * bone1.b + bone1.worldX) * weight1
						+ (vx2 * bone2.a + vy2 * bone2.b + bone2.worldX) * weight2;
					wy = (vx1 * bone1.c + vy1 * bone1.d + bone1.worldY) * weight1
						+ (vx2 * bone2.c + vy2 * bone2.d + bone2.worldY) * weight2;
					break;
				}
				default: {
					wx = 0;
					wy = 0;
					for (const nn = v + n; v < nn; v++, b += 3) {
						const bone = skeletonBones[bones[v]].appliedPose;
						const vx = vertices[b], vy = vertices[b + 1], weight = vertices[b + 2];
						wx += (vx * bone.a + vy * bone.b + bone.worldX) * weight;
						wy += (vx * bone.c + vy * bone.d + bone.worldY) * weight;
					}
				}
			}
			worldVertices[w] = wx;
			worldVertices[w + 1] = wy;
		}
	}

	private variedDeform (skeletonBones: Bone[], deform: NumberArrayLike, worldVertices: NumberArrayLike, w: number, end: number, v: number,
		b: number, f: number) {
		const vertices = this.vertices;
		// biome-ignore lint/style/noNonNullAssertion: only called for weighted vertices
		const bones = this.bones!;
		for (; w < end; w += 2) {
			let wx: number, wy: number;
			const n = bones[v++];
			switch (n) {
				case 1: {
					const bone = skeletonBones[bones[v++]].appliedPose;
					const vx = vertices[b] + deform[f], vy = vertices[b + 1] + deform[f + 1], weight = vertices[b + 2];
					b += 3;
					f += 2;
					wx = (vx * bone.a + vy * bone.b + bone.worldX) * weight;
					wy = (vx * bone.c + vy * bone.d + bone.worldY) * weight;
					break;
				}
				case 2: {
					const bone1 = skeletonBones[bones[v]].appliedPose, bone2 = skeletonBones[bones[v + 1]].appliedPose;
					v += 2;
					const vx1 = vertices[b] + deform[f], vy1 = vertices[b + 1] + deform[f + 1], weight1 = vertices[b + 2];
					const vx2 = vertices[b + 3] + deform[f + 2], vy2 = vertices[b + 4] + deform[f + 3], weight2 = vertices[b + 5];
					b += 6;
					f += 4;
					wx = (vx1 * bone1.a + vy1 * bone1.b + bone1.worldX) * weight1
						+ (vx2 * bone2.a + vy2 * bone2.b + bone2.worldX) * weight2;
					wy = (vx1 * bone1.c + vy1 * bone1.d + bone1.worldY) * weight1
						+ (vx2 * bone2.c + vy2 * bone2.d + bone2.worldY) * weight2;
					break;
				}
				default: {
					wx = 0;
					wy = 0;
					for (const nn = v + n; v < nn; v++, b += 3, f += 2) {
						const bone = skeletonBones[bones[v]].appliedPose;
						const vx = vertices[b] + deform[f], vy = vertices[b + 1] + deform[f + 1], weight = vertices[b + 2];
						wx += (vx * bone.a + vy * bone.b + bone.worldX) * weight;
						wy += (vx * bone.c + vy * bone.d + bone.worldY) * weight;
					}
				}
			}
			worldVertices[w] = wx;
			worldVertices[w + 1] = wy;
		}
	}

	private influencesBefore (vertex: number): number {
		if (this.fixedInfluence !== 0) return vertex * this.fixedInfluence;
		// biome-ignore lint/style/noNonNullAssertion: only called for weighted vertices
		const bones = this.bones!;
		let skip = 0;
		for (let v = 0; vertex > 0; vertex--) {
			const n = bones[v];
			v += n + 1;
			skip += n;
		}
		return skip;
	}

	/** The bones that affect weighted vertices, or null when {@link weightedVertexCount} is zero. The entries are, for each
	 * weighted vertex, the number of bones affecting the vertex followed by that many bone indices, which is
	 * {@link Skeleton.bones} index. If the entries are changed in place, call {@link setBones} to update derived state. */
	getBones (): Array<number> | null {
		return this.bones;
	}

	/** @param bones Null if this attachment has no weighted vertices. */
	setBones (bones: Array<number> | null) {
		this.bones = bones;
		let influenceCount = 0;
		if (bones != null && bones.length > 0 && bones[0] > 0) {
			influenceCount = bones[0];
			for (let i = 0, n = bones.length; i < n; i += influenceCount + 1) {
				if (bones[i] !== influenceCount) {
					influenceCount = 0;
					break;
				}
			}
		}
		this.fixedInfluence = influenceCount;
	}

	/** The number of unweighted vertices, in world vertex values (2 per vertex): the x,y pairs at the start of
	 * {@link vertices}. */
	get unweightedVertexCount (): number {
		return this.worldVerticesLength - this.weightedVertexCount;
	}

	/** The number of {@link SlotPose.deform} values {@link vertices} requires. */
	get deformLength (): number {
		const unweighted = this.worldVerticesLength - this.weightedVertexCount;
		return unweighted + (this.vertices.length - unweighted) / 3 * 2;
	}

	/** Copies this attachment's properties to an attachment. Does not copy id (generated) or name (set on construction). **/
	copyTo (attachment: VertexAttachment) {
		this.copyAttachmentTo(attachment);

		if (this.bones != null) {
			attachment.bones = [];
			Utils.arrayCopy(this.bones, 0, attachment.bones, 0, this.bones.length);
		}
		if (this.vertices != null) {
			attachment.vertices = Utils.newFloatArray(this.vertices.length);
			Utils.arrayCopy(this.vertices, 0, attachment.vertices, 0, this.vertices.length);
		}
		attachment.worldVerticesLength = this.worldVerticesLength;
		attachment.weightedVertexCount = this.weightedVertexCount;
		attachment.fixedInfluence = this.fixedInfluence;
	}
}
