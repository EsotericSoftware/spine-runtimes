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

#include "ik_constraint_pose.h"
#include <spine/spine.h>

using namespace spine;

spine_ik_constraint_pose spine_ik_constraint_pose_create(void) {
	return (spine_ik_constraint_pose) new (__FILE__, __LINE__) IkConstraintPose();
}

void spine_ik_constraint_pose_dispose(spine_ik_constraint_pose self) {
	delete (IkConstraintPose *) self;
}

void spine_ik_constraint_pose_set(spine_ik_constraint_pose self, spine_ik_constraint_pose pose) {
	IkConstraintPose *_self = (IkConstraintPose *) self;
	_self->set(*((IkConstraintPose *) pose));
}

float spine_ik_constraint_pose_get_mix(spine_ik_constraint_pose self) {
	IkConstraintPose *_self = (IkConstraintPose *) self;
	return _self->getMix();
}

void spine_ik_constraint_pose_set_mix(spine_ik_constraint_pose self, float mix) {
	IkConstraintPose *_self = (IkConstraintPose *) self;
	_self->setMix(mix);
}

float spine_ik_constraint_pose_get_softness(spine_ik_constraint_pose self) {
	IkConstraintPose *_self = (IkConstraintPose *) self;
	return _self->getSoftness();
}

void spine_ik_constraint_pose_set_softness(spine_ik_constraint_pose self, float softness) {
	IkConstraintPose *_self = (IkConstraintPose *) self;
	_self->setSoftness(softness);
}

int spine_ik_constraint_pose_get_bend_direction(spine_ik_constraint_pose self) {
	IkConstraintPose *_self = (IkConstraintPose *) self;
	return _self->getBendDirection();
}

void spine_ik_constraint_pose_set_bend_direction(spine_ik_constraint_pose self, int bendDirection) {
	IkConstraintPose *_self = (IkConstraintPose *) self;
	_self->setBendDirection(bendDirection);
}

bool spine_ik_constraint_pose_get_compress(spine_ik_constraint_pose self) {
	IkConstraintPose *_self = (IkConstraintPose *) self;
	return _self->getCompress();
}

void spine_ik_constraint_pose_set_compress(spine_ik_constraint_pose self, bool compress) {
	IkConstraintPose *_self = (IkConstraintPose *) self;
	_self->setCompress(compress);
}

bool spine_ik_constraint_pose_get_stretch(spine_ik_constraint_pose self) {
	IkConstraintPose *_self = (IkConstraintPose *) self;
	return _self->getStretch();
}

void spine_ik_constraint_pose_set_stretch(spine_ik_constraint_pose self, bool stretch) {
	IkConstraintPose *_self = (IkConstraintPose *) self;
	_self->setStretch(stretch);
}
