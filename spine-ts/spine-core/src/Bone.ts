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
import { BonePose } from "./BonePose.js";
import { PosedActive } from "./PosedActive.js";
import type { Skeleton } from "./Skeleton.js";

/** A node in a skeleton's hierarchy with a transform that affects its children and their attachments. A bone has a number of
 * poses:
 * - {@link data}: The setup pose.
 * - {@link pose}: The unconstrained local pose. Set by animations and application code.
 * - {@link appliedPose}: The local pose to use for rendering. Possibly modified by constraints.
 * - World transform: the local pose combined with the parent world transform. Computed on a pose by
 * {@link BonePose.updateWorldTransform} and {@link Skeleton.updateWorldTransform}.
 */
export class Bone extends PosedActive<BoneData, BonePose> {
	/** The parent bone, or null if this is the root bone. */
	parent: Bone | null = null;

	/** The immediate children of this bone. */
	children = [] as Bone[];

	constructor (data: BoneData, parent: Bone | null) {
		super(data, new BonePose(), new BonePose());
		this.parent = parent;
		this.appliedPose.bone = this;
		this.constrainedPose.bone = this;
	}

	/** @internal */
	resetConstrained (skeleton: Skeleton) {
		const pose = this.pose, constrained = this.constrainedPose;
		constrained.set(pose);
		// Copy world transform so the constrained pose can replace the unconstrained pose mid-update.
		if (pose.world === skeleton._update) {
			constrained.a = pose.a;
			constrained.b = pose.b;
			constrained.c = pose.c;
			constrained.d = pose.d;
			constrained.worldX = pose.worldX;
			constrained.worldY = pose.worldY;
			constrained.world = pose.world;
		}
	}

	/** Returns the constrained pose after calling {@link BonePose.modifyLocal}.
	 * @internal */
	modifyLocal (skeleton: Skeleton): BonePose {
		const pose = this.constrain(skeleton);
		pose.modifyLocal(skeleton);
		return pose;
	}

	/** Copy constructor. Does not copy the {@link children} bones. */
	copy (parent: Bone | null): Bone {
		const copy = new Bone(this.data, parent);
		copy.pose.set(this.pose);
		return copy;
	}

}
