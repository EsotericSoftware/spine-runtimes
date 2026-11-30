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

import spine.attachments.Attachment;

/** Changes a slot's Slot#getSequenceIndex() for an attachment's Sequence. */
class SequenceTimeline extends Timeline implements SlotTimeline {
	static var ENTRIES = 3;
	static var MODE = 1;
	static var DELAY = 2;

	var slotIndex:Int;
	var attachment:Attachment;

	public function new(frameCount:Int, slotIndex:Int, attachment:Attachment) {
		super(frameCount, Std.string(Property.sequence)
			+ "|"
			+ Std.string(slotIndex)
			+ "|"
			+ Std.string(cast(attachment, HasSequence).sequence.id));
		this.slotIndex = slotIndex;
		this.attachment = attachment;
		this.instant = true;
	}

	public override function getFrameEntries():Int {
		return SequenceTimeline.ENTRIES;
	}

	public function getSlotIndex():Int {
		return this.slotIndex;
	}

	/** The attachment for which the sequenceIndex will be set.
	 * See VertexAttachment.timelineAttachment. */
	public function getAttachment():Attachment {
		return attachment;
	}

	/** Sets the time, mode, index, and frame time for the specified frame.
	 * @param frame Between 0 and frameCount, inclusive.
	 * @param time Seconds between frames. */
	public function setFrame(frame:Int, time:Float, mode:SequenceMode, index:Int, delay:Float) {
		frame *= SequenceTimeline.ENTRIES;
		frames[frame] = time;
		frames[frame + SequenceTimeline.MODE] = mode.value | (index << 4);
		frames[frame + SequenceTimeline.DELAY] = delay;
	}

	public function apply(skeleton:Skeleton, lastTime:Float, time:Float, events:Array<Event>, alpha:Float, from:MixFrom, add:Bool, out:Bool, appliedPose:Bool) {
		var slots = skeleton.slots;
		if (!attachment.isTimelineActive(slots, slotIndex, appliedPose))
			return;
		var timelineSlots = attachment.timelineSlots;

		if (out || time < frames[0]) {
			if (from != MixFrom.current) {
				setupPose(slots[slotIndex], appliedPose);
				for (i in 0...timelineSlots.length)
					setupPose(slots[timelineSlots[i]], appliedPose);
			}
			return;
		}

		var i = Timeline.search(frames, time, SequenceTimeline.ENTRIES);
		var before = frames[i];
		var modeAndIndex = Std.int(frames[i + SequenceTimeline.MODE]);
		var delay = frames[i + SequenceTimeline.DELAY];

		applyToSlot(slots[slotIndex], appliedPose, time, before, modeAndIndex, delay);
		for (j in 0...timelineSlots.length)
			applyToSlot(slots[timelineSlots[j]], appliedPose, time, before, modeAndIndex, delay);
	}

	private function setupPose(slot:Slot, appliedPose:Bool):Void {
		if (!slot.bone.active)
			return;
		var pose = appliedPose ? slot.appliedPose : slot.pose;
		if (pose.attachment == null || pose.attachment.timelineAttachment != attachment)
			return;
		pose.sequenceIndex = -1;
	}

	private function applyToSlot(slot:Slot, appliedPose:Bool, time:Float, before:Float, modeAndIndex:Int, delay:Float):Void {
		if (!slot.bone.active)
			return;
		var pose = appliedPose ? slot.appliedPose : slot.pose;
		if (pose.attachment == null || pose.attachment.timelineAttachment != attachment)
			return;

		var index = modeAndIndex >> 4,
			count = cast(pose.attachment, HasSequence).sequence.regions.length;
		var mode = SequenceMode.values[modeAndIndex & 0xf];
		if (mode != SequenceMode.hold) {
			index += Std.int(((time - before) / delay + 0.00001));
			switch (mode) {
				case SequenceMode.once:
					index = Std.int(Math.min(count - 1, index));
				case SequenceMode.loop:
					index %= count;
				case SequenceMode.pingpong:
					var n = (count << 1) - 2;
					index = n == 0 ? 0 : index % n;
					if (index >= count)
						index = n - index;
				case SequenceMode.onceReverse:
					index = Std.int(Math.max(count - 1 - index, 0));
				case SequenceMode.loopReverse:
					index = count - 1 - (index % count);
				case SequenceMode.pingpongReverse:
					var n = (count << 1) - 2;
					index = n == 0 ? 0 : (index + count - 1) % n;
					if (index >= count)
						index = n - index;
			}
		}
		pose.sequenceIndex = index;
	}
}
