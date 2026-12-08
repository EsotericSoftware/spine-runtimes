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

import { PathAttachment } from "./attachments/PathAttachment.js";
import type { Bone } from "./Bone.js";
import { BonePose } from "./BonePose.js";
import { Constraint } from "./Constraint.js";
import { type PathConstraintData, PositionMode, RotateMode, SpacingMode } from "./PathConstraintData.js";
import { PathConstraintPose } from "./PathConstraintPose.js";
import type { Physics } from "./Physics.js";
import type { Skeleton } from "./Skeleton.js";
import type { Slot } from "./Slot.js";
import { MathUtils, Utils } from "./Utils.js";

/** Adjusts the rotation, translation, and scale of the constrained bones so they follow a {@link PathAttachment}.
 *
 * See [Path constraints](https://esotericsoftware.com/spine-path-constraints) in the Spine User Guide. */
export class PathConstraint extends Constraint<PathConstraint, PathConstraintData, PathConstraintPose> {
	static NONE = -1; static BEFORE = -2; static AFTER = -3;

	/** The bones that will be modified by this path constraint. */
	readonly bones: Array<Bone>;

	/** The slot whose path attachment will be used to constrained the bones. */
	slot: Slot;

	spaces = [] as number[]; positions = [] as number[];
	world = [] as number[]; curves = [] as number[]; lengths = [] as number[];
	segments = [0, 0, 0, 0, 0, 0, 0, 0, 0, 0];

	constructor (data: PathConstraintData, skeleton: Skeleton) {
		super(data, new PathConstraintPose(), new PathConstraintPose());
		if (!skeleton) throw new Error("skeleton cannot be null.");

		this.bones = [] as Bone[];
		const dataBones = data.bones;
		for (let i = 0, n = dataBones.length; i < n; i++)
			this.bones.push(skeleton.bones[dataBones[i].index]);

		this.slot = skeleton.slots[data.slot.index];
	}

	public copy (skeleton: Skeleton) {
		var copy = new PathConstraint(this.data, skeleton);
		copy.pose.set(this.pose);
		return copy;
	}

