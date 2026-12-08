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

import type { BoneData } from "./BoneData.js";
import type { BonePose } from "./BonePose.js";
import { ConstraintData } from "./ConstraintData.js";
import type { Skeleton } from "./Skeleton.js";
import { TransformConstraint } from "./TransformConstraint.js";
import { TransformConstraintPose } from "./TransformConstraintPose.js";
import { MathUtils } from "./Utils.js";
import type { VertexSource } from "./VertexSource.js";

/** Stores the setup pose for a {@link TransformConstraint}.
 *
 * See [Transform constraints](https://esotericsoftware.com/spine-transform-constraints) in the Spine User Guide. */
export class TransformConstraintData extends ConstraintData<TransformConstraint, TransformConstraintPose> {
	public static readonly ROTATION = 0;
	public static readonly X = 1;
	public static readonly Y = 2;
	public static readonly SCALEX = 3;
	public static readonly SCALEY = 4;
	public static readonly SHEARY = 5;

	/** The bones that will be modified by this transform constraint. */
	readonly bones: BoneData[] = [];

	/** The bone whose world transform will be copied to the constrained bones, or null when the {@link vertexSource} is used. */
	source: BoneData | null = null;

	/** When set, the world transform is read from vertices instead of the {@link source} bone. */
	vertexSource: VertexSource | null = null;

	/** When set, the source bone is read relative to this bone, see {@link localSource}. Otherwise distance and direction are
	 * relative to the source bone's parent, or the {@link VertexSource.slot | slot} bone of a vertex source. */
	relativeSource: BoneData | null = null;

	/** When set, the constrained bones are set relative to this bone, see {@link localTarget}. Otherwise distance and direction
	 * are relative to each constrained bone's parent. */
	relativeTarget: BoneData | null = null;

	/** @internal */
	offsets = [0, 0, 0, 0, 0, 0];

	/** Reads the source bone's local transform instead of its world transform. When {@link relativeSource} is set, rotation,
	 * scale, and shear are read in the relative bone's coordinate system, and this reads the position in it instead of along world
	 * axes from the relative bone. A {@link vertexSource} has no local transform, so without a relative bone it is read relative
	 * to its slot bone. */
	localSource = false;

	/** Sets the constrained bones' local transforms instead of their world transforms. When {@link relativeTarget} is set,
	 * rotation, scale, and shear are set in the relative bone's coordinate system, and this sets the position in it instead of
	 * along world axes from the relative bone. */
	localTarget = false;

	/** Adds the source bone transform to the constrained bones instead of setting it absolutely. */
	additive = false;

	/** Prevents constrained bones from exceeding the range defined by {@link ToProperty.offset} and {@link ToProperty.max}, see
	 * {@link softness}. */
	clamp = false;

	/** When {@link clamp | clamped}, a percentage (0-1) of half of each property's range, the distance from the limits where the
	 * value begins to slow. The limit is reached when the value is this distance past it. At 1 the value slows across the whole
	 * range. See {@link MathUtils.softClamp}. */
	softness = 0;

	/** The mapping of transform properties to other transform properties. */
	readonly properties: FromProperty[] = [];

	constructor (name: string) {
		super(name, new TransformConstraintPose());
	}

	public create (skeleton: Skeleton) {
		return new TransformConstraint(this, skeleton);
	}

	/** An offset added to the constrained bone rotation. */
	getOffsetRotation () {
		return this.offsets[TransformConstraintData.ROTATION];
	}

	setOffsetRotation (offsetRotation: number) {
		this.offsets[TransformConstraintData.ROTATION] = offsetRotation;
	}

	/** An offset added to the constrained bone X translation. */
	getOffsetX () {
		return this.offsets[TransformConstraintData.X];
	}

	setOffsetX (offsetX: number) {
		this.offsets[TransformConstraintData.X] = offsetX;
	}

	/** An offset added to the constrained bone Y translation. */
	getOffsetY () {
		return this.offsets[TransformConstraintData.Y];
	}

	setOffsetY (offsetY: number) {
		this.offsets[TransformConstraintData.Y] = offsetY;
	}

	/** An offset added to the constrained bone scaleX. */
	getOffsetScaleX () {
		return this.offsets[TransformConstraintData.SCALEX];
	}

	setOffsetScaleX (offsetScaleX: number) {
		this.offsets[TransformConstraintData.SCALEX] = offsetScaleX;
	}

	/** An offset added to the constrained bone scaleY. */
	getOffsetScaleY () {
		return this.offsets[TransformConstraintData.SCALEY];
	}

	setOffsetScaleY (offsetScaleY: number) {
		this.offsets[TransformConstraintData.SCALEY] = offsetScaleY;
	}

