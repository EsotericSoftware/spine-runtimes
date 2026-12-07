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

#include <spine/Style.h>

#include <spine/Feather.h>
#include <spine/Paint.h>
#include <spine/Sequence.h>
#include <spine/ShapeAttachment.h>
#include <spine/Trim.h>

using namespace spine;

RTTI_IMPL_NOPARENT(Style)

Style::Style()
	: _name(""), _visible(true), _color(1, 1, 1, 1), _blend(BlendMode_Normal), _hasBlend(false), _gradient(NULL), _texture(NULL), _trim(NULL),
	  _feather(NULL), _local(true), _hasContours(false), _rotated(false), _bone(-1), _attachment(NULL), _offset(-1), _trimOffset(-1),
	  _featherOffset(-1), _stopsOffset(-1), _sequenceOffset(-1) {
	_bounds[0] = _bounds[1] = _bounds[2] = _bounds[3] = 0;
}

Style::Style(const Style &other)
	: SpineObject(), _name(other._name), _visible(other._visible), _color(other._color), _blend(other._blend), _hasBlend(other._hasBlend),
	  _gradient(other._gradient == NULL ? NULL : new(__FILE__, __LINE__) Paint(*other._gradient)),
	  _texture(other._texture == NULL ? NULL : new(__FILE__, __LINE__) Paint(*other._texture)),
	  _trim(other._trim == NULL ? NULL : new(__FILE__, __LINE__) Trim(*other._trim)),
	  _feather(other._feather == NULL ? NULL : new(__FILE__, __LINE__) Feather(*other._feather)), _local(other._local), _contours(other._contours),
	  _hasContours(other._hasContours), _rotated(other._rotated), _bone(other._bone), _attachment(NULL), _offset(-1), _trimOffset(-1),
	  _featherOffset(-1), _stopsOffset(-1), _sequenceOffset(-1) {
	_bounds[0] = _bounds[1] = _bounds[2] = _bounds[3] = 0;
}

Style::~Style() {
	delete _gradient;
	delete _texture;
	delete _trim;
	delete _feather;
}

int Style::layout(int offset) {
	_offset = offset;
	return offset + A + 1;
}

int Style::layoutTail(int offset) {
	if (_trim != NULL) {
		_trimOffset = offset;
		offset += TRIM_OFFSET + 1;
	} else
		_trimOffset = -1;
	_featherOffset = _feather == NULL ? -1 : offset++;
	if (_gradient != NULL && _gradient->_stops.size() > 0) {
		_stopsOffset = offset;
		offset += (int) _gradient->_stops.size();
	} else
		_stopsOffset = -1;
	_sequenceOffset = _texture == NULL || _texture->_sequence == NULL || !_texture->_sequence->hasPathSuffix() ? -1 : offset++;
	return offset;
}

void Style::write(Array<float> &block) {
	int i = _offset;
	block[i + VISIBLE] = _visible ? 1.0f : 0.0f;
	block[i + R] = _color.r;
	block[i + G] = _color.g;
	block[i + B] = _color.b;
	block[i + A] = _color.a;
	if (_trimOffset != -1) {
		block[_trimOffset + TRIM_START] = _trim->_start;
		block[_trimOffset + TRIM_END] = _trim->_end;
		block[_trimOffset + TRIM_OFFSET] = _trim->_offset;
	}
	if (_featherOffset != -1) block[_featherOffset] = _feather->_strength;
	if (_stopsOffset != -1) {
		Array<float> &stops = _gradient->_stops;
		for (size_t ii = 0, n = stops.size(); ii < n; ii++) block[_stopsOffset + ii] = stops[ii];
	}
	if (_sequenceOffset != -1) block[_sequenceOffset] = (float) _texture->_sequence->getSetupIndex();
}

const String &Style::getName() {
	return _name;
}

void Style::setName(const String &name) {
	_name = name;
}

bool Style::getVisible() {
	return _visible;
}

void Style::setVisible(bool visible) {
	_visible = visible;
	if (_offset != -1) _attachment->_styleBlock[_offset + VISIBLE] = visible ? 1.0f : 0.0f;
}

Color &Style::getColor() {
	return _color;
}

void Style::setColor(float r, float g, float b, float a) {
	_color.set(r, g, b, a);
	if (_offset == -1) return;
	Array<float> &block = _attachment->_styleBlock;
	int i = _offset;
	block[i + R] = r;
	block[i + G] = g;
	block[i + B] = b;
	block[i + A] = a;
}

