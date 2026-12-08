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
import { ConstraintData } from "./ConstraintData.js";
import { RangeConstraint } from "./RangeConstraint.js";
import { RangeConstraintPose } from "./RangeConstraintPose.js";
import type { Skeleton } from "./Skeleton.js";
import {
	FromDirection, FromDistance, type FromProperty, FromRotate, FromScaleX, FromScaleY, FromShearY, FromX, FromY, ToDirection,
	ToDistance, type ToProperty, ToRotate, ToScaleX, ToScaleY, ToShearY, ToX, ToY,
} from "./TransformConstraintData.js";

/** Stores the setup pose for a {@link RangeConstraint}. */
export class RangeConstraintData extends ConstraintData<RangeConstraint, RangeConstraintPose> {
	/** The bones that will be limited by this range constraint. */
	readonly bones: BoneData[] = [];

	/** When set, the constrained bones are limited relative to this bone, see {@link local}. Otherwise distance and direction
	 * are relative to each constrained bone's parent. */
	relative: BoneData | null = null;

	/** Limits the constrained bones' local transforms instead of their world transforms. When {@link relative} is set, rotation,
	 * scale, and shear are limited in the relative bone's coordinate system, and this limits the position in it instead of along
	 * world axes from the relative bone. */
	local = false;

	/** The limited properties. Each has a minimum and maximum in the {@link RangeConstraintPose.limits | pose}. */
	readonly properties: RangeProperty[] = [];

	constructor (name: string) {
		super(name, new RangeConstraintPose());
	}

	public create (skeleton: Skeleton) {
		return new RangeConstraint(this, skeleton);
	}
}

/** A bone property limited by a {@link RangeConstraint}. */
export class RangeProperty {
	static readonly rotate = new RangeProperty("rotate", new FromRotate(), new ToRotate());
	static readonly x = new RangeProperty("x", new FromX(), new ToX());
	static readonly y = new RangeProperty("y", new FromY(), new ToY());
	static readonly scaleX = new RangeProperty("scaleX", new FromScaleX(), new ToScaleX());
	static readonly scaleY = new RangeProperty("scaleY", new FromScaleY(), new ToScaleY());
	static readonly shearY = new RangeProperty("shearY", new FromShearY(), new ToShearY());
	static readonly distance = new RangeProperty("distance", new FromDistance(), new ToDistance());
	static readonly direction = new RangeProperty("direction", new FromDirection(), new ToDirection());

	static readonly values: RangeProperty[] = [RangeProperty.rotate, RangeProperty.x, RangeProperty.y, RangeProperty.scaleX,
	RangeProperty.scaleY, RangeProperty.shearY, RangeProperty.distance, RangeProperty.direction];

	readonly name: string;

	/** @internal */
	readonly from: FromProperty;

	/** @internal */
	readonly to: ToProperty;

	private constructor (name: string, from: FromProperty, to: ToProperty) {
		this.name = name;
		this.from = from;
		this.to = to;
	}

	/** True when the value is an angle that is wrapped to within 180 degrees of the middle of the range. Local rotation is not
	 * wrapped, so the limits apply to the keyed value. */
	wrap (local: boolean): boolean {
		if (this === RangeProperty.rotate) return !local;
		return this === RangeProperty.direction;
	}
}
