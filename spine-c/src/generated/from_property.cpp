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

#include "from_property.h"
#include <spine/spine.h>

using namespace spine;

void spine_from_property_dispose(spine_from_property self) {
	delete (FromProperty *) self;
}

spine_rtti spine_from_property_get_rtti(spine_from_property self) {
	FromProperty *_self = (FromProperty *) self;
	return (spine_rtti) &_self->getRTTI();
}

float spine_from_property_value(spine_from_property self, spine_skeleton skeleton, spine_bone_pose source, bool local, bool relative,
								/*@null*/ spine_bone_pose origin, /*@null*/ float *offsets) {
	FromProperty *_self = (FromProperty *) self;
	return _self->value(*((Skeleton *) skeleton), *((BonePose *) source), local, relative, (BonePose *) origin, offsets);
}

bool spine_from_property_wrap(spine_from_property self, bool local) {
	FromProperty *_self = (FromProperty *) self;
	return _self->wrap(local);
}

spine_rtti spine_from_property_rtti(void) {
	return (spine_rtti) &FromProperty::rtti;
}

float spine_from_property_get__offset(spine_from_property self) {
	FromProperty *_self = (FromProperty *) self;
	return _self->_offset;
}

void spine_from_property_set__offset(spine_from_property self, float value) {
	FromProperty *_self = (FromProperty *) self;
	_self->_offset = value;
}

/*@null*/ spine_array_to_property spine_from_property_get__to(spine_from_property self) {
	FromProperty *_self = (FromProperty *) self;
	return (spine_array_to_property) &_self->_to;
}

void spine_from_property_set__to(spine_from_property self, /*@null*/ spine_array_to_property value) {
	FromProperty *_self = (FromProperty *) self;
	_self->_to = *((Array<ToProperty *> *) value);
}
