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
	using FromProperty = TransformConstraintData.FromProperty;

	/// <summary>
	/// Stores the setup pose for a <see cref="Slider"/>.
	/// </summary>
	public class SliderData : ConstraintData<Slider, SliderPose> {
		internal Animation animation;
		internal bool additive, loop;
		internal BoneData bone;
		internal FromProperty property;
		internal float offset, scale;
		internal bool local;

		public SliderData (string name)
			: base(name, new SliderPose()) {
		}

		override public IConstraint Create (Skeleton skeleton) {
			return new Slider(this, skeleton);
		}

		/// <summary>The animation the slider will apply.</summary>
		public Animation Animation { get { return animation; } set { animation = value; } }
		/// <summary>When true, the animation is applied by adding it to the current pose rather than overwriting it.</summary>
		public bool Additive { get { return additive; } set { additive = value; } }
		/// <summary>When true, the animation repeats after its duration, otherwise the last frame is used.</summary>
		public bool Loop { get { return loop; } set { loop = value; } }
		/// <summary>When set, the bone's transform property is used to set the slider's <see cref="SliderPose.Time"/>. May be null.</summary>
		public BoneData Bone { get { return bone; } set { bone = value; } }
		/// <summary>When a bone is set, the specified transform property is used to set the slider's <see cref="SliderPose.Time"/>. May be null.</summary>
		public FromProperty Property { get { return property; } set { property = value; } }
		/// <summary>When a bone is set, the offset is added to the property.</summary>
		public float Offset { get { return offset; } set { offset = value; } }
		/// <summary>When a bone is set, this is the scale of the <see cref="Property"/> value in relation to the slider time.</summary>
		public float Scale { get { return scale; } set { scale = value; } }
		/// <summary>When true and a bone is set, the bone's local transform property is read instead of its world transform.</summary>
		public bool Local { get { return local; } set { local = value; } }
	}
}
