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

import type { GroupData } from "../GroupData.js";
import type { Skeleton } from "../Skeleton.js";
import type { Slot } from "../Slot.js";
import type { SlotPose } from "../SlotPose.js";
import type { NumberArrayLike } from "../Utils.js";

/** The base class for all attachments. Multiple {@link Skeleton} instances, slots, or skins can use the same attachments. */
export abstract class Attachment {
	private static nextID = 0;
	private static readonly empty: number[] = [];

	/** A unique ID for this attachment. */
	readonly id = Attachment.nextID++;

	/** The attachment's name. */
	name: string;

	/** Ordered group memberships, outer to inner. Null means the attachment inherits its slot's groups. */
	groups: GroupData[] | null = null;

	/** Timelines for the timeline attachment are also applied to this attachment.
	 * @return May be null if no attachment-specific timelines should be applied. */
	timelineAttachment?: Attachment;

	/** Slots that can have attachments whose {@link timelineAttachment} is this attachment. */
	timelineSlots: number[] = Attachment.empty;

	constructor (name: string) {
		if (!name) throw new Error("name cannot be null.");
		this.name = name;
		this.timelineAttachment = this;
	}

	/** Copies the {@link groups} (a new list), {@link timelineAttachment}, and
	 * {@link timelineSlots}. Does not copy {@link id} (generated) or {@link name} (set on construction). */
	protected copyAttachmentTo (attachment: Attachment) {
		attachment.groups = this.groups == null ? null : [...this.groups];
		attachment.timelineAttachment = this.timelineAttachment;
		attachment.timelineSlots = this.timelineSlots;
	}

	abstract copy (): Attachment;

	/** Returns true if the {@code slotIndex} or any {@link timelineSlots} have an attachment whose {@link timelineAttachment} is
	 * this attachment.
	 * @param slots The {@link Skeleton.slots}.
	 * @param slotIndex The timeline's primary slot index.
	 * @param constrained True to check the {@link Slot.appliedPose applied pose}, else the {@link Slot.pose pose}. */
	public isTimelineActive (slots: Slot[], slotIndex: number, constrained: boolean): boolean {
		let slot = slots[slotIndex];
		if (slot.bone.isActive()) {
			const other = (constrained ? slot.getAppliedPose() : slot.getPose()).getAttachment();
			if (other != null && other.timelineAttachment === this) return true;
		}
		for (let i = 0, n = this.timelineSlots.length; i < n; i++) {
			slot = slots[this.timelineSlots[i]];
			if (!slot.bone.isActive()) continue;
			const other = (constrained ? slot.getAppliedPose() : slot.getPose()).getAttachment();
			if (other != null && other.timelineAttachment === this) return true;
		}
		return false;
	}

	/** The setup values of the attachment's keyable properties, which {@link SlotPose.block} aliases until a slot value is
	 * written, or null if the attachment has none. */
	getSetupBlock (): NumberArrayLike | null {
		return null;
	}
}
