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

#include "bone_pose.h"
#include <spine/spine.h>

using namespace spine;

spine_bone_pose spine_bone_pose_create(void) {
	return (spine_bone_pose) new (__FILE__, __LINE__) BonePose();
}

void spine_bone_pose_dispose(spine_bone_pose self) {
	delete (BonePose *) self;
}

void spine_bone_pose_validate_world_transform(spine_bone_pose self, spine_skeleton skeleton) {
	BonePose *_self = (BonePose *) self;
	_self->validateWorldTransform(*((Skeleton *) skeleton));
}

void spine_bone_pose_update_world_transform(spine_bone_pose self, spine_skeleton skeleton) {
	BonePose *_self = (BonePose *) self;
	_self->updateWorldTransform(*((Skeleton *) skeleton));
}

void spine_bone_pose_update_local_transform(spine_bone_pose self, spine_skeleton skeleton) {
	BonePose *_self = (BonePose *) self;
	_self->updateLocalTransform(*((Skeleton *) skeleton));
}

void spine_bone_pose_validate_local_transform(spine_bone_pose self, spine_skeleton skeleton) {
	BonePose *_self = (BonePose *) self;
	_self->validateLocalTransform(*((Skeleton *) skeleton));
}

void spine_bone_pose_modify_local(spine_bone_pose self, spine_skeleton skeleton) {
	BonePose *_self = (BonePose *) self;
	_self->modifyLocal(*((Skeleton *) skeleton));
}

void spine_bone_pose_modify_world_1(spine_bone_pose self, spine_skeleton skeleton) {
	BonePose *_self = (BonePose *) self;
	_self->modifyWorld(*((Skeleton *) skeleton));
}

void spine_bone_pose_modify_world_2(spine_skeleton skeleton, spine_array_bone bones, size_t count) {
	BonePose::modifyWorld(*((Skeleton *) skeleton), *((Array<Bone *> *) bones), count);
}

void spine_bone_pose_validate_parents(spine_skeleton skeleton, spine_array_bone bones, size_t count) {
	BonePose::validateParents(*((Skeleton *) skeleton), *((Array<Bone *> *) bones), count);
}

float spine_bone_pose_get_a(spine_bone_pose self) {
	BonePose *_self = (BonePose *) self;
	return _self->getA();
}

void spine_bone_pose_set_a(spine_bone_pose self, float a) {
	BonePose *_self = (BonePose *) self;
	_self->setA(a);
}

float spine_bone_pose_get_b(spine_bone_pose self) {
	BonePose *_self = (BonePose *) self;
	return _self->getB();
}

void spine_bone_pose_set_b(spine_bone_pose self, float b) {
	BonePose *_self = (BonePose *) self;
	_self->setB(b);
}

float spine_bone_pose_get_c(spine_bone_pose self) {
	BonePose *_self = (BonePose *) self;
	return _self->getC();
}

void spine_bone_pose_set_c(spine_bone_pose self, float c) {
	BonePose *_self = (BonePose *) self;
	_self->setC(c);
}

float spine_bone_pose_get_d(spine_bone_pose self) {
	BonePose *_self = (BonePose *) self;
	return _self->getD();
}

void spine_bone_pose_set_d(spine_bone_pose self, float d) {
	BonePose *_self = (BonePose *) self;
	_self->setD(d);
}

float spine_bone_pose_get_world_x(spine_bone_pose self) {
	BonePose *_self = (BonePose *) self;
	return _self->getWorldX();
}

void spine_bone_pose_set_world_x(spine_bone_pose self, float worldX) {
	BonePose *_self = (BonePose *) self;
	_self->setWorldX(worldX);
}

float spine_bone_pose_get_world_y(spine_bone_pose self) {
	BonePose *_self = (BonePose *) self;
	return _self->getWorldY();
}

void spine_bone_pose_set_world_y(spine_bone_pose self, float worldY) {
	BonePose *_self = (BonePose *) self;
	_self->setWorldY(worldY);
}

float spine_bone_pose_get_world_rotation_x(spine_bone_pose self) {
	BonePose *_self = (BonePose *) self;
	return _self->getWorldRotationX();
}

float spine_bone_pose_get_world_rotation_y(spine_bone_pose self) {
	BonePose *_self = (BonePose *) self;
	return _self->getWorldRotationY();
}

float spine_bone_pose_get_world_scale_x(spine_bone_pose self) {
	BonePose *_self = (BonePose *) self;
	return _self->getWorldScaleX();
}

float spine_bone_pose_get_world_scale_y(spine_bone_pose self) {
	BonePose *_self = (BonePose *) self;
	return _self->getWorldScaleY();
}

void spine_bone_pose_world_to_local(spine_bone_pose self, float worldX, float worldY, float *outLocalX, float *outLocalY) {
	BonePose *_self = (BonePose *) self;
	_self->worldToLocal(worldX, worldY, *outLocalX, *outLocalY);
}

