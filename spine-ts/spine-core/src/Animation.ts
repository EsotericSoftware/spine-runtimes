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

import type { Attachment } from "./attachments/Attachment.js";
import type { HasSequence } from "./attachments/HasSequence.js";
import type { ScissorAttachment } from "./attachments/ScissorAttachment.js";
import { type Sequence, type SequenceMode, SequenceModeValues } from "./attachments/Sequence.js";
import type { VertexAttachment } from "./attachments/VertexAttachment.js";
import { BlendMode } from "./BlendMode.js";
import type { BlendPose } from "./BlendPose.js";
import type { Bone } from "./Bone.js";
import type { Inherit } from "./BoneData.js";
import type { BonePose } from "./BonePose.js";
import type { Event } from "./Event.js";
import type { GroupPose } from "./GroupPose.js";
import type { IkConstraint } from "./IkConstraint.js";
import type { IkConstraintPose } from "./IkConstraintPose.js";
import type { PathConstraint } from "./PathConstraint.js";
import type { PathConstraintPose } from "./PathConstraintPose.js";
import type { PhysicsConstraint } from "./PhysicsConstraint.js";
import type { PhysicsConstraintData } from "./PhysicsConstraintData.js";
import type { PhysicsConstraintPose } from "./PhysicsConstraintPose.js";
import type { Posed } from "./Posed.js";
import type { RangeConstraint } from "./RangeConstraint.js";
import type { RangeConstraintData } from "./RangeConstraintData.js";
import type { RangeConstraintPose } from "./RangeConstraintPose.js";
import type { Skeleton } from "./Skeleton.js";
import type { SkeletonData } from "./SkeletonData.js";
import type { Slider } from "./Slider.js";
import type { SliderPose } from "./SliderPose.js";
import type { Slot } from "./Slot.js";
import type { SlotPose } from "./SlotPose.js";
import type { TransformConstraint } from "./TransformConstraint.js";
import type { TransformConstraintPose } from "./TransformConstraintPose.js";
import { Color, type NumberArrayLike, StringSet, Utils } from "./Utils.js";
import type { Paint } from "./vector/Paint.js";
import type { ShapeAttachment } from "./vector/ShapeAttachment.js";
import { Style } from "./vector/Style.js";

/** Stores a list of timelines to animate a skeleton's pose over time.
 *
 * See <a href='https://esotericsoftware.com/spine-applying-animations#Timeline-API'>Applying Animations</a> in the Spine Runtimes
 * Guide. */
export class Animation {
	/** The animation's name, unique across all animations in the skeleton.
	 *
	 * See {@link SkeletonData.findAnimation}. */
	readonly name: string;

	/** The duration of the animation in seconds, which is usually the highest time of all frames in the timelines. The duration is
	 * used to know when the animation has completed and, for animations that repeat, when it should loop back to the start. */
	timelines: Array<Timeline> = [];

	readonly timelineIds: StringSet;

	/** {@link Skeleton.getBones} indices that this animation's timelines modify.
	 *
	 * See {@link BoneTimeline.bones}. */
	readonly bones: Array<number>;

	// Nonessential.
	/** The color of the animation as it was in Spine, or a default color if nonessential data was not exported. */
	readonly color = new Color(1, 1, 1, 1);

	/** The duration of the animation in seconds, which is usually the highest time of all frames in the timeline. The duration is
	 * used to know when it has completed and when it should loop back to the start. */
	duration: number;

	constructor (name: string, timelines: Array<Timeline>, duration: number) {
		if (!name) throw new Error("name cannot be null.");
		this.name = name;
		this.duration = duration;
		this.timelineIds = new StringSet();
		this.bones = [] as number[];
		this.setTimelines(timelines);
	}

	/** Sets the {@link timelines}. If the list or the timelines it contains are modified, the timelines must be set again to
	 * recompute the animation's timeline property IDs. */
	setTimelines (timelines: Array<Timeline>) {
		if (!timelines) throw new Error("timelines cannot be null.");
		this.timelines = timelines;

		const n = timelines.length;
		this.timelineIds.clear();
		this.bones.length = 0;
		const boneSet = new Set();
		const items = timelines;
		for (let i = 0; i < n; i++) {
			const timeline = items[i];
			this.timelineIds.addAll(timeline.propertyIds);
			if (isBoneTimeline(timeline) && boneSet.add(timeline.boneIndex))
				this.bones.push(timeline.boneIndex);
		}
	}

	/** Returns true if this animation contains a timeline with any of the specified property IDs.
	 *
	 * See {@link Timeline.propertyIds}. */
	hasTimeline (ids: string[]): boolean {
		for (let i = 0; i < ids.length; i++)
			if (this.timelineIds.contains(ids[i])) return true;
		return false;
	}

	/** Applies the animation's timelines to the specified skeleton.
	 *
	 * See {@link Timeline.apply} and
	 * <a href='https://esotericsoftware.com/spine-applying-animations#Timeline-API'>Applying Animations</a> in the Spine Runtimes
	 * Guide.
	 * @param skeleton The skeleton the animation is applied to. This provides access to the bones, slots, and other skeleton
	 *           components the timelines may change.
	 * @param lastTime The last time in seconds this animation was applied. Some timelines trigger only at discrete times, in which
	 *           case all keys are triggered between `lastTime` (exclusive) and `time` (inclusive). Pass -1
	 *           the first time an animation is applied to ensure frame 0 is triggered.
	 * @param time The time in seconds the skeleton is being posed for. Timelines find the frame before and after this time and
	 *           interpolate between the frame values.
	 * @param loop True if `time` beyond the {@link duration} repeats the animation, else the last frame is used.
	 * @param events If any events are fired, they are added to this list. Pass null to ignore fired events or if no timelines fire
	 *           events.
	 * @param alpha 0 applies setup or current values (depending on `from`), 1 uses timeline values, and intermediate
	 *           values interpolate between them. Adjusting `alpha` over time can mix an animation in or out.
	 * @param from Controls how `alpha` and `add` mix from current or setup pose values to timeline values.
	 * @param add If true, for timelines that support it, their values are added to the setup or current values (depending on
	 *           `from`).
	 * @param mixOut True when the animation is mixing mixOut, else it is mixing in. Used by timelines that perform instant transitions.
	 * @param constrained False to modify the {@link Posed.pose}, true to modify the {@link Posed.appliedPose}, which first becomes
	 *           a copy of the pose if it isn't one already.
	 * @param lastFrames Optional, to track each timeline's frame index: see `lastFrame` for {@link Timeline.apply}. Must hold
	 *           {@link timelines} length values, all 0 initially and whenever the timelines change. */
	apply (skeleton: Skeleton, lastTime: number, time: number, loop: boolean, events: Array<Event> | null, alpha: number,
		from: MixFrom, add: boolean, mixOut: boolean, constrained: boolean, lastFrames: number[] | null = null) {
		if (!skeleton) throw new Error("skeleton cannot be null.");

		if (loop && this.duration !== 0) {
			time %= this.duration;
			if (lastTime > 0) lastTime %= this.duration;
		}

		const timelines = this.timelines;
		const n = timelines.length;
		if (lastFrames == null) {
			for (let i = 0; i < n; i++)
				timelines[i].apply(skeleton, lastTime, time, events, alpha, from, add, mixOut, constrained, 0);
		} else {
			for (let i = 0; i < n; i++) {
				lastFrames[i] = timelines[i].apply(skeleton, lastTime, time, events, alpha, from, add, mixOut, constrained,
					lastFrames[i]);
			}
		}
	}
}

/** Controls whether `alpha` and `add` mix from current or setup pose values and what happens before the
 * first key.
 *
 * See {@link Timeline.apply}. */
export enum MixFrom {
	/** Alpha mixes from the current pose. Before the first key, no change is made. */
	current,
	/** Alpha mixes from the setup pose. Before the first key, the setup pose is used. */
	setup,
	/** Alpha mixes from the current pose. Before the first key, alpha mixes from the current pose to the setup pose. */
	first,
}

export enum Property {
	rotate,
	x,
	y,
	scaleX,
	scaleY,
	shearX,
	shearY,
	inherit,
	rgb,
	alpha,
	rgb2,
	slotBlend,
	groupRgb,
	groupAlpha,
	groupRgb2,
	groupClip,
	groupBlend,
	attachment,
	deform,
	event,
	drawOrder,
	drawOrderFolder,
	ikConstraint,
	transformConstraint,
	pathConstraintPosition,
	pathConstraintSpacing,
	pathConstraintMix,
	physicsConstraintInertia,
	physicsConstraintStrength,
	physicsConstraintDamping,
	physicsConstraintMass,
	physicsConstraintWind,
	physicsConstraintGravity,
	physicsConstraintMix,
	physicsConstraintReset,
	sequence,
	sliderTime,
	sliderMix,
	style,
	scissor,
	rangeConstraint,
	rangeConstraintMix,
}

/** Builds the property ID for a timeline that changes a property of a slot's attachment.
 * @param blockIndex The property's index in the slot's block, or 0. */
function propertyId (property: Property, attachmentId: number, slotIndex: number, blockIndex: number): string {
	return `${property}|${attachmentId}|${slotIndex}|${blockIndex}`;
}

/** The base class for all timelines.
 *
 * See <a href='https://esotericsoftware.com/spine-applying-animations#Timeline-API'>Applying Animations</a> in the Spine
 * Runtimes Guide. */
export abstract class Timeline {
	/** Uniquely encodes both the type of this timeline and the skeleton properties that it affects. */
	readonly propertyIds: string[];

	/** The time in seconds and any other values for each frame. */
	readonly frames: NumberArrayLike;

	/** True if this timeline supports being applied additively.
	 *
	 * See the `add` parameter in {@link Timeline.apply}. */
	additive = false;

	/** True if this timeline sets values instantaneously and does not support interpolation between frames. */
	instant = false;

	/** @param propertyIds Unique identifiers for the properties the timeline modifies. */
	constructor (frameCount: number, ...propertyIds: string[]);

	/** For timelines whose {@link getFrameEntries} depends on fields set after this constructor.
	 * @param frameEntries Must match {@link getFrameEntries}.
	 * @param propertyIds Unique identifiers for the properties the timeline modifies. */
	constructor (frameCount: number, frameEntries: number, propertyIds: string[]);

	constructor (frameCount: number, ...args: [number, string[]] | string[]) {
		if (typeof args[0] === "number") {
			const propertyIds = args[1] as string[];
			if (propertyIds == null) throw new Error("propertyIds cannot be null.");
			this.propertyIds = propertyIds;
			this.frames = Utils.newFloatArray(frameCount * args[0]);
		} else {
			this.propertyIds = args as string[];
			this.frames = Utils.newFloatArray(frameCount * this.getFrameEntries());
		}
	}

	/** Uniquely encodes both the type of this timeline and the skeleton properties that it affects. */
	getPropertyIds () {
		return this.propertyIds;
	}

	/** The number of values stored per frame. */
	getFrameEntries (): number {
		return 1;
	}

	/** The number of frames in this timeline. */
	getFrameCount () {
		return this.frames.length / this.getFrameEntries();
	}

	/** The duration of the timeline in seconds, which is usually the highest time of all frames in the timeline. */
	getDuration (): number {
		return this.frames[this.frames.length - this.getFrameEntries()];
	}

	/** Applies this timeline to the skeleton.
	 *
	 * See <a href='https://esotericsoftware.com/spine-applying-animations#Timeline-API'>Applying Animations</a> in the Spine
	 * Runtimes Guide.
	 * @param skeleton The skeleton the timeline is applied to. This provides access to the bones, slots, and other skeleton
	 *           components the timelines may change.
	 * @param lastTime The last time in seconds this timeline was applied. Some timelines trigger only at discrete times, in
	 *           which case all keys are triggered between `lastTime` (exclusive) and `time` (inclusive).
	 *           Pass -1 the first time a timeline is applied to ensure frame 0 is triggered.
	 * @param time The time in seconds the skeleton is being posed for. Timelines find the frame before and after this time and
	 *           interpolate between the frame values.
	 * @param events If any events are fired, they are added to this list. Pass null to ignore fired events or if no timelines
	 *           fire events.
	 * @param alpha 0 applies setup or current values (depending on `from`), 1 uses timeline values, and intermediate
	 *           values interpolate between them. Adjusting `alpha` over time can mix a timeline in or out.
	 * @param from Controls how `alpha` and `add` mix from current or setup pose values to timeline
	 *           values.
	 * @param add If true, for timelines that support it, their values are added to the setup or current values (depending on
	 *           `from`).
	 * @param mixOut True when the animation is mixing mixOut, else it is mixing in. Used by timelines that perform instant
	 *           transitions.
	 * @param constrained False to modify the {@link Posed.pose}, true to modify the {@link Posed.appliedPose}, which first
	 *           becomes a copy of the pose if it isn't one already.
	 * @param lastFrame The frame index this timeline returned when it was last applied, or 0. Makes finding the frame before
	 *           `time` more efficient.
	 * @return The frame index used, to pass as `lastFrame` the next time this timeline is applied. */
	abstract apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number,
		from: MixFrom, add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number;

	/** Linear search using a stride of 1.
	 * @param time Must be >= the first value in `frames`.
	 * @param last A value previously returned by this method for these frames to resume the search, or 0.
	 * @return The index of the last value <= `time`. */
	static search (frames: NumberArrayLike, time: number, last: number): number;

	/** Linear search using the specified stride.
	 * @param time Must be >= the first value in `frames`.
	 * @param last A value previously returned by this method for these frames to resume the search, or 0.
	 * @return The index of the last value <= `time`. */
	static search (frames: NumberArrayLike, time: number, step: number, last: number): number;

	static search (frames: NumberArrayLike, time: number, stepOrLast: number, last?: number): number {
		let step = 1;
		if (last === undefined)
			last = stepOrLast;
		else
			step = stepOrLast;
		if (frames[last] > time) last = 0;
		const n = frames.length;
		for (let i = last + step; i < n; i += step)
			if (frames[i] > time) return i - step;
		return n - step;
	}
}

/** An interface for timelines that change a slot's properties. */
export interface SlotTimeline {
	/** The {@link Skeleton.slots} index of the slot that will be changed when this timeline is applied. */
	slotIndex: number;
}

export function isSlotTimeline (obj: Timeline & Partial<SlotTimeline>): obj is Timeline & SlotTimeline {
	return typeof obj === 'object' && obj !== null && typeof obj.slotIndex === 'number';
}

/** An interface for timelines that change a group's properties. */
export interface GroupTimeline {
	/** The {@link Skeleton.groups} index of the group that will be changed when this timeline is applied. */
	groupIndex: number;
}

/** The base class for timelines that interpolate between frame values using stepped, linear, or a Bezier curve. */
export abstract class CurveTimeline extends Timeline {
	protected curves: NumberArrayLike; // type, x, y, ...

	/** @param bezierCount The maximum number of Bezier curves. See {@link shrink}.
	 * @param propertyIds Unique identifiers for the properties the timeline modifies. */
	constructor (frameCount: number, bezierCount: number, ...propertyIds: string[]);

	/** For timelines whose {@link getFrameEntries} depends on fields set after this constructor.
	 * @param frameEntries Must match {@link getFrameEntries}.
	 * @param bezierCount The maximum number of Bezier curves. See {@link shrink}.
	 * @param propertyIds Unique identifiers for the properties the timeline modifies. */
	constructor (frameCount: number, frameEntries: number, bezierCount: number, propertyIds: string[]);

	constructor (frameCount: number, count: number, ...args: [number, string[]] | string[]) {
		let bezierCount = count;
		if (typeof args[0] === "number") {
			super(frameCount, count, args[1] as string[]);
			bezierCount = args[0];
		} else
			super(frameCount, ...(args as string[]));
		this.curves = Utils.newFloatArray(frameCount + bezierCount * 18/*BEZIER_SIZE*/);
		this.curves[frameCount - 1] = 1/*STEPPED*/;
	}

	/** Sets the specified key frame to linear interpolation. */
	setLinear (frame: number) {
		this.curves[frame] = 0/*LINEAR*/;
	}

	/** Sets the specified key frame to stepped interpolation. */
	setStepped (frame: number) {
		this.curves[frame] = 1/*STEPPED*/;
	}

	/** Returns the interpolation type for the specified frame.
	 * @param frame Between 0 and `frameCount - 1`, inclusive.
	 * @return 0 for linear, 1 for stepped, or 2 (Bezier) + the index of the Bezier segments. */
	getCurveType (frame: number): number {
		return this.curves[frame];
	}

	/** Shrinks the storage for Bezier curves, for use when `bezierCount` (specified in the constructor) was larger
	 * than the actual number of Bezier curves. */
	shrink (bezierCount: number) {
		const size = this.getFrameCount() + bezierCount * 18/*BEZIER_SIZE*/;
		if (this.curves.length > size) {
			const newCurves = Utils.newFloatArray(size);
			Utils.arrayCopy(this.curves, 0, newCurves, 0, size);
			this.curves = newCurves;
		}
	}

	/** Stores the segments for the specified Bezier curve. For timelines that modify multiple values, there may be more than
	 * one curve per frame.
	 * @param bezier The ordinal of this Bezier curve for this timeline, between 0 and `bezierCount - 1` (specified
	 *           in the constructor), inclusive.
	 * @param frame Between 0 and `frameCount - 1`, inclusive.
	 * @param value The index of the value for this frame that this curve is used for.
	 * @param time1 The time for the first key.
	 * @param value1 The value for the first key.
	 * @param cx1 The time for the first Bezier handle.
	 * @param cy1 The value for the first Bezier handle.
	 * @param cx2 The time of the second Bezier handle.
	 * @param cy2 The value for the second Bezier handle.
	 * @param time2 The time for the second key.
	 * @param value2 The value for the second key. */
	setBezier (bezier: number, frame: number, value: number, time1: number, value1: number, cx1: number, cy1: number, cx2: number,
		cy2: number, time2: number, value2: number) {
		const curves = this.curves;
		let i = this.getFrameCount() + bezier * 18/*BEZIER_SIZE*/;
		if (value === 0) curves[frame] = 2/*BEZIER*/ + i;
		const tmpx = (time1 - cx1 * 2 + cx2) * 0.03, tmpy = (value1 - cy1 * 2 + cy2) * 0.03;
		const dddx = ((cx1 - cx2) * 3 - time1 + time2) * 0.006, dddy = ((cy1 - cy2) * 3 - value1 + value2) * 0.006;
		let ddx = tmpx * 2 + dddx, ddy = tmpy * 2 + dddy;
		let dx = (cx1 - time1) * 0.3 + tmpx + dddx * 0.16666667, dy = (cy1 - value1) * 0.3 + tmpy + dddy * 0.16666667;
		let x = time1 + dx, y = value1 + dy;
		for (let n = i + 18/*BEZIER_SIZE*/; i < n; i += 2) {
			curves[i] = x;
			curves[i + 1] = y;
			dx += ddx;
			dy += ddy;
			ddx += dddx;
			ddy += dddy;
			x += dx;
			y += dy;
		}
	}

