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
import spine.Skeleton;
import spine.Slot;

/** Changes a subset of a skeleton's spine.Skeleton.drawOrder. */
class DrawOrderFolderTimeline extends Timeline {
	public static final propertyID = Property.drawOrderFolder;

	private var slots:Array<Int>;
	private var inFolder:Array<Bool>;
	private var drawOrders:Array<Array<Int>>;

	/** @param slots spine.Skeleton.slots indices controlled by this timeline, in setup order.
	 * @param slotCount The maximum number of slots in the skeleton. */
	public function new(frameCount:Int, slots:Array<Int>, slotCount:Int) {
		super(frameCount, ...DrawOrderFolderTimeline.getPropertyIds(slots));
		this.slots = slots;
		drawOrders = new Array<Array<Int>>();
		drawOrders.resize(frameCount);
		inFolder = new Array<Bool>();
		inFolder.resize(slotCount);
		for (i in 0...slotCount)
			inFolder[i] = false;
		for (i in slots)
			inFolder[i] = true;
		this.instant = true;
	}

	private static function getPropertyIds(slots:Array<Int>):Array<String> {
		var n = slots.length;
		var ids = new Array();
		for (i in 0...n)
			ids[i] = propertyID + "|" + slots[i];
		return ids;
	}

	public var frameCount(get, never):Int;

	private function get_frameCount():Int {
		return frames.length;
	}

	/** The spine.Skeleton.slots indices that this timeline affects, in setup order. */
	public function getSlots():Array<Int> {
		return slots;
	}

	/** The draw order for each frame. See setFrame(). */
	public function getDrawOrders():Array<Array<Int>> {
		return drawOrders;
	}

	/** Sets the time and draw order for the specified frame.
	 * @param frame Between 0 and frameCount, inclusive.
	 * @param time The frame time in seconds.
	 * @param drawOrder Ordered getSlots() indices, or null to use setup pose order. */
	public function setFrame(frame:Int, time:Float, drawOrder:Array<Int>):Void {
		frames[frame] = time;
		drawOrders[frame] = drawOrder;
	}

	public function apply(skeleton:Skeleton, lastTime:Float, time:Float, events:Array<Event>, alpha:Float, from:MixFrom, add:Bool, out:Bool, appliedPose:Bool) {
		if (out) {
			if (from != MixFrom.current)
				setupApply(skeleton, appliedPose);
		} else if (time < frames[0]) {
			if (from != MixFrom.current)
				setupApply(skeleton, appliedPose);
		} else {
			var order = drawOrders[Timeline.search1(frames, time)];
			if (order == null)
				setupApply(skeleton, appliedPose);
			else
				orderApply(skeleton, order, appliedPose);
		}
	}

	private function setupApply(skeleton:Skeleton, appliedPose:Bool):Void {
		var drawOrder = appliedPose ? skeleton.drawOrder.appliedPose : skeleton.drawOrder.pose;
		var allSlots = skeleton.slots;
		var found = 0, done = slots.length;
		var i = 0;
		while (true) {
			if (inFolder[drawOrder[i].data.index]) {
				drawOrder[i] = allSlots[slots[found]];
				found++;
				if (found == done)
					break;
			}
			i++;
		}
	}

	private function orderApply(skeleton:Skeleton, order:Array<Int>, appliedPose:Bool):Void {
		var drawOrder = appliedPose ? skeleton.drawOrder.appliedPose : skeleton.drawOrder.pose;
		var allSlots = skeleton.slots;
		var found = 0, done = slots.length;
		var i = 0;
		while (true) {
			if (inFolder[drawOrder[i].data.index]) {
				drawOrder[i] = allSlots[slots[order[found]]];
				found++;
				if (found == done)
					break;
			}
			i++;
		}
	}
}
