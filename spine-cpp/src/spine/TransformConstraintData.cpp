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

#include <spine/TransformConstraintData.h>
#include <spine/TransformConstraint.h>
#include <spine/Bone.h>
#include <spine/BoneData.h>
#include <spine/BonePose.h>
#include <spine/TransformConstraintPose.h>
#include <spine/MathUtil.h>
#include <spine/ArrayUtils.h>
#include <spine/Skeleton.h>
#include <spine/VertexSource.h>

#include <math.h>

using namespace spine;

RTTI_IMPL(TransformConstraintData, ConstraintData)

const int TransformConstraintData::ROTATION = 0;
const int TransformConstraintData::X = 1;
const int TransformConstraintData::Y = 2;
const int TransformConstraintData::SCALEX = 3;
const int TransformConstraintData::SCALEY = 4;
const int TransformConstraintData::SHEARY = 5;

TransformConstraintData::TransformConstraintData(const String &name)
	: ConstraintDataGeneric<TransformConstraint, TransformConstraintPose>(name), _source(NULL), _vertexSource(NULL), _relativeSource(NULL),
	  _relativeTarget(NULL), _localSource(false), _localTarget(false), _additive(false), _clamp(false), _softness(0) {
	for (int i = 0; i < 6; i++) _offsets[i] = 0;
}

TransformConstraintData::~TransformConstraintData() {
	for (size_t i = 0; i < _properties.size(); i++) {
		FromProperty *fromProp = _properties[i];
		if (fromProp) {
			ArrayUtils::deleteElements(fromProp->_to);
			delete fromProp;
		}
	}
	_properties.clear();
	delete _vertexSource;
}

Constraint &TransformConstraintData::create(Skeleton &skeleton) {
	return *(new (__FILE__, __LINE__) TransformConstraint(*this, skeleton));
}

Array<BoneData *> &TransformConstraintData::getBones() {
	return _bones;
}

BoneData *TransformConstraintData::getSource() {
	return _source;
}

void TransformConstraintData::setSource(BoneData *source) {
	_source = source;
}

VertexSource *TransformConstraintData::getVertexSource() {
	return _vertexSource;
}

void TransformConstraintData::setVertexSource(VertexSource *vertexSource) {
	if (_vertexSource != vertexSource) delete _vertexSource;
	_vertexSource = vertexSource;
}

BoneData *TransformConstraintData::getRelativeSource() {
	return _relativeSource;
}

void TransformConstraintData::setRelativeSource(BoneData *relativeSource) {
	_relativeSource = relativeSource;
}

BoneData *TransformConstraintData::getRelativeTarget() {
	return _relativeTarget;
}

void TransformConstraintData::setRelativeTarget(BoneData *relativeTarget) {
	_relativeTarget = relativeTarget;
}

float TransformConstraintData::getOffsetRotation() {
	return _offsets[ROTATION];
}

void TransformConstraintData::setOffsetRotation(float offsetRotation) {
	_offsets[ROTATION] = offsetRotation;
}

float TransformConstraintData::getOffsetX() {
	return _offsets[X];
}

void TransformConstraintData::setOffsetX(float offsetX) {
	_offsets[X] = offsetX;
}

float TransformConstraintData::getOffsetY() {
	return _offsets[Y];
}

void TransformConstraintData::setOffsetY(float offsetY) {
	_offsets[Y] = offsetY;
}

float TransformConstraintData::getOffsetScaleX() {
	return _offsets[SCALEX];
}

void TransformConstraintData::setOffsetScaleX(float offsetScaleX) {
	_offsets[SCALEX] = offsetScaleX;
}

float TransformConstraintData::getOffsetScaleY() {
	return _offsets[SCALEY];
}

void TransformConstraintData::setOffsetScaleY(float offsetScaleY) {
	_offsets[SCALEY] = offsetScaleY;
}

float TransformConstraintData::getOffsetShearY() {
	return _offsets[SHEARY];
}

void TransformConstraintData::setOffsetShearY(float offsetShearY) {
	_offsets[SHEARY] = offsetShearY;
}

bool TransformConstraintData::getLocalSource() {
	return _localSource;
}

void TransformConstraintData::setLocalSource(bool localSource) {
	_localSource = localSource;
}

bool TransformConstraintData::getLocalTarget() {
	return _localTarget;
}

