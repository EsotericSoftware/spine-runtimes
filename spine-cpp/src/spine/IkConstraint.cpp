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

#include <spine/IkConstraint.h>

#include <spine/Bone.h>
#include <spine/BonePose.h>
#include <spine/ConstraintData.h>
#include <spine/IkConstraintData.h>
#include <spine/Skeleton.h>

#include <spine/BoneData.h>

using namespace spine;

RTTI_IMPL(IkConstraint, Constraint)

IkConstraint::IkConstraint(IkConstraintData &data, Skeleton &skeleton) : IkConstraintBase(data), _target(skeleton._bones[data._target->getIndex()]) {
	_bones.ensureCapacity(data._bones.size());
	for (size_t i = 0; i < data._bones.size(); i++) _bones.add(skeleton._bones[data._bones[i]->getIndex()]);
}

IkConstraint &IkConstraint::copy(Skeleton &skeleton) {
	IkConstraint *copy = new (__FILE__, __LINE__) IkConstraint(_data, skeleton);
	copy->_pose.set(_pose);
	return *copy;
}

void IkConstraint::apply(Skeleton &skeleton, Physics physics) {
	SP_UNUSED(physics);
	IkConstraintPose &p = *_appliedPose;
	if (p._mix == 0) return;
	BonePose &target = _target->getAppliedPose();
	switch (_bones.size()) {
		case 1: {
			target.validateWorldTransform(skeleton);
			apply1(skeleton, *_bones[0], target._worldX, target._worldY, p._compress, p._stretch, _data._scaleYMode, p._mix);
			break;
		}
		case 2: {
			if (_bones[0]->getAppliedPose().getInherit() != Inherit_Normal || _bones[1]->getAppliedPose().getInherit() != Inherit_Normal) return;
			target.validateWorldTransform(skeleton);
			apply2(skeleton, *_bones[0], *_bones[1], target._worldX, target._worldY, p._bendDirection, p._stretch, _data._scaleYMode, p._softness,
				   p._mix);
			break;
		}
	}
}

Array<Bone *> &IkConstraint::getBones() {
	return _bones;
}

Bone &IkConstraint::getTarget() {
	return *_target;
}

void IkConstraint::setTarget(Bone &target) {
	_target = &target;
}

bool IkConstraint::isSourceActive() {
	return _target->isActive();
}

void IkConstraint::apply1(Skeleton &skeleton, Bone &bone, float targetX, float targetY, bool compress, bool stretch, ScaleYMode scaleYMode,
						  float mix) {
	BonePose &pose = bone.constrain(skeleton), &p = bone.getParent()->getAppliedPose();
	Inherit inherit = pose._inherit;
	if (inherit == Inherit_OnlyTranslation || ((compress || stretch) && (inherit == Inherit_NoScale || inherit == Inherit_NoScaleOrReflection)))
		pose.validateWorldTransform(skeleton);
	else
		p.validateWorldTransform(skeleton);
	pose.modifyLocal(skeleton);
	float pa = p._a, pb = p._b, pc = p._c, pd = p._d;
	float rotation = pose._rotation, scaleX = pose._scaleX;
	float rotationIK = -pose._shearX - rotation, tx, ty;
	switch (pose._inherit) {
		case Inherit_OnlyTranslation:
			tx = (targetX - pose._worldX) * MathUtil::sign(skeleton.getScaleX());
			ty = (targetY - pose._worldY) * MathUtil::sign(skeleton.getScaleY());
			break;
		case Inherit_NoRotationOrReflection: {
			float s = MathUtil::abs(pa * pd - pb * pc) / MathUtil::max(MathUtil::Epsilon, pa * pa + pc * pc);
			float sa = pa / skeleton.getScaleX();
			float sc = pc / skeleton.getScaleY();
			pb = -sc * s * skeleton.getScaleX();
			pd = sa * s * skeleton.getScaleY();
			rotationIK += MathUtil::atan2Deg(sc, sa);
		}
		// Fall through.
		default: {
			float x = targetX - p._worldX, y = targetY - p._worldY;
			float d = pa * pd - pb * pc;
			if (MathUtil::abs(d) <= MathUtil::Epsilon) {
				tx = 0;
				ty = 0;
			} else {
				tx = (x * pd - y * pb) / d - pose._x;
				ty = (y * pa - x * pc) / d - pose._y;
			}
		}
	}
	rotationIK += MathUtil::atan2Deg(ty, tx);
	if (scaleX < 0) rotationIK += 180;
	if (rotationIK > 180)
		rotationIK -= 360;
	else if (rotationIK <= -180)
		rotationIK += 360;
	pose._rotation = rotation + rotationIK * mix;
	if (compress || stretch) {
		switch (pose._inherit) {
			case Inherit_NoScale:
			case Inherit_NoScaleOrReflection:
				tx = targetX - pose._worldX;
				ty = targetY - pose._worldY;
				break;
			default:
				break;
		}
		float l = bone.getData().getLength() * scaleX;
		if (l > MathUtil::Epsilon) {
			float dd = tx * tx + ty * ty;
			if ((compress && dd < l * l) || (stretch && dd > l * l)) {
				float s = (MathUtil::sqrt(dd) / l - 1) * mix + 1;
				pose._scaleX = scaleX * s;
				switch (scaleYMode) {
					case ScaleYMode_Uniform:
						pose._scaleY *= s;
						break;
					case ScaleYMode_Volume:
						pose._scaleY /= s < 0.7f ? 0.25f + 0.642857f * s : s;
						break;
					default:
						break;
				}
			}
		}
	}
}

