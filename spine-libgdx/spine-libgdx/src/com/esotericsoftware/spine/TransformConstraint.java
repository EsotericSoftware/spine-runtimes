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

import com.esotericsoftware.spine.TransformConstraintData.FromProperty;
import com.esotericsoftware.spine.TransformConstraintData.ToProperty;

/** Adjusts the world transform of the constrained bones to match that of the source bone.
 * <p>
 * See <a href="https://esotericsoftware.com/spine-transform-constraints">Transform constraints</a> in the Spine User Guide. */
public class TransformConstraint extends Constraint<TransformConstraint, TransformConstraintData, TransformConstraintPose> {
	final Array<Bone> bones;
	@Null Bone source;
	@Null Slot sourceSlot;
	@Null Bone relativeSource, relativeTarget;
	private float[] values;
	private final BonePose relativePose = new BonePose(), vertexPose = new BonePose();
	private final float[] relativeOffsets = new float[6], vertexWorld = new float[6];

	public TransformConstraint (TransformConstraintData data, Skeleton skeleton) {
		super(data, new TransformConstraintPose(), new TransformConstraintPose());
		if (skeleton == null) throw new IllegalArgumentException("skeleton cannot be null.");

		bones = new Array(true, data.bones.size, Bone[]::new);
		BoneData[] dataBones = data.bones.items;
		for (int i = 0, n = data.bones.size; i < n; i++)
			bones.add(skeleton.bones.items[dataBones[i].index]);

		if (data.vertexSource != null)
			sourceSlot = skeleton.slots.items[data.vertexSource.slot.index];
		else
			source = skeleton.bones.items[data.source.index];
		if (data.relativeSource != null) relativeSource = skeleton.bones.items[data.relativeSource.index];
		if (data.relativeTarget != null) relativeTarget = skeleton.bones.items[data.relativeTarget.index];
		values = new float[data.properties.size];
	}

	public TransformConstraint copy (Skeleton skeleton) {
		var copy = new TransformConstraint(data, skeleton);
		copy.pose.set(pose);
		return copy;
	}

