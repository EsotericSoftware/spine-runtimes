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

#ifndef Spine_Attachment_h
#define Spine_Attachment_h

#include <spine/Array.h>
#include <spine/RTTI.h>
#include <spine/SpineObject.h>
#include <spine/SpineString.h>

namespace spine {
	class GroupData;
	class Slot;

	/// The base class for all attachments. Multiple Skeleton instances, slots, or skins can use the same attachments.
	class SP_API Attachment : public SpineObject {
		RTTI_DECL_NOPARENT

	public:
		explicit Attachment(const String &name);

		virtual ~Attachment();

		/// Ordered group memberships, outer to inner. Only used if hasGroups() is true, else the attachment inherits the slot's groups.
		Array<GroupData *> &getGroups();

		/// False means the attachment inherits its slot's groups. True with an empty array means no group memberships.
		bool hasGroups() const;

		void setGroups(Array<GroupData *> &groups);
		void clearGroups();

		const String &getName() const;

		/// Returns a unique ID for this attachment.
		int getId() const;

		virtual Attachment &copy() = 0;

		Attachment *getTimelineAttachment();

		void setTimelineAttachment(Attachment *attachment);

		Array<int> &getTimelineSlots();

		void setTimelineSlots(Array<int> &timelineSlots);

		/// Returns true if the slotIndex or any getTimelineSlots() have an attachment whose getTimelineAttachment() is this attachment.
		/// @param slots The Skeleton::getSlots().
		/// @param slotIndex The timeline's primary slot index.
		bool isTimelineActive(Array<Slot *> &slots, int slotIndex, bool appliedPose);

		/// The setup values of the attachment's keyable properties, or an empty array if the attachment has none.
		virtual Array<float> &getSetupBlock();

		/// False if the attachment has no keyable properties, in which case getSetupBlock() is empty.
		virtual bool hasSetupBlock();

		int getRefCount();

		void reference();

		void dereference();

	protected:
		void copyTo(Attachment &other);

	private:
		const String _name;
		const int _id;
		Array<GroupData *> _groups;
		bool _hasGroups;
		Array<float> _noSetupBlock;///< Returned by the base getSetupBlock(), so no shared empty array can be modified.
		Attachment *_timelineAttachment;
		Array<int> _timelineSlots;
		int _refCount;

		static int getNextID();
	};
}

#endif /* Spine_Attachment_h */
