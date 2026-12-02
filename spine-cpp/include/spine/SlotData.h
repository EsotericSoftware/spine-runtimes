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

#ifndef Spine_SlotData_h
#define Spine_SlotData_h

#include <spine/BlendMode.h>
#include <spine/PosedData.h>
#include <spine/Array.h>
#include <spine/SpineString.h>
#include <spine/RTTI.h>
#include <spine/SlotPose.h>

namespace spine {
	class BoneData;
	class GroupData;

	/// Stores the setup pose for a Slot.
	class SP_API SlotData : public PosedDataGeneric<SlotPose> {
		friend class SkeletonBinary;
		friend class SkeletonJson;
		friend class PathConstraint;
		friend class AttachmentTimeline;
		friend class RGBATimeline;
		friend class RGBTimeline;
		friend class AlphaTimeline;
		friend class RGBA2Timeline;
		friend class RGB2Timeline;
		friend class DeformTimeline;
		friend class DrawOrderTimeline;
		friend class EventTimeline;
		friend class IkConstraintTimeline;
		friend class PathConstraintMixTimeline;
		friend class PathConstraintPositionTimeline;
		friend class PathConstraintSpacingTimeline;
		friend class ScaleTimeline;
		friend class ShearTimeline;
		friend class TransformConstraintTimeline;
		friend class TranslateTimeline;
		friend class TwoColorTimeline;
		friend class Slot;

	public:
		SlotData(int index, const String &name, BoneData &boneData);

		/// The Skeleton::getSlots() index for this slot.
		int getIndex();

		/// The bone this slot belongs to.
		BoneData &getBoneData();

		void setAttachmentName(const String &attachmentName);

		/// The name of the attachment that is visible for this slot in the setup pose, or empty if no attachment is visible.
		const String &getAttachmentName();

		/// Ordered group memberships, outer to inner.
		Array<GroupData *> &getGroups();

		/// The blend mode for drawing the slot's attachment. BlendMode_Hidden doesn't draw it, eg for a group's clip source. A
		/// special mode blends the attachment with what the slot's innermost combined group has drawn below it, else
		/// getBlendFallback() is used.
		BlendMode getBlendMode();
		void setBlendMode(BlendMode blendMode);

		/// The blend mode used instead of a special getBlendMode() when the slot isn't in a combined group, or the renderer doesn't
		/// support the mode or combined groups: a simple mode, or BlendMode_Hidden to not draw the attachment.
		BlendMode getBlendFallback();

		/// Returns false and changes nothing for a special blend mode (the reference runtime throws).
		bool setBlendFallback(BlendMode blendFallback);

		/// For a special getBlendMode(): when false, nothing is drawn where the combined group has drawn nothing below the
		/// attachment. When true, the attachment is drawn as normal there. Canvas renderers always draw it there.
		bool getBlendSpill();
		void setBlendSpill(bool blendSpill);

		/// False if the slot was hidden in Spine and nonessential data was exported. Does not affect runtime rendering.
		bool getVisible();
		void setVisible(bool visible);

	private:
		const int _index;
		BoneData &_boneData;
		Array<GroupData *> _groups;
		String _attachmentName;
		BlendMode _blendMode, _blendFallback;
		bool _blendSpill;
		bool _visible;
	};
}

#endif /* Spine_SlotData_h */
