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

import type { Bone } from "./Bone.js";
import { Inherit } from "./BoneData.js";
import { Constraint } from "./Constraint.js";
import { ScaleYMode } from "./ConstraintData.js";
import type { IkConstraintData } from "./IkConstraintData.js";
import { IkConstraintPose } from "./IkConstraintPose.js";
import type { Physics } from "./Physics.js";
import type { Skeleton } from "./Skeleton.js";
import { MathUtils } from "./Utils.js";

/** Adjusts the local rotation of 1 or 2 constrained bones so the world position of the tip of the last bone is as close to the
 * target bone as possible.
 *
 * See [IK constraints](http://esotericsoftware.com/spine-ik-constraints) in the Spine User Guide. */
export class IkConstraint extends Constraint<IkConstraint, IkConstraintData, IkConstraintPose> {
	/** The 1 or 2 bones that will be modified by this IK constraint. */
	readonly bones: Array<Bone>;

	/** The bone that is the IK target. */
	target: Bone;

	constructor (data: IkConstraintData, skeleton: Skeleton) {
		super(data, new IkConstraintPose(), new IkConstraintPose());
		if (!skeleton) throw new Error("skeleton cannot be null.");

		this.bones = [] as Bone[];
		const dataBones = data.bones;
		for (let i = 0, n = dataBones.length; i < n; i++)
			this.bones.push(skeleton.bones[dataBones[i].index]);

		this.target = skeleton.bones[data.target.index];
	}

	copy (skeleton: Skeleton): IkConstraint {
		var copy = new IkConstraint(this.data, skeleton);
		copy.pose.set(this.pose);
		return copy;
	}

	isSourceActive () {
		return this.target.active;
	}

	/** Applies the constraint to the constrained bones. */
	apply (skeleton: Skeleton, physics: Physics) {
		const p = this.appliedPose;
		if (p.mix === 0) return;
		const target = this.target.appliedPose;
		const bones = this.bones;
		switch (bones.length) {
			case 1:
				target.validateWorldTransform(skeleton);
				IkConstraint.apply1(skeleton, bones[0], target.worldX, target.worldY, p.compress, p.stretch, this.data.scaleYMode, p.mix);
				break;
			case 2:
				if (bones[0].appliedPose.inherit !== Inherit.Normal || bones[1].appliedPose.inherit !== Inherit.Normal) return;
				target.validateWorldTransform(skeleton);
				IkConstraint.apply2(skeleton, bones[0], bones[1], target.worldX, target.worldY, p.bendDirection, p.stretch, this.data.scaleYMode,
					p.softness, p.mix);
				break;
		}
	}

