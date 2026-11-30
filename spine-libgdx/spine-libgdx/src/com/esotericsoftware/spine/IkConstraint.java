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

package com.esotericsoftware.spine;

import static com.esotericsoftware.spine.utils.SpineUtils.*;

import com.badlogic.gdx.utils.Array;

import com.esotericsoftware.spine.BoneData.Inherit;
import com.esotericsoftware.spine.ConstraintData.ScaleYMode;

/** Adjusts the local rotation of 1 or 2 constrained bones so the world position of the tip of the last bone is as close to the
 * target bone as possible.
 * <p>
 * See <a href="https://esotericsoftware.com/spine-ik-constraints">IK constraints</a> in the Spine User Guide. */
public class IkConstraint extends Constraint<IkConstraint, IkConstraintData, IkConstraintPose> {
	final Array<Bone> bones;
	Bone target;

	public IkConstraint (IkConstraintData data, Skeleton skeleton) {
		super(data, new IkConstraintPose(), new IkConstraintPose());
		if (skeleton == null) throw new IllegalArgumentException("skeleton cannot be null.");

		bones = new Array(true, data.bones.size, Bone[]::new);
		BoneData[] dataBones = data.bones.items;
		for (int i = 0, n = data.bones.size; i < n; i++)
			bones.add(skeleton.bones.items[dataBones[i].index]);

		target = skeleton.bones.items[data.target.index];
	}

	public IkConstraint copy (Skeleton skeleton) {
		var copy = new IkConstraint(data, skeleton);
		copy.pose.set(pose);
		return copy;
	}

	boolean isSourceActive () {
		return target.active;
	}

	/** The 1 or 2 bones that will be modified by this IK constraint. */
	public Array<Bone> getBones () {
		return bones;
	}

	/** The bone that is the IK target. */
	public Bone getTarget () {
		return target;
	}

	public void setTarget (Bone target) {
		if (target == null) throw new IllegalArgumentException("target cannot be null.");
		this.target = target;
	}

	/** Applies the constraint to the constrained bones. */
	public void apply (Skeleton skeleton, Physics physics) {
		IkConstraintPose p = appliedPose;
		if (p.mix == 0) return;
		BonePose target = this.target.appliedPose;
		Bone[] bones = this.bones.items;
		switch (this.bones.size) {
		case 1 -> {
			target.validateWorldTransform(skeleton);
			apply1(skeleton, bones[0], target.worldX, target.worldY, p.compress, p.stretch, data.scaleYMode, p.mix);
		}
		case 2 -> {
			if (bones[0].appliedPose.inherit != Inherit.normal || bones[1].appliedPose.inherit != Inherit.normal) return;
			target.validateWorldTransform(skeleton);
			apply2(skeleton, bones[0], bones[1], target.worldX, target.worldY, p.bendDirection, p.stretch, data.scaleYMode,
				p.softness, p.mix);
		}
		}
	}

	/** Applies 1 bone IK. The target is specified in the world coordinate system. */
	static private void apply1 (Skeleton skeleton, Bone bone, float targetX, float targetY, boolean compress, boolean stretch,
		ScaleYMode scaleYMode, float mix) {
		BonePose pose = bone.constrain(skeleton), p = bone.parent.appliedPose;
		Inherit inherit = pose.inherit;
		if (inherit == Inherit.onlyTranslation
			|| ((compress || stretch) && (inherit == Inherit.noScale || inherit == Inherit.noScaleOrReflection)))
			pose.validateWorldTransform(skeleton);
		else
			p.validateWorldTransform(skeleton);
		pose.modifyLocal(skeleton);
		float pa = p.a, pb = p.b, pc = p.c, pd = p.d;
		float rotation = pose.rotation, scaleX = pose.scaleX;
		float rotationIK = -pose.shearX - rotation, tx, ty;
		switch (pose.inherit) {
		case onlyTranslation:
			tx = (targetX - pose.worldX) * Math.signum(skeleton.scaleX);
			ty = (targetY - pose.worldY) * Math.signum(skeleton.scaleY);
			break;
		case noRotationOrReflection:
			float s = Math.abs(pa * pd - pb * pc) / Math.max(epsilon, pa * pa + pc * pc);
			float sa = pa / skeleton.scaleX;
			float sc = pc / skeleton.scaleY;
			pb = -sc * s * skeleton.scaleX;
			pd = sa * s * skeleton.scaleY;
			rotationIK += atan2Deg(sc, sa);
			// Fall through.
		default:
			float x = targetX - p.worldX, y = targetY - p.worldY;
			float d = pa * pd - pb * pc;
			if (Math.abs(d) <= epsilon) {
				tx = 0;
				ty = 0;
			} else {
				tx = (x * pd - y * pb) / d - pose.x;
				ty = (y * pa - x * pc) / d - pose.y;
			}
		}
		rotationIK += atan2Deg(ty, tx);
		if (scaleX < 0) rotationIK += 180;
		if (rotationIK > 180)
			rotationIK -= 360;
		else if (rotationIK <= -180) //
			rotationIK += 360;
		pose.rotation = rotation + rotationIK * mix;
		if (compress || stretch) {
			switch (pose.inherit) {
			case noScale, noScaleOrReflection -> {
				tx = targetX - pose.worldX;
				ty = targetY - pose.worldY;
			}
			}
			float l = bone.data.length * scaleX;
			if (l > epsilon) {
				float dd = tx * tx + ty * ty;
				if ((compress && dd < l * l) || (stretch && dd > l * l)) {
					float s = ((float)Math.sqrt(dd) / l - 1) * mix + 1;
					pose.scaleX = scaleX * s;
					switch (scaleYMode) {
					case uniform -> pose.scaleY *= s;
					case volume -> pose.scaleY /= s < 0.7f ? 0.25f + 0.642857f * s : s;
					}
				}
			}
		}
	}

