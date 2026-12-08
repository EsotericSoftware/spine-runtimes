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

#include <spine/Paint.h>

#include <spine/Sequence.h>

using namespace spine;

Paint::Paint()
	: _type(PaintType_Linear), _tile(Tile_Clamp), _tileX(Tile_Clamp), _tileY(Tile_Clamp), _offset(0), _offsetX(0), _offsetY(0), _anchor(0),
	  _sequence(NULL) {
	float stops[] = {0, 1, 1, 1, 1, 1, 0, 0, 0, 1};
	for (int i = 0; i < 10; i++) _stops.add(stops[i]);
}

Paint::Paint(const Paint &other)
	: SpineObject(), _type(other._type), _tile(other._tile), _tileX(other._tileX), _tileY(other._tileY), _offset(other._offset),
	  _offsetX(other._offsetX), _offsetY(other._offsetY), _stops(other._stops), _anchor(other._anchor), _path(other._path),
	  _sequence(other._sequence == NULL ? NULL : new(__FILE__, __LINE__) Sequence(*other._sequence)) {
}

Paint::~Paint() {
	delete _sequence;
}

PaintType Paint::getType() {
	return _type;
}

void Paint::setType(PaintType type) {
	_type = type;
}

Tile Paint::getTile() {
	return _tile;
}

void Paint::setTile(Tile tile) {
	_tile = tile;
}

Tile Paint::getTileX() {
	return _tileX;
}

void Paint::setTileX(Tile tileX) {
	_tileX = tileX;
}

Tile Paint::getTileY() {
	return _tileY;
}

void Paint::setTileY(Tile tileY) {
	_tileY = tileY;
}

float Paint::getOffset() {
	return _offset;
}

void Paint::setOffset(float offset) {
	_offset = offset;
}

float Paint::getOffsetX() {
	return _offsetX;
}

void Paint::setOffsetX(float offsetX) {
	_offsetX = offsetX;
}

float Paint::getOffsetY() {
	return _offsetY;
}

void Paint::setOffsetY(float offsetY) {
	_offsetY = offsetY;
}

Array<float> &Paint::getStops() {
	return _stops;
}

bool Paint::setStops(Array<float> &stops) {
	if (stops.size() % 5 != 0 || stops.size() > MAX_GRADIENT_STOPS * 5) return false;
	_stops.clearAndAddAll(stops);
	return true;
}

int Paint::getAnchor() {
	return _anchor;
}

void Paint::setAnchor(int anchor) {
	_anchor = anchor;
}

const String &Paint::getPath() {
	return _path;
}

void Paint::setPath(const String &path) {
	_path = path;
}

Sequence *Paint::getSequence() {
	return _sequence;
}

void Paint::setSequence(Sequence *sequence) {
	if (_sequence != sequence) delete _sequence;
	_sequence = sequence;
}
