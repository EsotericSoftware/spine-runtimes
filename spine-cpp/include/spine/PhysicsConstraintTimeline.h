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

#ifndef Spine_PhysicsConstraintTimeline_h
#define Spine_PhysicsConstraintTimeline_h

#include <spine/ConstraintTimeline1.h>
#include <spine/PhysicsConstraint.h>
#include <spine/PhysicsConstraintData.h>
#include <spine/PhysicsConstraintPose.h>

namespace spine {
	/// The base class for most PhysicsConstraint timelines.
	class SP_API PhysicsConstraintTimeline : public ConstraintTimeline1 {
		RTTI_DECL

	public:
		/// @param constraintIndex -1 for all physics constraints in the skeleton.
		explicit PhysicsConstraintTimeline(size_t frameCount, size_t bezierCount, int constraintIndex, Property property);

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

	protected:
		virtual float get(PhysicsConstraintPose &pose) = 0;
		virtual void set(PhysicsConstraintPose &pose, float value) = 0;
		virtual bool global(PhysicsConstraintData &constraintData) = 0;
	};

	/// Changes PhysicsConstraintPose::getInertia().
	class SP_API PhysicsConstraintInertiaTimeline : public PhysicsConstraintTimeline {
		RTTI_DECL

	public:
		explicit PhysicsConstraintInertiaTimeline(size_t frameCount, size_t bezierCount, int constraintIndex)
			: PhysicsConstraintTimeline(frameCount, bezierCount, constraintIndex, Property_PhysicsConstraintInertia) {
		}

	protected:
		float get(PhysicsConstraintPose &pose) override {
			return pose.getInertia();
		}

		void set(PhysicsConstraintPose &pose, float value) override {
			pose.setInertia(value);
		}

		bool global(PhysicsConstraintData &constraintData) override {
			return constraintData.getInertiaGlobal();
		}
	};

	/// Changes PhysicsConstraintPose::getStrength().
	class SP_API PhysicsConstraintStrengthTimeline : public PhysicsConstraintTimeline {
		RTTI_DECL

	public:
		explicit PhysicsConstraintStrengthTimeline(size_t frameCount, size_t bezierCount, int constraintIndex)
			: PhysicsConstraintTimeline(frameCount, bezierCount, constraintIndex, Property_PhysicsConstraintStrength) {
		}

	protected:
		float get(PhysicsConstraintPose &pose) override {
			return pose.getStrength();
		}

		void set(PhysicsConstraintPose &pose, float value) override {
			pose.setStrength(value);
		}

		bool global(PhysicsConstraintData &constraintData) override {
			return constraintData.getStrengthGlobal();
		}
	};

	/// Changes PhysicsConstraintPose::getDamping().
	class SP_API PhysicsConstraintDampingTimeline : public PhysicsConstraintTimeline {
		RTTI_DECL

	public:
		explicit PhysicsConstraintDampingTimeline(size_t frameCount, size_t bezierCount, int constraintIndex)
			: PhysicsConstraintTimeline(frameCount, bezierCount, constraintIndex, Property_PhysicsConstraintDamping) {
		}

	protected:
		float get(PhysicsConstraintPose &pose) override {
			return pose.getDamping();
		}

		void set(PhysicsConstraintPose &pose, float value) override {
			pose.setDamping(value);
		}

		bool global(PhysicsConstraintData &constraintData) override {
			return constraintData.getDampingGlobal();
		}
	};

	/// Changes PhysicsConstraintPose::getMassInverse(). The timeline values are not inverted.
	class SP_API PhysicsConstraintMassTimeline : public PhysicsConstraintTimeline {
		RTTI_DECL

	public:
		explicit PhysicsConstraintMassTimeline(size_t frameCount, size_t bezierCount, int constraintIndex)
			: PhysicsConstraintTimeline(frameCount, bezierCount, constraintIndex, Property_PhysicsConstraintMass) {
		}

	protected:
		float get(PhysicsConstraintPose &pose) override {
			return 1 / pose.getMassInverse();
		}

		void set(PhysicsConstraintPose &pose, float value) override {
			pose.setMassInverse(1 / value);
		}

		bool global(PhysicsConstraintData &constraintData) override {
			return constraintData.getMassGlobal();
		}
	};

	/// Changes PhysicsConstraintPose::getWind().
	class SP_API PhysicsConstraintWindTimeline : public PhysicsConstraintTimeline {
		RTTI_DECL

	public:
		explicit PhysicsConstraintWindTimeline(size_t frameCount, size_t bezierCount, int constraintIndex)
			: PhysicsConstraintTimeline(frameCount, bezierCount, constraintIndex, Property_PhysicsConstraintWind) {
			_additive = true;
		}

	protected:
		float get(PhysicsConstraintPose &pose) override {
			return pose.getWind();
		}

		void set(PhysicsConstraintPose &pose, float value) override {
			pose.setWind(value);
		}

		bool global(PhysicsConstraintData &constraintData) override {
			return constraintData.getWindGlobal();
		}
	};

	/// Changes PhysicsConstraintPose::getGravity().
	class SP_API PhysicsConstraintGravityTimeline : public PhysicsConstraintTimeline {
		RTTI_DECL

	public:
		explicit PhysicsConstraintGravityTimeline(size_t frameCount, size_t bezierCount, int constraintIndex)
			: PhysicsConstraintTimeline(frameCount, bezierCount, constraintIndex, Property_PhysicsConstraintGravity) {
			_additive = true;
		}

	protected:
		float get(PhysicsConstraintPose &pose) override {
			return pose.getGravity();
		}

		void set(PhysicsConstraintPose &pose, float value) override {
			pose.setGravity(value);
		}

		bool global(PhysicsConstraintData &constraintData) override {
			return constraintData.getGravityGlobal();
		}
	};

	/// Changes PhysicsConstraintPose::getMix().
	class SP_API PhysicsConstraintMixTimeline : public PhysicsConstraintTimeline {
		RTTI_DECL

	public:
		explicit PhysicsConstraintMixTimeline(size_t frameCount, size_t bezierCount, int constraintIndex)
			: PhysicsConstraintTimeline(frameCount, bezierCount, constraintIndex, Property_PhysicsConstraintMix) {
		}

	protected:
		float get(PhysicsConstraintPose &pose) override {
			return pose.getMix();
		}

		void set(PhysicsConstraintPose &pose, float value) override {
			pose.setMix(value);
		}

		bool global(PhysicsConstraintData &constraintData) override {
			return constraintData.getMixGlobal();
		}
	};

	/// Resets a physics constraint when specific animation times are reached.
	class SP_API PhysicsConstraintResetTimeline : public Timeline, public ConstraintTimeline {
		RTTI_DECL

	public:
		/// @param constraintIndex -1 for all physics constraints in the skeleton.
		explicit PhysicsConstraintResetTimeline(size_t frameCount, int constraintIndex);

		/// Resets the physics constraint when frames > lastTime and <= time.
		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

		int getFrameCount() {
			return (int) _frames.size();
		}

		/// The Skeleton::getConstraints() index of the physics constraint that will be reset when this timeline is applied, or -1 if
		/// all physics constraints in the skeleton will be reset.
		virtual int getConstraintIndex() override {
			return _constraintIndex;
		}

		/// Sets the time for the specified frame.
		/// @param frame Between 0 and frameCount, inclusive.
		void setFrame(int frame, float time) {
			_frames[frame] = time;
		}

	private:
		int _constraintIndex;
	};
}

#endif /* Spine_PhysicsConstraintTimeline_h */
