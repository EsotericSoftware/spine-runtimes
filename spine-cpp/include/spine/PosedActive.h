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

#ifndef Spine_PosedActive_h
#define Spine_PosedActive_h

#include <spine/dll.h>

namespace spine {
	/// A posed object that may be active or inactive.
	class SP_API PosedActive {
	protected:
		bool _active;

	public:
		PosedActive() : _active(false) {
		}
		virtual ~PosedActive() {
		}

		/// Returns false when this won't be updated by Skeleton::updateWorldTransform(Physics) because a skin is
		/// required and the active skin does not contain this item. See Skin::getBones(), Skin::getConstraints(),
		/// PosedData::getSkinRequired(), and Skeleton::updateActive().
		bool isActive() const {
			return _active;
		}

	protected:
		/// Set by Skeleton::updateActive() from the skin, PosedData::getSkinRequired() and the bones' active state. Not public,
		/// like the reference runtime (spine-libgdx has no setter): set the skeleton's skin and call Skeleton::updateActive()
		/// instead. A value set directly would be overwritten by the next updateActive().
		void setActive(bool active) {
			_active = active;
		}
	};
}

#endif /* Spine_PosedActive_h */