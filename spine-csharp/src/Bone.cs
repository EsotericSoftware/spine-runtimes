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

	/// <summary>A node in a skeleton's hierarchy with a transform that affects its children and their attachments. A bone has a
	/// number of poses:
	/// <list type="bullet">
	/// <item><see cref="Data"/>: The setup pose.</item>
	/// <item><see cref="Pose"/>: The unconstrained local pose. Set by animations and application code.</item>
	/// <item><see cref="AppliedPose"/>: The local pose to use for rendering. Possibly modified by constraints.</item>
	/// <item>World transform: the local pose combined with the parent world transform. Computed on a pose by
	/// <see cref="BonePose.UpdateWorldTransform(Skeleton)"/> and <see cref="Skeleton.UpdateWorldTransform(Physics)"/>.</item>
	/// </list>
	/// </summary>
	public class Bone : PosedActive<BoneData, BonePose> {
		static public bool yDown;

		internal Bone parent;
		internal ExposedList<Bone> children = new ExposedList<Bone>(4);

		internal bool sorted;

		public Bone (BoneData data, Bone parent)
			: base(data, new BonePose(), new BonePose()) {
			this.parent = parent;
			appliedPose.bone = this;
			constrainedPose.bone = this;
		}

		/// <summary>
		/// Copy constructor. Does not copy the <see cref="Children"/> bones.
		/// </summary>
		public Bone (Bone bone, Bone parent)
			: this(bone.data, parent) {
			pose.Set(bone.pose);
		}

		public Bone Parent { get { return parent; } }
		public ExposedList<Bone> Children { get { return children; } }

	}
}