	/** Returns the Bezier interpolated value for the specified time.
	 * @param frameIndex The index into {@link frames} for the values of the frame before `time`.
	 * @param valueOffset The offset from `frameIndex` to the value this curve is used for.
	 * @param i The index of the Bezier segments. See {@link getCurveType}. */
	getBezierValue (time: number, frameIndex: number, valueOffset: number, i: number) {
		const curves = this.curves;
		let cx = curves[i];
		if (cx > time) {
			const x = this.frames[frameIndex], y = this.frames[frameIndex + valueOffset];
			return y + (time - x) / (cx - x) * (curves[i + 1] - y);
		}
		const n = i + 18/*BEZIER_SIZE*/;
		for (i += 2; i < n; i += 2) {
			cx = curves[i];
			if (cx >= time) {
				const x = curves[i - 2], y = curves[i - 1];
				return y + (time - x) / (cx - x) * (curves[i + 1] - y);
			}
		}
		frameIndex += this.getFrameEntries();
		const x = curves[n - 2], y = curves[n - 1];
		return y + (time - x) / (this.frames[frameIndex] - x) * (this.frames[frameIndex + valueOffset] - y);
	}
}

/** The base class for timelines that use stepped, linear, or a Bezier curve to interpolate a percentage from 0 to 1 between
 * frames. */
export abstract class PercentTimeline extends CurveTimeline {
	/** @param bezierCount The maximum number of Bezier curves. See {@link shrink}.
	 * @param propertyIds Unique identifiers for the properties the timeline modifies. */
	constructor (frameCount: number, bezierCount: number, ...propertyIds: string[]) {
		super(frameCount, bezierCount, ...propertyIds);
	}

	/** @param value1 Ignored, 0 is used.
	 * @param value2 Ignored, 1 is used. */
	setBezier (bezier: number, frame: number, value: number, time1: number, value1: number, cx1: number, cy1: number, cx2: number,
		cy2: number, time2: number, value2: number) {
		const curves = this.curves;
		let i = this.getFrameCount() + bezier * 18/*BEZIER_SIZE*/;
		if (value === 0) curves[frame] = 2/*BEZIER*/ + i;
		const tmpx = (time1 - cx1 * 2 + cx2) * 0.03, tmpy = cy2 * 0.03 - cy1 * 0.06;
		const dddx = ((cx1 - cx2) * 3 - time1 + time2) * 0.006, dddy = (cy1 - cy2 + 0.33333333) * 0.018;
		let ddx = tmpx * 2 + dddx, ddy = tmpy * 2 + dddy;
		let dx = (cx1 - time1) * 0.3 + tmpx + dddx * 0.16666667, dy = cy1 * 0.3 + tmpy + dddy * 0.16666667;
		let x = time1 + dx, y = dy;
		for (let n = i + 18/*BEZIER_SIZE*/; i < n; i += 2) {
			curves[i] = x;
			curves[i + 1] = y;
			dx += ddx;
			dy += ddy;
			ddx += dddx;
			ddy += dddy;
			x += dx;
			y += dy;
		}
	}

	/** Returns the interpolated percentage for the specified time.
	 * @param frame The frame before `time`. */
	getCurvePercent (time: number, frame: number) {
		const curves = this.curves;
		let i = curves[frame];
		switch (i) {
			case 0/*LINEAR*/: {
				const x = this.frames[frame];
				return (time - x) / (this.frames[frame + 1] - x);
			}
			case 1/*STEPPED*/:
				return 0;
		}
		i -= 2/*BEZIER*/;
		let cx = curves[i];
		if (cx > time) {
			const x = this.frames[frame];
			return curves[i + 1] * (time - x) / (cx - x);
		}
		const n = i + 18/*BEZIER_SIZE*/;
		for (i += 2; i < n; i += 2) {
			cx = curves[i];
			if (cx >= time) {
				const x = curves[i - 2], y = curves[i - 1];
				return y + (time - x) / (cx - x) * (curves[i + 1] - y);
			}
		}
		const x = curves[n - 2], y = curves[n - 1];
		return y + (1 - y) * (time - x) / (this.frames[frame + 1] - x);
	}
}

/** The base class for a {@link CurveTimeline} that sets one property with a curve. */
export abstract class CurveTimeline1 extends CurveTimeline {
	constructor (frameCount: number, bezierCount: number, propertyId: string) {
		super(frameCount, bezierCount, propertyId);
	}

	getFrameEntries () {
		return 2/*ENTRIES*/;
	}

	/** Sets the time and value for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param time The frame time in seconds. */
	setFrame (frame: number, time: number, value: number) {
		frame <<= 1;
		this.frames[frame] = time;
		this.frames[frame + 1/*VALUE*/] = value;
	}

	/** The {@link frames} index for the specified time, or -1 before the first frame.
	 * @param lastFrame The frame index used when this timeline was last applied, or 0. */
	frame (time: number, lastFrame: number): number {
		return time < this.frames[0] ? -1 : Timeline.search(this.frames, time, 2/*ENTRIES*/, lastFrame);
	}

	/** Returns the interpolated value for the specified time.
	 * @param frame The frame before `time`. Searched for when omitted. */
	getCurveValue (time: number, frame?: number): number {
		const frames = this.frames;
		if (frame === undefined) frame = Timeline.search(frames, time, 2/*ENTRIES*/, 0);
		const curveType = this.curves[frame >> 1];
		switch (curveType) {
			case 0/*LINEAR*/: {
				const before = frames[frame], value = frames[frame + 1/*VALUE*/];
				return value + (time - before) / (frames[frame + 2/*ENTRIES*/] - before) * (frames[frame + 2/*ENTRIES*/ + 1/*VALUE*/] - value);
			}
			case 1/*STEPPED*/:
				return frames[frame + 1/*VALUE*/];
		}
		return this.getBezierValue(time, frame, 1/*VALUE*/, curveType - 2/*BEZIER*/);
	}

	/** Returns the interpolated value for properties relative to the setup value. The timeline value is added to the setup
	 * value, rather than replacing it.
	 *
	 * See {@link Timeline.apply}.
	 * @param frame The frame before `time` or -1 before the first frame. See {@link frame}.
	 * @param current The current value for the property.
	 * @param setup The setup value for the property. */
	getRelativeValue (time: number, frame: number, alpha: number, from: MixFrom, add: boolean, current: number, setup: number) {
		if (frame < 0) return CurveTimeline1.beforeFirstKey(from, alpha, current, setup);
		const value = this.getCurveValue(time, frame);
		return from === MixFrom.setup ? setup + value * alpha : current + (add ? value : value + setup - current) * alpha;
	}

	/** Returns the interpolated value for properties set as absolute values. The timeline value replaces the setup value,
	 * rather than being relative to it.
	 *
	 * See {@link Timeline.apply}.
	 * @param frame The frame before `time` or -1 before the first frame. See {@link frame}.
	 * @param current The current value for the property.
	 * @param setup The setup value for the property.
	 * @param value The timeline value to apply. Read with {@link getCurveValue} when omitted. */
	getAbsoluteValue (time: number, frame: number, alpha: number, from: MixFrom, add: boolean, current: number, setup: number,
		value?: number): number {
		if (frame < 0) return CurveTimeline1.beforeFirstKey(from, alpha, current, setup);
		if (value === undefined) value = this.getCurveValue(time, frame);
		return from === MixFrom.setup ? setup + (add ? value : value - setup) * alpha
			: current + (add ? value : value - current) * alpha;
	}

	/** Returns the interpolated value for scale properties. The timeline and setup values are multiplied and sign adjusted.
	 *
	 * See {@link Timeline.apply}.
	 * @param frame The frame before `time` or -1 before the first frame. See {@link frame}.
	 * @param current The current value for the property.
	 * @param setup The setup value for the property. */
	getScaleValue (time: number, frame: number, alpha: number, from: MixFrom, add: boolean, mixOut: boolean, current: number,
		setup: number) {
		if (frame < 0) return CurveTimeline1.beforeFirstKey(from, alpha, current, setup);
		const value = this.getCurveValue(time, frame) * setup;
		if (alpha === 1 && !add) return value;
		let base = from === MixFrom.setup ? setup : current;
		if (add) return base + (value - setup) * alpha;
		if (mixOut) return base + (Math.abs(value) * Math.sign(base) - base) * alpha;
		base = Math.abs(base) * Math.sign(value);
		return base + (value - base) * alpha;
	}

	private static beforeFirstKey (from: MixFrom, alpha: number, current: number, setup: number): number {
		switch (from) {
			case MixFrom.setup: return setup;
			case MixFrom.first: return current + (setup - current) * alpha;
			case MixFrom.current: return current;
		}
	}
}

/** An interface for timelines that change a bone's properties. */
export interface BoneTimeline {
	/** The {@link Skeleton.bones} index of the bone that is changed by this timeline. */
	boneIndex: number;
}

export function isBoneTimeline (obj: Timeline & Partial<BoneTimeline>): obj is Timeline & BoneTimeline {
	return typeof obj === 'object' && obj !== null && typeof obj.boneIndex === 'number';
}

/** The base class for timelines that change 1 bone property with a curve. */
export abstract class BoneTimeline1 extends CurveTimeline1 implements BoneTimeline {
	readonly boneIndex: number;

	constructor (frameCount: number, bezierCount: number, boneIndex: number, property: Property) {
		super(frameCount, bezierCount, `${property}|${boneIndex}`);
		this.boneIndex = boneIndex;
		this.additive = true;
	}

	public apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number,
		from: MixFrom, add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const bone = skeleton.bones[this.boneIndex];
		if (!bone.active) return lastFrame;
		const frame = this.frame(time, lastFrame);
		this.apply1(constrained ? bone.modifyLocal(skeleton) : bone.pose, bone.data.setupPose, time, frame, alpha, from, add, mixOut);
		return frame < 0 ? lastFrame : frame;
	}

	protected abstract apply1 (pose: BonePose, setup: BonePose, time: number, frame: number, alpha: number, from: MixFrom, add: boolean,
		mixOut: boolean): void;
}

/** The base class for timelines that change two bone properties with a curve. */
export abstract class BoneTimeline2 extends CurveTimeline implements BoneTimeline {
	readonly boneIndex;

	/** @param bezierCount The maximum number of Bezier curves. See {@link shrink}.
	 * @param propertyIds Unique identifiers for the properties the timeline modifies. */
	constructor (frameCount: number, bezierCount: number, boneIndex: number, property1: Property, property2: Property) {
		super(frameCount, bezierCount, `${property1}|${boneIndex}`, `${property2}|${boneIndex}`);
		this.boneIndex = boneIndex;
		this.additive = true;
	}

	getFrameEntries () {
		return 3/*ENTRIES*/;
	}

	/** Sets the time and values for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param time The frame time in seconds. */
	setFrame (frame: number, time: number, value1: number, value2: number) {
		frame *= 3/*ENTRIES*/;
		this.frames[frame] = time;
		this.frames[frame + 1/*VALUE1*/] = value1;
		this.frames[frame + 2/*VALUE2*/] = value2;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number,
		from: MixFrom, add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const bone = skeleton.bones[this.boneIndex];
		if (!bone.active) return lastFrame;
		return this.apply1(constrained ? bone.modifyLocal(skeleton) : bone.pose, bone.data.setupPose, time, alpha, from, add, mixOut,
			lastFrame);
	}

	protected abstract apply1 (pose: BonePose, setup: BonePose, time: number, alpha: number, from: MixFrom, add: boolean,
		mixOut: boolean, lastFrame: number): number;
}

/** Changes {@link BonePose.rotation}. */
export class RotateTimeline extends BoneTimeline1 {
	constructor (frameCount: number, bezierCount: number, boneIndex: number) {
		super(frameCount, bezierCount, boneIndex, Property.rotate);
	}

	apply1 (pose: BonePose, setup: BonePose, time: number, frame: number, alpha: number, from: MixFrom, add: boolean,
		mixOut: boolean) {
		pose.rotation = this.getRelativeValue(time, frame, alpha, from, add, pose.rotation, setup.rotation);
	}
}

/** Changes {@link BonePose.x} and {@link BonePose.y}. */
export class TranslateTimeline extends BoneTimeline2 {
	constructor (frameCount: number, bezierCount: number, boneIndex: number) {
		super(frameCount, bezierCount, boneIndex, Property.x, Property.y);
	}

	apply1 (pose: BonePose, setup: BonePose, time: number, alpha: number, from: MixFrom, add: boolean,
		mixOut: boolean, lastFrame: number): number {
		const frames = this.frames;
		if (time < frames[0]) {
			switch (from) {
				case MixFrom.setup:
					pose.x = setup.x;
					pose.y = setup.y;
					break;
				case MixFrom.first:
					pose.x += (setup.x - pose.x) * alpha;
					pose.y += (setup.y - pose.y) * alpha;
					break;
			}
			return lastFrame;
		}

		let x = 0, y = 0;
		const i = Timeline.search(frames, time, 3/*ENTRIES*/, lastFrame);
		const curveType = this.curves[i / 3/*ENTRIES*/];
		switch (curveType) {
			case 0/*LINEAR*/: {
				const before = frames[i];
				x = frames[i + 1/*VALUE1*/];
				y = frames[i + 2/*VALUE2*/];
				const t = (time - before) / (frames[i + 3/*ENTRIES*/] - before);
				x += (frames[i + 3/*ENTRIES*/ + 1/*VALUE1*/] - x) * t;
				y += (frames[i + 3/*ENTRIES*/ + 2/*VALUE2*/] - y) * t;
				break;
			}
			case 1/*STEPPED*/:
				x = frames[i + 1/*VALUE1*/];
				y = frames[i + 2/*VALUE2*/];
				break;
			default:
				x = this.getBezierValue(time, i, 1/*VALUE1*/, curveType - 2/*BEZIER*/);
				y = this.getBezierValue(time, i, 2/*VALUE2*/, curveType + 18/*BEZIER_SIZE*/ - 2/*BEZIER*/);
		}

		if (from === MixFrom.setup) {
			pose.x = setup.x + x * alpha;
			pose.y = setup.y + y * alpha;
		} else if (add) {
			pose.x += x * alpha;
			pose.y += y * alpha;
		} else {
			pose.x += (setup.x + x - pose.x) * alpha;
			pose.y += (setup.y + y - pose.y) * alpha;
		}
		return i;
	}
}

/** Changes {@link BonePose.x}. */
export class TranslateXTimeline extends BoneTimeline1 {
	constructor (frameCount: number, bezierCount: number, boneIndex: number) {
		super(frameCount, bezierCount, boneIndex, Property.x);
	}

	protected apply1 (pose: BonePose, setup: BonePose, time: number, frame: number, alpha: number, from: MixFrom, add: boolean,
		mixOut: boolean) {
		pose.x = this.getRelativeValue(time, frame, alpha, from, add, pose.x, setup.x);
	}
}

/** Changes {@link BonePose.y}. */
export class TranslateYTimeline extends BoneTimeline1 {
	constructor (frameCount: number, bezierCount: number, boneIndex: number) {
		super(frameCount, bezierCount, boneIndex, Property.y);
	}

	protected apply1 (pose: BonePose, setup: BonePose, time: number, frame: number, alpha: number, from: MixFrom, add: boolean,
		mixOut: boolean) {
		pose.y = this.getRelativeValue(time, frame, alpha, from, add, pose.y, setup.y);
	}
}

/** Changes {@link BonePose.scaleX} and {@link BonePose.scaleY}. */
export class ScaleTimeline extends BoneTimeline2 {
	constructor (frameCount: number, bezierCount: number, boneIndex: number) {
		super(frameCount, bezierCount, boneIndex, Property.scaleX, Property.scaleY);
	}

	protected apply1 (pose: BonePose, setup: BonePose, time: number, alpha: number, from: MixFrom, add: boolean,
		mixOut: boolean, lastFrame: number): number {
		const frames = this.frames;
		if (time < frames[0]) {
			switch (from) {
				case MixFrom.setup:
					pose.scaleX = setup.scaleX;
					pose.scaleY = setup.scaleY;
					break;
				case MixFrom.first:
					pose.scaleX += (setup.scaleX - pose.scaleX) * alpha;
					pose.scaleY += (setup.scaleY - pose.scaleY) * alpha;
					break;
			}
			return lastFrame;
		}

		let x: number, y: number;
		const i = Timeline.search(frames, time, 3/*ENTRIES*/, lastFrame);
		const curveType = this.curves[i / 3/*ENTRIES*/];
		switch (curveType) {
			case 0/*LINEAR*/: {
				const before = frames[i];
				x = frames[i + 1/*VALUE1*/];
				y = frames[i + 2/*VALUE2*/];
				const t = (time - before) / (frames[i + 3/*ENTRIES*/] - before);
				x += (frames[i + 3/*ENTRIES*/ + 1/*VALUE1*/] - x) * t;
				y += (frames[i + 3/*ENTRIES*/ + 2/*VALUE2*/] - y) * t;
				break;
			}
			case 1/*STEPPED*/:
				x = frames[i + 1/*VALUE1*/];
				y = frames[i + 2/*VALUE2*/];
				break;
			default:
				x = this.getBezierValue(time, i, 1/*VALUE1*/, curveType - 2/*BEZIER*/);
				y = this.getBezierValue(time, i, 2/*VALUE2*/, curveType + 18/*BEZIER_SIZE*/ - 2/*BEZIER*/);
		}
		x *= setup.scaleX;
		y *= setup.scaleY;

		if (alpha === 1 && !add) {
			pose.scaleX = x;
			pose.scaleY = y;
		} else {
			let bx = 0, by = 0;
			if (from === MixFrom.setup) {
				bx = setup.scaleX;
				by = setup.scaleY;
			} else {
				bx = pose.scaleX;
				by = pose.scaleY;
			}
			if (add) {
				pose.scaleX = bx + (x - setup.scaleX) * alpha;
				pose.scaleY = by + (y - setup.scaleY) * alpha;
			} else if (mixOut) {
				pose.scaleX = bx + (Math.abs(x) * Math.sign(bx) - bx) * alpha;
				pose.scaleY = by + (Math.abs(y) * Math.sign(by) - by) * alpha;
			} else {
				bx = Math.abs(bx) * Math.sign(x);
				by = Math.abs(by) * Math.sign(y);
				pose.scaleX = bx + (x - bx) * alpha;
				pose.scaleY = by + (y - by) * alpha;
			}
		}
		return i;
	}
}

/** Changes a {@link BonePose.scaleX}. */
export class ScaleXTimeline extends BoneTimeline1 {
	constructor (frameCount: number, bezierCount: number, boneIndex: number) {
		super(frameCount, bezierCount, boneIndex, Property.scaleX);
	}

