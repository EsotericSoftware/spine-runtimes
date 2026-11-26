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

#include <spine/ScaleTimeline.h>

#include <spine/Bone.h>
#include <spine/BonePose.h>
#include <spine/MathUtil.h>
#include <spine/Skeleton.h>

using namespace spine;

RTTI_IMPL(ScaleTimeline, BoneTimeline2)

ScaleTimeline::ScaleTimeline(size_t frameCount, size_t bezierCount, int boneIndex)
	: BoneTimeline2(frameCount, bezierCount, boneIndex, Property_ScaleX, Property_ScaleY) {
}

int ScaleTimeline::_apply(BonePose &pose, BonePose &setup, float time, float alpha, MixFrom from, bool add, bool mixOut, int lastFrame) {
	if (time < _frames[0]) {
		switch (from) {
			case MixFrom_Setup:
				pose.setScaleX(setup.getScaleX());
				pose.setScaleY(setup.getScaleY());
				break;
			case MixFrom_First:
				pose.setScaleX(pose.getScaleX() + (setup.getScaleX() - pose.getScaleX()) * alpha);
				pose.setScaleY(pose.getScaleY() + (setup.getScaleY() - pose.getScaleY()) * alpha);
				break;
			default:
				break;
		}
		return lastFrame;
	}

	float x, y;
	int i = getValues(time, lastFrame, x, y);
	x *= setup.getScaleX();
	y *= setup.getScaleY();

	if (alpha == 1 && !add) {
		pose.setScaleX(x);
		pose.setScaleY(y);
	} else {
		float bx, by;
		if (from == MixFrom_Setup) {
			bx = setup.getScaleX();
			by = setup.getScaleY();
		} else {
			bx = pose.getScaleX();
			by = pose.getScaleY();
		}
		if (add) {
			pose.setScaleX(bx + (x - setup.getScaleX()) * alpha);
			pose.setScaleY(by + (y - setup.getScaleY()) * alpha);
		} else if (mixOut) {
			pose.setScaleX(bx + (MathUtil::abs(x) * MathUtil::sign(bx) - bx) * alpha);
			pose.setScaleY(by + (MathUtil::abs(y) * MathUtil::sign(by) - by) * alpha);
		} else {
			bx = MathUtil::abs(bx) * MathUtil::sign(x);
			by = MathUtil::abs(by) * MathUtil::sign(y);
			pose.setScaleX(bx + (x - bx) * alpha);
			pose.setScaleY(by + (y - by) * alpha);
		}
	}
	return i;
}

RTTI_IMPL(ScaleXTimeline, BoneTimeline1)

ScaleXTimeline::ScaleXTimeline(size_t frameCount, size_t bezierCount, int boneIndex)
	: BoneTimeline1(frameCount, bezierCount, boneIndex, Property_ScaleX) {
}

void ScaleXTimeline::_apply(BonePose &pose, BonePose &setup, float time, int frame, float alpha, MixFrom from, bool add, bool mixOut) {
	SP_UNUSED(mixOut);
	pose.setScaleX(getScaleValue(time, frame, alpha, from, add, mixOut, pose.getScaleX(), setup.getScaleX()));
}

RTTI_IMPL(ScaleYTimeline, BoneTimeline1)

ScaleYTimeline::ScaleYTimeline(size_t frameCount, size_t bezierCount, int boneIndex)
	: BoneTimeline1(frameCount, bezierCount, boneIndex, Property_ScaleY) {
}

void ScaleYTimeline::_apply(BonePose &pose, BonePose &setup, float time, int frame, float alpha, MixFrom from, bool add, bool mixOut) {
	SP_UNUSED(mixOut);
	pose.setScaleY(getScaleValue(time, frame, alpha, from, add, mixOut, pose.getScaleY(), setup.getScaleY()));
}
