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

#include "slot_pose.h"
#include <spine/spine.h>

using namespace spine;

spine_slot_pose spine_slot_pose_create(void) {
	return (spine_slot_pose) new (__FILE__, __LINE__) SlotPose();
}

void spine_slot_pose_dispose(spine_slot_pose self) {
	delete (SlotPose *) self;
}

void spine_slot_pose_set(spine_slot_pose self, spine_slot_pose pose) {
	SlotPose *_self = (SlotPose *) self;
	_self->set(*((SlotPose *) pose));
}

spine_color spine_slot_pose_get_color(spine_slot_pose self) {
	SlotPose *_self = (SlotPose *) self;
	return (spine_color) &_self->getColor();
}

spine_color spine_slot_pose_get_dark_color(spine_slot_pose self) {
	SlotPose *_self = (SlotPose *) self;
	return (spine_color) &_self->getDarkColor();
}

bool spine_slot_pose_has_dark_color(spine_slot_pose self) {
	SlotPose *_self = (SlotPose *) self;
	return _self->hasDarkColor();
}

void spine_slot_pose_set_has_dark_color(spine_slot_pose self, bool hasDarkColor) {
	SlotPose *_self = (SlotPose *) self;
	_self->setHasDarkColor(hasDarkColor);
}

/*@null*/ spine_attachment spine_slot_pose_get_attachment(spine_slot_pose self) {
	SlotPose *_self = (SlotPose *) self;
	return (spine_attachment) _self->getAttachment();
}

void spine_slot_pose_set_attachment(spine_slot_pose self, /*@null*/ spine_attachment attachment) {
	SlotPose *_self = (SlotPose *) self;
	_self->setAttachment((Attachment *) attachment);
}

int spine_slot_pose_get_sequence_index(spine_slot_pose self) {
	SlotPose *_self = (SlotPose *) self;
	return _self->getSequenceIndex();
}

void spine_slot_pose_set_sequence_index(spine_slot_pose self, int sequenceIndex) {
	SlotPose *_self = (SlotPose *) self;
	_self->setSequenceIndex(sequenceIndex);
}

spine_array_float spine_slot_pose_get_deform(spine_slot_pose self) {
	SlotPose *_self = (SlotPose *) self;
	return (spine_array_float) &_self->getDeform();
}

spine_array_float spine_slot_pose_writable_deform(spine_slot_pose self, bool copy) {
	SlotPose *_self = (SlotPose *) self;
	return (spine_array_float) &_self->writableDeform(copy);
}

spine_array_float spine_slot_pose_get_block(spine_slot_pose self) {
	SlotPose *_self = (SlotPose *) self;
	return (spine_array_float) &_self->getBlock();
}

bool spine_slot_pose_has_block(spine_slot_pose self) {
	SlotPose *_self = (SlotPose *) self;
	return _self->hasBlock();
}

void spine_slot_pose_set_block_value(spine_slot_pose self, int blockIndex, float value) {
	SlotPose *_self = (SlotPose *) self;
	_self->setBlockValue(blockIndex, value);
}

spine_array_float spine_slot_pose_writable_block(spine_slot_pose self) {
	SlotPose *_self = (SlotPose *) self;
	return (spine_array_float) &_self->writableBlock();
}

void spine_slot_pose_setup_pose_block(spine_slot_pose self) {
	SlotPose *_self = (SlotPose *) self;
	_self->setupPoseBlock();
}

spine_blend_mode spine_slot_pose_get_blend_mode(spine_slot_pose self) {
	SlotPose *_self = (SlotPose *) self;
	return (spine_blend_mode) _self->getBlendMode();
}

void spine_slot_pose_set_blend_mode(spine_slot_pose self, spine_blend_mode blendMode) {
	SlotPose *_self = (SlotPose *) self;
	_self->setBlendMode((BlendMode) blendMode);
}

spine_blend_mode spine_slot_pose_get_blend_fallback(spine_slot_pose self) {
	SlotPose *_self = (SlotPose *) self;
	return (spine_blend_mode) _self->getBlendFallback();
}

bool spine_slot_pose_set_blend_fallback(spine_slot_pose self, spine_blend_mode blendFallback) {
	SlotPose *_self = (SlotPose *) self;
	return _self->setBlendFallback((BlendMode) blendFallback);
}

bool spine_slot_pose_get_blend_spill(spine_slot_pose self) {
	SlotPose *_self = (SlotPose *) self;
	return _self->getBlendSpill();
}

void spine_slot_pose_set_blend_spill(spine_slot_pose self, bool blendSpill) {
	SlotPose *_self = (SlotPose *) self;
	_self->setBlendSpill(blendSpill);
}

float spine_slot_pose_get_blend_amount(spine_slot_pose self) {
	SlotPose *_self = (SlotPose *) self;
	return _self->getBlendAmount();
}

void spine_slot_pose_set_blend_amount(spine_slot_pose self, float blendAmount) {
	SlotPose *_self = (SlotPose *) self;
	_self->setBlendAmount(blendAmount);
}
