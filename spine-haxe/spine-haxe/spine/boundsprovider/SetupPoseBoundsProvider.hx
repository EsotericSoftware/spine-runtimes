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

package spine.boundsprovider;

import spine.animation.AnimationState;
import spine.boundsprovider.BoundsProvider.BoundsGameObject;
import spine.boundsprovider.BoundsProvider.BoundsRectangle;

/** A bounds provider that calculates the bounding box from the setup pose. */
class SetupPoseBoundsProvider extends BoundsProvider {
	private var clipping:Bool;

	/**
	 * @param clipping If true, clipping attachments are used to compute the bounds. False, by default.
	 */
	public function new(clipping = false) {
		this.clipping = clipping;
	}

	public function calculateBounds(gameObject:BoundsGameObject, out:BoundsRectangle):BoundsRectangle {
		var prevSkeleton = gameObject.skeleton;
		if (prevSkeleton == null) {
			zeroRectangle(out);
			return out;
		}

		// Make a copy of  skeleton as this might be called while
		// the skeleton in the GameObject has already been heavily modified. We can not
		// reconstruct that state.
		var skeleton = new Skeleton(prevSkeleton.data);
		skeleton.scaleX = prevSkeleton.scaleX;
		skeleton.scaleY = prevSkeleton.scaleY * Bone.yDir;
		skeleton.setupPose();
		skeleton.updateWorldTransform(Physics.update);
		var newBounds = skeleton.getBounds(clipping ? new SkeletonClipping() : null);
		if (newBounds.width == Math.NEGATIVE_INFINITY) {
			zeroRectangle(out);
			return out;
		}
		out.x = newBounds.x;
		out.y = newBounds.y;
		out.width = newBounds.width;
		out.height = newBounds.height;
		return out;
	}
}
