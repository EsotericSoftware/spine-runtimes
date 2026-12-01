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

#include <spine/RangeConstraintData.h>

#include <spine/RangeConstraint.h>
#include <spine/TransformConstraintData.h>

using namespace spine;

FromProperty &spine::RangeProperty_from(RangeProperty property) {
	static FromRotate rotate;
	static FromX x;
	static FromY y;
	static FromScaleX scaleX;
	static FromScaleY scaleY;
	static FromShearY shearY;
	static FromDistance distance;
	static FromDirection direction;
	switch (property) {
		case RangeProperty_X:
			return x;
		case RangeProperty_Y:
			return y;
		case RangeProperty_ScaleX:
			return scaleX;
		case RangeProperty_ScaleY:
			return scaleY;
		case RangeProperty_ShearY:
			return shearY;
		case RangeProperty_Distance:
			return distance;
		case RangeProperty_Direction:
			return direction;
		default:
			return rotate;
	}
}

ToProperty &spine::RangeProperty_to(RangeProperty property) {
	static ToRotate rotate;
	static ToX x;
	static ToY y;
	static ToScaleX scaleX;
	static ToScaleY scaleY;
	static ToShearY shearY;
	static ToDistance distance;
	static ToDirection direction;
	switch (property) {
		case RangeProperty_X:
			return x;
		case RangeProperty_Y:
			return y;
		case RangeProperty_ScaleX:
			return scaleX;
		case RangeProperty_ScaleY:
			return scaleY;
		case RangeProperty_ShearY:
			return shearY;
		case RangeProperty_Distance:
			return distance;
		case RangeProperty_Direction:
			return direction;
		default:
			return rotate;
	}
}

bool spine::RangeProperty_wrap(RangeProperty property, bool local) {
	switch (property) {
		case RangeProperty_Rotate:
			return !local;
		case RangeProperty_Direction:
			return true;
		default:
			return false;
	}
}

RTTI_IMPL(RangeConstraintData, ConstraintData)

RangeConstraintData::RangeConstraintData(const String &name)
	: ConstraintDataGeneric<RangeConstraint, RangeConstraintPose>(name), _relative(NULL), _local(false) {
}

RangeConstraintData::~RangeConstraintData() {
}

Constraint &RangeConstraintData::create(Skeleton &skeleton) {
	return *(new (__FILE__, __LINE__) RangeConstraint(*this, skeleton));
}

Array<BoneData *> &RangeConstraintData::getBones() {
	return _bones;
}

BoneData *RangeConstraintData::getRelative() {
	return _relative;
}

void RangeConstraintData::setRelative(BoneData *relative) {
	_relative = relative;
}

bool RangeConstraintData::getLocal() {
	return _local;
}

void RangeConstraintData::setLocal(bool local) {
	_local = local;
}

Array<RangeProperty> &RangeConstraintData::getProperties() {
	return _properties;
}
