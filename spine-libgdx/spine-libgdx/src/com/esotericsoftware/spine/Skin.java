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

import java.util.Arrays;

import com.badlogic.gdx.graphics.Color;
import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.attachments.Attachment;
import com.esotericsoftware.spine.attachments.MeshAttachment;

/** Stores attachments by slot index and placeholder name. Multiple {@link Skeleton} instances can use the same skins, and lookups
 * are safe on multiple threads while the skin isn't modified.
 * <p>
 * See {@link SkeletonData#defaultSkin}, {@link Skeleton#skin}, and
 * <a href="https://esotericsoftware.com/spine-runtime-skins">Runtime skins</a> in the Spine Runtimes Guide. */
public class Skin {
	final String name;
	final Array<SkinEntry> attachments = new Array(false, 8, SkinEntry[]::new);
	private SkinEntry[] table = new SkinEntry[16];
	private int shift = 28; // 32 - log2(table.length)
	final Array<BoneData> bones = new Array(true, 0, BoneData[]::new);
	final Array<ConstraintData> constraints = new Array(true, 0, ConstraintData[]::new);

	// Nonessential.
	final Color color = new Color(0.99607843f, 0.61960787f, 0.30980393f, 1); // fe9e4fff

	public Skin (String name) {
		if (name == null) throw new IllegalArgumentException("name cannot be null.");
		this.name = name;
	}

	/** Adds an attachment to the skin for the specified slot index and placeholder name. */
	public void setAttachment (int slotIndex, String placeholder, Attachment attachment) {
		if (attachment == null) throw new IllegalArgumentException("attachment cannot be null.");
		SkinEntry entry = find(slotIndex, placeholder);
		if (entry != null)
			entry.attachment = attachment;
		else
			add(new SkinEntry(slotIndex, placeholder, attachment));
	}

	/** Adds all attachments, bones, and constraints from the specified skin to this skin. */
	public void addSkin (Skin skin) {
		if (skin == null) throw new IllegalArgumentException("skin cannot be null.");
		addBonesAndConstraints(skin);
		ensureCapacity(attachments.size + skin.attachments.size);
		SkinEntry[] entries = skin.attachments.items;
		for (int i = 0, n = skin.attachments.size; i < n; i++) {
			SkinEntry entry = entries[i];
			setAttachment(entry.slotIndex, entry.placeholder, entry.attachment);
		}
	}

	/** Adds all bones and constraints and copies of all attachments from the specified skin to this skin. Mesh attachments are not
	 * copied, instead a new linked mesh is created. The attachment copies can be modified without affecting the originals. */
	public void copySkin (Skin skin) {
		if (skin == null) throw new IllegalArgumentException("skin cannot be null.");
		addBonesAndConstraints(skin);
		ensureCapacity(attachments.size + skin.attachments.size);
		SkinEntry[] entries = skin.attachments.items;
		for (int i = 0, n = skin.attachments.size; i < n; i++) {
			SkinEntry entry = entries[i];
			if (entry.attachment instanceof MeshAttachment mesh)
				setAttachment(entry.slotIndex, entry.placeholder, mesh.newLinkedMesh());
			else
				setAttachment(entry.slotIndex, entry.placeholder, entry.attachment != null ? entry.attachment.copy() : null);
		}
	}

	private void addBonesAndConstraints (Skin skin) {
		BoneData[] bones = skin.bones.items;
		for (int i = 0, n = skin.bones.size; i < n; i++)
			if (!this.bones.contains(bones[i], true)) this.bones.add(bones[i]);
		ConstraintData[] constraints = skin.constraints.items;
		for (int i = 0, n = skin.constraints.size; i < n; i++)
			if (!this.constraints.contains(constraints[i], true)) this.constraints.add(constraints[i]);
	}

	/** Returns the attachment for the specified slot index and placeholder name, or null. */
	public @Null Attachment getAttachment (int slotIndex, String placeholder) {
		SkinEntry entry = find(slotIndex, placeholder);
		return entry != null ? entry.attachment : null;
	}

	/** Removes the attachment in the skin for the specified slot index and placeholder name, if any. */
	public void removeAttachment (int slotIndex, String placeholder) {
		int hash = hash(slotIndex, placeholder), i = hash >>> shift;
		for (SkinEntry entry = table[i], previous = null; entry != null; previous = entry, entry = entry.next) {
			if (entry.hash == hash && entry.slotIndex == slotIndex && entry.placeholder.equals(placeholder)) {
				if (previous == null)
					table[i] = entry.next;
				else
					previous.next = entry.next;
				attachments.removeValue(entry, true);
				return;
			}
		}
	}

