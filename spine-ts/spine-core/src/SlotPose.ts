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

import type { DeformTimeline } from "./Animation.js";
import type { Attachment } from "./attachments/Attachment.js";
import type { ScissorAttachment } from "./attachments/ScissorAttachment.js";
import type { Sequence } from "./attachments/Sequence.js";
import { VertexAttachment } from "./attachments/VertexAttachment.js";
import { BlendPose } from "./BlendPose.js";
import type { Pose } from "./Pose.js";
import { Color, type NumberArrayLike, Utils } from "./Utils.js";
import type { ShapeAttachment } from "./vector/ShapeAttachment.js";
import type { Stroke } from "./vector/Stroke.js";
import type { Style } from "./vector/Style.js";

/** Stores a slot's pose. */
export class SlotPose extends BlendPose implements Pose<SlotPose> {
	private static readonly emptyf = Utils.newFloatArray(0);

	/** The color used to tint the slot's attachment. If {@link darkColor} is set, this is used as the light color for tint
	 * black. */
	readonly color = new Color(1, 1, 1, 1);

	/** The dark color used to tint the slot's attachment for tint black, or null if tint black is not used. The dark color's alpha
	 * is not used. All of a slot's poses must agree whether a dark color is used: set it on the setup pose before skeletons are
	 * constructed. */
	darkColor: Color | null = null;

	/** The current attachment for the slot, or null if the slot has no attachment. */
	attachment: Attachment | null = null; // Not used in setup pose.

	/** The index of the texture region to display when the slot's attachment has a {@link Sequence}. -1 represents the
	 * {@link Sequence.setupIndex}. */
	sequenceIndex = 0;

	private readonly deformOwned: number[] = [];

	/** Values to deform the slot's attachment. For unweighted vertices, which come first, the entries are local positions. For
	 * weighted vertices, the entries are offsets added to the vertices' local positions.
	 *
	 * See {@link VertexAttachment.computeWorldVertices} and {@link DeformTimeline}. */
	deform: number[] = this.deformOwned; // deformOwned or a constrained pose alias.

	/** The values of the attachment's keyable properties for this slot: the attachment's {@link Attachment.getSetupBlock | setup
	 * block} until a slot value is written, then the slot's own copy. Null when the attachment has none. Read only while aliasing
	 * the setup block, write through {@link setBlockValue} or {@link writableBlock}. May be longer than the attachment's block.
	 *
	 * See {@link ShapeAttachment} and {@link ScissorAttachment}. */
	block: NumberArrayLike | null = null; // The attachment's setup block (read only), blockOwned, or a constrained pose alias.

	private blockOwned: NumberArrayLike = SlotPose.emptyf;

	/** Sets this pose to the specified pose.
	 * @param copy False to alias the pose's deform and block instead of copying them, for a constrained pose that starts as
	 *           the unconstrained pose. */
	public set (pose: SlotPose, copy = true): void {
		if (pose == null) throw new Error("pose cannot be null.");
		this.color.setFromColor(pose.color);
		if (this.darkColor != null && pose.darkColor != null) this.darkColor.setFromColor(pose.darkColor);
		this.attachment = pose.attachment;
		this.sequenceIndex = pose.sequenceIndex;
		this.setBlend(pose);

		if (copy) {
			const deform = this.deform = this.deformOwned;
			deform.length = 0;
			deform.push(...pose.deform);
		} else
			this.deform = pose.deform;

		this.block = pose.block;

		if (copy) {
			const poseBlock = pose.block;
			if (poseBlock != null && poseBlock === pose.blockOwned) {
				if (this.blockOwned.length < poseBlock.length)
					this.blockOwned = Utils.newFloatArray(poseBlock.length);
				Utils.arrayCopy(poseBlock, 0, this.blockOwned, 0, poseBlock.length);
				this.block = this.blockOwned;
			}
		}
	}

	/** The current attachment for the slot, or null if the slot has no attachment. */
	getAttachment (): Attachment | null {
		return this.attachment;
	}

	/** Sets the slot's attachment and, if the attachment changed, resets {@link sequenceIndex}, resets the {@link block} to the new
	 * attachment's setup values, and clears the {@link deform}. The deform is not cleared if the old attachment has the same
	 * {@link VertexAttachment.timelineAttachment} as the specified attachment. */
	setAttachment (attachment: Attachment | null): void {
		if (this.attachment === attachment) return;
		if (!(attachment instanceof VertexAttachment) || !(this.attachment instanceof VertexAttachment)
			|| attachment.timelineAttachment !== this.attachment.timelineAttachment) {
			this.deform = this.deformOwned;
			this.deform.length = 0;
		}
		this.block = attachment != null ? attachment.getSetupBlock() : null;
		this.attachment = attachment;
		this.sequenceIndex = -1;
	}

	/** @param copy False when all values will be replaced, so an aliased deform is not copied. */
	writableDeform (copy: boolean): number[] {
		let deform = this.deform;
		if (deform !== this.deformOwned) {
			if (copy) {
				this.deformOwned.length = 0;
				this.deformOwned.push(...deform);
			}
			this.deform = deform = this.deformOwned;
		}
		return deform;
	}

	/** Writes a keyable property for this slot ({@link writableBlock}), overriding the setup value as timelines do. The offset
	 * addresses the property in the block, eg `stroke.blockIndex + Stroke.WIDTH` (see {@link Stroke.WIDTH}),
	 * {@link Style.blockFeather}, or {@link ScissorAttachment.WIDTH}. */
	setBlockValue (offset: number, value: number) {
		this.writableBlock()[offset] = value;
	}

	/** Ensures the block is the slot's own writable copy, copying setup values on first use (copy on write). The slot's attachment
	 * must have a {@link Attachment.getSetupBlock | setup block}. */
	writableBlock (): NumberArrayLike {
		// biome-ignore lint/style/noNonNullAssertion: the attachment must have a setup block
		const block = this.block!;
		if (block !== this.blockOwned) {
			if (this.blockOwned.length < block.length) this.blockOwned = Utils.newFloatArray(block.length);
			Utils.arrayCopy(block, 0, this.blockOwned, 0, block.length);
			this.block = this.blockOwned;
		}
		return this.blockOwned;
	}

	/** Sets the block to setup pose values. */
	setupPoseBlock () {
		if (this.attachment != null) this.block = this.attachment.getSetupBlock();
	}
}
