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

using System;

namespace Spine {
	/// <summary>Applies an animation based on either the slider's <see cref="SliderPose.Time"/> or a bone's transform property.
	/// <para>
	/// See <a href="https://esotericsoftware.com/spine-sliders">Sliders</a> in the Spine User Guide.</para></summary>
	public class Slider : Constraint<Slider, SliderData, SliderPose> {
		static private readonly float[] offsets = new float[6];
		internal Bone bone;

		public Slider (SliderData data, Skeleton skeleton)
			: base(data, new SliderPose(), new SliderPose()) {
			if (skeleton == null) throw new ArgumentNullException("skeleton", "skeleton cannot be null.");

			if (data.bone != null) bone = skeleton.bones.Items[data.bone.index];
		}

		override public IConstraint Copy (Skeleton skeleton) {
			var copy = new Slider(data, skeleton);
			copy.pose.Set(pose);
			return copy;
		}

		override public void Update (Skeleton skeleton, Physics physics) {
			SliderPose p = appliedPose;
			if (p.mix == 0) return;

			Animation animation = data.animation;
			if (bone != null) {
				if (!bone.active) return;
				if (data.local) bone.appliedPose.ValidateLocalTransform(skeleton);
				p.time = data.offset
					+ (data.property.Value(skeleton, bone.appliedPose, data.local, offsets) - data.property.offset) * data.scale;
				if (data.loop && animation.duration != 0)
					p.time = animation.duration + (p.time % animation.duration);
				else
					p.time = Math.Max(0, p.time);
			}

			Bone[] bones = skeleton.bones.Items;
			int[] indices = animation.bones.Items;
			for (int i = 0, n = animation.bones.Count; i < n; i++)
				bones[indices[i]].appliedPose.ModifyLocal(skeleton);

			animation.Apply(skeleton, p.time, p.time, data.loop, null, p.mix, MixFrom.Current, data.additive, false, true);
		}

		override public void Sort (Skeleton skeleton) {
			if (bone != null && !data.local) skeleton.SortBone(bone);
			skeleton.updateCache.Add(this);

			Timeline[] timelines = data.animation.timelines.Items;
			Bone[] bones = skeleton.bones.Items;
			Slot[] slots = skeleton.slots.Items;
			IConstraint[] constraints = skeleton.constraints.Items;
			PhysicsConstraint[] physics = skeleton.physics.Items;
			int physicsCount = skeleton.physics.Count;
			for (int i = 0, n = data.animation.timelines.Count; i < n; i++) {
				Timeline t = timelines[i];
				IBoneTimeline boneTimeline = t as IBoneTimeline;
				if (boneTimeline != null) {
					Bone bone = bones[boneTimeline.BoneIndex];
					bone.sorted = false;
					skeleton.SortReset(bone.children);
					skeleton.Constrained(bone);
				} else if (t is ISlotTimeline) {
					ISlotTimeline timeline = (ISlotTimeline)t;
					skeleton.Constrained(slots[timeline.SlotIndex]);
				} else if (t is DrawOrderTimeline || t is DrawOrderFolderTimeline) {
					skeleton.drawOrder.Constrained();
				} else if (t is PhysicsConstraintTimeline) {
					PhysicsConstraintTimeline timeline = (PhysicsConstraintTimeline)t;
					if (timeline.constraintIndex == -1) {
						for (int ii = 0; ii < physicsCount; ii++)
							skeleton.Constrained(physics[ii]);
					} else
						skeleton.Constrained((IPosedInternal)constraints[timeline.constraintIndex]);
				} else if (t as IConstraintTimeline != null) {
					IConstraintTimeline timeline = (IConstraintTimeline)t;
					skeleton.Constrained((IPosedInternal)constraints[timeline.ConstraintIndex]);
				}
			}
		}

		/// <summary>When set, the bone's transform property is used to set the slider's <see cref="SliderPose.Time"/>.</summary>
		public Bone Bone { get { return bone; } set { bone = value; } }
	}
}
