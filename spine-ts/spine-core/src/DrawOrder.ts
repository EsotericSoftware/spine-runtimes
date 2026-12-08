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

import type { Posed } from "./Posed.js";
import type { Skeleton } from "./Skeleton.js";
import type { Slot } from "./Slot.js";
import { Utils } from "./Utils.js";

/** Stores the skeleton's draw order, which is the order that each slot's attachment is rendered. */
export class DrawOrder {
	readonly _setupPose: Slot[];

	/** The unconstrained draw order, set by animations and application code. */
	readonly pose: Slot[];
	readonly constrainedPose: Slot[];

	/** The draw order for rendering. If no constraints modified the draw order during the last
	 * {@link Skeleton.updateWorldTransform}, this is the same as {@link pose}. Otherwise it is a copy of {@link pose} modified by
	 * constraints. Should not be kept across updates. */
	appliedPose: Slot[];

	constructor (setupPose: Slot[]) {
		this._setupPose = setupPose;
		this.pose = [...setupPose];
		this.constrainedPose = [];
		this.appliedPose = this.pose;
	}

	/** Sets the unconstrained draw order to the setup pose order. */
	setupPose () {
		this.pose.length = this._setupPose.length;
		Utils.arrayCopy(this._setupPose, 0, this.pose, 0, this._setupPose.length);
	}

	/** See {@link Posed.unconstrained}.
	 * @internal */
	unconstrained () {
		this.appliedPose = this.pose;
	}

	/** See {@link Posed.constrain}.
	 * @param copy False when all values will be replaced, so the unconstrained pose is not copied.
	 * @internal */
	constrain (copy: boolean): Slot[] {
		if (this.appliedPose === this.pose) {
			this.constrainedPose.length = this.pose.length;
			if (copy) Utils.arrayCopy(this.pose, 0, this.constrainedPose, 0, this.pose.length);
			this.appliedPose = this.constrainedPose;
		}
		return this.constrainedPose;
	}
}
