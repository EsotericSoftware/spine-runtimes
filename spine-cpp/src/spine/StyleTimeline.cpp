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

#include <spine/StyleTimeline.h>

#include <spine/Attachment.h>
#include <spine/Event.h>
#include <spine/Paint.h>
#include <spine/ShapeAttachment.h>
#include <spine/Skeleton.h>
#include <spine/Slot.h>
#include <spine/SlotPose.h>
#include <spine/Style.h>

#include <string.h>

using namespace spine;

/// The setup block of the pose's attachment, which may be a linked shape of the timeline's.
static inline float *setupBlock(SlotPose &pose) {
	return pose.getAttachment()->getSetupBlock().buffer();
}

static inline float clamp01(float v) {
	return v < 0 ? 0 : (v > 1 ? 1 : v);
}

RTTI_IMPL(StyleTimeline, SlotTimeline)

StyleTimeline::StyleTimeline() {
}

StyleTimeline::~StyleTimeline() {
}

// StyleTimeline1

RTTI_IMPL_MULTI2(StyleTimeline1, CurveTimeline1, StyleTimeline, SlotTimeline)

StyleTimeline1::StyleTimeline1(size_t frameCount, size_t bezierCount, int slotIndex, ShapeAttachment &attachment, int blockIndex)
	: CurveTimeline1(frameCount, bezierCount), StyleTimeline(), _slotIndex(slotIndex), _blockIndex(blockIndex), _attachment(&attachment) {
	PropertyId ids[] = {propertyId(Property_Style, attachment.getId(), slotIndex, blockIndex)};
	setPropertyIds(ids, 1);
}

StyleTimeline1::~StyleTimeline1() {
}

int StyleTimeline1::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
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

int StyleTimeline1::applyToSlot(Skeleton &skeleton, Slot &slot, float time, float alpha, MixFrom from, bool constrained, int lastFrame) {
	if (time < _frames[0] && from == MixFrom_Current) return lastFrame;
	SlotPose *pose = timelinePose(skeleton, slot, _attachment, constrained);
	if (pose == NULL) return lastFrame;
	float *block = pose->writableBlock().buffer();
	int frame = this->frame(time, lastFrame);
	block[_blockIndex] = getAbsoluteValue(time, frame, alpha, from, false, block[_blockIndex], setupBlock(*pose)[_blockIndex]);
	return frame < 0 ? lastFrame : frame;
}

// StyleColorTimeline

RTTI_IMPL_MULTI2(StyleColorTimeline, CurveTimeline, StyleTimeline, SlotTimeline)

StyleColorTimeline::StyleColorTimeline(size_t frameCount, size_t bezierCount, int slotIndex, ShapeAttachment &attachment, int blockIndex)
	: CurveTimeline(frameCount, ENTRIES, bezierCount), StyleTimeline(), _slotIndex(slotIndex), _blockIndex(blockIndex), _attachment(&attachment) {
	PropertyId ids[] = {propertyId(Property_Style, attachment.getId(), slotIndex, blockIndex)};
	setPropertyIds(ids, 1);
}

StyleColorTimeline::~StyleColorTimeline() {
}

void StyleColorTimeline::setFrame(int frame, float time, float r, float g, float b, float a) {
	frame *= ENTRIES;
	_frames[frame] = time;
	_frames[frame + 1] = r;
	_frames[frame + 2] = g;
	_frames[frame + 3] = b;
	_frames[frame + 4] = a;
}

int StyleColorTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add,
							  bool mixOut, bool constrained, int lastFrame) {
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

int StyleColorTimeline::applyToSlot(Skeleton &skeleton, Slot &slot, float time, float alpha, MixFrom from, bool constrained, int lastFrame) {
	enum {
		R = 1,
		G = 2,
		B = 3,
		A = 4
	};
	if (time < _frames[0] && from == MixFrom_Current) return lastFrame;
	SlotPose *pose = timelinePose(skeleton, slot, _attachment, constrained);
	if (pose == NULL) return lastFrame;
	float *setup = setupBlock(*pose);
	float *block = pose->writableBlock().buffer();
	int bi = _blockIndex;

	Array<float> &frames = _frames;
	if (time < frames[0]) {
		switch (from) {
			case MixFrom_Setup:
				block[bi] = setup[bi];
				block[bi + 1] = setup[bi + 1];
				block[bi + 2] = setup[bi + 2];
				block[bi + 3] = setup[bi + 3];
				break;
			case MixFrom_First:
				block[bi] += (setup[bi] - block[bi]) * alpha;
				block[bi + 1] += (setup[bi + 1] - block[bi + 1]) * alpha;
				block[bi + 2] += (setup[bi + 2] - block[bi + 2]) * alpha;
				block[bi + 3] += (setup[bi + 3] - block[bi + 3]) * alpha;
				break;
			default:
				break;
		}
		return lastFrame;
	}

	float r, g, b, a;
	int i = search(frames, time, ENTRIES, lastFrame), curveType = (int) _curves[i / ENTRIES];
	switch (curveType) {
		case LINEAR: {
			float before = frames[i];
			r = frames[i + R];
			g = frames[i + G];
			b = frames[i + B];
			a = frames[i + A];
			float t = (time - before) / (frames[i + ENTRIES] - before);
			r += (frames[i + ENTRIES + R] - r) * t;
			g += (frames[i + ENTRIES + G] - g) * t;
			b += (frames[i + ENTRIES + B] - b) * t;
			a += (frames[i + ENTRIES + A] - a) * t;
			break;
		}
		case STEPPED:
			r = frames[i + R];
			g = frames[i + G];
			b = frames[i + B];
			a = frames[i + A];
			break;
		default:
			r = getBezierValue(time, i, R, curveType - BEZIER);
			g = getBezierValue(time, i, G, curveType + BEZIER_SIZE - BEZIER);
			b = getBezierValue(time, i, B, curveType + BEZIER_SIZE * 2 - BEZIER);
			a = getBezierValue(time, i, A, curveType + BEZIER_SIZE * 3 - BEZIER);
	}

	if (alpha != 1) {
		if (from == MixFrom_Setup) {
			r = setup[bi] + (r - setup[bi]) * alpha;
			g = setup[bi + 1] + (g - setup[bi + 1]) * alpha;
			b = setup[bi + 2] + (b - setup[bi + 2]) * alpha;
			a = setup[bi + 3] + (a - setup[bi + 3]) * alpha;
		} else {
			r = block[bi] + (r - block[bi]) * alpha;
			g = block[bi + 1] + (g - block[bi + 1]) * alpha;
			b = block[bi + 2] + (b - block[bi + 2]) * alpha;
			a = block[bi + 3] + (a - block[bi + 3]) * alpha;
		}
	}
	block[bi] = clamp01(r);
	block[bi + 1] = clamp01(g);
	block[bi + 2] = clamp01(b);
	block[bi + 3] = clamp01(a);
	return i;
}

// StyleArrayTimeline

RTTI_IMPL_MULTI2(StyleArrayTimeline, PercentTimeline, StyleTimeline, SlotTimeline)

StyleArrayTimeline::StyleArrayTimeline(size_t frameCount, size_t bezierCount, int slotIndex, ShapeAttachment &attachment, int blockIndex, int count)
	: PercentTimeline(frameCount, bezierCount), StyleTimeline(), _slotIndex(slotIndex), _blockIndex(blockIndex), _count(count),
	  _attachment(&attachment) {
	PropertyId ids[] = {propertyId(Property_Style, attachment.getId(), slotIndex, blockIndex)};
	setPropertyIds(ids, 1);
	_values.ensureCapacity(frameCount);
	for (size_t i = 0; i < frameCount; ++i) {
		Array<float> vec;
		_values.add(vec);
	}
}

StyleArrayTimeline::~StyleArrayTimeline() {
}

void StyleArrayTimeline::setFrame(int frame, float time, Array<float> &values) {
	_frames[frame] = time;
	_values[frame].clearAndAddAll(values);
}

int StyleArrayTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add,
							  bool mixOut, bool constrained, int lastFrame) {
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

int StyleArrayTimeline::applyToSlot(Skeleton &skeleton, Slot &slot, float time, float alpha, MixFrom from, bool constrained, int lastFrame) {
	if (time < _frames[0] && from == MixFrom_Current) return lastFrame;
	SlotPose *pose = timelinePose(skeleton, slot, _attachment, constrained);
	if (pose == NULL) return lastFrame;
	float *setup = setupBlock(*pose);
	float *block = pose->writableBlock().buffer();
	int i = _blockIndex, count = _count;

	Array<float> &frames = _frames;
	if (time < frames[0]) {
		switch (from) {
			case MixFrom_Setup:
				memcpy(block + i, setup + i, count * sizeof(float));
				break;
			case MixFrom_First:
				for (int v = 0; v < count; v++) block[i + v] += (setup[i + v] - block[i + v]) * alpha;
				break;
			default:
				break;
		}
		return lastFrame;
	}

	float *v1, *v2;
	float percent;
	int frame = (int) frames.size() - 1;
	if (time >= frames[frame]) {// Time is after last frame.
		percent = 0;
		v1 = _values[frame].buffer();
		v2 = v1;
	} else {
		frame = search(frames, time, lastFrame);
		percent = getCurvePercent(time, frame);
		v1 = _values[frame].buffer();
		v2 = _values[frame + 1].buffer();
	}

	if (alpha == 1) {
		if (percent == 0)
			memcpy(block + i, v1, count * sizeof(float));
		else {
			for (int v = 0; v < count; v++) {
				float value = v1[v];
				block[i + v] = value + (v2[v] - value) * percent;
			}
		}
	} else {
		float *baseValues = from == MixFrom_Setup ? setup : block;
		for (int v = 0; v < count; v++) {
			float value = v1[v], b = baseValues[i + v];
			block[i + v] = b + (value + (v2[v] - value) * percent - b) * alpha;
		}
	}
	return frame;
}

// StyleBoolTimeline

RTTI_IMPL_MULTI2(StyleBoolTimeline, Timeline, StyleTimeline, SlotTimeline)

StyleBoolTimeline::StyleBoolTimeline(size_t frameCount, int slotIndex, ShapeAttachment &attachment, int blockIndex)
	: Timeline(frameCount, ENTRIES), StyleTimeline(), _slotIndex(slotIndex), _blockIndex(blockIndex), _attachment(&attachment) {
	PropertyId ids[] = {propertyId(Property_Style, attachment.getId(), slotIndex, blockIndex)};
	setPropertyIds(ids, 1);
	_instant = true;
}

StyleBoolTimeline::~StyleBoolTimeline() {
}

void StyleBoolTimeline::setFrame(int frame, float time, bool value) {
	frame *= ENTRIES;
	_frames[frame] = time;
	_frames[frame + 1] = value ? 1.0f : 0.0f;
}

int StyleBoolTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
							 bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(add);
	SP_UNUSED(alpha);
	SP_UNUSED(mixOut);
	Array<Slot *> &slots = skeleton.getSlots();
	int frame = applyToSlot(skeleton, *slots[_slotIndex], time, from, mixOut, constrained, lastFrame);
	Array<int> &timelineSlots = _attachment->getTimelineSlots();
	for (size_t i = 0, n = timelineSlots.size(); i < n; i++) {
		int f = applyToSlot(skeleton, *slots[timelineSlots[i]], time, from, mixOut, constrained, lastFrame);
		if (f != lastFrame) frame = f;
	}
	return frame;
}