	/** An offset added to the constrained bone shearY. */
	getOffsetShearY () {
		return this.offsets[TransformConstraintData.SHEARY];
	}

	setOffsetShearY (offsetShearY: number) {
		this.offsets[TransformConstraintData.SHEARY] = offsetShearY;
	}

	/** A bit for each kind of {@link ToProperty} in the {@link properties}.
	 * @internal */
	mapped (): number {
		let value = 0;
		const properties = this.properties;
		for (let i = 0, n = properties.length; i < n; i++) {
			const to = properties[i].to;
			for (let ii = 0, nn = to.length; ii < nn; ii++) {
				const property = to[ii];
				if (property instanceof ToRotate)
					value |= 1;
				else if (property instanceof ToX)
					value |= 2;
				else if (property instanceof ToY)
					value |= 4;
				else if (property instanceof ToScaleX)
					value |= 8;
				else if (property instanceof ToScaleY)
					value |= 16;
				else if (property instanceof ToShearY)
					value |= 32;
				else if (property instanceof ToDistance)
					value |= 64;
				else
					value |= 128;
			}
		}
		return value;
	}

	/** Returns the angle wrapped to within 180 degrees of the center.
	 * @internal */
	static wrap (degrees: number, center: number): number {
		return degrees - Math.floor((degrees - center) / 360 + 0.5) * 360;
	}

	/** Sets `out` to the bone's world transform relative to another bone, so world {@link FromProperty} values and
	 * {@link ToProperty} writes are relative to it. Rotation, scale, and shear are in the relative bone's coordinate system. The
	 * position is in the relative bone's coordinate system when local, else along world axes from the relative bone.
	 * @param offsetX Added to the bone position, in the bone's coordinate system. */
	static relative (skeleton: Skeleton, bone: BonePose, relative: BonePose, local: boolean, offsetX: number, offsetY: number,
		out: BonePose) {
		const sx = skeleton.scaleX, sy = skeleton.scaleY;
		const ra = relative.a, rb = relative.b, rc = relative.c, rd = relative.d, ri = 1 / (ra * rd - rb * rc);
		const a = bone.a, b = bone.b, c = bone.c, d = bone.d;
		out.a = (rd * a - rb * c) * ri * sx;
		out.b = (rd * b - rb * d) * ri * sx;
		out.c = (ra * c - rc * a) * ri * sy;
		out.d = (ra * d - rc * b) * ri * sy;
		const x = offsetX * a + offsetY * b + bone.worldX - relative.worldX;
		const y = offsetX * c + offsetY * d + bone.worldY - relative.worldY;
		if (local) {
			out.worldX = (rd * x - rb * y) * ri * sx;
			out.worldY = (ra * y - rc * x) * ri * sy;
		} else {
			out.worldX = x;
			out.worldY = y;
		}
	}

	/** Sets the bone's world transform from a pose relative to another bone, the inverse of {@link relative} without offsets. */
	static world (skeleton: Skeleton, pose: BonePose, relative: BonePose, local: boolean, bone: BonePose) {
		const isx = 1 / skeleton.scaleX, isy = 1 / skeleton.scaleY;
		const ra = relative.a, rb = relative.b, rc = relative.c, rd = relative.d;
		const a = pose.a * isx, b = pose.b * isx, c = pose.c * isy, d = pose.d * isy;
		bone.a = ra * a + rb * c;
		bone.b = ra * b + rb * d;
		bone.c = rc * a + rd * c;
		bone.d = rc * b + rd * d;
		if (local) {
			const x = pose.worldX * isx, y = pose.worldY * isy;
			bone.worldX = ra * x + rb * y + relative.worldX;
			bone.worldY = rc * x + rd * y + relative.worldY;
		} else {
			bone.worldX = pose.worldX + relative.worldX;
			bone.worldY = pose.worldY + relative.worldY;
		}
	}

	/** Returns the distance or direction of the source bone from the origin when relative, else from the origin bone or the
	 * skeleton origin.
	 * @internal */
	static polar (skeleton: Skeleton, source: BonePose, local: boolean, relative: boolean, origin: BonePose | null,
		offsets: number[], distance: boolean): number {
		let x = 0, y = 0;
		if (local) {
			x = source.x + offsets[TransformConstraintData.X];
			y = source.y + offsets[TransformConstraintData.Y];
		} else {
			x = offsets[TransformConstraintData.X] * source.a + offsets[TransformConstraintData.Y] * source.b + source.worldX;
			y = offsets[TransformConstraintData.X] * source.c + offsets[TransformConstraintData.Y] * source.d + source.worldY;
			if (!relative) {
				if (origin != null) {
					x -= origin.worldX;
					y -= origin.worldY;
				} else {
					x -= skeleton.x;
					y -= skeleton.y;
				}
			}
			x /= skeleton.scaleX;
			y /= skeleton.scaleY;
		}
		return distance ? Math.sqrt(x * x + y * y) : Math.atan2(y, x) * MathUtils.radDeg;
	}

