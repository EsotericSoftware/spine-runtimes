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

#include <spine/DeformTimeline.h>

#include <spine/Bone.h>
#include <spine/Event.h>
#include <spine/Skeleton.h>
#include <spine/Slot.h>
#include <spine/SlotPose.h>
#include <spine/VertexAttachment.h>

#include <string.h>

using namespace spine;

RTTI_IMPL_MULTI(DeformTimeline, PercentTimeline, SlotTimeline)

DeformTimeline::DeformTimeline(size_t frameCount, size_t bezierCount, int slotIndex, VertexAttachment &attachment)
	: PercentTimeline(frameCount, bezierCount), SlotTimeline(), _slotIndex(slotIndex), _attachment(&attachment) {
	PropertyId ids[] = {propertyId(Property_Deform, attachment.getId(), slotIndex, 0)};
	setPropertyIds(ids, 1);
	_additive = true;

	_vertices.ensureCapacity(frameCount);
	for (size_t i = 0; i < frameCount; ++i) {
		Array<float> vec;
		_vertices.add(vec);
	}
}

DeformTimeline::~DeformTimeline() {
}

void DeformTimeline::setFrame(int frame, float time, Array<float> &vertices) {
	_frames[frame] = time;
	_vertices[frame].clearAndAddAll(vertices);
}

Array<Array<float>> &DeformTimeline::getVertices() {
	return _vertices;
}

VertexAttachment &DeformTimeline::getAttachment() {
	return *_attachment;
}

int DeformTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(mixOut);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	Array<Slot *> &slots = skeleton.getSlots();
	if (!_attachment->isTimelineActive(slots, _slotIndex, constrained)) return lastFrame;
	Array<int> &timelineSlots = _attachment->getTimelineSlots();

	Array<float> &frames = _frames;
	if (time < frames[0]) {
		applyBeforeFirst(skeleton, *slots[_slotIndex], constrained, alpha, from);
		for (size_t i = 0, n = timelineSlots.size(); i < n; ++i) applyBeforeFirst(skeleton, *slots[timelineSlots[i]], constrained, alpha, from);
		return lastFrame;
	}

	Array<float> *v1, *v2;
	float percent;
	int frame = (int) frames.size() - 1;
	if (time >= frames[frame]) {
		percent = 0;
		v1 = &_vertices[frame];
		v2 = NULL;
	} else {
		frame = search(frames, time, lastFrame);
		percent = getCurvePercent(time, frame);
		v1 = &_vertices[frame];
		v2 = &_vertices[frame + 1];
	}

	size_t vertexCount = _vertices[0].size();
	applyToSlot(skeleton, *slots[_slotIndex], constrained, *v1, v2, percent, vertexCount, alpha, from, add);
	for (size_t i = 0, n = timelineSlots.size(); i < n; ++i)
		applyToSlot(skeleton, *slots[timelineSlots[i]], constrained, *v1, v2, percent, vertexCount, alpha, from, add);
	return frame;
}

void DeformTimeline::applyBeforeFirst(Skeleton &skeleton, Slot &slot, bool constrained, float alpha, MixFrom from) {
	SlotPose *pose = timelinePose(skeleton, slot, _attachment, constrained);
	if (pose == NULL) return;
	if (pose->getDeform().size() == 0) from = MixFrom_Setup;
	switch (from) {
		case MixFrom_Setup:
			pose->writableDeform(false).clear();
			break;
		case MixFrom_First: {
			if (alpha == 1) {
				pose->writableDeform(false).clear();
				return;
			}
			size_t vertexCount = _vertices[0].size();
			Array<float> &deform = pose->writableDeform(true).setSize(vertexCount, 0);
			VertexAttachment *vertexAttachment = static_cast<VertexAttachment *>(pose->getAttachment());
			size_t split = vertexAttachment->getUnweightedVertexCount();
			Array<float> &setupVertices = vertexAttachment->getVertices();
			for (size_t i = 0; i < split; i++) deform[i] += (setupVertices[i] - deform[i]) * alpha;
			alpha = 1 - alpha;
			for (size_t i = split; i < vertexCount; i++) deform[i] *= alpha;
			break;
		}
		default:
			break;
	}
}

