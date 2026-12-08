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
import { MeshAttachment } from "./attachments/MeshAttachment.js";
import type { BoneData } from "./BoneData.js";
import type { ConstraintData } from "./ConstraintData.js";
import type { Skeleton } from "./Skeleton.js";
import type { SkeletonData } from "./SkeletonData.js";
import { Color } from "./Utils.js";

/** Stores an entry in the skin consisting of the slot index and placeholder name. */
export class SkinEntry {
	/** The {@link Skeleton.slots} index. */
	slotIndex: number;

	/** The placeholder name that the attachment is associated with. */
	placeholder: string;

	/** The attachment for this skin entry. */
	attachment: Attachment;

	/** @internal */
	constructor (slotIndex: number, placeholder: string, attachment: Attachment) {
		if (slotIndex < 0) throw new Error("slotIndex must be >= 0.");
		if (placeholder == null) throw new Error("placeholder cannot be null.");
		this.slotIndex = slotIndex;
		this.placeholder = placeholder;
		this.attachment = attachment;
	}
}

/** Stores attachments by slot index and placeholder name. Multiple {@link Skeleton} instances can use the same skins.
 *
 * See {@link SkeletonData.defaultSkin}, {@link Skeleton.skin}, and
 * [Runtime skins](https://esotericsoftware.com/spine-runtime-skins) in the Spine Runtimes Guide. */
export class Skin {
	/** The skin's name, unique across all skins in the skeleton.
	 *
	 * See {@link SkeletonData.findSkin}. */
	readonly name: string;

	/** All attachments in this skin. Use {@link setAttachment} and {@link removeAttachment} to change them. */
	readonly attachments: SkinEntry[] = [];

	/** The entries by placeholder name, for each slot index. */
	private readonly table: (Map<string, SkinEntry> | undefined)[] = [];

	readonly bones = [] as BoneData[];
	// biome-ignore lint/suspicious/noExplicitAny: reference runtime does not restrict to specific types
	readonly constraints = [] as ConstraintData<any, any>[];

	// Nonessential.
	/** The color of the skin as it was in Spine, or a default color if nonessential data was not exported. */
	readonly color = new Color(0.99607843, 0.61960787, 0.30980393, 1); // fe9e4fff

	constructor (name: string) {
		if (name == null) throw new Error("name cannot be null.");
		this.name = name;
	}

	/** Adds an attachment to the skin for the specified slot index and placeholder name. */
	setAttachment (slotIndex: number, placeholder: string, attachment: Attachment) {
		if (attachment == null) throw new Error("attachment cannot be null.");
		const entry = this.find(slotIndex, placeholder);
		if (entry != null)
			entry.attachment = attachment;
		else
			this.add(new SkinEntry(slotIndex, placeholder, attachment));
	}

	/** Adds all attachments, bones, and constraints from the specified skin to this skin. */
	addSkin (skin: Skin) {
		if (skin == null) throw new Error("skin cannot be null.");
		this.addBonesAndConstraints(skin);
		const entries = skin.attachments;
		for (let i = 0, n = entries.length; i < n; i++) {
			const entry = entries[i];
			this.setAttachment(entry.slotIndex, entry.placeholder, entry.attachment);
		}
	}

	/** Adds all bones and constraints and copies of all attachments from the specified skin to this skin. Mesh attachments are not
	 * copied, instead a new linked mesh is created. The attachment copies can be modified without affecting the originals. */
	copySkin (skin: Skin) {
		if (skin == null) throw new Error("skin cannot be null.");
		this.addBonesAndConstraints(skin);
		const entries = skin.attachments;
		for (let i = 0, n = entries.length; i < n; i++) {
			const entry = entries[i];
			if (entry.attachment instanceof MeshAttachment)
				this.setAttachment(entry.slotIndex, entry.placeholder, entry.attachment.newLinkedMesh());
			else
				this.setAttachment(entry.slotIndex, entry.placeholder, entry.attachment.copy());
		}
	}

	private addBonesAndConstraints (skin: Skin) {
		const bones = skin.bones;
		for (let i = 0, n = bones.length; i < n; i++)
			if (!this.bones.includes(bones[i])) this.bones.push(bones[i]);
		const constraints = skin.constraints;
		for (let i = 0, n = constraints.length; i < n; i++)
			if (!this.constraints.includes(constraints[i])) this.constraints.push(constraints[i]);
	}

	/** Returns the attachment for the specified slot index and placeholder name, or null. */
	getAttachment (slotIndex: number, placeholder: string): Attachment | null {
		const entry = this.find(slotIndex, placeholder);
		return entry != null ? entry.attachment : null;
	}

	/** Removes the attachment in the skin for the specified slot index and placeholder name, if any. */
	removeAttachment (slotIndex: number, placeholder: string) {
		const slotEntries = this.table[slotIndex];
		if (slotEntries == null) return;
		const entry = slotEntries.get(placeholder);
		if (entry == null) return;
		slotEntries.delete(placeholder);
		// The entries are unordered: the last entry replaces the removed entry.
		const attachments = this.attachments;
		// biome-ignore lint/style/noNonNullAssertion: the entry is in the array, so it is not empty
		const last = attachments.pop()!;
		if (last !== entry) attachments[attachments.indexOf(entry)] = last;
	}

	/** Returns all attachments in this skin. */
	getAttachments (): Array<SkinEntry> {
		return this.attachments;
	}

	/** Returns all attachments in this skin for the specified slot index. */
	getAttachmentsForSlot (slotIndex: number, attachments: Array<SkinEntry>) {
		if (slotIndex < 0) throw new Error("slotIndex must be >= 0.");
		if (attachments == null) throw new Error("attachments cannot be null.");
		const entries = this.attachments;
		for (let i = 0, n = entries.length; i < n; i++)
			if (entries[i].slotIndex === slotIndex) attachments.push(entries[i]);
	}

	/** Clears all attachments, bones, and constraints. */
	clear () {
		this.attachments.length = 0;
		this.table.length = 0;
		this.bones.length = 0;
		this.constraints.length = 0;
	}

	private find (slotIndex: number, placeholder: string): SkinEntry | null {
		const slotEntries = this.table[slotIndex];
		if (slotEntries == null) return null;
		return slotEntries.get(placeholder) ?? null;
	}

	private add (entry: SkinEntry) {
		this.attachments.push(entry);
		let slotEntries = this.table[entry.slotIndex];
		if (slotEntries == null) this.table[entry.slotIndex] = slotEntries = new Map();
		slotEntries.set(entry.placeholder, entry);
	}

	/** Attach each attachment in this skin if the corresponding attachment in the old skin is currently attached.
	 * @internal */
	attachAll (skeleton: Skeleton, oldSkin: Skin) {
		const slots = skeleton.slots;
		const entries = oldSkin.attachments;
		for (let i = 0, n = entries.length; i < n; i++) {
			const entry = entries[i];
			const slot = slots[entry.slotIndex].pose;
			if (slot.attachment === entry.attachment) {
				const attachment = this.getAttachment(entry.slotIndex, entry.placeholder);
				if (attachment != null) slot.setAttachment(attachment);
			}
		}
	}
}
