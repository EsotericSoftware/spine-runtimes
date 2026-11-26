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

#include <spine/PhysicsConstraint.h>
#include <spine/PhysicsConstraintData.h>
#include <spine/PhysicsConstraintPose.h>
#include <spine/BonePose.h>
#include <spine/Skeleton.h>
#include <spine/SkeletonData.h>
#include <spine/BoneData.h>
#include <spine/Bone.h>
#include <spine/MathUtil.h>

using namespace spine;

RTTI_IMPL(PhysicsConstraint, Constraint)

PhysicsConstraint::PhysicsConstraint(PhysicsConstraintData &data, Skeleton &skeleton)
	: PhysicsConstraintBase(data), _reset(true), _ux(0), _uy(0), _cx(0), _cy(0), _tx(0), _ty(0), _xOffset(0), _xLag(0), _xVelocity(0), _yOffset(0),
	  _yLag(0), _yVelocity(0), _rotateOffset(0), _rotateLag(0), _rotateVelocity(0), _scaleOffset(0), _scaleLag(0), _scaleVelocity(0), _remaining(0),
	  _lastTime(0) {

	_bone = skeleton._bones[(size_t) data._bone->getIndex()];
}

PhysicsConstraint &PhysicsConstraint::copy(Skeleton &skeleton) {
	PhysicsConstraint *copy = new (__FILE__, __LINE__) PhysicsConstraint(_data, skeleton);
	copy->_pose.set(_pose);
	return *copy;
}

void PhysicsConstraint::reset(Skeleton &skeleton) {
	_remaining = 0;
	_lastTime = skeleton.getTime();
	_reset = true;
	_xOffset = 0;
	_xLag = 0;
	_xVelocity = 0;
	_yOffset = 0;
	_yLag = 0;
	_yVelocity = 0;
	_rotateOffset = 0;
	_rotateLag = 0;
	_rotateVelocity = 0;
	_scaleOffset = 0;
	_scaleLag = 0;
	_scaleVelocity = 0;
}

void PhysicsConstraint::translate(float x, float y) {
	_ux -= x;
	_uy -= y;
	_cx -= x;
	_cy -= y;
}

void PhysicsConstraint::rotate(float x, float y, float degrees) {
	float r = degrees * MathUtil::Deg_Rad, cosVal = MathUtil::cos(r), sinVal = MathUtil::sin(r);
	float dx = _cx - x, dy = _cy - y;
	translate(dx * cosVal - dy * sinVal - dx, dx * sinVal + dy * cosVal - dy);
}

