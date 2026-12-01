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

#include "feather.h"
#include <spine/spine.h>

using namespace spine;

spine_feather spine_feather_create(void) {
	return (spine_feather) new (__FILE__, __LINE__) Feather();
}

spine_feather spine_feather_create2(spine_feather other) {
	return (spine_feather) new (__FILE__, __LINE__) Feather(*((const Feather *) other));
}

void spine_feather_dispose(spine_feather self) {
	delete (Feather *) self;
}

float spine_feather_get_strength(spine_feather self) {
	Feather *_self = (Feather *) self;
	return _self->getStrength();
}

void spine_feather_set_strength(spine_feather self, float strength) {
	Feather *_self = (Feather *) self;
	_self->setStrength(strength);
}

bool spine_feather_get_inner(spine_feather self) {
	Feather *_self = (Feather *) self;
	return _self->getInner();
}

void spine_feather_set_inner(spine_feather self, bool inner) {
	Feather *_self = (Feather *) self;
	_self->setInner(inner);
}

int spine_feather_get_anchor(spine_feather self) {
	Feather *_self = (Feather *) self;
	return _self->getAnchor();
}

void spine_feather_set_anchor(spine_feather self, int anchor) {
	Feather *_self = (Feather *) self;
	_self->setAnchor(anchor);
}
