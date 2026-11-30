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

#ifndef Spine_PhysicsConstraintPose_h
#define Spine_PhysicsConstraintPose_h

#include <spine/Pose.h>
#include <spine/RTTI.h>

namespace spine {
	/// Stores a pose for a physics constraint.
	class SP_API PhysicsConstraintPose : public Pose<PhysicsConstraintPose> {
		friend class PhysicsConstraint;
		friend class PhysicsConstraintTimeline;
		friend class SkeletonJson;
		friend class SkeletonBinary;

	private:
		float _inertia;
		float _strength;
		float _damping;
		float _massInverse;
		float _wind;
		float _gravity;
		float _mix;

	public:
		PhysicsConstraintPose();
		virtual ~PhysicsConstraintPose();

		virtual void set(PhysicsConstraintPose &pose) override;

		/// Controls how much bone movement is converted into physics movement.
		float getInertia();
		void setInertia(float inertia);

		/// The amount of force used to return properties to the unconstrained value.
		float getStrength();
		void setStrength(float strength);

		/// Reduces the speed of physics movements, with more of a reduction at higher speeds.
		float getDamping();
		void setDamping(float damping);

		/// Determines susceptibility to acceleration.
		float getMassInverse();
		void setMassInverse(float massInverse);

		/// Applies a constant force along the Skeleton::getWindX(), Skeleton::getWindY() vector.
		float getWind();
		void setWind(float wind);

		/// Applies a constant force along the Skeleton::getGravityX(), Skeleton::getGravityY() vector.
		float getGravity();
		void setGravity(float gravity);

		/// A percentage (0+) that controls the mix between the constrained and unconstrained poses.
		float getMix();
		void setMix(float mix);
	};
}

#endif