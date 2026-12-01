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

#include <spine/Slider.h>

#include <spine/Animation.h>
#include <spine/Bone.h>
#include <spine/BoneData.h>
#include <spine/BonePose.h>
#include <spine/MathUtil.h>
#include <spine/Skeleton.h>
#include <spine/SliderData.h>
#include <spine/SliderPose.h>
#include <spine/Slot.h>
#include <spine/SlotData.h>
#include <spine/TransformConstraintData.h>
#include <spine/VertexSource.h>

using namespace spine;

RTTI_IMPL(Slider, Constraint)

float Slider::_offsets[6];

Slider::Slider(SliderData &data, Skeleton &skeleton) : SliderBase(data), _bone(NULL), _relative(NULL), _slot(NULL) {
	if (data._bone != NULL) _bone = skeleton.getBones()[data._bone->getIndex()];
	if (data._vertexSource != NULL) _slot = skeleton.getSlots()[data._vertexSource->getSlot().getIndex()];
	if (data._relative != NULL) _relative = skeleton.getBones()[data._relative->getIndex()];
	for (int i = 0; i < 6; i++) _vertexWorld[i] = 0;
}

Slider &Slider::copy(Skeleton &skeleton) {
	Slider *copy = new (__FILE__, __LINE__) Slider(_data, skeleton);
	copy->_pose.set(_pose);
	return *copy;
}

void Slider::apply(Skeleton &skeleton, Physics physics) {
	SP_UNUSED(physics);
	SliderPose *p = _appliedPose;
	if (p->_mix == 0) return;

	Animation *animation = _data._animation;
	// The slot is only used with a vertex source: the reference runtime throws when applying a slot without one.
	Slot *slot = _data._vertexSource != NULL ? _slot : NULL;
	if (_bone != NULL || slot != NULL) {
		Bone *relativeBone = _relative;
		if (relativeBone != NULL && !relativeBone->isActive()) return;
		BonePose *source, *origin;
		if (slot != NULL) {
			if (!slot->getBone().isActive()) return;
			source = &_vertexPose;
			if (!_data._vertexSource->worldTransform(skeleton, *slot, *source, _vertexWorld)) return;
			origin = &slot->getBone().getAppliedPose();
			if (_data._local && relativeBone == NULL) relativeBone = &slot->getBone();// Vertices have no local transform.
		} else {
			if (!_bone->isActive()) return;
			source = &_bone->getAppliedPose();
			origin = _bone->getParent() != NULL ? &_bone->getParent()->getAppliedPose() : NULL;
		}
		if (relativeBone != NULL) {
			if (slot == NULL) source->validateWorldTransform(skeleton);
			BonePose &relative = relativeBone->getAppliedPose();
			relative.validateWorldTransform(skeleton);
			TransformConstraintData::relative(skeleton, *source, relative, _data._local, 0, 0, _relativePose);
			source = &_relativePose;
		} else if (slot == NULL) {
			if (_data._local)
				source->validateLocalTransform(skeleton);
			else
				source->validateWorldTransform(skeleton);
		}
		p = &constrain(skeleton);
		FromProperty *property = _data._property;
		bool local = _data._local && relativeBone == NULL;
		float value = property->value(skeleton, *source, local, relativeBone != NULL, origin, _offsets) - property->_offset;
		if (property->wrap(local) && _data._scale != 0)
			value = TransformConstraintData::wrap(value, (_data._max - _data._offset) / _data._scale * 0.5f);
		p->_time = _data._offset + value * _data._scale;
		if (_data._loop && animation->getDuration() != 0)
			p->_time = animation->getDuration() + MathUtil::fmod(p->_time, animation->getDuration());
		else {
			if (!_data._loop && _data._softness > 0)
				p->_time = MathUtil::softClamp(p->_time, _data._offset, _data._max,
											   MathUtil::abs(_data._max - _data._offset) * _data._softness * 0.5f);
			p->_time = MathUtil::max(0.0f, p->_time);
		}
	}

	animation->apply(skeleton, p->_time, p->_time, _data._loop, NULL, p->_mix, MixFrom_Current, _data._additive, false, true);
}

bool Slider::isSourceActive() {
	return true;
}

Bone *Slider::getBone() {
	return _bone;
}

void Slider::setBone(Bone *bone) {
	_bone = bone;
}

Slot *Slider::getSlot() {
	return _slot;
}

void Slider::setSlot(Slot *slot) {
	_slot = slot;
}

Bone *Slider::getRelative() {
	return _relative;
}

void Slider::setRelative(Bone *relative) {
	_relative = relative;
}
