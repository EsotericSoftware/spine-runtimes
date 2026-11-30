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

package spine.animation;

import spine.Event;
import spine.PathConstraint;
import spine.Skeleton;

/** The base class for most spine.PhysicsConstraint timelines. */
abstract class PhysicsConstraintTimeline extends ConstraintTimeline1 {
	/**
	 * @param constraintIndex -1 for all physics constraints in the skeleton.
	 */
	public function new(frameCount:Int, bezierCount:Int, constraintIndex:Int, property:Property) {
		super(frameCount, bezierCount, constraintIndex, property);
	}

	public function apply(skeleton:Skeleton, lastTime:Float, time:Float, events:Array<Event>, alpha:Float, from:MixFrom, add:Bool, out:Bool, appliedPose:Bool) {
		if (add && !this.additive)
			add = false;
		if (constraintIndex == -1) {
			var value:Float = time >= frames[0] ? getCurveValue(time) : 0;
			for (constraint in skeleton.physics) {
				if (constraint.active && global(constraint.data)) {
					var pose = appliedPose ? constraint.appliedPose : constraint.pose;
					set(pose, getAbsoluteValue2(time, alpha, from, add, get(pose), get(constraint.data.setupPose), value));
				}
			}
		} else {
			var constraint = cast(skeleton.constraints[constraintIndex], PhysicsConstraint);
			if (constraint.active) {
				var pose = appliedPose ? constraint.appliedPose : constraint.pose;
				set(pose, getAbsoluteValue(time, alpha, from, add, get(pose), get(constraint.data.setupPose)));
			}
		}
	}

	abstract public function get(pose:PhysicsConstraintPose):Float;

	abstract public function set(pose:PhysicsConstraintPose, value:Float):Void;

	abstract public function global(constraint:PhysicsConstraintData):Bool;
}