	/** Applies 2 bone IK. The target is specified in the world coordinate system.
	 * @param childBone A direct descendant of the parent bone. */
	static private void apply2 (Skeleton skeleton, Bone parentBone, Bone childBone, float targetX, float targetY, int bendDir,
		boolean stretch, ScaleYMode scaleYMode, float softness, float mix) {
		BonePose parent = parentBone.constrain(skeleton), child = childBone.constrain(skeleton);
		parent.validateWorldTransform(skeleton);
		parent.modifyLocal(skeleton);
		child.modifyLocal(skeleton);
		float px = parent.x, py = parent.y, psx = parent.scaleX, psy = parent.scaleY, csx = child.scaleX;
		float cx = child.x, cy = child.y;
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
		float cwx, cwy, a = parent.a, b = parent.b, c = parent.c, d = parent.d;
		boolean u = Math.abs(psx - psy) <= epsilon;
		if (!u || stretch) {
			child.y = 0;
			cy = 0;
			cwx = a * cx + parent.worldX;
			cwy = c * cx + parent.worldY;
		} else {
			cwx = a * cx + b * cy + parent.worldX;
			cwy = c * cx + d * cy + parent.worldY;
		}
		BonePose p = parentBone.parent.appliedPose;
		a = p.a;
		b = p.b;
		c = p.c;
		d = p.d;
		float id = a * d - b * c, x = cwx - p.worldX, y = cwy - p.worldY;
		id = Math.abs(id) <= epsilon ? 0 : 1 / id;
		float dx = (x * d - y * b) * id - px, dy = (y * a - x * c) * id - py;
		float l1 = (float)Math.sqrt(dx * dx + dy * dy), l2 = childBone.data.length * csx, a1, a2;
		if (l1 < epsilon) {
			apply1(skeleton, parentBone, targetX, targetY, false, stretch, ScaleYMode.none, mix);
			child.rotation = 0;
			return;
		}
		x = targetX - p.worldX;
		y = targetY - p.worldY;
		float tx = (x * d - y * b) * id - px, ty = (y * a - x * c) * id - py;
		float dd = tx * tx + ty * ty;
		if (softness != 0) {
			softness *= psx * (csx + 1) * 0.5f;
			float td = (float)Math.sqrt(dd), sd = td - l1 - l2 * psx + softness;
			if (sd > 0) {
				if (stretch && u) sd = Math.min(sd, softness * 2);
				float f = Math.min(1, sd / (softness * 2)) - 1;
				f = (sd - softness * (1 - f * f)) / td;
				tx -= f * tx;
				ty -= f * ty;
				dd = tx * tx + ty * ty;
			}
		}
		outer:
		if (u) {
			l2 *= psx;
			float cos = (dd - l1 * l1 - l2 * l2) / (2 * l1 * l2);
			if (cos < -1) {
				cos = -1;
				a2 = PI * bendDir;
			} else if (cos > 1) {
				cos = 1;
				a2 = 0;
				if (stretch) {
					a = ((float)Math.sqrt(dd) / (l1 + l2) - 1) * mix + 1;
					parent.scaleX *= a;
					switch (scaleYMode) {
					case uniform -> parent.scaleY *= a;
					case volume -> parent.scaleY /= a < 0.7f ? 0.25f + 0.642857f * a : a;
					}
				}
			} else
				a2 = (float)Math.acos(cos) * bendDir;
			a = l1 + l2 * cos;
			b = l2 * sin(a2);
			a1 = atan2(ty * a - tx * b, tx * a + ty * b);
		} else {
			a = psx * l2;
			b = psy * l2;
			float aa = a * a, bb = b * b, ta = atan2(ty, tx);
			c = bb * l1 * l1 + aa * dd - aa * bb;
			float c1 = -2 * bb * l1, c2 = bb - aa;
			d = c1 * c1 - 4 * c2 * c;
			if (d >= 0) {
				float q = (float)Math.sqrt(d);
				if (c1 < 0) q = -q;
				q = -(c1 + q) * 0.5f;
				float r0 = q / c2, r1 = c / q;
				float r = Math.abs(r0) < Math.abs(r1) ? r0 : r1;
				r0 = dd - r * r;
				if (r0 >= 0) {
					y = (float)Math.sqrt(r0) * bendDir;
					a1 = ta - atan2(y, r);
					a2 = atan2(y / psy, (r - l1) / psx);
					break outer;
				}
			}
			float minAngle = PI, minX = l1 - a, minDist = minX * minX, minY = 0;
			float maxAngle = 0, maxX = l1 + a, maxDist = maxX * maxX, maxY = 0;
			c = -a * l1 / (aa - bb);
			if (c >= -1 && c <= 1) {
				c = (float)Math.acos(c);
				x = a * cos(c) + l1;
				y = b * sin(c);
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
				a1 = ta - atan2(minY * bendDir, minX);
				a2 = minAngle * bendDir;
			} else {
				a1 = ta - atan2(maxY * bendDir, maxX);
				a2 = maxAngle * bendDir;
			}
		}
		float os = atan2(cy, cx) * s2, rotation = parent.rotation;
		a1 = (a1 - os) * radDeg + os1 - rotation;
		if (a1 > 180)
			a1 -= 360;
		else if (a1 <= -180) //
			a1 += 360;
		parent.rotation = rotation + a1 * mix;
		rotation = child.rotation;
		a2 = ((a2 + os) * radDeg - child.shearX) * s2 + os2 - rotation;
		if (a2 > 180)
			a2 -= 360;
		else if (a2 <= -180) //
			a2 += 360;
		child.rotation = rotation + a2 * mix;
	}
}
