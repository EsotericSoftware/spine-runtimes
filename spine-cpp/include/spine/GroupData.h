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

#include <spine/BlendMode.h>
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

		/// The slot used as this group's clip source, or NULL if clipping is disabled or getClipGroup() is the source.
		SlotData *getClipSlot();

		/// Also clears the clip group.
		void setClipSlot(SlotData *clipSlot);

		/// The group used as this group's clip source, or NULL if clipping is disabled or getClipSlot() is the source.
		GroupData *getClipGroup();

		/// Also clears the clip slot.
		void setClipGroup(GroupData *clipGroup);

		/// When true, the group's slots are rendered to a buffer and combined so tinting, opacity, and clipping apply to the group
		/// as a whole.
		bool getCombine();
		void setCombine(bool combine);

		/// The blend mode for drawing the group when it is combined. The group's slots are drawn with their own blend modes to the
		/// group's buffer, which is drawn with this blend mode. A special mode blends the group with what a combined group earlier
		/// in its slots' or attachments' groups has drawn below it, else getBlendFallback() is used. BlendMode_Hidden doesn't draw
		/// the attachments in the group, combined or not, eg for a clip group.
		BlendMode getBlendMode();

		void setBlendMode(BlendMode blendMode);

		/// The blend mode used instead of a special getBlendMode() when the group isn't in another combined group, or the renderer
		/// doesn't support the mode or combined groups: a simple mode, or BlendMode_Hidden to not draw the group's slots.
		BlendMode getBlendFallback();

		/// Returns false and changes nothing for a special blend mode (the reference runtime throws).
		bool setBlendFallback(BlendMode blendFallback);

		/// For a special getBlendMode(): when false, nothing is drawn where the enclosing combined group has drawn nothing below
		/// this group. When true, the group is drawn as normal there. Canvas renderers always draw it there.
		bool getBlendSpill();
		void setBlendSpill(bool blendSpill);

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
		bool _combine, _clipInverse, _clipLuminance, _blendSpill;
		BlendMode _blendMode, _blendFallback;
		bool _visible;
	};
}

#endif /* Spine_GroupData_h */
