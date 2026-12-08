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

import type { Bone } from "./Bone.js";
import { BonePose } from "./BonePose.js";
import { Constraint } from "./Constraint.js";
import type { Physics } from "./Physics.js";
import type { Skeleton } from "./Skeleton.js";
import type { Slot } from "./Slot.js";
import { TransformConstraintData } from "./TransformConstraintData.js";
import { TransformConstraintPose } from "./TransformConstraintPose.js";
import { MathUtils, Utils } from "./Utils.js";

/** Adjusts the world transform of the constrained bones to match that of the source bone.
 *
 * See [Transform constraints](https://esotericsoftware.com/spine-transform-constraints) in the Spine User Guide. */
export class TransformConstraint extends Constraint<TransformConstraint, TransformConstraintData, TransformConstraintPose> {
	/** The bones that will be modified by this transform constraint. */
	readonly bones: Array<Bone>;

	/** The bone whose world transform will be copied to the constrained bones, or null when the
	 * {@link TransformConstraintData.vertexSource | vertex source} is used. */
	source: Bone | null = null;

	/** The slot of the {@link TransformConstraintData.vertexSource | vertex source}, else null. */
	sourceSlot: Slot | null = null;

	/** When set, the source bone is read relative to this bone. */
	relativeSource: Bone | null = null;

	/** When set, the constrained bones are set relative to this bone. */
	relativeTarget: Bone | null = null;

	private values: number[];
	private readonly relativePose = new BonePose();
	private readonly vertexPose = new BonePose();
	private readonly relativeOffsets = [0, 0, 0, 0, 0, 0];
	private readonly vertexWorld = [0, 0, 0, 0, 0, 0];

	constructor (data: TransformConstraintData, skeleton: Skeleton) {
		super(data, new TransformConstraintPose(), new TransformConstraintPose());
		if (!skeleton) throw new Error("skeleton cannot be null.");

		this.bones = [] as Bone[];
		const dataBones = data.bones;
		for (let i = 0, n = dataBones.length; i < n; i++)
			this.bones.push(skeleton.bones[dataBones[i].index]);

		if (data.vertexSource != null)
			this.sourceSlot = skeleton.slots[data.vertexSource.slot.index];
		else
			// biome-ignore lint/style/noNonNullAssertion: the source bone is set when there is no vertex source
			this.source = skeleton.bones[data.source!.index];
		if (data.relativeSource != null) this.relativeSource = skeleton.bones[data.relativeSource.index];
		if (data.relativeTarget != null) this.relativeTarget = skeleton.bones[data.relativeTarget.index];
		this.values = Utils.newArray(data.properties.length, 0);
	}

	public copy (skeleton: Skeleton) {
		var copy = new TransformConstraint(this.data, skeleton);
		copy.pose.set(this.pose);
		return copy;
	}

