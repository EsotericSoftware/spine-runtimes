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

#include <spine/Attachment.h>

#include <spine/Bone.h>
#include <spine/Slot.h>

#include <assert.h>

using namespace spine;

RTTI_IMPL_NOPARENT(Attachment)

Attachment::Attachment(const String &name) : _name(name), _id(getNextID()), _hasGroups(false), _timelineAttachment(this), _refCount(0) {
	assert(_name.length() > 0);
}

Attachment::~Attachment() {
}

Array<GroupData *> &Attachment::getGroups() {
	return _groups;
}

bool Attachment::hasGroups() const {
	return _hasGroups;
}

void Attachment::setGroups(Array<GroupData *> &groups) {
	_groups.clearAndAddAll(groups);
	_hasGroups = true;
}

void Attachment::clearGroups() {
	_groups.clear();
	_hasGroups = false;
}

const String &Attachment::getName() const {
	return _name;
}

int Attachment::getId() const {
	return _id;
}

Attachment *Attachment::getTimelineAttachment() {
	return _timelineAttachment;
}

void Attachment::setTimelineAttachment(Attachment *attachment) {
	_timelineAttachment = attachment;
}

Array<int> &Attachment::getTimelineSlots() {
	return _timelineSlots;
}

void Attachment::setTimelineSlots(Array<int> &timelineSlots) {
	_timelineSlots.clearAndAddAll(timelineSlots);
}

Array<float> &Attachment::getSetupBlock() {
	static Array<float> empty;
	return empty;
}

bool Attachment::hasSetupBlock() {
	return false;
}

bool Attachment::isTimelineActive(Array<Slot *> &slots, int slotIndex, bool appliedPose) {
	Slot *slot = slots[slotIndex];
	if (slot->getBone().isActive()) {
		Attachment *attachment = appliedPose ? slot->getAppliedPose().getAttachment() : slot->getPose().getAttachment();
		if (attachment != NULL && attachment->getTimelineAttachment() == this) return true;
	}
	for (size_t i = 0, n = _timelineSlots.size(); i < n; ++i) {
		slot = slots[_timelineSlots[i]];
		if (!slot->getBone().isActive()) continue;
		Attachment *attachment = appliedPose ? slot->getAppliedPose().getAttachment() : slot->getPose().getAttachment();
		if (attachment != NULL && attachment->getTimelineAttachment() == this) return true;
	}
	return false;
}

int Attachment::getRefCount() {
	return _refCount;
}

void Attachment::reference() {
	_refCount++;
}

void Attachment::dereference() {
	_refCount--;
}

void Attachment::copyTo(Attachment &other) {
	other._groups.clearAndAddAll(_groups);
	other._hasGroups = _hasGroups;
	other._timelineAttachment = _timelineAttachment;
	other._timelineSlots.clearAndAddAll(_timelineSlots);
}

int Attachment::getNextID() {
	static int nextID = 0;
	return nextID++;
}
