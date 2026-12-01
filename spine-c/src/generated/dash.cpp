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

#include "dash.h"
#include <spine/spine.h>

using namespace spine;

spine_dash spine_dash_create(void) {
	return (spine_dash) new (__FILE__, __LINE__) Dash();
}

spine_dash spine_dash_create2(spine_dash other) {
	return (spine_dash) new (__FILE__, __LINE__) Dash(*((const Dash *) other));
}

void spine_dash_dispose(spine_dash self) {
	delete (Dash *) self;
}

spine_array_float spine_dash_get_pattern(spine_dash self) {
	Dash *_self = (Dash *) self;
	return (spine_array_float) &_self->getPattern();
}

void spine_dash_set_pattern(spine_dash self, spine_array_float pattern) {
	Dash *_self = (Dash *) self;
	_self->setPattern(*((Array<float> *) pattern));
}

float spine_dash_get_phase(spine_dash self) {
	Dash *_self = (Dash *) self;
	return _self->getPhase();
}

void spine_dash_set_phase(spine_dash self, float phase) {
	Dash *_self = (Dash *) self;
	_self->setPhase(phase);
}

bool spine_dash_get_fit(spine_dash self) {
	Dash *_self = (Dash *) self;
	return _self->getFit();
}

void spine_dash_set_fit(spine_dash self, bool fit) {
	Dash *_self = (Dash *) self;
	_self->setFit(fit);
}
