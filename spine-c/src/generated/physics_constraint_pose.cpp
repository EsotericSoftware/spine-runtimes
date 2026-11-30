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

#include "physics_constraint_pose.h"
#include <spine/spine.h>

using namespace spine;

spine_physics_constraint_pose spine_physics_constraint_pose_create(void) {
	return (spine_physics_constraint_pose) new (__FILE__, __LINE__) PhysicsConstraintPose();
}

void spine_physics_constraint_pose_dispose(spine_physics_constraint_pose self) {
	delete (PhysicsConstraintPose *) self;
}

void spine_physics_constraint_pose_set(spine_physics_constraint_pose self, spine_physics_constraint_pose pose) {
	PhysicsConstraintPose *_self = (PhysicsConstraintPose *) self;
	_self->set(*((PhysicsConstraintPose *) pose));
}

float spine_physics_constraint_pose_get_inertia(spine_physics_constraint_pose self) {
	PhysicsConstraintPose *_self = (PhysicsConstraintPose *) self;
	return _self->getInertia();
}

void spine_physics_constraint_pose_set_inertia(spine_physics_constraint_pose self, float inertia) {
	PhysicsConstraintPose *_self = (PhysicsConstraintPose *) self;
	_self->setInertia(inertia);
}

float spine_physics_constraint_pose_get_strength(spine_physics_constraint_pose self) {
	PhysicsConstraintPose *_self = (PhysicsConstraintPose *) self;
	return _self->getStrength();
}

void spine_physics_constraint_pose_set_strength(spine_physics_constraint_pose self, float strength) {
	PhysicsConstraintPose *_self = (PhysicsConstraintPose *) self;
	_self->setStrength(strength);
}

float spine_physics_constraint_pose_get_damping(spine_physics_constraint_pose self) {
	PhysicsConstraintPose *_self = (PhysicsConstraintPose *) self;
	return _self->getDamping();
}

void spine_physics_constraint_pose_set_damping(spine_physics_constraint_pose self, float damping) {
	PhysicsConstraintPose *_self = (PhysicsConstraintPose *) self;
	_self->setDamping(damping);
}

float spine_physics_constraint_pose_get_mass_inverse(spine_physics_constraint_pose self) {
	PhysicsConstraintPose *_self = (PhysicsConstraintPose *) self;
	return _self->getMassInverse();
}

void spine_physics_constraint_pose_set_mass_inverse(spine_physics_constraint_pose self, float massInverse) {
	PhysicsConstraintPose *_self = (PhysicsConstraintPose *) self;
	_self->setMassInverse(massInverse);
}

float spine_physics_constraint_pose_get_wind(spine_physics_constraint_pose self) {
	PhysicsConstraintPose *_self = (PhysicsConstraintPose *) self;
	return _self->getWind();
}

void spine_physics_constraint_pose_set_wind(spine_physics_constraint_pose self, float wind) {
	PhysicsConstraintPose *_self = (PhysicsConstraintPose *) self;
	_self->setWind(wind);
}

float spine_physics_constraint_pose_get_gravity(spine_physics_constraint_pose self) {
	PhysicsConstraintPose *_self = (PhysicsConstraintPose *) self;
	return _self->getGravity();
}

void spine_physics_constraint_pose_set_gravity(spine_physics_constraint_pose self, float gravity) {
	PhysicsConstraintPose *_self = (PhysicsConstraintPose *) self;
	_self->setGravity(gravity);
}

float spine_physics_constraint_pose_get_mix(spine_physics_constraint_pose self) {
	PhysicsConstraintPose *_self = (PhysicsConstraintPose *) self;
	return _self->getMix();
}

void spine_physics_constraint_pose_set_mix(spine_physics_constraint_pose self, float mix) {
	PhysicsConstraintPose *_self = (PhysicsConstraintPose *) self;
	_self->setMix(mix);
}
