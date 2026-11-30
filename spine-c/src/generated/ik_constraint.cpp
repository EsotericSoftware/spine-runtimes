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

#include "ik_constraint.h"
#include <spine/spine.h>

using namespace spine;

spine_ik_constraint spine_ik_constraint_create(spine_ik_constraint_data data, spine_skeleton skeleton) {
	return (spine_ik_constraint) new (__FILE__, __LINE__) IkConstraint(*((IkConstraintData *) data), *((Skeleton *) skeleton));
}

void spine_ik_constraint_dispose(spine_ik_constraint self) {
	delete (IkConstraint *) self;
}

spine_rtti spine_ik_constraint_get_rtti(spine_ik_constraint self) {
	IkConstraint *_self = (IkConstraint *) self;
	return (spine_rtti) &_self->getRTTI();
}

spine_ik_constraint spine_ik_constraint_copy(spine_ik_constraint self, spine_skeleton skeleton) {
	IkConstraint *_self = (IkConstraint *) self;
	return (spine_ik_constraint) &_self->copy(*((Skeleton *) skeleton));
}

void spine_ik_constraint_update(spine_ik_constraint self, spine_skeleton skeleton, spine_physics physics) {
	IkConstraint *_self = (IkConstraint *) self;
	_self->update(*((Skeleton *) skeleton), (Physics) physics);
}

void spine_ik_constraint_sort(spine_ik_constraint self, spine_skeleton skeleton) {
	IkConstraint *_self = (IkConstraint *) self;
	_self->sort(*((Skeleton *) skeleton));
}

bool spine_ik_constraint_is_source_active(spine_ik_constraint self) {
	IkConstraint *_self = (IkConstraint *) self;
	return _self->isSourceActive();
}

spine_array_bone_pose spine_ik_constraint_get_bones(spine_ik_constraint self) {
	IkConstraint *_self = (IkConstraint *) self;
	return (spine_array_bone_pose) &_self->getBones();
}

spine_bone spine_ik_constraint_get_target(spine_ik_constraint self) {
	IkConstraint *_self = (IkConstraint *) self;
	return (spine_bone) &_self->getTarget();
}

void spine_ik_constraint_set_target(spine_ik_constraint self, spine_bone inValue) {
	IkConstraint *_self = (IkConstraint *) self;
	_self->setTarget(*((Bone *) inValue));
}

void spine_ik_constraint_apply_1(spine_skeleton skeleton, spine_bone_pose bone, float targetX, float targetY, bool compress, bool stretch,
								 spine_scale_y_mode scaleYMode, float mix) {
	IkConstraint::apply(*((Skeleton *) skeleton), *((BonePose *) bone), targetX, targetY, compress, stretch, (ScaleYMode) scaleYMode, mix);
}

void spine_ik_constraint_apply_2(spine_skeleton skeleton, spine_bone_pose parent, spine_bone_pose child, float targetX, float targetY,
								 int bendDirection, bool stretch, spine_scale_y_mode scaleYMode, float softness, float mix) {
	IkConstraint::apply(*((Skeleton *) skeleton), *((BonePose *) parent), *((BonePose *) child), targetX, targetY, bendDirection, stretch,
						(ScaleYMode) scaleYMode, softness, mix);
}

spine_ik_constraint_data spine_ik_constraint_get_data(spine_ik_constraint self) {
	IkConstraint *_self = (IkConstraint *) self;
	return (spine_ik_constraint_data) &_self->getData();
}

spine_ik_constraint_pose spine_ik_constraint_get_pose(spine_ik_constraint self) {
	IkConstraint *_self = (IkConstraint *) self;
	return (spine_ik_constraint_pose) &_self->getPose();
}

spine_ik_constraint_pose spine_ik_constraint_get_applied_pose(spine_ik_constraint self) {
	IkConstraint *_self = (IkConstraint *) self;
	return (spine_ik_constraint_pose) &_self->getAppliedPose();
}

void spine_ik_constraint_reset_constrained(spine_ik_constraint self) {
	IkConstraint *_self = (IkConstraint *) self;
	_self->resetConstrained();
}

void spine_ik_constraint_constrained(spine_ik_constraint self) {
	IkConstraint *_self = (IkConstraint *) self;
	_self->constrained();
}

bool spine_ik_constraint_is_pose_equal_to_applied(spine_ik_constraint self) {
	IkConstraint *_self = (IkConstraint *) self;
	return _self->isPoseEqualToApplied();
}

bool spine_ik_constraint_is_active(spine_ik_constraint self) {
	IkConstraint *_self = (IkConstraint *) self;
	return _self->isActive();
}

void spine_ik_constraint_set_active(spine_ik_constraint self, bool active) {
	IkConstraint *_self = (IkConstraint *) self;
	_self->setActive(active);
}

spine_rtti spine_ik_constraint_rtti(void) {
	return (spine_rtti) &IkConstraint::rtti;
}
