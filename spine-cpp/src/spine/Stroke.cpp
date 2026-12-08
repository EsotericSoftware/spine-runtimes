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

#include <spine/Stroke.h>

#include <spine/MathUtil.h>
#include <spine/ShapeAttachment.h>

using namespace spine;

Dash::Dash() : _phase(0), _fit(false) {
	_pattern.add(10);
	_pattern.add(10);
}

Dash::Dash(const Dash &other) : SpineObject(), _pattern(other._pattern), _phase(other._phase), _fit(other._fit) {
}

Array<float> &Dash::getPattern() {
	return _pattern;
}

void Dash::setPattern(Array<float> &pattern) {
	_pattern.clearAndAddAll(pattern);
}

float Dash::getPhase() {
	return _phase;
}

void Dash::setPhase(float phase) {
	_phase = phase;
}

bool Dash::getFit() {
	return _fit;
}

void Dash::setFit(bool fit) {
	_fit = fit;
}

Taper::Taper() : _startLength(0.25f), _endLength(0.25f), _startWidth(0), _endWidth(0), _startEase(1), _endEase(1), _relative(true) {
}

Taper::Taper(const Taper &other)
	: SpineObject(), _startLength(other._startLength), _endLength(other._endLength), _startWidth(other._startWidth), _endWidth(other._endWidth),
	  _startEase(other._startEase), _endEase(other._endEase), _relative(other._relative) {
}

float Taper::getStartLength() {
	return _startLength;
}

void Taper::setStartLength(float startLength) {
	_startLength = startLength;
}

float Taper::getEndLength() {
	return _endLength;
}

void Taper::setEndLength(float endLength) {
	_endLength = endLength;
}

float Taper::getStartWidth() {
	return _startWidth;
}

void Taper::setStartWidth(float startWidth) {
	_startWidth = startWidth;
}

float Taper::getEndWidth() {
	return _endWidth;
}

void Taper::setEndWidth(float endWidth) {
	_endWidth = endWidth;
}

float Taper::getStartEase() {
	return _startEase;
}

void Taper::setStartEase(float startEase) {
	_startEase = startEase;
}

float Taper::getEndEase() {
	return _endEase;
}

void Taper::setEndEase(float endEase) {
	_endEase = endEase;
}

bool Taper::getRelative() {
	return _relative;
}

void Taper::setRelative(bool relative) {
	_relative = relative;
}

RTTI_IMPL(Stroke, Style)

Stroke::Stroke()
	: Style(), _width(1), _join(Join_Miter), _cap(Cap_Butt), _align(Align_Center), _miterLimit(4), _dash(NULL), _taper(NULL), _blockDash(-1),
	  _blockTaper(-1) {
}

Stroke::Stroke(const Stroke &other)
	: Style(other), _width(other._width), _join(other._join), _cap(other._cap), _align(other._align), _miterLimit(other._miterLimit),
	  _dash(other._dash == NULL ? NULL : new(__FILE__, __LINE__) Dash(*other._dash)),
	  _taper(other._taper == NULL ? NULL : new(__FILE__, __LINE__) Taper(*other._taper)), _blockDash(-1), _blockTaper(-1) {
}

Stroke::~Stroke() {
	delete _dash;
	delete _taper;
}

Style *Stroke::copy() {
	return new (__FILE__, __LINE__) Stroke(*this);
}

int Stroke::layout(int blockIndex) {
	Style::layout(blockIndex);
	blockIndex += MITER_LIMIT + 1;
	if (_dash != NULL) {
		_blockDash = blockIndex;
		blockIndex += DASH_PATTERN + (int) _dash->_pattern.size();
	} else
		_blockDash = -1;
	if (_taper != NULL) {
		_blockTaper = blockIndex;
		blockIndex += TAPER_END_EASE + 1;
	} else
		_blockTaper = -1;
	return layoutTail(blockIndex);
}

