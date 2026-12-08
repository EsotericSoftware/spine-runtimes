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

#include <spine/Timeline.h>

#include <spine/Attachment.h>
#include <spine/Bone.h>
#include <spine/Event.h>
#include <spine/Skeleton.h>
#include <spine/Slot.h>
#include <spine/SlotPose.h>

using namespace spine;

RTTI_IMPL_NOPARENT(Timeline)

Timeline::Timeline(size_t frameCount, size_t frameEntries)
	: _propertyIds(), _frames(), _frameEntries(frameEntries), _additive(false), _instant(false) {
	_frames.setSize(frameCount * frameEntries, 0);
}

Timeline::~Timeline() {
}

Array<PropertyId> &Timeline::getPropertyIds() {
	return _propertyIds;
}

void Timeline::setPropertyIds(PropertyId propertyIds[], size_t propertyIdsCount) {
	_propertyIds.clear();
	_propertyIds.ensureCapacity(propertyIdsCount);
	for (size_t i = 0; i < propertyIdsCount; i++) {
		_propertyIds.add(propertyIds[i]);
	}
}

PropertyId Timeline::propertyId(Property property, int index) {
	return (PropertyId) (((unsigned long long) property << 58) | (unsigned long long) (long long) index);
}

PropertyId Timeline::propertyId(Property property, int attachmentId, int slotIndex, int blockIndex) {
	return (PropertyId) (((unsigned long long) property << 58) | (((unsigned long long) attachmentId & 0x7FFFFFULL) << 35) |
						 ((unsigned long long) (long long) slotIndex << 15) | (unsigned long long) (long long) blockIndex);
}

size_t Timeline::getFrameCount() {
	return _frames.size() / _frameEntries;
}

Array<float> &Timeline::getFrames() {
	return _frames;
}

size_t Timeline::getFrameEntries() {
	return _frameEntries;
}

float Timeline::getDuration() {
	return _frames[_frames.size() - getFrameEntries()];
}

int Timeline::search(Array<float> &frames, float time, int last) {
	if (frames[last] > time) last = 0;
	int n = (int) frames.size();
	for (int i = last + 1; i < n; i++)
		if (frames[i] > time) return i - 1;
	return n - 1;
}

int Timeline::search(Array<float> &frames, float time, int step, int last) {
	if (frames[last] > time) last = 0;
	int n = (int) frames.size();
	for (int i = last + step; i < n; i += step)
		if (frames[i] > time) return i - step;
	return n - step;
}

SlotPose *Timeline::timelinePose(Skeleton &skeleton, Slot &slot, Attachment *attachment, bool constrained) {
	if (!slot.getBone().isActive()) return NULL;
	SlotPose &pose = constrained ? slot.getAppliedPose() : slot.getPose();
	Attachment *current = pose.getAttachment();
	if (current == NULL || current->getTimelineAttachment() != attachment) return NULL;
	return constrained ? &slot.constrain(skeleton) : &pose;
}
