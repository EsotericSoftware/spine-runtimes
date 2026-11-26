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

#ifndef Spine_Skin_h
#define Spine_Skin_h

#include <spine/Array.h>
#include <spine/Color.h>
#include <spine/SpineString.h>

namespace spine {
	class Attachment;
	class BoneData;
	class ConstraintData;
	class Skeleton;

	/// Stores an entry in a Skin consisting of the slot index and placeholder name.
	/// This is top-level in C++ so generated bindings and serializers can name the type directly.
	class SP_API SkinEntry : public SpineObject {
		friend class Skin;

	public:
		SkinEntry(size_t slotIndex, const String &placeholder, Attachment *attachment);

		/// The Skeleton::getSlots() index.
		size_t getSlotIndex() const;

		/// The placeholder name that the attachment is associated with.
		const String &getPlaceholder() const;

		/// The attachment for this skin entry.
		Attachment *getAttachment() const;

	private:
		size_t _slotIndex;
		String _placeholder;
		Attachment *_attachment;
		int _hash;
		SkinEntry *_next;
	};

	/// Stores attachments by slot index and placeholder name. Multiple Skeleton instances can use the same skins, and lookups are
	/// safe on multiple threads while the skin isn't modified.
	class SP_API Skin : public SpineObject {
		friend class Skeleton;

	public:
		explicit Skin(const String &name);
		~Skin();

		/// Adds an attachment to the skin for the specified slot index and placeholder name.
		void setAttachment(size_t slotIndex, const String &placeholder, Attachment *attachment);

		/// Adds all attachments, bones, and constraints from the specified skin to this skin.
		void addSkin(Skin &other);

		/// Adds all bones and constraints and copies of all attachments from the specified skin to this skin.
		void copySkin(Skin &other);

		/// Returns the attachment for the specified slot index and placeholder name, or NULL.
		Attachment *getAttachment(size_t slotIndex, const String &placeholder);

		/// Removes the attachment in the skin for the specified slot index and placeholder name, if any.
		void removeAttachment(size_t slotIndex, const String &placeholder);

		/// Returns all attachments in insertion order.
		Array<SkinEntry *> &getAttachments();

		/// Adds all attachments for the specified slot index to the output array.
		void getAttachments(size_t slotIndex, Array<SkinEntry *> &attachments);

		/// Compatibility helpers. Prefer getAttachments().
		void findNamesForSlot(size_t slotIndex, Array<String> &names);
		void findAttachmentsForSlot(size_t slotIndex, Array<Attachment *> &attachments);

		/// Clears all attachments, bones, and constraints.
		void clear();

		Array<BoneData *> &getBones();
		Array<ConstraintData *> &getConstraints();

		const String &getName() const;
		Color &getColor();

	private:
		SkinEntry *find(size_t slotIndex, const String &placeholder);
		void add(SkinEntry *entry);
		void ensureCapacity(size_t size);
		void link(SkinEntry *entry);
		void addBonesAndConstraints(Skin &other);
		static int hash(size_t slotIndex, const String &placeholder);

		const String _name;
		Array<SkinEntry *> _attachments;
		Array<SkinEntry *> _table;
		int _shift;
		Array<BoneData *> _bones;
		Array<ConstraintData *> _constraints;
		Color _color;

		/// Attach all attachments from this skin if the corresponding attachment from the old skin is currently attached.
		void attachAll(Skeleton &skeleton, Skin &oldSkin);
	};
}

#endif /* Spine_Skin_h */
