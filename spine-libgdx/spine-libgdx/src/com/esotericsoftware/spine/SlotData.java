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

import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.Null;

/** Stores the setup pose for a {@link Slot}. */
public class SlotData extends PosedData<SlotPose> {
	final int index;
	final BoneData boneData;
	final Array<GroupData> groups = new Array(true, 0, GroupData[]::new);
	@Null String attachmentName;
	BlendMode blendMode;

	// Nonessential.
	boolean visible = true;

	public SlotData (int index, String name, BoneData boneData) {
		super(name, new SlotPose());
		if (index < 0) throw new IllegalArgumentException("index must be >= 0.");
		if (boneData == null) throw new IllegalArgumentException("boneData cannot be null.");
		this.index = index;
		this.boneData = boneData;
	}

	/** The slot's name, unique across all slots in the skeleton.
	 * <p>
	 * See {@link SkeletonData#findSlot(String)} and {@link Skeleton#findSlot(String)}. */
	public String getName () { // Do not port.
		return super.getName();
	}

	/** The {@link SkeletonData#slots} and {@link Skeleton#slots} index of this slot. */
	public int getIndex () {
		return index;
	}

	/** The bone this slot belongs to. */
	public BoneData getBoneData () {
		return boneData;
	}

	/** Ordered group memberships, outer to inner. */
	public Array<GroupData> getGroups () {
		return groups;
	}

	public void setAttachmentName (@Null String attachmentName) {
		this.attachmentName = attachmentName;
	}

	/** The name of the attachment that is visible for this slot in the setup pose, or null if no attachment is visible. */
	public @Null String getAttachmentName () {
		return attachmentName;
	}

	/** The blend mode for drawing the slot's attachment. {@link BlendMode#hidden} doesn't draw it, eg for a group's
	 * {@link GroupData#getClipSlot() clip slot}. */
	public BlendMode getBlendMode () {
		return blendMode;
	}

	public void setBlendMode (BlendMode blendMode) {
		if (blendMode == null) throw new IllegalArgumentException("blendMode cannot be null.");
		this.blendMode = blendMode;
	}

	/** False if the slot was hidden in Spine and nonessential data was exported. Does not affect runtime rendering. */
	public boolean getVisible () {
		return visible;
	}

	public void setVisible (boolean visible) {
		this.visible = visible;
	}
}
