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

#include "slider_data.h"
#include <spine/spine.h>

using namespace spine;

spine_slider_data spine_slider_data_create(const char *name) {
	return (spine_slider_data) new (__FILE__, __LINE__) SliderData(String(name));
}

void spine_slider_data_dispose(spine_slider_data self) {
	delete (SliderData *) self;
}

spine_rtti spine_slider_data_get_rtti(spine_slider_data self) {
	SliderData *_self = (SliderData *) self;
	return (spine_rtti) &_self->getRTTI();
}

spine_constraint spine_slider_data_create_method(spine_slider_data self, spine_skeleton skeleton) {
	SliderData *_self = (SliderData *) self;
	return (spine_constraint) &_self->create(*((Skeleton *) skeleton));
}

spine_animation spine_slider_data_get_animation(spine_slider_data self) {
	SliderData *_self = (SliderData *) self;
	return (spine_animation) &_self->getAnimation();
}

void spine_slider_data_set_animation(spine_slider_data self, spine_animation animation) {
	SliderData *_self = (SliderData *) self;
	_self->setAnimation(*((Animation *) animation));
}

bool spine_slider_data_get_additive(spine_slider_data self) {
	SliderData *_self = (SliderData *) self;
	return _self->getAdditive();
}

void spine_slider_data_set_additive(spine_slider_data self, bool additive) {
	SliderData *_self = (SliderData *) self;
	_self->setAdditive(additive);
}

bool spine_slider_data_get_loop(spine_slider_data self) {
	SliderData *_self = (SliderData *) self;
	return _self->getLoop();
}

void spine_slider_data_set_loop(spine_slider_data self, bool loop) {
	SliderData *_self = (SliderData *) self;
	_self->setLoop(loop);
}

/*@null*/ spine_bone_data spine_slider_data_get_bone(spine_slider_data self) {
	SliderData *_self = (SliderData *) self;
	return (spine_bone_data) _self->getBone();
}

void spine_slider_data_set_bone(spine_slider_data self, /*@null*/ spine_bone_data bone) {
	SliderData *_self = (SliderData *) self;
	_self->setBone((BoneData *) bone);
}

/*@null*/ spine_vertex_source spine_slider_data_get_vertex_source(spine_slider_data self) {
	SliderData *_self = (SliderData *) self;
	return (spine_vertex_source) _self->getVertexSource();
}

void spine_slider_data_set_vertex_source(spine_slider_data self, /*@null*/ spine_vertex_source vertexSource) {
	SliderData *_self = (SliderData *) self;
	_self->setVertexSource((VertexSource *) vertexSource);
}

/*@null*/ spine_bone_data spine_slider_data_get_relative(spine_slider_data self) {
	SliderData *_self = (SliderData *) self;
	return (spine_bone_data) _self->getRelative();
}

void spine_slider_data_set_relative(spine_slider_data self, /*@null*/ spine_bone_data relative) {
	SliderData *_self = (SliderData *) self;
	_self->setRelative((BoneData *) relative);
}

/*@null*/ spine_from_property spine_slider_data_get_property(spine_slider_data self) {
	SliderData *_self = (SliderData *) self;
	return (spine_from_property) _self->getProperty();
}

void spine_slider_data_set_property(spine_slider_data self, /*@null*/ spine_from_property property) {
	SliderData *_self = (SliderData *) self;
	_self->setProperty((FromProperty *) property);
}

float spine_slider_data_get_scale(spine_slider_data self) {
	SliderData *_self = (SliderData *) self;
	return _self->getScale();
}

void spine_slider_data_set_scale(spine_slider_data self, float scale) {
	SliderData *_self = (SliderData *) self;
	_self->setScale(scale);
}

float spine_slider_data_get_offset(spine_slider_data self) {
	SliderData *_self = (SliderData *) self;
	return _self->getOffset();
}

void spine_slider_data_set_offset(spine_slider_data self, float offset) {
	SliderData *_self = (SliderData *) self;
	_self->setOffset(offset);
}

float spine_slider_data_get_max(spine_slider_data self) {
	SliderData *_self = (SliderData *) self;
	return _self->getMax();
}

void spine_slider_data_set_max(spine_slider_data self, float max) {
	SliderData *_self = (SliderData *) self;
	_self->setMax(max);
}

float spine_slider_data_get_softness(spine_slider_data self) {
	SliderData *_self = (SliderData *) self;
	return _self->getSoftness();
}

void spine_slider_data_set_softness(spine_slider_data self, float softness) {
	SliderData *_self = (SliderData *) self;
	_self->setSoftness(softness);
}

bool spine_slider_data_get_local(spine_slider_data self) {
	SliderData *_self = (SliderData *) self;
	return _self->getLocal();
}

void spine_slider_data_set_local(spine_slider_data self, bool local) {
	SliderData *_self = (SliderData *) self;
	_self->setLocal(local);
}

const char *spine_slider_data_get_name(spine_slider_data self) {
	SliderData *_self = (SliderData *) self;
	return _self->getName().buffer();
}

bool spine_slider_data_get_skin_required(spine_slider_data self) {
	SliderData *_self = (SliderData *) self;
	return _self->getSkinRequired();
}

spine_slider_pose spine_slider_data_get_setup_pose(spine_slider_data self) {
	SliderData *_self = (SliderData *) self;
	return (spine_slider_pose) &_self->getSetupPose();
}

void spine_slider_data_set_skin_required(spine_slider_data self, bool skinRequired) {
	SliderData *_self = (SliderData *) self;
	_self->setSkinRequired(skinRequired);
}

spine_rtti spine_slider_data_rtti(void) {
	return (spine_rtti) &SliderData::rtti;
}