	/** Applies the constraint to the constrained bones. */
	apply (skeleton: Skeleton, physics: Physics) {
		const slot = this.slot;
		const attachment = slot.appliedPose.attachment;
		if (!(attachment instanceof PathAttachment)) return;

		const p = this.appliedPose;
		const mixRotate = p.mixRotate, mixX = p.mixX, mixY = p.mixY;
		if (mixRotate === 0 && mixX === 0 && mixY === 0) return;

		if (attachment.unweightedVertexCount > 0) slot.bone.appliedPose.validateWorldTransform(skeleton);
		const pathBones = attachment.influenceBones;
		if (pathBones != null) {
			const skeletonBones = skeleton.bones;
			for (let i = 0, n = pathBones.length; i < n; i++)
				skeletonBones[pathBones[i]].appliedPose.validateWorldTransform(skeleton);
		}

		const bones = this.bones;
		const boneCount = bones.length;
		for (let i = 0; i < boneCount; i++)
			bones[i].constrain(skeleton).validateWorldTransform(skeleton);

		const data = this.data;
		const tangents = data.rotateMode === RotateMode.Tangent, scale = data.rotateMode === RotateMode.ChainScale;
		const spacesCount = tangents ? boneCount : boneCount + 1;
		const spaces = Utils.setArraySize(this.spaces, spacesCount), lengths: Array<number> = scale ? this.lengths = Utils.setArraySize(this.lengths, boneCount) : [];
		const spacing = p.spacing;

		switch (data.spacingMode) {
			case SpacingMode.Percent:
				if (scale) {
					for (let i = 0, n = spacesCount - 1; i < n; i++) {
						const bone = bones[i].appliedPose;
						const setupLength = bone.bone.data.length;
						const x = setupLength * bone.a, y = setupLength * bone.c;
						lengths[i] = Math.sqrt(x * x + y * y);
					}
				}
				Utils.arrayFill(spaces, 1, spacesCount, spacing);
				break;
			case SpacingMode.Proportional: {
				let sum = 0;
				for (let i = 0, n = spacesCount - 1; i < n;) {
					const bone = bones[i].appliedPose;
					const setupLength = bone.bone.data.length;
					if (setupLength < MathUtils.epsilon) {
						if (scale) lengths[i] = 0;
						spaces[++i] = spacing;
					} else {
						const x = setupLength * bone.a, y = setupLength * bone.c;
						const length = Math.sqrt(x * x + y * y);
						if (scale) lengths[i] = length;
						spaces[++i] = length;
						sum += length;
					}
				}
				if (sum > 0) {
					sum = spacesCount / sum * spacing;
					for (let i = 1; i < spacesCount; i++)
						spaces[i] *= sum;
				}
				break;
			}
			default: {
				const lengthSpacing = data.spacingMode === SpacingMode.Length;
				for (let i = 0, n = spacesCount - 1; i < n;) {
					const bone = bones[i].appliedPose;
					const setupLength = bone.bone.data.length;
					if (setupLength < MathUtils.epsilon) {
						if (scale) lengths[i] = 0;
						spaces[++i] = spacing;
					} else {
						const x = setupLength * bone.a, y = setupLength * bone.c;
						const length = Math.sqrt(x * x + y * y);
						if (scale) lengths[i] = length;
						spaces[++i] = (lengthSpacing ? Math.max(0, setupLength + spacing) : spacing) * length / setupLength;
					}
				}
			}
		}

		const positions = this.computeWorldPositions(skeleton, attachment, spacesCount, tangents);
		let boneX = positions[0], boneY = positions[1], offsetRotation = data.offsetRotation;
		let tip = false;
		if (offsetRotation === 0)
			tip = data.rotateMode === RotateMode.Chain;
		else {
			tip = false;
			const bone = slot.bone.appliedPose;
			bone.validateWorldTransform(skeleton);
			offsetRotation *= bone.a * bone.d - bone.b * bone.c > 0 ? MathUtils.degRad : -MathUtils.degRad;
		}
		BonePose.modifyWorld(skeleton, bones, boneCount);
		for (let i = 0, ip = 3; i < boneCount; i++, ip += 3) {
			const bone = bones[i].appliedPose;
			bone.worldX += (boneX - bone.worldX) * mixX;
			bone.worldY += (boneY - bone.worldY) * mixY;
			const x = positions[ip], y = positions[ip + 1], dx = x - boneX, dy = y - boneY;
			if (scale) {
				const length = lengths[i];
				if (length >= MathUtils.epsilon) {
					const s = (Math.sqrt(dx * dx + dy * dy) / length - 1) * mixRotate + 1;
					bone.a *= s;
					bone.c *= s;
				}
			}
			boneX = x;
			boneY = y;
			if (mixRotate > 0) {
				let a = bone.a, b = bone.b, c = bone.c, d = bone.d, r = 0, cos = 0, sin = 0;
				if (tangents)
					r = positions[ip - 1];
				else if (spaces[i + 1] < MathUtils.epsilon)
					r = positions[ip + 2];
				else
					r = Math.atan2(dy, dx);
				r -= Math.atan2(c, a);
				if (tip) {
					cos = Math.cos(r);
					sin = Math.sin(r);
					const length = bone.bone.data.length;
					boneX += (length * (cos * a - sin * c) - dx) * mixRotate;
					boneY += (length * (sin * a + cos * c) - dy) * mixRotate;
				} else {
					r += offsetRotation;
				}
				if (r > MathUtils.PI)
					r -= MathUtils.PI2;
				else if (r < -MathUtils.PI) //
					r += MathUtils.PI2;
				r *= mixRotate;
				cos = Math.cos(r);
				sin = Math.sin(r);
				bone.a = cos * a - sin * c;
				bone.b = cos * b - sin * d;
				bone.c = sin * a + cos * c;
				bone.d = sin * b + cos * d;
			}
		}
		BonePose.validateParents(skeleton, bones, boneCount);
	}

