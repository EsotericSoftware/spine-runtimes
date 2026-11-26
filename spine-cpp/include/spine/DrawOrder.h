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

#ifndef Spine_DrawOrder_h
#define Spine_DrawOrder_h

#include <spine/Array.h>
#include <spine/SpineObject.h>

namespace spine {
	class Slot;

	/// Stores the skeleton's draw order, which is the order that each slot's attachment is rendered.
	class SP_API DrawOrder : public SpineObject {
		friend class Skeleton;

		friend class DrawOrderTimeline;

		friend class DrawOrderFolderTimeline;

		friend class Slider;

	public:
		explicit DrawOrder(Array<Slot *> &setupPose);

		/// Sets the unconstrained draw order to the setup pose order.
		void setupPose();

		/// The unconstrained draw order, set by animations and application code.
		Array<Slot *> &getPose();

		/// The constrained draw order for rendering. If no constraints modify the draw order, this is the same as getPose().
		/// Otherwise it is a copy of getPose() modified by constraints.
		Array<Slot *> &getAppliedPose();

		/// Sets the applied pose to the unconstrained pose.
		void unconstrained();

		/// Returns the constrained draw order for a constraint to modify. The first time this is called after
		/// Skeleton::updateWorldTransform(Physics), the constrained draw order becomes the applied pose.
		/// @param copy True to copy the unconstrained draw order to the constrained draw order, false when all entries will be
		/// replaced.
		Array<Slot *> &constrain(bool copy);

	private:
		Array<Slot *> &_setupPose;
		Array<Slot *> _pose;
		Array<Slot *> _constrainedPose;
		Array<Slot *> *_appliedPose;
	};
}

#endif /* Spine_DrawOrder_h */
