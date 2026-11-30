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

import spine.animation.Timeline;
import spine.Event;
import spine.Skeleton;

/** Fires an spine.Event when specific animation times are reached. */
class EventTimeline extends Timeline {
	/** The event for each frame. */
	public var events:Array<Event>;

	public function new(frameCount:Int) {
		super(frameCount, Property.event);
		events = new Array<Event>();
		events.resize(frameCount);
		this.instant = true;
	}

	public override function getFrameCount():Int {
		return frames.length;
	}

	/** Sets the time and event for the specified frame.
	 * @param frame Between 0 and frameCount, inclusive. */
	public function setFrame(frame:Int, event:Event):Void {
		frames[frame] = event.time;
		events[frame] = event;
	}

	/** Fires events for frames > lastTime and <= time. */
	public function apply(skeleton:Skeleton, lastTime:Float, time:Float, firedEvents:Array<Event>, alpha:Float, from:MixFrom, add:Bool, out:Bool,
			appliedPose:Bool) {
		if (firedEvents == null)
			return;

		var frameCount:Int = frames.length;

		if (lastTime > time) { // Apply events after lastTime for looped animations.
			apply(skeleton, lastTime, 2147483647, firedEvents, alpha, from, add, out, appliedPose);
			lastTime = -1;
		} else if (lastTime >= frames[frameCount - 1]) // Last time is after last frame.
			return;
		if (time < frames[0])
			return;

		var frame:Int;
		var i:Int = 0;
		if (lastTime >= frames[0]) {
			i = Timeline.search1(frames, lastTime) + 1;
			var frameTime:Float = frames[i];
			while (i > 0) // Fire multiple events with the same frame.
			{
				if (frames[i - 1] != frameTime)
					break;
				i--;
			}
		}
		while (i < frameCount && time >= frames[i]) {
			firedEvents.push(this.events[i]);
			i++;
		}
	}
}
