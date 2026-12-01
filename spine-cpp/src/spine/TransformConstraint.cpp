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

#include <spine/TransformConstraint.h>

#include <spine/Bone.h>
#include <spine/BonePose.h>
#include <spine/Skeleton.h>
#include <spine/Slot.h>
#include <spine/SlotData.h>
#include <spine/TransformConstraintData.h>
#include <spine/MathUtil.h>
#include <spine/VertexSource.h>

#include <spine/BoneData.h>

using namespace spine;

RTTI_IMPL(TransformConstraint, Constraint)

TransformConstraint::TransformConstraint(TransformConstraintData &data, Skeleton &skeleton)
	: TransformConstraintBase(data), _source(NULL), _sourceSlot(NULL), _relativeSource(NULL), _relativeTarget(NULL) {
	_bones.ensureCapacity(data.getBones().size());
	for (size_t i = 0; i < data.getBones().size(); i++) _bones.add(skeleton.getBones()[data.getBones()[i]->getIndex()]);

	if (data._vertexSource != NULL)
		_sourceSlot = skeleton.getSlots()[data._vertexSource->getSlot().getIndex()];
	else
		_source = skeleton.getBones()[data._source->getIndex()];
	if (data._relativeSource != NULL) _relativeSource = skeleton.getBones()[data._relativeSource->getIndex()];
	if (data._relativeTarget != NULL) _relativeTarget = skeleton.getBones()[data._relativeTarget->getIndex()];
	_values.setSize(data._properties.size(), 0);
	for (int i = 0; i < 6; i++) {
		_relativeOffsets[i] = 0;
		_vertexWorld[i] = 0;
	}
}

TransformConstraint &TransformConstraint::copy(Skeleton &skeleton) {
	TransformConstraint *copy = new (__FILE__, __LINE__) TransformConstraint(_data, skeleton);
	copy->_pose.set(_pose);
	return *copy;
}

