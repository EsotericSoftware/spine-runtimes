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

#include "paint.h"
#include <spine/spine.h>

using namespace spine;

spine_paint spine_paint_create(void) {
	return (spine_paint) new (__FILE__, __LINE__) Paint();
}

spine_paint spine_paint_create2(spine_paint other) {
	return (spine_paint) new (__FILE__, __LINE__) Paint(*((const Paint *) other));
}

void spine_paint_dispose(spine_paint self) {
	delete (Paint *) self;
}

spine_paint_type spine_paint_get_type(spine_paint self) {
	Paint *_self = (Paint *) self;
	return (spine_paint_type) _self->getType();
}

void spine_paint_set_type(spine_paint self, spine_paint_type type) {
	Paint *_self = (Paint *) self;
	_self->setType((PaintType) type);
}

spine_tile spine_paint_get_tile(spine_paint self) {
	Paint *_self = (Paint *) self;
	return (spine_tile) _self->getTile();
}

void spine_paint_set_tile(spine_paint self, spine_tile tile) {
	Paint *_self = (Paint *) self;
	_self->setTile((Tile) tile);
}

spine_tile spine_paint_get_tile_x(spine_paint self) {
	Paint *_self = (Paint *) self;
	return (spine_tile) _self->getTileX();
}

void spine_paint_set_tile_x(spine_paint self, spine_tile tileX) {
	Paint *_self = (Paint *) self;
	_self->setTileX((Tile) tileX);
}

spine_tile spine_paint_get_tile_y(spine_paint self) {
	Paint *_self = (Paint *) self;
	return (spine_tile) _self->getTileY();
}

void spine_paint_set_tile_y(spine_paint self, spine_tile tileY) {
	Paint *_self = (Paint *) self;
	_self->setTileY((Tile) tileY);
}

float spine_paint_get_offset(spine_paint self) {
	Paint *_self = (Paint *) self;
	return _self->getOffset();
}

void spine_paint_set_offset(spine_paint self, float offset) {
	Paint *_self = (Paint *) self;
	_self->setOffset(offset);
}

float spine_paint_get_offset_x(spine_paint self) {
	Paint *_self = (Paint *) self;
	return _self->getOffsetX();
}

void spine_paint_set_offset_x(spine_paint self, float offsetX) {
	Paint *_self = (Paint *) self;
	_self->setOffsetX(offsetX);
}

float spine_paint_get_offset_y(spine_paint self) {
	Paint *_self = (Paint *) self;
	return _self->getOffsetY();
}

void spine_paint_set_offset_y(spine_paint self, float offsetY) {
	Paint *_self = (Paint *) self;
	_self->setOffsetY(offsetY);
}

spine_array_float spine_paint_get_stops(spine_paint self) {
	Paint *_self = (Paint *) self;
	return (spine_array_float) &_self->getStops();
}

bool spine_paint_set_stops(spine_paint self, spine_array_float stops) {
	Paint *_self = (Paint *) self;
	return _self->setStops(*((Array<float> *) stops));
}

int spine_paint_get_anchor(spine_paint self) {
	Paint *_self = (Paint *) self;
	return _self->getAnchor();
}

void spine_paint_set_anchor(spine_paint self, int anchor) {
	Paint *_self = (Paint *) self;
	_self->setAnchor(anchor);
}

const char *spine_paint_get_path(spine_paint self) {
	Paint *_self = (Paint *) self;
	return _self->getPath().buffer();
}

void spine_paint_set_path(spine_paint self, const char *path) {
	Paint *_self = (Paint *) self;
	_self->setPath(String(path));
}

/*@null*/ spine_sequence spine_paint_get_sequence(spine_paint self) {
	Paint *_self = (Paint *) self;
	return (spine_sequence) _self->getSequence();
}

void spine_paint_set_sequence(spine_paint self, /*@null*/ spine_sequence sequence) {
	Paint *_self = (Paint *) self;
	_self->setSequence((Sequence *) sequence);
}
