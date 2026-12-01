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

#include <spine/SequenceTimeline.h>

#include <spine/Attachment.h>
#include <spine/Bone.h>
#include <spine/Event.h>
#include <spine/MeshAttachment.h>
#include <spine/RegionAttachment.h>
#include <spine/Skeleton.h>
#include <spine/Slot.h>
#include <spine/SlotPose.h>

using namespace spine;

RTTI_IMPL_MULTI(SequenceTimeline, Timeline, SlotTimeline)

SequenceTimeline::SequenceTimeline(size_t frameCount, int slotIndex, Attachment &attachment)
	: Timeline(frameCount, ENTRIES), SlotTimeline(), _slotIndex(slotIndex), _attachment(&attachment) {
	Sequence *sequence = getSequence(&attachment);
	PropertyId ids[] = {propertyId(Property_Sequence, sequence != NULL ? sequence->getId() : 0, slotIndex, 0)};
	setPropertyIds(ids, 1);
	_instant = true;
}

SequenceTimeline::~SequenceTimeline() {
}

Sequence *SequenceTimeline::getSequence(Attachment *attachment) {
	if (attachment == NULL) return NULL;
	if (attachment->getRTTI().instanceOf(RegionAttachment::rtti)) return &static_cast<RegionAttachment *>(attachment)->getSequence();
	if (attachment->getRTTI().instanceOf(MeshAttachment::rtti)) return &static_cast<MeshAttachment *>(attachment)->getSequence();
	return NULL;
}

void SequenceTimeline::setFrame(int frame, float time, SequenceMode mode, int index, float delay) {
	frame *= ENTRIES;
	_frames[frame] = time;
	_frames[frame + MODE] = (float) (mode | (int) ((unsigned int) index << 4));// Unsigned: a negative index shifts like Java.
	_frames[frame + DELAY] = delay;
}

int SequenceTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
							bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(alpha);
	SP_UNUSED(add);
	Array<Slot *> &slots = skeleton.getSlots();
	if (!_attachment->isTimelineActive(slots, _slotIndex, constrained)) return lastFrame;
	Array<int> &timelineSlots = _attachment->getTimelineSlots();

	Array<float> &frames = _frames;
	if (mixOut || time < frames[0]) {
		if (from != MixFrom_Current) {
			setupPose(skeleton, *slots[_slotIndex], constrained);
			for (size_t i = 0, n = timelineSlots.size(); i < n; ++i) setupPose(skeleton, *slots[timelineSlots[i]], constrained);
		}
		return lastFrame;
	}

	int i = search(frames, time, ENTRIES, lastFrame);
	float before = frames[i];
	int modeAndIndex = (int) frames[i + MODE];
	float delay = frames[i + DELAY];

	applyToSlot(skeleton, *slots[_slotIndex], constrained, time, before, modeAndIndex, delay);
	for (size_t ii = 0, n = timelineSlots.size(); ii < n; ++ii)
		applyToSlot(skeleton, *slots[timelineSlots[ii]], constrained, time, before, modeAndIndex, delay);
	return i;
}

void SequenceTimeline::setupPose(Skeleton &skeleton, Slot &slot, bool constrained) {
	SlotPose *pose = timelinePose(skeleton, slot, _attachment, constrained);
	if (pose != NULL) pose->setSequenceIndex(-1);
}

void SequenceTimeline::applyToSlot(Skeleton &skeleton, Slot &slot, bool constrained, float time, float before, int modeAndIndex, float delay) {
	SlotPose *pose = timelinePose(skeleton, slot, _attachment, constrained);
	if (pose == NULL) return;
	Sequence *sequence = getSequence(pose->getAttachment());
	if (sequence == NULL) return;
	pose->setSequenceIndex(sequence->indexAt(time, (SequenceMode) (modeAndIndex & 0xf), modeAndIndex >> 4, before, delay));
}