	/** Applies the constraint to the constrained bones. */
	public void apply (Skeleton skeleton, Physics physics) {
		TransformConstraintPose p = appliedPose;
		if (p.mixRotate == 0 & p.mixX == 0 & p.mixY == 0 & p.mixScaleX == 0 & p.mixScaleY == 0 & p.mixShearY == 0
			& p.mixDistance == 0 & p.mixDirection == 0) return;

		TransformConstraintData data = this.data;
		boolean localSource = data.localSource, localTarget = data.localTarget, additive = data.additive, clamp = data.clamp;
		float softness = data.softness * 0.5f;
		float[] offsets = data.offsets;
		BonePose source, origin;
		Bone relativeBone = this.relativeSource;
		Slot sourceSlot = this.sourceSlot;
		if (sourceSlot != null) {
			source = vertexPose;
			if (!data.vertexSource.worldTransform(skeleton, sourceSlot, source, vertexWorld)) return;
			origin = sourceSlot.bone.appliedPose;
			if (localSource && relativeBone == null) relativeBone = sourceSlot.bone; // Vertices have no local transform.
		} else {
			source = this.source.appliedPose;
			Bone parent = this.source.parent;
			origin = parent != null ? parent.appliedPose : null;
		}
		boolean relativeSource = relativeBone != null;
		if (relativeSource) {
			// Read world values relative to the relative bone, with the offset in the position.
			if (sourceSlot == null) source.validateWorldTransform(skeleton);
			BonePose relative = relativeBone.appliedPose;
			relative.validateWorldTransform(skeleton);
			TransformConstraintData.relative(skeleton, source, relative, localSource, offsets[TransformConstraintData.X],
				offsets[TransformConstraintData.Y], relativePose);
			source = relativePose;
			float[] relativeOffsets = this.relativeOffsets;
			System.arraycopy(offsets, 0, relativeOffsets, 0, 6);
			relativeOffsets[TransformConstraintData.X] = 0;
			relativeOffsets[TransformConstraintData.Y] = 0;
			offsets = relativeOffsets;
		} else if (sourceSlot == null) {
			if (localSource)
				source.validateLocalTransform(skeleton);
			else
				source.validateWorldTransform(skeleton);
		}
		FromProperty[] fromItems = data.properties.items;
		int fn = data.properties.size;
		float[] values = this.values;
		if (values.length < fn) this.values = values = new float[fn];
		boolean localRead = localSource && !relativeSource;
		for (int f = 0; f < fn; f++) {
			FromProperty from = fromItems[f];
			values[f] = from.value(skeleton, source, localRead, relativeSource, origin, offsets) - from.offset;
		}

		Bone[] bones = this.bones.items;
		int boneCount = this.bones.size;
		boolean relativeTarget = this.relativeTarget != null, world = !localTarget || relativeTarget;
		if (world) {
			for (int i = 0; i < boneCount; i++)
				bones[i].constrain(skeleton).validateWorldTransform(skeleton);
			BonePose.modifyWorld(skeleton, bones, boneCount);
		}
		BonePose relative = null;
		if (relativeTarget) {
			relative = this.relativeTarget.appliedPose; // After constrain, the relative bone may be constrained.
			relative.validateWorldTransform(skeleton);
		}
		for (int i = 0; i < boneCount; i++) {
			BonePose bone = world ? bones[i].appliedPose : bones[i].modifyLocal(skeleton), target = bone;
			if (relativeTarget) {
				// Write world values relative to the relative bone.
				TransformConstraintData.relative(skeleton, bone, relative, localTarget, 0, 0, relativePose);
				target = relativePose;
			}
			for (int f = 0; f < fn; f++) {
				FromProperty from = fromItems[f];
				float value = values[f];
				boolean wrap = from.wrap(localRead);
				ToProperty[] toItems = from.to.items;
				for (int t = 0, tn = from.to.size; t < tn; t++) {
					ToProperty to = toItems[t];
					float mix = to.mix(p);
					if (mix != 0) {
						float clamped = to.offset
							+ (wrap ? TransformConstraintData.wrap(value, (to.max - to.offset) / to.scale * 0.5f) : value) * to.scale;
						if (clamp) clamped = softClamp(clamped, to.offset, to.max, Math.abs(to.max - to.offset) * softness);
						to.apply(skeleton, target, clamped, mix, !world, relativeTarget, additive);
					}
				}
			}
			if (relativeTarget) TransformConstraintData.world(skeleton, relativePose, relative, localTarget, bone);
		}
		if (world) BonePose.validateParents(skeleton, bones, boneCount);
	}

	boolean isSourceActive () {
		return (source != null ? source.active : sourceSlot.bone.active) && (relativeSource == null || relativeSource.active)
			&& (relativeTarget == null || relativeTarget.active);
	}

	/** The bones that will be modified by this transform constraint. */
	public Array<Bone> getBones () {
		return bones;
	}

	/** The bone whose world transform will be copied to the constrained bones, or null when the
	 * {@link TransformConstraintData#getVertexSource() vertex source} is used. */
	public @Null Bone getSource () {
		return source;
	}

	public void setSource (@Null Bone source) {
		this.source = source;
	}

	/** The slot of the {@link TransformConstraintData#getVertexSource() vertex source}, else null. */
	public @Null Slot getSourceSlot () {
		return sourceSlot;
	}

	public void setSourceSlot (@Null Slot sourceSlot) {
		this.sourceSlot = sourceSlot;
	}

	/** When set, the source bone is read relative to this bone. */
	public @Null Bone getRelativeSource () {
		return relativeSource;
	}

	public void setRelativeSource (@Null Bone relativeSource) {
		this.relativeSource = relativeSource;
	}

	/** When set, the constrained bones are set relative to this bone. */
	public @Null Bone getRelativeTarget () {
		return relativeTarget;
	}

	public void setRelativeTarget (@Null Bone relativeTarget) {
		this.relativeTarget = relativeTarget;
	}
}
