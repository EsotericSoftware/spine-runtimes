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

#include <spine/TranslateTimeline.h>

#include <spine/Bone.h>
#include <spine/BonePose.h>
#include <spine/MathUtil.h>
#include <spine/Skeleton.h>

using namespace spine;

RTTI_IMPL(TranslateTimeline, BoneTimeline2)

TranslateTimeline::TranslateTimeline(size_t frameCount, size_t bezierCount, int boneIndex)
	: BoneTimeline2(frameCount, bezierCount, boneIndex, Property_X, Property_Y) {
}

int TranslateTimeline::_apply(BonePose &pose, BonePose &setup, float time, float alpha, MixFrom from, bool add, bool mixOut, int lastFrame) {
	SP_UNUSED(mixOut);
	if (time < _frames[0]) {
		switch (from) {
			case MixFrom_Setup:
				pose.setX(setup.getX());
				pose.setY(setup.getY());
				break;
			case MixFrom_First:
				pose.setX(pose.getX() + (setup.getX() - pose.getX()) * alpha);
				pose.setY(pose.getY() + (setup.getY() - pose.getY()) * alpha);
				break;
			default:
				break;
		}
		return lastFrame;
	}

	float x, y;
	int i = getValues(time, lastFrame, x, y);
	if (from == MixFrom_Setup) {
		pose.setX(setup.getX() + x * alpha);
		pose.setY(setup.getY() + y * alpha);
	} else if (add) {
		pose.setX(pose.getX() + x * alpha);
		pose.setY(pose.getY() + y * alpha);
	} else {
		pose.setX(pose.getX() + (setup.getX() + x - pose.getX()) * alpha);
		pose.setY(pose.getY() + (setup.getY() + y - pose.getY()) * alpha);
	}
	return i;
}

RTTI_IMPL(TranslateXTimeline, BoneTimeline1)

TranslateXTimeline::TranslateXTimeline(size_t frameCount, size_t bezierCount, int boneIndex)
	: BoneTimeline1(frameCount, bezierCount, boneIndex, Property_X) {
}

void TranslateXTimeline::_apply(BonePose &pose, BonePose &setup, float time, int frame, float alpha, MixFrom from, bool add, bool mixOut) {
	SP_UNUSED(mixOut);
	pose.setX(getRelativeValue(time, frame, alpha, from, add, pose.getX(), setup.getX()));
}

RTTI_IMPL(TranslateYTimeline, BoneTimeline1)

TranslateYTimeline::TranslateYTimeline(size_t frameCount, size_t bezierCount, int boneIndex)
	: BoneTimeline1(frameCount, bezierCount, boneIndex, Property_Y) {
}

void TranslateYTimeline::_apply(BonePose &pose, BonePose &setup, float time, int frame, float alpha, MixFrom from, bool add, bool mixOut) {
	SP_UNUSED(mixOut);
	pose.setY(getRelativeValue(time, frame, alpha, from, add, pose.getY(), setup.getY()));
}
