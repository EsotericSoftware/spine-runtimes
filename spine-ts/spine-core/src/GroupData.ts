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

import { GroupPose } from "./GroupPose.js";
import { PosedData } from "./PosedData.js";
import type { Slot } from "./Slot.js";
import type { SlotData } from "./SlotData.js";

/** Stores the setup pose for a {@link Group}. */
export class GroupData extends PosedData<GroupPose> {
	/** The {@link SkeletonData.groups} and {@link Skeleton.groups} index of this group. */
	readonly index: number;

	private clipSlot: SlotData | null = null;
	private clipGroup: GroupData | null = null;

	/** When true, the group's slots are rendered to a buffer and combined so tinting, opacity, and clipping apply to the group as
	 * a whole. When false, they apply to each slot separately, which is more efficient but overlapping slots blend individually
	 * when translucent.
	 *
	 * Inside a combined group, blend modes blend with the group's own content, not what is behind the group. Over areas the group
	 * hasn't covered, multiply, darken, subtract, linear burn, and multiply2 have no effect, while screen, lighten, and exclusion
	 * add light. */
	combine = false;

	/** When true, pixels outside the clip source are kept instead of pixels inside it. */
	clipInverse = false;

	/** When true, the clip source's luminance is the coverage instead of its alpha. Luminance uses CSS masking weights on the
	 * source's tinted, premultiplied color, so transparent areas count as black. */
	clipLuminance = false;

	// Nonessential.
	/** False if the group was hidden in Spine and nonessential data was exported. Does not affect runtime rendering. */
	visible = true;

	constructor (index: number, name: string) {
		super(name, new GroupPose());
		this.index = index;
	}

	/** The slot used as this group's clip source, or null if clipping is disabled or {@link getClipGroup} is the source. The
	 * slot's attachment is also drawn unless it is {@link Slot.isHidden | hidden}. */
	getClipSlot (): SlotData | null {
		return this.clipSlot;
	}

	/** Setting a slot also clears {@link getClipGroup | the clip group}.
	 * @param clipSlot May be null if clipping is disabled. */
	setClipSlot (clipSlot: SlotData | null) {
		this.clipSlot = clipSlot;
		if (clipSlot !== null) this.clipGroup = null;
	}

	/** The group used as this group's clip source, or null if clipping is disabled or {@link getClipSlot} is the source. The
	 * source is all slots or attachments in the clip group. Members are also drawn unless they are {@link Slot.isHidden | hidden},
	 * eg by the clip group's blend mode. Group clips don't apply to the source, so a group may use itself, and combined groups
	 * within it tint each member as if uncombined. */
	getClipGroup (): GroupData | null {
		return this.clipGroup;
	}

	/** Setting a group also clears {@link getClipSlot | the clip slot}.
	 * @param clipGroup May be null if clipping is disabled. */
	setClipGroup (clipGroup: GroupData | null) {
		this.clipGroup = clipGroup;
		if (clipGroup !== null) this.clipSlot = null;
	}
}
