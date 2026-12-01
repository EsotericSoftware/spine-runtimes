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

#include "range_constraint.h"
#include <spine/spine.h>

using namespace spine;

spine_range_constraint spine_range_constraint_create(spine_range_constraint_data data, spine_skeleton skeleton) {
	return (spine_range_constraint) new (__FILE__, __LINE__) RangeConstraint(*((RangeConstraintData *) data), *((Skeleton *) skeleton));
}

void spine_range_constraint_dispose(spine_range_constraint self) {
	delete (RangeConstraint *) self;
}

spine_rtti spine_range_constraint_get_rtti(spine_range_constraint self) {
	RangeConstraint *_self = (RangeConstraint *) self;
	return (spine_rtti) &_self->getRTTI();
}

spine_range_constraint spine_range_constraint_copy(spine_range_constraint self, spine_skeleton skeleton) {
	RangeConstraint *_self = (RangeConstraint *) self;
	return (spine_range_constraint) &_self->copy(*((Skeleton *) skeleton));
}

void spine_range_constraint_apply(spine_range_constraint self, spine_skeleton skeleton, spine_physics physics) {
	RangeConstraint *_self = (RangeConstraint *) self;
	_self->apply(*((Skeleton *) skeleton), (Physics) physics);
}

bool spine_range_constraint_is_source_active(spine_range_constraint self) {
	RangeConstraint *_self = (RangeConstraint *) self;
	return _self->isSourceActive();
}

spine_array_bone spine_range_constraint_get_bones(spine_range_constraint self) {
	RangeConstraint *_self = (RangeConstraint *) self;
	return (spine_array_bone) &_self->getBones();
}

/*@null*/ spine_bone spine_range_constraint_get_relative(spine_range_constraint self) {
	RangeConstraint *_self = (RangeConstraint *) self;
	return (spine_bone) _self->getRelative();
}

void spine_range_constraint_set_relative(spine_range_constraint self, /*@null*/ spine_bone relative) {
	RangeConstraint *_self = (RangeConstraint *) self;
	_self->setRelative((Bone *) relative);
}

spine_range_constraint_data spine_range_constraint_get_data(spine_range_constraint self) {
	RangeConstraint *_self = (RangeConstraint *) self;
	return (spine_range_constraint_data) &_self->getData();
}

bool spine_range_constraint_is_active(spine_range_constraint self) {
	RangeConstraint *_self = (RangeConstraint *) self;
	return _self->isActive();
}

void spine_range_constraint_setup_pose(spine_range_constraint self) {
	RangeConstraint *_self = (RangeConstraint *) self;
	_self->setupPose();
}

spine_range_constraint_pose spine_range_constraint_get_pose(spine_range_constraint self) {
	RangeConstraint *_self = (RangeConstraint *) self;
	return (spine_range_constraint_pose) &_self->getPose();
}

spine_range_constraint_pose spine_range_constraint_get_applied_pose(spine_range_constraint self) {
	RangeConstraint *_self = (RangeConstraint *) self;
	return (spine_range_constraint_pose) &_self->getAppliedPose();
}

spine_range_constraint_pose spine_range_constraint_constrain(spine_range_constraint self, spine_skeleton skeleton) {
	RangeConstraint *_self = (RangeConstraint *) self;
	return (spine_range_constraint_pose) &_self->constrain(*((Skeleton *) skeleton));
}

void spine_range_constraint_reset_constrained(spine_range_constraint self, spine_skeleton skeleton) {
	RangeConstraint *_self = (RangeConstraint *) self;
	_self->resetConstrained(*((Skeleton *) skeleton));
}

void spine_range_constraint_unconstrained(spine_range_constraint self) {
	RangeConstraint *_self = (RangeConstraint *) self;
	_self->unconstrained();
}

spine_rtti spine_range_constraint_rtti(void) {
	return (spine_rtti) &RangeConstraint::rtti;
}