	protected apply1 (pose: BonePose, setup: BonePose, time: number, frame: number, alpha: number, from: MixFrom, add: boolean,
		mixOut: boolean) {
		pose.scaleX = this.getScaleValue(time, frame, alpha, from, add, mixOut, pose.scaleX, setup.scaleX);
	}
}

/** Changes a {@link BonePose.scaleY}. */
export class ScaleYTimeline extends BoneTimeline1 {
	constructor (frameCount: number, bezierCount: number, boneIndex: number) {
		super(frameCount, bezierCount, boneIndex, Property.scaleY);
	}

	protected apply1 (pose: BonePose, setup: BonePose, time: number, frame: number, alpha: number, from: MixFrom, add: boolean,
		mixOut: boolean) {
		pose.scaleY = this.getScaleValue(time, frame, alpha, from, add, mixOut, pose.scaleY, setup.scaleY);
	}
}

/** Changes {@link Bone.shearX} and {@link Bone.shearY}. */
export class ShearTimeline extends BoneTimeline2 {
	constructor (frameCount: number, bezierCount: number, boneIndex: number) {
		super(frameCount, bezierCount, boneIndex, Property.shearX, Property.shearY);
	}

	protected apply1 (pose: BonePose, setup: BonePose, time: number, alpha: number, from: MixFrom, add: boolean, mixOut: boolean, lastFrame: number): number {
		const frames = this.frames;
		if (time < frames[0]) {
			switch (from) {
				case MixFrom.setup:
					pose.shearX = setup.shearX;
					pose.shearY = setup.shearY;
					break;
				case MixFrom.first:
					pose.shearX += (setup.shearX - pose.shearX) * alpha;
					pose.shearY += (setup.shearY - pose.shearY) * alpha;
					break;
			}
			return lastFrame;
		}

		let x = 0, y = 0;
		const i = Timeline.search(frames, time, 3/*ENTRIES*/, lastFrame);
		const curveType = this.curves[i / 3/*ENTRIES*/];
		switch (curveType) {
			case 0/*LINEAR*/: {
				const before = frames[i];
				x = frames[i + 1/*VALUE1*/];
				y = frames[i + 2/*VALUE2*/];
				const t = (time - before) / (frames[i + 3/*ENTRIES*/] - before);
				x += (frames[i + 3/*ENTRIES*/ + 1/*VALUE1*/] - x) * t;
				y += (frames[i + 3/*ENTRIES*/ + 2/*VALUE2*/] - y) * t;
				break;
			}
			case 1/*STEPPED*/:
				x = frames[i + 1/*VALUE1*/];
				y = frames[i + 2/*VALUE2*/];
				break;
			default:
				x = this.getBezierValue(time, i, 1/*VALUE1*/, curveType - 2/*BEZIER*/);
				y = this.getBezierValue(time, i, 2/*VALUE2*/, curveType + 18/*BEZIER_SIZE*/ - 2/*BEZIER*/);
		}

		if (from === MixFrom.setup) {
			pose.shearX = setup.shearX + x * alpha;
			pose.shearY = setup.shearY + y * alpha;
		} else if (add) {
			pose.shearX += x * alpha;
			pose.shearY += y * alpha;
		} else {
			pose.shearX += (setup.shearX + x - pose.shearX) * alpha;
			pose.shearY += (setup.shearY + y - pose.shearY) * alpha;
		}
		return i;
	}
}

/** Changes {@link Bone.shearX} and {@link Bone.shearY}. */
export class ShearXTimeline extends BoneTimeline1 {
	constructor (frameCount: number, bezierCount: number, boneIndex: number) {
		super(frameCount, bezierCount, boneIndex, Property.shearX);
	}

	protected apply1 (pose: BonePose, setup: BonePose, time: number, frame: number, alpha: number, from: MixFrom, add: boolean,
		mixOut: boolean) {
		pose.shearX = this.getRelativeValue(time, frame, alpha, from, add, pose.shearX, setup.shearX);
	}
}

/** Changes {@link Bone.shearX} and {@link Bone.shearY}. */
export class ShearYTimeline extends BoneTimeline1 {
	constructor (frameCount: number, bezierCount: number, boneIndex: number) {
		super(frameCount, bezierCount, boneIndex, Property.shearY);
	}

	protected apply1 (pose: BonePose, setup: BonePose, time: number, frame: number, alpha: number, from: MixFrom, add: boolean,
		mixOut: boolean) {
		pose.shearY = this.getRelativeValue(time, frame, alpha, from, add, pose.shearY, setup.shearY);
	}
}

/** Changes {@link BonePose.inherit}. */
export class InheritTimeline extends Timeline implements BoneTimeline {
	readonly boneIndex: number;

	constructor (frameCount: number, boneIndex: number) {
		super(frameCount, `${Property.inherit}|${boneIndex}`);
		this.boneIndex = boneIndex;
		this.instant = true;
	}

	public getFrameEntries () {
		return 2/*ENTRIES*/;
	}

	/** Sets the inherit transform mode for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param time The frame time in seconds. */
	public setFrame (frame: number, time: number, inherit: Inherit) {
		frame *= 2/*ENTRIES*/;
		this.frames[frame] = time;
		this.frames[frame + 1/*INHERIT*/] = inherit;
	}

	public apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event>, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		const frames = this.frames;
		const before = mixOut || time < frames[0];
		if (before && from === MixFrom.current) return lastFrame;
		const bone = skeleton.bones[this.boneIndex];
		if (!bone.active) return lastFrame;

		let inherit: Inherit;
		let frame = lastFrame;
		if (before)
			inherit = bone.data.setupPose.inherit;
		else {
			frame = Timeline.search(frames, time, 2/*ENTRIES*/, lastFrame);
			inherit = frames[frame + 1/*INHERIT*/];
		}
		if (!constrained)
			bone.pose.inherit = inherit;
		else if (bone.appliedPose.inherit !== inherit) //
			bone.modifyLocal(skeleton).inherit = inherit;
		return frame;
	}
}
/** The base class for timelines that change a {@link Color}. */
export abstract class RGBATimeline extends CurveTimeline {
	constructor (frameCount: number, bezierCount: number, ...propertyIds: string[]) {
		super(frameCount, bezierCount, ...propertyIds);
	}

	getFrameEntries () {
		return 5/*ENTRIES*/;
	}

	/** Sets the time and color for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param time The frame time in seconds. */
	setFrame (frame: number, time: number, r: number, g: number, b: number, a: number) {
		frame *= 5/*ENTRIES*/;
		this.frames[frame] = time;
		this.frames[frame + 1/*R*/] = r;
		this.frames[frame + 2/*G*/] = g;
		this.frames[frame + 3/*B*/] = b;
		this.frames[frame + 4/*A*/] = a;
	}

	protected apply1 (color: Color, setup: Color, time: number, alpha: number, from: MixFrom, lastFrame: number): number {
		const frames = this.frames;
		if (time < frames[0]) {
			switch (from) {
				case MixFrom.setup: color.setFromColor(setup); break;
				case MixFrom.first: color.add((setup.r - color.r) * alpha, (setup.g - color.g) * alpha, (setup.b - color.b) * alpha,
					(setup.a - color.a) * alpha);
					break;
			}
			return lastFrame;
		}

		let r = 0, g = 0, b = 0, a = 0;
		const i = Timeline.search(frames, time, 5/*ENTRIES*/, lastFrame);
		const curveType = this.curves[i / 5/*ENTRIES*/];
		switch (curveType) {
			case 0/*LINEAR*/: {
				const before = frames[i];
				r = frames[i + 1/*R*/];
				g = frames[i + 2/*G*/];
				b = frames[i + 3/*B*/];
				a = frames[i + 4/*A*/];
				const t = (time - before) / (frames[i + 5/*ENTRIES*/] - before);
				r += (frames[i + 5/*ENTRIES*/ + 1/*R*/] - r) * t;
				g += (frames[i + 5/*ENTRIES*/ + 2/*G*/] - g) * t;
				b += (frames[i + 5/*ENTRIES*/ + 3/*B*/] - b) * t;
				a += (frames[i + 5/*ENTRIES*/ + 4/*A*/] - a) * t;
				break;
			}
			case 1/*STEPPED*/:
				r = frames[i + 1/*R*/];
				g = frames[i + 2/*G*/];
				b = frames[i + 3/*B*/];
				a = frames[i + 4/*A*/];
				break;
			default:
				r = this.getBezierValue(time, i, 1/*R*/, curveType - 2/*BEZIER*/);
				g = this.getBezierValue(time, i, 2/*G*/, curveType + 18/*BEZIER_SIZE*/ - 2/*BEZIER*/);
				b = this.getBezierValue(time, i, 3/*B*/, curveType + 18/*BEZIER_SIZE*/ * 2 - 2/*BEZIER*/);
				a = this.getBezierValue(time, i, 4/*A*/, curveType + 18/*BEZIER_SIZE*/ * 3 - 2/*BEZIER*/);
		}

		if (alpha === 1)
			color.set(r, g, b, a);
		else {
			if (from === MixFrom.setup) {
				color.set(setup.r + (r - setup.r) * alpha, setup.g + (g - setup.g) * alpha, setup.b + (b - setup.b) * alpha,
					setup.a + (a - setup.a) * alpha);
			} else
				color.add((r - color.r) * alpha, (g - color.g) * alpha, (b - color.b) * alpha, (a - color.a) * alpha);
		}
		return i;
	}
}

/** Changes {@link SlotPose.color}. */
export class SlotRGBATimeline extends RGBATimeline implements SlotTimeline {
	readonly slotIndex: number;

	constructor (frameCount: number, bezierCount: number, slotIndex: number) {
		super(frameCount, bezierCount, `${Property.rgb}|${slotIndex}`, `${Property.alpha}|${slotIndex}`);
		this.slotIndex = slotIndex;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const slot = skeleton.slots[this.slotIndex];
		if (!slot.bone.active) return lastFrame;
		return this.apply1((constrained ? slot.constrain(skeleton) : slot.pose).color, slot.data.setupPose.color, time, alpha, from, lastFrame);
	}
}

/** Changes {@link GroupPose.color}. */
export class GroupRGBATimeline extends RGBATimeline implements GroupTimeline {
	readonly groupIndex: number;

	constructor (frameCount: number, bezierCount: number, groupIndex: number) {
		super(frameCount, bezierCount, `${Property.groupRgb}|${groupIndex}`, `${Property.groupAlpha}|${groupIndex}`);
		this.groupIndex = groupIndex;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const group = skeleton.groups[this.groupIndex];
		return this.apply1((constrained ? group.constrain(skeleton) : group.pose).color, group.data.setupPose.color, time, alpha, from, lastFrame);
	}
}

/** The base class for timelines that change the RGB of a {@link Color}. */
export abstract class RGBTimeline extends CurveTimeline {
	constructor (frameCount: number, bezierCount: number, ...propertyIds: string[]) {
		super(frameCount, bezierCount, ...propertyIds);
	}

	getFrameEntries () {
		return 4/*ENTRIES*/;
	}

	/** Sets the time and color for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param time The frame time in seconds. */
	setFrame (frame: number, time: number, r: number, g: number, b: number) {
		frame <<= 2;
		this.frames[frame] = time;
		this.frames[frame + 1/*R*/] = r;
		this.frames[frame + 2/*G*/] = g;
		this.frames[frame + 3/*B*/] = b;
	}

	protected apply1 (color: Color, setup: Color, time: number, alpha: number, from: MixFrom, lastFrame: number): number {
		let r = 0, g = 0, b = 0;
		const frames = this.frames;
		if (time < frames[0]) {
			switch (from) {
				case MixFrom.setup: {
					color.r = setup.r;
					color.g = setup.g;
					color.b = setup.b;
					break;
				}
				case MixFrom.first: {
					color.r += (setup.r - color.r) * alpha;
					color.g += (setup.g - color.g) * alpha;
					color.b += (setup.b - color.b) * alpha;
					break;
				}
			}
			return lastFrame;
		}

		const i = Timeline.search(frames, time, 4/*ENTRIES*/, lastFrame);
		const curveType = this.curves[i >> 2];
		switch (curveType) {
			case 0/*LINEAR*/: {
				const before = frames[i];
				r = frames[i + 1/*R*/];
				g = frames[i + 2/*G*/];
				b = frames[i + 3/*B*/];
				const t = (time - before) / (frames[i + 4/*ENTRIES*/] - before);
				r += (frames[i + 4/*ENTRIES*/ + 1/*R*/] - r) * t;
				g += (frames[i + 4/*ENTRIES*/ + 2/*G*/] - g) * t;
				b += (frames[i + 4/*ENTRIES*/ + 3/*B*/] - b) * t;
				break;
			}
			case 1/*STEPPED*/:
				r = frames[i + 1/*R*/];
				g = frames[i + 2/*G*/];
				b = frames[i + 3/*B*/];
				break;
			default:
				r = this.getBezierValue(time, i, 1/*R*/, curveType - 2/*BEZIER*/);
				g = this.getBezierValue(time, i, 2/*G*/, curveType + 18/*BEZIER_SIZE*/ - 2/*BEZIER*/);
				b = this.getBezierValue(time, i, 3/*B*/, curveType + 18/*BEZIER_SIZE*/ * 2 - 2/*BEZIER*/);
		}

		if (alpha !== 1) {
			if (from === MixFrom.setup) {
				r = setup.r + (r - setup.r) * alpha;
				g = setup.g + (g - setup.g) * alpha;
				b = setup.b + (b - setup.b) * alpha;
			} else {
				r = color.r + (r - color.r) * alpha;
				g = color.g + (g - color.g) * alpha;
				b = color.b + (b - color.b) * alpha;
			}
		}
		color.r = r < 0 ? 0 : (r > 1 ? 1 : r);
		color.g = g < 0 ? 0 : (g > 1 ? 1 : g);
		color.b = b < 0 ? 0 : (b > 1 ? 1 : b);
		return i;
	}
}

/** Changes RGB for a slot's {@link SlotPose.color}. */
export class SlotRGBTimeline extends RGBTimeline implements SlotTimeline {
	readonly slotIndex: number;

	constructor (frameCount: number, bezierCount: number, slotIndex: number) {
		super(frameCount, bezierCount, `${Property.rgb}|${slotIndex}`);
		this.slotIndex = slotIndex;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const slot = skeleton.slots[this.slotIndex];
		if (!slot.bone.active) return lastFrame;
		return this.apply1((constrained ? slot.constrain(skeleton) : slot.pose).color, slot.data.setupPose.color, time, alpha, from, lastFrame);
	}
}

/** Changes RGB for a group's {@link GroupPose.color}. */
export class GroupRGBTimeline extends RGBTimeline implements GroupTimeline {
	readonly groupIndex: number;

	constructor (frameCount: number, bezierCount: number, groupIndex: number) {
		super(frameCount, bezierCount, `${Property.groupRgb}|${groupIndex}`);
		this.groupIndex = groupIndex;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const group = skeleton.groups[this.groupIndex];
		return this.apply1((constrained ? group.constrain(skeleton) : group.pose).color, group.data.setupPose.color, time, alpha, from, lastFrame);
	}
}

/** The base class for timelines that change the alpha of a {@link Color}. */
export abstract class AlphaTimeline extends CurveTimeline1 {
	constructor (frameCount: number, bezierCount: number, propertyId: string) {
		super(frameCount, bezierCount, propertyId);
	}

	protected apply1 (color: Color, setup: Color, time: number, alpha: number, from: MixFrom, lastFrame: number): number {
		const frames = this.frames;
		if (time < frames[0]) {
			switch (from) {
				case MixFrom.setup: color.a = setup.a; break;
				case MixFrom.first: color.a += (setup.a - color.a) * alpha; break;
			}
			return lastFrame;
		}

		const frame = Timeline.search(frames, time, 2/*ENTRIES*/, lastFrame);
		let a = this.getCurveValue(time, frame);
		if (alpha !== 1) {
			if (from === MixFrom.setup)
				a = setup.a + (a - setup.a) * alpha;
			else
				a = color.a + (a - color.a) * alpha;
		}
		color.a = a < 0 ? 0 : (a > 1 ? 1 : a);
		return frame;
	}
}

/** Changes alpha for a slot's {@link SlotPose.color}. */
export class SlotAlphaTimeline extends AlphaTimeline implements SlotTimeline {
	readonly slotIndex: number;

	constructor (frameCount: number, bezierCount: number, slotIndex: number) {
		super(frameCount, bezierCount, `${Property.alpha}|${slotIndex}`);
		this.slotIndex = slotIndex;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const slot = skeleton.slots[this.slotIndex];
		if (!slot.bone.active) return lastFrame;
		return this.apply1((constrained ? slot.constrain(skeleton) : slot.pose).color, slot.data.setupPose.color, time, alpha, from, lastFrame);
	}
}

/** Changes alpha for a group's {@link GroupPose.color}. */
export class GroupAlphaTimeline extends AlphaTimeline implements GroupTimeline {
	readonly groupIndex: number;

	constructor (frameCount: number, bezierCount: number, groupIndex: number) {
		super(frameCount, bezierCount, `${Property.groupAlpha}|${groupIndex}`);
		this.groupIndex = groupIndex;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const group = skeleton.groups[this.groupIndex];
		return this.apply1((constrained ? group.constrain(skeleton) : group.pose).color, group.data.setupPose.color, time, alpha, from, lastFrame);
	}
}

/** The base class for timelines that change a blend mode, fallback, spill, and amount. The blend mode, fallback, and spill are
 * stepped. The blend amount isn't comparable between blend modes, so it is held when the next frame has a different blend mode
 * and set rather than mixed when the pose has a different blend mode. */
export abstract class BlendTimeline extends CurveTimeline {
	constructor (frameCount: number, bezierCount: number, propertyId: string) {
		super(frameCount, bezierCount, propertyId);
	}

	getFrameEntries () {
		return 3/*ENTRIES*/;
	}

	/** Sets the time, blend mode, blend fallback, blend spill, and blend amount for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param time The frame time in seconds.
	 * @param fallback Not a {@link BlendMode.isSpecial | special} blend mode, as {@link BlendPose.blendFallback}. */
	setFrame (frame: number, time: number, mode: BlendMode, fallback: BlendMode, spill: boolean, amount: number) {
		if (BlendMode.isSpecial(fallback)) throw new Error("fallback cannot be a special blend mode.");
		frame *= 3/*ENTRIES*/;
		this.frames[frame] = time;
		this.frames[frame + 1/*AMOUNT*/] = amount;
		this.frames[frame + 2/*BLEND*/] = mode | fallback << 5 | (spill ? 1024 : 0); // Blend: mode | fallback << 5 | spill << 10.
	}

