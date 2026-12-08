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

import type { Attachment } from "./attachments/Attachment.js";
import { MeshAttachment } from "./attachments/MeshAttachment.js";
import type { VertexAttachment } from "./attachments/VertexAttachment.js";
import type { BonePose } from "./BonePose.js";
import type { Skeleton } from "./Skeleton.js";
import type { Slider } from "./Slider.js";
import type { Slot } from "./Slot.js";
import type { SlotData } from "./SlotData.js";
import type { TransformConstraint } from "./TransformConstraint.js";
import type { NumberArrayLike } from "./Utils.js";
import { ShapeAttachment } from "./vector/ShapeAttachment.js";

/** A world transform read from 3 vertices of a vertex attachment, used instead of a bone as the source of a
 * {@link TransformConstraint} or {@link Slider}. The position is the weighted sum of the vertices. The rotation, scale, and
 * shear map the {@link reference} edges to the vertices' current world edges. */
export class VertexSource {
	/** The slot whose attachment provides the vertices. */
	readonly slot: SlotData;

	private _attachment: VertexAttachment;

	/** The indices of the 3 vertices. Call {@link update} after changing. */
	readonly vertices: number[] = [0, 0, 0];

	/** The weight of the first vertex for the position. */
	weight1 = 0;

	/** The weight of the second vertex for the position. The third vertex has the remaining weight. */
	weight2 = 0;

	/** The edges from the first vertex to the second and third that give the slot bone's transform, in its coordinate system:
	 * `x1, y1, x2, y2`. Set with {@link setReference}. */
	readonly reference: number[] = [0, 0, 0, 0];

	/** The inverse of the reference edges, derived by {@link setReference}.
	 * @internal */
	ia = 0;
	/** @internal */
	ib = 0;
	/** @internal */
	ic = 0;
	/** @internal */
	id = 0;

	/** Per vertex: the bones index of its influence count (-1 when unweighted), its vertices index, and its deform index. */
	private readonly offsets: number[] = [0, 0, 0, 0, 0, 0, 0, 0, 0];

	constructor (slot: SlotData, attachment: VertexAttachment) {
		if (slot == null) throw new Error("slot cannot be null.");
		if (attachment == null) throw new Error("attachment cannot be null.");
		this.slot = slot;
		this._attachment = attachment;
	}

	/** Sets `out`'s world transform from the vertices, validating the bones read. Returns false when the slot's applied
	 * attachment doesn't {@link matches | match}.
	 * @param world Scratch for 6 floats. */
	worldTransform (skeleton: Skeleton, slot: Slot, out: BonePose, world: NumberArrayLike): boolean {
		const applied = slot.appliedPose.attachment;
		if (!this.matches(applied)) return false;
		const attachment = applied as VertexAttachment;
		const slotBone = slot.bone.appliedPose;
		slotBone.validateWorldTransform(skeleton);
		const deform = this.deform(slot, attachment);
		this.vertex(skeleton, attachment, slotBone, deform, 0, world);
		this.vertex(skeleton, attachment, slotBone, deform, 1, world);
		this.vertex(skeleton, attachment, slotBone, deform, 2, world);
		const x1 = world[0], y1 = world[1], x2 = world[2], y2 = world[3], x3 = world[4], y3 = world[5];
		const e1x = x2 - x1, e1y = y2 - y1, e2x = x3 - x1, e2y = y3 - y1;
		out.a = e1x * this.ia + e2x * this.ic;
		out.b = e1x * this.ib + e2x * this.id;
		out.c = e1y * this.ia + e2y * this.ic;
		out.d = e1y * this.ib + e2y * this.id;
		const weight3 = 1 - this.weight1 - this.weight2;
		out.worldX = x1 * this.weight1 + x2 * this.weight2 + x3 * weight3;
		out.worldY = y1 * this.weight1 + y2 * this.weight2 + y3 * weight3;
		return true;
	}

