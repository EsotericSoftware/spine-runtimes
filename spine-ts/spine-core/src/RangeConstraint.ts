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
import type { RangeConstraintData } from "./RangeConstraintData.js";
import { RangeConstraintPose } from "./RangeConstraintPose.js";
import type { Skeleton } from "./Skeleton.js";
import { TransformConstraintData } from "./TransformConstraintData.js";
import { MathUtils } from "./Utils.js";

/** Limits properties of the constrained bones to a range, optionally slowing them near the limits. Each bone is limited in order,
 * reading its pose after the previous bones were limited.
 *
 * See [Range constraints](https://esotericsoftware.com/spine-range-constraints) in the Spine User Guide. */
export class RangeConstraint extends Constraint<RangeConstraint, RangeConstraintData, RangeConstraintPose> {
	private static readonly offsets = [0, 0, 0, 0, 0, 0];

	/** The bones that will be limited by this range constraint. */
	readonly bones: Bone[];

	/** When set, the constrained bones are limited relative to this bone. */
	relative: Bone | null = null;

	private readonly relativePose = new BonePose();

	constructor (data: RangeConstraintData, skeleton: Skeleton) {
		super(data, new RangeConstraintPose(), new RangeConstraintPose());
		if (skeleton == null) throw new Error("skeleton cannot be null.");

		this.bones = [];
		const dataBones = data.bones;
		for (let i = 0, n = dataBones.length; i < n; i++)
			this.bones.push(skeleton.bones[dataBones[i].index]);

		if (data.relative != null) this.relative = skeleton.bones[data.relative.index];
	}

	public copy (skeleton: Skeleton) {
		const copy = new RangeConstraint(this.data, skeleton);
		copy.pose.set(this.pose);
		return copy;
	}

	/** Applies the constraint to the constrained bones. */
	apply (skeleton: Skeleton, physics: Physics) {
		const p = this.appliedPose;
		const mix = p.mix;
		if (mix === 0) return;

		const data = this.data;
		const properties = data.properties;
		const propertyCount = properties.length;
		const limits = p.limits;
		const softness = p.softness * 0.5;
		const relative = this.relative != null, local = data.local && !relative, world = !data.local || relative;
		const relativePose = this.relativePose, offsets = RangeConstraint.offsets;
		const bones = this.bones;
		for (let i = 0, n = bones.length; i < n; i++) {
			const bone = bones[i];
			let pose = bone.appliedPose, target = pose, relativeBone: BonePose | null = null;
			const origin = bone.parent != null ? bone.parent.appliedPose : null;
			if (relative) {
				// Read and write world values relative to the relative bone.
				pose.validateWorldTransform(skeleton);
				// biome-ignore lint/style/noNonNullAssertion: relative is true when the relative bone is set
				relativeBone = this.relative!.appliedPose;
				relativeBone.validateWorldTransform(skeleton);
				TransformConstraintData.relative(skeleton, pose, relativeBone, data.local, 0, 0, relativePose);
				target = relativePose;
			} else if (local)
				pose.validateLocalTransform(skeleton);
			else
				pose.validateWorldTransform(skeleton);
			let modified = false;
			for (let ii = 0, l = 0; ii < propertyCount; ii++, l += 2) {
				const property = properties[ii];
				let value = property.from.value(skeleton, target, local, relative, origin, offsets);
				const min = limits[l], max = limits[l + 1];
				if (property.wrap(local)) value = TransformConstraintData.wrap(value, (min + max) * 0.5);
				const limited = MathUtils.softClamp(value, min, max, Math.abs(max - min) * softness);
				if (limited === value) continue;
				if (!modified) {
					modified = true;
					if (world) {
						pose = bone.constrain(skeleton);
						pose.modifyWorld(skeleton);
					} else
						pose = bone.modifyLocal(skeleton);
					if (!relative) target = pose;
				}
				property.to.apply(skeleton, target, limited, mix, local, relative, false);
			}
			// biome-ignore lint/style/noNonNullAssertion: set above when relative
			if (modified && relative) TransformConstraintData.world(skeleton, relativePose, relativeBone!, data.local, pose);
		}
	}

	isSourceActive () {
		return this.relative == null || this.relative.active;
	}
}