	/** @internal */
	amount (time: number, frame: number): number {
		const frames = this.frames;
		const curveType = this.curves[frame / 3/*ENTRIES*/];
		if (curveType !== 1/*STEPPED*/ && ((frames[frame + 2/*BLEND*/] ^ frames[frame + 3/*ENTRIES*/ + 2/*BLEND*/]) & 31) !== 0)
			return frames[frame + 1/*AMOUNT*/];
		switch (curveType) {
			case 0/*LINEAR*/: {
				const before = frames[frame], amount = frames[frame + 1/*AMOUNT*/];
				return amount + (time - before) / (frames[frame + 3/*ENTRIES*/] - before) * (frames[frame + 3/*ENTRIES*/ + 1/*AMOUNT*/] - amount);
			}
			case 1/*STEPPED*/:
				return frames[frame + 1/*AMOUNT*/];
		}
		return this.getBezierValue(time, frame, 1/*AMOUNT*/, curveType - 2/*BEZIER*/);
	}

	protected apply1 (pose: BlendPose, setup: BlendPose, time: number, alpha: number, from: MixFrom, mixOut: boolean, lastFrame: number): number {
		const frames = this.frames;
		if (time < frames[0]) {
			if (from === MixFrom.current) return lastFrame;
			if (from === MixFrom.setup || pose._blendMode !== setup._blendMode)
				pose.blendAmount = setup.blendAmount;
			else
				pose.blendAmount += (setup.blendAmount - pose.blendAmount) * alpha;
			pose._blendMode = setup._blendMode;
			pose._blendFallback = setup._blendFallback;
			pose.blendSpill = setup.blendSpill;
			return lastFrame;
		}

		const frame = Timeline.search(frames, time, 3/*ENTRIES*/, lastFrame), blend = frames[frame + 2/*BLEND*/];
		const base = from === MixFrom.setup ? setup : pose;
		const mode: BlendMode = blend & 31;
		let amount = this.amount(time, frame);
		const baseAmount = base.blendAmount;
		if (mode === base._blendMode) amount = baseAmount + (amount - baseAmount) * alpha;
		if (mixOut) {
			pose.blendAmount = mode === base._blendMode ? amount : baseAmount;
			pose._blendMode = base._blendMode;
			pose._blendFallback = base._blendFallback;
			pose.blendSpill = base.blendSpill;
		} else {
			pose.blendAmount = amount;
			pose._blendMode = mode;
			pose._blendFallback = blend >> 5 & 31;
			pose.blendSpill = (blend & 1024) !== 0;
		}
		return frame;
	}
}

/** Changes {@link SlotPose.blendMode}, {@link SlotPose.blendFallback}, {@link SlotPose.blendSpill}, and
 * {@link SlotPose.blendAmount}. */
export class SlotBlendTimeline extends BlendTimeline implements SlotTimeline {
	readonly slotIndex: number;

	constructor (frameCount: number, bezierCount: number, slotIndex: number) {
		super(frameCount, bezierCount, `${Property.slotBlend}|${slotIndex}`);
		this.slotIndex = slotIndex;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const slot = skeleton.slots[this.slotIndex];
		if (!slot.bone.active) return lastFrame;
		return this.apply1(constrained ? slot.constrain(skeleton) : slot.pose, slot.data.setupPose, time, alpha, from, mixOut, lastFrame);
	}
}

/** Changes {@link GroupPose.blendMode}, {@link GroupPose.blendFallback}, {@link GroupPose.blendSpill}, and
 * {@link GroupPose.blendAmount}. */
export class GroupBlendTimeline extends BlendTimeline implements GroupTimeline {
	readonly groupIndex: number;

	constructor (frameCount: number, bezierCount: number, groupIndex: number) {
		super(frameCount, bezierCount, `${Property.groupBlend}|${groupIndex}`);
		this.groupIndex = groupIndex;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const group = skeleton.groups[this.groupIndex];
		return this.apply1(constrained ? group.constrain(skeleton) : group.pose, group.data.setupPose, time, alpha, from, mixOut, lastFrame);
	}
}

/** The base class for timelines that change a light {@link Color}, alpha, and the RGB of a dark {@link Color} for tint
 * black. */
export abstract class RGBA2Timeline extends CurveTimeline {
	constructor (frameCount: number, bezierCount: number, ...propertyIds: string[]) {
		super(frameCount, bezierCount, ...propertyIds);
	}

	getFrameEntries () {
		return 8/*ENTRIES*/;
	}

	/** Sets the time, light color, and dark color for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param time The frame time in seconds. */
	setFrame (frame: number, time: number, r: number, g: number, b: number, a: number, r2: number, g2: number, b2: number) {
		frame <<= 3;
		this.frames[frame] = time;
		this.frames[frame + 1/*R*/] = r;
		this.frames[frame + 2/*G*/] = g;
		this.frames[frame + 3/*B*/] = b;
		this.frames[frame + 4/*A*/] = a;
		this.frames[frame + 5/*R2*/] = r2;
		this.frames[frame + 6/*G2*/] = g2;
		this.frames[frame + 7/*B2*/] = b2;
	}

	protected apply1 (light: Color, dark: Color, setupLight: Color, setupDark: Color, time: number, alpha: number, from: MixFrom, lastFrame: number): number {
		let r2 = 0, g2 = 0, b2 = 0;
		const frames = this.frames;
		if (time < frames[0]) {
			switch (from) {
				case MixFrom.setup: {
					light.setFromColor(setupLight);
					dark.r = setupDark.r;
					dark.g = setupDark.g;
					dark.b = setupDark.b;
					break;
				}
				case MixFrom.first: {
					light.add((setupLight.r - light.r) * alpha, (setupLight.g - light.g) * alpha, (setupLight.b - light.b) * alpha,
						(setupLight.a - light.a) * alpha);
					dark.r += (setupDark.r - dark.r) * alpha;
					dark.g += (setupDark.g - dark.g) * alpha;
					dark.b += (setupDark.b - dark.b) * alpha;
					break;
				}
			}
			return lastFrame;
		}

		let r = 0, g = 0, b = 0, a = 0;
		const i = Timeline.search(frames, time, 8/*ENTRIES*/, lastFrame);
		const curveType = this.curves[i >> 3];
		switch (curveType) {
			case 0/*LINEAR*/: {
				const before = frames[i];
				r = frames[i + 1/*R*/];
				g = frames[i + 2/*G*/];
				b = frames[i + 3/*B*/];
				a = frames[i + 4/*A*/];
				r2 = frames[i + 5/*R2*/];
				g2 = frames[i + 6/*G2*/];
				b2 = frames[i + 7/*B2*/];
				const t = (time - before) / (frames[i + 8/*ENTRIES*/] - before);
				r += (frames[i + 8/*ENTRIES*/ + 1/*R*/] - r) * t;
				g += (frames[i + 8/*ENTRIES*/ + 2/*G*/] - g) * t;
				b += (frames[i + 8/*ENTRIES*/ + 3/*B*/] - b) * t;
				a += (frames[i + 8/*ENTRIES*/ + 4/*A*/] - a) * t;
				r2 += (frames[i + 8/*ENTRIES*/ + 5/*R2*/] - r2) * t;
				g2 += (frames[i + 8/*ENTRIES*/ + 6/*G2*/] - g2) * t;
				b2 += (frames[i + 8/*ENTRIES*/ + 7/*B2*/] - b2) * t;
				break;
			}
			case 1/*STEPPED*/:
				r = frames[i + 1/*R*/];
				g = frames[i + 2/*G*/];
				b = frames[i + 3/*B*/];
				a = frames[i + 4/*A*/];
				r2 = frames[i + 5/*R2*/];
				g2 = frames[i + 6/*G2*/];
				b2 = frames[i + 7/*B2*/];
				break;
			default:
				r = this.getBezierValue(time, i, 1/*R*/, curveType - 2/*BEZIER*/);
				g = this.getBezierValue(time, i, 2/*G*/, curveType + 18/*BEZIER_SIZE*/ - 2/*BEZIER*/);
				b = this.getBezierValue(time, i, 3/*B*/, curveType + 18/*BEZIER_SIZE*/ * 2 - 2/*BEZIER*/);
				a = this.getBezierValue(time, i, 4/*A*/, curveType + 18/*BEZIER_SIZE*/ * 3 - 2/*BEZIER*/);
				r2 = this.getBezierValue(time, i, 5/*R2*/, curveType + 18/*BEZIER_SIZE*/ * 4 - 2/*BEZIER*/);
				g2 = this.getBezierValue(time, i, 6/*G2*/, curveType + 18/*BEZIER_SIZE*/ * 5 - 2/*BEZIER*/);
				b2 = this.getBezierValue(time, i, 7/*B2*/, curveType + 18/*BEZIER_SIZE*/ * 6 - 2/*BEZIER*/);
		}

		if (alpha === 1)
			light.set(r, g, b, a);
		else if (from === MixFrom.setup) {
			light.set(setupLight.r + (r - setupLight.r) * alpha, setupLight.g + (g - setupLight.g) * alpha,
				setupLight.b + (b - setupLight.b) * alpha, setupLight.a + (a - setupLight.a) * alpha);
			r2 = setupDark.r + (r2 - setupDark.r) * alpha;
			g2 = setupDark.g + (g2 - setupDark.g) * alpha;
			b2 = setupDark.b + (b2 - setupDark.b) * alpha;
		} else {
			light.add((r - light.r) * alpha, (g - light.g) * alpha, (b - light.b) * alpha, (a - light.a) * alpha);
			r2 = dark.r + (r2 - dark.r) * alpha;
			g2 = dark.g + (g2 - dark.g) * alpha;
			b2 = dark.b + (b2 - dark.b) * alpha;
		}
		dark.r = r2 < 0 ? 0 : (r2 > 1 ? 1 : r2);
		dark.g = g2 < 0 ? 0 : (g2 > 1 ? 1 : g2);
		dark.b = b2 < 0 ? 0 : (b2 > 1 ? 1 : b2);
		return i;
	}
}

/** Changes {@link SlotPose.color} and {@link SlotPose.darkColor} for tint black. */
export class SlotRGBA2Timeline extends RGBA2Timeline implements SlotTimeline {
	readonly slotIndex: number;

	constructor (frameCount: number, bezierCount: number, slotIndex: number) {
		super(frameCount, bezierCount, `${Property.rgb}|${slotIndex}`, `${Property.alpha}|${slotIndex}`, `${Property.rgb2}|${slotIndex}`);
		this.slotIndex = slotIndex;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const slot = skeleton.slots[this.slotIndex];
		if (!slot.bone.active) return lastFrame;
		const pose = constrained ? slot.constrain(skeleton) : slot.pose, setup = slot.data.setupPose;
		// biome-ignore lint/style/noNonNullAssertion: a slot with a tint black timeline has a dark color
		return this.apply1(pose.color, pose.darkColor!, setup.color, setup.darkColor!, time, alpha, from, lastFrame);
	}
}

/** Changes {@link GroupPose.color} and {@link GroupPose.darkColor} for tint black. */
export class GroupRGBA2Timeline extends RGBA2Timeline implements GroupTimeline {
	readonly groupIndex: number;

	constructor (frameCount: number, bezierCount: number, groupIndex: number) {
		super(frameCount, bezierCount, `${Property.groupRgb}|${groupIndex}`, `${Property.groupAlpha}|${groupIndex}`, `${Property.groupRgb2}|${groupIndex}`);
		this.groupIndex = groupIndex;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const group = skeleton.groups[this.groupIndex];
		const pose = constrained ? group.constrain(skeleton) : group.pose, setup = group.data.setupPose;
		// biome-ignore lint/style/noNonNullAssertion: a group with a tint black timeline has a dark color
		return this.apply1(pose.color, pose.darkColor!, setup.color, setup.darkColor!, time, alpha, from, lastFrame);
	}
}

/** The base class for timelines that change the RGB of a light {@link Color} and a dark {@link Color} for tint black. */
export abstract class RGB2Timeline extends CurveTimeline {
	constructor (frameCount: number, bezierCount: number, ...propertyIds: string[]) {
		super(frameCount, bezierCount, ...propertyIds);
	}

	getFrameEntries () {
		return 7/*ENTRIES*/;
	}

	/** Sets the time, light color, and dark color for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param time The frame time in seconds. */
	setFrame (frame: number, time: number, r: number, g: number, b: number, r2: number, g2: number, b2: number) {
		frame *= 7/*ENTRIES*/;
		this.frames[frame] = time;
		this.frames[frame + 1/*R*/] = r;
		this.frames[frame + 2/*G*/] = g;
		this.frames[frame + 3/*B*/] = b;
		this.frames[frame + 4/*R2*/] = r2;
		this.frames[frame + 5/*G2*/] = g2;
		this.frames[frame + 6/*B2*/] = b2;
	}

	protected apply1 (light: Color, dark: Color, setupLight: Color, setupDark: Color, time: number, alpha: number, from: MixFrom, lastFrame: number): number {
		let r = 0, g = 0, b = 0, r2 = 0, g2 = 0, b2 = 0;
		const frames = this.frames;
		if (time < frames[0]) {
			switch (from) {
				case MixFrom.setup:
					light.r = setupLight.r;
					light.g = setupLight.g;
					light.b = setupLight.b;
					dark.r = setupDark.r;
					dark.g = setupDark.g;
					dark.b = setupDark.b;
					break;
				case MixFrom.first:
					light.r += (setupLight.r - light.r) * alpha;
					light.g += (setupLight.g - light.g) * alpha;
					light.b += (setupLight.b - light.b) * alpha;
					dark.r += (setupDark.r - dark.r) * alpha;
					dark.g += (setupDark.g - dark.g) * alpha;
					dark.b += (setupDark.b - dark.b) * alpha;
					break;
			}
			return lastFrame;
		}

		const i = Timeline.search(frames, time, 7/*ENTRIES*/, lastFrame);
		const curveType = this.curves[i / 7/*ENTRIES*/];
		switch (curveType) {
			case 0/*LINEAR*/: {
				const before = frames[i];
				r = frames[i + 1/*R*/];
				g = frames[i + 2/*G*/];
				b = frames[i + 3/*B*/];
				r2 = frames[i + 4/*R2*/];
				g2 = frames[i + 5/*G2*/];
				b2 = frames[i + 6/*B2*/];
				const t = (time - before) / (frames[i + 7/*ENTRIES*/] - before);
				r += (frames[i + 7/*ENTRIES*/ + 1/*R*/] - r) * t;
				g += (frames[i + 7/*ENTRIES*/ + 2/*G*/] - g) * t;
				b += (frames[i + 7/*ENTRIES*/ + 3/*B*/] - b) * t;
				r2 += (frames[i + 7/*ENTRIES*/ + 4/*R2*/] - r2) * t;
				g2 += (frames[i + 7/*ENTRIES*/ + 5/*G2*/] - g2) * t;
				b2 += (frames[i + 7/*ENTRIES*/ + 6/*B2*/] - b2) * t;
				break;
			}
			case 1/*STEPPED*/:
				r = frames[i + 1/*R*/];
				g = frames[i + 2/*G*/];
				b = frames[i + 3/*B*/];
				r2 = frames[i + 4/*R2*/];
				g2 = frames[i + 5/*G2*/];
				b2 = frames[i + 6/*B2*/];
				break;
			default:
				r = this.getBezierValue(time, i, 1/*R*/, curveType - 2/*BEZIER*/);
				g = this.getBezierValue(time, i, 2/*G*/, curveType + 18/*BEZIER_SIZE*/ - 2/*BEZIER*/);
				b = this.getBezierValue(time, i, 3/*B*/, curveType + 18/*BEZIER_SIZE*/ * 2 - 2/*BEZIER*/);
				r2 = this.getBezierValue(time, i, 4/*R2*/, curveType + 18/*BEZIER_SIZE*/ * 3 - 2/*BEZIER*/);
				g2 = this.getBezierValue(time, i, 5/*G2*/, curveType + 18/*BEZIER_SIZE*/ * 4 - 2/*BEZIER*/);
				b2 = this.getBezierValue(time, i, 6/*B2*/, curveType + 18/*BEZIER_SIZE*/ * 5 - 2/*BEZIER*/);
		}

		if (alpha !== 1) {
			if (from === MixFrom.setup) {
				r = setupLight.r + (r - setupLight.r) * alpha;
				g = setupLight.g + (g - setupLight.g) * alpha;
				b = setupLight.b + (b - setupLight.b) * alpha;
				r2 = setupDark.r + (r2 - setupDark.r) * alpha;
				g2 = setupDark.g + (g2 - setupDark.g) * alpha;
				b2 = setupDark.b + (b2 - setupDark.b) * alpha;
			} else {
				r = light.r + (r - light.r) * alpha;
				g = light.g + (g - light.g) * alpha;
				b = light.b + (b - light.b) * alpha;
				r2 = dark.r + (r2 - dark.r) * alpha;
				g2 = dark.g + (g2 - dark.g) * alpha;
				b2 = dark.b + (b2 - dark.b) * alpha;
			}
		}
		light.r = r < 0 ? 0 : (r > 1 ? 1 : r);
		light.g = g < 0 ? 0 : (g > 1 ? 1 : g);
		light.b = b < 0 ? 0 : (b > 1 ? 1 : b);
		dark.r = r2 < 0 ? 0 : (r2 > 1 ? 1 : r2);
		dark.g = g2 < 0 ? 0 : (g2 > 1 ? 1 : g2);
		dark.b = b2 < 0 ? 0 : (b2 > 1 ? 1 : b2);
		return i;
	}
}

/** Changes RGB for a slot's {@link SlotPose.color} and {@link SlotPose.darkColor} for tint black. */
export class SlotRGB2Timeline extends RGB2Timeline implements SlotTimeline {
	readonly slotIndex: number;

	constructor (frameCount: number, bezierCount: number, slotIndex: number) {
		super(frameCount, bezierCount, `${Property.rgb}|${slotIndex}`, `${Property.rgb2}|${slotIndex}`);
		this.slotIndex = slotIndex;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const slot = skeleton.slots[this.slotIndex];
		if (!slot.bone.active) return lastFrame;
		const pose = constrained ? slot.constrain(skeleton) : slot.pose, setup = slot.data.setupPose;
		// biome-ignore lint/style/noNonNullAssertion: a slot with a tint black timeline has a dark color
		return this.apply1(pose.color, pose.darkColor!, setup.color, setup.darkColor!, time, alpha, from, lastFrame);
	}
}

/** Changes RGB for a group's {@link GroupPose.color} and {@link GroupPose.darkColor} for tint black. */
export class GroupRGB2Timeline extends RGB2Timeline implements GroupTimeline {
	readonly groupIndex: number;

	constructor (frameCount: number, bezierCount: number, groupIndex: number) {
		super(frameCount, bezierCount, `${Property.groupRgb}|${groupIndex}`, `${Property.groupRgb2}|${groupIndex}`);
		this.groupIndex = groupIndex;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const group = skeleton.groups[this.groupIndex];
		const pose = constrained ? group.constrain(skeleton) : group.pose, setup = group.data.setupPose;
		// biome-ignore lint/style/noNonNullAssertion: a group with a tint black timeline has a dark color
		return this.apply1(pose.color, pose.darkColor!, setup.color, setup.darkColor!, time, alpha, from, lastFrame);
	}
}

