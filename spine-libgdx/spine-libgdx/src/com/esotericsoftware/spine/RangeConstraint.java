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

import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.RangeConstraintData.RangeProperty;

/** Limits properties of the constrained bones to a range, optionally slowing them near the limits. Each bone is limited in order,
 * reading its pose after the previous bones were limited.
 * <p>
 * See <a href="https://esotericsoftware.com/spine-range-constraints">Range constraints</a> in the Spine User Guide. */
public class RangeConstraint extends Constraint<RangeConstraint, RangeConstraintData, RangeConstraintPose> {
	static private final float[] offsets = new float[6];

	final Array<Bone> bones;
	@Null Bone relative;
	private final BonePose relativePose = new BonePose();

	public RangeConstraint (RangeConstraintData data, Skeleton skeleton) {
		super(data, new RangeConstraintPose(), new RangeConstraintPose());
		if (skeleton == null) throw new IllegalArgumentException("skeleton cannot be null.");

		bones = new Array(true, data.bones.size, Bone[]::new);
		BoneData[] dataBones = data.bones.items;
		for (int i = 0, n = data.bones.size; i < n; i++)
			bones.add(skeleton.bones.items[dataBones[i].index]);

		if (data.relative != null) relative = skeleton.bones.items[data.relative.index];
	}

	public RangeConstraint copy (Skeleton skeleton) {
		var copy = new RangeConstraint(data, skeleton);
		copy.pose.set(pose);
		return copy;
	}

	/** Applies the constraint to the constrained bones. */
	public void apply (Skeleton skeleton, Physics physics) {
		RangeConstraintPose p = appliedPose;
		float mix = p.mix;
		if (mix == 0) return;

		RangeProperty[] properties = data.properties.items;
		int propertyCount = data.properties.size;
		float[] limits = p.limits;
		float softness = p.softness * 0.5f;
		boolean relative = this.relative != null, local = data.local && !relative, world = !data.local || relative;
		Bone[] bones = this.bones.items;
		for (int i = 0, n = this.bones.size; i < n; i++) {
			Bone bone = bones[i];
			BonePose pose = bone.appliedPose, target = pose, relativeBone = null,
				origin = bone.parent != null ? bone.parent.appliedPose : null;
			if (relative) {
				// Read and write world values relative to the relative bone.
				pose.validateWorldTransform(skeleton);
				relativeBone = this.relative.appliedPose;
				relativeBone.validateWorldTransform(skeleton);
				TransformConstraintData.relative(skeleton, pose, relativeBone, data.local, 0, 0, relativePose);
				target = relativePose;
			} else if (local)
				pose.validateLocalTransform(skeleton);
			else
				pose.validateWorldTransform(skeleton);
			boolean modified = false;
			for (int ii = 0, l = 0; ii < propertyCount; ii++, l += 2) {
				RangeProperty property = properties[ii];
				float value = property.from.value(skeleton, target, local, relative, origin, offsets), min = limits[l],
					max = limits[l + 1];
				if (property.wrap(local)) value = TransformConstraintData.wrap(value, (min + max) * 0.5f);
				float limited = softClamp(value, min, max, Math.abs(max - min) * softness);
				if (limited == value) continue;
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
			if (modified && relative) TransformConstraintData.world(skeleton, relativePose, relativeBone, data.local, pose);
		}
	}

	boolean isSourceActive () {
		return relative == null || relative.active;
	}

	/** The bones that will be limited by this range constraint. */
	public Array<Bone> getBones () {
		return bones;
	}

	/** When set, the constrained bones are limited relative to this bone. */
	public @Null Bone getRelative () {
		return relative;
	}

	public void setRelative (@Null Bone relative) {
		this.relative = relative;
	}
}