void TransformConstraintData::setLocalTarget(bool localTarget) {
	_localTarget = localTarget;
}

bool TransformConstraintData::getAdditive() {
	return _additive;
}

void TransformConstraintData::setAdditive(bool additive) {
	_additive = additive;
}

bool TransformConstraintData::getClamp() {
	return _clamp;
}

void TransformConstraintData::setClamp(bool clamp) {
	_clamp = clamp;
}

float TransformConstraintData::getSoftness() {
	return _softness;
}

void TransformConstraintData::setSoftness(float softness) {
	_softness = softness;
}

Array<FromProperty *> &TransformConstraintData::getProperties() {
	return _properties;
}

int TransformConstraintData::mapped() {
	int value = 0;
	for (size_t i = 0, n = _properties.size(); i < n; i++) {
		Array<ToProperty *> &to = _properties[i]->_to;
		for (size_t ii = 0, nn = to.size(); ii < nn; ii++) {
			const RTTI &rtti = to[ii]->getRTTI();
			if (rtti.instanceOf(ToRotate::rtti))
				value |= 1;
			else if (rtti.instanceOf(ToX::rtti))
				value |= 2;
			else if (rtti.instanceOf(ToY::rtti))
				value |= 4;
			else if (rtti.instanceOf(ToScaleX::rtti))
				value |= 8;
			else if (rtti.instanceOf(ToScaleY::rtti))
				value |= 16;
			else if (rtti.instanceOf(ToShearY::rtti))
				value |= 32;
			else if (rtti.instanceOf(ToDistance::rtti))
				value |= 64;
			else
				value |= 128;
		}
	}
	return value;
}

float TransformConstraintData::wrap(float degrees, float center) {
	return degrees - (float) floor((degrees - center) / 360 + 0.5f) * 360;
}

void TransformConstraintData::relative(Skeleton &skeleton, BonePose &bone, BonePose &relative, bool local, float offsetX, float offsetY,
									   BonePose &out) {
	float sx = skeleton.getScaleX(), sy = skeleton.getScaleY();
	float ra = relative._a, rb = relative._b, rc = relative._c, rd = relative._d, ri = 1 / (ra * rd - rb * rc);
	float a = bone._a, b = bone._b, c = bone._c, d = bone._d;
	out._a = (rd * a - rb * c) * ri * sx;
	out._b = (rd * b - rb * d) * ri * sx;
	out._c = (ra * c - rc * a) * ri * sy;
	out._d = (ra * d - rc * b) * ri * sy;
	float x = offsetX * a + offsetY * b + bone._worldX - relative._worldX;
	float y = offsetX * c + offsetY * d + bone._worldY - relative._worldY;
	if (local) {
		out._worldX = (rd * x - rb * y) * ri * sx;
		out._worldY = (ra * y - rc * x) * ri * sy;
	} else {
		out._worldX = x;
		out._worldY = y;
	}
}

void TransformConstraintData::world(Skeleton &skeleton, BonePose &pose, BonePose &relative, bool local, BonePose &bone) {
	float isx = 1 / skeleton.getScaleX(), isy = 1 / skeleton.getScaleY();
	float ra = relative._a, rb = relative._b, rc = relative._c, rd = relative._d;
	float a = pose._a * isx, b = pose._b * isx, c = pose._c * isy, d = pose._d * isy;
	bone._a = ra * a + rb * c;
	bone._b = ra * b + rb * d;
	bone._c = rc * a + rd * c;
	bone._d = rc * b + rd * d;
	if (local) {
		float x = pose._worldX * isx, y = pose._worldY * isy;
		bone._worldX = ra * x + rb * y + relative._worldX;
		bone._worldY = rc * x + rd * y + relative._worldY;
	} else {
		bone._worldX = pose._worldX + relative._worldX;
		bone._worldY = pose._worldY + relative._worldY;
	}
}

float TransformConstraintData::polar(Skeleton &skeleton, BonePose &source, bool local, bool relative, BonePose *origin, float *offsets,
									 bool distance) {
	float x, y;
	if (local) {
		x = source._x + offsets[X];
		y = source._y + offsets[Y];
	} else {
		x = offsets[X] * source._a + offsets[Y] * source._b + source._worldX;
		y = offsets[X] * source._c + offsets[Y] * source._d + source._worldY;
		if (!relative) {
			if (origin != NULL) {
				x -= origin->_worldX;
				y -= origin->_worldY;
			} else {
				x -= skeleton.getX();
				y -= skeleton.getY();
			}
		}
		x /= skeleton.getScaleX();
		y /= skeleton.getScaleY();
	}
	return distance ? MathUtil::sqrt(x * x + y * y) : MathUtil::atan2(y, x) * MathUtil::Rad_Deg;
}

