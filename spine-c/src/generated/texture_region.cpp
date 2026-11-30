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

#include "texture_region.h"
#include <spine/spine.h>

using namespace spine;

spine_texture_region spine_texture_region_create(void) {
	return (spine_texture_region) new (__FILE__, __LINE__) TextureRegion();
}

void spine_texture_region_dispose(spine_texture_region self) {
	delete (TextureRegion *) self;
}

spine_rtti spine_texture_region_get_rtti(spine_texture_region self) {
	TextureRegion *_self = (TextureRegion *) self;
	return (spine_rtti) &_self->getRTTI();
}

float spine_texture_region_get_u(spine_texture_region self) {
	TextureRegion *_self = (TextureRegion *) self;
	return _self->getU();
}

void spine_texture_region_set_u(spine_texture_region self, float value) {
	TextureRegion *_self = (TextureRegion *) self;
	_self->setU(value);
}

float spine_texture_region_get_v(spine_texture_region self) {
	TextureRegion *_self = (TextureRegion *) self;
	return _self->getV();
}

void spine_texture_region_set_v(spine_texture_region self, float value) {
	TextureRegion *_self = (TextureRegion *) self;
	_self->setV(value);
}

float spine_texture_region_get_u2(spine_texture_region self) {
	TextureRegion *_self = (TextureRegion *) self;
	return _self->getU2();
}

void spine_texture_region_set_u2(spine_texture_region self, float value) {
	TextureRegion *_self = (TextureRegion *) self;
	_self->setU2(value);
}

float spine_texture_region_get_v2(spine_texture_region self) {
	TextureRegion *_self = (TextureRegion *) self;
	return _self->getV2();
}

void spine_texture_region_set_v2(spine_texture_region self, float value) {
	TextureRegion *_self = (TextureRegion *) self;
	_self->setV2(value);
}

int spine_texture_region_get_region_width(spine_texture_region self) {
	TextureRegion *_self = (TextureRegion *) self;
	return _self->getRegionWidth();
}

void spine_texture_region_set_region_width(spine_texture_region self, int value) {
	TextureRegion *_self = (TextureRegion *) self;
	_self->setRegionWidth(value);
}

int spine_texture_region_get_region_height(spine_texture_region self) {
	TextureRegion *_self = (TextureRegion *) self;
	return _self->getRegionHeight();
}

void spine_texture_region_set_region_height(spine_texture_region self, int value) {
	TextureRegion *_self = (TextureRegion *) self;
	_self->setRegionHeight(value);
}

/*@null*/ void *spine_texture_region_get_renderer_object(spine_texture_region self) {
	TextureRegion *_self = (TextureRegion *) self;
	return _self->getRendererObject();
}

void spine_texture_region_set_renderer_object(spine_texture_region self, /*@null*/ void *value) {
	TextureRegion *_self = (TextureRegion *) self;
	_self->setRendererObject(value);
}

spine_rtti spine_texture_region_rtti(void) {
	return (spine_rtti) &TextureRegion::rtti;
}
