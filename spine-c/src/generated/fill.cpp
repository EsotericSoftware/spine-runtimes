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

#include "fill.h"
#include <spine/spine.h>

using namespace spine;

spine_fill spine_fill_create(void) {
	return (spine_fill) new (__FILE__, __LINE__) Fill();
}

spine_fill spine_fill_create2(spine_fill other) {
	return (spine_fill) new (__FILE__, __LINE__) Fill(*((const Fill *) other));
}

void spine_fill_dispose(spine_fill self) {
	delete (Fill *) self;
}

spine_rtti spine_fill_get_rtti(spine_fill self) {
	Fill *_self = (Fill *) self;
	return (spine_rtti) &_self->getRTTI();
}

/*@null*/ spine_style spine_fill_copy(spine_fill self) {
	Fill *_self = (Fill *) self;
	return (spine_style) _self->copy();
}

const char *spine_fill_get_name(spine_fill self) {
	Fill *_self = (Fill *) self;
	return _self->getName().buffer();
}

void spine_fill_set_name(spine_fill self, const char *name) {
	Fill *_self = (Fill *) self;
	_self->setName(String(name));
}

bool spine_fill_get_visible(spine_fill self) {
	Fill *_self = (Fill *) self;
	return _self->getVisible();
}

void spine_fill_set_visible(spine_fill self, bool visible) {
	Fill *_self = (Fill *) self;
	_self->setVisible(visible);
}

spine_color spine_fill_get_color(spine_fill self) {
	Fill *_self = (Fill *) self;
	return (spine_color) &_self->getColor();
}

void spine_fill_set_color(spine_fill self, float r, float g, float b, float a) {
	Fill *_self = (Fill *) self;
	_self->setColor(r, g, b, a);
}

spine_blend_mode spine_fill_get_blend(spine_fill self) {
	Fill *_self = (Fill *) self;
	return (spine_blend_mode) _self->getBlend();
}

bool spine_fill_has_blend(spine_fill self) {
	Fill *_self = (Fill *) self;
	return _self->hasBlend();
}

bool spine_fill_set_blend(spine_fill self, spine_blend_mode blend) {
	Fill *_self = (Fill *) self;
	return _self->setBlend((BlendMode) blend);
}

void spine_fill_clear_blend(spine_fill self) {
	Fill *_self = (Fill *) self;
	_self->clearBlend();
}

/*@null*/ spine_paint spine_fill_get_gradient(spine_fill self) {
	Fill *_self = (Fill *) self;
	return (spine_paint) _self->getGradient();
}

bool spine_fill_set_gradient(spine_fill self, /*@null*/ spine_paint gradient) {
	Fill *_self = (Fill *) self;
	return _self->setGradient((Paint *) gradient);
}

/*@null*/ spine_paint spine_fill_get_texture(spine_fill self) {
	Fill *_self = (Fill *) self;
	return (spine_paint) _self->getTexture();
}

bool spine_fill_set_texture(spine_fill self, /*@null*/ spine_paint texture) {
	Fill *_self = (Fill *) self;
	return _self->setTexture((Paint *) texture);
}

/*@null*/ spine_trim spine_fill_get_trim(spine_fill self) {
	Fill *_self = (Fill *) self;
	return (spine_trim) _self->getTrim();
}

void spine_fill_set_trim(spine_fill self, /*@null*/ spine_trim trim) {
	Fill *_self = (Fill *) self;
	_self->setTrim((Trim *) trim);
}

/*@null*/ spine_feather spine_fill_get_feather(spine_fill self) {
	Fill *_self = (Fill *) self;
	return (spine_feather) _self->getFeather();
}

void spine_fill_set_feather(spine_fill self, /*@null*/ spine_feather feather) {
	Fill *_self = (Fill *) self;
	_self->setFeather((Feather *) feather);
}

bool spine_fill_get_local(spine_fill self) {
	Fill *_self = (Fill *) self;
	return _self->getLocal();
}

void spine_fill_set_local(spine_fill self, bool local) {
	Fill *_self = (Fill *) self;
	_self->setLocal(local);
}

spine_array_int spine_fill_get_contours(spine_fill self) {
	Fill *_self = (Fill *) self;
	return (spine_array_int) &_self->getContours();
}

bool spine_fill_has_contours(spine_fill self) {
	Fill *_self = (Fill *) self;
	return _self->hasContours();
}

void spine_fill_set_contours(spine_fill self, spine_array_int contours) {
	Fill *_self = (Fill *) self;
	_self->setContours(*((Array<int> *) contours));
}

void spine_fill_clear_contours(spine_fill self) {
	Fill *_self = (Fill *) self;
	_self->clearContours();
}

bool spine_fill_get_rotated(spine_fill self) {
	Fill *_self = (Fill *) self;
	return _self->getRotated();
}

void spine_fill_set_rotated(spine_fill self, bool rotated) {
	Fill *_self = (Fill *) self;
	_self->setRotated(rotated);
}

int spine_fill_get_bone(spine_fill self) {
	Fill *_self = (Fill *) self;
	return _self->getBone();
}

void spine_fill_set_bone(spine_fill self, int bone) {
	Fill *_self = (Fill *) self;
	_self->setBone(bone);
}

int spine_fill_get_block_index(spine_fill self) {
	Fill *_self = (Fill *) self;
	return _self->getBlockIndex();
}

int spine_fill_get_block_trim(spine_fill self) {
	Fill *_self = (Fill *) self;
	return _self->getBlockTrim();
}

int spine_fill_get_block_feather(spine_fill self) {
	Fill *_self = (Fill *) self;
	return _self->getBlockFeather();
}

int spine_fill_get_block_gradient(spine_fill self) {
	Fill *_self = (Fill *) self;
	return _self->getBlockGradient();
}

int spine_fill_get_block_texture(spine_fill self) {
	Fill *_self = (Fill *) self;
	return _self->getBlockTexture();
}

void spine_fill_set_trim_start(spine_fill self, float start) {
	Fill *_self = (Fill *) self;
	_self->setTrimStart(start);
}

void spine_fill_set_trim_end(spine_fill self, float end) {
	Fill *_self = (Fill *) self;
	_self->setTrimEnd(end);
}

void spine_fill_set_trim_offset(spine_fill self, float offset) {
	Fill *_self = (Fill *) self;
	_self->setTrimOffset(offset);
}

void spine_fill_set_feather_strength(spine_fill self, float strength) {
	Fill *_self = (Fill *) self;
	_self->setFeatherStrength(strength);
}

void spine_fill_set_gradient_offset(spine_fill self, float offset) {
	Fill *_self = (Fill *) self;
	_self->setGradientOffset(offset);
}

void spine_fill_set_texture_offset_x(spine_fill self, float offsetX) {
	Fill *_self = (Fill *) self;
	_self->setTextureOffsetX(offsetX);
}

void spine_fill_set_texture_offset_y(spine_fill self, float offsetY) {
	Fill *_self = (Fill *) self;
	_self->setTextureOffsetY(offsetY);
}

void spine_fill_set_sequence_index(spine_fill self, int index) {
	Fill *_self = (Fill *) self;
	_self->setSequenceIndex(index);
}

void spine_fill_set_stop(spine_fill self, int index, float position, float r, float g, float b, float a) {
	Fill *_self = (Fill *) self;
	_self->setStop(index, position, r, g, b, a);
}

spine_rtti spine_fill_rtti(void) {
	return (spine_rtti) &Fill::rtti;
}