void TransformConstraintData::polar(Skeleton &skeleton, BonePose &bone, float value, bool local, bool relative, bool additive, float mix,
									bool distance) {
	float x, y, cx = 0, cy = 0, sx = 1, sy = 1;
	if (local) {
		x = bone._x;
		y = bone._y;
	} else {
		if (!relative) {
			Bone *parent = bone._bone->getParent();
			if (parent != NULL) {
				cx = parent->getAppliedPose()._worldX;
				cy = parent->getAppliedPose()._worldY;
			} else {
				cx = skeleton.getX();
				cy = skeleton.getY();
			}
		}
		sx = skeleton.getScaleX();
		sy = skeleton.getScaleY();
		x = (bone._worldX - cx) / sx;
		y = (bone._worldY - cy) / sy;
	}
	float length = MathUtil::sqrt(x * x + y * y);
	if (distance) {
		float s = length + (additive ? value : value - length) * mix;
		if (length < MathUtil::Epsilon) {
			x = s;
			y = 0;
		} else {
			s /= length;
			x *= s;
			y *= s;
		}
	} else {
		if (length < MathUtil::Epsilon) return;
		float r = MathUtil::atan2(y, x);
		value *= MathUtil::Deg_Rad;
		if (!additive) {
			value -= r;
			value -= (float) floor(value * MathUtil::InvPi_2 + 0.5f) * MathUtil::Pi_2;
		}
		r += value * mix;
		x = MathUtil::cos(r) * length;
		y = MathUtil::sin(r) * length;
	}
	if (local) {
		bone._x = x;
		bone._y = y;
	} else {
		bone._worldX = cx + x * sx;
		bone._worldY = cy + y * sy;
	}
}

RTTI_IMPL_NOPARENT(FromProperty)

FromProperty::FromProperty() : SpineObject(), _offset(0) {
}

FromProperty::~FromProperty() {
}

RTTI_IMPL_NOPARENT(ToProperty)

ToProperty::ToProperty() : _offset(0), _max(0), _scale(1) {
}

ToProperty::~ToProperty() {
}

RTTI_IMPL(FromRotate, FromProperty)

bool FromRotate::wrap(bool local) {
	return !local;
}

float FromRotate::value(Skeleton &skeleton, BonePose &source, bool local, bool relative, BonePose *origin, float *offsets) {
	SP_UNUSED(relative);
	SP_UNUSED(origin);
	if (local) return source._rotation + offsets[TransformConstraintData::ROTATION];
	float sx = skeleton.getScaleX(), sy = skeleton.getScaleY();
	float value = MathUtil::atan2(source._c / sy, source._a / sx) * MathUtil::Rad_Deg +
		((source._a * source._d - source._b * source._c) * sx * sy > 0 ? offsets[TransformConstraintData::ROTATION]
																	   : -offsets[TransformConstraintData::ROTATION]);
	return value;
}

RTTI_IMPL(ToRotate, ToProperty)

float ToRotate::mix(TransformConstraintPose &pose) {
	return pose._mixRotate;
}

void ToRotate::apply(Skeleton &skeleton, BonePose &bone, float value, float mix, bool local, bool relative, bool additive) {
	SP_UNUSED(relative);
	if (local)
		bone._rotation += (additive ? value : value - bone._rotation) * mix;
	else {
		float sx = skeleton.getScaleX(), sy = skeleton.getScaleY(), ix = 1 / sx, iy = 1 / sy;
		float a = bone._a * ix, b = bone._b * ix, c = bone._c * iy, d = bone._d * iy;
		value *= MathUtil::Deg_Rad;
		if (!additive) value -= MathUtil::atan2(c, a);
		if (value > MathUtil::Pi)
			value -= MathUtil::Pi_2;
		else if (value < -MathUtil::Pi)
			value += MathUtil::Pi_2;
		value *= mix;
		float cosine = MathUtil::cos(value), sine = MathUtil::sin(value);
		bone._a = (cosine * a - sine * c) * sx;
		bone._b = (cosine * b - sine * d) * sx;
		bone._c = (sine * a + cosine * c) * sy;
		bone._d = (sine * b + cosine * d) * sy;
	}
}

