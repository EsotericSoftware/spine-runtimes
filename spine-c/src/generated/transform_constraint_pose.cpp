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

#include "transform_constraint_pose.h"
#include <spine/spine.h>

using namespace spine;

spine_transform_constraint_pose spine_transform_constraint_pose_create(void) {
	return (spine_transform_constraint_pose) new (__FILE__, __LINE__) TransformConstraintPose();
}

void spine_transform_constraint_pose_dispose(spine_transform_constraint_pose self) {
	delete (TransformConstraintPose *) self;
}

void spine_transform_constraint_pose_set(spine_transform_constraint_pose self, spine_transform_constraint_pose pose) {
	TransformConstraintPose *_self = (TransformConstraintPose *) self;
	_self->set(*((TransformConstraintPose *) pose));
}

float spine_transform_constraint_pose_get_mix_rotate(spine_transform_constraint_pose self) {
	TransformConstraintPose *_self = (TransformConstraintPose *) self;
	return _self->getMixRotate();
}

void spine_transform_constraint_pose_set_mix_rotate(spine_transform_constraint_pose self, float mixRotate) {
	TransformConstraintPose *_self = (TransformConstraintPose *) self;
	_self->setMixRotate(mixRotate);
}

float spine_transform_constraint_pose_get_mix_x(spine_transform_constraint_pose self) {
	TransformConstraintPose *_self = (TransformConstraintPose *) self;
	return _self->getMixX();
}

void spine_transform_constraint_pose_set_mix_x(spine_transform_constraint_pose self, float mixX) {
	TransformConstraintPose *_self = (TransformConstraintPose *) self;
	_self->setMixX(mixX);
}

float spine_transform_constraint_pose_get_mix_y(spine_transform_constraint_pose self) {
	TransformConstraintPose *_self = (TransformConstraintPose *) self;
	return _self->getMixY();
}

void spine_transform_constraint_pose_set_mix_y(spine_transform_constraint_pose self, float mixY) {
	TransformConstraintPose *_self = (TransformConstraintPose *) self;
	_self->setMixY(mixY);
}

float spine_transform_constraint_pose_get_mix_scale_x(spine_transform_constraint_pose self) {
	TransformConstraintPose *_self = (TransformConstraintPose *) self;
	return _self->getMixScaleX();
}

void spine_transform_constraint_pose_set_mix_scale_x(spine_transform_constraint_pose self, float mixScaleX) {
	TransformConstraintPose *_self = (TransformConstraintPose *) self;
	_self->setMixScaleX(mixScaleX);
}

float spine_transform_constraint_pose_get_mix_scale_y(spine_transform_constraint_pose self) {
	TransformConstraintPose *_self = (TransformConstraintPose *) self;
	return _self->getMixScaleY();
}

void spine_transform_constraint_pose_set_mix_scale_y(spine_transform_constraint_pose self, float mixScaleY) {
	TransformConstraintPose *_self = (TransformConstraintPose *) self;
	_self->setMixScaleY(mixScaleY);
}

float spine_transform_constraint_pose_get_mix_shear_y(spine_transform_constraint_pose self) {
	TransformConstraintPose *_self = (TransformConstraintPose *) self;
	return _self->getMixShearY();
}

void spine_transform_constraint_pose_set_mix_shear_y(spine_transform_constraint_pose self, float mixShearY) {
	TransformConstraintPose *_self = (TransformConstraintPose *) self;
	_self->setMixShearY(mixShearY);
}

float spine_transform_constraint_pose_get_mix_distance(spine_transform_constraint_pose self) {
	TransformConstraintPose *_self = (TransformConstraintPose *) self;
	return _self->getMixDistance();
}

void spine_transform_constraint_pose_set_mix_distance(spine_transform_constraint_pose self, float mixDistance) {
	TransformConstraintPose *_self = (TransformConstraintPose *) self;
	_self->setMixDistance(mixDistance);
}

float spine_transform_constraint_pose_get_mix_direction(spine_transform_constraint_pose self) {
	TransformConstraintPose *_self = (TransformConstraintPose *) self;
	return _self->getMixDirection();
}

void spine_transform_constraint_pose_set_mix_direction(spine_transform_constraint_pose self, float mixDirection) {
	TransformConstraintPose *_self = (TransformConstraintPose *) self;
	_self->setMixDirection(mixDirection);
}