/** Changes {@link GroupPose.clipThreshold} and {@link GroupPose.clipSoftness}. Not additive. */
export class GroupClipTimeline extends CurveTimeline implements GroupTimeline {
	readonly groupIndex: number;

	constructor (frameCount: number, bezierCount: number, groupIndex: number) {
		super(frameCount, bezierCount, `${Property.groupClip}|${groupIndex}`);
		this.groupIndex = groupIndex;
	}

	getFrameEntries () {
		return 3/*ENTRIES*/;
	}

	/** Sets the time, threshold, and softness for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param time The frame time in seconds. */
	setFrame (frame: number, time: number, threshold: number, softness: number) {
		frame *= 3/*ENTRIES*/;
		this.frames[frame] = time;
		this.frames[frame + 1/*THRESHOLD*/] = threshold;
		this.frames[frame + 2/*SOFTNESS*/] = softness;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const group = skeleton.groups[this.groupIndex];
		const pose = constrained ? group.constrain(skeleton) : group.pose, setup = group.data.setupPose;

		const frames = this.frames;
		if (time < frames[0]) {
			switch (from) {
				case MixFrom.setup:
					pose.clipThreshold = setup.clipThreshold;
					pose.clipSoftness = setup.clipSoftness;
					break;
				case MixFrom.first:
					pose.clipThreshold += (setup.clipThreshold - pose.clipThreshold) * alpha;
					pose.clipSoftness += (setup.clipSoftness - pose.clipSoftness) * alpha;
					break;
			}
			return lastFrame;
		}

		let threshold = 0, softness = 0;
		const i = Timeline.search(frames, time, 3/*ENTRIES*/, lastFrame);
		const curveType = this.curves[i / 3/*ENTRIES*/];
		switch (curveType) {
			case 0/*LINEAR*/: {
				const before = frames[i];
				threshold = frames[i + 1/*THRESHOLD*/];
				softness = frames[i + 2/*SOFTNESS*/];
				const t = (time - before) / (frames[i + 3/*ENTRIES*/] - before);
				threshold += (frames[i + 3/*ENTRIES*/ + 1/*THRESHOLD*/] - threshold) * t;
				softness += (frames[i + 3/*ENTRIES*/ + 2/*SOFTNESS*/] - softness) * t;
				break;
			}
			case 1/*STEPPED*/:
				threshold = frames[i + 1/*THRESHOLD*/];
				softness = frames[i + 2/*SOFTNESS*/];
				break;
			default:
				threshold = this.getBezierValue(time, i, 1/*THRESHOLD*/, curveType - 2/*BEZIER*/);
				softness = this.getBezierValue(time, i, 2/*SOFTNESS*/, curveType + 18/*BEZIER_SIZE*/ - 2/*BEZIER*/);
		}

		const base = from === MixFrom.setup ? setup : pose;
		pose.clipThreshold = base.clipThreshold + (threshold - base.clipThreshold) * alpha;
		pose.clipSoftness = base.clipSoftness + (softness - base.clipSoftness) * alpha;
		return i;
	}
}

/** Changes {@link SlotPose.attachment}. */
export class AttachmentTimeline extends Timeline implements SlotTimeline {
	slotIndex = 0;

	/** The attachment name for each key frame. May contain null values to clear the attachment. */
	attachmentNames: Array<string | null>;

	constructor (frameCount: number, slotIndex: number) {
		super(frameCount, `${Property.attachment}|${slotIndex}`);
		this.slotIndex = slotIndex;
		this.attachmentNames = new Array<string>(frameCount);
		this.instant = true;
	}

	getFrameCount () {
		return this.frames.length;
	}

	/** Sets the time in seconds and the attachment name for the specified key frame. */
	setFrame (frame: number, time: number, attachmentName: string | null) {
		this.frames[frame] = time;
		this.attachmentNames[frame] = attachmentName;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event>, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		const before = mixOut || time < this.frames[0];
		if (before && from === MixFrom.current) return lastFrame;
		const slot = skeleton.slots[this.slotIndex];
		if (!slot.bone.active) return lastFrame;

		let name: string | null;
		let frame = lastFrame;
		if (before)
			name = slot.data.attachmentName;
		else {
			frame = Timeline.search(this.frames, time, lastFrame);
			name = this.attachmentNames[frame];
		}
		const attachment = !name ? null : skeleton.getAttachment(this.slotIndex, name);
		if (!constrained)
			slot.pose.setAttachment(attachment);
		else if (slot.appliedPose.attachment !== attachment) //
			slot.constrain(skeleton).setAttachment(attachment);
		return frame;
	}

	setAttachment (skeleton: Skeleton, pose: SlotPose, attachmentName: string | null) {
		pose.setAttachment(!attachmentName ? null : skeleton.getAttachment(this.slotIndex, attachmentName));
	}
}

/** Changes {@link SlotPose.deform} to deform a {@link VertexAttachment}. */
export class DeformTimeline extends PercentTimeline implements SlotTimeline {
	readonly slotIndex: number;

	/** The attachment that will be deformed.
	 *
	 * See {@link VertexAttachment.getTimelineAttachment}. */
	readonly attachment: VertexAttachment;

	/** The vertices for each key frame. */
	vertices: Array<NumberArrayLike>;

	constructor (frameCount: number, bezierCount: number, slotIndex: number, attachment: VertexAttachment) {
		super(frameCount, bezierCount, propertyId(Property.deform, attachment.id, slotIndex, 0));
		this.slotIndex = slotIndex;
		this.attachment = attachment;
		this.vertices = new Array<NumberArrayLike>(frameCount);
		this.additive = true;
	}

	getFrameCount () {
		return this.frames.length;
	}

	/** Sets the time and vertices for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param time The frame time in seconds.
	 * @param vertices Absolute vertex positions and deform offsets, {@link VertexAttachment.deformLength} values. */
	setFrame (frame: number, time: number, vertices: NumberArrayLike) {
		this.frames[frame] = time;
		this.vertices[frame] = vertices;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Event[] | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const slots = skeleton.slots;
		if (!this.attachment.isTimelineActive(slots, this.slotIndex, constrained)) return lastFrame;
		const timelineSlots = this.attachment.timelineSlots;

		const frames = this.frames;
		if (time < frames[0]) {
			this.applyBeforeFirst(slots[this.slotIndex], constrained, alpha, from);
			for (const slotIndex of timelineSlots)
				this.applyBeforeFirst(slots[slotIndex], constrained, alpha, from);
			return lastFrame;
		}

		let v1: NumberArrayLike, v2: NumberArrayLike | null;
		let percent: number;
		let frame = frames.length - 1;
		if (time >= frames[frame]) {
			percent = 0;
			v1 = this.vertices[frame];
			v2 = null;
		} else {
			frame = Timeline.search(frames, time, lastFrame);
			percent = this.getCurvePercent(time, frame);
			v1 = this.vertices[frame];
			v2 = this.vertices[frame + 1];
		}

		const vertexCount = this.vertices[0].length;
		this.applyToSlot(slots[this.slotIndex], constrained, v1, v2, percent, vertexCount, alpha, from, add);
		for (const slotIndex of timelineSlots)
			this.applyToSlot(slots[slotIndex], constrained, v1, v2, percent, vertexCount, alpha, from, add);
		return frame;
	}

	private applyBeforeFirst (slot: Slot, constrained: boolean, alpha: number, from: MixFrom) {
		const pose = timelinePose(slot, this.attachment, constrained);
		if (pose == null) return;
		if (pose.deform.length === 0) from = MixFrom.setup;
		switch (from) {
			case MixFrom.setup: pose.writableDeform(false).length = 0; break;
			case MixFrom.first: {
				if (alpha === 1) {
					pose.writableDeform(false).length = 0;
					return;
				}
				const vertexCount = this.vertices[0].length;
				const deform = pose.writableDeform(true);
				deform.length = vertexCount;
				const vertexAttachment = pose.attachment as VertexAttachment;
				const split = vertexAttachment.unweightedVertexCount;
				const setupVertices = vertexAttachment.vertices;
				for (let i = 0; i < split; i++)
					deform[i] += (setupVertices[i] - deform[i]) * alpha;
				alpha = 1 - alpha;
				for (let i = split; i < vertexCount; i++)
					deform[i] *= alpha;
			}
		}
	}

	private applyToSlot (slot: Slot, constrained: boolean, v1: NumberArrayLike, v2: NumberArrayLike | null, percent: number, vertexCount: number,
		alpha: number, from: MixFrom, add: boolean) {
		const pose = timelinePose(slot, this.attachment, constrained);
		if (pose == null) return;
		const vertexAttachment = pose.attachment as VertexAttachment;
		if (pose.deform.length === 0) from = MixFrom.setup;
		const fromSetup = from === MixFrom.setup;
		const deform = pose.writableDeform(!fromSetup && (add || alpha !== 1));
		deform.length = vertexCount;
		const split = vertexAttachment.unweightedVertexCount;

		if (v2 === null) { // Time is after last frame.
			if (alpha === 1) {
				if (add && !fromSetup) { // No alpha.
					const setupVertices = vertexAttachment.vertices;
					for (let i = 0; i < split; i++)
						deform[i] += v1[i] - setupVertices[i];
					for (let i = split; i < vertexCount; i++)
						deform[i] += v1[i];
				} else // Positions or offsets, no alpha.
					Utils.arrayCopy(v1, 0, deform, 0, vertexCount);
			} else if (fromSetup) { // With alpha.
				const setupVertices = vertexAttachment.vertices;
				for (let i = 0; i < split; i++) {
					const setup = setupVertices[i];
					deform[i] = setup + (v1[i] - setup) * alpha;
				}
				for (let i = split; i < vertexCount; i++)
					deform[i] = v1[i] * alpha;
			} else if (add) { // With alpha.
				const setupVertices = vertexAttachment.vertices;
				for (let i = 0; i < split; i++)
					deform[i] += (v1[i] - setupVertices[i]) * alpha;
				for (let i = split; i < vertexCount; i++)
					deform[i] += v1[i] * alpha;
			} else { // Positions or offsets, with alpha.
				for (let i = 0; i < vertexCount; i++)
					deform[i] += (v1[i] - deform[i]) * alpha;
			}
		} else { // Between frames.
			if (alpha === 1) {
				if (add && !fromSetup) { // No alpha.
					const setupVertices = vertexAttachment.vertices;
					for (let i = 0; i < split; i++) {
						const prev = v1[i];
						deform[i] += prev + (v2[i] - prev) * percent - setupVertices[i];
					}
					for (let i = split; i < vertexCount; i++) {
						const prev = v1[i];
						deform[i] += prev + (v2[i] - prev) * percent;
					}
				} else if (percent === 0)
					Utils.arrayCopy(v1, 0, deform, 0, vertexCount);
				else { // Positions or offsets, no alpha.
					for (let i = 0; i < vertexCount; i++) {
						const prev = v1[i];
						deform[i] = prev + (v2[i] - prev) * percent;
					}
				}
			} else if (fromSetup) { // With alpha.
				const setupVertices = vertexAttachment.vertices;
				for (let i = 0; i < split; i++) {
					const prev = v1[i], setup = setupVertices[i];
					deform[i] = setup + (prev + (v2[i] - prev) * percent - setup) * alpha;
				}
				for (let i = split; i < vertexCount; i++) {
					const prev = v1[i];
					deform[i] = (prev + (v2[i] - prev) * percent) * alpha;
				}
			} else if (add) { // With alpha.
				const setupVertices = vertexAttachment.vertices;
				for (let i = 0; i < split; i++) {
					const prev = v1[i];
					deform[i] += (prev + (v2[i] - prev) * percent - setupVertices[i]) * alpha;
				}
				for (let i = split; i < vertexCount; i++) {
					const prev = v1[i];
					deform[i] += (prev + (v2[i] - prev) * percent) * alpha;
				}
			} else { // Positions or offsets, with alpha.
				for (let i = 0; i < vertexCount; i++) {
					const prev = v1[i];
					deform[i] += (prev + (v2[i] - prev) * percent - deform[i]) * alpha;
				}
			}
		}
	}
}

/** The setup block of the pose's attachment, which may be a linked shape of the timeline's. */
function setupBlock (pose: SlotPose): NumberArrayLike {
	// biome-ignore lint/style/noNonNullAssertion: the pose has an attachment with a setup block, see timelinePose
	return pose.attachment!.getSetupBlock()!;
}

/** Returns the slot's pose if its bone is active and its attachment is animated by timelines for the specified attachment. */
function timelinePose (slot: Slot, attachment: Attachment, constrained: boolean): SlotPose | null {
	if (!slot.bone.active) return null;
	const pose = constrained ? slot.appliedPose : slot.pose;
	const current = pose.attachment;
	if (current == null || current.timelineAttachment !== attachment) return null;
	return constrained ? slot.constrain(slot.skeleton) : pose;
}

/** An interface for timelines that change a property in the {@link SlotPose.block | block} of a slot's
 * {@link ShapeAttachment}, and of the attachment's {@link Attachment.timelineSlots | timeline slots}. Not additive. */
export interface StyleTimeline extends SlotTimeline {
	attachment: ShapeAttachment;

	blockIndex: number;
}

/** Changes a float property in the {@link SlotPose.block | block} of a slot's {@link ShapeAttachment}. */
export class StyleTimeline1 extends CurveTimeline1 implements StyleTimeline {
	readonly slotIndex: number;

	/** The property's index in the block. */
	readonly blockIndex: number;

	readonly attachment: ShapeAttachment;

	constructor (frameCount: number, bezierCount: number, slotIndex: number, attachment: ShapeAttachment, blockIndex: number) {
		super(frameCount, bezierCount, propertyId(Property.style, attachment.id, slotIndex, blockIndex));
		this.slotIndex = slotIndex;
		this.attachment = attachment;
		this.blockIndex = blockIndex;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		const slots = skeleton.slots;
		let frame = this.applyToSlot(slots[this.slotIndex], time, alpha, from, constrained, lastFrame);
		for (const s of this.attachment.timelineSlots) {
			const f = this.applyToSlot(slots[s], time, alpha, from, constrained, lastFrame);
			if (f !== lastFrame) frame = f;
		}
		return frame;
	}

	private applyToSlot (slot: Slot, time: number, alpha: number, from: MixFrom, constrained: boolean, lastFrame: number): number {
		if (time < this.frames[0] && from === MixFrom.current) return lastFrame;
		const pose = timelinePose(slot, this.attachment, constrained);
		if (pose == null) return lastFrame;
		const block = pose.writableBlock(), blockIndex = this.blockIndex;
		const frame = this.frame(time, lastFrame);
		block[blockIndex] = this.getAbsoluteValue(time, frame, alpha, from, false, block[blockIndex], setupBlock(pose)[blockIndex]);
		return frame < 0 ? lastFrame : frame;
	}
}

/** Changes an RGBA color property in the {@link SlotPose.block | block} of a slot's {@link ShapeAttachment}. */
export class StyleColorTimeline extends CurveTimeline implements StyleTimeline {
	readonly slotIndex: number;

	/** The color's index in the block. */
	readonly blockIndex: number;

	readonly attachment: ShapeAttachment;

	/** @param blockIndex The color's index in the block. */
	constructor (frameCount: number, bezierCount: number, slotIndex: number, attachment: ShapeAttachment, blockIndex: number) {
		super(frameCount, bezierCount, propertyId(Property.style, attachment.id, slotIndex, blockIndex));
		this.slotIndex = slotIndex;
		this.attachment = attachment;
		this.blockIndex = blockIndex;
	}

	getFrameEntries () {
		return 5/*ENTRIES*/;
	}

	/** Sets the time and color for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param time The frame time in seconds. */
	setFrame (frame: number, time: number, r: number, g: number, b: number, a: number) {
		frame *= 5/*ENTRIES*/;
		this.frames[frame] = time;
		this.frames[frame + 1/*R*/] = r;
		this.frames[frame + 2/*G*/] = g;
		this.frames[frame + 3/*B*/] = b;
		this.frames[frame + 4/*A*/] = a;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		const slots = skeleton.slots;
		let frame = this.applyToSlot(slots[this.slotIndex], time, alpha, from, constrained, lastFrame);
		for (const s of this.attachment.timelineSlots) {
			const f = this.applyToSlot(slots[s], time, alpha, from, constrained, lastFrame);
			if (f !== lastFrame) frame = f;
		}
		return frame;
	}

	private applyToSlot (slot: Slot, time: number, alpha: number, from: MixFrom, constrained: boolean, lastFrame: number): number {
		if (time < this.frames[0] && from === MixFrom.current) return lastFrame;
		const pose = timelinePose(slot, this.attachment, constrained);
		if (pose == null) return lastFrame;
		const setup = setupBlock(pose);
		const block = pose.writableBlock();
		const bi = this.blockIndex;

		const frames = this.frames;
		if (time < frames[0]) {
			switch (from) {
				case MixFrom.setup:
					block[bi] = setup[bi];
					block[bi + 1] = setup[bi + 1];
					block[bi + 2] = setup[bi + 2];
					block[bi + 3] = setup[bi + 3];
					break;
				case MixFrom.first:
					block[bi] += (setup[bi] - block[bi]) * alpha;
					block[bi + 1] += (setup[bi + 1] - block[bi + 1]) * alpha;
					block[bi + 2] += (setup[bi + 2] - block[bi + 2]) * alpha;
					block[bi + 3] += (setup[bi + 3] - block[bi + 3]) * alpha;
					break;
			}
			return lastFrame;
		}

		let r = 0, g = 0, b = 0, a = 0;
		const i = Timeline.search(frames, time, 5/*ENTRIES*/, lastFrame);
		const curveType = this.curves[i / 5/*ENTRIES*/];
		switch (curveType) {
			case 0/*LINEAR*/: {
				const before = frames[i];
				r = frames[i + 1/*R*/];
				g = frames[i + 2/*G*/];
				b = frames[i + 3/*B*/];
				a = frames[i + 4/*A*/];
				const t = (time - before) / (frames[i + 5/*ENTRIES*/] - before);
				r += (frames[i + 5/*ENTRIES*/ + 1/*R*/] - r) * t;
				g += (frames[i + 5/*ENTRIES*/ + 2/*G*/] - g) * t;
				b += (frames[i + 5/*ENTRIES*/ + 3/*B*/] - b) * t;
				a += (frames[i + 5/*ENTRIES*/ + 4/*A*/] - a) * t;
				break;
			}
			case 1/*STEPPED*/:
				r = frames[i + 1/*R*/];
				g = frames[i + 2/*G*/];
				b = frames[i + 3/*B*/];
				a = frames[i + 4/*A*/];
				break;
			default:
				r = this.getBezierValue(time, i, 1/*R*/, curveType - 2/*BEZIER*/);
				g = this.getBezierValue(time, i, 2/*G*/, curveType + 18/*BEZIER_SIZE*/ - 2/*BEZIER*/);
				b = this.getBezierValue(time, i, 3/*B*/, curveType + 18/*BEZIER_SIZE*/ * 2 - 2/*BEZIER*/);
				a = this.getBezierValue(time, i, 4/*A*/, curveType + 18/*BEZIER_SIZE*/ * 3 - 2/*BEZIER*/);
		}

		if (alpha !== 1) {
			if (from === MixFrom.setup) {
				r = setup[bi] + (r - setup[bi]) * alpha;
				g = setup[bi + 1] + (g - setup[bi + 1]) * alpha;
				b = setup[bi + 2] + (b - setup[bi + 2]) * alpha;
				a = setup[bi + 3] + (a - setup[bi + 3]) * alpha;
			} else {
				r = block[bi] + (r - block[bi]) * alpha;
				g = block[bi + 1] + (g - block[bi + 1]) * alpha;
				b = block[bi + 2] + (b - block[bi + 2]) * alpha;
				a = block[bi + 3] + (a - block[bi + 3]) * alpha;
			}
		}
		block[bi] = r < 0 ? 0 : (r > 1 ? 1 : r);
		block[bi + 1] = g < 0 ? 0 : (g > 1 ? 1 : g);
		block[bi + 2] = b < 0 ? 0 : (b > 1 ? 1 : b);
		block[bi + 3] = a < 0 ? 0 : (a > 1 ? 1 : a);
		return i;
	}
}

