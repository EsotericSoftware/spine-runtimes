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

#include <spine/BoneTimeline.h>

#include <spine/Event.h>
#include <spine/Skeleton.h>
#include <spine/Bone.h>
#include <spine/BoneData.h>
#include <spine/BonePose.h>
#include <spine/Property.h>

using namespace spine;

RTTI_IMPL_NOPARENT(BoneTimeline)

RTTI_IMPL_MULTI(BoneTimeline1, CurveTimeline1, BoneTimeline)

BoneTimeline1::BoneTimeline1(size_t frameCount, size_t bezierCount, int boneIndex, Property property)
	: CurveTimeline1(frameCount, bezierCount), BoneTimeline(), _boneIndex(boneIndex) {
	PropertyId ids[] = {propertyId(property, boneIndex)};
	setPropertyIds(ids, 1);
	_additive = true;
}

int BoneTimeline1::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						 bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	Bone *bone = skeleton.getBones()[_boneIndex];
	if (!bone->isActive()) return lastFrame;
	int frame = this->frame(time, lastFrame);
	_apply(constrained ? bone->modifyLocal(skeleton) : bone->getPose(), bone->getData().getSetupPose(), time, frame, alpha, from, add, mixOut);
	return frame < 0 ? lastFrame : frame;
}

RTTI_IMPL_MULTI(BoneTimeline2, CurveTimeline, BoneTimeline)

BoneTimeline2::BoneTimeline2(size_t frameCount, size_t bezierCount, int boneIndex, Property property1, Property property2)
	: CurveTimeline(frameCount, BoneTimeline2::ENTRIES, bezierCount), BoneTimeline(), _boneIndex(boneIndex) {
	PropertyId ids[] = {propertyId(property1, boneIndex), propertyId(property2, boneIndex)};
	setPropertyIds(ids, 2);
	_additive = true;
}

int BoneTimeline2::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						 bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	Bone *bone = skeleton.getBones()[_boneIndex];
	if (!bone->isActive()) return lastFrame;
	return _apply(constrained ? bone->modifyLocal(skeleton) : bone->getPose(), bone->getData().getSetupPose(), time, alpha, from, add, mixOut,
				  lastFrame);
}

void BoneTimeline2::setFrame(size_t frame, float time, float value1, float value2) {
	frame *= ENTRIES;
	_frames[frame] = time;
	_frames[frame + VALUE1] = value1;
	_frames[frame + VALUE2] = value2;
}

int BoneTimeline2::getValues(float time, int lastFrame, float &x, float &y) {
	int i = search(_frames, time, ENTRIES, lastFrame), curveType = (int) _curves[i / ENTRIES];
	switch (curveType) {
		case LINEAR: {
			float before = _frames[i];
			x = _frames[i + VALUE1];
			y = _frames[i + VALUE2];
			float t = (time - before) / (_frames[i + ENTRIES] - before);
			x += (_frames[i + ENTRIES + VALUE1] - x) * t;
			y += (_frames[i + ENTRIES + VALUE2] - y) * t;
			break;
		}
		case STEPPED:
			x = _frames[i + VALUE1];
			y = _frames[i + VALUE2];
			break;
		default:
			x = getBezierValue(time, i, VALUE1, curveType - BEZIER);
			y = getBezierValue(time, i, VALUE2, curveType + BEZIER_SIZE - BEZIER);
	}
	return i;
}