RTTI_IMPL(FromX, FromProperty)

float FromX::value(Skeleton &skeleton, BonePose &source, bool local, bool relative, BonePose *origin, float *offsets) {
	SP_UNUSED(relative);
	SP_UNUSED(origin);
	return local
		? source._x + offsets[TransformConstraintData::X]
		: (offsets[TransformConstraintData::X] * source._a + offsets[TransformConstraintData::Y] * source._b + source._worldX) / skeleton.getScaleX();
}

RTTI_IMPL(ToX, ToProperty)

float ToX::mix(TransformConstraintPose &pose) {
	return pose._mixX;
}

void ToX::apply(Skeleton &skeleton, BonePose &bone, float value, float mix, bool local, bool relative, bool additive) {
	SP_UNUSED(relative);
	if (local)
		bone._x += (additive ? value : value - bone._x) * mix;
	else {
		if (!additive) value -= bone._worldX / skeleton.getScaleX();
		bone._worldX += value * mix * skeleton.getScaleX();
	}
}

RTTI_IMPL(FromY, FromProperty)

float FromY::value(Skeleton &skeleton, BonePose &source, bool local, bool relative, BonePose *origin, float *offsets) {
	SP_UNUSED(relative);
	SP_UNUSED(origin);
	return local
		? source._y + offsets[TransformConstraintData::Y]
		: (offsets[TransformConstraintData::X] * source._c + offsets[TransformConstraintData::Y] * source._d + source._worldY) / skeleton.getScaleY();
}

RTTI_IMPL(ToY, ToProperty)

float ToY::mix(TransformConstraintPose &pose) {
	return pose._mixY;
}

void ToY::apply(Skeleton &skeleton, BonePose &bone, float value, float mix, bool local, bool relative, bool additive) {
	SP_UNUSED(relative);
	if (local)
		bone._y += (additive ? value : value - bone._y) * mix;
	else {
		if (!additive) value -= bone._worldY / skeleton.getScaleY();
		bone._worldY += value * mix * skeleton.getScaleY();
	}
}

RTTI_IMPL(FromScaleX, FromProperty)

float FromScaleX::value(Skeleton &skeleton, BonePose &source, bool local, bool relative, BonePose *origin, float *offsets) {
	SP_UNUSED(relative);
	SP_UNUSED(origin);
	if (local) return source._scaleX + offsets[TransformConstraintData::SCALEX];
	float a = source._a / skeleton.getScaleX(), c = source._c / skeleton.getScaleY();
	return MathUtil::sqrt(a * a + c * c) + offsets[TransformConstraintData::SCALEX];
}

RTTI_IMPL(ToScaleX, ToProperty)

float ToScaleX::mix(TransformConstraintPose &pose) {
	return pose._mixScaleX;
}

void ToScaleX::apply(Skeleton &skeleton, BonePose &bone, float value, float mix, bool local, bool relative, bool additive) {
	SP_UNUSED(relative);
	if (local) {
		if (additive)
			bone._scaleX *= 1 + (value - 1) * mix;
		else if (bone._scaleX != 0)
			bone._scaleX += (value - bone._scaleX) * mix;
	} else if (additive) {
		float s = 1 + (value - 1) * mix;
		bone._a *= s;
		bone._c *= s;
	} else {
		float a = bone._a / skeleton.getScaleX(), c = bone._c / skeleton.getScaleY(), s = MathUtil::sqrt(a * a + c * c);
		if (s != 0) {
			s = 1 + (value - s) * mix / s;
			bone._a *= s;
			bone._c *= s;
		}
	}
}

RTTI_IMPL(FromScaleY, FromProperty)

float FromScaleY::value(Skeleton &skeleton, BonePose &source, bool local, bool relative, BonePose *origin, float *offsets) {
	SP_UNUSED(relative);
	SP_UNUSED(origin);
	if (local) return source._scaleY + offsets[TransformConstraintData::SCALEY];
	float b = source._b / skeleton.getScaleX(), d = source._d / skeleton.getScaleY();
	return MathUtil::sqrt(b * b + d * d) + offsets[TransformConstraintData::SCALEY];
}

