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

#include <spine/TransformConstraintTimeline.h>

#include <spine/Event.h>
#include <spine/TransformConstraint.h>
#include <spine/TransformConstraintData.h>
#include <spine/TransformConstraintPose.h>
#include <spine/Skeleton.h>

using namespace spine;

RTTI_IMPL_MULTI(TransformConstraintTimeline, CurveTimeline, ConstraintTimeline)

static const int ROTATE = 1, X = 2, Y = 3, SCALEX = 4, SCALEY = 5, SHEARY = 6, DISTANCE = 7, DIRECTION = 8;

TransformConstraintTimeline::TransformConstraintTimeline(size_t frameCount, size_t bezierCount, int constraintIndex)
	: CurveTimeline(frameCount, ENTRIES, bezierCount), ConstraintTimeline(), _constraintIndex(constraintIndex) {
	PropertyId ids[] = {propertyId(Property_TransformConstraint, constraintIndex)};
	setPropertyIds(ids, 1);
	_additive = true;
}

TransformConstraintTimeline::~TransformConstraintTimeline() {
}

void TransformConstraintTimeline::setFrame(int frame, float time, float mixRotate, float mixX, float mixY, float mixScaleX, float mixScaleY,
										   float mixShearY, float mixDistance, float mixDirection) {
	frame *= ENTRIES;
	_frames[frame] = time;
	_frames[frame + ROTATE] = mixRotate;
	_frames[frame + X] = mixX;
	_frames[frame + Y] = mixY;
	_frames[frame + SCALEX] = mixScaleX;
	_frames[frame + SCALEY] = mixScaleY;
	_frames[frame + SHEARY] = mixShearY;
	_frames[frame + DISTANCE] = mixDistance;
	_frames[frame + DIRECTION] = mixDirection;
}

int TransformConstraintTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add,
									   bool mixOut, bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(mixOut);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	TransformConstraint *constraint = static_cast<TransformConstraint *>(skeleton.getConstraints()[_constraintIndex]);
	if (!constraint->isActive()) return lastFrame;
	TransformConstraintPose &pose = constrained ? constraint->constrain(skeleton) : constraint->getPose();

	Array<float> &frames = _frames;
	if (time < frames[0]) {
		TransformConstraintPose &setup = constraint->getData().getSetupPose();
		switch (from) {
			case MixFrom_Setup:
				pose.setMixRotate(setup.getMixRotate());
				pose.setMixX(setup.getMixX());
				pose.setMixY(setup.getMixY());
				pose.setMixScaleX(setup.getMixScaleX());
				pose.setMixScaleY(setup.getMixScaleY());
				pose.setMixShearY(setup.getMixShearY());
				pose.setMixDistance(setup.getMixDistance());
				pose.setMixDirection(setup.getMixDirection());
				break;
			case MixFrom_First:
				pose.setMixRotate(pose.getMixRotate() + (setup.getMixRotate() - pose.getMixRotate()) * alpha);
				pose.setMixX(pose.getMixX() + (setup.getMixX() - pose.getMixX()) * alpha);
				pose.setMixY(pose.getMixY() + (setup.getMixY() - pose.getMixY()) * alpha);
				pose.setMixScaleX(pose.getMixScaleX() + (setup.getMixScaleX() - pose.getMixScaleX()) * alpha);
				pose.setMixScaleY(pose.getMixScaleY() + (setup.getMixScaleY() - pose.getMixScaleY()) * alpha);
				pose.setMixShearY(pose.getMixShearY() + (setup.getMixShearY() - pose.getMixShearY()) * alpha);
				pose.setMixDistance(pose.getMixDistance() + (setup.getMixDistance() - pose.getMixDistance()) * alpha);
				pose.setMixDirection(pose.getMixDirection() + (setup.getMixDirection() - pose.getMixDirection()) * alpha);
				break;
			default:
				break;
		}
		return lastFrame;
	}

	float rotate, x, y, scalex, scaley, sheary, distance, direction;
	int i = search(frames, time, ENTRIES, lastFrame), curveType = (int) _curves[i / ENTRIES];
	switch (curveType) {
		case LINEAR: {
			float before = frames[i];
			rotate = frames[i + ROTATE];
			x = frames[i + X];
			y = frames[i + Y];
			scalex = frames[i + SCALEX];
			scaley = frames[i + SCALEY];
			sheary = frames[i + SHEARY];
			distance = frames[i + DISTANCE];
			direction = frames[i + DIRECTION];
			float t = (time - before) / (frames[i + ENTRIES] - before);
			rotate += (frames[i + ENTRIES + ROTATE] - rotate) * t;
			x += (frames[i + ENTRIES + X] - x) * t;
			y += (frames[i + ENTRIES + Y] - y) * t;
			scalex += (frames[i + ENTRIES + SCALEX] - scalex) * t;
			scaley += (frames[i + ENTRIES + SCALEY] - scaley) * t;
			sheary += (frames[i + ENTRIES + SHEARY] - sheary) * t;
			distance += (frames[i + ENTRIES + DISTANCE] - distance) * t;
			direction += (frames[i + ENTRIES + DIRECTION] - direction) * t;
			break;
		}
		case STEPPED:
			rotate = frames[i + ROTATE];
			x = frames[i + X];
			y = frames[i + Y];
			scalex = frames[i + SCALEX];
			scaley = frames[i + SCALEY];
			sheary = frames[i + SHEARY];
			distance = frames[i + DISTANCE];
			direction = frames[i + DIRECTION];
			break;
		default:
			rotate = getBezierValue(time, i, ROTATE, curveType - BEZIER);
			x = getBezierValue(time, i, X, curveType + BEZIER_SIZE - BEZIER);
			y = getBezierValue(time, i, Y, curveType + BEZIER_SIZE * 2 - BEZIER);
			scalex = getBezierValue(time, i, SCALEX, curveType + BEZIER_SIZE * 3 - BEZIER);
			scaley = getBezierValue(time, i, SCALEY, curveType + BEZIER_SIZE * 4 - BEZIER);
			sheary = getBezierValue(time, i, SHEARY, curveType + BEZIER_SIZE * 5 - BEZIER);
			distance = getBezierValue(time, i, DISTANCE, curveType + BEZIER_SIZE * 6 - BEZIER);
			direction = getBezierValue(time, i, DIRECTION, curveType + BEZIER_SIZE * 7 - BEZIER);
	}

	TransformConstraintPose &basePose = from == MixFrom_Setup ? constraint->getData().getSetupPose() : pose;
	if (add) {
		pose.setMixRotate(basePose.getMixRotate() + rotate * alpha);
		pose.setMixX(basePose.getMixX() + x * alpha);
		pose.setMixY(basePose.getMixY() + y * alpha);
		pose.setMixScaleX(basePose.getMixScaleX() + scalex * alpha);
		pose.setMixScaleY(basePose.getMixScaleY() + scaley * alpha);
		pose.setMixShearY(basePose.getMixShearY() + sheary * alpha);
		pose.setMixDistance(basePose.getMixDistance() + distance * alpha);
		pose.setMixDirection(basePose.getMixDirection() + direction * alpha);
	} else {
		pose.setMixRotate(basePose.getMixRotate() + (rotate - basePose.getMixRotate()) * alpha);
		pose.setMixX(basePose.getMixX() + (x - basePose.getMixX()) * alpha);
		pose.setMixY(basePose.getMixY() + (y - basePose.getMixY()) * alpha);
		pose.setMixScaleX(basePose.getMixScaleX() + (scalex - basePose.getMixScaleX()) * alpha);
		pose.setMixScaleY(basePose.getMixScaleY() + (scaley - basePose.getMixScaleY()) * alpha);
		pose.setMixShearY(basePose.getMixShearY() + (sheary - basePose.getMixShearY()) * alpha);
		pose.setMixDistance(basePose.getMixDistance() + (distance - basePose.getMixDistance()) * alpha);
		pose.setMixDirection(basePose.getMixDirection() + (direction - basePose.getMixDirection()) * alpha);
	}
	return i;
}