	/** Sets the distance or direction of the bone from the origin when relative, else its parent bone or the skeleton origin.
	 * @internal */
	static applyPolar (skeleton: Skeleton, bone: BonePose, value: number, local: boolean, relative: boolean, additive: boolean,
		mix: number, distance: boolean) {
		let x = 0, y = 0, cx = 0, cy = 0, sx = 1, sy = 1;
		if (local) {
			x = bone.x;
			y = bone.y;
		} else {
			if (!relative) {
				const parent = bone.bone.parent;
				if (parent != null) {
					cx = parent.appliedPose.worldX;
					cy = parent.appliedPose.worldY;
				} else {
					cx = skeleton.x;
					cy = skeleton.y;
				}
			}
			sx = skeleton.scaleX;
			sy = skeleton.scaleY;
			x = (bone.worldX - cx) / sx;
			y = (bone.worldY - cy) / sy;
		}
		const length = Math.sqrt(x * x + y * y);
		if (distance) {
			let s = length + (additive ? value : value - length) * mix;
			if (length < MathUtils.epsilon) {
				x = s;
				y = 0;
			} else {
				s /= length;
				x *= s;
				y *= s;
			}
		} else {
			if (length < MathUtils.epsilon) return;
			let r = Math.atan2(y, x);
			value *= MathUtils.degRad;
			if (!additive) {
				value -= r;
				value -= Math.floor(value * MathUtils.invPI2 + 0.5) * MathUtils.PI2;
			}
			r += value * mix;
			x = Math.cos(r) * length;
			y = Math.sin(r) * length;
		}
		if (local) {
			bone.x = x;
			bone.y = y;
		} else {
			bone.worldX = cx + x * sx;
			bone.worldY = cy + y * sy;
		}
	}
}

/** Source property for a {@link TransformConstraint}. */
export abstract class FromProperty {
	/** The value of this property that corresponds to {@link ToProperty.offset}. */
	offset = 0;

	/** Constrained properties. */
	readonly to: ToProperty[] = [];

	/** Reads this property from the specified bone.
	 * @param relative True when the source was converted by {@link TransformConstraintData.relative} and local is false. The
	 *           origin is the center for distance and direction.
	 * @param origin When not local or relative, distance and direction are from this pose, or the skeleton origin when null.
	 *           Usually the source bone's parent. */
	abstract value (skeleton: Skeleton, source: BonePose, local: boolean, relative: boolean, origin: BonePose | null,
		offsets: number[]): number;

	/** When true, the value is an angle that is wrapped to within 180 degrees of the middle of the mapped range. */
	wrap (local: boolean): boolean {
		return false;
	}
}

/** Constrained property for a {@link TransformConstraint}. */
export abstract class ToProperty {
	/** The value of this property that corresponds to {@link FromProperty.offset}. */
	offset = 0;

	/** The value of this property that corresponds to the maximum {@link FromProperty} value. Used when
	 * {@link TransformConstraintData.clamp | clamped} and to wrap angles. */
	max = 0;

	/** The scale of the {@link FromProperty} value in relation to this property. */
	scale = 0;

	/** Reads the mix for this property from the specified pose. */
	abstract mix (pose: TransformConstraintPose): number;

	/** Applies the value to this property.
	 * @param mix A percentage (unbounded) that controls the mix between the current and new value.
	 * @param relative True when the bone was converted by {@link TransformConstraintData.relative} and local is false. The
	 *           origin is the center for distance and direction. */
	abstract apply (skeleton: Skeleton, bone: BonePose, value: number, mix: number, local: boolean, relative: boolean,
		additive: boolean): void;
}

export class FromRotate extends FromProperty {
	wrap (local: boolean): boolean {
		return !local;
	}

	value (skeleton: Skeleton, source: BonePose, local: boolean, relative: boolean, origin: BonePose | null,
		offsets: number[]): number {
		if (local) return source.rotation + offsets[TransformConstraintData.ROTATION];
		const sx = skeleton.scaleX, sy = skeleton.scaleY;
		const value = Math.atan2(source.c / sy, source.a / sx) * MathUtils.radDeg
			+ ((source.a * source.d - source.b * source.c) * sx * sy > 0 ? offsets[TransformConstraintData.ROTATION] : -offsets[TransformConstraintData.ROTATION]);
		return value;
	}
}

