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

#include "range_constraint_pose.h"
#include <spine/spine.h>

using namespace spine;

spine_range_constraint_pose spine_range_constraint_pose_create(void) {
	return (spine_range_constraint_pose) new (__FILE__, __LINE__) RangeConstraintPose();
}

void spine_range_constraint_pose_dispose(spine_range_constraint_pose self) {
	delete (RangeConstraintPose *) self;
}

void spine_range_constraint_pose_set(spine_range_constraint_pose self, spine_range_constraint_pose pose) {
	RangeConstraintPose *_self = (RangeConstraintPose *) self;
	_self->set(*((RangeConstraintPose *) pose));
}

float spine_range_constraint_pose_get_mix(spine_range_constraint_pose self) {
	RangeConstraintPose *_self = (RangeConstraintPose *) self;
	return _self->getMix();
}

void spine_range_constraint_pose_set_mix(spine_range_constraint_pose self, float mix) {
	RangeConstraintPose *_self = (RangeConstraintPose *) self;
	_self->setMix(mix);
}

float spine_range_constraint_pose_get_softness(spine_range_constraint_pose self) {
	RangeConstraintPose *_self = (RangeConstraintPose *) self;
	return _self->getSoftness();
}

void spine_range_constraint_pose_set_softness(spine_range_constraint_pose self, float softness) {
	RangeConstraintPose *_self = (RangeConstraintPose *) self;
	_self->setSoftness(softness);
}

spine_array_float spine_range_constraint_pose_get_limits(spine_range_constraint_pose self) {
	RangeConstraintPose *_self = (RangeConstraintPose *) self;
	return (spine_array_float) &_self->getLimits();
}

void spine_range_constraint_pose_set_limits(spine_range_constraint_pose self, spine_array_float limits) {
	RangeConstraintPose *_self = (RangeConstraintPose *) self;
	_self->setLimits(*((Array<float> *) limits));
}

float spine_range_constraint_pose_get_min(spine_range_constraint_pose self, int property) {
	RangeConstraintPose *_self = (RangeConstraintPose *) self;
	return _self->getMin(property);
}

void spine_range_constraint_pose_set_min(spine_range_constraint_pose self, int property, float min) {
	RangeConstraintPose *_self = (RangeConstraintPose *) self;
	_self->setMin(property, min);
}

float spine_range_constraint_pose_get_max(spine_range_constraint_pose self, int property) {
	RangeConstraintPose *_self = (RangeConstraintPose *) self;
	return _self->getMax(property);
}

void spine_range_constraint_pose_set_max(spine_range_constraint_pose self, int property, float max) {
	RangeConstraintPose *_self = (RangeConstraintPose *) self;
	_self->setMax(property, max);
}
