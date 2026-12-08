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

import { MixFrom } from "./Animation.js";
import type { Bone } from "./Bone.js";
import { BonePose } from "./BonePose.js";
import { Constraint } from "./Constraint.js";
import type { Physics } from "./Physics.js";
import type { Skeleton } from "./Skeleton.js";
import type { SliderData } from "./SliderData.js";
import { SliderPose } from "./SliderPose.js";
import type { Slot } from "./Slot.js";
import { TransformConstraintData } from "./TransformConstraintData.js";
import { MathUtils } from "./Utils.js";

/** Applies an animation based on either the slider's {@link SliderPose.time} or a bone's transform property.
 *
 * See [Sliders](https://esotericsoftware.com/spine-sliders) in the Spine User Guide. */
export class Slider extends Constraint<Slider, SliderData, SliderPose> {
	private static readonly OFFSETS = [0, 0, 0, 0, 0, 0];

	/** When set, the bone's transform property is used to set the slider's {@link SliderPose.time}. */
	bone: Bone | null = null;

	/** When set, the bone is read relative to this bone. */
	relative: Bone | null = null;

	/** The slot of the {@link SliderData.vertexSource | vertex source}, else null. */
	slot: Slot | null = null;

	private readonly relativePose = new BonePose();
	private readonly vertexPose = new BonePose();
	private readonly vertexWorld = [0, 0, 0, 0, 0, 0];

	constructor (data: SliderData, skeleton: Skeleton) {
		super(data, new SliderPose(), new SliderPose());
		if (!skeleton) throw new Error("skeleton cannot be null.");

		if (data.bone != null) this.bone = skeleton.bones[data.bone.index];
		if (data.vertexSource != null) this.slot = skeleton.slots[data.vertexSource.slot.index];
		if (data.relative != null) this.relative = skeleton.bones[data.relative.index];
	}

	public copy (skeleton: Skeleton) {
		var copy = new Slider(this.data, skeleton);
		copy.pose.set(this.pose);
		return copy;
	}

	apply (skeleton: Skeleton, physics: Physics) {
		let p = this.appliedPose;
		if (p.mix === 0) return;

		const data = this.data, animation = data.animation;
		const slot = this.slot, bone = this.bone;
		if (bone != null || slot != null) {
			let relativeBone = this.relative;
			if (relativeBone != null && !relativeBone.active) return;
			let source: BonePose, origin: BonePose | null;
			if (slot != null) {
				if (!slot.bone.active) return;
				source = this.vertexPose;
				// biome-ignore lint/style/noNonNullAssertion: the vertex source is set when there is a slot
				if (!data.vertexSource!.worldTransform(skeleton, slot, source, this.vertexWorld)) return;
				origin = slot.bone.appliedPose;
				if (data.local && relativeBone == null) relativeBone = slot.bone; // Vertices have no local transform.
			} else {
				// biome-ignore lint/style/noNonNullAssertion: the bone is set when there is no slot
				const sourceBone = bone!;
				if (!sourceBone.active) return;
				source = sourceBone.appliedPose;
				origin = sourceBone.parent != null ? sourceBone.parent.appliedPose : null;
			}
			if (relativeBone != null) {
				if (slot == null) source.validateWorldTransform(skeleton);
				const relative = relativeBone.appliedPose;
				relative.validateWorldTransform(skeleton);
				TransformConstraintData.relative(skeleton, source, relative, data.local, 0, 0, this.relativePose);
				source = this.relativePose;
			} else if (slot == null) {
				if (data.local)
					source.validateLocalTransform(skeleton);
				else
					source.validateWorldTransform(skeleton);
			}
			p = this.constrain(skeleton);
			// biome-ignore lint/style/noNonNullAssertion: the property is set when there is a bone or vertex source
			const property = data.property!;
			const local = data.local && relativeBone == null;
			let value = property.value(skeleton, source, local, relativeBone != null, origin, Slider.OFFSETS) - property.offset;
			if (property.wrap(local) && data.scale !== 0)
				value = TransformConstraintData.wrap(value, (data.max - data.offset) / data.scale * 0.5);
			p.time = data.offset + value * data.scale;
			if (data.loop && animation.duration !== 0)
				p.time = animation.duration + (p.time % animation.duration);
			else {
				if (!data.loop && data.softness > 0)
					p.time = MathUtils.softClamp(p.time, data.offset, data.max, Math.abs(data.max - data.offset) * data.softness * 0.5);
				p.time = Math.max(0, p.time);
			}
		}

		animation.apply(skeleton, p.time, p.time, data.loop, null, p.mix, MixFrom.current, data.additive, false, true);
	}
}
