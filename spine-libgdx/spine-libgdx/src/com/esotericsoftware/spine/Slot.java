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

import com.badlogic.gdx.graphics.Color;
import com.badlogic.gdx.utils.Array;

import com.esotericsoftware.spine.attachments.Attachment;

/** Organizes attachments for {@link Skeleton#drawOrder} purposes and provide a place to store state for an attachment.
 * <p>
 * State cannot be stored in an attachment itself because attachments are stateless and may be shared across multiple
 * skeletons. */
public class Slot extends Posed<SlotData, SlotPose> {
	final Skeleton skeleton;
	final Bone bone;
	int attachmentVersion;

	public Slot (SlotData data, Skeleton skeleton) {
		super(data, new SlotPose(), new SlotPose());
		if (skeleton == null) throw new IllegalArgumentException("skeleton cannot be null.");
		this.skeleton = skeleton;
		bone = skeleton.bones.items[data.boneData.index];
		if (data.setupPose.darkColor != null) {
			pose.darkColor = new Color();
			constrainedPose.darkColor = new Color();
		}
		setupPose();
	}

	/** Copy constructor. */
	public Slot (Slot slot, Bone bone, Skeleton skeleton) {
		super(slot.data, new SlotPose(), new SlotPose());
		if (bone == null) throw new IllegalArgumentException("bone cannot be null.");
		if (skeleton == null) throw new IllegalArgumentException("skeleton cannot be null.");
		this.bone = bone;
		this.skeleton = skeleton;
		if (data.setupPose.darkColor != null) {
			pose.darkColor = new Color();
			constrainedPose.darkColor = new Color();
		}
		pose.set(slot.pose);
	}

	/** The bone this slot belongs to. */
	public Bone getBone () {
		return bone;
	}

	/** True if the slot's attachment isn't drawn because the applied blend mode of the slot, or of a group the attachment is in,
	 * is {@link BlendMode#hidden}. The groups are the attachment's {@link Attachment#getGroups() own}, else the
	 * {@link SlotData#getGroups() slot's}. */
	public boolean isHidden () {
		SlotPose pose = appliedPose;
		if (pose.blendMode == BlendMode.hidden) return true;
		Array<GroupData> groups = pose.attachment != null ? pose.attachment.getGroups() : null;
		if (groups == null) groups = data.groups;
		Group[] skeletonGroups = skeleton.groups.items;
		GroupData[] items = groups.items;
		for (int i = 0, n = groups.size; i < n; i++)
			if (skeletonGroups[items[i].index].appliedPose.blendMode == BlendMode.hidden) return true;
		return false;
	}

	void resetConstrained (Skeleton skeleton) {
		constrainedPose.set(pose, false);
	}

	public void setupPose () {
		pose.color.set(data.setupPose.color);
		if (pose.darkColor != null) pose.darkColor.set(data.setupPose.darkColor);
		pose.sequenceIndex = data.setupPose.sequenceIndex;
		pose.setBlend(data.setupPose);
		if (data.attachmentName == null)
			pose.setAttachment(null);
		else {
			pose.attachment = null;
			pose.setAttachment(skeleton.getAttachment(data.index, data.attachmentName));
		}
	}
}
