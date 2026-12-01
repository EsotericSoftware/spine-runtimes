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

#include "taper.h"
#include <spine/spine.h>

using namespace spine;

spine_taper spine_taper_create(void) {
	return (spine_taper) new (__FILE__, __LINE__) Taper();
}

spine_taper spine_taper_create2(spine_taper other) {
	return (spine_taper) new (__FILE__, __LINE__) Taper(*((const Taper *) other));
}

void spine_taper_dispose(spine_taper self) {
	delete (Taper *) self;
}

float spine_taper_get_start_length(spine_taper self) {
	Taper *_self = (Taper *) self;
	return _self->getStartLength();
}

void spine_taper_set_start_length(spine_taper self, float startLength) {
	Taper *_self = (Taper *) self;
	_self->setStartLength(startLength);
}

float spine_taper_get_end_length(spine_taper self) {
	Taper *_self = (Taper *) self;
	return _self->getEndLength();
}

void spine_taper_set_end_length(spine_taper self, float endLength) {
	Taper *_self = (Taper *) self;
	_self->setEndLength(endLength);
}

float spine_taper_get_start_width(spine_taper self) {
	Taper *_self = (Taper *) self;
	return _self->getStartWidth();
}

void spine_taper_set_start_width(spine_taper self, float startWidth) {
	Taper *_self = (Taper *) self;
	_self->setStartWidth(startWidth);
}

float spine_taper_get_end_width(spine_taper self) {
	Taper *_self = (Taper *) self;
	return _self->getEndWidth();
}

void spine_taper_set_end_width(spine_taper self, float endWidth) {
	Taper *_self = (Taper *) self;
	_self->setEndWidth(endWidth);
}

float spine_taper_get_start_ease(spine_taper self) {
	Taper *_self = (Taper *) self;
	return _self->getStartEase();
}

void spine_taper_set_start_ease(spine_taper self, float startEase) {
	Taper *_self = (Taper *) self;
	_self->setStartEase(startEase);
}

float spine_taper_get_end_ease(spine_taper self) {
	Taper *_self = (Taper *) self;
	return _self->getEndEase();
}

void spine_taper_set_end_ease(spine_taper self, float endEase) {
	Taper *_self = (Taper *) self;
	_self->setEndEase(endEase);
}

bool spine_taper_get_relative(spine_taper self) {
	Taper *_self = (Taper *) self;
	return _self->getRelative();
}

void spine_taper_set_relative(spine_taper self, bool relative) {
	Taper *_self = (Taper *) self;
	_self->setRelative(relative);
}
