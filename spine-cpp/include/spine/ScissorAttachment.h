/******************************************************************************
 * Spine Runtimes License Agreement
 * Last updated April 5, 2025. Replaces all prior versions.
 *
 * Copyright (c) 2013-2025, Esoteric Software LLC
 *
 * Integration of the Spine Runtimes into software or otherwise creating
 * derivative works of the Spine Runtimes is permitted under the terms and
 * conditions of Section 2 of the Spine Editor License Agreement:
 * http://esotericsoftware.com/spine-editor-license
 *
 * Otherwise, it is permitted to integrate the Spine Runtimes into software
 * or otherwise create derivative works of the Spine Runtimes (collectively,
 * "Products"), provided that each user of the Products must obtain their own
 * Spine Editor license and redistribution of the Products in any form must
 * include this license and copyright notice.
 *
 * THE SPINE RUNTIMES ARE PROVIDED BY ESOTERIC SOFTWARE LLC "AS IS" AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL ESOTERIC SOFTWARE LLC BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES,
 * BUSINESS INTERRUPTION, OR LOSS OF USE, DATA, OR PROFITS) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THE SPINE RUNTIMES, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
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
		/// Block offsets.
		static const int WIDTH = 0, HEIGHT = 1;

		explicit ScissorAttachment(const String &name);
		virtual ~ScissorAttachment();

		/// Computes the world rectangle for the slot's pose as the bottom left and top right corners in skeleton axes.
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