int StyleBoolTimeline::applyToSlot(Skeleton &skeleton, Slot &slot, float time, MixFrom from, bool mixOut, bool constrained, int lastFrame) {
	bool before = mixOut || time < _frames[0];
	if (before && from == MixFrom_Current) return lastFrame;
	SlotPose *pose = timelinePose(skeleton, slot, _attachment, constrained);
	if (pose == NULL) return lastFrame;
	if (before) {
		pose->writableBlock()[_blockIndex] = setupBlock(*pose)[_blockIndex];
		return lastFrame;
	}
	int i = search(_frames, time, ENTRIES, lastFrame);
	pose->writableBlock()[_blockIndex] = _frames[i + 1];
	return i;
}

// StyleSequenceTimeline

RTTI_IMPL_MULTI2(StyleSequenceTimeline, Timeline, StyleTimeline, SlotTimeline)

StyleSequenceTimeline::StyleSequenceTimeline(size_t frameCount, int slotIndex, ShapeAttachment &attachment, int blockIndex)
	: Timeline(frameCount, ENTRIES), StyleTimeline(), _slotIndex(slotIndex), _blockIndex(blockIndex), _attachment(&attachment) {
	PropertyId ids[] = {propertyId(Property_Style, attachment.getId(), slotIndex, blockIndex)};
	setPropertyIds(ids, 1);
	_instant = true;
}