	/** Applies the constraint to the constrained bones. */
	apply (skeleton: Skeleton, physics: Physics) {
		const p = this.appliedPose;
		if (p.mixRotate === 0 && p.mixX === 0 && p.mixY === 0 && p.mixScaleX === 0 && p.mixScaleY === 0 && p.mixShearY === 0
			&& p.mixDistance === 0 && p.mixDirection === 0) return;

		const data = this.data;
		const localSource = data.localSource, localTarget = data.localTarget, additive = data.additive, clamp = data.clamp;
		const softness = data.softness * 0.5;
		let offsets = data.offsets;
		let source: BonePose, origin: BonePose | null;
		let relativeBone = this.relativeSource;
		const sourceSlot = this.sourceSlot;
		if (sourceSlot != null) {
			source = this.vertexPose;
			// biome-ignore lint/style/noNonNullAssertion: the vertex source is set when there is a source slot
			if (!data.vertexSource!.worldTransform(skeleton, sourceSlot, source, this.vertexWorld)) return;
			origin = sourceSlot.bone.appliedPose;
			if (localSource && relativeBone == null) relativeBone = sourceSlot.bone; // Vertices have no local transform.
		} else {
			// biome-ignore lint/style/noNonNullAssertion: the source bone is set when there is no source slot
			const sourceBone = this.source!;
			source = sourceBone.appliedPose;
			const parent = sourceBone.parent;
			origin = parent != null ? parent.appliedPose : null;
		}
		const relativeSource = relativeBone != null;
		if (relativeBone != null) {
			// Read world values relative to the relative bone, with the offset in the position.
			if (sourceSlot == null) source.validateWorldTransform(skeleton);
			const relative = relativeBone.appliedPose;
			relative.validateWorldTransform(skeleton);
			TransformConstraintData.relative(skeleton, source, relative, localSource, offsets[TransformConstraintData.X],
				offsets[TransformConstraintData.Y], this.relativePose);
			source = this.relativePose;
			const relativeOffsets = this.relativeOffsets;
			Utils.arrayCopy(offsets, 0, relativeOffsets, 0, 6);
			relativeOffsets[TransformConstraintData.X] = 0;
			relativeOffsets[TransformConstraintData.Y] = 0;
			offsets = relativeOffsets;
		} else if (sourceSlot == null) {
			if (localSource)
				source.validateLocalTransform(skeleton);
			else
				source.validateWorldTransform(skeleton);
		}
		const fromItems = data.properties;
		const fn = data.properties.length;
		let values = this.values;
		if (values.length < fn) this.values = values = Utils.newArray(fn, 0);
		const localRead = localSource && !relativeSource;
		for (let f = 0; f < fn; f++) {
			const from = fromItems[f];
			values[f] = from.value(skeleton, source, localRead, relativeSource, origin, offsets) - from.offset;
		}

		const bones = this.bones;
		const boneCount = this.bones.length;
		const relativeTarget = this.relativeTarget != null, world = !localTarget || relativeTarget;
		if (world) {
			for (let i = 0; i < boneCount; i++)
				bones[i].constrain(skeleton).validateWorldTransform(skeleton);
			BonePose.modifyWorld(skeleton, bones, boneCount);
		}
		let relative: BonePose | null = null;
		if (this.relativeTarget != null) {
			relative = this.relativeTarget.appliedPose; // After constrain, the relative bone may be constrained.
			relative.validateWorldTransform(skeleton);
		}
		for (let i = 0; i < boneCount; i++) {
			const bone = world ? bones[i].appliedPose : bones[i].modifyLocal(skeleton);
			let target = bone;
			if (relative != null) {
				// Write world values relative to the relative bone.
				TransformConstraintData.relative(skeleton, bone, relative, localTarget, 0, 0, this.relativePose);
				target = this.relativePose;
			}
			for (let f = 0; f < fn; f++) {
				const from = fromItems[f];
				const value = values[f];
				const wrap = from.wrap(localRead);
				const toItems = from.to;
				for (let t = 0, tn = from.to.length; t < tn; t++) {
					const to = toItems[t];
					const mix = to.mix(p);
					if (mix !== 0) {
						let clamped = to.offset
							+ (wrap ? TransformConstraintData.wrap(value, (to.max - to.offset) / to.scale * 0.5) : value) * to.scale;
						if (clamp) clamped = MathUtils.softClamp(clamped, to.offset, to.max, Math.abs(to.max - to.offset) * softness);
						to.apply(skeleton, target, clamped, mix, !world, relativeTarget, additive);
					}
				}
			}
			if (relative != null) TransformConstraintData.world(skeleton, this.relativePose, relative, localTarget, bone);
		}
		if (world) BonePose.validateParents(skeleton, bones, boneCount);
	}

	isSourceActive () {
		// biome-ignore lint/style/noNonNullAssertion: the source slot is set when there is no source bone
		return (this.source != null ? this.source.active : this.sourceSlot!.bone.active)
			&& (this.relativeSource == null || this.relativeSource.active)
			&& (this.relativeTarget == null || this.relativeTarget.active);
	}
}