void TransformConstraint::apply(Skeleton &skeleton, Physics physics) {
	SP_UNUSED(physics);
	TransformConstraintPose &p = *_appliedPose;
	if (p._mixRotate == 0 && p._mixX == 0 && p._mixY == 0 && p._mixScaleX == 0 && p._mixScaleY == 0 && p._mixShearY == 0 && p._mixDistance == 0 &&
		p._mixDirection == 0)
		return;

	TransformConstraintData &data = _data;
	bool localSource = data._localSource, localTarget = data._localTarget, additive = data._additive, clamp = data._clamp;
	float softness = data._softness * 0.5f;
	float *offsets = data._offsets;
	BonePose *source, *origin;
	Bone *relativeBone = _relativeSource;
	// The source slot is only used with a vertex source. Without a source bone or vertex source there is nothing to read: the
	// reference runtime throws for both when applying, this does nothing.
	Slot *sourceSlot = data._vertexSource != NULL ? _sourceSlot : NULL;
	if (sourceSlot == NULL && _source == NULL) return;
	if (sourceSlot != NULL) {
		source = &_vertexPose;
		if (!data._vertexSource->worldTransform(skeleton, *sourceSlot, *source, _vertexWorld)) return;
		origin = &sourceSlot->getBone().getAppliedPose();
		if (localSource && relativeBone == NULL) relativeBone = &sourceSlot->getBone();// Vertices have no local transform.
	} else {
		source = &_source->getAppliedPose();
		Bone *parent = _source->getParent();
		origin = parent != NULL ? &parent->getAppliedPose() : NULL;
	}
	bool relativeSource = relativeBone != NULL;
	if (relativeSource) {
		// Read world values relative to the relative bone, with the offset in the position.
		if (sourceSlot == NULL) source->validateWorldTransform(skeleton);
		BonePose &relative = relativeBone->getAppliedPose();
		relative.validateWorldTransform(skeleton);
		TransformConstraintData::relative(skeleton, *source, relative, localSource, offsets[TransformConstraintData::X],
										  offsets[TransformConstraintData::Y], _relativePose);
		source = &_relativePose;
		for (int i = 0; i < 6; i++) _relativeOffsets[i] = offsets[i];
		_relativeOffsets[TransformConstraintData::X] = 0;
		_relativeOffsets[TransformConstraintData::Y] = 0;
		offsets = _relativeOffsets;
	} else if (sourceSlot == NULL) {
		if (localSource)
			source->validateLocalTransform(skeleton);
		else
			source->validateWorldTransform(skeleton);
	}
	FromProperty **fromItems = data._properties.buffer();
	size_t fn = data._properties.size();
	if (_values.size() < fn) _values.setSize(fn, 0);
	float *values = _values.buffer();
	bool localRead = localSource && !relativeSource;
	for (size_t f = 0; f < fn; f++) {
		FromProperty *from = fromItems[f];
		values[f] = from->value(skeleton, *source, localRead, relativeSource, origin, offsets) - from->_offset;
	}

	Bone **bones = _bones.buffer();
	size_t boneCount = _bones.size();
	bool relativeTarget = _relativeTarget != NULL, world = !localTarget || relativeTarget;
	if (world) {
		for (size_t i = 0; i < boneCount; i++) bones[i]->constrain(skeleton).validateWorldTransform(skeleton);
		BonePose::modifyWorld(skeleton, _bones, boneCount);
	}
	BonePose *relative = NULL;
	if (relativeTarget) {
		relative = &_relativeTarget->getAppliedPose();// After constrain, the relative bone may be constrained.
		relative->validateWorldTransform(skeleton);
	}
	for (size_t i = 0; i < boneCount; i++) {
		BonePose *bone = world ? &bones[i]->getAppliedPose() : &bones[i]->modifyLocal(skeleton), *target = bone;
		if (relativeTarget) {
			// Write world values relative to the relative bone.
			TransformConstraintData::relative(skeleton, *bone, *relative, localTarget, 0, 0, _relativePose);
			target = &_relativePose;
		}
		for (size_t f = 0; f < fn; f++) {
			FromProperty *from = fromItems[f];
			float value = values[f];
			bool wrap = from->wrap(localRead);
			ToProperty **toItems = from->_to.buffer();
			for (size_t t = 0, tn = from->_to.size(); t < tn; t++) {
				ToProperty *to = toItems[t];
				float mix = to->mix(p);
				if (mix != 0) {
					float clamped = to->_offset +
						(wrap ? TransformConstraintData::wrap(value, (to->_max - to->_offset) / to->_scale * 0.5f) : value) * to->_scale;
					if (clamp) clamped = MathUtil::softClamp(clamped, to->_offset, to->_max, MathUtil::abs(to->_max - to->_offset) * softness);
					to->apply(skeleton, *target, clamped, mix, !world, relativeTarget, additive);
				}
			}
		}
		if (relativeTarget) TransformConstraintData::world(skeleton, _relativePose, *relative, localTarget, *bone);
	}
	if (world) BonePose::validateParents(skeleton, _bones, boneCount);
}

bool TransformConstraint::isSourceActive() {
	Slot *sourceSlot = _data._vertexSource != NULL ? _sourceSlot : NULL;
	if (_source == NULL && sourceSlot == NULL) return false;// The reference runtime throws.
	return (_source != NULL ? _source->isActive() : sourceSlot->getBone().isActive()) && (_relativeSource == NULL || _relativeSource->isActive()) &&
		(_relativeTarget == NULL || _relativeTarget->isActive());
}

Array<Bone *> &TransformConstraint::getBones() {
	return _bones;
}

Bone *TransformConstraint::getSource() {
	return _source;
}

void TransformConstraint::setSource(Bone *source) {
	_source = source;
}

Slot *TransformConstraint::getSourceSlot() {
	return _sourceSlot;
}

void TransformConstraint::setSourceSlot(Slot *sourceSlot) {
	_sourceSlot = sourceSlot;
}

Bone *TransformConstraint::getRelativeSource() {
	return _relativeSource;
}

void TransformConstraint::setRelativeSource(Bone *relativeSource) {
	_relativeSource = relativeSource;
}

Bone *TransformConstraint::getRelativeTarget() {
	return _relativeTarget;
}

void TransformConstraint::setRelativeTarget(Bone *relativeTarget) {
	_relativeTarget = relativeTarget;
}
