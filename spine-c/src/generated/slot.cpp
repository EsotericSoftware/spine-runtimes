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

#include "slot.h"
#include <spine/spine.h>

using namespace spine;

spine_slot spine_slot_create(spine_slot_data data, spine_skeleton skeleton) {
	return (spine_slot) new (__FILE__, __LINE__) Slot(*((SlotData *) data), *((Skeleton *) skeleton));
}

spine_slot spine_slot_create2(spine_slot slot, spine_bone bone, spine_skeleton skeleton) {
	return (spine_slot) new (__FILE__, __LINE__) Slot(*((Slot *) slot), *((Bone *) bone), *((Skeleton *) skeleton));
}

void spine_slot_dispose(spine_slot self) {
	delete (Slot *) self;
}

spine_bone spine_slot_get_bone(spine_slot self) {
	Slot *_self = (Slot *) self;
	return (spine_bone) &_self->getBone();
}

bool spine_slot_is_hidden(spine_slot self) {
	Slot *_self = (Slot *) self;
	return _self->isHidden();
}

void spine_slot_setup_pose(spine_slot self) {
	Slot *_self = (Slot *) self;
	_self->setupPose();
}

void spine_slot_reset_constrained(spine_slot self, spine_skeleton skeleton) {
	Slot *_self = (Slot *) self;
	_self->resetConstrained(*((Skeleton *) skeleton));
}

spine_slot_data spine_slot_get_data(spine_slot self) {
	Slot *_self = (Slot *) self;
	return (spine_slot_data) &_self->getData();
}

spine_slot_pose spine_slot_get_pose(spine_slot self) {
	Slot *_self = (Slot *) self;
	return (spine_slot_pose) &_self->getPose();
}

spine_slot_pose spine_slot_get_applied_pose(spine_slot self) {
	Slot *_self = (Slot *) self;
	return (spine_slot_pose) &_self->getAppliedPose();
}

spine_slot_pose spine_slot_constrain(spine_slot self, spine_skeleton skeleton) {
	Slot *_self = (Slot *) self;
	return (spine_slot_pose) &_self->constrain(*((Skeleton *) skeleton));
}

void spine_slot_unconstrained(spine_slot self) {
	Slot *_self = (Slot *) self;
	_self->unconstrained();
}
