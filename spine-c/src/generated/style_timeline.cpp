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

#include "style_timeline.h"
#include <spine/spine.h>

using namespace spine;

void spine_style_timeline_dispose(spine_style_timeline self) {
	delete (StyleTimeline *) self;
}

spine_rtti spine_style_timeline_get_rtti(spine_style_timeline self) {
	StyleTimeline *_self = (StyleTimeline *) self;
	return (spine_rtti) &_self->getRTTI();
}

spine_shape_attachment spine_style_timeline_get_attachment(spine_style_timeline self) {
	StyleTimeline *_self = (StyleTimeline *) self;
	return (spine_shape_attachment) &_self->getAttachment();
}

int spine_style_timeline_get_block_index(spine_style_timeline self) {
	StyleTimeline *_self = (StyleTimeline *) self;
	return _self->getBlockIndex();
}

int spine_style_timeline_get_slot_index(spine_style_timeline self) {
	StyleTimeline *_self = (StyleTimeline *) self;
	return _self->getSlotIndex();
}

spine_rtti spine_style_timeline_rtti(void) {
	return (spine_rtti) &StyleTimeline::rtti;
}