void Stroke::write(Array<float> &block) {
	Style::write(block);
	block[_blockIndex + WIDTH] = _width;
	block[_blockIndex + MITER_LIMIT] = _miterLimit;
	if (_blockDash != -1) {
		block[_blockDash + DASH_PHASE] = _dash->_phase;
		for (size_t i = 0, n = _dash->_pattern.size(); i < n; i++) block[_blockDash + DASH_PATTERN + i] = _dash->_pattern[i];
	}
	if (_blockTaper != -1) {
		block[_blockTaper + TAPER_START_LENGTH] = _taper->_startLength;
		block[_blockTaper + TAPER_END_LENGTH] = _taper->_endLength;
		block[_blockTaper + TAPER_START_WIDTH] = _taper->_startWidth;
		block[_blockTaper + TAPER_END_WIDTH] = _taper->_endWidth;
		block[_blockTaper + TAPER_START_EASE] = _taper->_startEase;
		block[_blockTaper + TAPER_END_EASE] = _taper->_endEase;
	}
}

float Stroke::getWidth() {
	return _width;
}

void Stroke::setWidth(float width) {
	_width = width;
	if (_blockIndex != -1) _attachment->_styleBlock[_blockIndex + WIDTH] = width;
}

Join Stroke::getJoin() {
	return _join;
}

void Stroke::setJoin(Join join) {
	_join = join;
}

Cap Stroke::getCap() {
	return _cap;
}

void Stroke::setCap(Cap cap) {
	_cap = cap;
}

Align Stroke::getAlign() {
	return _align;
}

void Stroke::setAlign(Align align) {
	_align = align;
}

float Stroke::getMiterLimit() {
	return _miterLimit;
}

void Stroke::setMiterLimit(float miterLimit) {
	_miterLimit = miterLimit;
	if (_blockIndex != -1) _attachment->_styleBlock[_blockIndex + MITER_LIMIT] = miterLimit;
}

Dash *Stroke::getDash() {
	return _dash;
}

void Stroke::setDash(Dash *dash) {
	if (_dash != dash) delete _dash;
	_dash = dash;
}

Taper *Stroke::getTaper() {
	return _taper;
}

void Stroke::setTaper(Taper *taper) {
	if (_taper != taper) delete _taper;
	_taper = taper;
}

int Stroke::getBlockDash() {
	return _blockDash;
}

int Stroke::getBlockTaper() {
	return _blockTaper;
}

void Stroke::setDashPhase(float phase) {
	_dash->_phase = phase;
	if (_blockDash != -1) _attachment->_styleBlock[_blockDash + DASH_PHASE] = phase;
}

void Stroke::setDashLength(int index, float length) {
	_dash->_pattern[index] = length;
	if (_blockDash != -1) _attachment->_styleBlock[_blockDash + DASH_PATTERN + index] = length;
}

void Stroke::setTaperStart(float length, float width, float ease) {
	_taper->_startLength = length;
	_taper->_startWidth = width;
	_taper->_startEase = ease;
	if (_blockTaper == -1) return;
	Array<float> &block = _attachment->_styleBlock;
	block[_blockTaper + TAPER_START_LENGTH] = length;
	block[_blockTaper + TAPER_START_WIDTH] = width;
	block[_blockTaper + TAPER_START_EASE] = ease;
}

void Stroke::setTaperEnd(float length, float width, float ease) {
	_taper->_endLength = length;
	_taper->_endWidth = width;
	_taper->_endEase = ease;
	if (_blockTaper == -1) return;
	Array<float> &block = _attachment->_styleBlock;
	block[_blockTaper + TAPER_END_LENGTH] = length;
	block[_blockTaper + TAPER_END_WIDTH] = width;
	block[_blockTaper + TAPER_END_EASE] = ease;
}

float Stroke::reach(float width, Join join, float miterLimit) {
	float miter = MathUtil::max(miterLimit, 1.0f);// Timeline curves can take it under 1, where it draws as 1.
	if (join == Join_Miter || join == Join_MiterClip) return width * miter;
	if (join == Join_Arc) return width * MathUtil::sqrt(1 + miter * miter);
	return width;
}