/** Changes consecutive float properties in the {@link SlotPose.block | block} of a slot's {@link ShapeAttachment}, such as a
 * gradient's stops or a dash pattern. */
export class StyleArrayTimeline extends PercentTimeline implements StyleTimeline {
	readonly slotIndex: number;

	/** The index in the block of the first property. */
	readonly blockIndex: number;

	/** The number of properties the timeline changes. */
	readonly count: number;

	readonly attachment: ShapeAttachment;

	/** The property values for each frame. */
	readonly values: Array<NumberArrayLike>;

	/** @param blockIndex The index in the block of the first property.
	 * @param count The number of consecutive properties. */
	constructor (frameCount: number, bezierCount: number, slotIndex: number, attachment: ShapeAttachment, blockIndex: number,
		count: number) {
		super(frameCount, bezierCount, propertyId(Property.style, attachment.id, slotIndex, blockIndex));
		this.slotIndex = slotIndex;
		this.attachment = attachment;
		this.blockIndex = blockIndex;
		this.count = count;
		this.values = new Array<NumberArrayLike>(frameCount);
	}

	/** Sets the time and values for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param time The frame time in seconds.
	 * @param values The values, {@link count} of them. The array is stored, not copied. */
	setFrame (frame: number, time: number, values: NumberArrayLike) {
		this.frames[frame] = time;
		this.values[frame] = values;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		const slots = skeleton.slots;
		let frame = this.applyToSlot(slots[this.slotIndex], time, alpha, from, constrained, lastFrame);
		for (const s of this.attachment.timelineSlots) {
			const f = this.applyToSlot(slots[s], time, alpha, from, constrained, lastFrame);
			if (f !== lastFrame) frame = f;
		}
		return frame;
	}

	private applyToSlot (slot: Slot, time: number, alpha: number, from: MixFrom, constrained: boolean, lastFrame: number): number {
		if (time < this.frames[0] && from === MixFrom.current) return lastFrame;
		const pose = timelinePose(slot, this.attachment, constrained);
		if (pose == null) return lastFrame;
		const setup = setupBlock(pose);
		const block = pose.writableBlock();
		const i = this.blockIndex, count = this.count;

		const frames = this.frames;
		if (time < frames[0]) {
			switch (from) {
				case MixFrom.setup:
					Utils.arrayCopy(setup, i, block, i, count);
					break;
				case MixFrom.first:
					for (let v = 0; v < count; v++)
						block[i + v] += (setup[i + v] - block[i + v]) * alpha;
					break;
			}
			return lastFrame;
		}

		const values = this.values;
		let v1: NumberArrayLike, v2: NumberArrayLike;
		let percent = 0;
		let frame = frames.length - 1;
		if (time >= frames[frame]) { // Time is after last frame.
			percent = 0;
			v1 = values[frame];
			v2 = v1;
		} else {
			frame = Timeline.search(frames, time, lastFrame);
			percent = this.getCurvePercent(time, frame);
			v1 = values[frame];
			v2 = values[frame + 1];
		}

		if (alpha === 1) {
			if (percent === 0)
				Utils.arrayCopy(v1, 0, block, i, count);
			else {
				for (let v = 0; v < count; v++) {
					const value = v1[v];
					block[i + v] = value + (v2[v] - value) * percent;
				}
			}
		} else {
			const baseValues = from === MixFrom.setup ? setup : block;
			for (let v = 0; v < count; v++) {
				const value = v1[v], b = baseValues[i + v];
				block[i + v] = b + (value + (v2[v] - value) * percent - b) * alpha;
			}
		}
		return frame;
	}
}

/** Changes a boolean property in the {@link SlotPose.block | block} of a slot's {@link ShapeAttachment}, such as a style's
 * visibility. */
export class StyleBoolTimeline extends Timeline implements StyleTimeline {
	readonly slotIndex: number;

	/** The property's index in the block. */
	readonly blockIndex: number;

	readonly attachment: ShapeAttachment;

	constructor (frameCount: number, slotIndex: number, attachment: ShapeAttachment, blockIndex: number) {
		super(frameCount, propertyId(Property.style, attachment.id, slotIndex, blockIndex));
		this.slotIndex = slotIndex;
		this.attachment = attachment;
		this.blockIndex = blockIndex;
		this.instant = true;
	}

	getFrameEntries () {
		return 2/*ENTRIES*/;
	}

	/** Sets the time and value for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param time The frame time in seconds. */
	setFrame (frame: number, time: number, value: boolean) {
		frame *= 2/*ENTRIES*/;
		this.frames[frame] = time;
		this.frames[frame + 1/*VALUE*/] = value ? 1 : 0;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		const slots = skeleton.slots;
		let frame = this.applyToSlot(slots[this.slotIndex], time, from, mixOut, constrained, lastFrame);
		for (const s of this.attachment.timelineSlots) {
			const f = this.applyToSlot(slots[s], time, from, mixOut, constrained, lastFrame);
			if (f !== lastFrame) frame = f;
		}
		return frame;
	}

	private applyToSlot (slot: Slot, time: number, from: MixFrom, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		const frames = this.frames;
		const before = mixOut || time < frames[0];
		if (before && from === MixFrom.current) return lastFrame;
		const pose = timelinePose(slot, this.attachment, constrained);
		if (pose == null) return lastFrame;
		if (before) {
			pose.writableBlock()[this.blockIndex] = setupBlock(pose)[this.blockIndex];
			return lastFrame;
		}
		const i = Timeline.search(frames, time, 2/*ENTRIES*/, lastFrame);
		pose.writableBlock()[this.blockIndex] = frames[i + 1/*VALUE*/];
		return i;
	}
}

/** Changes the frame index ({@link Style.blockTexture} + {@link Style.TEXTURE_SEQUENCE}) for a texture
 * {@link Paint.sequence} in the {@link SlotPose.block | block} of a slot's {@link ShapeAttachment}. */
export class StyleSequenceTimeline extends Timeline implements StyleTimeline {
	readonly slotIndex: number;

	/** The block index of the sequence frame index. */
	readonly blockIndex: number;

	readonly attachment: ShapeAttachment;

	/** @param blockIndex The block index of the sequence frame index. */
	constructor (frameCount: number, slotIndex: number, attachment: ShapeAttachment, blockIndex: number) {
		super(frameCount, propertyId(Property.style, attachment.id, slotIndex, blockIndex));
		this.slotIndex = slotIndex;
		this.attachment = attachment;
		this.blockIndex = blockIndex;
		this.instant = true;
	}

	getFrameEntries () {
		return 3/*ENTRIES*/;
	}

	/** Sets the time, mode, index, and frame time for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param delay Seconds between frames. */
	setFrame (frame: number, time: number, mode: SequenceMode, index: number, delay: number) {
		frame *= 3/*ENTRIES*/;
		this.frames[frame] = time;
		this.frames[frame + 1/*MODE*/] = mode | (index << 4);
		this.frames[frame + 2/*DELAY*/] = delay;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		const slots = skeleton.slots;
		let frame = this.applyToSlot(slots[this.slotIndex], time, from, mixOut, constrained, lastFrame);
		for (const s of this.attachment.timelineSlots) {
			const f = this.applyToSlot(slots[s], time, from, mixOut, constrained, lastFrame);
			if (f !== lastFrame) frame = f;
		}
		return frame;
	}

	private applyToSlot (slot: Slot, time: number, from: MixFrom, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		const frames = this.frames;
		const before = mixOut || time < frames[0];
		if (before && from === MixFrom.current) return lastFrame;
		const pose = timelinePose(slot, this.attachment, constrained);
		if (pose == null) return lastFrame;
		if (before) {
			pose.writableBlock()[this.blockIndex] = setupBlock(pose)[this.blockIndex];
			return lastFrame;
		}

		const i = Timeline.search(frames, time, 3/*ENTRIES*/, lastFrame);
		const modeAndIndex = frames[i + 1/*MODE*/];
		pose.writableBlock()[this.blockIndex] = this.sequence(pose)
			.indexAt(time, SequenceModeValues[modeAndIndex & 0xf], modeAndIndex >> 4, frames[i], frames[i + 2/*DELAY*/]);
		return i;
	}

	private sequence (pose: SlotPose): Sequence {
		const styles = (pose.attachment as ShapeAttachment).styles;
		for (let i = 0, n = styles.length; i < n; i++) {
			const style = styles[i], blockTexture = style.blockTexture;
			if (blockTexture !== -1 && blockTexture + Style.TEXTURE_SEQUENCE === this.blockIndex) {
				// biome-ignore lint/style/noNonNullAssertion: a texture with a sequence frame index has a sequence
				return style.texture!.sequence!;
			}
		}
		throw new Error(`No sequence at block index: ${this.blockIndex}`);
	}
}

/** Changes {@link SlotPose.sequenceIndex} for an attachment's {@link Sequence}. */
export class SequenceTimeline extends Timeline implements SlotTimeline {
	static ENTRIES = 3;
	static MODE = 1;
	static DELAY = 2;

	readonly slotIndex: number;
	readonly attachment: Attachment;

	constructor (frameCount: number, slotIndex: number, attachment: Attachment) {
		super(frameCount, propertyId(Property.sequence, (attachment as unknown as HasSequence).sequence.id, slotIndex, 0));
		this.slotIndex = slotIndex;
		this.attachment = attachment;
		this.instant = true;
	}

	getFrameEntries () {
		return SequenceTimeline.ENTRIES;
	}

	getSlotIndex () {
		return this.slotIndex;
	}

	/** The attachment for which the {@link SlotPose.sequenceIndex} will be set.
	 *
	 * See {@link VertexAttachment.timelineAttachment}. */
	getAttachment () {
		return this.attachment;
	}

	/** Sets the time, mode, index, and frame time for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param time Seconds between frames. */
	setFrame (frame: number, time: number, mode: SequenceMode, index: number, delay: number) {
		const frames = this.frames;
		frame *= SequenceTimeline.ENTRIES;
		frames[frame] = time;
		frames[frame + SequenceTimeline.MODE] = mode | (index << 4);
		frames[frame + SequenceTimeline.DELAY] = delay;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event>, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		const slots = skeleton.slots;
		if (!this.attachment.isTimelineActive(slots, this.slotIndex, constrained)) return lastFrame;
		const timelineSlots = this.attachment.timelineSlots;

		const frames = this.frames;
		if (mixOut || time < frames[0]) {
			if (from !== MixFrom.current) {
				this.setupPose(slots[this.slotIndex], constrained);
				for (const slotIndex of timelineSlots)
					this.setupPose(slots[slotIndex], constrained)
			}
			return lastFrame;
		}

		const i = Timeline.search(frames, time, SequenceTimeline.ENTRIES, lastFrame);
		const before = frames[i];
		const modeAndIndex = frames[i + SequenceTimeline.MODE];
		const delay = frames[i + SequenceTimeline.DELAY];

		this.applyToSlot(slots[this.slotIndex], constrained, time, before, modeAndIndex, delay);
		for (const slotIndex of timelineSlots)
			this.applyToSlot(slots[slotIndex], constrained, time, before, modeAndIndex, delay);
		return i;
	}

	private setupPose (slot: Slot, constrained: boolean) {
		const pose = timelinePose(slot, this.attachment, constrained);
		if (pose != null) pose.sequenceIndex = -1;
	}

	private applyToSlot (slot: Slot, constrained: boolean, time: number, before: number, modeAndIndex: number, delay: number) {
		const pose = timelinePose(slot, this.attachment, constrained);
		if (pose == null) return;
		pose.sequenceIndex = (pose.attachment as unknown as HasSequence).sequence
			.indexAt(time, SequenceModeValues[modeAndIndex & 0xf], modeAndIndex >> 4, before, delay);
	}
}

/** Changes the width and height in the {@link SlotPose.block | block} of a slot's {@link ScissorAttachment}. Not additive. */
export class ScissorTimeline extends CurveTimeline implements SlotTimeline {
	readonly slotIndex: number;

	readonly attachment: ScissorAttachment;

	constructor (frameCount: number, bezierCount: number, slotIndex: number, attachment: ScissorAttachment) {
		super(frameCount, bezierCount, propertyId(Property.scissor, attachment.id, slotIndex, 0));
		this.slotIndex = slotIndex;
		this.attachment = attachment;
	}

	getFrameEntries () {
		return 3/*ENTRIES*/;
	}

	/** Sets the time, width, and height for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param time The frame time in seconds. */
	setFrame (frame: number, time: number, width: number, height: number) {
		frame *= 3/*ENTRIES*/;
		this.frames[frame] = time;
		this.frames[frame + 1/*WIDTH*/] = width;
		this.frames[frame + 2/*HEIGHT*/] = height;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		const slots = skeleton.slots;
		let frame = this.applyToSlot(slots[this.slotIndex], time, alpha, from, constrained, lastFrame);
		for (const s of this.attachment.timelineSlots) {
			const f = this.applyToSlot(slots[s], time, alpha, from, constrained, lastFrame);
			if (f !== lastFrame) frame = f;
		}
		return frame;
	}

	private applyToSlot (slot: Slot, time: number, alpha: number, from: MixFrom, constrained: boolean, lastFrame: number): number {
		if (time < this.frames[0] && from === MixFrom.current) return lastFrame;
		const pose = timelinePose(slot, this.attachment, constrained);
		if (pose == null) return lastFrame;
		const setup = setupBlock(pose);
		const block = pose.writableBlock();
		const w = 0/*ScissorAttachment.WIDTH*/, h = 1/*ScissorAttachment.HEIGHT*/;

		const frames = this.frames;
		if (time < frames[0]) {
			switch (from) {
				case MixFrom.setup:
					block[w] = setup[w];
					block[h] = setup[h];
					break;
				case MixFrom.first:
					block[w] += (setup[w] - block[w]) * alpha;
					block[h] += (setup[h] - block[h]) * alpha;
					break;
			}
			return lastFrame;
		}

		let width = 0, height = 0;
		const i = Timeline.search(frames, time, 3/*ENTRIES*/, lastFrame);
		const curveType = this.curves[i / 3/*ENTRIES*/];
		switch (curveType) {
			case 0/*LINEAR*/: {
				const before = frames[i];
				width = frames[i + 1/*WIDTH*/];
				height = frames[i + 2/*HEIGHT*/];
				const t = (time - before) / (frames[i + 3/*ENTRIES*/] - before);
				width += (frames[i + 3/*ENTRIES*/ + 1/*WIDTH*/] - width) * t;
				height += (frames[i + 3/*ENTRIES*/ + 2/*HEIGHT*/] - height) * t;
				break;
			}
			case 1/*STEPPED*/:
				width = frames[i + 1/*WIDTH*/];
				height = frames[i + 2/*HEIGHT*/];
				break;
			default:
				width = this.getBezierValue(time, i, 1/*WIDTH*/, curveType - 2/*BEZIER*/);
				height = this.getBezierValue(time, i, 2/*HEIGHT*/, curveType + 18/*BEZIER_SIZE*/ - 2/*BEZIER*/);
		}

		if (alpha !== 1) {
			const base = from === MixFrom.setup ? setup : block;
			width = base[w] + (width - base[w]) * alpha;
			height = base[h] + (height - base[h]) * alpha;
		}
		block[w] = width;
		block[h] = height;
		return i;
	}
}

/** Fires an {@link Event} when specific animation times are reached. */
export class EventTimeline extends Timeline {
	private static readonly IDS = [`${Property.event}`];

	/** The event for each key frame. */
	events: Array<Event>;

	constructor (frameCount: number) {
		super(frameCount, ...EventTimeline.IDS);
		this.events = new Array<Event>(frameCount);
		this.instant = true;
	}

	getFrameCount () {
		return this.frames.length;
	}

	/** Sets the time in seconds and the event for the specified key frame. */
	setFrame (frame: number, event: Event) {
		this.frames[frame] = event.time;
		this.events[frame] = event;
	}

	/** Fires events for frames > `lastTime` and <= `time`. */
	apply (skeleton: Skeleton | null, lastTime: number, time: number, firedEvents: Array<Event>, alpha: number,
		from: MixFrom, add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {

		if (!firedEvents) return lastFrame;

		const frames = this.frames;
		const frameCount = this.frames.length;

		if (lastTime > time) { // Apply after lastTime for looped animations.
			// Reference runtime passes null for MixFrom here. This timeline doesn't use it, but TS keeps the type non-null.
			this.apply(null, lastTime, Number.MAX_VALUE, firedEvents, 0, from, false, false, false, lastFrame);
			lastTime = -1;
		} else if (lastTime >= frames[frameCount - 1]) // Last time is after last frame.
			return lastFrame;
		if (time < frames[0]) return lastFrame;

		let i = 0;
		if (lastTime < frames[0])
			i = 0;
		else {
			i = Timeline.search(frames, lastTime, lastFrame) + 1;
			const frameTime = frames[i];
			while (i > 0) { // Fire multiple events with the same frame.
				if (frames[i - 1] !== frameTime) break;
				i--;
			}
		}
		for (; i < frameCount && time >= frames[i]; i++)
			firedEvents.push(this.events[i]);
		return i - 1; // time >= frames[0], so at least one frame was passed.
	}
}

/** Changes the {@link Skeleton.getDrawOrder}. */
export class DrawOrderTimeline extends Timeline {
	/** @internal */
	static readonly ID = `${Property.drawOrder}`;
	private static readonly IDS = [DrawOrderTimeline.ID];

	/** The draw order for each key frame. See {@link setFrame}. */
	private readonly drawOrders: Array<Array<number> | null>;