	/** Applies 1 bone IK. The target is specified in the world coordinate system. */
	private static apply1 (skeleton: Skeleton, bone: Bone, targetX: number, targetY: number, compress: boolean, stretch: boolean, scaleYMode: ScaleYMode, mix: number) {
		const pose = bone.constrain(skeleton);
		// biome-ignore lint/style/noNonNullAssertion: reference runtime
		const p = bone.parent!.appliedPose;
		const inherit = pose.inherit;
		if (inherit === Inherit.OnlyTranslation
			|| ((compress || stretch) && (inherit === Inherit.NoScale || inherit === Inherit.NoScaleOrReflection)))
			pose.validateWorldTransform(skeleton);
		else
			p.validateWorldTransform(skeleton);
		pose.modifyLocal(skeleton);
		let pa = p.a, pb = p.b, pc = p.c, pd = p.d;
		const rotation = pose.rotation, scaleX = pose.scaleX;
		let rotationIK = -pose.shearX - rotation, tx = 0, ty = 0;
		switch (pose.inherit) {
			case Inherit.OnlyTranslation:
				tx = (targetX - pose.worldX) * MathUtils.signum(skeleton.scaleX);
				ty = (targetY - pose.worldY) * MathUtils.signum(skeleton.scaleY);
				break;
			// biome-ignore lint/suspicious/noFallthroughSwitchClause: reference runtime
			case Inherit.NoRotationOrReflection: {
				const s = Math.abs(pa * pd - pb * pc) / Math.max(MathUtils.epsilon, pa * pa + pc * pc);
				const sa = pa / skeleton.scaleX;
				const sc = pc / skeleton.scaleY;
				pb = -sc * s * skeleton.scaleX;
				pd = sa * s * skeleton.scaleY;
				rotationIK += MathUtils.atan2Deg(sc, sa);
			}
			// Fall through
			default: {
				const x = targetX - p.worldX, y = targetY - p.worldY;
				const d = pa * pd - pb * pc;
				if (Math.abs(d) <= MathUtils.epsilon) {
					tx = 0;
					ty = 0;
				} else {
					tx = (x * pd - y * pb) / d - pose.x;
					ty = (y * pa - x * pc) / d - pose.y;
				}
			}
		}
		rotationIK += MathUtils.atan2Deg(ty, tx);
		if (scaleX < 0) rotationIK += 180;
		if (rotationIK > 180)
			rotationIK -= 360;
		else if (rotationIK <= -180)
			rotationIK += 360;
		pose.rotation = rotation + rotationIK * mix;
		if (compress || stretch) {
			switch (pose.inherit) {
				case Inherit.NoScale:
				case Inherit.NoScaleOrReflection:
					tx = targetX - pose.worldX;
					ty = targetY - pose.worldY;
			}
			const l = bone.data.length * scaleX;
			if (l > MathUtils.epsilon) {
				const dd = tx * tx + ty * ty;
				if ((compress && dd < l * l) || (stretch && dd > l * l)) {
					const s = (Math.sqrt(dd) / l - 1) * mix + 1;
					pose.scaleX = scaleX * s;
					switch (scaleYMode) {
						case ScaleYMode.Uniform: pose.scaleY *= s; break;
						case ScaleYMode.Volume: pose.scaleY /= s < 0.7 ? 0.25 + 0.642857 * s : s;
					}
				}
			}
		}
	}