void DeformTimeline::applyToSlot(Skeleton &skeleton, Slot &slot, bool constrained, Array<float> &v1Array, Array<float> *v2Array, float percent,
								 size_t vertexCount, float alpha, MixFrom from, bool add) {
	SlotPose *pose = timelinePose(skeleton, slot, _attachment, constrained);
	if (pose == NULL) return;
	VertexAttachment *vertexAttachment = static_cast<VertexAttachment *>(pose->getAttachment());
	if (pose->getDeform().size() == 0) from = MixFrom_Setup;
	bool fromSetup = from == MixFrom_Setup;
	float *deform = pose->writableDeform(!fromSetup && (add || alpha != 1)).setSize(vertexCount, 0).buffer();
	size_t split = vertexAttachment->getUnweightedVertexCount();
	float *v1 = v1Array.buffer();

	if (v2Array == NULL) {// Time is after last frame.
		if (alpha == 1) {
			if (add && !fromSetup) {// No alpha.
				float *setupVertices = vertexAttachment->getVertices().buffer();
				for (size_t i = 0; i < split; i++) deform[i] += v1[i] - setupVertices[i];
				for (size_t i = split; i < vertexCount; i++) deform[i] += v1[i];
			} else// Positions or offsets, no alpha.
				memcpy(deform, v1, vertexCount * sizeof(float));
		} else if (fromSetup) {// With alpha.
			float *setupVertices = vertexAttachment->getVertices().buffer();
			for (size_t i = 0; i < split; i++) {
				float setup = setupVertices[i];
				deform[i] = setup + (v1[i] - setup) * alpha;
			}
			for (size_t i = split; i < vertexCount; i++) deform[i] = v1[i] * alpha;
		} else if (add) {// With alpha.
			float *setupVertices = vertexAttachment->getVertices().buffer();
			for (size_t i = 0; i < split; i++) deform[i] += (v1[i] - setupVertices[i]) * alpha;
			for (size_t i = split; i < vertexCount; i++) deform[i] += v1[i] * alpha;
		} else {// Positions or offsets, with alpha.
			for (size_t i = 0; i < vertexCount; i++) deform[i] += (v1[i] - deform[i]) * alpha;
		}
	} else {// Between frames.
		float *v2 = v2Array->buffer();
		if (alpha == 1) {
			if (add && !fromSetup) {// No alpha.
				float *setupVertices = vertexAttachment->getVertices().buffer();
				for (size_t i = 0; i < split; i++) {
					float prev = v1[i];
					deform[i] += prev + (v2[i] - prev) * percent - setupVertices[i];
				}
				for (size_t i = split; i < vertexCount; i++) {
					float prev = v1[i];
					deform[i] += prev + (v2[i] - prev) * percent;
				}
			} else if (percent == 0)
				memcpy(deform, v1, vertexCount * sizeof(float));
			else {// Positions or offsets, no alpha.
				for (size_t i = 0; i < vertexCount; i++) {
					float prev = v1[i];
					deform[i] = prev + (v2[i] - prev) * percent;
				}
			}
		} else if (fromSetup) {// With alpha.
			float *setupVertices = vertexAttachment->getVertices().buffer();
			for (size_t i = 0; i < split; i++) {
				float prev = v1[i], setup = setupVertices[i];
				deform[i] = setup + (prev + (v2[i] - prev) * percent - setup) * alpha;
			}
			for (size_t i = split; i < vertexCount; i++) {
				float prev = v1[i];
				deform[i] = (prev + (v2[i] - prev) * percent) * alpha;
			}
		} else if (add) {// With alpha.
			float *setupVertices = vertexAttachment->getVertices().buffer();
			for (size_t i = 0; i < split; i++) {
				float prev = v1[i];
				deform[i] += (prev + (v2[i] - prev) * percent - setupVertices[i]) * alpha;
			}
			for (size_t i = split; i < vertexCount; i++) {
				float prev = v1[i];
				deform[i] += (prev + (v2[i] - prev) * percent) * alpha;
			}
		} else {// Positions or offsets, with alpha.
			for (size_t i = 0; i < vertexCount; i++) {
				float prev = v1[i];
				deform[i] += (prev + (v2[i] - prev) * percent - deform[i]) * alpha;
			}
		}
	}
}