	computeWorldPositions (skeleton: Skeleton, path: PathAttachment, spacesCount: number, tangents: boolean) {
		const slot = this.slot;
		let position = this.appliedPose.position;
		let spaces = this.spaces, output = Utils.setArraySize(this.positions, spacesCount * 3 + 2), world: Array<number> = this.world;
		const closed = path.closed;
		let verticesLength = path.worldVerticesLength, curveCount = verticesLength / 6, prevCurve = PathConstraint.NONE;

		if (!path.constantSpeed) {
			const lengths = path.lengths;
			curveCount -= closed ? 1 : 2;
			const pathLength = lengths[curveCount];
			if (this.data.positionMode === PositionMode.Percent) position *= pathLength;

			let multiplier: number;
			switch (this.data.spacingMode) {
				case SpacingMode.Percent: multiplier = pathLength; break;
				case SpacingMode.Proportional: multiplier = pathLength / spacesCount; break;
				default: multiplier = 1;
			}

			world = Utils.setArraySize(this.world, 8);
			for (let i = 0, o = 0, curve = 0; i < spacesCount; i++, o += 3) {
				const space = spaces[i] * multiplier;
				position += space;
				let p = position;

				if (closed) {
					p %= pathLength;
					if (p < 0) p += pathLength;
					curve = 0;
				} else if (p < 0) {
					if (prevCurve !== PathConstraint.BEFORE) {
						prevCurve = PathConstraint.BEFORE;
						path.computeWorldVertices(skeleton, slot, 2, 4, world, 0);
					}
					this.addBeforePosition(p, world, 0, output, o);
					continue;
				} else if (p > pathLength) {
					if (prevCurve !== PathConstraint.AFTER) {
						prevCurve = PathConstraint.AFTER;
						path.computeWorldVertices(skeleton, slot, verticesLength - 6, 4, world, 0);
					}
					this.addAfterPosition(p - pathLength, world, 0, output, o);
					continue;
				}

				// Determine curve containing position.
				for (; ; curve++) {
					const length = lengths[curve];
					if (p > length) continue;
					if (curve === 0)
						p /= length;
					else {
						const prev = lengths[curve - 1];
						p = (p - prev) / (length - prev);
					}
					break;
				}
				if (curve !== prevCurve) {
					prevCurve = curve;
					if (closed && curve === curveCount) {
						path.computeWorldVertices(skeleton, slot, verticesLength - 4, 4, world, 0);
						path.computeWorldVertices(skeleton, slot, 0, 4, world, 4);
					} else
						path.computeWorldVertices(skeleton, slot, curve * 6 + 2, 8, world, 0);
				}
				this.addCurvePosition(p, world[0], world[1], world[2], world[3], world[4], world[5], world[6], world[7], output, o,
					tangents || (i > 0 && space < MathUtils.epsilon));
			}
			return output;
		}

		// World vertices.
		if (closed) {
			verticesLength += 2;
			world = Utils.setArraySize(this.world, verticesLength);
			path.computeWorldVertices(skeleton, slot, 2, verticesLength - 4, world, 0);
			path.computeWorldVertices(skeleton, slot, 0, 2, world, verticesLength - 4);
			world[verticesLength - 2] = world[0];
			world[verticesLength - 1] = world[1];
		} else {
			curveCount--;
			verticesLength -= 4;
			world = Utils.setArraySize(this.world, verticesLength);
			path.computeWorldVertices(skeleton, slot, 2, verticesLength, world, 0);
		}

		// Curve lengths.
		const curves = Utils.setArraySize(this.curves, curveCount);
		let pathLength = 0;
		let x1 = world[0], y1 = world[1], cx1 = 0, cy1 = 0, cx2 = 0, cy2 = 0, x2 = 0, y2 = 0;
		let tmpx = 0, tmpy = 0, dddfx = 0, dddfy = 0, ddfx = 0, ddfy = 0, dfx = 0, dfy = 0;
		for (let i = 0, w = 2; i < curveCount; i++, w += 6) {
			cx1 = world[w];
			cy1 = world[w + 1];
			cx2 = world[w + 2];
			cy2 = world[w + 3];
			x2 = world[w + 4];
			y2 = world[w + 5];
			tmpx = (x1 - cx1 * 2 + cx2) * 0.1875;
			tmpy = (y1 - cy1 * 2 + cy2) * 0.1875;
			dddfx = ((cx1 - cx2) * 3 - x1 + x2) * 0.09375;
			dddfy = ((cy1 - cy2) * 3 - y1 + y2) * 0.09375;
			ddfx = tmpx * 2 + dddfx;
			ddfy = tmpy * 2 + dddfy;
			dfx = (cx1 - x1) * 0.75 + tmpx + dddfx * 0.16666667;
			dfy = (cy1 - y1) * 0.75 + tmpy + dddfy * 0.16666667;
			pathLength += Math.sqrt(dfx * dfx + dfy * dfy);
			dfx += ddfx;
			dfy += ddfy;
			ddfx += dddfx;
			ddfy += dddfy;
			pathLength += Math.sqrt(dfx * dfx + dfy * dfy);
			dfx += ddfx;
			dfy += ddfy;
			pathLength += Math.sqrt(dfx * dfx + dfy * dfy);
			dfx += ddfx + dddfx;
			dfy += ddfy + dddfy;
			pathLength += Math.sqrt(dfx * dfx + dfy * dfy);
			curves[i] = pathLength;
			x1 = x2;
			y1 = y2;
		}

		if (this.data.positionMode === PositionMode.Percent) position *= pathLength;

		let multiplier: number;
		switch (this.data.spacingMode) {
			case SpacingMode.Percent: multiplier = pathLength; break;
			case SpacingMode.Proportional: multiplier = pathLength / spacesCount; break;
			default: multiplier = 1;
		}

		const segments = this.segments;
		let curveLength = 0;
		for (let i = 0, o = 0, curve = 0, segment = 0; i < spacesCount; i++, o += 3) {
			const space = spaces[i] * multiplier;
			position += space;
			let p = position;

			if (closed) {
				p %= pathLength;
				if (p < 0) p += pathLength;
				curve = 0;
				segment = 0;
			} else if (p < 0) {
				this.addBeforePosition(p, world, 0, output, o);
				continue;
			} else if (p > pathLength) {
				this.addAfterPosition(p - pathLength, world, verticesLength - 4, output, o);
				continue;
			}

			// Determine curve containing position.
			for (; ; curve++) {
				const length = curves[curve];
				if (p > length) continue;
				if (curve === 0)
					p /= length;
				else {
					const prev = curves[curve - 1];
					p = (p - prev) / (length - prev);
				}
				break;
			}

			// Curve segment lengths.
			if (curve !== prevCurve) {
				prevCurve = curve;
				let ii = curve * 6;
				x1 = world[ii];
				y1 = world[ii + 1];
				cx1 = world[ii + 2];
				cy1 = world[ii + 3];
				cx2 = world[ii + 4];
				cy2 = world[ii + 5];
				x2 = world[ii + 6];
				y2 = world[ii + 7];
				tmpx = (x1 - cx1 * 2 + cx2) * 0.03;
				tmpy = (y1 - cy1 * 2 + cy2) * 0.03;
				dddfx = ((cx1 - cx2) * 3 - x1 + x2) * 0.006;
				dddfy = ((cy1 - cy2) * 3 - y1 + y2) * 0.006;
				ddfx = tmpx * 2 + dddfx;
				ddfy = tmpy * 2 + dddfy;
				dfx = (cx1 - x1) * 0.3 + tmpx + dddfx * 0.16666667;
				dfy = (cy1 - y1) * 0.3 + tmpy + dddfy * 0.16666667;
				curveLength = Math.sqrt(dfx * dfx + dfy * dfy);
				segments[0] = curveLength;
				for (ii = 1; ii < 8; ii++) {
					dfx += ddfx;
					dfy += ddfy;
					ddfx += dddfx;
					ddfy += dddfy;
					curveLength += Math.sqrt(dfx * dfx + dfy * dfy);
					segments[ii] = curveLength;
				}
				dfx += ddfx;
				dfy += ddfy;
				curveLength += Math.sqrt(dfx * dfx + dfy * dfy);
				segments[8] = curveLength;
				dfx += ddfx + dddfx;
				dfy += ddfy + dddfy;
				curveLength += Math.sqrt(dfx * dfx + dfy * dfy);
				segments[9] = curveLength;
				segment = 0;
			}

			// Weight by segment length.
			p *= curveLength;
			for (; ; segment++) {
				const length = segments[segment];
				if (p > length) continue;
				if (segment === 0)
					p /= length;
				else {
					const prev = segments[segment - 1];
					p = segment + (p - prev) / (length - prev);
				}
				break;
			}
			this.addCurvePosition(p * 0.1, x1, y1, cx1, cy1, cx2, cy2, x2, y2, output, o, tangents || (i > 0 && space < MathUtils.epsilon));
		}
		return output;
	}

