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

#include <spine/PathConstraintMixTimeline.h>

#include <spine/Event.h>
#include <spine/PathConstraint.h>
#include <spine/PathConstraintData.h>
#include <spine/PathConstraintPose.h>
#include <spine/Skeleton.h>

using namespace spine;

RTTI_IMPL_MULTI(PathConstraintMixTimeline, CurveTimeline, ConstraintTimeline)

static const int ROTATE = 1, X = 2, Y = 3;

PathConstraintMixTimeline::PathConstraintMixTimeline(size_t frameCount, size_t bezierCount, int constraintIndex)
	: CurveTimeline(frameCount, ENTRIES, bezierCount), ConstraintTimeline(), _constraintIndex(constraintIndex) {
	PropertyId ids[] = {propertyId(Property_PathConstraintMix, constraintIndex)};
	setPropertyIds(ids, 1);
}

PathConstraintMixTimeline::~PathConstraintMixTimeline() {
}

void PathConstraintMixTimeline::setFrame(int frame, float time, float mixRotate, float mixX, float mixY) {
	frame <<= 2;
	_frames[frame] = time;
	_frames[frame + ROTATE] = mixRotate;
	_frames[frame + X] = mixX;
	_frames[frame + Y] = mixY;
}

int PathConstraintMixTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add,
									 bool mixOut, bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(mixOut);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	PathConstraint *constraint = static_cast<PathConstraint *>(skeleton.getConstraints()[_constraintIndex]);
	if (!constraint->isActive()) return lastFrame;
	PathConstraintPose &pose = constrained ? constraint->constrain(skeleton) : constraint->getPose();

	Array<float> &frames = _frames;
	if (time < frames[0]) {
		PathConstraintPose &setup = constraint->getData().getSetupPose();
		switch (from) {
			case MixFrom_Setup:
				pose.setMixRotate(setup.getMixRotate());
				pose.setMixX(setup.getMixX());
				pose.setMixY(setup.getMixY());
				break;
			case MixFrom_First:
				pose.setMixRotate(pose.getMixRotate() + (setup.getMixRotate() - pose.getMixRotate()) * alpha);
				pose.setMixX(pose.getMixX() + (setup.getMixX() - pose.getMixX()) * alpha);
				pose.setMixY(pose.getMixY() + (setup.getMixY() - pose.getMixY()) * alpha);
				break;
			default:
				break;
		}
		return lastFrame;
	}

	float rotate, x, y;
	int i = search(frames, time, ENTRIES, lastFrame), curveType = (int) _curves[i >> 2];
	switch (curveType) {
		case LINEAR: {
			float before = frames[i];
			rotate = frames[i + ROTATE];
			x = frames[i + X];
			y = frames[i + Y];
			float t = (time - before) / (frames[i + ENTRIES] - before);
			rotate += (frames[i + ENTRIES + ROTATE] - rotate) * t;
			x += (frames[i + ENTRIES + X] - x) * t;
			y += (frames[i + ENTRIES + Y] - y) * t;
			break;
		}
		case STEPPED:
			rotate = frames[i + ROTATE];
			x = frames[i + X];
			y = frames[i + Y];
			break;
		default:
			rotate = getBezierValue(time, i, ROTATE, curveType - BEZIER);
			x = getBezierValue(time, i, X, curveType + BEZIER_SIZE - BEZIER);
			y = getBezierValue(time, i, Y, curveType + BEZIER_SIZE * 2 - BEZIER);
	}

	PathConstraintPose &basePose = from == MixFrom_Setup ? constraint->getData().getSetupPose() : pose;
	if (add) {
		pose.setMixRotate(basePose.getMixRotate() + rotate * alpha);
		pose.setMixX(basePose.getMixX() + x * alpha);
		pose.setMixY(basePose.getMixY() + y * alpha);
	} else {
		pose.setMixRotate(basePose.getMixRotate() + (rotate - basePose.getMixRotate()) * alpha);
		pose.setMixX(basePose.getMixX() + (x - basePose.getMixX()) * alpha);
		pose.setMixY(basePose.getMixY() + (y - basePose.getMixY()) * alpha);
	}
	return i;
}
