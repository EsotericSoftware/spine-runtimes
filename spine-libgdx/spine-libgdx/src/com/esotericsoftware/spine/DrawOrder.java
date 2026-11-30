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

package com.esotericsoftware.spine;

import com.badlogic.gdx.utils.Array;

/** Stores the skeleton's draw order, which is the order that each slot's attachment is rendered. */
public class DrawOrder {
	final Array<Slot> setupPose, pose, constrainedPose;
	Array<Slot> appliedPose;

	DrawOrder (Array<Slot> setupPose) {
		this.setupPose = setupPose;
		pose = new Array(setupPose);
		constrainedPose = new Array(true, 0, Slot[]::new);
		appliedPose = pose;
	}

	/** Sets the unconstrained draw order to the setup pose order. */
	public void setupPose () {
		System.arraycopy(setupPose.items, 0, pose.setSize(setupPose.size), 0, setupPose.size);
	}

	/** The unconstrained draw order, set by animations and application code. */
	public Array<Slot> getPose () {
		return pose;
	}

	/** The draw order for rendering. If no constraints modified the draw order during the last
	 * {@link Skeleton#updateWorldTransform(Physics)}, this is the same as {@link #pose}. Otherwise it is a copy of {@link #pose}
	 * modified by constraints. Should not be kept across updates. */
	public Array<Slot> getAppliedPose () {
		return appliedPose;
	}

	/** See {@link Posed#unconstrained()}. */
	void unconstrained () {
		appliedPose = pose;
	}

	/** See {@link Posed#constrain(Skeleton)}.
	 * @param copy False when all values will be replaced, so the unconstrained pose is not copied. */
	Array<Slot> constrain (boolean copy) {
		if (appliedPose == pose) {
			if (copy)
				System.arraycopy(pose.items, 0, constrainedPose.setSize(pose.size), 0, pose.size);
			else
				constrainedPose.setSize(pose.size);
			appliedPose = constrainedPose;
		}
		return constrainedPose;
	}
}