	private vertex (skeleton: Skeleton, attachment: VertexAttachment, slotBone: BonePose, deformArray: number[], i: number,
		world: NumberArrayLike) {
		const offsets = this.offsets, o = i * 3, w = i << 1;
		let b = offsets[o], v = offsets[o + 1];
		const vertices = attachment.vertices;
		if (b === -1) {
			const source = deformArray.length > 0 ? deformArray : vertices; // Deform is absolute.
			const x = source[v], y = source[v + 1];
			world[w] = x * slotBone.a + y * slotBone.b + slotBone.worldX;
			world[w + 1] = x * slotBone.c + y * slotBone.d + slotBone.worldY;
			return;
		}
		const skeletonBones = skeleton.bones;
		// biome-ignore lint/style/noNonNullAssertion: only reached for weighted vertices
		const bones = attachment.getBones()!;
		const deform = deformArray.length > 0 ? deformArray : null;
		let wx = 0, wy = 0;
		const n = bones[b++];
		for (let f = offsets[o + 2], end = b + n; b < end; b++, v += 3, f += 2) {
			const bone = skeletonBones[bones[b]].appliedPose;
			bone.validateWorldTransform(skeleton);
			let vx = vertices[v], vy = vertices[v + 1];
			const weight = vertices[v + 2];
			if (deform != null) {
				vx += deform[f];
				vy += deform[f + 1];
			}
			wx += (vx * bone.a + vy * bone.b + bone.worldX) * weight;
			wy += (vx * bone.c + vy * bone.d + bone.worldY) * weight;
		}
		world[w] = wx;
		world[w + 1] = wy;
	}

	/** Returns the deform for the vertices, empty for none. */
	protected deform (slot: Slot, attachment: VertexAttachment): number[] {
		return slot.appliedPose.deform;
	}

	/** Returns true if the attachment is the {@link attachment} or a linked mesh or shape of it. */
	matches (attachment: Attachment | null): boolean {
		if (attachment === this._attachment) return true;
		if (attachment instanceof MeshAttachment) return attachment.getSourceMesh() === this._attachment;
		if (attachment instanceof ShapeAttachment) return attachment.getSourceShape() === this._attachment;
		return false;
	}

	/** Computes derived data. Call after changing the attachment, the {@link vertices}, or the attachment's vertices or bones. */
	update () {
		const attachment = this._attachment, vertices = this.vertices, offsets = this.offsets;
		const unweighted = attachment.unweightedVertexCount >> 1, count = attachment.worldVerticesLength >> 1;
		const bones = attachment.getBones();
		for (let i = 0, o = 0; i < 3; i++, o += 3) {
			const vertex = vertices[i];
			if (vertex < 0 || vertex >= count) throw new Error(`Invalid vertex ${vertex} for attachment with ${count} vertices.`);
			if (vertex < unweighted) {
				offsets[o] = -1;
				offsets[o + 1] = vertex << 1;
				continue;
			}
			let b = 0, v = unweighted << 1, f = v;
			for (let n = vertex - unweighted; n > 0; n--) {
				// biome-ignore lint/style/noNonNullAssertion: only reached for weighted vertices
				const influences = bones![b];
				b += influences + 1;
				v += influences * 3;
				f += influences << 1;
			}
			offsets[o] = b;
			offsets[o + 1] = v;
			offsets[o + 2] = f;
		}
	}

	/** The attachment providing the vertices. Call {@link update} after changing. */
	get attachment (): VertexAttachment {
		return this._attachment;
	}

	set attachment (attachment: VertexAttachment) {
		if (attachment == null) throw new Error("attachment cannot be null.");
		this._attachment = attachment;
	}

	setWeights (weight1: number, weight2: number) {
		this.weight1 = weight1;
		this.weight2 = weight2;
	}

	setReference (x1: number, y1: number, x2: number, y2: number) {
		const reference = this.reference;
		reference[0] = x1;
		reference[1] = y1;
		reference[2] = x2;
		reference[3] = y2;
		const det = 1 / (x1 * y2 - x2 * y1);
		this.ia = y2 * det;
		this.ib = -x2 * det;
		this.ic = -y1 * det;
		this.id = x1 * det;
	}
}
