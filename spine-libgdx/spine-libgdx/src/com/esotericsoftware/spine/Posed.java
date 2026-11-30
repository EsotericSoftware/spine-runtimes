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

/** The base class for an object with a number of poses:
 * <ul>
 * <li>{@link #data}: The setup pose.
 * <li>{@link #pose}: The unconstrained pose. Set by animations and application code.
 * <li>{@link #appliedPose}: The pose to use for rendering. Possibly modified by constraints.
 * </ul>
 */
abstract public class Posed< //
	D extends PosedData<P>, //
	P extends Pose> {

	final D data;
	final P pose, constrainedPose;
	P appliedPose;

	protected Posed (D data, P pose, P constrainedPose) {
		if (data == null) throw new IllegalArgumentException("data cannot be null.");
		this.data = data;
		this.pose = pose;
		this.constrainedPose = constrainedPose;
		appliedPose = pose;
	}

	/** Sets the unconstrained pose to the setup pose. */
	public void setupPose () {
		pose.set(data.setupPose);
	}

	/** The setup pose data. May be shared with multiple instances. */
	public D getData () {
		return data;
	}

	/** The unconstrained pose for this object, set by animations and application code. */
	public P getPose () {
		return pose;
	}

	/** The pose to use for rendering. If no constraints modified this pose during the last
	 * {@link Skeleton#updateWorldTransform(Physics)}, this is the same as {@link #pose}. Otherwise it is a copy of {@link #pose}
	 * modified by constraints. Which pose is applied can change each time the world transform is updated, so the applied pose
	 * should not be kept across updates. */
	public P getAppliedPose () {
		return appliedPose;
	}

	/** Sets the applied pose to the unconstrained pose. */
	void unconstrained () {
		appliedPose = pose;
	}

	/** Returns the constrained pose for a constraint to modify. The first time this is called after
	 * {@link Skeleton#updateWorldTransform(Physics)}, the unconstrained pose is copied to the constrained pose, which becomes the
	 * applied pose. */
	P constrain (Skeleton skeleton) {
		if (appliedPose == pose) {
			resetConstrained(skeleton);
			appliedPose = constrainedPose;
			skeleton.constrained.add(this);
		}
		return constrainedPose;
	}

	/** Copies the unconstrained pose to the constrained pose. */
	void resetConstrained (Skeleton skeleton) {
		constrainedPose.set(pose);
	}

	public String toString () {
		return data.name;
	}
}