RTTI_IMPL(ToScaleY, ToProperty)

float ToScaleY::mix(TransformConstraintPose &pose) {
	return pose._mixScaleY;
}

void ToScaleY::apply(Skeleton &skeleton, BonePose &bone, float value, float mix, bool local, bool relative, bool additive) {
	SP_UNUSED(relative);
	if (local) {
		if (additive)
			bone._scaleY *= 1 + (value - 1) * mix;
		else if (bone._scaleY != 0)
			bone._scaleY += (value - bone._scaleY) * mix;
	} else if (additive) {
		float s = 1 + (value - 1) * mix;
		bone._b *= s;
		bone._d *= s;
	} else {
		float b = bone._b / skeleton.getScaleX(), d = bone._d / skeleton.getScaleY(), s = MathUtil::sqrt(b * b + d * d);
		if (s != 0) {
			s = 1 + (value - s) * mix / s;
			bone._b *= s;
			bone._d *= s;
		}
	}
}

RTTI_IMPL(FromShearY, FromProperty)

float FromShearY::value(Skeleton &skeleton, BonePose &source, bool local, bool relative, BonePose *origin, float *offsets) {
	SP_UNUSED(relative);
	SP_UNUSED(origin);
	if (local) return source._shearY + offsets[TransformConstraintData::SHEARY];
	float ix = 1 / skeleton.getScaleX(), iy = 1 / skeleton.getScaleY();
	return (MathUtil::atan2(source._d * iy, source._b * ix) - MathUtil::atan2(source._c * iy, source._a * ix)) * MathUtil::Rad_Deg - 90 +
		offsets[TransformConstraintData::SHEARY];
}

RTTI_IMPL(ToShearY, ToProperty)

float ToShearY::mix(TransformConstraintPose &pose) {
	return pose._mixShearY;
}

void ToShearY::apply(Skeleton &skeleton, BonePose &bone, float value, float mix, bool local, bool relative, bool additive) {
	SP_UNUSED(relative);
	if (local) {
		if (!additive) value -= bone._shearY;
		bone._shearY += value * mix;
	} else {
		float sx = skeleton.getScaleX(), sy = skeleton.getScaleY(), b = bone._b / sx, d = bone._d / sy, by = MathUtil::atan2(d, b);
		value = (value + 90) * MathUtil::Deg_Rad;
		if (additive)
			value -= MathUtil::Pi / 2;
		else {
			value -= by - MathUtil::atan2(bone._c / sy, bone._a / sx);
			if (value > MathUtil::Pi)
				value -= MathUtil::Pi_2;
			else if (value < -MathUtil::Pi)
				value += MathUtil::Pi_2;
		}
		value = by + value * mix;
		float s = MathUtil::sqrt(b * b + d * d);
		bone._b = MathUtil::cos(value) * s * sx;
		bone._d = MathUtil::sin(value) * s * sy;
	}
}

RTTI_IMPL(FromDistance, FromProperty)

float FromDistance::value(Skeleton &skeleton, BonePose &source, bool local, bool relative, BonePose *origin, float *offsets) {
	return TransformConstraintData::polar(skeleton, source, local, relative, origin, offsets, true);
}

RTTI_IMPL(ToDistance, ToProperty)

float ToDistance::mix(TransformConstraintPose &pose) {
	return pose._mixDistance;
}

void ToDistance::apply(Skeleton &skeleton, BonePose &bone, float value, float mix, bool local, bool relative, bool additive) {
	TransformConstraintData::polar(skeleton, bone, value, local, relative, additive, mix, true);
}

RTTI_IMPL(FromDirection, FromProperty)

bool FromDirection::wrap(bool local) {
	SP_UNUSED(local);
	return true;
}

float FromDirection::value(Skeleton &skeleton, BonePose &source, bool local, bool relative, BonePose *origin, float *offsets) {
	return TransformConstraintData::polar(skeleton, source, local, relative, origin, offsets, false);
}

RTTI_IMPL(ToDirection, ToProperty)

float ToDirection::mix(TransformConstraintPose &pose) {
	return pose._mixDirection;
}

void ToDirection::apply(Skeleton &skeleton, BonePose &bone, float value, float mix, bool local, bool relative, bool additive) {
	TransformConstraintData::polar(skeleton, bone, value, local, relative, additive, mix, false);
}
