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
	: _slotIndex(slotIndex), _placeholder(placeholder), _attachment(attachment), _hash(0), _next(NULL) {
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

Skin::Skin(const String &name) : _name(name), _shift(28), _color(0.99607843f, 0.61960787f, 0.30980393f, 1) {
	assert(!_name.isEmpty());
	_table.setSize(16, NULL);
}

int Skin::hash(size_t slotIndex, const String &placeholder) {
	// FNV-1a of the placeholder, combined with the slot index and spread with the golden ratio like the reference runtime.
	unsigned int h = 2166136261u;
	const char *chars = placeholder.buffer();
	for (size_t i = 0, n = placeholder.length(); i < n; i++) {
		h ^= (unsigned char) chars[i];
		h *= 16777619u;
	}
	return (int) ((h + (unsigned int) slotIndex * 37u) * 0x9E3779B9u);
}

Skin::~Skin() {
	clear();
}

SkinEntry *Skin::find(size_t slotIndex, const String &placeholder) {
	int h = hash(slotIndex, placeholder);
	for (SkinEntry *entry = _table[(unsigned int) h >> _shift]; entry; entry = entry->_next)
		if (entry->_hash == h && entry->_slotIndex == slotIndex && entry->_placeholder == placeholder) return entry;
	return NULL;
}

void Skin::add(SkinEntry *entry) {
	entry->_hash = hash(entry->_slotIndex, entry->_placeholder);
	_attachments.add(entry);
	if (_attachments.size() <= _table.size())
		link(entry);
	else
		ensureCapacity(_attachments.size());
}

void Skin::ensureCapacity(size_t size) {
	size_t length = _table.size();
	if (size <= length) return;
	do {
		length <<= 1;
		_shift--;
	} while (length < size);
	_table.clear();
	_table.setSize(length, NULL);
	for (size_t i = 0, n = _attachments.size(); i < n; i++) link(_attachments[i]);
}

void Skin::link(SkinEntry *entry) {
	size_t i = (unsigned int) entry->_hash >> _shift;
	entry->_next = _table[i];
	_table[i] = entry;
}

void Skin::setAttachment(size_t slotIndex, const String &placeholder, Attachment *attachment) {
	assert(attachment);
	SkinEntry *entry = find(slotIndex, placeholder);
	attachment->reference();
	if (entry) {
		disposeAttachment(entry->_attachment);
		entry->_attachment = attachment;
	} else
		add(new (__FILE__, __LINE__) SkinEntry(slotIndex, placeholder, attachment));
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
	ensureCapacity(_attachments.size() + other._attachments.size());
	for (size_t i = 0, n = other._attachments.size(); i < n; i++) {
		SkinEntry *entry = other._attachments[i];
		setAttachment(entry->_slotIndex, entry->_placeholder, entry->_attachment);
	}
}

void Skin::copySkin(Skin &other) {
	addBonesAndConstraints(other);
	ensureCapacity(_attachments.size() + other._attachments.size());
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
	int h = hash(slotIndex, placeholder);
	size_t index = (unsigned int) h >> _shift;
	for (SkinEntry *entry = _table[index], *previous = NULL; entry; previous = entry, entry = entry->_next) {
		if (entry->_hash == h && entry->_slotIndex == slotIndex && entry->_placeholder == placeholder) {
			if (previous == NULL)
				_table[index] = entry->_next;
			else
				previous->_next = entry->_next;
			// Unordered removal, like the reference runtime: the last entry takes the removed entry's place.
			int i = _attachments.indexOf(entry);
			size_t last = _attachments.size() - 1;
			_attachments[i] = _attachments[last];
			_attachments.removeAt(last);
			disposeAttachment(entry->_attachment);
			delete entry;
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
	for (size_t i = 0, n = _table.size(); i < n; i++) _table[i] = NULL;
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
