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

#ifndef Spine_ScissorAttachment_h
#define Spine_ScissorAttachment_h

#include <spine/Attachment.h>
#include <spine/Color.h>

namespace spine {
	class SlotData;
	class Skeleton;
	class Slot;

	/// An attachment that clips rendering to an axis aligned rectangle, from its slot to the end slot.
	class SP_API ScissorAttachment : public Attachment {
		friend class SkeletonBinary;
		friend class SkeletonJson;

		RTTI_DECL

	public:
		/// Block indices.
		static const int WIDTH = 0, HEIGHT = 1;

		explicit ScissorAttachment(const String &name);
		virtual ~ScissorAttachment();

		/// Computes the world rectangle for the slot's pose. The slot's attachment must be this attachment.
		/// @param rectangle Receives the corners x1, y1, x2, y2 at the offset. A negative skeleton scale gives x1 > x2 or y1 > y2.
		void computeWorldRectangle(Skeleton &skeleton, Slot &slot, float *rectangle, int offset);

		/// Clipping is performed between the scissor's slot and the end slot. If NULL, clipping is done until the end of the
		/// skeleton's rendering.
		SlotData *getEndSlot();
		void setEndSlot(SlotData *endSlot);

		/// The bottom left corner's x position relative to the bone's world position, in skeleton axes.
		float getX();
		void setX(float x);

		/// The bottom left corner's y position relative to the bone's world position, in skeleton axes.
		float getY();
		void setY(float y);

		/// The setup pose width.
		float getWidth();
		void setWidth(float width);

		/// The setup pose height.
		float getHeight();
		void setHeight(float height);

		/// The setup width and height.
		virtual Array<float> &getSetupBlock() override;
		virtual bool hasSetupBlock() override;

		/// The color of the scissor attachment as it was in Spine, or a default color if nonessential data was not exported.
		Color &getColor();

		virtual Attachment &copy() override;

	private:
		SlotData *_endSlot;
		float _x, _y;
		Array<float> _setupBlock;
		Color _color;
	};
}

#endif /* Spine_ScissorAttachment_h */
