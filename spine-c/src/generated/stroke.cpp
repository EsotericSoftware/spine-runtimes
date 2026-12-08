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

#include "stroke.h"
#include <spine/spine.h>

using namespace spine;

spine_stroke spine_stroke_create(void) {
	return (spine_stroke) new (__FILE__, __LINE__) Stroke();
}

spine_stroke spine_stroke_create2(spine_stroke other) {
	return (spine_stroke) new (__FILE__, __LINE__) Stroke(*((const Stroke *) other));
}

void spine_stroke_dispose(spine_stroke self) {
	delete (Stroke *) self;
}

spine_rtti spine_stroke_get_rtti(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return (spine_rtti) &_self->getRTTI();
}

float spine_stroke_get_width(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return _self->getWidth();
}

void spine_stroke_set_width(spine_stroke self, float width) {
	Stroke *_self = (Stroke *) self;
	_self->setWidth(width);
}

spine_join spine_stroke_get_join(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return (spine_join) _self->getJoin();
}

void spine_stroke_set_join(spine_stroke self, spine_join join) {
	Stroke *_self = (Stroke *) self;
	_self->setJoin((Join) join);
}

spine_cap spine_stroke_get_cap(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return (spine_cap) _self->getCap();
}

void spine_stroke_set_cap(spine_stroke self, spine_cap cap) {
	Stroke *_self = (Stroke *) self;
	_self->setCap((Cap) cap);
}

spine_align spine_stroke_get_align(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return (spine_align) _self->getAlign();
}

void spine_stroke_set_align(spine_stroke self, spine_align align) {
	Stroke *_self = (Stroke *) self;
	_self->setAlign((Align) align);
}

float spine_stroke_get_miter_limit(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return _self->getMiterLimit();
}

void spine_stroke_set_miter_limit(spine_stroke self, float miterLimit) {
	Stroke *_self = (Stroke *) self;
	_self->setMiterLimit(miterLimit);
}

/*@null*/ spine_dash spine_stroke_get_dash(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return (spine_dash) _self->getDash();
}

void spine_stroke_set_dash(spine_stroke self, /*@null*/ spine_dash dash) {
	Stroke *_self = (Stroke *) self;
	_self->setDash((Dash *) dash);
}

/*@null*/ spine_taper spine_stroke_get_taper(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return (spine_taper) _self->getTaper();
}

void spine_stroke_set_taper(spine_stroke self, /*@null*/ spine_taper taper) {
	Stroke *_self = (Stroke *) self;
	_self->setTaper((Taper *) taper);
}

int spine_stroke_get_block_dash(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return _self->getBlockDash();
}

int spine_stroke_get_block_taper(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return _self->getBlockTaper();
}

void spine_stroke_set_dash_phase(spine_stroke self, float phase) {
	Stroke *_self = (Stroke *) self;
	_self->setDashPhase(phase);
}

void spine_stroke_set_dash_length(spine_stroke self, int index, float length) {
	Stroke *_self = (Stroke *) self;
	_self->setDashLength(index, length);
}

void spine_stroke_set_taper_start(spine_stroke self, float length, float width, float ease) {
	Stroke *_self = (Stroke *) self;
	_self->setTaperStart(length, width, ease);
}

void spine_stroke_set_taper_end(spine_stroke self, float length, float width, float ease) {
	Stroke *_self = (Stroke *) self;
	_self->setTaperEnd(length, width, ease);
}

/*@null*/ spine_style spine_stroke_copy(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return (spine_style) _self->copy();
}

float spine_stroke_reach(float width, spine_join join, float miterLimit) {
	return Stroke::reach(width, (Join) join, miterLimit);
}

const char *spine_stroke_get_name(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return _self->getName().buffer();
}

void spine_stroke_set_name(spine_stroke self, const char *name) {
	Stroke *_self = (Stroke *) self;
	_self->setName(String(name));
}

bool spine_stroke_get_visible(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return _self->getVisible();
}

void spine_stroke_set_visible(spine_stroke self, bool visible) {
	Stroke *_self = (Stroke *) self;
	_self->setVisible(visible);
}

spine_color spine_stroke_get_color(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return (spine_color) &_self->getColor();
}

void spine_stroke_set_color(spine_stroke self, float r, float g, float b, float a) {
	Stroke *_self = (Stroke *) self;
	_self->setColor(r, g, b, a);
}

spine_blend_mode spine_stroke_get_blend(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return (spine_blend_mode) _self->getBlend();
}

bool spine_stroke_has_blend(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return _self->hasBlend();
}

bool spine_stroke_set_blend(spine_stroke self, spine_blend_mode blend) {
	Stroke *_self = (Stroke *) self;
	return _self->setBlend((BlendMode) blend);
}

