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
import spine.attachments.Attachment;
import spine.attachments.VertexAttachment;
import spine.Event;
import spine.Skeleton;
import spine.Slot;

/** Changes a slot's spine.Slot.deform to deform a spine.attachments.VertexAttachment. */
class DeformTimeline extends CurveTimeline implements SlotTimeline {
	public final slotIndex:Int;

	/** The attachment that will be deformed.
	 *
	 * @see spine.attachments.VertexAttachment.getTimelineAttachment() */
	public final attachment:VertexAttachment;

	/** The vertices for each frame. */
	public final vertices:Array<Array<Float>>;

	public function new(frameCount:Int, bezierCount:Int, slotIndex:Int, attachment:VertexAttachment) {
		super(frameCount, bezierCount, Property.deform + "|" + slotIndex + "|" + attachment.id);
		this.slotIndex = slotIndex;
		this.attachment = attachment;
		vertices = new Array<Array<Float>>();
		vertices.resize(frameCount);
		this.additive = true;
	}

	public function getSlotIndex():Int {
		return slotIndex;
	}

	public override function getFrameCount():Int {
		return frames.length;
	}

	/** Sets the time and vertices for the specified frame.
	 * @param frame Between 0 and frameCount, inclusive.
	 * @param time The frame time in seconds.
	 * @param verticesOrDeform Vertex positions for an unweighted VertexAttachment, or deform offsets if it has weights. */
	public function setFrame(frame:Int, time:Float, verticesOrDeform:Array<Float>):Void {
		frames[frame] = time;
		vertices[frame] = verticesOrDeform;
	}

	/** @param bezier The bezier index.
	 * @param frame The frame index.
	 * @param value Ignored (0 is used for a deform timeline).
	 * @param time1 The first time.
	 * @param value1 Ignored (0 is used for a deform timeline).
	 * @param cx1 The first control point x.
	 * @param cy1 The first control point y.
	 * @param cx2 The second control point x.
	 * @param cy2 The second control point y.
	 * @param time2 The second time.
	 * @param value2 Ignored (1 is used for a deform timeline). */
	public override function setBezier(bezier:Int, frame:Int, value:Float, time1:Float, value1:Float, cx1:Float, cy1:Float, cx2:Float, cy2:Float, time2:Float,
			value2:Float):Void {
		var i:Int = getFrameCount() + bezier * CurveTimeline.BEZIER_SIZE;
		if (value == 0)
			curves[frame] = CurveTimeline.BEZIER + i;
		var tmpx:Float = (time1 - cx1 * 2 + cx2) * 0.03,
			tmpy:Float = cy2 * 0.03 - cy1 * 0.06;
		var dddx:Float = ((cx1 - cx2) * 3 - time1 + time2) * 0.006,
			dddy:Float = (cy1 - cy2 + 0.33333333) * 0.018;
		var ddx:Float = tmpx * 2 + dddx, ddy:Float = tmpy * 2 + dddy;
		var dx:Float = (cx1 - time1) * 0.3 + tmpx + dddx * 0.16666667,
			dy:Float = cy1 * 0.3 + tmpy + dddy * 0.16666667;
		var x:Float = time1 + dx, y:Float = dy;
		var n:Int = i + CurveTimeline.BEZIER_SIZE;
		while (i < n) {
			curves[i] = x;
			curves[i + 1] = y;
			dx += ddx;
			dy += ddy;
			ddx += dddx;
			ddy += dddy;
			x += dx;
			y += dy;

			i += 2;
		}
	}

