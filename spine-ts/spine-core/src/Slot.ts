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

	attachmentState: number = 0;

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

	/** Copy constructor. */
	public copy (slot: Slot, bone: Bone, skeleton: Skeleton) {
		const copy = new Slot(slot.data, this.skeleton);
		if (this.data.setupPose.darkColor != null) {
			copy.pose.darkColor = new Color();
			copy.constrainedPose.darkColor = new Color();
		}
		copy.pose.set(slot.pose);
		return copy;
	}

	setupPose () {
		this.pose.color.setFromColor(this.data.setupPose.color);
		// biome-ignore lint/style/noNonNullAssertion: reference runtime
		if (this.pose.darkColor) this.pose.darkColor.setFromColor(this.data.setupPose.darkColor!);
		this.pose.sequenceIndex = this.data.setupPose.sequenceIndex;
		if (!this.data.attachmentName)
			this.pose.setAttachment(null);
		else {
			this.pose.attachment = null;
			this.pose.setAttachment(this.skeleton.getAttachment(this.data.index, this.data.attachmentName));
		}
	}
}
