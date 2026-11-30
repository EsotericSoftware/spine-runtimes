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

#include "path_constraint_pose.h"
#include <spine/spine.h>

using namespace spine;

spine_path_constraint_pose spine_path_constraint_pose_create(void) {
	return (spine_path_constraint_pose) new (__FILE__, __LINE__) PathConstraintPose();
}

void spine_path_constraint_pose_dispose(spine_path_constraint_pose self) {
	delete (PathConstraintPose *) self;
}

void spine_path_constraint_pose_set(spine_path_constraint_pose self, spine_path_constraint_pose pose) {
	PathConstraintPose *_self = (PathConstraintPose *) self;
	_self->set(*((PathConstraintPose *) pose));
}

float spine_path_constraint_pose_get_position(spine_path_constraint_pose self) {
	PathConstraintPose *_self = (PathConstraintPose *) self;
	return _self->getPosition();
}

void spine_path_constraint_pose_set_position(spine_path_constraint_pose self, float position) {
	PathConstraintPose *_self = (PathConstraintPose *) self;
	_self->setPosition(position);
}

float spine_path_constraint_pose_get_spacing(spine_path_constraint_pose self) {
	PathConstraintPose *_self = (PathConstraintPose *) self;
	return _self->getSpacing();
}

void spine_path_constraint_pose_set_spacing(spine_path_constraint_pose self, float spacing) {
	PathConstraintPose *_self = (PathConstraintPose *) self;
	_self->setSpacing(spacing);
}

float spine_path_constraint_pose_get_mix_rotate(spine_path_constraint_pose self) {
	PathConstraintPose *_self = (PathConstraintPose *) self;
	return _self->getMixRotate();
}

void spine_path_constraint_pose_set_mix_rotate(spine_path_constraint_pose self, float mixRotate) {
	PathConstraintPose *_self = (PathConstraintPose *) self;
	_self->setMixRotate(mixRotate);
}

float spine_path_constraint_pose_get_mix_x(spine_path_constraint_pose self) {
	PathConstraintPose *_self = (PathConstraintPose *) self;
	return _self->getMixX();
}

void spine_path_constraint_pose_set_mix_x(spine_path_constraint_pose self, float mixX) {
	PathConstraintPose *_self = (PathConstraintPose *) self;
	_self->setMixX(mixX);
}

float spine_path_constraint_pose_get_mix_y(spine_path_constraint_pose self) {
	PathConstraintPose *_self = (PathConstraintPose *) self;
	return _self->getMixY();
}

void spine_path_constraint_pose_set_mix_y(spine_path_constraint_pose self, float mixY) {
	PathConstraintPose *_self = (PathConstraintPose *) self;
	_self->setMixY(mixY);
}