	/** Returns the interpolated percentage for the specified time.
	 * @param frame The frame before time. */
	private function getCurvePercent(time:Float, frame:Int):Float {
		var i:Int = Std.int(curves[frame]);
		var x:Float;
		switch (i) {
			case CurveTimeline.LINEAR:
				x = frames[frame];
				return (time - x) / (frames[frame + getFrameEntries()] - x);
			case CurveTimeline.STEPPED:
				return 0;
		}
		i -= CurveTimeline.BEZIER;
		if (curves[i] > time) {
			x = frames[frame];
			return curves[i + 1] * (time - x) / (curves[i] - x);
		}
		var n:Int = i + CurveTimeline.BEZIER_SIZE, y:Float;
		i += 2;
		while (i < n) {
			if (curves[i] >= time) {
				x = curves[i - 2];
				y = curves[i - 1];
				return y + (time - x) / (curves[i] - x) * (curves[i + 1] - y);
			}

			i += 2;
		}
		x = curves[n - 2];
		y = curves[n - 1];
		return y + (1 - y) * (time - x) / (frames[frame + getFrameEntries()] - x);
	}

	public function apply(skeleton:Skeleton, lastTime:Float, time:Float, events:Array<Event>, alpha:Float, from:MixFrom, add:Bool, out:Bool,
			appliedPose:Bool):Void {
		var slots = skeleton.slots;
		if (!attachment.isTimelineActive(slots, slotIndex, appliedPose))
			return;
		var timelineSlots = attachment.timelineSlots;

		if (time < frames[0]) {
			applyBeforeFirst(slots[slotIndex], appliedPose, alpha, from);
			for (i in 0...timelineSlots.length)
				applyBeforeFirst(slots[timelineSlots[i]], appliedPose, alpha, from);
			return;
		}

		var v1:Array<Float>, v2:Array<Float>;
		var percent:Float;
		if (time >= frames[frames.length - 1]) {
			percent = 0;
			v1 = vertices[frames.length - 1];
			v2 = null;
		} else {
			var frame = Timeline.search1(frames, time);
			percent = getCurvePercent(time, frame);
			v1 = vertices[frame];
			v2 = vertices[frame + 1];
		}

		var vertexCount = vertices[0].length;
		applyToSlot(slots[slotIndex], appliedPose, v1, v2, percent, vertexCount, alpha, from, add);
		for (i in 0...timelineSlots.length)
			applyToSlot(slots[timelineSlots[i]], appliedPose, v1, v2, percent, vertexCount, alpha, from, add);
	}

	private function applyBeforeFirst(slot:Slot, appliedPose:Bool, alpha:Float, from:MixFrom):Void {
		if (!slot.bone.active)
			return;
		var pose = appliedPose ? slot.appliedPose : slot.pose;
		if (pose.attachment == null || pose.attachment.timelineAttachment != attachment)
			return;
		var deform = pose.deform;
		if (deform.length == 0)
			from = MixFrom.setup;
		if (from == MixFrom.setup)
			deform.resize(0);
		else if (from == MixFrom.first) {
			if (alpha == 1) {
				deform.resize(0);
				return;
			}
			var vertexCount = vertices[0].length;
			ArrayUtils.resize(deform, vertexCount, 0);
			var vertexAttachment = cast(pose.attachment, VertexAttachment);
			if (vertexAttachment.bones == null) {
				var setupVertices = vertexAttachment.vertices;
				for (i in 0...vertexCount)
					deform[i] += (setupVertices[i] - deform[i]) * alpha;
			} else {
				alpha = 1 - alpha;
				for (i in 0...vertexCount)
					deform[i] *= alpha;
			}
		}
	}

