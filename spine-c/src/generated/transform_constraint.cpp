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

#include "transform_constraint.h"
#include <spine/spine.h>

using namespace spine;

spine_transform_constraint spine_transform_constraint_create(spine_transform_constraint_data data, spine_skeleton skeleton) {
	return (spine_transform_constraint) new (__FILE__, __LINE__) TransformConstraint(*((TransformConstraintData *) data), *((Skeleton *) skeleton));
}

void spine_transform_constraint_dispose(spine_transform_constraint self) {
	delete (TransformConstraint *) self;
}

spine_rtti spine_transform_constraint_get_rtti(spine_transform_constraint self) {
	TransformConstraint *_self = (TransformConstraint *) self;
	return (spine_rtti) &_self->getRTTI();
}

spine_transform_constraint spine_transform_constraint_copy(spine_transform_constraint self, spine_skeleton skeleton) {
	TransformConstraint *_self = (TransformConstraint *) self;
	return (spine_transform_constraint) &_self->copy(*((Skeleton *) skeleton));
}

void spine_transform_constraint_apply(spine_transform_constraint self, spine_skeleton skeleton, spine_physics physics) {
	TransformConstraint *_self = (TransformConstraint *) self;
	_self->apply(*((Skeleton *) skeleton), (Physics) physics);
}

bool spine_transform_constraint_is_source_active(spine_transform_constraint self) {
	TransformConstraint *_self = (TransformConstraint *) self;
	return _self->isSourceActive();
}

spine_array_bone spine_transform_constraint_get_bones(spine_transform_constraint self) {
	TransformConstraint *_self = (TransformConstraint *) self;
	return (spine_array_bone) &_self->getBones();
}

/*@null*/ spine_bone spine_transform_constraint_get_source(spine_transform_constraint self) {
	TransformConstraint *_self = (TransformConstraint *) self;
	return (spine_bone) _self->getSource();
}

void spine_transform_constraint_set_source(spine_transform_constraint self, /*@null*/ spine_bone source) {
	TransformConstraint *_self = (TransformConstraint *) self;
	_self->setSource((Bone *) source);
}

/*@null*/ spine_slot spine_transform_constraint_get_source_slot(spine_transform_constraint self) {
	TransformConstraint *_self = (TransformConstraint *) self;
	return (spine_slot) _self->getSourceSlot();
}

void spine_transform_constraint_set_source_slot(spine_transform_constraint self, /*@null*/ spine_slot sourceSlot) {
	TransformConstraint *_self = (TransformConstraint *) self;
	_self->setSourceSlot((Slot *) sourceSlot);
}

/*@null*/ spine_bone spine_transform_constraint_get_relative_source(spine_transform_constraint self) {
	TransformConstraint *_self = (TransformConstraint *) self;
	return (spine_bone) _self->getRelativeSource();
}

void spine_transform_constraint_set_relative_source(spine_transform_constraint self, /*@null*/ spine_bone relativeSource) {
	TransformConstraint *_self = (TransformConstraint *) self;
	_self->setRelativeSource((Bone *) relativeSource);
}

/*@null*/ spine_bone spine_transform_constraint_get_relative_target(spine_transform_constraint self) {
	TransformConstraint *_self = (TransformConstraint *) self;
	return (spine_bone) _self->getRelativeTarget();
}

void spine_transform_constraint_set_relative_target(spine_transform_constraint self, /*@null*/ spine_bone relativeTarget) {
	TransformConstraint *_self = (TransformConstraint *) self;
	_self->setRelativeTarget((Bone *) relativeTarget);
}

spine_transform_constraint_data spine_transform_constraint_get_data(spine_transform_constraint self) {
	TransformConstraint *_self = (TransformConstraint *) self;
	return (spine_transform_constraint_data) &_self->getData();
}

bool spine_transform_constraint_is_active(spine_transform_constraint self) {
	TransformConstraint *_self = (TransformConstraint *) self;
	return _self->isActive();
}

void spine_transform_constraint_setup_pose(spine_transform_constraint self) {
	TransformConstraint *_self = (TransformConstraint *) self;
	_self->setupPose();
}

spine_transform_constraint_pose spine_transform_constraint_get_pose(spine_transform_constraint self) {
	TransformConstraint *_self = (TransformConstraint *) self;
	return (spine_transform_constraint_pose) &_self->getPose();
}

spine_transform_constraint_pose spine_transform_constraint_get_applied_pose(spine_transform_constraint self) {
	TransformConstraint *_self = (TransformConstraint *) self;
	return (spine_transform_constraint_pose) &_self->getAppliedPose();
}

spine_transform_constraint_pose spine_transform_constraint_constrain(spine_transform_constraint self, spine_skeleton skeleton) {
	TransformConstraint *_self = (TransformConstraint *) self;
	return (spine_transform_constraint_pose) &_self->constrain(*((Skeleton *) skeleton));
}

void spine_transform_constraint_reset_constrained(spine_transform_constraint self, spine_skeleton skeleton) {
	TransformConstraint *_self = (TransformConstraint *) self;
	_self->resetConstrained(*((Skeleton *) skeleton));
}

void spine_transform_constraint_unconstrained(spine_transform_constraint self) {
	TransformConstraint *_self = (TransformConstraint *) self;
	_self->unconstrained();
}

spine_rtti spine_transform_constraint_rtti(void) {
	return (spine_rtti) &TransformConstraint::rtti;
}
