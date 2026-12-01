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

#include "bone.h"
#include <spine/spine.h>

using namespace spine;

spine_bone spine_bone_create(spine_bone_data data, /*@null*/ spine_bone parent) {
	return (spine_bone) new (__FILE__, __LINE__) Bone(*((BoneData *) data), (Bone *) parent);
}

spine_bone spine_bone_create2(spine_bone bone, /*@null*/ spine_bone parent) {
	return (spine_bone) new (__FILE__, __LINE__) Bone(*((Bone *) bone), (Bone *) parent);
}

void spine_bone_dispose(spine_bone self) {
	delete (Bone *) self;
}

spine_rtti spine_bone_get_rtti(spine_bone self) {
	Bone *_self = (Bone *) self;
	return (spine_rtti) &_self->getRTTI();
}

/*@null*/ spine_bone spine_bone_get_parent(spine_bone self) {
	Bone *_self = (Bone *) self;
	return (spine_bone) _self->getParent();
}

spine_array_bone spine_bone_get_children(spine_bone self) {
	Bone *_self = (Bone *) self;
	return (spine_array_bone) &_self->getChildren();
}

bool spine_bone_is_y_down(void) {
	return Bone::isYDown();
}

void spine_bone_set_y_down(bool value) {
	Bone::setYDown(value);
}

void spine_bone_reset_constrained(spine_bone self, spine_skeleton skeleton) {
	Bone *_self = (Bone *) self;
	_self->resetConstrained(*((Skeleton *) skeleton));
}

spine_bone_pose spine_bone_modify_local(spine_bone self, spine_skeleton skeleton) {
	Bone *_self = (Bone *) self;
	return (spine_bone_pose) &_self->modifyLocal(*((Skeleton *) skeleton));
}

spine_bone_data spine_bone_get_data(spine_bone self) {
	Bone *_self = (Bone *) self;
	return (spine_bone_data) &_self->getData();
}

spine_bone_pose spine_bone_get_pose(spine_bone self) {
	Bone *_self = (Bone *) self;
	return (spine_bone_pose) &_self->getPose();
}

spine_bone_pose spine_bone_get_applied_pose(spine_bone self) {
	Bone *_self = (Bone *) self;
	return (spine_bone_pose) &_self->getAppliedPose();
}

spine_bone_pose spine_bone_constrain(spine_bone self, spine_skeleton skeleton) {
	Bone *_self = (Bone *) self;
	return (spine_bone_pose) &_self->constrain(*((Skeleton *) skeleton));
}

void spine_bone_unconstrained(spine_bone self) {
	Bone *_self = (Bone *) self;
	_self->unconstrained();
}

void spine_bone_setup_pose(spine_bone self) {
	Bone *_self = (Bone *) self;
	_self->setupPose();
}

bool spine_bone_is_active(spine_bone self) {
	Bone *_self = (Bone *) self;
	return _self->isActive();
}

spine_rtti spine_bone_rtti(void) {
	return (spine_rtti) &Bone::rtti;
}