	/** Returns all attachments in this skin. */
	public Array<SkinEntry> getAttachments () {
		return attachments;
	}

	/** Returns all attachments in this skin for the specified slot index. */
	public void getAttachments (int slotIndex, Array<SkinEntry> attachments) {
		if (slotIndex < 0) throw new IllegalArgumentException("slotIndex must be >= 0.");
		if (attachments == null) throw new IllegalArgumentException("attachments cannot be null.");
		SkinEntry[] entries = this.attachments.items;
		for (int i = 0, n = this.attachments.size; i < n; i++)
			if (entries[i].slotIndex == slotIndex) attachments.add(entries[i]);
	}

	/** Clears all attachments, bones, and constraints. */
	public void clear () {
		attachments.clear();
		Arrays.fill(table, null);
		bones.clear();
		constraints.clear();
	}

	public Array<BoneData> getBones () {
		return bones;
	}

	public Array<ConstraintData> getConstraints () {
		return constraints;
	}

	/** The skin's name, unique across all skins in the skeleton.
	 * <p>
	 * See {@link SkeletonData#findSkin(String)}. */
	public String getName () {
		return name;
	}

	/** The color of the skin as it was in Spine, or a default color if nonessential data was not exported. */
	public Color getColor () {
		return color;
	}

	public String toString () {
		return name;
	}

	@Null
	SkinEntry find (int slotIndex, String placeholder) {
		int hash = hash(slotIndex, placeholder);
		for (SkinEntry entry = table[hash >>> shift]; entry != null; entry = entry.next)
			if (entry.hash == hash && entry.slotIndex == slotIndex && entry.placeholder.equals(placeholder)) return entry;
		return null;
	}

	void add (SkinEntry entry) {
		attachments.add(entry);
		if (attachments.size <= table.length)
			link(entry);
		else
			ensureCapacity(attachments.size);
	}

	private void ensureCapacity (int size) {
		int length = table.length;
		if (size <= length) return;
		do {
			length <<= 1;
			shift--;
		} while (length < size);
		table = new SkinEntry[length];
		SkinEntry[] entries = attachments.items;
		for (int i = 0, n = attachments.size; i < n; i++)
			link(entries[i]);
	}

	private void link (SkinEntry entry) {
		int i = entry.hash >>> shift;
		entry.next = table[i];
		table[i] = entry;
	}

	/** Attach each attachment in this skin if the corresponding attachment in the old skin is currently attached. */
	void attachAll (Skeleton skeleton, Skin oldSkin) {
		Slot[] slots = skeleton.slots.items;
		SkinEntry[] entries = oldSkin.attachments.items;
		for (int i = 0, n = oldSkin.attachments.size; i < n; i++) {
			SkinEntry entry = entries[i];
			SlotPose slot = slots[entry.slotIndex].pose;
			if (slot.attachment == entry.attachment) {
				Attachment attachment = getAttachment(entry.slotIndex, entry.placeholder);
				if (attachment != null) slot.setAttachment(attachment);
			}
		}
	}

	static int hash (int slotIndex, String placeholder) {
		return (placeholder.hashCode() + slotIndex * 37) * 0x9E3779B9;
	}

	/** Stores an entry in the skin consisting of the slot index and placeholder name. */
	static public class SkinEntry {
		int slotIndex;
		String placeholder;
		@Null Attachment attachment;
		int hash;
		@Null SkinEntry next;

		SkinEntry (int slotIndex, String placeholder, @Null Attachment attachment) {
			set(slotIndex, placeholder);
			this.attachment = attachment;
		}

		void set (int slotIndex, String placeholder) {
			if (slotIndex < 0) throw new IllegalArgumentException("slotIndex must be >= 0.");
			if (placeholder == null) throw new IllegalArgumentException("placeholder cannot be null.");
			this.slotIndex = slotIndex;
			this.placeholder = placeholder;
			hash = hash(slotIndex, placeholder);
		}

		/** The {@link Skeleton#slots} index. */
		public int getSlotIndex () {
			return slotIndex;
		}

		/** The placeholder name that the attachment is associated with. */
		public String getPlaceholder () {
			return placeholder;
		}

		/** The attachment for this skin entry. */
		public Attachment getAttachment () {
			return attachment;
		}

		public String toString () {
			return slotIndex + ":" + placeholder;
		}
	}
}
