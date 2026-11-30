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

#include "path_constraint_data.h"
#include <spine/spine.h>

using namespace spine;

spine_path_constraint_data spine_path_constraint_data_create(const char *name) {
	return (spine_path_constraint_data) new (__FILE__, __LINE__) PathConstraintData(String(name));
}

void spine_path_constraint_data_dispose(spine_path_constraint_data self) {
	delete (PathConstraintData *) self;
}

spine_rtti spine_path_constraint_data_get_rtti(spine_path_constraint_data self) {
	PathConstraintData *_self = (PathConstraintData *) self;
	return (spine_rtti) &_self->getRTTI();
}

spine_constraint spine_path_constraint_data_create_method(spine_path_constraint_data self, spine_skeleton skeleton) {
	PathConstraintData *_self = (PathConstraintData *) self;
	return (spine_constraint) &_self->create(*((Skeleton *) skeleton));
}

spine_array_bone_data spine_path_constraint_data_get_bones(spine_path_constraint_data self) {
	PathConstraintData *_self = (PathConstraintData *) self;
	return (spine_array_bone_data) &_self->getBones();
}

spine_slot_data spine_path_constraint_data_get_slot(spine_path_constraint_data self) {
	PathConstraintData *_self = (PathConstraintData *) self;
	return (spine_slot_data) &_self->getSlot();
}

void spine_path_constraint_data_set_slot(spine_path_constraint_data self, spine_slot_data slot) {
	PathConstraintData *_self = (PathConstraintData *) self;
	_self->setSlot(*((SlotData *) slot));
}

spine_position_mode spine_path_constraint_data_get_position_mode(spine_path_constraint_data self) {
	PathConstraintData *_self = (PathConstraintData *) self;
	return (spine_position_mode) _self->getPositionMode();
}

void spine_path_constraint_data_set_position_mode(spine_path_constraint_data self, spine_position_mode positionMode) {
	PathConstraintData *_self = (PathConstraintData *) self;
	_self->setPositionMode((PositionMode) positionMode);
}

spine_spacing_mode spine_path_constraint_data_get_spacing_mode(spine_path_constraint_data self) {
	PathConstraintData *_self = (PathConstraintData *) self;
	return (spine_spacing_mode) _self->getSpacingMode();
}

void spine_path_constraint_data_set_spacing_mode(spine_path_constraint_data self, spine_spacing_mode spacingMode) {
	PathConstraintData *_self = (PathConstraintData *) self;
	_self->setSpacingMode((SpacingMode) spacingMode);
}

spine_rotate_mode spine_path_constraint_data_get_rotate_mode(spine_path_constraint_data self) {
	PathConstraintData *_self = (PathConstraintData *) self;
	return (spine_rotate_mode) _self->getRotateMode();
}

void spine_path_constraint_data_set_rotate_mode(spine_path_constraint_data self, spine_rotate_mode rotateMode) {
	PathConstraintData *_self = (PathConstraintData *) self;
	_self->setRotateMode((RotateMode) rotateMode);
}

float spine_path_constraint_data_get_offset_rotation(spine_path_constraint_data self) {
	PathConstraintData *_self = (PathConstraintData *) self;
	return _self->getOffsetRotation();
}

void spine_path_constraint_data_set_offset_rotation(spine_path_constraint_data self, float offsetRotation) {
	PathConstraintData *_self = (PathConstraintData *) self;
	_self->setOffsetRotation(offsetRotation);
}

const char *spine_path_constraint_data_get_name(spine_path_constraint_data self) {
	PathConstraintData *_self = (PathConstraintData *) self;
	return _self->getName().buffer();
}

bool spine_path_constraint_data_get_skin_required(spine_path_constraint_data self) {
	PathConstraintData *_self = (PathConstraintData *) self;
	return _self->getSkinRequired();
}

spine_path_constraint_pose spine_path_constraint_data_get_setup_pose(spine_path_constraint_data self) {
	PathConstraintData *_self = (PathConstraintData *) self;
	return (spine_path_constraint_pose) &_self->getSetupPose();
}

void spine_path_constraint_data_set_skin_required(spine_path_constraint_data self, bool skinRequired) {
	PathConstraintData *_self = (PathConstraintData *) self;
	_self->setSkinRequired(skinRequired);
}

spine_rtti spine_path_constraint_data_rtti(void) {
	return (spine_rtti) &PathConstraintData::rtti;
}