StyleSequenceTimeline::~StyleSequenceTimeline() {
}

void StyleSequenceTimeline::setFrame(int frame, float time, SequenceMode mode, int index, float delay) {
	frame *= ENTRIES;
	_frames[frame] = time;
	_frames[frame + MODE] = (float) (mode | (int) ((unsigned int) index << 4));// Unsigned: a negative index shifts like Java.
	_frames[frame + DELAY] = delay;
}

int StyleSequenceTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add,
								 bool mixOut, bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(add);
	SP_UNUSED(alpha);
	SP_UNUSED(mixOut);
	Array<Slot *> &slots = skeleton.getSlots();
	int frame = applyToSlot(skeleton, *slots[_slotIndex], time, from, mixOut, constrained, lastFrame);
	Array<int> &timelineSlots = _attachment->getTimelineSlots();
	for (size_t i = 0, n = timelineSlots.size(); i < n; i++) {
		int f = applyToSlot(skeleton, *slots[timelineSlots[i]], time, from, mixOut, constrained, lastFrame);
		if (f != lastFrame) frame = f;
	}
	return frame;
}

int StyleSequenceTimeline::applyToSlot(Skeleton &skeleton, Slot &slot, float time, MixFrom from, bool mixOut, bool constrained, int lastFrame) {
	Array<float> &frames = _frames;
	bool before = mixOut || time < frames[0];
	if (before && from == MixFrom_Current) return lastFrame;
	SlotPose *pose = timelinePose(skeleton, slot, _attachment, constrained);
	if (pose == NULL) return lastFrame;
	if (before) {
		pose->writableBlock()[_blockIndex] = setupBlock(*pose)[_blockIndex];
		return lastFrame;
	}

	int i = search(frames, time, ENTRIES, lastFrame);
	int modeAndIndex = (int) frames[i + MODE];
	Sequence *seq = sequence(*pose);
	if (seq == NULL) return i;// No sequence at the block index.
	pose->writableBlock()[_blockIndex] = (float) seq->indexAt(time, (SequenceMode) (modeAndIndex & 0xf), modeAndIndex >> 4, frames[i],
															  frames[i + DELAY]);
	return i;
}

Sequence *StyleSequenceTimeline::sequence(SlotPose &pose) {
	Array<Style *> &styles = static_cast<ShapeAttachment *>(pose.getAttachment())->getStyles();
	for (size_t i = 0, n = styles.size(); i < n; i++) {
		Style *style = styles[i];
		int blockTexture = style->getBlockTexture();
		if (blockTexture != -1 && blockTexture + Style::TEXTURE_SEQUENCE == _blockIndex) return style->getTexture()->getSequence();
	}
	return NULL;
}
