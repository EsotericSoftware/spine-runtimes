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

#include <spine/AttachmentTimeline.h>

#include <spine/Bone.h>
#include <spine/Event.h>
#include <spine/Skeleton.h>
#include <spine/Slot.h>
#include <spine/SlotData.h>
#include <spine/SlotPose.h>

using namespace spine;

RTTI_IMPL_MULTI(AttachmentTimeline, Timeline, SlotTimeline)

AttachmentTimeline::AttachmentTimeline(size_t frameCount, int slotIndex) : Timeline(frameCount, 1), SlotTimeline(), _slotIndex(slotIndex) {
	PropertyId ids[] = {propertyId(Property_Attachment, slotIndex)};
	setPropertyIds(ids, 1);
	_instant = true;

	_attachmentNames.ensureCapacity(frameCount);
	for (size_t i = 0; i < frameCount; ++i) _attachmentNames.add(String());
}

AttachmentTimeline::~AttachmentTimeline() {
}

int AttachmentTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add,
							  bool mixOut, bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(alpha);
	SP_UNUSED(add);
	bool before = mixOut || time < _frames[0];
	if (before && from == MixFrom_Current) return lastFrame;
	Slot *slot = skeleton.getSlots()[_slotIndex];
	if (!slot->getBone().isActive()) return lastFrame;

	const String *name;
	int frame = lastFrame;
	if (before)
		name = &slot->getData().getAttachmentName();
	else {
		frame = search(_frames, time, lastFrame);
		name = &_attachmentNames[frame];
	}
	Attachment *attachment = name->isEmpty() ? NULL : skeleton.getAttachment(_slotIndex, *name);
	if (!constrained)
		slot->getPose().setAttachment(attachment);
	else if (slot->getAppliedPose().getAttachment() != attachment)
		slot->constrain(skeleton).setAttachment(attachment);
	return frame;
}

void AttachmentTimeline::setFrame(int frame, float time, const String &attachmentName) {
	_frames[frame] = time;
	_attachmentNames[frame] = attachmentName;
}

Array<String> &AttachmentTimeline::getAttachmentNames() {
	return _attachmentNames;
}
