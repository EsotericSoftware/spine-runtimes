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

#include <spine/GroupClipTimeline.h>

#include <spine/Event.h>
#include <spine/Group.h>
#include <spine/GroupData.h>
#include <spine/GroupPose.h>
#include <spine/Skeleton.h>

using namespace spine;

RTTI_IMPL_MULTI(GroupClipTimeline, CurveTimeline, GroupTimeline)

GroupClipTimeline::GroupClipTimeline(size_t frameCount, size_t bezierCount, int groupIndex)
	: CurveTimeline(frameCount, ENTRIES, bezierCount), GroupTimeline(), _groupIndex(groupIndex) {
	PropertyId ids[] = {propertyId(Property_GroupClip, groupIndex)};
	setPropertyIds(ids, 1);
}

GroupClipTimeline::~GroupClipTimeline() {
}

void GroupClipTimeline::setFrame(int frame, float time, float threshold, float softness) {
	frame *= ENTRIES;
	_frames[frame] = time;
	_frames[frame + THRESHOLD] = threshold;
	_frames[frame + SOFTNESS] = softness;
}

int GroupClipTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
							 bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(add);
	SP_UNUSED(mixOut);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	Group *group = skeleton.getGroups()[_groupIndex];
	GroupPose &pose = constrained ? group->constrain(skeleton) : group->getPose();
	GroupPose &setup = group->getData().getSetupPose();

	Array<float> &frames = _frames;
	if (time < frames[0]) {
		switch (from) {
			case MixFrom_Setup:
				pose.setClipThreshold(setup.getClipThreshold());
				pose.setClipSoftness(setup.getClipSoftness());
				break;
			case MixFrom_First:
				pose.setClipThreshold(pose.getClipThreshold() + (setup.getClipThreshold() - pose.getClipThreshold()) * alpha);
				pose.setClipSoftness(pose.getClipSoftness() + (setup.getClipSoftness() - pose.getClipSoftness()) * alpha);
				break;
			default:
				break;
		}
		return lastFrame;
	}

	float threshold, softness;
	int i = search(frames, time, ENTRIES, lastFrame), curveType = (int) _curves[i / ENTRIES];
	switch (curveType) {
		case LINEAR: {
			float before = frames[i];
			threshold = frames[i + THRESHOLD];
			softness = frames[i + SOFTNESS];
			float t = (time - before) / (frames[i + ENTRIES] - before);
			threshold += (frames[i + ENTRIES + THRESHOLD] - threshold) * t;
			softness += (frames[i + ENTRIES + SOFTNESS] - softness) * t;
			break;
		}
		case STEPPED:
			threshold = frames[i + THRESHOLD];
			softness = frames[i + SOFTNESS];
			break;
		default:
			threshold = getBezierValue(time, i, THRESHOLD, curveType - BEZIER);
			softness = getBezierValue(time, i, SOFTNESS, curveType + BEZIER_SIZE - BEZIER);
	}

	GroupPose &base = from == MixFrom_Setup ? setup : pose;
	float baseThreshold = base.getClipThreshold(), baseSoftness = base.getClipSoftness();
	pose.setClipThreshold(baseThreshold + (threshold - baseThreshold) * alpha);
	pose.setClipSoftness(baseSoftness + (softness - baseSoftness) * alpha);
	return i;
}
