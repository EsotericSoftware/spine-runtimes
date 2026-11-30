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

package com.esotericsoftware.spine;

import static com.esotericsoftware.spine.utils.SpineUtils.*;

import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.Animation.MixFrom;
import com.esotericsoftware.spine.TransformConstraintData.FromProperty;

/** Applies an animation based on either the slider's {@link SliderPose#time} or a bone's transform property.
 * <p>
 * See <a href="https://esotericsoftware.com/spine-sliders">Sliders</a> in the Spine User Guide. */
public class Slider extends Constraint<Slider, SliderData, SliderPose> {
	static private final float[] OFFSETS = new float[6];

	@Null Bone bone, relative;
	@Null Slot slot;
	private final BonePose relativePose = new BonePose(), vertexPose = new BonePose();
	private final float[] vertexWorld = new float[6];

	public Slider (SliderData data, Skeleton skeleton) {
		super(data, new SliderPose(), new SliderPose());
		if (skeleton == null) throw new IllegalArgumentException("skeleton cannot be null.");

		if (data.bone != null) bone = skeleton.bones.items[data.bone.index];
		if (data.vertexSource != null) slot = skeleton.slots.items[data.vertexSource.slot.index];
		if (data.relative != null) relative = skeleton.bones.items[data.relative.index];
	}

	public Slider copy (Skeleton skeleton) {
		var copy = new Slider(data, skeleton);
		copy.pose.set(pose);
		return copy;
	}

	public void apply (Skeleton skeleton, Physics physics) {
		SliderPose p = appliedPose;
		if (p.mix == 0) return;

		Animation animation = data.animation;
		Slot slot = this.slot;
		if (bone != null || slot != null) {
			Bone relativeBone = relative;
			if (relativeBone != null && !relativeBone.active) return;
			BonePose source, origin;
			if (slot != null) {
				if (!slot.bone.active) return;
				source = vertexPose;
				if (!data.vertexSource.worldTransform(skeleton, slot, source, vertexWorld)) return;
				origin = slot.bone.appliedPose;
				if (data.local && relativeBone == null) relativeBone = slot.bone; // Vertices have no local transform.
			} else {
				if (!bone.active) return;
				source = bone.appliedPose;
				origin = bone.parent != null ? bone.parent.appliedPose : null;
			}
			if (relativeBone != null) {
				if (slot == null) source.validateWorldTransform(skeleton);
				BonePose relative = relativeBone.appliedPose;
				relative.validateWorldTransform(skeleton);
				TransformConstraintData.relative(skeleton, source, relative, data.local, 0, 0, relativePose);
				source = relativePose;
			} else if (slot == null) {
				if (data.local)
					source.validateLocalTransform(skeleton);
				else
					source.validateWorldTransform(skeleton);
			}
			p = constrain(skeleton);
			FromProperty property = data.property;
			boolean local = data.local && relativeBone == null;
			float value = property.value(skeleton, source, local, relativeBone != null, origin, OFFSETS) - property.offset;
			if (property.wrap(local) && data.scale != 0)
				value = TransformConstraintData.wrap(value, (data.max - data.offset) / data.scale * 0.5f);
			p.time = data.offset + value * data.scale;
			if (data.loop && animation.duration != 0)
				p.time = animation.duration + (p.time % animation.duration);
			else {
				if (!data.loop && data.softness > 0)
					p.time = softClamp(p.time, data.offset, data.max, Math.abs(data.max - data.offset) * data.softness * 0.5f);
				p.time = Math.max(0, p.time);
			}
		}

		animation.apply(skeleton, p.time, p.time, data.loop, null, p.mix, MixFrom.current, data.additive, false, true);
	}

	/** When set, the bone's transform property is used to set the slider's {@link SliderPose#time}. */
	public @Null Bone getBone () {
		return bone;
	}

	public void setBone (@Null Bone bone) {
		this.bone = bone;
	}

	/** The slot of the {@link SliderData#getVertexSource() vertex source}, else null. */
	public @Null Slot getSlot () {
		return slot;
	}

	public void setSlot (@Null Slot slot) {
		this.slot = slot;
	}

	/** When set, the bone is read relative to this bone. */
	public @Null Bone getRelative () {
		return relative;
	}

	public void setRelative (@Null Bone relative) {
		this.relative = relative;
	}
}
