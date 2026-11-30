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

#include "bone_data.h"
#include <spine/spine.h>

using namespace spine;

spine_bone_data spine_bone_data_create(int index, const char *name, /*@null*/ spine_bone_data parent) {
	return (spine_bone_data) new (__FILE__, __LINE__) BoneData(index, String(name), (BoneData *) parent);
}

void spine_bone_data_dispose(spine_bone_data self) {
	delete (BoneData *) self;
}

int spine_bone_data_get_index(spine_bone_data self) {
	BoneData *_self = (BoneData *) self;
	return _self->getIndex();
}

/*@null*/ spine_bone_data spine_bone_data_get_parent(spine_bone_data self) {
	BoneData *_self = (BoneData *) self;
	return (spine_bone_data) _self->getParent();
}

float spine_bone_data_get_length(spine_bone_data self) {
	BoneData *_self = (BoneData *) self;
	return _self->getLength();
}

void spine_bone_data_set_length(spine_bone_data self, float inValue) {
	BoneData *_self = (BoneData *) self;
	_self->setLength(inValue);
}

spine_color spine_bone_data_get_color(spine_bone_data self) {
	BoneData *_self = (BoneData *) self;
	return (spine_color) &_self->getColor();
}

const char *spine_bone_data_get_icon(spine_bone_data self) {
	BoneData *_self = (BoneData *) self;
	return _self->getIcon().buffer();
}

void spine_bone_data_set_icon(spine_bone_data self, const char *icon) {
	BoneData *_self = (BoneData *) self;
	_self->setIcon(String(icon));
}

float spine_bone_data_get_icon_size(spine_bone_data self) {
	BoneData *_self = (BoneData *) self;
	return _self->getIconSize();
}

void spine_bone_data_set_icon_size(spine_bone_data self, float iconSize) {
	BoneData *_self = (BoneData *) self;
	_self->setIconSize(iconSize);
}

float spine_bone_data_get_icon_rotation(spine_bone_data self) {
	BoneData *_self = (BoneData *) self;
	return _self->getIconRotation();
}

void spine_bone_data_set_icon_rotation(spine_bone_data self, float iconRotation) {
	BoneData *_self = (BoneData *) self;
	_self->setIconRotation(iconRotation);
}

bool spine_bone_data_get_visible(spine_bone_data self) {
	BoneData *_self = (BoneData *) self;
	return _self->getVisible();
}

void spine_bone_data_set_visible(spine_bone_data self, bool inValue) {
	BoneData *_self = (BoneData *) self;
	_self->setVisible(inValue);
}

spine_bone_pose spine_bone_data_get_setup_pose(spine_bone_data self) {
	BoneData *_self = (BoneData *) self;
	return (spine_bone_pose) &_self->getSetupPose();
}

const char *spine_bone_data_get_name(spine_bone_data self) {
	BoneData *_self = (BoneData *) self;
	return _self->getName().buffer();
}

bool spine_bone_data_get_skin_required(spine_bone_data self) {
	BoneData *_self = (BoneData *) self;
	return _self->getSkinRequired();
}

void spine_bone_data_set_skin_required(spine_bone_data self, bool skinRequired) {
	BoneData *_self = (BoneData *) self;
	_self->setSkinRequired(skinRequired);
}
