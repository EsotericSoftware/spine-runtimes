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

#include "slider.h"
#include <spine/spine.h>

using namespace spine;

spine_slider spine_slider_create(spine_slider_data data, spine_skeleton skeleton) {
	return (spine_slider) new (__FILE__, __LINE__) Slider(*((SliderData *) data), *((Skeleton *) skeleton));
}

void spine_slider_dispose(spine_slider self) {
	delete (Slider *) self;
}

spine_rtti spine_slider_get_rtti(spine_slider self) {
	Slider *_self = (Slider *) self;
	return (spine_rtti) &_self->getRTTI();
}

spine_slider spine_slider_copy(spine_slider self, spine_skeleton skeleton) {
	Slider *_self = (Slider *) self;
	return (spine_slider) &_self->copy(*((Skeleton *) skeleton));
}

void spine_slider_apply(spine_slider self, spine_skeleton skeleton, spine_physics physics) {
	Slider *_self = (Slider *) self;
	_self->apply(*((Skeleton *) skeleton), (Physics) physics);
}

bool spine_slider_is_source_active(spine_slider self) {
	Slider *_self = (Slider *) self;
	return _self->isSourceActive();
}

/*@null*/ spine_bone spine_slider_get_bone(spine_slider self) {
	Slider *_self = (Slider *) self;
	return (spine_bone) _self->getBone();
}

void spine_slider_set_bone(spine_slider self, /*@null*/ spine_bone bone) {
	Slider *_self = (Slider *) self;
	_self->setBone((Bone *) bone);
}

/*@null*/ spine_slot spine_slider_get_slot(spine_slider self) {
	Slider *_self = (Slider *) self;
	return (spine_slot) _self->getSlot();
}

void spine_slider_set_slot(spine_slider self, /*@null*/ spine_slot slot) {
	Slider *_self = (Slider *) self;
	_self->setSlot((Slot *) slot);
}

/*@null*/ spine_bone spine_slider_get_relative(spine_slider self) {
	Slider *_self = (Slider *) self;
	return (spine_bone) _self->getRelative();
}

void spine_slider_set_relative(spine_slider self, /*@null*/ spine_bone relative) {
	Slider *_self = (Slider *) self;
	_self->setRelative((Bone *) relative);
}

spine_slider_data spine_slider_get_data(spine_slider self) {
	Slider *_self = (Slider *) self;
	return (spine_slider_data) &_self->getData();
}

bool spine_slider_is_active(spine_slider self) {
	Slider *_self = (Slider *) self;
	return _self->isActive();
}

void spine_slider_setup_pose(spine_slider self) {
	Slider *_self = (Slider *) self;
	_self->setupPose();
}

spine_slider_pose spine_slider_get_pose(spine_slider self) {
	Slider *_self = (Slider *) self;
	return (spine_slider_pose) &_self->getPose();
}

spine_slider_pose spine_slider_get_applied_pose(spine_slider self) {
	Slider *_self = (Slider *) self;
	return (spine_slider_pose) &_self->getAppliedPose();
}

spine_slider_pose spine_slider_constrain(spine_slider self, spine_skeleton skeleton) {
	Slider *_self = (Slider *) self;
	return (spine_slider_pose) &_self->constrain(*((Skeleton *) skeleton));
}

void spine_slider_reset_constrained(spine_slider self, spine_skeleton skeleton) {
	Slider *_self = (Slider *) self;
	_self->resetConstrained(*((Skeleton *) skeleton));
}

void spine_slider_unconstrained(spine_slider self) {
	Slider *_self = (Slider *) self;
	_self->unconstrained();
}

spine_rtti spine_slider_rtti(void) {
	return (spine_rtti) &Slider::rtti;
}
