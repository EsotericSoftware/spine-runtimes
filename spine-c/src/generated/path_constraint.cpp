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

#include "path_constraint.h"
#include <spine/spine.h>

using namespace spine;

spine_path_constraint spine_path_constraint_create(spine_path_constraint_data data, spine_skeleton skeleton) {
	return (spine_path_constraint) new (__FILE__, __LINE__) PathConstraint(*((PathConstraintData *) data), *((Skeleton *) skeleton));
}

void spine_path_constraint_dispose(spine_path_constraint self) {
	delete (PathConstraint *) self;
}

spine_rtti spine_path_constraint_get_rtti(spine_path_constraint self) {
	PathConstraint *_self = (PathConstraint *) self;
	return (spine_rtti) &_self->getRTTI();
}

spine_path_constraint spine_path_constraint_copy(spine_path_constraint self, spine_skeleton skeleton) {
	PathConstraint *_self = (PathConstraint *) self;
	return (spine_path_constraint) &_self->copy(*((Skeleton *) skeleton));
}

void spine_path_constraint_update(spine_path_constraint self, spine_skeleton skeleton, spine_physics physics) {
	PathConstraint *_self = (PathConstraint *) self;
	_self->update(*((Skeleton *) skeleton), (Physics) physics);
}

void spine_path_constraint_sort(spine_path_constraint self, spine_skeleton skeleton) {
	PathConstraint *_self = (PathConstraint *) self;
	_self->sort(*((Skeleton *) skeleton));
}

bool spine_path_constraint_is_source_active(spine_path_constraint self) {
	PathConstraint *_self = (PathConstraint *) self;
	return _self->isSourceActive();
}

spine_array_bone_pose spine_path_constraint_get_bones(spine_path_constraint self) {
	PathConstraint *_self = (PathConstraint *) self;
	return (spine_array_bone_pose) &_self->getBones();
}

spine_slot spine_path_constraint_get_slot(spine_path_constraint self) {
	PathConstraint *_self = (PathConstraint *) self;
	return (spine_slot) &_self->getSlot();
}

void spine_path_constraint_set_slot(spine_path_constraint self, spine_slot slot) {
	PathConstraint *_self = (PathConstraint *) self;
	_self->setSlot(*((Slot *) slot));
}

spine_path_constraint_data spine_path_constraint_get_data(spine_path_constraint self) {
	PathConstraint *_self = (PathConstraint *) self;
	return (spine_path_constraint_data) &_self->getData();
}

spine_path_constraint_pose spine_path_constraint_get_pose(spine_path_constraint self) {
	PathConstraint *_self = (PathConstraint *) self;
	return (spine_path_constraint_pose) &_self->getPose();
}

spine_path_constraint_pose spine_path_constraint_get_applied_pose(spine_path_constraint self) {
	PathConstraint *_self = (PathConstraint *) self;
	return (spine_path_constraint_pose) &_self->getAppliedPose();
}

void spine_path_constraint_reset_constrained(spine_path_constraint self) {
	PathConstraint *_self = (PathConstraint *) self;
	_self->resetConstrained();
}

void spine_path_constraint_constrained(spine_path_constraint self) {
	PathConstraint *_self = (PathConstraint *) self;
	_self->constrained();
}

bool spine_path_constraint_is_pose_equal_to_applied(spine_path_constraint self) {
	PathConstraint *_self = (PathConstraint *) self;
	return _self->isPoseEqualToApplied();
}

bool spine_path_constraint_is_active(spine_path_constraint self) {
	PathConstraint *_self = (PathConstraint *) self;
	return _self->isActive();
}

void spine_path_constraint_set_active(spine_path_constraint self, bool active) {
	PathConstraint *_self = (PathConstraint *) self;
	_self->setActive(active);
}

spine_rtti spine_path_constraint_rtti(void) {
	return (spine_rtti) &PathConstraint::rtti;
}