BlendMode Style::getBlend() {
	return _blend;
}

bool Style::hasBlend() {
	return _hasBlend;
}

bool Style::setBlend(BlendMode blend) {
	if (!BlendMode_isSimple(blend)) return false;
	_blend = blend;
	_hasBlend = true;
	if (_attachment != NULL) _attachment->updateStyleFlags();
	return true;
}

void Style::clearBlend() {
	_blend = BlendMode_Normal;
	_hasBlend = false;
	if (_attachment != NULL) _attachment->updateStyleFlags();
}

Paint *Style::getGradient() {
	return _gradient;
}

bool Style::setGradient(Paint *gradient) {
	if (gradient != NULL && gradient->getType() == PaintType_Texture) return false;
	if (_gradient != gradient) delete _gradient;
	_gradient = gradient;
	return true;
}

Paint *Style::getTexture() {
	return _texture;
}

bool Style::setTexture(Paint *texture) {
	if (texture != NULL && texture->getType() != PaintType_Texture) return false;
	if (_texture != texture) delete _texture;
	_texture = texture;
	return true;
}

Trim *Style::getTrim() {
	return _trim;
}

void Style::setTrim(Trim *trim) {
	if (_trim != trim) delete _trim;
	_trim = trim;
}

Feather *Style::getFeather() {
	return _feather;
}

void Style::setFeather(Feather *feather) {
	if (_feather != feather) delete _feather;
	_feather = feather;
}

bool Style::getLocal() {
	return _local;
}

void Style::setLocal(bool local) {
	_local = local;
}

Array<int> &Style::getContours() {
	return _contours;
}

bool Style::hasContours() {
	return _hasContours;
}

void Style::setContours(Array<int> &contours) {
	_contours.clearAndAddAll(contours);
	_hasContours = true;
	if (_attachment != NULL) _attachment->updateStyle(*this);
}

void Style::clearContours() {
	_contours.clear();
	_hasContours = false;
	if (_attachment != NULL) _attachment->updateStyle(*this);
}

bool Style::getRotated() {
	return _rotated;
}

void Style::setRotated(bool rotated) {
	_rotated = rotated;
}

int Style::getBone() {
	return _bone;
}

void Style::setBone(int bone) {
	_bone = bone;
	if (_attachment != NULL) _attachment->updateStyle(*this);
}

int Style::getOffset() {
	return _offset;
}

int Style::getTrimOffset() {
	return _trimOffset;
}

int Style::getFeatherOffset() {
	return _featherOffset;
}

int Style::getStopsOffset() {
	return _stopsOffset;
}

int Style::getSequenceOffset() {
	return _sequenceOffset;
}

void Style::setTrimStart(float start) {
	_trim->_start = start;
	if (_trimOffset != -1) _attachment->_styleBlock[_trimOffset + TRIM_START] = start;
}

void Style::setTrimEnd(float end) {
	_trim->_end = end;
	if (_trimOffset != -1) _attachment->_styleBlock[_trimOffset + TRIM_END] = end;
}

void Style::setTrimOffset(float offset) {
	_trim->_offset = offset;
	if (_trimOffset != -1) _attachment->_styleBlock[_trimOffset + TRIM_OFFSET] = offset;
}

void Style::setFeatherStrength(float strength) {
	_feather->_strength = strength;
	if (_featherOffset != -1) _attachment->_styleBlock[_featherOffset] = strength;
}

void Style::setSequenceIndex(int index) {
	_texture->_sequence->setSetupIndex(index);
	if (_sequenceOffset != -1) _attachment->_styleBlock[_sequenceOffset] = (float) index;
}

void Style::setStop(int index, float position, float r, float g, float b, float a) {
	Array<float> &stops = _gradient->_stops;
	int i = index * 5;
	stops[i] = position;
	stops[i + 1] = r;
	stops[i + 2] = g;
	stops[i + 3] = b;
	stops[i + 4] = a;
	if (_stopsOffset == -1) return;
	Array<float> &block = _attachment->_styleBlock;
	i += _stopsOffset;
	block[i] = position;
	block[i + 1] = r;
	block[i + 2] = g;
	block[i + 3] = b;
	block[i + 4] = a;
}
