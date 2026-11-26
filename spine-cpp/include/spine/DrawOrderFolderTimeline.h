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

#ifndef Spine_DrawOrderFolderTimeline_h
#define Spine_DrawOrderFolderTimeline_h

#include <spine/Timeline.h>

namespace spine {
	class Slot;

	/// Changes a subset of the Skeleton::getDrawOrder() draw order.
	class SP_API DrawOrderFolderTimeline : public Timeline {
		RTTI_DECL

	public:
		/// @param slots Skeleton::getSlots() indices controlled by this timeline, in setup order.
		/// @param slotCount The maximum number of slots in the skeleton.
		DrawOrderFolderTimeline(size_t frameCount, Array<int> &slots, size_t slotCount);

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

		size_t getFrameCount();

		/// The Skeleton::getSlots() indices that this timeline affects, in setup order.
		Array<int> &getSlots();

		/// The draw order for each frame. An empty array uses the setup pose order. See setFrame().
		Array<Array<int>> &getDrawOrders();

		/// Sets the time and draw order for the specified frame.
		/// @param frame Between 0 and frameCount, inclusive.
		/// @param time The frame time in seconds.
		/// @param drawOrder Ordered getSlots() indices, or NULL to use setup pose order.
		void setFrame(size_t frame, float time, Array<int> *drawOrder);

	private:
		void setup(Slot **pose, Slot **setup);

		Array<int> _slots;
		Array<bool> _inFolder;
		Array<Array<int>> _drawOrders;
	};
}

#endif /* Spine_DrawOrderFolderTimeline_h */
