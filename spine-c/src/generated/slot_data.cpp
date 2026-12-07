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

#include "slot_data.h"
#include <spine/spine.h>

using namespace spine;

spine_slot_data spine_slot_data_create(int index, const char *name, spine_bone_data boneData) {
	return (spine_slot_data) new (__FILE__, __LINE__) SlotData(index, String(name), *((BoneData *) boneData));
}

void spine_slot_data_dispose(spine_slot_data self) {
	delete (SlotData *) self;
}

int spine_slot_data_get_index(spine_slot_data self) {
	SlotData *_self = (SlotData *) self;
	return _self->getIndex();
}

spine_bone_data spine_slot_data_get_bone_data(spine_slot_data self) {
	SlotData *_self = (SlotData *) self;
	return (spine_bone_data) &_self->getBoneData();
}

void spine_slot_data_set_attachment_name(spine_slot_data self, const char *attachmentName) {
	SlotData *_self = (SlotData *) self;
	_self->setAttachmentName(String(attachmentName));
}

const char *spine_slot_data_get_attachment_name(spine_slot_data self) {
	SlotData *_self = (SlotData *) self;
	return _self->getAttachmentName().buffer();
}

spine_array_group_data spine_slot_data_get_groups(spine_slot_data self) {
	SlotData *_self = (SlotData *) self;
	return (spine_array_group_data) &_self->getGroups();
}

spine_blend_mode spine_slot_data_get_blend_mode(spine_slot_data self) {
	SlotData *_self = (SlotData *) self;
	return (spine_blend_mode) _self->getBlendMode();
}

void spine_slot_data_set_blend_mode(spine_slot_data self, spine_blend_mode blendMode) {
	SlotData *_self = (SlotData *) self;
	_self->setBlendMode((BlendMode) blendMode);
}

spine_blend_mode spine_slot_data_get_blend_fallback(spine_slot_data self) {
	SlotData *_self = (SlotData *) self;
	return (spine_blend_mode) _self->getBlendFallback();
}

bool spine_slot_data_set_blend_fallback(spine_slot_data self, spine_blend_mode blendFallback) {
	SlotData *_self = (SlotData *) self;
	return _self->setBlendFallback((BlendMode) blendFallback);
}

bool spine_slot_data_get_blend_spill(spine_slot_data self) {
	SlotData *_self = (SlotData *) self;
	return _self->getBlendSpill();
}

void spine_slot_data_set_blend_spill(spine_slot_data self, bool blendSpill) {
	SlotData *_self = (SlotData *) self;
	_self->setBlendSpill(blendSpill);
}

bool spine_slot_data_get_visible(spine_slot_data self) {
	SlotData *_self = (SlotData *) self;
	return _self->getVisible();
}

void spine_slot_data_set_visible(spine_slot_data self, bool visible) {
	SlotData *_self = (SlotData *) self;
	_self->setVisible(visible);
}

spine_slot_pose spine_slot_data_get_setup_pose(spine_slot_data self) {
	SlotData *_self = (SlotData *) self;
	return (spine_slot_pose) &_self->getSetupPose();
}

const char *spine_slot_data_get_name(spine_slot_data self) {
	SlotData *_self = (SlotData *) self;
	return _self->getName().buffer();
}

bool spine_slot_data_get_skin_required(spine_slot_data self) {
	SlotData *_self = (SlotData *) self;
	return _self->getSkinRequired();
}

void spine_slot_data_set_skin_required(spine_slot_data self, bool skinRequired) {
	SlotData *_self = (SlotData *) self;
	_self->setSkinRequired(skinRequired);
}
