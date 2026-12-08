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

import type { Skeleton } from "../Skeleton.js";
import type { Slot } from "../Slot.js";
import type { SlotData } from "../SlotData.js";
import type { SlotPose } from "../SlotPose.js";
import { Color, type NumberArrayLike, Utils } from "../Utils.js";
import { Attachment } from "./Attachment.js";

/** An axis aligned rectangle that clips the rendering of other attachments in window space, as a GPU scissor does. The rectangle
 * follows the world position of the slot's bone but not its rotation, scale, or shear, and is scaled by the skeleton's scale.
 * The size is keyable: {@link SlotPose.block} holds the width and height. */
export class ScissorAttachment extends Attachment {
	/** Block offsets. */
	static readonly WIDTH = 0;
	static readonly HEIGHT = 1;

	/** Clipping is performed between the scissor's slot and the end slot. If null, clipping is done until the end of the
	 * skeleton's rendering. */
	endSlot: SlotData | null = null;

	/** The bottom left corner's x position relative to the bone's world position, in skeleton axes. */
	x = 0;

	/** The bottom left corner's y position relative to the bone's world position, in skeleton axes. */
	y = 0;

	private readonly setupBlock = Utils.newFloatArray(2);

	// Nonessential.
	/** The color of the scissor attachment as it was in Spine, or a default color if nonessential data was not exported. Scissor
	 * attachments are not usually rendered at runtime. */
	readonly color = new Color(0.8785, 0.6118, 0.1648, 1); // e09c2aff

	constructor (name: string) {
		super(name);
	}

	/** Computes the world rectangle for the slot's pose. The slot's attachment must be this attachment.
	 * @param rectangle Receives the corners x1, y1, x2, y2 at the offset. A negative skeleton scale gives x1 > x2 or y1 > y2. */
	computeWorldRectangle (skeleton: Skeleton, slot: Slot, rectangle: NumberArrayLike, offset: number) {
		const bone = slot.bone.appliedPose;
		// biome-ignore lint/style/noNonNullAssertion: the slot's attachment is this attachment, which has a block
		const block = slot.appliedPose.block!;
		const sx = skeleton.scaleX, sy = skeleton.scaleY;
		const x1 = bone.worldX + this.x * sx, y1 = bone.worldY + this.y * sy;
		rectangle[offset] = x1;
		rectangle[offset + 1] = y1;
		rectangle[offset + 2] = x1 + Math.max(block[ScissorAttachment.WIDTH], 0) * sx;
		rectangle[offset + 3] = y1 + Math.max(block[ScissorAttachment.HEIGHT], 0) * sy;
	}

	/** The setup pose width. */
	getWidth (): number {
		return this.setupBlock[ScissorAttachment.WIDTH];
	}

	setWidth (width: number) {
		this.setupBlock[ScissorAttachment.WIDTH] = width;
	}

	/** The setup pose height. */
	getHeight (): number {
		return this.setupBlock[ScissorAttachment.HEIGHT];
	}

	setHeight (height: number) {
		this.setupBlock[ScissorAttachment.HEIGHT] = height;
	}

	/** The setup width and height. */
	override getSetupBlock (): NumberArrayLike {
		return this.setupBlock;
	}

	/** Returns a copy of this attachment. */
	copy (): Attachment {
		const copy = new ScissorAttachment(this.name);
		this.copyAttachmentTo(copy);
		copy.endSlot = this.endSlot;
		copy.x = this.x;
		copy.y = this.y;
		copy.setupBlock[ScissorAttachment.WIDTH] = this.setupBlock[ScissorAttachment.WIDTH];
		copy.setupBlock[ScissorAttachment.HEIGHT] = this.setupBlock[ScissorAttachment.HEIGHT];
		copy.color.setFromColor(this.color);
		return copy;
	}
}