void spine_bone_pose_local_to_world(spine_bone_pose self, float localX, float localY, float *outWorldX, float *outWorldY) {
	BonePose *_self = (BonePose *) self;
	_self->localToWorld(localX, localY, *outWorldX, *outWorldY);
}

void spine_bone_pose_world_to_parent(spine_bone_pose self, float worldX, float worldY, float *outParentX, float *outParentY) {
	BonePose *_self = (BonePose *) self;
	_self->worldToParent(worldX, worldY, *outParentX, *outParentY);
}

void spine_bone_pose_parent_to_world(spine_bone_pose self, float parentX, float parentY, float *outWorldX, float *outWorldY) {
	BonePose *_self = (BonePose *) self;
	_self->parentToWorld(parentX, parentY, *outWorldX, *outWorldY);
}

float spine_bone_pose_world_to_local_rotation(spine_bone_pose self, float worldRotation) {
	BonePose *_self = (BonePose *) self;
	return _self->worldToLocalRotation(worldRotation);
}

float spine_bone_pose_local_to_world_rotation(spine_bone_pose self, float localRotation) {
	BonePose *_self = (BonePose *) self;
	return _self->localToWorldRotation(localRotation);
}

void spine_bone_pose_rotate_world(spine_bone_pose self, float degrees) {
	BonePose *_self = (BonePose *) self;
	_self->rotateWorld(degrees);
}

void spine_bone_pose_set(spine_bone_pose self, spine_bone_local pose) {
	BonePose *_self = (BonePose *) self;
	_self->set(*((BoneLocal *) pose));
}

float spine_bone_pose_get_x(spine_bone_pose self) {
	BonePose *_self = (BonePose *) self;
	return _self->getX();
}

void spine_bone_pose_set_x(spine_bone_pose self, float x) {
	BonePose *_self = (BonePose *) self;
	_self->setX(x);
}

float spine_bone_pose_get_y(spine_bone_pose self) {
	BonePose *_self = (BonePose *) self;
	return _self->getY();
}

void spine_bone_pose_set_y(spine_bone_pose self, float y) {
	BonePose *_self = (BonePose *) self;
	_self->setY(y);
}

void spine_bone_pose_set_position(spine_bone_pose self, float x, float y) {
	BonePose *_self = (BonePose *) self;
	_self->setPosition(x, y);
}

float spine_bone_pose_get_rotation(spine_bone_pose self) {
	BonePose *_self = (BonePose *) self;
	return _self->getRotation();
}

void spine_bone_pose_set_rotation(spine_bone_pose self, float rotation) {
	BonePose *_self = (BonePose *) self;
	_self->setRotation(rotation);
}

float spine_bone_pose_get_scale_x(spine_bone_pose self) {
	BonePose *_self = (BonePose *) self;
	return _self->getScaleX();
}

void spine_bone_pose_set_scale_x(spine_bone_pose self, float scaleX) {
	BonePose *_self = (BonePose *) self;
	_self->setScaleX(scaleX);
}

float spine_bone_pose_get_scale_y(spine_bone_pose self) {
	BonePose *_self = (BonePose *) self;
	return _self->getScaleY();
}

void spine_bone_pose_set_scale_y(spine_bone_pose self, float scaleY) {
	BonePose *_self = (BonePose *) self;
	_self->setScaleY(scaleY);
}

void spine_bone_pose_set_scale_1(spine_bone_pose self, float scaleX, float scaleY) {
	BonePose *_self = (BonePose *) self;
	_self->setScale(scaleX, scaleY);
}

void spine_bone_pose_set_scale_2(spine_bone_pose self, float scale) {
	BonePose *_self = (BonePose *) self;
	_self->setScale(scale);
}

float spine_bone_pose_get_shear_x(spine_bone_pose self) {
	BonePose *_self = (BonePose *) self;
	return _self->getShearX();
}

void spine_bone_pose_set_shear_x(spine_bone_pose self, float shearX) {
	BonePose *_self = (BonePose *) self;
	_self->setShearX(shearX);
}

float spine_bone_pose_get_shear_y(spine_bone_pose self) {
	BonePose *_self = (BonePose *) self;
	return _self->getShearY();
}

void spine_bone_pose_set_shear_y(spine_bone_pose self, float shearY) {
	BonePose *_self = (BonePose *) self;
	_self->setShearY(shearY);
}

spine_inherit spine_bone_pose_get_inherit(spine_bone_pose self) {
	BonePose *_self = (BonePose *) self;
	return (spine_inherit) _self->getInherit();
}

void spine_bone_pose_set_inherit(spine_bone_pose self, spine_inherit inherit) {
	BonePose *_self = (BonePose *) self;
	_self->setInherit((Inherit) inherit);
}