export class ToRotate extends ToProperty {
	mix (pose: TransformConstraintPose): number {
		return pose.mixRotate;
	}

	apply (skeleton: Skeleton, bone: BonePose, value: number, mix: number, local: boolean, relative: boolean,
		additive: boolean): void {
		if (local)
			bone.rotation += (additive ? value : value - bone.rotation) * mix;
		else {
			const sx = skeleton.scaleX, sy = skeleton.scaleY, ix = 1 / sx, iy = 1 / sy;
			const a = bone.a * ix, b = bone.b * ix, c = bone.c * iy, d = bone.d * iy;
			value *= MathUtils.degRad;
			if (!additive) value -= Math.atan2(c, a);
			if (value > MathUtils.PI)
				value -= MathUtils.PI2;
			else if (value < -MathUtils.PI) //
				value += MathUtils.PI2;
			value *= mix;
			const cos = Math.cos(value), sin = Math.sin(value);
			bone.a = (cos * a - sin * c) * sx;
			bone.b = (cos * b - sin * d) * sx;
			bone.c = (sin * a + cos * c) * sy;
			bone.d = (sin * b + cos * d) * sy;
		}
	}
}

export class FromX extends FromProperty {
	value (skeleton: Skeleton, source: BonePose, local: boolean, relative: boolean, origin: BonePose | null,
		offsets: number[]): number {
		return local
			? source.x + offsets[TransformConstraintData.X]
			: (offsets[TransformConstraintData.X] * source.a + offsets[TransformConstraintData.Y] * source.b + source.worldX) / skeleton.scaleX;
	}
}

export class ToX extends ToProperty {
	mix (pose: TransformConstraintPose): number {
		return pose.mixX;
	}

	apply (skeleton: Skeleton, bone: BonePose, value: number, mix: number, local: boolean, relative: boolean,
		additive: boolean): void {
		if (local)
			bone.x += (additive ? value : value - bone.x) * mix;
		else {
			if (!additive) value -= bone.worldX / skeleton.scaleX;
			bone.worldX += value * mix * skeleton.scaleX;
		}
	}
}

export class FromY extends FromProperty {
	value (skeleton: Skeleton, source: BonePose, local: boolean, relative: boolean, origin: BonePose | null,
		offsets: number[]): number {
		return local
			? source.y + offsets[TransformConstraintData.Y]
			: (offsets[TransformConstraintData.X] * source.c + offsets[TransformConstraintData.Y] * source.d + source.worldY) / skeleton.scaleY;
	}
}

export class ToY extends ToProperty {
	mix (pose: TransformConstraintPose): number {
		return pose.mixY;
	}

	apply (skeleton: Skeleton, bone: BonePose, value: number, mix: number, local: boolean, relative: boolean,
		additive: boolean): void {
		if (local)
			bone.y += (additive ? value : value - bone.y) * mix;
		else {
			if (!additive) value -= bone.worldY / skeleton.scaleY;
			bone.worldY += value * mix * skeleton.scaleY;
		}
	}
}

export class FromScaleX extends FromProperty {
	value (skeleton: Skeleton, source: BonePose, local: boolean, relative: boolean, origin: BonePose | null,
		offsets: number[]): number {
		if (local) return source.scaleX + offsets[TransformConstraintData.SCALEX];
		const a = source.a / skeleton.scaleX, c = source.c / skeleton.scaleY;
		return Math.sqrt(a * a + c * c) + offsets[TransformConstraintData.SCALEX];
	}
}

export class ToScaleX extends ToProperty {
	mix (pose: TransformConstraintPose): number {
		return pose.mixScaleX;
	}

	apply (skeleton: Skeleton, bone: BonePose, value: number, mix: number, local: boolean, relative: boolean,
		additive: boolean): void {
		if (local) {
			if (additive)
				bone.scaleX *= 1 + (value - 1) * mix;
			else if (bone.scaleX !== 0) //
				bone.scaleX += (value - bone.scaleX) * mix;
		} else if (additive) {
			const s = 1 + (value - 1) * mix;
			bone.a *= s;
			bone.c *= s;
		} else {
			const a = bone.a / skeleton.scaleX, c = bone.c / skeleton.scaleY;
			let s = Math.sqrt(a * a + c * c);
			if (s !== 0) {
				s = 1 + (value - s) * mix / s;
				bone.a *= s;
				bone.c *= s;
			}
		}
	}
}

