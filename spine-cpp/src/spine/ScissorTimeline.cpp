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

#include <spine/ScissorTimeline.h>

#include <spine/Event.h>
#include <spine/ScissorAttachment.h>
#include <spine/Skeleton.h>
#include <spine/Slot.h>
#include <spine/SlotPose.h>

using namespace spine;

RTTI_IMPL_MULTI(ScissorTimeline, CurveTimeline, SlotTimeline)

ScissorTimeline::ScissorTimeline(size_t frameCount, size_t bezierCount, int slotIndex, ScissorAttachment &attachment)
	: CurveTimeline(frameCount, ENTRIES, bezierCount), SlotTimeline(), _slotIndex(slotIndex), _attachment(&attachment) {
	PropertyId ids[] = {propertyId(Property_Scissor, attachment.getId(), slotIndex, 0)};
	setPropertyIds(ids, 1);
}

ScissorTimeline::~ScissorTimeline() {
}

void ScissorTimeline::setFrame(int frame, float time, float width, float height) {
	frame *= ENTRIES;
	_frames[frame] = time;
	_frames[frame + WIDTH] = width;
	_frames[frame + HEIGHT] = height;
}

int ScissorTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						   bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(add);
	SP_UNUSED(alpha);
	SP_UNUSED(mixOut);
	Array<Slot *> &slots = skeleton.getSlots();
	int frame = applyToSlot(skeleton, *slots[_slotIndex], time, alpha, from, constrained, lastFrame);
	Array<int> &timelineSlots = _attachment->getTimelineSlots();
	for (size_t i = 0, n = timelineSlots.size(); i < n; i++) {
		int f = applyToSlot(skeleton, *slots[timelineSlots[i]], time, alpha, from, constrained, lastFrame);
		if (f != lastFrame) frame = f;
	}
	return frame;
}

int ScissorTimeline::applyToSlot(Skeleton &skeleton, Slot &slot, float time, float alpha, MixFrom from, bool constrained, int lastFrame) {
	if (time < _frames[0] && from == MixFrom_Current) return lastFrame;
	SlotPose *pose = timelinePose(skeleton, slot, _attachment, constrained);
	if (pose == NULL) return lastFrame;
	float *setup = pose->getAttachment()->getSetupBlock().buffer();
	float *block = pose->writableBlock().buffer();
	const int w = ScissorAttachment::WIDTH, h = ScissorAttachment::HEIGHT;

	Array<float> &frames = _frames;
	if (time < frames[0]) {
		switch (from) {
			case MixFrom_Setup:
				block[w] = setup[w];
				block[h] = setup[h];
				break;
			case MixFrom_First:
				block[w] += (setup[w] - block[w]) * alpha;
				block[h] += (setup[h] - block[h]) * alpha;
				break;
			default:
				break;
		}
		return lastFrame;
	}

	float width, height;
	int i = search(frames, time, ENTRIES, lastFrame), curveType = (int) _curves[i / ENTRIES];
	switch (curveType) {
		case LINEAR: {
			float before = frames[i];
			width = frames[i + WIDTH];
			height = frames[i + HEIGHT];
			float t = (time - before) / (frames[i + ENTRIES] - before);
			width += (frames[i + ENTRIES + WIDTH] - width) * t;
			height += (frames[i + ENTRIES + HEIGHT] - height) * t;
			break;
		}
		case STEPPED:
			width = frames[i + WIDTH];
			height = frames[i + HEIGHT];
			break;
		default:
			width = getBezierValue(time, i, WIDTH, curveType - BEZIER);
			height = getBezierValue(time, i, HEIGHT, curveType + BEZIER_SIZE - BEZIER);
	}

	if (alpha != 1) {
		float *base = from == MixFrom_Setup ? setup : block;
		width = base[w] + (width - base[w]) * alpha;
		height = base[h] + (height - base[h]) * alpha;
	}
	block[w] = width;
	block[h] = height;
	return i;
}
