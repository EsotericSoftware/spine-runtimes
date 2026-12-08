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

import type { Attachment } from "./attachments/Attachment.js";
import { BlendMode } from "./BlendMode.js";
import type { Bone } from "./Bone.js";
import { Posed } from "./Posed.js";
import type { Skeleton } from "./Skeleton.js";
import type { SlotData } from "./SlotData.js";
import { SlotPose } from "./SlotPose.js";
import { Color } from "./Utils.js";

/** Organizes attachments for {@link Skeleton.drawOrder} purposes and provide a place to store state for an attachment.
 *
 * State cannot be stored in an attachment itself because attachments are stateless and may be shared across multiple
 * skeletons. */
export class Slot extends Posed<SlotData, SlotPose> {
	readonly skeleton: Skeleton;

	/** The bone this slot belongs to. */
	readonly bone: Bone;

	attachmentVersion: number = 0;

	constructor (data: SlotData, skeleton: Skeleton) {
		super(data, new SlotPose(), new SlotPose());
		if (!skeleton) throw new Error("skeleton cannot be null.");
		this.skeleton = skeleton;
		this.bone = skeleton.bones[data.boneData.index];
		if (data.setupPose.darkColor != null) {
			this.pose.darkColor = new Color();
			this.constrainedPose.darkColor = new Color();
		}
		this.setupPose();
	}

	/** Returns a slot for the specified skeleton and bone with this slot's pose. */
	public copy (bone: Bone, skeleton: Skeleton): Slot {
		if (bone == null) throw new Error("bone cannot be null.");
		if (skeleton == null) throw new Error("skeleton cannot be null.");
		// The constructor allocates the dark colors and sets the setup pose, which the pose copy then replaces.
		const copy = new Slot(this.data, skeleton);
		(copy as { bone: Bone }).bone = bone;
		copy.pose.set(this.pose);
		return copy;
	}

	/** True if the slot's attachment isn't drawn because the applied blend mode of the slot, or of a group the attachment is in,
	 * is {@link BlendMode.Hidden}. The groups are the attachment's {@link Attachment.groups | own}, else the
	 * {@link SlotData.groups | slot's}. */
	isHidden (): boolean {
		const pose = this.appliedPose;
		if (pose.blendMode === BlendMode.Hidden) return true;
		let groups = pose.attachment != null ? pose.attachment.groups : null;
		if (groups == null) groups = this.data.groups;
		const skeletonGroups = this.skeleton.groups;
		for (let i = 0, n = groups.length; i < n; i++)
			if (skeletonGroups[groups[i].index].appliedPose.blendMode === BlendMode.Hidden) return true;
		return false;
	}

	/** @internal */
	resetConstrained (skeleton: Skeleton) {
		this.constrainedPose.set(this.pose, false);
	}

	setupPose () {
		this.pose.color.setFromColor(this.data.setupPose.color);
		// biome-ignore lint/style/noNonNullAssertion: reference runtime
		if (this.pose.darkColor) this.pose.darkColor.setFromColor(this.data.setupPose.darkColor!);
		this.pose.sequenceIndex = this.data.setupPose.sequenceIndex;
		this.pose.setBlend(this.data.setupPose);
		if (!this.data.attachmentName)
			this.pose.setAttachment(null);
		else {
			this.pose.attachment = null;
			this.pose.setAttachment(this.skeleton.getAttachment(this.data.index, this.data.attachmentName));
		}
	}
}
