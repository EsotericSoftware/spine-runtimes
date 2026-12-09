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

#include <spine/BlendTimeline.h>

#include <spine/BlendPose.h>
#include <spine/Bone.h>
#include <spine/Event.h>
#include <spine/Group.h>
#include <spine/GroupData.h>
#include <spine/GroupPose.h>
#include <spine/Skeleton.h>
#include <spine/Slot.h>
#include <spine/SlotData.h>
#include <spine/SlotPose.h>

using namespace spine;

RTTI_IMPL(BlendTimeline, CurveTimeline)

BlendTimeline::BlendTimeline(size_t frameCount, size_t bezierCount) : CurveTimeline(frameCount, ENTRIES, bezierCount) {
}

BlendTimeline::~BlendTimeline() {
}

bool BlendTimeline::setFrame(int frame, float time, BlendMode mode, BlendMode fallback, bool spill, float amount) {
	if (BlendMode_isSpecial(fallback)) return false;
	frame *= ENTRIES;
	_frames[frame] = time;
	_frames[frame + AMOUNT] = amount;
	_frames[frame + BLEND] = (float) ((int) mode | (int) fallback << 5 | (spill ? 1024 : 0));
	return true;
}

float BlendTimeline::amount(float time, int frame) {
	Array<float> &frames = _frames;
	int curveType = (int) _curves[frame / ENTRIES];
	if (curveType != STEPPED && (((int) frames[frame + BLEND] ^ (int) frames[frame + ENTRIES + BLEND]) & 31) != 0) return frames[frame + AMOUNT];
	switch (curveType) {
		case LINEAR: {
			float before = frames[frame], amount = frames[frame + AMOUNT];
			return amount + (time - before) / (frames[frame + ENTRIES] - before) * (frames[frame + ENTRIES + AMOUNT] - amount);
		}
		case STEPPED:
			return frames[frame + AMOUNT];
		default:
			return getBezierValue(time, frame, AMOUNT, curveType - BEZIER);
	}
}

int BlendTimeline::_apply(BlendPose &pose, BlendPose &setup, float time, float alpha, MixFrom from, bool mixOut, int lastFrame) {
	Array<float> &frames = _frames;
	if (time < frames[0]) {
		if (from == MixFrom_Current) return lastFrame;
		if (from == MixFrom_Setup || pose._blendMode != setup._blendMode)
			pose._blendAmount = setup._blendAmount;
		else
			pose._blendAmount += (setup._blendAmount - pose._blendAmount) * alpha;
		pose._blendMode = setup._blendMode;
		pose._blendFallback = setup._blendFallback;
		pose._blendSpill = setup._blendSpill;
		return lastFrame;
	}

	int frame = search(frames, time, ENTRIES, lastFrame), blend = (int) frames[frame + BLEND];
	BlendPose &base = from == MixFrom_Setup ? setup : pose;
	BlendMode mode = (BlendMode) (blend & 31);
	float amount = this->amount(time, frame), baseAmount = base._blendAmount;
	if (mode == base._blendMode) amount = baseAmount + (amount - baseAmount) * alpha;
	if (mixOut) {
		pose._blendAmount = mode == base._blendMode ? amount : baseAmount;
		pose._blendMode = base._blendMode;
		pose._blendFallback = base._blendFallback;
		pose._blendSpill = base._blendSpill;
	} else {
		pose._blendAmount = amount;
		pose._blendMode = mode;
		pose._blendFallback = (BlendMode) (blend >> 5 & 31);
		pose._blendSpill = (blend & 1024) != 0;
	}
	return frame;
}

RTTI_IMPL_MULTI(SlotBlendTimeline, BlendTimeline, SlotTimeline)

SlotBlendTimeline::SlotBlendTimeline(size_t frameCount, size_t bezierCount, int slotIndex)
	: BlendTimeline(frameCount, bezierCount), SlotTimeline(), _slotIndex(slotIndex) {
	PropertyId ids[] = {propertyId(Property_SlotBlend, slotIndex)};
	setPropertyIds(ids, 1);
}

SlotBlendTimeline::~SlotBlendTimeline() {
}

int SlotBlendTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
							 bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(add);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	Slot *slot = skeleton.getSlots()[_slotIndex];
	if (!slot->getBone().isActive()) return lastFrame;
	SlotPose &pose = constrained ? slot->constrain(skeleton) : slot->getPose();
	return _apply(pose, slot->getData().getSetupPose(), time, alpha, from, mixOut, lastFrame);
}

RTTI_IMPL_MULTI(GroupBlendTimeline, BlendTimeline, GroupTimeline)

GroupBlendTimeline::GroupBlendTimeline(size_t frameCount, size_t bezierCount, int groupIndex)
	: BlendTimeline(frameCount, bezierCount), GroupTimeline(), _groupIndex(groupIndex) {
	PropertyId ids[] = {propertyId(Property_GroupBlend, groupIndex)};
	setPropertyIds(ids, 1);
}

GroupBlendTimeline::~GroupBlendTimeline() {
}

int GroupBlendTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add,
							  bool mixOut, bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(add);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	Group *group = skeleton.getGroups()[_groupIndex];
	GroupPose &pose = constrained ? group->constrain(skeleton) : group->getPose();
	return _apply(pose, group->getData().getSetupPose(), time, alpha, from, mixOut, lastFrame);
}
