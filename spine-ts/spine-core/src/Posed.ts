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
import type { PosedData } from "./PosedData.js";
import type { Skeleton } from "./Skeleton.js";

/** The base class for an object with a number of poses:
 * - {@link data}: The setup pose.
 * - {@link pose}: The unconstrained pose. Set by animations and application code.
 * - {@link appliedPose}: The pose to use for rendering. Possibly modified by constraints.
 */
export abstract class Posed<
	D extends PosedData<P>,
	P extends Pose<P>> {

	/** The constraint's setup pose data. */
	readonly data: D;
	readonly pose: P;
	readonly constrainedPose: P;
	appliedPose: P;

	constructor (data: D, pose: P, constrainedPose: P) {
		if (data == null) throw new Error("data cannot be null.");
		this.data = data;
		this.pose = pose;
		this.constrainedPose = constrainedPose;
		this.appliedPose = pose;
	}

	/** Sets the unconstrained pose to the setup pose. */
	public setupPose (): void {
		this.pose.set(this.data.setupPose);
	}

	/** The setup pose data. May be shared with multiple instances. */
	public getData (): D {
		return this.data;
	}

	/** The unconstrained pose for this object, set by animations and application code. */
	public getPose (): P {
		return this.pose;
	}

	/** The pose to use for rendering. If no constraints modified this pose during the last {@link Skeleton.updateWorldTransform},
	 * this is the same as {@link pose}. Otherwise it is a copy of {@link pose} modified by constraints. Which pose is applied can
	 * change each time the world transform is updated, so the applied pose should not be kept across updates. */
	public getAppliedPose (): P {
		return this.appliedPose;
	}

	/** Sets the applied pose to the unconstrained pose.
	 * @internal */
	unconstrained () {
		this.appliedPose = this.pose;
	}

	/** Returns the constrained pose for a constraint to modify. The first time this is called after
	 * {@link Skeleton.updateWorldTransform}, the unconstrained pose is copied to the constrained pose, which becomes the applied
	 * pose.
	 * @internal */
	constrain (skeleton: Skeleton): P {
		if (this.appliedPose === this.pose) {
			this.resetConstrained(skeleton);
			this.appliedPose = this.constrainedPose;
			skeleton.constrained.push(this);
		}
		return this.constrainedPose;
	}

	/** Copies the unconstrained pose to the constrained pose.
	 * @internal */
	resetConstrained (skeleton: Skeleton) {
		this.constrainedPose.set(this.pose);
	}

}
