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

	/// <summary>
	/// Stores a pose for a physics constraint.
	/// </summary>
	public class PhysicsConstraintPose : IPose<PhysicsConstraintPose> {
		internal float inertia, strength, damping, massInverse, wind, gravity, mix;

		public void Set (PhysicsConstraintPose pose) {
			inertia = pose.inertia;
			strength = pose.strength;
			damping = pose.damping;
			massInverse = pose.massInverse;
			wind = pose.wind;
			gravity = pose.gravity;
			mix = pose.mix;
		}

		/// <summary>Controls how much bone movement is converted into physics movement.</summary>
		public float Inertia { get { return inertia; } set { inertia = value; } }
		/// <summary>The amount of force used to return properties to the unconstrained value.</summary>
		public float Strength { get { return strength; } set { strength = value; } }
		/// <summary>Reduces the speed of physics movements, with more of a reduction at higher speeds.</summary>
		public float Damping { get { return damping; } set { damping = value; } }
		/// <summary>Determines susceptibility to acceleration.</summary>
		public float MassInverse { get { return massInverse; } set { massInverse = value; } }
		/// <summary>Applies a constant force along the <see cref="Skeleton.WindX"/>, <see cref="Skeleton.WindY"/> vector.</summary>
		public float Wind { get { return wind; } set { wind = value; } }
		/// <summary>Applies a constant force along the <see cref="Skeleton.GravityX"/>, <see cref="Skeleton.GravityY"/> vector.</summary>
		public float Gravity { get { return gravity; } set { gravity = value; } }
		/// <summary>A percentage (0+) that controls the mix between the constrained and unconstrained poses.</summary>
		public float Mix { get { return mix; } set { mix = value; } }
	}
}
