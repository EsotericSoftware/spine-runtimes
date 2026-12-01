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

#include "skin.h"
#include <spine/spine.h>

using namespace spine;

spine_skin spine_skin_create(const char *name) {
	return (spine_skin) new (__FILE__, __LINE__) Skin(String(name));
}

void spine_skin_dispose(spine_skin self) {
	delete (Skin *) self;
}

void spine_skin_set_attachment(spine_skin self, size_t slotIndex, const char *placeholder, /*@null*/ spine_attachment attachment) {
	Skin *_self = (Skin *) self;
	_self->setAttachment(slotIndex, String(placeholder), (Attachment *) attachment);
}

void spine_skin_add_skin(spine_skin self, spine_skin other) {
	Skin *_self = (Skin *) self;
	_self->addSkin(*((Skin *) other));
}

void spine_skin_copy_skin(spine_skin self, spine_skin other) {
	Skin *_self = (Skin *) self;
	_self->copySkin(*((Skin *) other));
}

/*@null*/ spine_attachment spine_skin_get_attachment(spine_skin self, size_t slotIndex, const char *placeholder) {
	Skin *_self = (Skin *) self;
	return (spine_attachment) _self->getAttachment(slotIndex, String(placeholder));
}

void spine_skin_remove_attachment(spine_skin self, size_t slotIndex, const char *placeholder) {
	Skin *_self = (Skin *) self;
	_self->removeAttachment(slotIndex, String(placeholder));
}

spine_array_skin_entry spine_skin_get_attachments_1(spine_skin self) {
	Skin *_self = (Skin *) self;
	return (spine_array_skin_entry) &_self->getAttachments();
}

void spine_skin_get_attachments_2(spine_skin self, size_t slotIndex, spine_array_skin_entry attachments) {
	Skin *_self = (Skin *) self;
	_self->getAttachments(slotIndex, *((Array<SkinEntry *> *) attachments));
}

void spine_skin_find_attachments_for_slot(spine_skin self, size_t slotIndex, spine_array_attachment attachments) {
	Skin *_self = (Skin *) self;
	_self->findAttachmentsForSlot(slotIndex, *((Array<Attachment *> *) attachments));
}

void spine_skin_clear(spine_skin self) {
	Skin *_self = (Skin *) self;
	_self->clear();
}

spine_array_bone_data spine_skin_get_bones(spine_skin self) {
	Skin *_self = (Skin *) self;
	return (spine_array_bone_data) &_self->getBones();
}

spine_array_constraint_data spine_skin_get_constraints(spine_skin self) {
	Skin *_self = (Skin *) self;
	return (spine_array_constraint_data) &_self->getConstraints();
}

const char *spine_skin_get_name(spine_skin self) {
	Skin *_self = (Skin *) self;
	return _self->getName().buffer();
}

spine_color spine_skin_get_color(spine_skin self) {
	Skin *_self = (Skin *) self;
	return (spine_color) &_self->getColor();
}