	/** Applies 2 bone IK. The target is specified in the world coordinate system.
	 * @param childBone A direct descendant of the parent bone. */
	private static apply2 (skeleton: Skeleton, parentBone: Bone, childBone: Bone, targetX: number, targetY: number, bendDir: number, stretch: boolean, scaleYMode: ScaleYMode, softness: number, mix: number) {
		const parent = parentBone.constrain(skeleton), child = childBone.constrain(skeleton);
		parent.validateWorldTransform(skeleton);
		parent.modifyLocal(skeleton);
		child.modifyLocal(skeleton);
		let px = parent.x, py = parent.y, psx = parent.scaleX, psy = parent.scaleY, csx = child.scaleX;
		let cx = child.x, cy = child.y;
		let os1 = 0, os2 = 0, s2 = 0;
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
		let cwx = 0, cwy = 0, a = parent.a, b = parent.b, c = parent.c, d = parent.d;
		const u = Math.abs(psx - psy) <= MathUtils.epsilon;
		if (!u || stretch) {
			child.y = 0;
			cy = 0;
			cwx = a * cx + parent.worldX;
			cwy = c * cx + parent.worldY;
		} else {
			cwx = a * cx + b * cy + parent.worldX;
			cwy = c * cx + d * cy + parent.worldY;
		}
		// biome-ignore lint/style/noNonNullAssertion: reference runtime
		const p = parentBone.parent!.appliedPose;
		a = p.a;
		b = p.b;
		c = p.c;
		d = p.d;
		let id = a * d - b * c, x = cwx - p.worldX, y = cwy - p.worldY;
		id = Math.abs(id) <= MathUtils.epsilon ? 0 : 1 / id;
		const dx = (x * d - y * b) * id - px, dy = (y * a - x * c) * id - py;
		let l1 = Math.sqrt(dx * dx + dy * dy), l2 = childBone.data.length * csx, a1: number, a2: number;
		if (l1 < MathUtils.epsilon) {
			IkConstraint.apply1(skeleton, parentBone, targetX, targetY, false, stretch, ScaleYMode.None, mix);
			child.rotation = 0;
			return;
		}
		x = targetX - p.worldX;
		y = targetY - p.worldY;
		let tx = (x * d - y * b) * id - px, ty = (y * a - x * c) * id - py;
		let dd = tx * tx + ty * ty;
		if (softness !== 0) {
			softness *= psx * (csx + 1) * 0.5;
			const td = Math.sqrt(dd);
			let sd = td - l1 - l2 * psx + softness;
			if (sd > 0) {
				if (stretch && u) sd = Math.min(sd, softness * 2);
				let f = Math.min(1, sd / (softness * 2)) - 1;
				f = (sd - softness * (1 - f * f)) / td;
				tx -= f * tx;
				ty -= f * ty;
				dd = tx * tx + ty * ty;
			}
		}
		// biome-ignore lint/suspicious/noConfusingLabels: reference runtime
		outer:
		if (u) {
			l2 *= psx;
			let cos = (dd - l1 * l1 - l2 * l2) / (2 * l1 * l2);
			if (cos < -1) {
				cos = -1;
				a2 = Math.PI * bendDir;
			} else if (cos > 1) {
				cos = 1;
				a2 = 0;
				if (stretch) {
					a = (Math.sqrt(dd) / (l1 + l2) - 1) * mix + 1;
					parent.scaleX *= a;
					switch (scaleYMode) {
						case ScaleYMode.Uniform: parent.scaleY *= a; break;
						case ScaleYMode.Volume: parent.scaleY /= a < 0.7 ? 0.25 + 0.642857 * a : a;
					}
				}
			} else
				a2 = Math.acos(cos) * bendDir;
			a = l1 + l2 * cos;
			b = l2 * Math.sin(a2);
			a1 = Math.atan2(ty * a - tx * b, tx * a + ty * b);
		} else {
			a = psx * l2;
			b = psy * l2;
			const aa = a * a, bb = b * b, ta = Math.atan2(ty, tx);
			c = bb * l1 * l1 + aa * dd - aa * bb;
			const c1 = -2 * bb * l1, c2 = bb - aa;
			d = c1 * c1 - 4 * c2 * c;
			if (d >= 0) {
				let q = Math.sqrt(d);
				if (c1 < 0) q = -q;
				q = -(c1 + q) * 0.5;
				let r0 = q / c2, r1 = c / q;
				const r = Math.abs(r0) < Math.abs(r1) ? r0 : r1;
				r0 = dd - r * r;
				if (r0 >= 0) {
					y = Math.sqrt(r0) * bendDir;
					a1 = ta - Math.atan2(y, r);
					a2 = Math.atan2(y / psy, (r - l1) / psx);
					break outer;
				}
			}
			let minAngle = MathUtils.PI, minX = l1 - a, minDist = minX * minX, minY = 0;
			let maxAngle = 0, maxX = l1 + a, maxDist = maxX * maxX, maxY = 0;
			c = -a * l1 / (aa - bb);
			if (c >= -1 && c <= 1) {
				c = Math.acos(c);
				x = a * Math.cos(c) + l1;
				y = b * Math.sin(c);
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
			if (dd <= (minDist + maxDist) * 0.5) {
				a1 = ta - Math.atan2(minY * bendDir, minX);
				a2 = minAngle * bendDir;
			} else {
				a1 = ta - Math.atan2(maxY * bendDir, maxX);
				a2 = maxAngle * bendDir;
			}
		}
		const os = Math.atan2(cy, cx) * s2;
		let rotation = parent.rotation;
		a1 = (a1 - os) * MathUtils.radDeg + os1 - rotation;
		if (a1 > 180)
			a1 -= 360;
		else if (a1 <= -180) //
			a1 += 360;
		parent.rotation = rotation + a1 * mix;
		rotation = child.rotation;
		a2 = ((a2 + os) * MathUtils.radDeg - child.shearX) * s2 + os2 - rotation;
		if (a2 > 180)
			a2 -= 360;
		else if (a2 <= -180) //
			a2 += 360;
		child.rotation = rotation + a2 * mix;
	}
}
