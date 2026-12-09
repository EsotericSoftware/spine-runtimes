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

#ifndef SPINE_SLOTPOSE_H_
#define SPINE_SLOTPOSE_H_

#include <spine/SpineObject.h>
#include <spine/RTTI.h>
#include <spine/Pose.h>
#include <spine/BlendPose.h>
#include <spine/Color.h>
#include <spine/Array.h>

namespace spine {
	class Attachment;
	class VertexAttachment;

	/// Stores a slot's pose.
	class SP_API SlotPose : public BlendPose, public Pose<SlotPose> {
		friend class Slot;
		friend class SlotCurveTimeline;
		friend class DeformTimeline;
		friend class RGBATimeline;
		friend class RGBTimeline;
		friend class AlphaTimeline;
		friend class RGBA2Timeline;
		friend class RGB2Timeline;
		friend class PathConstraint;
		friend class SkeletonJson;
		friend class SkeletonBinary;
		friend class AnimationState;
		friend class SlotRGBATimeline;
		friend class SlotRGBTimeline;
		friend class SlotAlphaTimeline;
		friend class SlotRGBA2Timeline;
		friend class SlotRGB2Timeline;
		friend class Skeleton;

	protected:
		Color _color;
		Color _darkColor;
		bool _hasDarkColor;
		Attachment *_attachment;
		int _sequenceIndex;
		Array<float> *_deform;///< &_deformOwned or a constrained pose alias.
		Array<float> _deformOwned;
		Array<float> *_block;///< The attachment's setup block (read only), &_blockOwned, a constrained pose alias, or NULL.
		Array<float> _blockOwned;
		Array<float> _noBlock;///< Returned by getBlock() when there is no block, so no shared empty array can be modified.

		void set(SlotPose &pose, bool copyDeform);

	private:
		// Not copyable: the deform and block pointers can point into the pose itself. Use set() instead.
		SlotPose(const SlotPose &);
		SlotPose &operator=(const SlotPose &);

	public:
		SlotPose();
		virtual ~SlotPose();

		virtual void set(SlotPose &pose) override;

		/// The color used to tint the slot's attachment. If a dark color is set, this is used as the light color for two color
		/// tinting.
		Color &getColor();

		/// The dark color used to tint the slot's attachment for two color tinting. The dark
		/// color's alpha is not used.
		Color &getDarkColor();

		/// Returns true if this slot has a dark color.
		bool hasDarkColor();

		void setHasDarkColor(bool hasDarkColor);

		/// The current attachment for the slot, or null if the slot has no attachment.
		Attachment *getAttachment();

		/// Sets the slot's attachment and, if the attachment changed, resets sequenceIndex and clears the deform.
		/// The deform is not cleared if the old attachment has the same VertexAttachment::getTimelineAttachment() as the
		/// specified attachment.
		void setAttachment(Attachment *attachment);

		/// The index of the texture region to display when the slot's attachment has a Sequence. -1 represents the
		/// Sequence::getSetupIndex().
		int getSequenceIndex();
		void setSequenceIndex(int sequenceIndex);

		/// Values to deform the slot's attachment. For an unweighted mesh, the entries are local positions for each vertex. For a
		/// weighted mesh, the entries are an offset for each vertex which will be added to the mesh's local vertex positions.
		///
		/// See VertexAttachment::computeWorldVertices() and DeformTimeline.
		Array<float> &getDeform();

		/// @param copy False when all values will be replaced, so an aliased deform is not copied.
		Array<float> &writableDeform(bool copy);

		/// The values of the attachment's keyable properties for this slot: the attachment's Attachment::getSetupBlock() until a
		/// value is written, then the slot's own copy. Empty when the attachment has no keyable properties (see hasBlock()). Don't
		/// modify it: use setBlockValue() or writableBlock().
		Array<float> &getBlock();

		/// False when the slot has no block, ie the attachment has no keyable properties or there is no attachment.
		bool hasBlock();

		/// Writes a keyable property for this slot (writableBlock()), overriding the setup value as timelines do. The block index
		/// addresses the property, eg stroke.getBlockIndex() + Stroke::WIDTH, Style::getBlockFeather(), or
		/// ScissorAttachment::WIDTH.
		void setBlockValue(int blockIndex, float value);

		/// Ensures the block is the slot's own writable copy, copying setup values on first use (copy on write).
		Array<float> &writableBlock();

		/// Sets the block to setup pose values.
		void setupPoseBlock();
	};
}

#endif /* SPINE_SLOTPOSE_H_ */