export class FromScaleY extends FromProperty {
	value (skeleton: Skeleton, source: BonePose, local: boolean, relative: boolean, origin: BonePose | null,
		offsets: number[]): number {
		if (local) return source.scaleY + offsets[TransformConstraintData.SCALEY];
		const b = source.b / skeleton.scaleX, d = source.d / skeleton.scaleY;
		return Math.sqrt(b * b + d * d) + offsets[TransformConstraintData.SCALEY];
	}
}

export class ToScaleY extends ToProperty {
	mix (pose: TransformConstraintPose): number {
		return pose.mixScaleY;
	}

	apply (skeleton: Skeleton, bone: BonePose, value: number, mix: number, local: boolean, relative: boolean,
		additive: boolean): void {
		if (local) {
			if (additive)
				bone.scaleY *= 1 + (value - 1) * mix;
			else if (bone.scaleY !== 0) //
				bone.scaleY += (value - bone.scaleY) * mix;
		} else if (additive) {
			const s = 1 + (value - 1) * mix;
			bone.b *= s;
			bone.d *= s;
		} else {
			const b = bone.b / skeleton.scaleX, d = bone.d / skeleton.scaleY;
			let s = Math.sqrt(b * b + d * d);
			if (s !== 0) {
				s = 1 + (value - s) * mix / s;
				bone.b *= s;
				bone.d *= s;
			}
		}
	}
}

export class FromShearY extends FromProperty {
	value (skeleton: Skeleton, source: BonePose, local: boolean, relative: boolean, origin: BonePose | null,
		offsets: number[]): number {
		if (local) return source.shearY + offsets[TransformConstraintData.SHEARY];
		const ix = 1 / skeleton.scaleX, iy = 1 / skeleton.scaleY;
		return (Math.atan2(source.d * iy, source.b * ix) - Math.atan2(source.c * iy, source.a * ix)) * MathUtils.radDeg - 90 + offsets[TransformConstraintData.SHEARY];
	}
}

export class ToShearY extends ToProperty {
	mix (pose: TransformConstraintPose): number {
		return pose.mixShearY;
	}

	apply (skeleton: Skeleton, bone: BonePose, value: number, mix: number, local: boolean, relative: boolean,
		additive: boolean): void {
		if (local) {
			if (!additive) value -= bone.shearY;
			bone.shearY += value * mix;
		} else {
			const sx = skeleton.scaleX, sy = skeleton.scaleY, b = bone.b / sx, d = bone.d / sy, by = Math.atan2(d, b);
			value = (value + 90) * MathUtils.degRad;
			if (additive)
				value -= MathUtils.PI / 2;
			else {
				value -= by - Math.atan2(bone.c / sy, bone.a / sx);
				if (value > MathUtils.PI)
					value -= MathUtils.PI2;
				else if (value < -MathUtils.PI) //
					value += MathUtils.PI2;
			}
			value = by + value * mix;
			const s = Math.sqrt(b * b + d * d);
			bone.b = Math.cos(value) * s * sx;
			bone.d = Math.sin(value) * s * sy;
		}
	}
}

/** The distance from the relative bone, else the parent bone or skeleton origin. */
export class FromDistance extends FromProperty {
	value (skeleton: Skeleton, source: BonePose, local: boolean, relative: boolean, origin: BonePose | null,
		offsets: number[]): number {
		return TransformConstraintData.polar(skeleton, source, local, relative, origin, offsets, true);
	}
}

/** The distance from the relative bone, else the parent bone or skeleton origin, keeping the direction. */
export class ToDistance extends ToProperty {
	mix (pose: TransformConstraintPose): number {
		return pose.mixDistance;
	}

	apply (skeleton: Skeleton, bone: BonePose, value: number, mix: number, local: boolean, relative: boolean,
		additive: boolean): void {
		TransformConstraintData.applyPolar(skeleton, bone, value, local, relative, additive, mix, true);
	}
}

/** The direction in degrees from the relative bone, else the parent bone or skeleton origin. */
export class FromDirection extends FromProperty {
	value (skeleton: Skeleton, source: BonePose, local: boolean, relative: boolean, origin: BonePose | null,
		offsets: number[]): number {
		return TransformConstraintData.polar(skeleton, source, local, relative, origin, offsets, false);
	}

	wrap (local: boolean): boolean {
		return true;
	}
}

/** The direction in degrees from the relative bone, else the parent bone or skeleton origin, keeping the distance. */
export class ToDirection extends ToProperty {
	mix (pose: TransformConstraintPose): number {
		return pose.mixDirection;
	}

	apply (skeleton: Skeleton, bone: BonePose, value: number, mix: number, local: boolean, relative: boolean,
		additive: boolean): void {
		TransformConstraintData.applyPolar(skeleton, bone, value, local, relative, additive, mix, false);
	}
}