	constructor (frameCount: number) {
		super(frameCount, ...DrawOrderTimeline.IDS);
		this.drawOrders = new Array<Array<number> | null>(frameCount);
		this.instant = true;
	}

	getFrameCount () {
		return this.frames.length;
	}

	/** Sets the time in seconds and the draw order for the specified key frame.
	 * @param drawOrder Ordered {@link Skeleton.slots} indices, or null to use setup pose
	 *           draw order. */
	setFrame (frame: number, time: number, drawOrder: Array<number> | null) {
		this.frames[frame] = time;
		this.drawOrders[frame] = drawOrder;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, firedEvents: Array<Event>, alpha: number,
		from: MixFrom, add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		const before = mixOut || time < this.frames[0];
		if (before && from === MixFrom.current) return lastFrame;
		const pose = (constrained ? skeleton.drawOrder.constrain(false) : skeleton.drawOrder.pose);
		const setup = skeleton.slots;
		if (before) {
			Utils.arrayCopy(setup, 0, pose, 0, skeleton.slots.length);
			return lastFrame;
		}

		const frame = Timeline.search(this.frames, time, lastFrame);
		const order = this.drawOrders[frame];
		if (!order)
			Utils.arrayCopy(setup, 0, pose, 0, skeleton.slots.length);
		else {
			for (let i = 0, n = order.length; i < n; i++)
				pose[i] = setup[order[i]];
		}
		return frame;
	}
}

/** Changes a subset of the {@link Skeleton.getDrawOrder | draw order}. */
export class DrawOrderFolderTimeline extends Timeline {
	private static readonly ID = `${Property.drawOrderFolder}`;

	private readonly slots: number[];
	private readonly inFolder: boolean[];
	private readonly drawOrders: Array<Array<number> | null>;

	/** @param slots {@link Skeleton.slots} indices controlled by this timeline, in setup order.
	 * @param slotCount The maximum number of slots in the skeleton. */
	constructor (frameCount: number, slots: number[], slotCount: number) {
		super(frameCount, ...DrawOrderFolderTimeline.propertyIds(slots));
		this.slots = slots;
		this.drawOrders = new Array(frameCount);
		this.inFolder = new Array(slotCount);
		for (const s of slots)
			this.inFolder[s] = true;
		this.instant = true;
	}

	private static propertyIds (slots: number[]): string[] {
		const n = slots.length;
		const ids = new Array(n);
		for (let i = 0; i < n; i++)
			ids[i] = `${DrawOrderFolderTimeline.ID}|${slots[i]}`;
		return ids;
	}

	getFrameCount (): number {
		return this.frames.length;
	}

	/** The {@link Skeleton.getSlots} indices that this timeline affects, in setup order. */
	getSlots (): number[] {
		return this.slots;
	}

	/** The draw order for each frame. See {@link setFrame}. */
	getDrawOrders (): Array<Array<number> | null> {
		return this.drawOrders;
	}

	/** Sets the time and draw order for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param time The frame time in seconds.
	 * @param drawOrder Ordered {@link getSlots} indices, or null to use setup pose order. */
	setFrame (frame: number, time: number, drawOrder: Array<number> | null): void {
		this.frames[frame] = time;
		this.drawOrders[frame] = drawOrder;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event>, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		const before = mixOut || time < this.frames[0];
		if (before && from === MixFrom.current) return lastFrame;
		const pose = (constrained ? skeleton.drawOrder.constrain(true) : skeleton.drawOrder.pose);
		const setup = skeleton.slots;
		if (before) {
			this.setup(pose, setup);
			return lastFrame;
		}
		const frame = Timeline.search(this.frames, time, lastFrame);
		const order = this.drawOrders[frame];
		if (!order)
			this.setup(pose, setup);
		else {
			const inFolder = this.inFolder;
			const slots = this.slots;
			for (let i = 0, found = 0, done = slots.length; ; i++) {
				if (inFolder[pose[i].data.index]) {
					pose[i] = setup[slots[order[found]]];
					if (++found === done) break;
				}
			}
		}
		return frame;
	}

	private setup (pose: Slot[], setup: Slot[]): void {
		const { inFolder, slots } = this;
		for (let i = 0, found = 0, done = slots.length; ; i++) {
			if (inFolder[pose[i].data.index]) {
				pose[i] = setup[slots[found]];
				if (++found === done) break;
			}
		}
	}
}

export interface ConstraintTimeline {
	/** The index of the constraint in {@link Skeleton.constraints} that will be changed when this timeline is applied, or -1 if
	 * a specific constraint will not be changed. */
	readonly constraintIndex: number;
}

export function isConstraintTimeline (obj: Timeline & Partial<ConstraintTimeline>): obj is Timeline & ConstraintTimeline {
	return typeof obj === 'object' && obj !== null && typeof obj.constraintIndex === 'number';
}

/** Changes {@link IkConstraintPose.mix)}, {@link IkConstraintPose.softness},
 * {@link IkConstraintPose.bendDirection}, {@link IkConstraintPose.stretch}, and
 * {@link IkConstraintPose.compress}. */
export class IkConstraintTimeline extends CurveTimeline implements ConstraintTimeline {
	readonly constraintIndex: number = 0;

	constructor (frameCount: number, bezierCount: number, constraintIndex: number) {
		super(frameCount, bezierCount, `${Property.ikConstraint}|${constraintIndex}`);
		this.constraintIndex = constraintIndex;
	}

	getFrameEntries () {
		return 6/*ENTRIES*/;
	}

	/** Sets the time, mix, softness, bend direction, compress, and stretch for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param time The frame time in seconds.
	 * @param bendDirection 1 or -1. */
	setFrame (frame: number, time: number, mix: number, softness: number, bendDirection: number, compress: boolean, stretch: boolean) {
		frame *= 6/*ENTRIES*/;
		this.frames[frame] = time;
		this.frames[frame + 1/*MIX*/] = mix;
		this.frames[frame + 2/*SOFTNESS*/] = softness;
		this.frames[frame + 3/*BEND_DIRECTION*/] = bendDirection;
		this.frames[frame + 4/*COMPRESS*/] = compress ? 1 : 0;
		this.frames[frame + 5/*STRETCH*/] = stretch ? 1 : 0;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, firedEvents: Array<Event>, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {

		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const constraint = skeleton.constraints[this.constraintIndex] as IkConstraint;
		if (!constraint.active) return lastFrame;
		const pose = constrained ? constraint.constrain(skeleton) : constraint.pose;

		const frames = this.frames;
		if (time < frames[0]) {
			const setup = constraint.data.setupPose;
			switch (from) {
				case MixFrom.setup: {
					pose.mix = setup.mix;
					pose.softness = setup.softness;
					pose.bendDirection = setup.bendDirection;
					pose.compress = setup.compress;
					pose.stretch = setup.stretch;
					break;
				}
				case MixFrom.first: {
					pose.mix += (setup.mix - pose.mix) * alpha;
					pose.softness += (setup.softness - pose.softness) * alpha;
					pose.bendDirection = setup.bendDirection;
					pose.compress = setup.compress;
					pose.stretch = setup.stretch;
					break;
				}
			}
			return lastFrame;
		}

		let mix = 0, softness = 0;
		const i = Timeline.search(frames, time, 6/*ENTRIES*/, lastFrame)
		const curveType = this.curves[i / 6/*ENTRIES*/];
		switch (curveType) {
			case 0/*LINEAR*/: {
				const before = frames[i];
				mix = frames[i + 1/*MIX*/];
				softness = frames[i + 2/*SOFTNESS*/];
				const t = (time - before) / (frames[i + 6/*ENTRIES*/] - before);
				mix += (frames[i + 6/*ENTRIES*/ + 1/*MIX*/] - mix) * t;
				softness += (frames[i + 6/*ENTRIES*/ + 2/*SOFTNESS*/] - softness) * t;
				break;
			}
			case 1/*STEPPED*/:
				mix = frames[i + 1/*MIX*/];
				softness = frames[i + 2/*SOFTNESS*/];
				break;
			default:
				mix = this.getBezierValue(time, i, 1/*MIX*/, curveType - 2/*BEZIER*/);
				softness = this.getBezierValue(time, i, 2/*SOFTNESS*/, curveType + 18/*BEZIER_SIZE*/ - 2/*BEZIER*/);
		}

		const base = from === MixFrom.setup ? constraint.data.setupPose : pose;
		pose.mix = base.mix + (mix - base.mix) * alpha;
		pose.softness = base.softness + (softness - base.softness) * alpha;
		if (mixOut) {
			if (from === MixFrom.setup) {
				pose.bendDirection = base.bendDirection;
				pose.compress = base.compress;
				pose.stretch = base.stretch;
			}
		} else {
			pose.bendDirection = frames[i + 3/*BEND_DIRECTION*/];
			pose.compress = frames[i + 4/*COMPRESS*/] !== 0;
			pose.stretch = frames[i + 5/*STRETCH*/] !== 0;
		}
		return i;
	}
}

/** Changes {@link TransformConstraintPose.mixRotate}, {@link TransformConstraintPose.mixX},
 * {@link TransformConstraintPose.mixY}, {@link TransformConstraintPose.mixScaleX},
 * {@link TransformConstraintPose.mixScaleY}, {@link TransformConstraintPose.mixShearY},
 * {@link TransformConstraintPose.mixDistance}, and {@link TransformConstraintPose.mixDirection}. */
export class TransformConstraintTimeline extends CurveTimeline implements ConstraintTimeline {
	readonly constraintIndex: number;

	constructor (frameCount: number, bezierCount: number, constraintIndex: number) {
		super(frameCount, bezierCount, `${Property.transformConstraint}|${constraintIndex}`);
		this.constraintIndex = constraintIndex;
		this.additive = true;
	}

	getFrameEntries () {
		return 9/*ENTRIES*/;
	}

	/** Sets the time, rotate mix, translate mix, scale mix, shear mix, distance mix, and direction mix for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param time The frame time in seconds. */
	setFrame (frame: number, time: number, mixRotate: number, mixX: number, mixY: number, mixScaleX: number, mixScaleY: number,
		mixShearY: number, mixDistance: number, mixDirection: number) {
		const frames = this.frames;
		frame *= 9/*ENTRIES*/;
		frames[frame] = time;
		frames[frame + 1/*ROTATE*/] = mixRotate;
		frames[frame + 2/*X*/] = mixX;
		frames[frame + 3/*Y*/] = mixY;
		frames[frame + 4/*SCALEX*/] = mixScaleX;
		frames[frame + 5/*SCALEY*/] = mixScaleY;
		frames[frame + 6/*SHEARY*/] = mixShearY;
		frames[frame + 7/*DISTANCE*/] = mixDistance;
		frames[frame + 8/*DIRECTION*/] = mixDirection;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, firedEvents: Array<Event>, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {

		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const constraint = skeleton.constraints[this.constraintIndex] as TransformConstraint;
		if (!constraint.active) return lastFrame;
		const pose = constrained ? constraint.constrain(skeleton) : constraint.pose;

		const frames = this.frames;
		if (time < frames[0]) {
			const setup = constraint.data.setupPose;
			switch (from) {
				case MixFrom.setup: {
					pose.mixRotate = setup.mixRotate;
					pose.mixX = setup.mixX;
					pose.mixY = setup.mixY;
					pose.mixScaleX = setup.mixScaleX;
					pose.mixScaleY = setup.mixScaleY;
					pose.mixShearY = setup.mixShearY;
					pose.mixDistance = setup.mixDistance;
					pose.mixDirection = setup.mixDirection;
					break;
				}
				case MixFrom.first: {
					pose.mixRotate += (setup.mixRotate - pose.mixRotate) * alpha;
					pose.mixX += (setup.mixX - pose.mixX) * alpha;
					pose.mixY += (setup.mixY - pose.mixY) * alpha;
					pose.mixScaleX += (setup.mixScaleX - pose.mixScaleX) * alpha;
					pose.mixScaleY += (setup.mixScaleY - pose.mixScaleY) * alpha;
					pose.mixShearY += (setup.mixShearY - pose.mixShearY) * alpha;
					pose.mixDistance += (setup.mixDistance - pose.mixDistance) * alpha;
					pose.mixDirection += (setup.mixDirection - pose.mixDirection) * alpha;
					break;
				}
			}
			return lastFrame;
		}

		let rotate: number, x: number, y: number, scaleX: number, scaleY: number, shearY: number, distance: number,
			direction: number;
		const i = Timeline.search(frames, time, 9/*ENTRIES*/, lastFrame);
		const curveType = this.curves[i / 9/*ENTRIES*/];
		switch (curveType) {
			case 0/*LINEAR*/: {
				const before = frames[i];
				rotate = frames[i + 1/*ROTATE*/];
				x = frames[i + 2/*X*/];
				y = frames[i + 3/*Y*/];
				scaleX = frames[i + 4/*SCALEX*/];
				scaleY = frames[i + 5/*SCALEY*/];
				shearY = frames[i + 6/*SHEARY*/];
				distance = frames[i + 7/*DISTANCE*/];
				direction = frames[i + 8/*DIRECTION*/];
				const t = (time - before) / (frames[i + 9/*ENTRIES*/] - before);
				rotate += (frames[i + 9/*ENTRIES*/ + 1/*ROTATE*/] - rotate) * t;
				x += (frames[i + 9/*ENTRIES*/ + 2/*X*/] - x) * t;
				y += (frames[i + 9/*ENTRIES*/ + 3/*Y*/] - y) * t;
				scaleX += (frames[i + 9/*ENTRIES*/ + 4/*SCALEX*/] - scaleX) * t;
				scaleY += (frames[i + 9/*ENTRIES*/ + 5/*SCALEY*/] - scaleY) * t;
				shearY += (frames[i + 9/*ENTRIES*/ + 6/*SHEARY*/] - shearY) * t;
				distance += (frames[i + 9/*ENTRIES*/ + 7/*DISTANCE*/] - distance) * t;
				direction += (frames[i + 9/*ENTRIES*/ + 8/*DIRECTION*/] - direction) * t;
				break;
			}
			case 1/*STEPPED*/:
				rotate = frames[i + 1/*ROTATE*/];
				x = frames[i + 2/*X*/];
				y = frames[i + 3/*Y*/];
				scaleX = frames[i + 4/*SCALEX*/];
				scaleY = frames[i + 5/*SCALEY*/];
				shearY = frames[i + 6/*SHEARY*/];
				distance = frames[i + 7/*DISTANCE*/];
				direction = frames[i + 8/*DIRECTION*/];
				break;
			default:
				rotate = this.getBezierValue(time, i, 1/*ROTATE*/, curveType - 2/*BEZIER*/);
				x = this.getBezierValue(time, i, 2/*X*/, curveType + 18/*BEZIER_SIZE*/ - 2/*BEZIER*/);
				y = this.getBezierValue(time, i, 3/*Y*/, curveType + 18/*BEZIER_SIZE*/ * 2 - 2/*BEZIER*/);
				scaleX = this.getBezierValue(time, i, 4/*SCALEX*/, curveType + 18/*BEZIER_SIZE*/ * 3 - 2/*BEZIER*/);
				scaleY = this.getBezierValue(time, i, 5/*SCALEY*/, curveType + 18/*BEZIER_SIZE*/ * 4 - 2/*BEZIER*/);
				shearY = this.getBezierValue(time, i, 6/*SHEARY*/, curveType + 18/*BEZIER_SIZE*/ * 5 - 2/*BEZIER*/);
				distance = this.getBezierValue(time, i, 7/*DISTANCE*/, curveType + 18/*BEZIER_SIZE*/ * 6 - 2/*BEZIER*/);
				direction = this.getBezierValue(time, i, 8/*DIRECTION*/, curveType + 18/*BEZIER_SIZE*/ * 7 - 2/*BEZIER*/);
		}

		const base = from === MixFrom.setup ? constraint.data.setupPose : pose;
		if (add) {
			pose.mixRotate = base.mixRotate + rotate * alpha;
			pose.mixX = base.mixX + x * alpha;
			pose.mixY = base.mixY + y * alpha;
			pose.mixScaleX = base.mixScaleX + scaleX * alpha;
			pose.mixScaleY = base.mixScaleY + scaleY * alpha;
			pose.mixShearY = base.mixShearY + shearY * alpha;
			pose.mixDistance = base.mixDistance + distance * alpha;
			pose.mixDirection = base.mixDirection + direction * alpha;
		} else {
			pose.mixRotate = base.mixRotate + (rotate - base.mixRotate) * alpha;
			pose.mixX = base.mixX + (x - base.mixX) * alpha;
			pose.mixY = base.mixY + (y - base.mixY) * alpha;
			pose.mixScaleX = base.mixScaleX + (scaleX - base.mixScaleX) * alpha;
			pose.mixScaleY = base.mixScaleY + (scaleY - base.mixScaleY) * alpha;
			pose.mixShearY = base.mixShearY + (shearY - base.mixShearY) * alpha;
			pose.mixDistance = base.mixDistance + (distance - base.mixDistance) * alpha;
			pose.mixDirection = base.mixDirection + (direction - base.mixDirection) * alpha;
		}
		return i;
	}
}

/** The base class for timelines that change 1 constraint property with a curve. */
export abstract class ConstraintTimeline1 extends CurveTimeline1 implements ConstraintTimeline {
	readonly constraintIndex: number;

	constructor (frameCount: number, bezierCount: number, constraintIndex: number, property: Property) {
		super(frameCount, bezierCount, `${property}|${constraintIndex}`);
		this.constraintIndex = constraintIndex;
	}
}

/** Changes {@link PathConstraintPose.position}. */
export class PathConstraintPositionTimeline extends ConstraintTimeline1 {
	constructor (frameCount: number, bezierCount: number, constraintIndex: number) {
		super(frameCount, bezierCount, constraintIndex, Property.pathConstraintPosition);
		this.additive = true;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, firedEvents: Array<Event>, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const constraint = skeleton.constraints[this.constraintIndex] as PathConstraint;
		if (!constraint.active) return lastFrame;
		const pose = constrained ? constraint.constrain(skeleton) : constraint.pose;
		const frame = this.frame(time, lastFrame);
		pose.position = this.getAbsoluteValue(time, frame, alpha, from, add, pose.position, constraint.data.setupPose.position);
		return frame < 0 ? lastFrame : frame;
	}
}

/** Changes {@link PathConstraintPose.spacing}. */
export class PathConstraintSpacingTimeline extends ConstraintTimeline1 {
	constructor (frameCount: number, bezierCount: number, constraintIndex: number) {
		super(frameCount, bezierCount, constraintIndex, Property.pathConstraintSpacing);
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, firedEvents: Array<Event>, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const constraint = skeleton.constraints[this.constraintIndex] as PathConstraint;
		if (!constraint.active) return lastFrame;
		const pose = constrained ? constraint.constrain(skeleton) : constraint.pose;
		const frame = this.frame(time, lastFrame);
		pose.spacing = this.getAbsoluteValue(time, frame, alpha, from, false, pose.spacing, constraint.data.setupPose.spacing);
		return frame < 0 ? lastFrame : frame;
	}
}

/** Changes {@link PathConstraint.mixRotate}, {@link PathConstraint.mixX}, and
 * {@link PathConstraint.mixY}. */
export class PathConstraintMixTimeline extends CurveTimeline implements ConstraintTimeline {
	readonly constraintIndex: number;

