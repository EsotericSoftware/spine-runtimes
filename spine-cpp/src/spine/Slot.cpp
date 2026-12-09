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

#include <spine/Slot.h>

#include <spine/Bone.h>
#include <spine/Skeleton.h>
#include <spine/SlotData.h>
#include <spine/SlotPose.h>
#include <spine/Color.h>
#include <spine/Attachment.h>
#include <spine/Group.h>
#include <spine/GroupData.h>

using namespace spine;

Slot::Slot(SlotData &data, Skeleton &skeleton)
	: PosedGeneric<SlotData, SlotPose, SlotPose>(data), _skeleton(skeleton), _bone(*skeleton.getBones()[data._boneData._index]),
	  _attachmentVersion(0) {

	if (data.getSetupPose().hasDarkColor()) {
		_pose._hasDarkColor = true;
		_constrainedPose._hasDarkColor = true;
	}
	setupPose();
}

Slot::Slot(Slot &slot, Bone &bone, Skeleton &skeleton)
	: PosedGeneric<SlotData, SlotPose, SlotPose>(slot._data), _skeleton(skeleton), _bone(bone), _attachmentVersion(0) {
	if (_data.getSetupPose().hasDarkColor()) {
		_pose._hasDarkColor = true;
		_constrainedPose._hasDarkColor = true;
	}
	_pose.set(slot._pose);
}

void Slot::resetConstrained(Skeleton &skeleton) {
	SP_UNUSED(skeleton);
	_constrainedPose.set(_pose, false);
}

Bone &Slot::getBone() {
	return _bone;
}

bool Slot::isHidden() {
	SlotPose &pose = *_appliedPose;
	if (pose._blendMode == BlendMode_Hidden) return true;
	Array<GroupData *> &groups = pose._attachment != NULL && pose._attachment->hasGroups() ? pose._attachment->getGroups() : _data._groups;
	Array<Group *> &skeletonGroups = _skeleton.getGroups();
	for (size_t i = 0, n = groups.size(); i < n; i++)
		if (skeletonGroups[groups[i]->getIndex()]->getAppliedPose().getBlendMode() == BlendMode_Hidden) return true;
	return false;
}

void Slot::setupPose() {
	_pose._color.set(_data._setupPose._color);
	if (_pose._hasDarkColor) _pose._darkColor.set(_data._setupPose._darkColor);
	_pose._sequenceIndex = _data._setupPose._sequenceIndex;
	_pose.setBlend(_data._setupPose);
	if (_data._attachmentName.isEmpty())
		_pose.setAttachment(NULL);
	else {
		_pose._attachment = NULL;
		_pose.setAttachment(_skeleton.getAttachment(_data._index, _data._attachmentName));
	}
}