	addBeforePosition (p: number, temp: Array<number>, i: number, output: Array<number>, o: number) {
		const x1 = temp[i], y1 = temp[i + 1], dx = temp[i + 2] - x1, dy = temp[i + 3] - y1, r = Math.atan2(dy, dx);
		output[o] = x1 + p * Math.cos(r);
		output[o + 1] = y1 + p * Math.sin(r);
		output[o + 2] = r;
	}

	addAfterPosition (p: number, temp: Array<number>, i: number, output: Array<number>, o: number) {
		const x1 = temp[i + 2], y1 = temp[i + 3], dx = x1 - temp[i], dy = y1 - temp[i + 1], r = Math.atan2(dy, dx);
		output[o] = x1 + p * Math.cos(r);
		output[o + 1] = y1 + p * Math.sin(r);
		output[o + 2] = r;
	}

	addCurvePosition (p: number, x1: number, y1: number, cx1: number, cy1: number, cx2: number, cy2: number, x2: number, y2: number,
		output: Array<number>, o: number, tangents: boolean) {
		if (p < MathUtils.epsilon || Number.isNaN(p)) {
			output[o] = x1;
			output[o + 1] = y1;
			output[o + 2] = Math.atan2(cy1 - y1, cx1 - x1);
			return;
		}
		const tt = p * p, ttt = tt * p, u = 1 - p, uu = u * u, uuu = uu * u;
		const ut = u * p, ut3 = ut * 3, uut3 = u * ut3, utt3 = ut3 * p;
		const x = x1 * uuu + cx1 * uut3 + cx2 * utt3 + x2 * ttt, y = y1 * uuu + cy1 * uut3 + cy2 * utt3 + y2 * ttt;
		output[o] = x;
		output[o + 1] = y;
		if (tangents) {
			if (p < 0.001)
				output[o + 2] = Math.atan2(cy1 - y1, cx1 - x1);
			else
				output[o + 2] = Math.atan2(y - (y1 * uu + cy1 * ut * 2 + cy2 * tt), x - (x1 * uu + cx1 * ut * 2 + cx2 * tt));
		}
	}

	isSourceActive () {
		return this.slot.bone.active;
	}
}