void spine_stroke_clear_blend(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	_self->clearBlend();
}

/*@null*/ spine_paint spine_stroke_get_gradient(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return (spine_paint) _self->getGradient();
}

bool spine_stroke_set_gradient(spine_stroke self, /*@null*/ spine_paint gradient) {
	Stroke *_self = (Stroke *) self;
	return _self->setGradient((Paint *) gradient);
}

/*@null*/ spine_paint spine_stroke_get_texture(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return (spine_paint) _self->getTexture();
}

bool spine_stroke_set_texture(spine_stroke self, /*@null*/ spine_paint texture) {
	Stroke *_self = (Stroke *) self;
	return _self->setTexture((Paint *) texture);
}

/*@null*/ spine_trim spine_stroke_get_trim(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return (spine_trim) _self->getTrim();
}

void spine_stroke_set_trim(spine_stroke self, /*@null*/ spine_trim trim) {
	Stroke *_self = (Stroke *) self;
	_self->setTrim((Trim *) trim);
}

/*@null*/ spine_feather spine_stroke_get_feather(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return (spine_feather) _self->getFeather();
}

void spine_stroke_set_feather(spine_stroke self, /*@null*/ spine_feather feather) {
	Stroke *_self = (Stroke *) self;
	_self->setFeather((Feather *) feather);
}

bool spine_stroke_get_local(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return _self->getLocal();
}

void spine_stroke_set_local(spine_stroke self, bool local) {
	Stroke *_self = (Stroke *) self;
	_self->setLocal(local);
}

spine_array_int spine_stroke_get_contours(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return (spine_array_int) &_self->getContours();
}

bool spine_stroke_has_contours(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return _self->hasContours();
}

void spine_stroke_set_contours(spine_stroke self, spine_array_int contours) {
	Stroke *_self = (Stroke *) self;
	_self->setContours(*((Array<int> *) contours));
}

void spine_stroke_clear_contours(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	_self->clearContours();
}

bool spine_stroke_get_rotated(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return _self->getRotated();
}

void spine_stroke_set_rotated(spine_stroke self, bool rotated) {
	Stroke *_self = (Stroke *) self;
	_self->setRotated(rotated);
}

int spine_stroke_get_bone(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return _self->getBone();
}

void spine_stroke_set_bone(spine_stroke self, int bone) {
	Stroke *_self = (Stroke *) self;
	_self->setBone(bone);
}

int spine_stroke_get_block_index(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return _self->getBlockIndex();
}

int spine_stroke_get_block_trim(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return _self->getBlockTrim();
}

int spine_stroke_get_block_feather(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return _self->getBlockFeather();
}

int spine_stroke_get_block_gradient(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return _self->getBlockGradient();
}

int spine_stroke_get_block_texture(spine_stroke self) {
	Stroke *_self = (Stroke *) self;
	return _self->getBlockTexture();
}

void spine_stroke_set_trim_start(spine_stroke self, float start) {
	Stroke *_self = (Stroke *) self;
	_self->setTrimStart(start);
}

void spine_stroke_set_trim_end(spine_stroke self, float end) {
	Stroke *_self = (Stroke *) self;
	_self->setTrimEnd(end);
}

void spine_stroke_set_trim_offset(spine_stroke self, float offset) {
	Stroke *_self = (Stroke *) self;
	_self->setTrimOffset(offset);
}

void spine_stroke_set_feather_strength(spine_stroke self, float strength) {
	Stroke *_self = (Stroke *) self;
	_self->setFeatherStrength(strength);
}

void spine_stroke_set_gradient_offset(spine_stroke self, float offset) {
	Stroke *_self = (Stroke *) self;
	_self->setGradientOffset(offset);
}

void spine_stroke_set_texture_offset_x(spine_stroke self, float offsetX) {
	Stroke *_self = (Stroke *) self;
	_self->setTextureOffsetX(offsetX);
}

void spine_stroke_set_texture_offset_y(spine_stroke self, float offsetY) {
	Stroke *_self = (Stroke *) self;
	_self->setTextureOffsetY(offsetY);
}

void spine_stroke_set_sequence_index(spine_stroke self, int index) {
	Stroke *_self = (Stroke *) self;
	_self->setSequenceIndex(index);
}

void spine_stroke_set_stop(spine_stroke self, int index, float position, float r, float g, float b, float a) {
	Stroke *_self = (Stroke *) self;
	_self->setStop(index, position, r, g, b, a);
}

spine_rtti spine_stroke_rtti(void) {
	return (spine_rtti) &Stroke::rtti;
}
