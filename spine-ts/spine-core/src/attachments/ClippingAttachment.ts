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

import type { SlotData } from "../SlotData.js";
import { Color } from "../Utils.js";
import type { Attachment } from "./Attachment.js";
import { VertexAttachment } from "./VertexAttachment.js";

/** An attachment with vertices that make up a polygon used for clipping the rendering of other attachments. */
export class ClippingAttachment extends VertexAttachment {
	/** Clipping is performed between the clipping attachment's slot and the end slot. If null, clipping is done until the end of
	 * the skeleton's rendering. */
	endSlot: SlotData | null = null;

	/** When true the clipping polygon is treated as convex for more efficient clipping. If the polygon deforms to concave then the
	 * convex hull is used. When false the clipping polygon can be concave and if so has an additional CPU cost. Inverse clipping
	 * always uses convex. */
	convex = false;

	/** When false, everything inside the clipping polygon is visible. When true, everything outside the clipping polygon is
	 * visible and clipping is convex. */
	inverse = false;

	// Nonessential.
	/** The color of the clipping attachment as it was in Spine, or a default color if nonessential data was not exported. Clipping
	 * attachments are not usually rendered at runtime. */
	color = new Color(0.8079, 0.2275, 0.2275, 1); // ce3a3aff

	constructor (name: string) {
		super(name);
	}

	/** Returns a copy of this attachment. */
	copy (): Attachment {
		const copy = new ClippingAttachment(this.name);
		this.copyTo(copy);
		copy.endSlot = this.endSlot;
		copy.convex = this.convex;
		copy.inverse = this.inverse;
		copy.color.setFromColor(this.color);
		return copy;
	}
}
