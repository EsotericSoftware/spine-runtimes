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

#include <spine/PhysicsConstraintTimeline.h>

#include <spine/Event.h>
#include <spine/Skeleton.h>

using namespace spine;

RTTI_IMPL(PhysicsConstraintTimeline, ConstraintTimeline1)
RTTI_IMPL(PhysicsConstraintInertiaTimeline, PhysicsConstraintTimeline)
RTTI_IMPL(PhysicsConstraintStrengthTimeline, PhysicsConstraintTimeline)
RTTI_IMPL(PhysicsConstraintDampingTimeline, PhysicsConstraintTimeline)
RTTI_IMPL(PhysicsConstraintMassTimeline, PhysicsConstraintTimeline)
RTTI_IMPL(PhysicsConstraintWindTimeline, PhysicsConstraintTimeline)
RTTI_IMPL(PhysicsConstraintGravityTimeline, PhysicsConstraintTimeline)
RTTI_IMPL(PhysicsConstraintMixTimeline, PhysicsConstraintTimeline)
RTTI_IMPL_MULTI(PhysicsConstraintResetTimeline, Timeline, ConstraintTimeline)

PhysicsConstraintTimeline::PhysicsConstraintTimeline(size_t frameCount, size_t bezierCount, int constraintIndex, Property property)
	: ConstraintTimeline1(frameCount, bezierCount, constraintIndex, property) {
}

int PhysicsConstraintTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add,
									 bool mixOut, bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(mixOut);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	if (add && !_additive) add = false;
	int frame;
	if (_constraintIndex == -1) {
		frame = this->frame(time, lastFrame);
		float value = frame < 0 ? 0 : getCurveValue(time, frame);
		Array<PhysicsConstraint *> &constraints = skeleton.getPhysicsConstraints();
		for (size_t i = 0, n = constraints.size(); i < n; i++) {
			PhysicsConstraint *constraint = constraints[i];
			if (constraint->isActive() && global(constraint->getData())) {
				PhysicsConstraintPose &pose = constrained ? constraint->constrain(skeleton) : constraint->getPose();
				set(pose, getAbsoluteValue(time, frame, alpha, from, add, get(pose), get(constraint->getData().getSetupPose()), value));
			}
		}
	} else {
		PhysicsConstraint *constraint = static_cast<PhysicsConstraint *>(skeleton.getConstraints()[_constraintIndex]);
		if (!constraint->isActive()) return lastFrame;
		PhysicsConstraintPose &pose = constrained ? constraint->constrain(skeleton) : constraint->getPose();
		frame = this->frame(time, lastFrame);
		set(pose, getAbsoluteValue(time, frame, alpha, from, add, get(pose), get(constraint->getData().getSetupPose())));
	}
	return frame < 0 ? lastFrame : frame;
}

PhysicsConstraintResetTimeline::PhysicsConstraintResetTimeline(size_t frameCount, int constraintIndex)
	: Timeline(frameCount, 1), ConstraintTimeline(), _constraintIndex(constraintIndex) {
	PropertyId ids[] = {propertyId(Property_PhysicsConstraintReset, 0)};
	setPropertyIds(ids, 1);
	_instant = true;
}

int PhysicsConstraintResetTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add,
										  bool mixOut, bool constrained, int lastFrame) {
	SP_UNUSED(events);
	SP_UNUSED(from);
	SP_UNUSED(add);
	SP_UNUSED(mixOut);
	SP_UNUSED(constrained);
	PhysicsConstraint *constraint = NULL;
	if (_constraintIndex != -1) {
		constraint = static_cast<PhysicsConstraint *>(skeleton.getConstraints()[_constraintIndex]);
		if (!constraint->isActive()) return lastFrame;
	}

	Array<float> &frames = _frames;

	if (lastTime > time) {// Apply after lastTime for looped animations.
		apply(skeleton, lastTime, 2147483647.0f, NULL, alpha, MixFrom_Current, false, false, false, lastFrame);
		lastTime = -1.0f;
	} else if (lastTime >= frames[frames.size() - 1])// Last time is after last frame.
		return lastFrame;
	if (time < frames[0]) return lastFrame;

	int frame = 0;
	bool reset = true;
	if (lastTime >= frames[0]) {
		frame = search(frames, lastTime, lastFrame);
		reset = time >= frames[frame + 1];
	}
	if (reset) {
		if (constraint != NULL)
			constraint->reset(skeleton);
		else {
			Array<PhysicsConstraint *> &constraints = skeleton.getPhysicsConstraints();
			for (size_t i = 0, n = constraints.size(); i < n; i++) {
				constraint = constraints[i];
				if (constraint->isActive()) constraint->reset(skeleton);
			}
		}
	}
	return frame;
}
