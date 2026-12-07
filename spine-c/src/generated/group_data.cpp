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

#include "group_data.h"
#include <spine/spine.h>

using namespace spine;

spine_group_data spine_group_data_create(int index, const char *name) {
	return (spine_group_data) new (__FILE__, __LINE__) GroupData(index, String(name));
}

void spine_group_data_dispose(spine_group_data self) {
	delete (GroupData *) self;
}

int spine_group_data_get_index(spine_group_data self) {
	GroupData *_self = (GroupData *) self;
	return _self->getIndex();
}

/*@null*/ spine_slot_data spine_group_data_get_clip_slot(spine_group_data self) {
	GroupData *_self = (GroupData *) self;
	return (spine_slot_data) _self->getClipSlot();
}

void spine_group_data_set_clip_slot(spine_group_data self, /*@null*/ spine_slot_data clipSlot) {
	GroupData *_self = (GroupData *) self;
	_self->setClipSlot((SlotData *) clipSlot);
}

/*@null*/ spine_group_data spine_group_data_get_clip_group(spine_group_data self) {
	GroupData *_self = (GroupData *) self;
	return (spine_group_data) _self->getClipGroup();
}

void spine_group_data_set_clip_group(spine_group_data self, /*@null*/ spine_group_data clipGroup) {
	GroupData *_self = (GroupData *) self;
	_self->setClipGroup((GroupData *) clipGroup);
}

bool spine_group_data_get_combine(spine_group_data self) {
	GroupData *_self = (GroupData *) self;
	return _self->getCombine();
}

void spine_group_data_set_combine(spine_group_data self, bool combine) {
	GroupData *_self = (GroupData *) self;
	_self->setCombine(combine);
}

spine_blend_mode spine_group_data_get_blend_mode(spine_group_data self) {
	GroupData *_self = (GroupData *) self;
	return (spine_blend_mode) _self->getBlendMode();
}

void spine_group_data_set_blend_mode(spine_group_data self, spine_blend_mode blendMode) {
	GroupData *_self = (GroupData *) self;
	_self->setBlendMode((BlendMode) blendMode);
}

spine_blend_mode spine_group_data_get_blend_fallback(spine_group_data self) {
	GroupData *_self = (GroupData *) self;
	return (spine_blend_mode) _self->getBlendFallback();
}

bool spine_group_data_set_blend_fallback(spine_group_data self, spine_blend_mode blendFallback) {
	GroupData *_self = (GroupData *) self;
	return _self->setBlendFallback((BlendMode) blendFallback);
}

bool spine_group_data_get_blend_spill(spine_group_data self) {
	GroupData *_self = (GroupData *) self;
	return _self->getBlendSpill();
}

void spine_group_data_set_blend_spill(spine_group_data self, bool blendSpill) {
	GroupData *_self = (GroupData *) self;
	_self->setBlendSpill(blendSpill);
}

bool spine_group_data_get_clip_inverse(spine_group_data self) {
	GroupData *_self = (GroupData *) self;
	return _self->getClipInverse();
}

void spine_group_data_set_clip_inverse(spine_group_data self, bool clipInverse) {
	GroupData *_self = (GroupData *) self;
	_self->setClipInverse(clipInverse);
}

bool spine_group_data_get_clip_luminance(spine_group_data self) {
	GroupData *_self = (GroupData *) self;
	return _self->getClipLuminance();
}

void spine_group_data_set_clip_luminance(spine_group_data self, bool clipLuminance) {
	GroupData *_self = (GroupData *) self;
	_self->setClipLuminance(clipLuminance);
}

bool spine_group_data_get_visible(spine_group_data self) {
	GroupData *_self = (GroupData *) self;
	return _self->getVisible();
}

void spine_group_data_set_visible(spine_group_data self, bool visible) {
	GroupData *_self = (GroupData *) self;
	_self->setVisible(visible);
}

spine_group_pose spine_group_data_get_setup_pose(spine_group_data self) {
	GroupData *_self = (GroupData *) self;
	return (spine_group_pose) &_self->getSetupPose();
}

const char *spine_group_data_get_name(spine_group_data self) {
	GroupData *_self = (GroupData *) self;
	return _self->getName().buffer();
}

bool spine_group_data_get_skin_required(spine_group_data self) {
	GroupData *_self = (GroupData *) self;
	return _self->getSkinRequired();
}

void spine_group_data_set_skin_required(spine_group_data self, bool skinRequired) {
	GroupData *_self = (GroupData *) self;
	_self->setSkinRequired(skinRequired);
}
