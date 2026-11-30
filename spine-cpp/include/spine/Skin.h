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
#include <spine/SpineString.h>
#include <spine/Color.h>

namespace spine {
	class Attachment;

	class Skeleton;

	class BoneData;

	class ConstraintData;

	/// Stores attachments by slot index and placeholder name. Multiple Skeleton instances can use the same skins.
	/// See SkeletonData::getDefaultSkin, Skeleton::getSkin, and
	/// http://esotericsoftware.com/spine-runtime-skins in the Spine Runtimes Guide.
	class SP_API Skin : public SpineObject {
		friend class Skeleton;

	public:
		class SP_API AttachmentMap : public SpineObject {
			friend class Skin;

		public:
			struct SP_API Entry {
				size_t _slotIndex;
				String _placeholder;
				Attachment *_attachment;

				Entry(size_t slotIndex, const String &placeholder, Attachment *attachment)
					: _slotIndex(slotIndex), _placeholder(placeholder), _attachment(attachment) {
				}
			};

			class SP_API Entries {
				friend class AttachmentMap;

			public:
				bool hasNext() {
					while (true) {
						if (_slotIndex >= _buckets.size()) return false;
						if (_bucketIndex >= _buckets[_slotIndex].size()) {
							_bucketIndex = 0;
							++_slotIndex;
							continue;
						};
						return true;
					}
				}

				Entry &next() {
					Entry &result = _buckets[_slotIndex][_bucketIndex];
					++_bucketIndex;
					return result;
				}

			protected:
				Entries(Array<Array<Entry>> &buckets) : _buckets(buckets), _slotIndex(0), _bucketIndex(0) {
				}

			private:
				Array<Array<Entry>> &_buckets;
				size_t _slotIndex;
				size_t _bucketIndex;
			};

			void put(size_t slotIndex, const String &placeholder, Attachment *attachment);

			Attachment *get(size_t slotIndex, const String &placeholder);

			void remove(size_t slotIndex, const String &placeholder);

			Entries getEntries();

		protected:
			AttachmentMap();

		private:
			int findInBucket(Array<Entry> &, const String &placeholder);

			Array<Array<Entry>> _buckets;
		};

		explicit Skin(const String &name);

		~Skin();

		/// Adds an attachment to the skin for the specified slot index and placeholder name.
		/// If the placeholder name already exists for the slot, the previous value is replaced.
		void setAttachment(size_t slotIndex, const String &placeholder, Attachment *attachment);

		/// Returns the attachment for the specified slot index and placeholder name, or NULL.
		Attachment *getAttachment(size_t slotIndex, const String &placeholder);

		// Removes the attachment from the skin.
		void removeAttachment(size_t slotIndex, const String &placeholder);

		/// Finds the placeholder names for a given slot. The results are added to the passed array.
		/// @param slotIndex The target slotIndex. To find the slot index, use SkeletonData::findSlot and SlotData::getIndex.
		/// @param names Found placeholder names will be added to this array.
		void findNamesForSlot(size_t slotIndex, Array<String> &names);

		/// Finds the attachments for a given slot. The results are added to the passed array of Attachments.
		/// @param slotIndex The target slotIndex. To find the slot index, use SkeletonData::findSlot and SlotData::getIndex.
		/// @param attachments Found Attachments will be added to this array.
		void findAttachmentsForSlot(size_t slotIndex, Array<Attachment *> &attachments);

		const String &getName();

		/// Adds all attachments, bones, and constraints from the specified skin to this skin.
		void addSkin(Skin &other);

		/// Adds all attachments, bones, and constraints from the specified skin to this skin. Attachments are deep copied.
		void copySkin(Skin &other);

		AttachmentMap::Entries getAttachments();

		Array<BoneData *> &getBones();

		Array<ConstraintData *> &getConstraints();

		Color &getColor() {
			return _color;
		}

	private:
		const String _name;
		AttachmentMap _attachments;
		Array<BoneData *> _bones;
		Array<ConstraintData *> _constraints;
		Color _color;

		/// Attach all attachments from this skin if the corresponding attachment from the old skin is currently attached.
		void attachAll(Skeleton &skeleton, Skin &oldSkin);
	};
}

#endif /* Spine_Skin_h */
