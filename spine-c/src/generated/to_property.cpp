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

#include "to_property.h"
#include <spine/spine.h>

using namespace spine;

void spine_to_property_dispose(spine_to_property self) {
	delete (ToProperty *) self;
}

spine_rtti spine_to_property_get_rtti(spine_to_property self) {
	ToProperty *_self = (ToProperty *) self;
	return (spine_rtti) &_self->getRTTI();
}

float spine_to_property_mix(spine_to_property self, spine_transform_constraint_pose pose) {
	ToProperty *_self = (ToProperty *) self;
	return _self->mix(*((TransformConstraintPose *) pose));
}

void spine_to_property_apply(spine_to_property self, spine_skeleton skeleton, spine_transform_constraint_pose pose, spine_bone_pose bone, float value,
							 bool local, bool additive) {
	ToProperty *_self = (ToProperty *) self;
	_self->apply(*((Skeleton *) skeleton), *((TransformConstraintPose *) pose), *((BonePose *) bone), value, local, additive);
}

spine_rtti spine_to_property_rtti(void) {
	return (spine_rtti) &ToProperty::rtti;
}

float spine_to_property_get__offset(spine_to_property self) {
	ToProperty *_self = (ToProperty *) self;
	return _self->_offset;
}

void spine_to_property_set__offset(spine_to_property self, float value) {
	ToProperty *_self = (ToProperty *) self;
	_self->_offset = value;
}

float spine_to_property_get__max(spine_to_property self) {
	ToProperty *_self = (ToProperty *) self;
	return _self->_max;
}

void spine_to_property_set__max(spine_to_property self, float value) {
	ToProperty *_self = (ToProperty *) self;
	_self->_max = value;
}

float spine_to_property_get__scale(spine_to_property self) {
	ToProperty *_self = (ToProperty *) self;
	return _self->_scale;
}

void spine_to_property_set__scale(spine_to_property self, float value) {
	ToProperty *_self = (ToProperty *) self;
	_self->_scale = value;
}
