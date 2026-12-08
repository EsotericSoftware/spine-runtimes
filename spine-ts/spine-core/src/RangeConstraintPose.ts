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

import type { Pose } from "./Pose.js";
import type { RangeConstraintData } from "./RangeConstraintData.js";
import type { MathUtils } from "./Utils.js";

/** Stores a pose for a range constraint. */
export class RangeConstraintPose implements Pose<RangeConstraintPose> {
	/** A percentage (unbounded) that controls the mix between the constrained and unconstrained poses. */
	mix = 0;

	/** A percentage (0-1) of half of each property's range, the distance from the minimum or maximum where the value begins to
	 * slow. The limit is reached when the value is this distance past it. At 1 the value slows across the whole range. See
	 * {@link MathUtils.softClamp}. */
	softness = 0;

	private _limits: number[] = [];

	public set (pose: RangeConstraintPose) {
		this.mix = pose.mix;
		this.softness = pose.softness;
		const n = pose._limits.length;
		if (this._limits.length !== n) this._limits = new Array<number>(n);
		for (let i = 0; i < n; i++)
			this._limits[i] = pose._limits[i];
	}

	/** The minimum and maximum for each of the {@link RangeConstraintData.properties | properties}. */
	get limits (): number[] {
		return this._limits;
	}

	set limits (limits: number[]) {
		if (limits == null) throw new Error("limits cannot be null.");
		this._limits = limits;
	}

	/** The minimum value for the property at the specified index. */
	getMin (property: number): number {
		return this._limits[property << 1];
	}

	setMin (property: number, min: number) {
		this._limits[property << 1] = min;
	}

	/** The maximum value for the property at the specified index. */
	getMax (property: number): number {
		return this._limits[(property << 1) + 1];
	}

	setMax (property: number, max: number) {
		this._limits[(property << 1) + 1] = max;
	}
}
