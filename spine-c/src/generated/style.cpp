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

#include "style.h"
#include <spine/spine.h>

using namespace spine;

void spine_style_dispose(spine_style self) {
	delete (Style *) self;
}

spine_rtti spine_style_get_rtti(spine_style self) {
	Style *_self = (Style *) self;
	return (spine_rtti) &_self->getRTTI();
}

const char *spine_style_get_name(spine_style self) {
	Style *_self = (Style *) self;
	return _self->getName().buffer();
}

void spine_style_set_name(spine_style self, const char *name) {
	Style *_self = (Style *) self;
	_self->setName(String(name));
}

bool spine_style_get_visible(spine_style self) {
	Style *_self = (Style *) self;
	return _self->getVisible();
}

void spine_style_set_visible(spine_style self, bool visible) {
	Style *_self = (Style *) self;
	_self->setVisible(visible);
}

spine_color spine_style_get_color(spine_style self) {
	Style *_self = (Style *) self;
	return (spine_color) &_self->getColor();
}

void spine_style_set_color(spine_style self, float r, float g, float b, float a) {
	Style *_self = (Style *) self;
	_self->setColor(r, g, b, a);
}

spine_blend_mode spine_style_get_blend(spine_style self) {
	Style *_self = (Style *) self;
	return (spine_blend_mode) _self->getBlend();
}

bool spine_style_has_blend(spine_style self) {
	Style *_self = (Style *) self;
	return _self->hasBlend();
}

bool spine_style_set_blend(spine_style self, spine_blend_mode blend) {
	Style *_self = (Style *) self;
	return _self->setBlend((BlendMode) blend);
}

void spine_style_clear_blend(spine_style self) {
	Style *_self = (Style *) self;
	_self->clearBlend();
}

/*@null*/ spine_paint spine_style_get_gradient(spine_style self) {
	Style *_self = (Style *) self;
	return (spine_paint) _self->getGradient();
}

bool spine_style_set_gradient(spine_style self, /*@null*/ spine_paint gradient) {
	Style *_self = (Style *) self;
	return _self->setGradient((Paint *) gradient);
}

/*@null*/ spine_paint spine_style_get_texture(spine_style self) {
	Style *_self = (Style *) self;
	return (spine_paint) _self->getTexture();
}

bool spine_style_set_texture(spine_style self, /*@null*/ spine_paint texture) {
	Style *_self = (Style *) self;
	return _self->setTexture((Paint *) texture);
}

/*@null*/ spine_trim spine_style_get_trim(spine_style self) {
	Style *_self = (Style *) self;
	return (spine_trim) _self->getTrim();
}

void spine_style_set_trim(spine_style self, /*@null*/ spine_trim trim) {
	Style *_self = (Style *) self;
	_self->setTrim((Trim *) trim);
}

/*@null*/ spine_feather spine_style_get_feather(spine_style self) {
	Style *_self = (Style *) self;
	return (spine_feather) _self->getFeather();
}

void spine_style_set_feather(spine_style self, /*@null*/ spine_feather feather) {
	Style *_self = (Style *) self;
	_self->setFeather((Feather *) feather);
}

bool spine_style_get_local(spine_style self) {
	Style *_self = (Style *) self;
	return _self->getLocal();
}

void spine_style_set_local(spine_style self, bool local) {
	Style *_self = (Style *) self;
	_self->setLocal(local);
}

spine_array_int spine_style_get_contours(spine_style self) {
	Style *_self = (Style *) self;
	return (spine_array_int) &_self->getContours();
}

bool spine_style_has_contours(spine_style self) {
	Style *_self = (Style *) self;
	return _self->hasContours();
}

void spine_style_set_contours(spine_style self, spine_array_int contours) {
	Style *_self = (Style *) self;
	_self->setContours(*((Array<int> *) contours));
}

void spine_style_clear_contours(spine_style self) {
	Style *_self = (Style *) self;
	_self->clearContours();
}

bool spine_style_get_rotated(spine_style self) {
	Style *_self = (Style *) self;
	return _self->getRotated();
}

void spine_style_set_rotated(spine_style self, bool rotated) {
	Style *_self = (Style *) self;
	_self->setRotated(rotated);
}

int spine_style_get_bone(spine_style self) {
	Style *_self = (Style *) self;
	return _self->getBone();
}

void spine_style_set_bone(spine_style self, int bone) {
	Style *_self = (Style *) self;
	_self->setBone(bone);
}

int spine_style_get_block_index(spine_style self) {
	Style *_self = (Style *) self;
	return _self->getBlockIndex();
}

int spine_style_get_block_trim(spine_style self) {
	Style *_self = (Style *) self;
	return _self->getBlockTrim();
}

int spine_style_get_block_feather(spine_style self) {
	Style *_self = (Style *) self;
	return _self->getBlockFeather();
}

int spine_style_get_block_gradient(spine_style self) {
	Style *_self = (Style *) self;
	return _self->getBlockGradient();
}

int spine_style_get_block_texture(spine_style self) {
	Style *_self = (Style *) self;
	return _self->getBlockTexture();
}

void spine_style_set_trim_start(spine_style self, float start) {
	Style *_self = (Style *) self;
	_self->setTrimStart(start);
}

void spine_style_set_trim_end(spine_style self, float end) {
	Style *_self = (Style *) self;
	_self->setTrimEnd(end);
}

void spine_style_set_trim_offset(spine_style self, float offset) {
	Style *_self = (Style *) self;
	_self->setTrimOffset(offset);
}

void spine_style_set_feather_strength(spine_style self, float strength) {
	Style *_self = (Style *) self;
	_self->setFeatherStrength(strength);
}

void spine_style_set_gradient_offset(spine_style self, float offset) {
	Style *_self = (Style *) self;
	_self->setGradientOffset(offset);
}

void spine_style_set_texture_offset_x(spine_style self, float offsetX) {
	Style *_self = (Style *) self;
	_self->setTextureOffsetX(offsetX);
}

void spine_style_set_texture_offset_y(spine_style self, float offsetY) {
	Style *_self = (Style *) self;
	_self->setTextureOffsetY(offsetY);
}

void spine_style_set_sequence_index(spine_style self, int index) {
	Style *_self = (Style *) self;
	_self->setSequenceIndex(index);
}

void spine_style_set_stop(spine_style self, int index, float position, float r, float g, float b, float a) {
	Style *_self = (Style *) self;
	_self->setStop(index, position, r, g, b, a);
}

/*@null*/ spine_style spine_style_copy(spine_style self) {
	Style *_self = (Style *) self;
	return (spine_style) _self->copy();
}

spine_rtti spine_style_rtti(void) {
	return (spine_rtti) &Style::rtti;
}