	constructor (frameCount: number, bezierCount: number, constraintIndex: number) {
		super(frameCount, bezierCount, `${Property.pathConstraintMix}|${constraintIndex}`);
		this.constraintIndex = constraintIndex;
	}

	getFrameEntries () {
		return 4/*ENTRIES*/;
	}

	/** Sets the time and color for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param time The frame time in seconds. */
	setFrame (frame: number, time: number, mixRotate: number, mixX: number, mixY: number) {
		const frames = this.frames;
		frame <<= 2;
		frames[frame] = time;
		frames[frame + 1/*ROTATE*/] = mixRotate;
		frames[frame + 2/*X*/] = mixX;
		frames[frame + 3/*Y*/] = mixY;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, firedEvents: Array<Event>, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {

		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const constraint = skeleton.constraints[this.constraintIndex] as PathConstraint;
		if (!constraint.active) return lastFrame;
		const pose = constrained ? constraint.constrain(skeleton) : constraint.pose;

		const frames = this.frames;
		if (time < frames[0]) {
			const setup = constraint.data.setupPose;
			switch (from) {
				case MixFrom.setup: {
					pose.mixRotate = setup.mixRotate;
					pose.mixX = setup.mixX;
					pose.mixY = setup.mixY;
					break;
				}
				case MixFrom.first: {
					pose.mixRotate += (setup.mixRotate - pose.mixRotate) * alpha;
					pose.mixX += (setup.mixX - pose.mixX) * alpha;
					pose.mixY += (setup.mixY - pose.mixY) * alpha;
					break;
				}
			}
			return lastFrame;
		}

		let rotate: number, x: number, y: number;
		const i = Timeline.search(frames, time, 4/*ENTRIES*/, lastFrame);
		const curveType = this.curves[i >> 2];
		switch (curveType) {
			case 0/*LINEAR*/: {
				const before = frames[i];
				rotate = frames[i + 1/*ROTATE*/];
				x = frames[i + 2/*X*/];
				y = frames[i + 3/*Y*/];
				const t = (time - before) / (frames[i + 4/*ENTRIES*/] - before);
				rotate += (frames[i + 4/*ENTRIES*/ + 1/*ROTATE*/] - rotate) * t;
				x += (frames[i + 4/*ENTRIES*/ + 2/*X*/] - x) * t;
				y += (frames[i + 4/*ENTRIES*/ + 3/*Y*/] - y) * t;
				break;
			}
			case 1/*STEPPED*/:
				rotate = frames[i + 1/*ROTATE*/];
				x = frames[i + 2/*X*/];
				y = frames[i + 3/*Y*/];
				break;
			default:
				rotate = this.getBezierValue(time, i, 1/*ROTATE*/, curveType - 2/*BEZIER*/);
				x = this.getBezierValue(time, i, 2/*X*/, curveType + 18/*BEZIER_SIZE*/ - 2/*BEZIER*/);
				y = this.getBezierValue(time, i, 3/*Y*/, curveType + 18/*BEZIER_SIZE*/ * 2 - 2/*BEZIER*/);
		}

		const base = from === MixFrom.setup ? constraint.data.setupPose : pose;
		if (add) {
			pose.mixRotate = base.mixRotate + rotate * alpha;
			pose.mixX = base.mixX + x * alpha;
			pose.mixY = base.mixY + y * alpha;
		} else {
			pose.mixRotate = base.mixRotate + (rotate - base.mixRotate) * alpha;
			pose.mixX = base.mixX + (x - base.mixX) * alpha;
			pose.mixY = base.mixY + (y - base.mixY) * alpha;
		}
		return i;
	}
}

/** The base class for most {@link PhysicsConstraint} timelines. */
export abstract class PhysicsConstraintTimeline extends ConstraintTimeline1 {
	/** @param constraintIndex -1 for all physics constraints in the skeleton. */
	constructor (frameCount: number, bezierCount: number, constraintIndex: number, property: number) {
		super(frameCount, bezierCount, constraintIndex, property);
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, firedEvents: Array<Event>, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		if (add && !this.additive) add = false;
		let frame: number;
		if (this.constraintIndex === -1) {
			frame = this.frame(time, lastFrame);
			const value = frame < 0 ? 0 : this.getCurveValue(time, frame);
			const constraints = skeleton.physics;
			for (let i = 0, n = constraints.length; i < n; i++) {
				const constraint = constraints[i];
				if (constraint.active && this.global(constraint.data)) {
					const pose = constrained ? constraint.constrain(skeleton) : constraint.pose;
					this.set(pose, this.getAbsoluteValue(time, frame, alpha, from, add, this.get(pose), this.get(constraint.data.setupPose), value));
				}
			}
		} else {
			const constraint = skeleton.constraints[this.constraintIndex] as PhysicsConstraint;
			if (!constraint.active) return lastFrame;
			const pose = constrained ? constraint.constrain(skeleton) : constraint.pose;
			frame = this.frame(time, lastFrame);
			this.set(pose, this.getAbsoluteValue(time, frame, alpha, from, add, this.get(pose), this.get(constraint.data.setupPose)));
		}
		return frame < 0 ? lastFrame : frame;
	}

	abstract get (pose: PhysicsConstraintPose): number;

	abstract set (pose: PhysicsConstraintPose, value: number): void;

	abstract global (constraint: PhysicsConstraintData): boolean;
}

/** Changes {@link PhysicsConstraintPose.inertia}. */
export class PhysicsConstraintInertiaTimeline extends PhysicsConstraintTimeline {
	constructor (frameCount: number, bezierCount: number, constraintIndex: number) {
		super(frameCount, bezierCount, constraintIndex, Property.physicsConstraintInertia);
	}

	get (pose: PhysicsConstraintPose): number {
		return pose.inertia;
	}

	set (pose: PhysicsConstraintPose, value: number): void {
		pose.inertia = value;
	}

	global (constraint: PhysicsConstraintData): boolean {
		return constraint.inertiaGlobal;
	}
}

/** Changes {@link PhysicsConstraintPose.strength}. */
export class PhysicsConstraintStrengthTimeline extends PhysicsConstraintTimeline {
	constructor (frameCount: number, bezierCount: number, constraintIndex: number) {
		super(frameCount, bezierCount, constraintIndex, Property.physicsConstraintStrength);
	}
	get (pose: PhysicsConstraintPose): number {
		return pose.strength;
	}

	set (pose: PhysicsConstraintPose, value: number): void {
		pose.strength = value;
	}

	global (constraint: PhysicsConstraintData): boolean {
		return constraint.strengthGlobal;
	}
}

/** Changes {@link PhysicsConstraintPose.damping}. */
export class PhysicsConstraintDampingTimeline extends PhysicsConstraintTimeline {
	constructor (frameCount: number, bezierCount: number, constraintIndex: number) {
		super(frameCount, bezierCount, constraintIndex, Property.physicsConstraintDamping);
	}

	get (pose: PhysicsConstraintPose): number {
		return pose.damping;
	}

	set (pose: PhysicsConstraintPose, value: number): void {
		pose.damping = value;
	}

	global (constraint: PhysicsConstraintData): boolean {
		return constraint.dampingGlobal;
	}
}

/** Changes {@link PhysicsConstraintPose.massInverse}. The timeline values are not inverted. */
export class PhysicsConstraintMassTimeline extends PhysicsConstraintTimeline {
	constructor (frameCount: number, bezierCount: number, constraintIndex: number) {
		super(frameCount, bezierCount, constraintIndex, Property.physicsConstraintMass);
	}

	get (pose: PhysicsConstraintPose): number {
		return 1 / pose.massInverse;
	}

	set (pose: PhysicsConstraintPose, value: number): void {
		pose.massInverse = 1 / value;
	}

	global (constraint: PhysicsConstraintData): boolean {
		return constraint.massGlobal;
	}
}

/** Changes {@link PhysicsConstraintPose.wind}. */
export class PhysicsConstraintWindTimeline extends PhysicsConstraintTimeline {
	constructor (frameCount: number, bezierCount: number, constraintIndex: number) {
		super(frameCount, bezierCount, constraintIndex, Property.physicsConstraintWind);
		this.additive = true;
	}

	get (pose: PhysicsConstraintPose): number {
		return pose.wind;
	}

	set (pose: PhysicsConstraintPose, value: number): void {
		pose.wind = value;
	}

	global (constraint: PhysicsConstraintData): boolean {
		return constraint.windGlobal;
	}
}

/** Changes {@link PhysicsConstraintPose.gravity}. */
export class PhysicsConstraintGravityTimeline extends PhysicsConstraintTimeline {
	constructor (frameCount: number, bezierCount: number, constraintIndex: number) {
		super(frameCount, bezierCount, constraintIndex, Property.physicsConstraintGravity);
		this.additive = true;
	}

	get (pose: PhysicsConstraintPose): number {
		return pose.gravity;
	}

	set (pose: PhysicsConstraintPose, value: number): void {
		pose.gravity = value;
	}

	global (constraint: PhysicsConstraintData): boolean {
		return constraint.gravityGlobal;
	}
}

/** Changes {@link PhysicsConstraintPose.mix}. */
export class PhysicsConstraintMixTimeline extends PhysicsConstraintTimeline {
	constructor (frameCount: number, bezierCount: number, constraintIndex: number) {
		super(frameCount, bezierCount, constraintIndex, Property.physicsConstraintMix);
	}

	get (pose: PhysicsConstraintPose): number {
		return pose.mix;
	}

	set (pose: PhysicsConstraintPose, value: number): void {
		pose.mix = value;
	}

	global (constraint: PhysicsConstraintData): boolean {
		return constraint.mixGlobal;
	}
}

/** Resets a physics constraint when specific animation times are reached. */
export class PhysicsConstraintResetTimeline extends Timeline implements ConstraintTimeline {
	private static readonly IDS = [`${Property.physicsConstraintReset}`];

	/** The index of the physics constraint in {@link Skeleton.contraints} that will be reset when this timeline is
	* applied, or -1 if all physics constraints in the skeleton will be reset. */
	readonly constraintIndex: number;

	/** @param constraintIndex -1 for all physics constraints in the skeleton. */
	constructor (frameCount: number, constraintIndex: number) {
		super(frameCount, ...PhysicsConstraintResetTimeline.IDS);
		this.constraintIndex = constraintIndex;
		this.instant = true;
	}

	getFrameCount () {
		return this.frames.length;
	}

	/** Sets the time for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive. */
	setFrame (frame: number, time: number) {
		this.frames[frame] = time;
	}

	/** Resets the physics constraint when frames > `lastTime` and <= `time`. */
	apply (skeleton: Skeleton, lastTime: number, time: number, firedEvents: Array<Event>, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {

		let constraint: PhysicsConstraint | undefined;
		if (this.constraintIndex !== -1) {
			constraint = skeleton.constraints[this.constraintIndex] as PhysicsConstraint;
			if (!constraint.active) return lastFrame;
		}

		const frames = this.frames;

		if (lastTime > time) { // Apply after lastTime for looped animations.
			// Reference runtime passes null for MixFrom here. This timeline doesn't use it, but TS keeps the type non-null.
			this.apply(skeleton, lastTime, Number.MAX_VALUE, [], alpha, from, false, false, false, lastFrame);
			lastTime = -1;
		} else if (lastTime >= frames[frames.length - 1]) // Last time is after last frame.
			return lastFrame;
		if (time < frames[0]) return lastFrame;

		let frame = 0;
		let reset = true;
		if (lastTime >= frames[0]) {
			frame = Timeline.search(frames, lastTime, lastFrame);
			reset = time >= frames[frame + 1];
		}
		if (reset) {
			if (constraint != null)
				constraint.reset(skeleton);
			else {
				for (const constraint of skeleton.physics) {
					if (constraint.active) constraint.reset(skeleton);
				}
			}
		}
		return frame;
	}
}

/** Changes {@link SliderPose.time}. */
export class SliderTimeline extends ConstraintTimeline1 {
	constructor (frameCount: number, bezierCount: number, constraintIndex: number) {
		super(frameCount, bezierCount, constraintIndex, Property.sliderTime);
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, firedEvents: Array<Event>, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const constraint = skeleton.constraints[this.constraintIndex] as Slider;
		if (!constraint.active) return lastFrame;
		const pose = constrained ? constraint.constrain(skeleton) : constraint.pose;
		const frame = this.frame(time, lastFrame);
		pose.time = this.getAbsoluteValue(time, frame, alpha, from, add, pose.time, constraint.data.setupPose.time);
		return frame < 0 ? lastFrame : frame;
	}
}

/** Changes {@link SliderPose.mix}. */
export class SliderMixTimeline extends ConstraintTimeline1 {
	constructor (frameCount: number, bezierCount: number, constraintIndex: number) {
		super(frameCount, bezierCount, constraintIndex, Property.sliderMix);
		this.additive = true;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, firedEvents: Array<Event>, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const constraint = skeleton.constraints[this.constraintIndex] as Slider;
		if (!constraint.active) return lastFrame;
		const pose = constrained ? constraint.constrain(skeleton) : constraint.pose;
		const frame = this.frame(time, lastFrame);
		pose.mix = this.getAbsoluteValue(time, frame, alpha, from, add, pose.mix, constraint.data.setupPose.mix);
		return frame < 0 ? lastFrame : frame;
	}
}

/** Changes {@link RangeConstraintPose.softness} and the {@link RangeConstraintPose.limits | limits} of all properties. */
export class RangeConstraintTimeline extends CurveTimeline implements ConstraintTimeline {
	readonly constraintIndex: number;

	private readonly entries: number;

	/** @param bezierCount The maximum number of Bezier curves, up to the number of frames times the number of values per frame
	 *           (excluding the time). See {@link shrink}.
	 * @param propertyCount The number of {@link RangeConstraintData.properties | properties}. */
	constructor (frameCount: number, bezierCount: number, constraintIndex: number, propertyCount: number) {
		super(frameCount, 2/*LIMITS*/ + (propertyCount << 1), bezierCount, [`${Property.rangeConstraint}|${constraintIndex}`]);
		this.constraintIndex = constraintIndex;
		this.entries = 2/*LIMITS*/ + (propertyCount << 1);
	}

	/** The time, softness, then the minimum and maximum for each property. */
	getFrameEntries () {
		return this.entries;
	}

	/** Sets the time and softness for the specified frame. See {@link setLimits}.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param time The frame time in seconds. */
	setFrame (frame: number, time: number, softness: number) {
		frame *= this.entries;
		this.frames[frame] = time;
		this.frames[frame + 1/*SOFTNESS*/] = softness;
	}

	/** Sets the minimum and maximum of a property for the specified frame.
	 * @param frame Between 0 and `frameCount`, inclusive.
	 * @param property The index of the property in {@link RangeConstraintData.properties}. */
	setLimits (frame: number, property: number, min: number, max: number) {
		frame = frame * this.entries + 2/*LIMITS*/ + (property << 1);
		this.frames[frame] = min;
		this.frames[frame + 1] = max;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const constraint = skeleton.constraints[this.constraintIndex] as RangeConstraint;
		if (!constraint.active) return lastFrame;
		const pose = constrained ? constraint.constrain(skeleton) : constraint.pose;
		const setup = constraint.data.setupPose;
		const limits = pose.limits, setupLimits = setup.limits;
		const entries = this.entries, limitCount = entries - 2/*LIMITS*/;

		const frames = this.frames;
		if (time < frames[0]) {
			switch (from) {
				case MixFrom.setup:
					pose.softness = setup.softness;
					Utils.arrayCopy(setupLimits, 0, limits, 0, limitCount);
					break;
				case MixFrom.first:
					pose.softness += (setup.softness - pose.softness) * alpha;
					for (let i = 0; i < limitCount; i++)
						limits[i] += (setupLimits[i] - limits[i]) * alpha;
					break;
			}
			return lastFrame;
		}

		const i = Timeline.search(frames, time, entries, lastFrame);
		const curveType = this.curves[i / entries];
		const base = from === MixFrom.setup ? setup : pose;
		const baseLimits = base.limits;
		switch (curveType) {
			case 0/*LINEAR*/: {
				const before = frames[i], t = (time - before) / (frames[i + entries] - before);
				let value = frames[i + 1/*SOFTNESS*/];
				pose.softness = base.softness + (value + (frames[i + entries + 1/*SOFTNESS*/] - value) * t - base.softness) * alpha;
				for (let v = 0, f = i + 2/*LIMITS*/; v < limitCount; v++, f++) {
					value = frames[f];
					limits[v] = baseLimits[v] + (value + (frames[f + entries] - value) * t - baseLimits[v]) * alpha;
				}
				break;
			}
			case 1/*STEPPED*/:
				pose.softness = base.softness + (frames[i + 1/*SOFTNESS*/] - base.softness) * alpha;
				for (let v = 0, f = i + 2/*LIMITS*/; v < limitCount; v++, f++)
					limits[v] = baseLimits[v] + (frames[f] - baseLimits[v]) * alpha;
				break;
			default: {
				let bezier = curveType - 2/*BEZIER*/;
				pose.softness = base.softness + (this.getBezierValue(time, i, 1/*SOFTNESS*/, bezier) - base.softness) * alpha;
				for (let v = 0; v < limitCount; v++) {
					bezier += 18/*BEZIER_SIZE*/;
					limits[v] = baseLimits[v] + (this.getBezierValue(time, i, 2/*LIMITS*/ + v, bezier) - baseLimits[v]) * alpha;
				}
			}
		}
		return i;
	}
}

/** Changes {@link RangeConstraintPose.mix}. */
export class RangeConstraintMixTimeline extends ConstraintTimeline1 {
	constructor (frameCount: number, bezierCount: number, constraintIndex: number) {
		super(frameCount, bezierCount, constraintIndex, Property.rangeConstraintMix);
		this.additive = true;
	}

	apply (skeleton: Skeleton, lastTime: number, time: number, events: Array<Event> | null, alpha: number, from: MixFrom,
		add: boolean, mixOut: boolean, constrained: boolean, lastFrame: number): number {
		if (constrained && from === MixFrom.current && time < this.frames[0]) return lastFrame;
		const constraint = skeleton.constraints[this.constraintIndex] as RangeConstraint;
		if (!constraint.active) return lastFrame;
		const pose = constrained ? constraint.constrain(skeleton) : constraint.pose;
		const frame = this.frame(time, lastFrame);
		pose.mix = this.getAbsoluteValue(time, frame, alpha, from, add, pose.mix, constraint.data.setupPose.mix);
		return frame < 0 ? lastFrame : frame;
	}
}
