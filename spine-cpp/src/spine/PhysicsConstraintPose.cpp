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

#include <spine/PhysicsConstraintPose.h>

using namespace spine;

PhysicsConstraintPose::PhysicsConstraintPose()
	: Pose<PhysicsConstraintPose>(), _inertia(0), _strength(0), _damping(0), _massInverse(0), _wind(0), _gravity(0), _mix(0) {
}

PhysicsConstraintPose::~PhysicsConstraintPose() {
}

void PhysicsConstraintPose::set(PhysicsConstraintPose &pose) {
	_inertia = pose._inertia;
	_strength = pose._strength;
	_damping = pose._damping;
	_massInverse = pose._massInverse;
	_wind = pose._wind;
	_gravity = pose._gravity;
	_mix = pose._mix;
}

float PhysicsConstraintPose::getInertia() {
	return _inertia;
}

void PhysicsConstraintPose::setInertia(float inertia) {
	_inertia = inertia;
}

float PhysicsConstraintPose::getStrength() {
	return _strength;
}

void PhysicsConstraintPose::setStrength(float strength) {
	_strength = strength;
}

float PhysicsConstraintPose::getDamping() {
	return _damping;
}

void PhysicsConstraintPose::setDamping(float damping) {
	_damping = damping;
}

float PhysicsConstraintPose::getMassInverse() {
	return _massInverse;
}

void PhysicsConstraintPose::setMassInverse(float massInverse) {
	_massInverse = massInverse;
}

float PhysicsConstraintPose::getWind() {
	return _wind;
}

void PhysicsConstraintPose::setWind(float wind) {
	_wind = wind;
}

float PhysicsConstraintPose::getGravity() {
	return _gravity;
}

void PhysicsConstraintPose::setGravity(float gravity) {
	_gravity = gravity;
}

float PhysicsConstraintPose::getMix() {
	return _mix;
}

void PhysicsConstraintPose::setMix(float mix) {
	_mix = mix;
}