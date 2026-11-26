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

#include <spine/Skin.h>

#include <spine/Attachment.h>
#include <spine/ConstraintData.h>
#include <spine/MeshAttachment.h>
#include <spine/Skeleton.h>
#include <spine/Slot.h>

#include <assert.h>

using namespace spine;

SkinEntry::SkinEntry(size_t slotIndex, const String &placeholder, Attachment *attachment)
	: _slotIndex(slotIndex), _placeholder(placeholder), _attachment(attachment) {
	assert(!_placeholder.isEmpty());
}

size_t SkinEntry::getSlotIndex() const {
	return _slotIndex;
}

const String &SkinEntry::getPlaceholder() const {
	return _placeholder;
}

Attachment *SkinEntry::getAttachment() const {
	return _attachment;
}

static void disposeAttachment(Attachment *attachment) {
	if (!attachment) return;
	attachment->dereference();
	if (attachment->getRefCount() == 0) delete attachment;
}

Skin::Skin(const String &name) : _name(name), _color(0.99607843f, 0.61960787f, 0.30980393f, 1) {
	assert(!_name.isEmpty());
}

Skin::~Skin() {
	clear();
}

SkinEntry *Skin::find(size_t slotIndex, const String &placeholder) {
	for (size_t i = 0, n = _attachments.size(); i < n; i++) {
		SkinEntry *entry = _attachments[i];
		if (entry->_slotIndex == slotIndex && entry->_placeholder == placeholder) return entry;
	}
	return NULL;
}

void Skin::setAttachment(size_t slotIndex, const String &placeholder, Attachment *attachment) {
	assert(attachment);
	SkinEntry *entry = find(slotIndex, placeholder);
	attachment->reference();
	if (entry) {
		disposeAttachment(entry->_attachment);
		entry->_attachment = attachment;
	} else
		_attachments.add(new (__FILE__, __LINE__) SkinEntry(slotIndex, placeholder, attachment));
}

void Skin::addBonesAndConstraints(Skin &other) {
	Array<BoneData *> &bones = other.getBones();
	for (size_t i = 0, n = bones.size(); i < n; i++)
		if (!_bones.contains(bones[i])) _bones.add(bones[i]);

	Array<ConstraintData *> &constraints = other.getConstraints();
	for (size_t i = 0, n = constraints.size(); i < n; i++)
		if (!_constraints.contains(constraints[i])) _constraints.add(constraints[i]);
}

void Skin::addSkin(Skin &other) {
	addBonesAndConstraints(other);
	_attachments.ensureCapacity(_attachments.size() + other._attachments.size());
	for (size_t i = 0, n = other._attachments.size(); i < n; i++) {
		SkinEntry *entry = other._attachments[i];
		setAttachment(entry->_slotIndex, entry->_placeholder, entry->_attachment);
	}
}

void Skin::copySkin(Skin &other) {
	addBonesAndConstraints(other);
	_attachments.ensureCapacity(_attachments.size() + other._attachments.size());
	for (size_t i = 0, n = other._attachments.size(); i < n; i++) {
		SkinEntry *entry = other._attachments[i];
		Attachment *attachment = entry->_attachment;
		if (attachment->getRTTI().isExactly(MeshAttachment::rtti))
			setAttachment(entry->_slotIndex, entry->_placeholder, &static_cast<MeshAttachment *>(attachment)->newLinkedMesh());
		else
			setAttachment(entry->_slotIndex, entry->_placeholder, &attachment->copy());
	}
}

Attachment *Skin::getAttachment(size_t slotIndex, const String &placeholder) {
	SkinEntry *entry = find(slotIndex, placeholder);
	return entry ? entry->_attachment : NULL;
}

void Skin::removeAttachment(size_t slotIndex, const String &placeholder) {
	for (size_t i = 0, n = _attachments.size(); i < n; i++) {
		SkinEntry *entry = _attachments[i];
		if (entry->_slotIndex == slotIndex && entry->_placeholder == placeholder) {
			disposeAttachment(entry->_attachment);
			delete entry;
			_attachments.removeAt(i);
			return;
		}
	}
}

Array<SkinEntry *> &Skin::getAttachments() {
	return _attachments;
}

void Skin::getAttachments(size_t slotIndex, Array<SkinEntry *> &attachments) {
	for (size_t i = 0, n = _attachments.size(); i < n; i++)
		if (_attachments[i]->_slotIndex == slotIndex) attachments.add(_attachments[i]);
}

void Skin::findNamesForSlot(size_t slotIndex, Array<String> &names) {
	for (size_t i = 0, n = _attachments.size(); i < n; i++)
		if (_attachments[i]->_slotIndex == slotIndex) names.add(_attachments[i]->_placeholder);
}

void Skin::findAttachmentsForSlot(size_t slotIndex, Array<Attachment *> &attachments) {
	for (size_t i = 0, n = _attachments.size(); i < n; i++)
		if (_attachments[i]->_slotIndex == slotIndex) attachments.add(_attachments[i]->_attachment);
}

void Skin::clear() {
	for (size_t i = 0, n = _attachments.size(); i < n; i++) {
		SkinEntry *entry = _attachments[i];
		disposeAttachment(entry->_attachment);
		delete entry;
	}
	_attachments.clear();
	_bones.clear();
	_constraints.clear();
}

Array<ConstraintData *> &Skin::getConstraints() {
	return _constraints;
}

Array<BoneData *> &Skin::getBones() {
	return _bones;
}

const String &Skin::getName() const {
	return _name;
}

Color &Skin::getColor() {
	return _color;
}

void Skin::attachAll(Skeleton &skeleton, Skin &oldSkin) {
	Array<Slot *> &slots = skeleton.getSlots();
	for (size_t i = 0, n = oldSkin._attachments.size(); i < n; i++) {
		SkinEntry *entry = oldSkin._attachments[i];
		Slot *slot = slots[entry->_slotIndex];
		if (slot->getPose().getAttachment() == entry->_attachment) {
			Attachment *attachment = getAttachment(entry->_slotIndex, entry->_placeholder);
			if (attachment) slot->getPose().setAttachment(attachment);
		}
	}
}
