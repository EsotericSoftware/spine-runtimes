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

#ifndef Spine_GroupData_h
#define Spine_GroupData_h

#include <spine/PosedData.h>
#include <spine/GroupPose.h>

namespace spine {
	class SlotData;

	/// Stores the setup pose for a Group.
	class SP_API GroupData : public PosedDataGeneric<GroupPose> {
		friend class SkeletonJson;
		friend class SkeletonBinary;

	public:
		GroupData(int index, const String &name);

		/// The SkeletonData::getGroups() and Skeleton::getGroups() index of this group.
		int getIndex();

		/// The slot used as this group's clip source, or NULL if clipping is disabled or getClipGroup() is the source. The slot's
		/// attachment is also drawn unless it is hidden (Slot::isHidden()).
		SlotData *getClipSlot();

		/// Also clears the clip group.
		void setClipSlot(SlotData *clipSlot);

		/// The group used as this group's clip source, or NULL if clipping is disabled or getClipSlot() is the source. The source
		/// is all slots or attachments in the clip group. Members are also drawn unless they are hidden (Slot::isHidden()), eg by
		/// the clip group's blend mode.
		GroupData *getClipGroup();

		/// Also clears the clip slot.
		void setClipGroup(GroupData *clipGroup);

		/// When true, the group's slots are rendered to a buffer and combined so tinting, opacity, and clipping apply to the group
		/// as a whole. The buffer is drawn with the GroupPose blend mode.
		bool getCombine();
		void setCombine(bool combine);

		/// When true, pixels outside the clip source are kept instead of pixels inside it.
		bool getClipInverse();
		void setClipInverse(bool clipInverse);

		/// When true, the clip source's luminance is the coverage instead of its alpha.
		bool getClipLuminance();
		void setClipLuminance(bool clipLuminance);

		/// False if the group was hidden in Spine and nonessential data was exported. Does not affect runtime rendering.
		bool getVisible();
		void setVisible(bool visible);

	private:
		const int _index;
		SlotData *_clipSlot;
		GroupData *_clipGroup;
		bool _combine, _clipInverse, _clipLuminance;
		bool _visible;
	};
}

#endif /* Spine_GroupData_h */
