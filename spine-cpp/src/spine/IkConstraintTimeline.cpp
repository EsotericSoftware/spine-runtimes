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

#include <spine/IkConstraintTimeline.h>

#include <spine/Event.h>
#include <spine/IkConstraint.h>
#include <spine/IkConstraintData.h>
#include <spine/IkConstraintPose.h>
#include <spine/Skeleton.h>

using namespace spine;

RTTI_IMPL_MULTI(IkConstraintTimeline, CurveTimeline, ConstraintTimeline)

static const int MIX = 1, SOFTNESS = 2, BEND_DIRECTION = 3, COMPRESS = 4, STRETCH = 5;

IkConstraintTimeline::IkConstraintTimeline(size_t frameCount, size_t bezierCount, int constraintIndex)
	: CurveTimeline(frameCount, ENTRIES, bezierCount), ConstraintTimeline(), _constraintIndex(constraintIndex) {
	PropertyId ids[] = {propertyId(Property_IkConstraint, constraintIndex)};
	setPropertyIds(ids, 1);
}

IkConstraintTimeline::~IkConstraintTimeline() {
}

void IkConstraintTimeline::setFrame(int frame, float time, float mix, float softness, int bendDirection, bool compress, bool stretch) {
	frame *= ENTRIES;
	_frames[frame] = time;
	_frames[frame + MIX] = mix;
	_frames[frame + SOFTNESS] = softness;
	_frames[frame + BEND_DIRECTION] = (float) bendDirection;
	_frames[frame + COMPRESS] = compress ? 1.0f : 0.0f;
	_frames[frame + STRETCH] = stretch ? 1.0f : 0.0f;
}

int IkConstraintTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add,
								bool mixOut, bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(add);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	IkConstraint *constraint = static_cast<IkConstraint *>(skeleton.getConstraints()[_constraintIndex]);
	if (!constraint->isActive()) return lastFrame;
	IkConstraintPose &pose = constrained ? constraint->constrain(skeleton) : constraint->getPose();

	Array<float> &frames = _frames;
	if (time < frames[0]) {
		IkConstraintPose &setup = constraint->getData().getSetupPose();
		switch (from) {
			case MixFrom_Setup:
				pose.setMix(setup.getMix());
				pose.setSoftness(setup.getSoftness());
				pose.setBendDirection(setup.getBendDirection());
				pose.setCompress(setup.getCompress());
				pose.setStretch(setup.getStretch());
				break;
			case MixFrom_First:
				pose.setMix(pose.getMix() + (setup.getMix() - pose.getMix()) * alpha);
				pose.setSoftness(pose.getSoftness() + (setup.getSoftness() - pose.getSoftness()) * alpha);
				pose.setBendDirection(setup.getBendDirection());
				pose.setCompress(setup.getCompress());
				pose.setStretch(setup.getStretch());
				break;
			default:
				break;
		}
		return lastFrame;
	}

	float mix, softness;
	int i = search(frames, time, ENTRIES, lastFrame), curveType = (int) _curves[i / ENTRIES];
	switch (curveType) {
		case LINEAR: {
			float before = frames[i];
			mix = frames[i + MIX];
			softness = frames[i + SOFTNESS];
			float t = (time - before) / (frames[i + ENTRIES] - before);
			mix += (frames[i + ENTRIES + MIX] - mix) * t;
			softness += (frames[i + ENTRIES + SOFTNESS] - softness) * t;
			break;
		}
		case STEPPED:
			mix = frames[i + MIX];
			softness = frames[i + SOFTNESS];
			break;
		default:
			mix = getBezierValue(time, i, MIX, curveType - BEZIER);
			softness = getBezierValue(time, i, SOFTNESS, curveType + BEZIER_SIZE - BEZIER);
	}

	IkConstraintPose &basePose = from == MixFrom_Setup ? constraint->getData().getSetupPose() : pose;
	pose.setMix(basePose.getMix() + (mix - basePose.getMix()) * alpha);
	pose.setSoftness(basePose.getSoftness() + (softness - basePose.getSoftness()) * alpha);
	if (mixOut) {
		if (from == MixFrom_Setup) {
			pose.setBendDirection(basePose.getBendDirection());
			pose.setCompress(basePose.getCompress());
			pose.setStretch(basePose.getStretch());
		}
	} else {
		pose.setBendDirection((int) frames[i + BEND_DIRECTION]);
		pose.setCompress(frames[i + COMPRESS] != 0);
		pose.setStretch(frames[i + STRETCH] != 0);
	}
	return i;
}