void PhysicsConstraint::apply(Skeleton &skeleton, Physics physics) {
	PhysicsConstraintPose &p = *_appliedPose;
	float mix = p._mix;
	if (mix == 0) return;

	bool x = _data._x > 0, y = _data._y > 0, rotateOrShearX = _data._rotate > 0 || _data._shearX > 0, scaleX = _data._scaleX > 0;
	float l = _bone->getData().getLength(), t = _data._step, z = 0;
	if (physics == Physics_None) return;
	BonePose *bone = &_bone->constrain(skeleton);
	bone->validateWorldTransform(skeleton);
	bone->modifyWorld(skeleton);

	switch (physics) {
		case Physics_Reset:
			reset(skeleton);
			// Fall through.
		case Physics_Update: {
			float time = skeleton._time, delta = MathUtil::max(time - _lastTime, 0.0f), aa = _remaining;
			_remaining += delta;
			_lastTime = time;

			float bx = bone->_worldX, by = bone->_worldY;
			if (_reset) {
				_reset = false;
				_ux = bx;
				_uy = by;
			} else {
				float a = _remaining, i = p._inertia, f = skeleton._data.getReferenceScale(), d = -1, m = 0, e = 0, qx = _data._limit * delta,
					  qy = qx * MathUtil::abs(skeleton.getScaleY());
				qx *= MathUtil::abs(skeleton._scaleX);
				if (x || y) {
					if (x) {
						float u = (_ux - bx) * i;
						_xOffset += u > qx ? qx : u < -qx ? -qx : u;
						_ux = bx;
					}
					if (y) {
						float u = (_uy - by) * i;
						_yOffset += u > qy ? qy : u < -qy ? -qy : u;
						_uy = by;
					}
					if (a >= t) {
						d = MathUtil::pow(p._damping, 60 * t);
						m = t * p._massInverse;
						e = p._strength;
						float w = f * p._wind, g = f * p._gravity;
						float ax = (w * skeleton._windX + g * skeleton._gravityX) * skeleton._scaleX;
						float ay = (w * skeleton._windY + g * skeleton._gravityY) * skeleton.getScaleY();
						float xs = _xOffset, ys = _yOffset, xo = xs, xv = _xVelocity, yo = ys, yv = _yVelocity;
						do {
							if (x) {
								xv += (ax - xo * e) * m;
								xo += xv * t;
								xv *= d;
							}
							if (y) {
								yv -= (ay + yo * e) * m;
								yo += yv * t;
								yv *= d;
							}
							a -= t;
						} while (a >= t);
						_xOffset = xo;
						_xVelocity = xv;
						_yOffset = yo;
						_yVelocity = yv;
						_xLag = xo - xs;
						_yLag = yo - ys;
					}
					z = MathUtil::max(0.0f, 1 - a / t);
					if (x) bone->_worldX += (_xOffset - _xLag * z) * mix * _data._x;
					if (y) bone->_worldY += (_yOffset - _yLag * z) * mix * _data._y;
				}
				if (rotateOrShearX || scaleX) {
					float ca = MathUtil::atan2(bone->_c, bone->_a), c, s, mr = 0, dx = _cx - bone->_worldX, dy = _cy - bone->_worldY;
					if (dx > qx)
						dx = qx;
					else if (dx < -qx)
						dx = -qx;
					if (dy > qy)
						dy = qy;
					else if (dy < -qy)
						dy = -qy;
					if (rotateOrShearX) {
						mr = (_data._rotate + _data._shearX) * mix;
						z = _rotateLag * MathUtil::max(0.0f, 1 - aa / t);
						float r = MathUtil::atan2(dy + _ty, dx + _tx) - ca - (_rotateOffset - z) * mr;
						_rotateOffset += (r - MathUtil::ceil(r * MathUtil::InvPi_2 - 0.5f) * MathUtil::Pi_2) * i;
						r = (_rotateOffset - z) * mr + ca;
						c = MathUtil::cos(r);
						s = MathUtil::sin(r);
						if (scaleX) {
							r = l * bone->getWorldScaleX();
							if (r > 0) _scaleOffset += (dx * c + dy * s) * i / r;
						}
					} else {
						c = MathUtil::cos(ca);
						s = MathUtil::sin(ca);
						float r = l * bone->getWorldScaleX() - _scaleLag * MathUtil::max(0.0f, 1 - aa / t);
						if (r > 0) _scaleOffset += (dx * c + dy * s) * i / r;
					}
					a = _remaining;
					if (a >= t) {
						if (d == -1) {
							d = MathUtil::pow(p._damping, 60 * t);
							m = t * p._massInverse;
							e = p._strength;
						}
						float ax = p._wind * skeleton._windX + p._gravity * skeleton._gravityX;
						float ay = (p._wind * skeleton._windY + p._gravity * skeleton._gravityY) * (Bone::isYDown() ? -1 : 1);
						float rs = _rotateOffset, ss = _scaleOffset, h = l / f;
						float ro = rs, rv = _rotateVelocity, so = ss, sv = _scaleVelocity;
						while (true) {
							a -= t;
							if (scaleX) {
								sv += (ax * c - ay * s - so * e) * m;
								so += sv * t;
								sv *= d;
							}
							if (rotateOrShearX) {
								rv -= ((ax * s + ay * c) * h + ro * e) * m;
								ro += rv * t;
								rv *= d;
								if (a < t) break;
								float r = ro * mr + ca;
								c = MathUtil::cos(r);
								s = MathUtil::sin(r);
							} else if (a < t)
								break;
						}
						_rotateOffset = ro;
						_rotateVelocity = rv;
						_scaleOffset = so;
						_scaleVelocity = sv;
						_rotateLag = ro - rs;
						_scaleLag = so - ss;
					}
					z = MathUtil::max(0.0f, 1 - a / t);
				}
				_remaining = a;
			}
			_cx = bone->_worldX;
			_cy = bone->_worldY;
			break;
		}
		case Physics_Pose: {
			z = MathUtil::max(0.0f, 1 - _remaining / t);
			if (x) bone->_worldX += (_xOffset - _xLag * z) * mix * _data._x;
			if (y) bone->_worldY += (_yOffset - _yLag * z) * mix * _data._y;
			break;
		}
		default:
			break;
	}

	if (rotateOrShearX) {
		float o = (_rotateOffset - _rotateLag * z) * mix, s, c, a, d;
		if (_data._shearX > 0) {
			float r = 0;
			if (_data._rotate > 0) {
				r = o * _data._rotate;
				s = MathUtil::sin(r);
				c = MathUtil::cos(r);
				a = bone->_b;
				d = bone->_d;
				bone->_b = c * a - s * d;
				bone->_d = s * a + c * d;
			}
			r += o * _data._shearX;
			s = MathUtil::sin(r);
			c = MathUtil::cos(r);
			a = bone->_a;
			d = bone->_c;
			bone->_a = c * a - s * d;
			bone->_c = s * a + c * d;
		} else {
			o *= _data._rotate;
			s = MathUtil::sin(o);
			c = MathUtil::cos(o);
			a = bone->_a;
			d = bone->_c;
			bone->_a = c * a - s * d;
			bone->_c = s * a + c * d;
			a = bone->_b;
			d = bone->_d;
			bone->_b = c * a - s * d;
			bone->_d = s * a + c * d;
		}
	}
	if (scaleX) {
		float s = 1 + (_scaleOffset - _scaleLag * z) * mix * _data._scaleX;
		bone->_a *= s;
		bone->_c *= s;
		switch (_data._scaleYMode) {
			case ScaleYMode_Uniform:
				bone->_b *= s;
				bone->_d *= s;
				break;
			case ScaleYMode_Volume:
				s = MathUtil::abs(s);
				s = s >= 0.7f ? 1 / s : 4 - 3.67347f * s;
				bone->_b *= s;
				bone->_d *= s;
				break;
			default:
				break;
		}
	}
	if (physics != Physics_Pose) {
		_tx = l * bone->_a;
		_ty = l * bone->_c;
	}
}

bool PhysicsConstraint::isSourceActive() {
	return _bone->isActive();
}

Bone &PhysicsConstraint::getBone() {
	return *_bone;
}

void PhysicsConstraint::setBone(Bone &bone) {
	_bone = &bone;
}