void IkConstraint::apply2(Skeleton &skeleton, Bone &parentBone, Bone &childBone, float targetX, float targetY, int bendDir, bool stretch,
						  ScaleYMode scaleYMode, float softness, float mix) {
	BonePose &parent = parentBone.constrain(skeleton), &child = childBone.constrain(skeleton);
	parent.validateWorldTransform(skeleton);
	parent.modifyLocal(skeleton);
	child.modifyLocal(skeleton);
	float px = parent._x, py = parent._y, psx = parent._scaleX, psy = parent._scaleY, csx = child._scaleX;
	float cx = child._x, cy = child._y;
	int os1, os2, s2;
	if (psx < 0) {
		psx = -psx;
		os1 = 180;
		s2 = -1;
	} else {
		os1 = 0;
		s2 = 1;
	}
	if (psy < 0) {
		psy = -psy;
		s2 = -s2;
	}
	if (csx < 0) {
		csx = -csx;
		os2 = 180;
	} else
		os2 = 0;
	float cwx, cwy, a = parent._a, b = parent._b, c = parent._c, d = parent._d;
	bool u = MathUtil::abs(psx - psy) <= MathUtil::Epsilon;
	if (!u || stretch) {
		child._y = 0;
		cy = 0;
		cwx = a * cx + parent._worldX;
		cwy = c * cx + parent._worldY;
	} else {
		cwx = a * cx + b * cy + parent._worldX;
		cwy = c * cx + d * cy + parent._worldY;
	}
	BonePose &p = parentBone.getParent()->getAppliedPose();
	a = p._a;
	b = p._b;
	c = p._c;
	d = p._d;
	float id = a * d - b * c, x = cwx - p._worldX, y = cwy - p._worldY;
	id = MathUtil::abs(id) <= MathUtil::Epsilon ? 0 : 1 / id;
	float dx = (x * d - y * b) * id - px, dy = (y * a - x * c) * id - py;
	float l1 = MathUtil::sqrt(dx * dx + dy * dy), l2 = childBone.getData().getLength() * csx, a1, a2;
	if (l1 < MathUtil::Epsilon) {
		apply1(skeleton, parentBone, targetX, targetY, false, stretch, ScaleYMode_None, mix);
		child._rotation = 0;
		return;
	}
	x = targetX - p._worldX;
	y = targetY - p._worldY;
	float tx = (x * d - y * b) * id - px, ty = (y * a - x * c) * id - py;
	float dd = tx * tx + ty * ty;
	if (softness != 0) {
		softness *= psx * (csx + 1) * 0.5f;
		float td = MathUtil::sqrt(dd), sd = td - l1 - l2 * psx + softness;
		if (sd > 0) {
			if (stretch && u) sd = MathUtil::min(sd, softness * 2);
			float f = MathUtil::min(1.0f, sd / (softness * 2)) - 1;
			f = (sd - softness * (1 - f * f)) / td;
			tx -= f * tx;
			ty -= f * ty;
			dd = tx * tx + ty * ty;
		}
	}
	if (u) {
		l2 *= psx;
		float cosine = (dd - l1 * l1 - l2 * l2) / (2 * l1 * l2);
		if (cosine < -1) {
			cosine = -1;
			a2 = MathUtil::Pi * bendDir;
		} else if (cosine > 1) {
			cosine = 1;
			a2 = 0;
			if (stretch) {
				a = (MathUtil::sqrt(dd) / (l1 + l2) - 1) * mix + 1;
				parent._scaleX *= a;
				switch (scaleYMode) {
					case ScaleYMode_Uniform:
						parent._scaleY *= a;
						break;
					case ScaleYMode_Volume:
						parent._scaleY /= a < 0.7f ? 0.25f + 0.642857f * a : a;
						break;
					default:
						break;
				}
			}
		} else
			a2 = MathUtil::acos(cosine) * bendDir;
		a = l1 + l2 * cosine;
		b = l2 * MathUtil::sin(a2);
		a1 = MathUtil::atan2(ty * a - tx * b, tx * a + ty * b);
	} else {
		a = psx * l2;
		b = psy * l2;
		float aa = a * a, bb = b * b, ta = MathUtil::atan2(ty, tx);
		c = bb * l1 * l1 + aa * dd - aa * bb;
		float c1 = -2 * bb * l1, c2 = bb - aa;
		d = c1 * c1 - 4 * c2 * c;
		if (d >= 0) {
			float q = MathUtil::sqrt(d);
			if (c1 < 0) q = -q;
			q = -(c1 + q) * 0.5f;
			float r0 = q / c2, r1 = c / q;
			float r = MathUtil::abs(r0) < MathUtil::abs(r1) ? r0 : r1;
			r0 = dd - r * r;
			if (r0 >= 0) {
				y = MathUtil::sqrt(r0) * bendDir;
				a1 = ta - MathUtil::atan2(y, r);
				a2 = MathUtil::atan2(y / psy, (r - l1) / psx);
				goto break_outer;
			}
		}
		{
			float minAngle = MathUtil::Pi, minX = l1 - a, minDist = minX * minX, minY = 0;
			float maxAngle = 0, maxX = l1 + a, maxDist = maxX * maxX, maxY = 0;
			c = -a * l1 / (aa - bb);
			if (c >= -1 && c <= 1) {
				c = MathUtil::acos(c);
				x = a * MathUtil::cos(c) + l1;
				y = b * MathUtil::sin(c);
				d = x * x + y * y;
				if (d < minDist) {
					minAngle = c;
					minDist = d;
					minX = x;
					minY = y;
				}
				if (d > maxDist) {
					maxAngle = c;
					maxDist = d;
					maxX = x;
					maxY = y;
				}
			}
			if (dd <= (minDist + maxDist) * 0.5f) {
				a1 = ta - MathUtil::atan2(minY * bendDir, minX);
				a2 = minAngle * bendDir;
			} else {
				a1 = ta - MathUtil::atan2(maxY * bendDir, maxX);
				a2 = maxAngle * bendDir;
			}
		}
	}
break_outer:
	float os = MathUtil::atan2(cy, cx) * s2, rotation = parent._rotation;
	a1 = (a1 - os) * MathUtil::Rad_Deg + os1 - rotation;
	if (a1 > 180)
		a1 -= 360;
	else if (a1 <= -180)
		a1 += 360;
	parent._rotation = rotation + a1 * mix;
	rotation = child._rotation;
	a2 = ((a2 + os) * MathUtil::Rad_Deg - child._shearX) * s2 + os2 - rotation;
	if (a2 > 180)
		a2 -= 360;
	else if (a2 <= -180)
		a2 += 360;
	child._rotation = rotation + a2 * mix;
}
