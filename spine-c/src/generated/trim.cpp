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

#include "trim.h"
#include <spine/spine.h>

using namespace spine;

spine_trim spine_trim_create(void) {
	return (spine_trim) new (__FILE__, __LINE__) Trim();
}

spine_trim spine_trim_create2(spine_trim other) {
	return (spine_trim) new (__FILE__, __LINE__) Trim(*((const Trim *) other));
}

void spine_trim_dispose(spine_trim self) {
	delete (Trim *) self;
}

float spine_trim_get_start(spine_trim self) {
	Trim *_self = (Trim *) self;
	return _self->getStart();
}

void spine_trim_set_start(spine_trim self, float start) {
	Trim *_self = (Trim *) self;
	_self->setStart(start);
}

float spine_trim_get_end(spine_trim self) {
	Trim *_self = (Trim *) self;
	return _self->getEnd();
}

void spine_trim_set_end(spine_trim self, float end) {
	Trim *_self = (Trim *) self;
	_self->setEnd(end);
}

float spine_trim_get_offset(spine_trim self) {
	Trim *_self = (Trim *) self;
	return _self->getOffset();
}

void spine_trim_set_offset(spine_trim self, float offset) {
	Trim *_self = (Trim *) self;
	_self->setOffset(offset);
}

bool spine_trim_get_sequential(spine_trim self) {
	Trim *_self = (Trim *) self;
	return _self->getSequential();
}

void spine_trim_set_sequential(spine_trim self, bool sequential) {
	Trim *_self = (Trim *) self;
	_self->setSequential(sequential);
}