	private function applyToSlot(slot:Slot, appliedPose:Bool, v1:Array<Float>, v2:Array<Float>, percent:Float, vertexCount:Int, alpha:Float, from:MixFrom,
			add:Bool):Void {
		if (!slot.bone.active)
			return;
		var pose = appliedPose ? slot.appliedPose : slot.pose;
		if (pose.attachment == null || pose.attachment.timelineAttachment != attachment)
			return;

		var vertexAttachment = cast(pose.attachment, VertexAttachment);
		var deform = pose.deform;
		if (deform.length == 0)
			from = MixFrom.setup;
		var fromSetup = from == MixFrom.setup;
		ArrayUtils.resize(deform, vertexCount, 0);

		if (v2 == null) { // Time is after last frame.
			if (alpha == 1) {
				if (add && !fromSetup) {
					if (vertexAttachment.bones == null) { // Unweighted vertex positions, no alpha.
						var setupVertices = vertexAttachment.vertices;
						for (i in 0...vertexCount)
							deform[i] += v1[i] - setupVertices[i];
					} else { // Weighted deform offsets, no alpha.
						for (i in 0...vertexCount)
							deform[i] += v1[i];
					}
				} else { // Vertex positions or deform offsets, no alpha.
					for (i in 0...vertexCount)
						deform[i] = v1[i];
				}
			} else if (fromSetup) {
				if (vertexAttachment.bones == null) { // Unweighted vertex positions, with alpha.
					var setupVertices = vertexAttachment.vertices;
					for (i in 0...vertexCount) {
						var setup = setupVertices[i];
						deform[i] = setup + (v1[i] - setup) * alpha;
					}
				} else { // Weighted deform offsets, with alpha.
					for (i in 0...vertexCount)
						deform[i] = v1[i] * alpha;
				}
			} else if (add) {
				if (vertexAttachment.bones == null) { // Unweighted vertex positions, with alpha.
					var setupVertices = vertexAttachment.vertices;
					for (i in 0...vertexCount)
						deform[i] += (v1[i] - setupVertices[i]) * alpha;
				} else { // Weighted deform offsets, with alpha.
					for (i in 0...vertexCount)
						deform[i] += v1[i] * alpha;
				}
			} else { // Vertex positions or deform offsets, with alpha.
				for (i in 0...vertexCount)
					deform[i] += (v1[i] - deform[i]) * alpha;
			}
		} else { // Between frames.
			if (alpha == 1) {
				if (add && !fromSetup) {
					if (vertexAttachment.bones == null) { // Unweighted vertex positions, no alpha.
						var setupVertices = vertexAttachment.vertices;
						for (i in 0...vertexCount) {
							var prev = v1[i];
							deform[i] += prev + (v2[i] - prev) * percent - setupVertices[i];
						}
					} else { // Weighted deform offsets, no alpha.
						for (i in 0...vertexCount) {
							var prev = v1[i];
							deform[i] += prev + (v2[i] - prev) * percent;
						}
					}
				} else if (percent == 0) {
					for (i in 0...vertexCount)
						deform[i] = v1[i];
				} else { // Vertex positions or deform offsets, no alpha.
					for (i in 0...vertexCount) {
						var prev = v1[i];
						deform[i] = prev + (v2[i] - prev) * percent;
					}
				}
			} else if (fromSetup) {
				if (vertexAttachment.bones == null) { // Unweighted vertex positions, with alpha.
					var setupVertices = vertexAttachment.vertices;
					for (i in 0...vertexCount) {
						var prev = v1[i], setup = setupVertices[i];
						deform[i] = setup + (prev + (v2[i] - prev) * percent - setup) * alpha;
					}
				} else { // Weighted deform offsets, with alpha.
					for (i in 0...vertexCount) {
						var prev = v1[i];
						deform[i] = (prev + (v2[i] - prev) * percent) * alpha;
					}
				}
			} else if (add) {
				if (vertexAttachment.bones == null) { // Unweighted vertex positions, with alpha.
					var setupVertices = vertexAttachment.vertices;
					for (i in 0...vertexCount) {
						var prev = v1[i];
						deform[i] += (prev + (v2[i] - prev) * percent - setupVertices[i]) * alpha;
					}
				} else { // Weighted deform offsets, with alpha.
					for (i in 0...vertexCount) {
						var prev = v1[i];
						deform[i] += (prev + (v2[i] - prev) * percent) * alpha;
					}
				}
			} else { // Vertex positions or deform offsets, with alpha.
				for (i in 0...vertexCount) {
					var prev = v1[i];
					deform[i] += (prev + (v2[i] - prev) * percent - deform[i]) * alpha;
				}
			}
		}
	}
}
