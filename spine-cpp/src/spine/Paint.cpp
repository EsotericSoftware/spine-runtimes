/******************************************************************************
 * Spine Runtimes License Agreement
 * Last updated April 5, 2025. Replaces all prior versions.
 *
 * Copyright (c) 2013-2025, Esoteric Software LLC
 *
 * Integration of the Spine Runtimes into software or otherwise creating
 * derivative works of the Spine Runtimes is permitted under the terms and
 * conditions of Section 2 of the Spine Editor License Agreement:
 * http://esotericsoftware.com/spine-editor-license
 *
 * Otherwise, it is permitted to integrate the Spine Runtimes into software
 * or otherwise create derivative works of the Spine Runtimes (collectively,
 * "Products"), provided that each user of the Products must obtain their own
 * Spine Editor license and redistribution of the Products in any form must
 * include this license and copyright notice.
 *
 * THE SPINE RUNTIMES ARE PROVIDED BY ESOTERIC SOFTWARE LLC "AS IS" AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL ESOTERIC SOFTWARE LLC BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES,
 * BUSINESS INTERRUPTION, OR LOSS OF USE, DATA, OR PROFITS) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THE SPINE RUNTIMES, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *****************************************************************************/

#include <spine/Paint.h>

#include <spine/Sequence.h>

using namespace spine;

Paint::Paint() : _type(PaintType_Linear), _tile(Tile_Clamp), _tileX(Tile_Clamp), _tileY(Tile_Clamp), _anchor(0), _sequence(NULL) {
	float stops[] = {0, 1, 1, 1, 1, 1, 0, 0, 0, 1};
	for (int i = 0; i < 10; i++) _stops.add(stops[i]);
}

Paint::Paint(const Paint &other)
	: SpineObject(), _type(other._type), _tile(other._tile), _tileX(other._tileX), _tileY(other._tileY), _stops(other._stops), _anchor(other._anchor),
	  _path(other._path), _sequence(other._sequence == NULL ? NULL : new(__FILE__, __LINE__) Sequence(*other._sequence)) {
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

Array<float> &Paint::getStops() {
	return _stops;
}

void Paint::setStops(Array<float> &stops) {
	_stops.clearAndAddAll(stops);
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
