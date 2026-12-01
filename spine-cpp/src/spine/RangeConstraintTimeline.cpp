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

#include <spine/RangeConstraintTimeline.h>

#include <spine/Event.h>
#include <spine/RangeConstraint.h>
#include <spine/RangeConstraintData.h>
#include <spine/RangeConstraintPose.h>
#include <spine/Skeleton.h>

#include <string.h>

using namespace spine;

RTTI_IMPL_MULTI(RangeConstraintTimeline, CurveTimeline, ConstraintTimeline)

RangeConstraintTimeline::RangeConstraintTimeline(size_t frameCount, size_t bezierCount, int constraintIndex, int propertyCount)
	: CurveTimeline(frameCount, LIMITS + (propertyCount << 1), bezierCount), ConstraintTimeline(), _constraintIndex(constraintIndex) {
	PropertyId ids[] = {propertyId(Property_RangeConstraint, constraintIndex)};
	setPropertyIds(ids, 1);
}

RangeConstraintTimeline::~RangeConstraintTimeline() {
}

void RangeConstraintTimeline::setFrame(int frame, float time, float softness) {
	frame *= (int) _frameEntries;
	_frames[frame] = time;
	_frames[frame + SOFTNESS] = softness;
}

void RangeConstraintTimeline::setLimits(int frame, int property, float min, float max) {
	frame = frame * (int) _frameEntries + LIMITS + (property << 1);
	_frames[frame] = min;
	_frames[frame + 1] = max;
}

int RangeConstraintTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add,
								   bool mixOut, bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(add);
	SP_UNUSED(mixOut);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	RangeConstraint *constraint = static_cast<RangeConstraint *>(skeleton.getConstraints()[_constraintIndex]);
	if (!constraint->isActive()) return lastFrame;
	RangeConstraintPose &pose = constrained ? constraint->constrain(skeleton) : constraint->getPose();
	RangeConstraintPose &setup = constraint->getData().getSetupPose();
	float *limits = pose.getLimits().buffer(), *setupLimits = setup.getLimits().buffer();
	int entries = (int) _frameEntries, limitCount = entries - LIMITS;

	Array<float> &frames = _frames;
	if (time < frames[0]) {
		switch (from) {
			case MixFrom_Setup:
				pose.setSoftness(setup.getSoftness());
				memcpy(limits, setupLimits, limitCount * sizeof(float));
				break;
			case MixFrom_First:
				pose.setSoftness(pose.getSoftness() + (setup.getSoftness() - pose.getSoftness()) * alpha);
				for (int i = 0; i < limitCount; i++) limits[i] += (setupLimits[i] - limits[i]) * alpha;
				break;
			default:
				break;
		}
		return lastFrame;
	}

	int i = search(frames, time, entries, lastFrame), curveType = (int) _curves[i / entries];
	RangeConstraintPose &base = from == MixFrom_Setup ? setup : pose;
	float *baseLimits = base.getLimits().buffer();
	switch (curveType) {
		case LINEAR: {
			float before = frames[i], t = (time - before) / (frames[i + entries] - before);
			float value = frames[i + SOFTNESS];
			pose.setSoftness(base.getSoftness() + (value + (frames[i + entries + SOFTNESS] - value) * t - base.getSoftness()) * alpha);
			for (int v = 0, f = i + LIMITS; v < limitCount; v++, f++) {
				value = frames[f];
				limits[v] = baseLimits[v] + (value + (frames[f + entries] - value) * t - baseLimits[v]) * alpha;
			}
			break;
		}
		case STEPPED:
			pose.setSoftness(base.getSoftness() + (frames[i + SOFTNESS] - base.getSoftness()) * alpha);
			for (int v = 0, f = i + LIMITS; v < limitCount; v++, f++) limits[v] = baseLimits[v] + (frames[f] - baseLimits[v]) * alpha;
			break;
		default: {
			int bezier = curveType - BEZIER;
			pose.setSoftness(base.getSoftness() + (getBezierValue(time, i, SOFTNESS, bezier) - base.getSoftness()) * alpha);
			for (int v = 0; v < limitCount; v++) {
				bezier += BEZIER_SIZE;
				limits[v] = baseLimits[v] + (getBezierValue(time, i, LIMITS + v, bezier) - baseLimits[v]) * alpha;
			}
		}
	}
	return i;
}

RTTI_IMPL(RangeConstraintMixTimeline, ConstraintTimeline1)

RangeConstraintMixTimeline::RangeConstraintMixTimeline(size_t frameCount, size_t bezierCount, int constraintIndex)
	: ConstraintTimeline1(frameCount, bezierCount, constraintIndex, Property_RangeConstraintMix) {
	_additive = true;
}

RangeConstraintMixTimeline::~RangeConstraintMixTimeline() {
}

int RangeConstraintMixTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add,
									  bool mixOut, bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(mixOut);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	RangeConstraint *constraint = static_cast<RangeConstraint *>(skeleton.getConstraints()[_constraintIndex]);
	if (!constraint->isActive()) return lastFrame;
	RangeConstraintPose &pose = constrained ? constraint->constrain(skeleton) : constraint->getPose();
	int frame = this->frame(time, lastFrame);
	pose.setMix(getAbsoluteValue(time, frame, alpha, from, add, pose.getMix(), constraint->getData().getSetupPose().getMix()));
	return frame < 0 ? lastFrame : frame;
}
