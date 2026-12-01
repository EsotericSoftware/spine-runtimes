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

#include "draw_order.h"
#include <spine/spine.h>

using namespace spine;

spine_draw_order spine_draw_order_create(spine_array_slot setupPose) {
	return (spine_draw_order) new (__FILE__, __LINE__) DrawOrder(*((Array<Slot *> *) setupPose));
}

void spine_draw_order_dispose(spine_draw_order self) {
	delete (DrawOrder *) self;
}

void spine_draw_order_setup_pose(spine_draw_order self) {
	DrawOrder *_self = (DrawOrder *) self;
	_self->setupPose();
}

spine_array_slot spine_draw_order_get_pose(spine_draw_order self) {
	DrawOrder *_self = (DrawOrder *) self;
	return (spine_array_slot) &_self->getPose();
}

spine_array_slot spine_draw_order_get_applied_pose(spine_draw_order self) {
	DrawOrder *_self = (DrawOrder *) self;
	return (spine_array_slot) &_self->getAppliedPose();
}

void spine_draw_order_unconstrained(spine_draw_order self) {
	DrawOrder *_self = (DrawOrder *) self;
	_self->unconstrained();
}

spine_array_slot spine_draw_order_constrain(spine_draw_order self, bool copy) {
	DrawOrder *_self = (DrawOrder *) self;
	return (spine_array_slot) &_self->constrain(copy);
}
