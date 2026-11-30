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

#include "atlas_page.h"
#include <spine/spine.h>

using namespace spine;

spine_atlas_page spine_atlas_page_create(const char *inName) {
	return (spine_atlas_page) new (__FILE__, __LINE__) AtlasPage(String(inName));
}

void spine_atlas_page_dispose(spine_atlas_page self) {
	delete (AtlasPage *) self;
}

const char *spine_atlas_page_get_name(spine_atlas_page self) {
	AtlasPage *_self = (AtlasPage *) self;
	return _self->name.buffer();
}

void spine_atlas_page_set_name(spine_atlas_page self, const char *value) {
	AtlasPage *_self = (AtlasPage *) self;
	_self->name = String(value);
}

const char *spine_atlas_page_get_texture_path(spine_atlas_page self) {
	AtlasPage *_self = (AtlasPage *) self;
	return _self->texturePath.buffer();
}

void spine_atlas_page_set_texture_path(spine_atlas_page self, const char *value) {
	AtlasPage *_self = (AtlasPage *) self;
	_self->texturePath = String(value);
}

spine_format spine_atlas_page_get_format(spine_atlas_page self) {
	AtlasPage *_self = (AtlasPage *) self;
	return (spine_format) _self->format;
}

void spine_atlas_page_set_format(spine_atlas_page self, spine_format value) {
	AtlasPage *_self = (AtlasPage *) self;
	_self->format = (Format) value;
}

spine_texture_filter spine_atlas_page_get_min_filter(spine_atlas_page self) {
	AtlasPage *_self = (AtlasPage *) self;
	return (spine_texture_filter) _self->minFilter;
}

void spine_atlas_page_set_min_filter(spine_atlas_page self, spine_texture_filter value) {
	AtlasPage *_self = (AtlasPage *) self;
	_self->minFilter = (TextureFilter) value;
}

spine_texture_filter spine_atlas_page_get_mag_filter(spine_atlas_page self) {
	AtlasPage *_self = (AtlasPage *) self;
	return (spine_texture_filter) _self->magFilter;
}

void spine_atlas_page_set_mag_filter(spine_atlas_page self, spine_texture_filter value) {
	AtlasPage *_self = (AtlasPage *) self;
	_self->magFilter = (TextureFilter) value;
}

spine_texture_wrap spine_atlas_page_get_u_wrap(spine_atlas_page self) {
	AtlasPage *_self = (AtlasPage *) self;
	return (spine_texture_wrap) _self->uWrap;
}

void spine_atlas_page_set_u_wrap(spine_atlas_page self, spine_texture_wrap value) {
	AtlasPage *_self = (AtlasPage *) self;
	_self->uWrap = (TextureWrap) value;
}

spine_texture_wrap spine_atlas_page_get_v_wrap(spine_atlas_page self) {
	AtlasPage *_self = (AtlasPage *) self;
	return (spine_texture_wrap) _self->vWrap;
}

void spine_atlas_page_set_v_wrap(spine_atlas_page self, spine_texture_wrap value) {
	AtlasPage *_self = (AtlasPage *) self;
	_self->vWrap = (TextureWrap) value;
}

int spine_atlas_page_get_width(spine_atlas_page self) {
	AtlasPage *_self = (AtlasPage *) self;
	return _self->width;
}

void spine_atlas_page_set_width(spine_atlas_page self, int value) {
	AtlasPage *_self = (AtlasPage *) self;
	_self->width = value;
}

int spine_atlas_page_get_height(spine_atlas_page self) {
	AtlasPage *_self = (AtlasPage *) self;
	return _self->height;
}

void spine_atlas_page_set_height(spine_atlas_page self, int value) {
	AtlasPage *_self = (AtlasPage *) self;
	_self->height = value;
}

bool spine_atlas_page_get_pma(spine_atlas_page self) {
	AtlasPage *_self = (AtlasPage *) self;
	return _self->pma;
}

void spine_atlas_page_set_pma(spine_atlas_page self, bool value) {
	AtlasPage *_self = (AtlasPage *) self;
	_self->pma = value;
}

int spine_atlas_page_get_index(spine_atlas_page self) {
	AtlasPage *_self = (AtlasPage *) self;
	return _self->index;
}

void spine_atlas_page_set_index(spine_atlas_page self, int value) {
	AtlasPage *_self = (AtlasPage *) self;
	_self->index = value;
}

/*@null*/ void *spine_atlas_page_get_texture(spine_atlas_page self) {
	AtlasPage *_self = (AtlasPage *) self;
	return _self->texture;
}

void spine_atlas_page_set_texture(spine_atlas_page self, /*@null*/ void *value) {
	AtlasPage *_self = (AtlasPage *) self;
	_self->texture = (void *) value;
}
