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

package com.esotericsoftware.spine.attachments;

import static com.esotericsoftware.spine.utils.SpineUtils.*;

import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.GroupData;
import com.esotericsoftware.spine.Skeleton;
import com.esotericsoftware.spine.Slot;
import com.esotericsoftware.spine.SlotPose;

/** The base class for all attachments. Multiple {@link Skeleton} instances, slots, or skins can use the same attachments. */
abstract public class Attachment {
	static private int nextID;

	private final int id = nextID();
	final String name;
	@Null Array<GroupData> groups;
	@Null Attachment timelineAttachment;
	int[] timelineSlots = emptyi;

	public Attachment (String name) {
		if (name == null) throw new IllegalArgumentException("name cannot be null.");
		this.name = name;
		timelineAttachment = this;
	}

	/** Copy constructor. */
	protected Attachment (Attachment other) {
		name = other.name;
		groups = other.groups == null ? null : new Array(other.groups);
		timelineAttachment = other.timelineAttachment;
		timelineSlots = other.timelineSlots;
	}

	/** Ordered group memberships, outer to inner. Null means the attachment inherits its slot's groups. */
	public @Null Array<GroupData> getGroups () {
		return groups;
	}

	/** @param groups May be null to inherit the slot's groups. */
	public void setGroups (@Null Array<GroupData> groups) {
		this.groups = groups;
	}

	/** Timelines for the timeline attachment are also applied to this attachment.
	 * @return May be null if no attachment-specific timelines should be applied. */
	public @Null Attachment getTimelineAttachment () {
		return timelineAttachment;
	}

	/** @param timelineAttachment May be null if no attachment-specific timelines should be applied. */
	public void setTimelineAttachment (@Null Attachment timelineAttachment) {
		this.timelineAttachment = timelineAttachment;
	}

	/** Slots that can have attachments whose {@link #timelineAttachment} is this attachment. */
	public int[] getTimelineSlots () {
		return timelineSlots;
	}

	public void setTimelineSlots (int[] timelineSlots) {
		this.timelineSlots = timelineSlots;
	}

	/** Returns true if the <code>slotIndex</code> or any {@link #timelineSlots} have an attachment whose
	 * {@link #timelineAttachment} is this attachment.
	 * @param slots The {@link Skeleton#getSlots()}.
	 * @param slotIndex The timeline's primary slot index.
	 * @param constrained True to check the {@link Slot#getAppliedPose() applied pose}, else the {@link Slot#getPose() pose}. */
	public boolean isTimelineActive (Slot[] slots, int slotIndex, boolean constrained) {
		Slot slot = slots[slotIndex];
		if (slot.getBone().isActive()) {
			Attachment other = (constrained ? slot.getAppliedPose() : slot.getPose()).getAttachment();
			if (other != null && other.timelineAttachment == this) return true;
		}
		for (int i = 0, n = timelineSlots.length; i < n; i++) {
			slot = slots[timelineSlots[i]];
			if (!slot.getBone().isActive()) continue;
			Attachment other = (constrained ? slot.getAppliedPose() : slot.getPose()).getAttachment();
			if (other != null && other.timelineAttachment == this) return true;
		}
		return false;
	}

	/** The setup values of the attachment's keyable properties, which {@link SlotPose#getBlock()} aliases until a slot value is
	 * written, or null if the attachment has none. */
	public @Null float[] getSetupBlock () {
		return null;
	}

	/** The attachment's name. */
	public String getName () {
		return name;
	}

	/** Returns a unique ID for this attachment. */
	public int getId () {
		return id;
	}

	public String toString () {
		return name;
	}

	/** Returns a copy of the attachment. */
	abstract public Attachment copy ();

	static private synchronized int nextID () {
		return nextID++;
	}
}
