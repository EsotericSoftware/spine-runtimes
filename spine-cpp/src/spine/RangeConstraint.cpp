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

#include <spine/RangeConstraint.h>

#include <spine/Bone.h>
#include <spine/BoneData.h>
#include <spine/MathUtil.h>
#include <spine/Skeleton.h>
#include <spine/TransformConstraintData.h>

using namespace spine;

RTTI_IMPL(RangeConstraint, Constraint)

float RangeConstraint::_offsets[6];

RangeConstraint::RangeConstraint(RangeConstraintData &data, Skeleton &skeleton) : RangeConstraintBase(data), _relative(NULL) {
	_bones.ensureCapacity(data._bones.size());
	for (size_t i = 0, n = data._bones.size(); i < n; i++) _bones.add(skeleton.getBones()[data._bones[i]->getIndex()]);
	if (data._relative != NULL) _relative = skeleton.getBones()[data._relative->getIndex()];
}

RangeConstraint &RangeConstraint::copy(Skeleton &skeleton) {
	RangeConstraint *copy = new (__FILE__, __LINE__) RangeConstraint(_data, skeleton);
	copy->_pose.set(_pose);
	return *copy;
}

void RangeConstraint::apply(Skeleton &skeleton, Physics physics) {
	SP_UNUSED(physics);
	RangeConstraintPose &p = *_appliedPose;
	float mix = p._mix;
	if (mix == 0) return;

	RangeProperty *properties = _data._properties.buffer();
	size_t propertyCount = _data._properties.size();
	Array<float> &limits = p._limits;
	float softness = p._softness * 0.5f;
	bool relative = _relative != NULL, local = _data._local && !relative, world = !_data._local || relative;
	Bone **bones = _bones.buffer();
	for (size_t i = 0, n = _bones.size(); i < n; i++) {
		Bone *bone = bones[i];
		BonePose *pose = &bone->getAppliedPose(), *target = pose, *relativeBone = NULL;
		BonePose *origin = bone->getParent() != NULL ? &bone->getParent()->getAppliedPose() : NULL;
		if (relative) {
			// Read and write world values relative to the relative bone.
			pose->validateWorldTransform(skeleton);
			relativeBone = &_relative->getAppliedPose();
			relativeBone->validateWorldTransform(skeleton);
			TransformConstraintData::relative(skeleton, *pose, *relativeBone, _data._local, 0, 0, _relativePose);
			target = &_relativePose;
		} else if (local)
			pose->validateLocalTransform(skeleton);
		else
			pose->validateWorldTransform(skeleton);
		bool modified = false;
		for (size_t ii = 0, l = 0; ii < propertyCount; ii++, l += 2) {
			RangeProperty property = properties[ii];
			float value = RangeProperty_from(property).value(skeleton, *target, local, relative, origin, _offsets), min = limits[l],
				  max = limits[l + 1];
			if (RangeProperty_wrap(property, local)) value = TransformConstraintData::wrap(value, (min + max) * 0.5f);
			float limited = MathUtil::softClamp(value, min, max, MathUtil::abs(max - min) * softness);
			if (limited == value) continue;
			if (!modified) {
				modified = true;
				if (world) {
					pose = &bone->constrain(skeleton);
					pose->modifyWorld(skeleton);
				} else
					pose = &bone->modifyLocal(skeleton);
				if (!relative) target = pose;
			}
			RangeProperty_to(property).apply(skeleton, *target, limited, mix, local, relative, false);
		}
		if (modified && relative) TransformConstraintData::world(skeleton, _relativePose, *relativeBone, _data._local, *pose);
	}
}

bool RangeConstraint::isSourceActive() {
	return _relative == NULL || _relative->isActive();
}

Array<Bone *> &RangeConstraint::getBones() {
	return _bones;
}

Bone *RangeConstraint::getRelative() {
	return _relative;
}

void RangeConstraint::setRelative(Bone *relative) {
	_relative = relative;
}
