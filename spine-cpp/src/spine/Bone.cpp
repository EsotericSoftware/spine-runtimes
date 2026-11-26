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

#include <spine/Bone.h>
#include <spine/BoneData.h>
#include <spine/BonePose.h>
#include <spine/Skeleton.h>

using namespace spine;

RTTI_IMPL_NOPARENT(Bone)

bool Bone::yDown = true;

Bone::Bone(BoneData &data, Bone *parent) : PosedGeneric<BoneData, BonePose, BonePose>(data), PosedActive(), _parent(parent), _children() {
	_constrainedPose._bone = this;
	_appliedPose->_bone = this;
}

Bone::Bone(Bone &bone, Bone *parent) : PosedGeneric<BoneData, BonePose, BonePose>(bone._data), PosedActive(), _parent(parent), _children() {
	_constrainedPose._bone = this;
	_appliedPose->_bone = this;
	_pose.set(bone._pose);
}

void Bone::resetConstrained(Skeleton &skeleton) {
	_constrainedPose.set(_pose);
	if (_pose._world == skeleton._update) {
		_constrainedPose._a = _pose._a;
		_constrainedPose._b = _pose._b;
		_constrainedPose._c = _pose._c;
		_constrainedPose._d = _pose._d;
		_constrainedPose._worldX = _pose._worldX;
		_constrainedPose._worldY = _pose._worldY;
		_constrainedPose._world = _pose._world;
	}
}

BonePose &Bone::modifyLocal(Skeleton &skeleton) {
	BonePose &pose = constrain(skeleton);
	pose.modifyLocal(skeleton);
	return pose;
}

Bone *Bone::getParent() {
	return _parent;
}

Array<Bone *> &Bone::getChildren() {
	return _children;
}