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

package com.esotericsoftware.spine;

import com.badlogic.gdx.utils.Null;

/** Stores the setup pose for a {@link Group}. */
public class GroupData extends PosedData<GroupPose> {
	final int index;
	@Null SlotData clipSlot;
	@Null GroupData clipGroup;
	boolean combine, clipInverse, clipLuminance;

	// Nonessential.
	boolean visible = true;

	public GroupData (int index, String name) {
		super(name, new GroupPose());
		this.index = index;
	}

	/** The {@link SkeletonData#groups} and {@link Skeleton#groups} index of this group. */
	public int getIndex () {
		return index;
	}

	/** The slot used as this group's clip source, or null if clipping is disabled or {@link #getClipGroup()} is the source. The
	 * slot's attachment is also drawn unless it is {@link Slot#isHidden() hidden}. */
	public @Null SlotData getClipSlot () {
		return clipSlot;
	}

	/** Setting a slot also clears {@link #clipGroup}.
	 * @param clipSlot May be null if clipping is disabled. */
	public void setClipSlot (@Null SlotData clipSlot) {
		this.clipSlot = clipSlot;
		if (clipSlot != null) clipGroup = null;
	}

	/** The group used as this group's clip source, or null if clipping is disabled or {@link #getClipSlot()} is the source. The
	 * source is all slots or attachments in the clip group. Members are also drawn unless they are {@link Slot#isHidden() hidden},
	 * eg by the clip group's blend mode. Group clips don't apply to the source, so a group may use itself, and combined groups
	 * within it tint each member as if uncombined. */
	public @Null GroupData getClipGroup () {
		return clipGroup;
	}

	/** Setting a group also clears {@link #clipSlot}.
	 * @param clipGroup May be null if clipping is disabled. */
	public void setClipGroup (@Null GroupData clipGroup) {
		this.clipGroup = clipGroup;
		if (clipGroup != null) clipSlot = null;
	}

	/** When true, the group's slots are rendered to a buffer and combined so tinting, opacity, and clipping apply to the group as
	 * a whole. When false, they apply to each slot separately, which is more efficient but overlapping slots blend individually
	 * when translucent.
	 * <p>
	 * Inside a combined group, blend modes blend with the group's own content, not what is behind the group. Over areas the group
	 * hasn't covered, multiply, darken, subtract, linear burn, and multiply2 have no effect, while screen, lighten, and exclusion
	 * add light. */
	public boolean getCombine () {
		return combine;
	}

	public void setCombine (boolean combine) {
		this.combine = combine;
	}

	/** When true, pixels outside the clip source are kept instead of pixels inside it. */
	public boolean getClipInverse () {
		return clipInverse;
	}

	public void setClipInverse (boolean clipInverse) {
		this.clipInverse = clipInverse;
	}

	/** When true, the clip source's luminance is the coverage instead of its alpha. Luminance uses CSS masking weights on the
	 * source's tinted, premultiplied color, so transparent areas count as black. */
	public boolean getClipLuminance () {
		return clipLuminance;
	}

	public void setClipLuminance (boolean clipLuminance) {
		this.clipLuminance = clipLuminance;
	}

	/** False if the group was hidden in Spine and nonessential data was exported. Does not affect runtime rendering. */
	public boolean getVisible () {
		return visible;
	}

	public void setVisible (boolean visible) {
		this.visible = visible;
	}
}
