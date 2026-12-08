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

import com.badlogic.gdx.graphics.Color;
import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.LongSet;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.BoneData.Inherit;
import com.esotericsoftware.spine.attachments.Attachment;
import com.esotericsoftware.spine.attachments.HasSequence;
import com.esotericsoftware.spine.attachments.ScissorAttachment;
import com.esotericsoftware.spine.attachments.Sequence;
import com.esotericsoftware.spine.attachments.Sequence.SequenceMode;
import com.esotericsoftware.spine.attachments.VertexAttachment;
import com.esotericsoftware.spine.vector.Paint;
import com.esotericsoftware.spine.vector.ShapeAttachment;
import com.esotericsoftware.spine.vector.Style;

/** Stores a list of timelines to animate a skeleton's pose over time.
 * <p>
 * See <a href='https://esotericsoftware.com/spine-applying-animations#Timeline-API'>Applying Animations</a> in the Spine Runtimes
 * Guide. */
public class Animation {
	final String name;
	float duration;
	Array<Timeline> timelines;
	LongSet timelineIds;

	// Nonessential.
	final Color color = new Color(1, 1, 1, 1);

	/** Creates a new animation. {@link #timelines} must be set before use. */
	public Animation (String name) {
		if (name == null) throw new IllegalArgumentException("name cannot be null.");
		this.name = name;
	}

	/** If this list or the timelines it contains are modified, the timelines must be set again to recompute the animation's
	 * timeline property IDs.
	 * <p>
	 * See {@link #setTimelines(Array)}. */
	public Array<Timeline> getTimelines () {
		return timelines;
	}

	/** Sets the {@link #timelines}.
	 * <p>
	 * {@code lastFrame} passed to {@link Timeline#apply} must be reset if timelines are changed. */
	public void setTimelines (Array<Timeline> timelines) {
		if (timelines == null) throw new IllegalArgumentException("timelines cannot be null.");
		this.timelines = timelines;

		int n = timelines.size;
		if (timelineIds == null)
			timelineIds = new LongSet(n << 1);
		else
			timelineIds.clear(n << 1);
		Timeline[] items = timelines.items;
		for (int i = 0; i < n; i++)
			timelineIds.addAll(items[i].propertyIds);
	}

	/** Returns true if this animation contains a timeline with any of the specified property IDs.
	 * <p>
	 * See {@link Timeline#propertyIds}. */
	public boolean hasTimeline (long[] propertyIds) {
		for (long id : propertyIds)
			if (timelineIds.contains(id)) return true;
		return false;
	}

	/** The duration of the animation in seconds, which is usually the highest time of all frames in the timelines. The duration is
	 * used to know when the animation has completed and, for animations that repeat, when it should loop back to the start. */
	public float getDuration () {
		return duration;
	}

	public void setDuration (float duration) {
		this.duration = duration;
	}

	/** Applies the animation's timelines to the specified skeleton.
	 * <p>
	 * See {@link Timeline#apply(Skeleton, float, float, Array, float, MixFrom, boolean, boolean, boolean, int)} and
	 * <a href='https://esotericsoftware.com/spine-applying-animations#Timeline-API'>Applying Animations</a> in the Spine Runtimes
	 * Guide.
	 * @param skeleton The skeleton the animation is applied to. This provides access to the bones, slots, and other skeleton
	 *           components the timelines may change.
	 * @param lastTime The last time in seconds this animation was applied. Some timelines trigger only at discrete times, in which
	 *           case all keys are triggered between {@code lastTime} (exclusive) and {@code time} (inclusive). Pass -1 the first
	 *           time an animation is applied to ensure frame 0 is triggered.
	 * @param time The time in seconds the skeleton is being posed for. Timelines find the frame before and after this time and
	 *           interpolate between the frame values.
	 * @param loop True if {@code time} beyond the {@link #duration} repeats the animation, else the last frame is used.
	 * @param events If any events are fired, they are added to this list. Pass null to ignore fired events or if no timelines fire
	 *           events.
	 * @param alpha 0 applies setup or current values (depending on <code>from</code>), 1 uses timeline values, and intermediate
	 *           values interpolate between them. Adjusting <code>alpha</code> over time can mix an animation in or out.
	 * @param from Controls how <code>alpha</code> and <code>add</code> mix from current or setup pose values to timeline values.
	 * @param add If true, for timelines that support it, their values are added to the setup or current values (depending on
	 *           <code>from</code>).
	 * @param mixOut True when the animation is mixing out, else it is mixing in. Used by timelines that perform instant
	 *           transitions.
	 * @param constrained False to modify the {@link Posed#pose}, true to modify the {@link Posed#appliedPose}, which first becomes
	 *           a copy of the pose if it isn't one already. */
	public void apply (Skeleton skeleton, float lastTime, float time, boolean loop, @Null Array<Event> events, float alpha,
		MixFrom from, boolean add, boolean mixOut, boolean constrained) {
		apply(skeleton, lastTime, time, loop, events, alpha, from, add, mixOut, constrained, null);
	}

	/** {@link #apply(Skeleton, float, float, boolean, Array, float, MixFrom, boolean, boolean, boolean) Applies} the animation
	 * with tracking of each timeline's frame index.
	 * @param lastFrames See {@code lastFrame} for
	 *           {@link Timeline#apply(Skeleton, float, float, Array, float, MixFrom, boolean, boolean, boolean, int)}. Must hold
	 *           {@link #getTimelines()} size values, all 0 initially and whenever the timelines change. */
	public void apply (Skeleton skeleton, float lastTime, float time, boolean loop, @Null Array<Event> events, float alpha,
		MixFrom from, boolean add, boolean mixOut, boolean constrained, @Null int[] lastFrames) {
		if (skeleton == null) throw new IllegalArgumentException("skeleton cannot be null.");

		if (loop && duration != 0) {
			time %= duration;
			if (lastTime > 0) lastTime %= duration;
		}

		Timeline[] timelines = this.timelines.items;
		int n = this.timelines.size;
		if (lastFrames == null) {
			for (int i = 0; i < n; i++)
				timelines[i].apply(skeleton, lastTime, time, events, alpha, from, add, mixOut, constrained, 0);
		} else {
			for (int i = 0; i < n; i++) {
				lastFrames[i] = timelines[i].apply(skeleton, lastTime, time, events, alpha, from, add, mixOut, constrained,
					lastFrames[i]);
			}
		}
	}

	/** The animation's name, unique across all animations in the skeleton.
	 * <p>
	 * See {@link SkeletonData#findAnimation(String)}. */
	public String getName () {
		return name;
	}

	/** The color of the animation as it was in Spine, or a default color if nonessential data was not exported. */
	public Color getColor () {
		return color;
	}

	public String toString () {
		return name;
	}

	/** Controls whether <code>alpha</code> and <code>add</code> mix from current or setup pose values and what happens before the
	 * first key.
	 * <p>
	 * See {@link Timeline#apply(Skeleton, float, float, Array, float, MixFrom, boolean, boolean, boolean, int)}. */
	static public enum MixFrom {
		/** Alpha mixes from the current pose. Before the first key, no change is made. */
		current,
		/** Alpha mixes from the setup pose. Before the first key, the setup pose is used. */
		setup,
		/** Alpha mixes from the current pose. Before the first key, alpha mixes from the current pose to the setup pose. */
		first;

		static public final MixFrom[] values = MixFrom.values();
	}

	static private enum Property {
		rotate, x, y, scaleX, scaleY, shearX, shearY, inherit, //
		rgb, alpha, rgb2, slotBlend, //
		groupRgb, groupAlpha, groupRgb2, groupClip, groupBlend, //
		attachment, deform, //
		event, drawOrder, drawOrderFolder, //
		ikConstraint, transformConstraint, //
		pathConstraintPosition, pathConstraintSpacing, pathConstraintMix, //
		physicsConstraintInertia, physicsConstraintStrength, physicsConstraintDamping, physicsConstraintMass, //
		physicsConstraintWind, physicsConstraintGravity, physicsConstraintMix, physicsConstraintReset, //
		sequence, //
		sliderTime, sliderMix, //
		style, scissor, //
		rangeConstraint, rangeConstraintMix
	}

	/** The base class for all timelines.
	 * <p>
	 * See <a href='https://esotericsoftware.com/spine-applying-animations#Timeline-API'>Applying Animations</a> in the Spine
	 * Runtimes Guide. */
	static abstract public class Timeline {
		final long[] propertyIds;
		final float[] frames;
		boolean additive, instant;

		/** @param propertyIds Unique identifiers for the properties the timeline modifies. */
		public Timeline (int frameCount, long... propertyIds) {
			if (propertyIds == null) throw new IllegalArgumentException("propertyIds cannot be null.");
			this.propertyIds = propertyIds;
			frames = new float[frameCount * getFrameEntries()];
		}

		/** For timelines whose {@link #getFrameEntries()} depends on fields set after this constructor.
		 * @param frameEntries Must match {@link #getFrameEntries()}.
		 * @param propertyIds Unique identifiers for the properties the timeline modifies. */
		protected Timeline (int frameCount, int frameEntries, long[] propertyIds) {
			if (propertyIds == null) throw new IllegalArgumentException("propertyIds cannot be null.");
			this.propertyIds = propertyIds;
			frames = new float[frameCount * frameEntries];
		}

		/** Uniquely encodes both the type of this timeline and the skeleton properties that it affects. */
		public long[] getPropertyIds () {
			return propertyIds;
		}

		/** The time in seconds and any other values for each frame. */
		public float[] getFrames () {
			return frames;
		}

		/** The number of values stored per frame. */
		public int getFrameEntries () {
			return 1;
		}

		/** The number of frames in this timeline. */
		public int getFrameCount () {
			return frames.length / getFrameEntries();
		}

		/** The duration of the timeline in seconds, which is usually the highest time of all frames in the timeline. */
		public float getDuration () {
			return frames[frames.length - getFrameEntries()];
		}

		/** True if this timeline supports being applied additively.
		 * <p>
		 * See the <code>add</code> parameter in
		 * {@link #apply(Skeleton, float, float, Array, float, MixFrom, boolean, boolean, boolean, int)}. */
		public boolean getAdditive () {
			return additive;
		}

		/** True if this timeline sets values instantaneously and does not support interpolation between frames. */
		public boolean getInstant () {
			return instant;
		}

		/** Applies this timeline to the skeleton.
		 * <p>
		 * See <a href='https://esotericsoftware.com/spine-applying-animations#Timeline-API'>Applying Animations</a> in the Spine
		 * Runtimes Guide.
		 * @param skeleton The skeleton the timeline is applied to. This provides access to the bones, slots, and other skeleton
		 *           components the timelines may change.
		 * @param lastTime The last time in seconds this timeline was applied. Some timelines trigger only at discrete times, in
		 *           which case all keys are triggered between {@code lastTime} (exclusive) and {@code time} (inclusive). Pass -1
		 *           the first time a timeline is applied to ensure frame 0 is triggered.
		 * @param time The time in seconds the skeleton is being posed for. Timelines find the frame before and after this time and
		 *           interpolate between the frame values.
		 * @param events If any events are fired, they are added to this list. Pass null to ignore fired events or if no timelines
		 *           fire events.
		 * @param alpha 0 applies setup or current values (depending on <code>from</code>), 1 uses timeline values, and intermediate
		 *           values interpolate between them. Adjusting <code>alpha</code> over time can mix a timeline in or out.
		 * @param from Controls how <code>alpha</code> and <code>add</code> mix from current or setup pose values to timeline
		 *           values.
		 * @param add If true, for timelines that support it, their values are added to the setup or current values (depending on
		 *           <code>from</code>).
		 * @param mixOut True when the animation is mixing out, else it is mixing in. Used by timelines that perform instant
		 *           transitions.
		 * @param constrained False to modify the {@link Posed#pose}, true to modify the {@link Posed#appliedPose}, which first
		 *           becomes a copy of the pose if it isn't one already.
		 * @param lastFrame The frame index this timeline returned when it was last applied, or 0. Makes finding the frame before
		 *           {@code time} more efficient.
		 * @return The frame index used, to pass as <code>lastFrame</code> the next time this timeline is applied. */
		abstract public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha,
			MixFrom from, boolean add, boolean mixOut, boolean constrained, int lastFrame);

		/** Linear search using a stride of 1.
		 * @param time Must be >= the first value in <code>frames</code>.
		 * @param last A value previously returned by this method for these frames to resume the search, or 0.
		 * @return The index of the last value <= {@code time}. */
		static int search (float[] frames, float time, int last) {
			if (frames[last] > time) last = 0;
			int n = frames.length;
			for (int i = last + 1; i < n; i++)
				if (frames[i] > time) return i - 1;
			return n - 1;
		}

		/** Linear search using the specified stride.
		 * @param time Must be >= the first value in <code>frames</code>.
		 * @param last A value previously returned by this method for these frames to resume the search, or 0.
		 * @return The index of the last value <= {@code time}. */
		static int search (float[] frames, float time, int step, int last) {
			if (frames[last] > time) last = 0;
			int n = frames.length;
			for (int i = last + step; i < n; i += step)
				if (frames[i] > time) return i - step;
			return n - step;
		}
	}

	/** An interface for timelines that change a slot's properties. */
	static public interface SlotTimeline {
		/** The {@link Skeleton#slots} index of the slot that will be changed when this timeline is applied. */
		public int getSlotIndex ();
	}

	/** An interface for timelines that change a group's properties. */
	static public interface GroupTimeline {
		/** The {@link Skeleton#groups} index of the group that will be changed when this timeline is applied. */
		public int getGroupIndex ();
	}

	/** The base class for timelines that interpolate between frame values using stepped, linear, or a Bezier curve. */
	static abstract public class CurveTimeline extends Timeline {
		static public final int LINEAR = 0, STEPPED = 1, BEZIER = 2;
		/** The number of values stored for each 10 segment Bezier curve. */
		static public final int BEZIER_SIZE = 18;

		float[] curves;

		/** @param bezierCount The maximum number of Bezier curves. See {@link #shrink(int)}.
		 * @param propertyIds Unique identifiers for the properties the timeline modifies. */
		public CurveTimeline (int frameCount, int bezierCount, long... propertyIds) {
			super(frameCount, propertyIds);
			curves = new float[frameCount + bezierCount * BEZIER_SIZE];
			curves[frameCount - 1] = STEPPED;
		}

		/** For timelines whose {@link #getFrameEntries()} depends on fields set after this constructor.
		 * @param frameEntries Must match {@link #getFrameEntries()}.
		 * @param bezierCount The maximum number of Bezier curves. See {@link #shrink(int)}.
		 * @param propertyIds Unique identifiers for the properties the timeline modifies. */
		protected CurveTimeline (int frameCount, int frameEntries, int bezierCount, long[] propertyIds) {
			super(frameCount, frameEntries, propertyIds);
			curves = new float[frameCount + bezierCount * BEZIER_SIZE];
			curves[frameCount - 1] = STEPPED;
		}

		/** Sets the specified frame to linear interpolation.
		 * @param frame Between 0 and <code>frameCount - 1</code>, inclusive. */
		public void setLinear (int frame) {
			curves[frame] = LINEAR;
		}

		/** Sets the specified frame to stepped interpolation.
		 * @param frame Between 0 and <code>frameCount - 1</code>, inclusive. */
		public void setStepped (int frame) {
			curves[frame] = STEPPED;
		}

		/** Returns the interpolation type for the specified frame.
		 * @param frame Between 0 and <code>frameCount - 1</code>, inclusive.
		 * @return {@link #LINEAR}, {@link #STEPPED}, or {@link #BEZIER} + the index of the Bezier segments. */
		public int getCurveType (int frame) {
			return (int)curves[frame];
		}

		/** Shrinks the storage for Bezier curves, for use when <code>bezierCount</code> (specified in the constructor) was larger
		 * than the actual number of Bezier curves. */
		public void shrink (int bezierCount) {
			int size = getFrameCount() + bezierCount * BEZIER_SIZE;
			if (curves.length > size) {
				var newCurves = new float[size];
				System.arraycopy(curves, 0, newCurves, 0, size);
				curves = newCurves;
			}
		}

		/** Stores the segments for the specified Bezier curve. For timelines that modify multiple values, there may be more than
		 * one curve per frame.
		 * @param bezier The ordinal of this Bezier curve for this timeline, between 0 and <code>bezierCount - 1</code> (specified
		 *           in the constructor), inclusive.
		 * @param frame Between 0 and <code>frameCount - 1</code>, inclusive.
		 * @param value The index of the value for the frame this curve is used for.
		 * @param time1 The time for the first key.
		 * @param value1 The value for the first key.
		 * @param cx1 The time for the first Bezier handle.
		 * @param cy1 The value for the first Bezier handle.
		 * @param cx2 The time of the second Bezier handle.
		 * @param cy2 The value for the second Bezier handle.
		 * @param time2 The time for the second key.
		 * @param value2 The value for the second key. */
		public void setBezier (int bezier, int frame, int value, float time1, float value1, float cx1, float cy1, float cx2,
			float cy2, float time2, float value2) {
			float[] curves = this.curves;
			int i = getFrameCount() + bezier * BEZIER_SIZE;
			if (value == 0) curves[frame] = BEZIER + i;
			float tmpx = (time1 - cx1 * 2 + cx2) * 0.03f, tmpy = (value1 - cy1 * 2 + cy2) * 0.03f;
			float dddx = ((cx1 - cx2) * 3 - time1 + time2) * 0.006f, dddy = ((cy1 - cy2) * 3 - value1 + value2) * 0.006f;
			float ddx = tmpx * 2 + dddx, ddy = tmpy * 2 + dddy;
			float dx = (cx1 - time1) * 0.3f + tmpx + dddx * 0.16666667f, dy = (cy1 - value1) * 0.3f + tmpy + dddy * 0.16666667f;
			float x = time1 + dx, y = value1 + dy;
			for (int n = i + BEZIER_SIZE; i < n; i += 2) {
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
		 * @param frameIndex The index into {@link #frames} for the values of the frame before {@code time}.
		 * @param valueOffset The offset from <code>frameIndex</code> to the value this curve is used for.
		 * @param i The index of the Bezier segments. See {@link #getCurveType(int)}. */
		public float getBezierValue (float time, int frameIndex, int valueOffset, int i) {
			float[] curves = this.curves;
			float cx = curves[i];
			if (cx > time) {
				float x = frames[frameIndex], y = frames[frameIndex + valueOffset];
				return y + (time - x) / (cx - x) * (curves[i + 1] - y);
			}
			int n = i + BEZIER_SIZE;
			for (i += 2; i < n; i += 2) {
				cx = curves[i];
				if (cx >= time) {
					float x = curves[i - 2], y = curves[i - 1];
					return y + (time - x) / (cx - x) * (curves[i + 1] - y);
				}
			}
			frameIndex += getFrameEntries();
			float x = curves[n - 2], y = curves[n - 1];
			return y + (time - x) / (frames[frameIndex] - x) * (frames[frameIndex + valueOffset] - y);
		}

	}

	/** The base class for timelines that use stepped, linear, or a Bezier curve to interpolate a percentage from 0 to 1 between
	 * frames. */
	static abstract public class PercentTimeline extends CurveTimeline {
		/** @param bezierCount The maximum number of Bezier curves. See {@link #shrink(int)}.
		 * @param propertyIds Unique identifiers for the properties the timeline modifies. */
		public PercentTimeline (int frameCount, int bezierCount, long... propertyIds) {
			super(frameCount, bezierCount, propertyIds);
		}

		/** @param value1 Ignored, 0 is used.
		 * @param value2 Ignored, 1 is used. */
		public void setBezier (int bezier, int frame, int value, float time1, float value1, float cx1, float cy1, float cx2,
			float cy2, float time2, float value2) {
			float[] curves = this.curves;
			int i = getFrameCount() + bezier * BEZIER_SIZE;
			if (value == 0) curves[frame] = BEZIER + i;
			float tmpx = (time1 - cx1 * 2 + cx2) * 0.03f, tmpy = cy2 * 0.03f - cy1 * 0.06f;
			float dddx = ((cx1 - cx2) * 3 - time1 + time2) * 0.006f, dddy = (cy1 - cy2 + 0.33333333f) * 0.018f;
			float ddx = tmpx * 2 + dddx, ddy = tmpy * 2 + dddy;
			float dx = (cx1 - time1) * 0.3f + tmpx + dddx * 0.16666667f, dy = cy1 * 0.3f + tmpy + dddy * 0.16666667f;
			float x = time1 + dx, y = dy;
			for (int n = i + BEZIER_SIZE; i < n; i += 2) {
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
		 * @param frame The frame before {@code time}. */
		public float getCurvePercent (float time, int frame) {
			float[] curves = this.curves;
			int i = (int)curves[frame];
			switch (i) {
			case LINEAR:
				float x = frames[frame];
				return (time - x) / (frames[frame + 1] - x);
			case STEPPED:
				return 0;
			}
			i -= BEZIER;
			float cx = curves[i];
			if (cx > time) {
				float x = frames[frame];
				return curves[i + 1] * (time - x) / (cx - x);
			}
			int n = i + BEZIER_SIZE;
			for (i += 2; i < n; i += 2) {
				cx = curves[i];
				if (cx >= time) {
					float x = curves[i - 2], y = curves[i - 1];
					return y + (time - x) / (cx - x) * (curves[i + 1] - y);
				}
			}
			float x = curves[n - 2], y = curves[n - 1];
			return y + (1 - y) * (time - x) / (frames[frame + 1] - x);
		}
	}

	/** The base class for a {@link CurveTimeline} that sets one property with a curve. */
	static abstract public class CurveTimeline1 extends CurveTimeline {
		static public final int ENTRIES = 2;
		static final int VALUE = 1;

		/** @param bezierCount The maximum number of Bezier curves. See {@link #shrink(int)}.
		 * @param propertyId Unique identifier for the property the timeline modifies. */
		public CurveTimeline1 (int frameCount, int bezierCount, long propertyId) {
			super(frameCount, bezierCount, propertyId);
		}

		public int getFrameEntries () {
			return ENTRIES;
		}

		/** Sets the time and value for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param time The frame time in seconds. */
		public void setFrame (int frame, float time, float value) {
			frame <<= 1;
			frames[frame] = time;
			frames[frame + VALUE] = value;
		}

		/** The {@link #getFrames()} index for the specified time, or -1 before the first frame.
		 * @param lastFrame The frame index used when this timeline was last applied, or 0. */
		public int frame (float time, int lastFrame) {
			return time < frames[0] ? -1 : search(frames, time, ENTRIES, lastFrame);
		}

		/** Returns the interpolated value for the specified time. */
		public float getCurveValue (float time) {
			return getCurveValue(time, search(frames, time, ENTRIES, 0));
		}

		/** Returns the interpolated value for the specified time.
		 * @param frame The frame before {@code time}. */
		public float getCurveValue (float time, int frame) {
			float[] frames = this.frames;
			int curveType = (int)curves[frame >> 1];
			return switch (curveType) {
			case LINEAR -> {
				float before = frames[frame], value = frames[frame + VALUE];
				yield value + (time - before) / (frames[frame + ENTRIES] - before) * (frames[frame + ENTRIES + VALUE] - value);
			}
			case STEPPED -> frames[frame + VALUE];
			default -> getBezierValue(time, frame, VALUE, curveType - BEZIER);
			};
		}

		/** Returns the interpolated value for properties relative to the setup value. The timeline value is added to the setup
		 * value, rather than replacing it.
		 * <p>
		 * See {@link #apply(Skeleton, float, float, Array, float, MixFrom, boolean, boolean, boolean, int)}.
		 * @param frame The frame before {@code time} or -1 before the first frame. See {@link #frame(float, int)}.
		 * @param current The current value for the property.
		 * @param setup The setup value for the property. */
		public float getRelativeValue (float time, int frame, float alpha, MixFrom from, boolean add, float current, float setup) {
			if (frame < 0) return beforeFirstKey(from, alpha, current, setup);
			float value = getCurveValue(time, frame);
			return from == MixFrom.setup ? setup + value * alpha : current + (add ? value : value + setup - current) * alpha;
		}

		/** Returns the interpolated value for properties set as absolute values. The timeline value replaces the setup value,
		 * rather than being relative to it.
		 * <p>
		 * See {@link #apply(Skeleton, float, float, Array, float, MixFrom, boolean, boolean, boolean, int)}.
		 * @param frame The frame before {@code time} or -1 before the first frame. See {@link #frame(float, int)}.
		 * @param current The current value for the property.
		 * @param setup The setup value for the property. */
		public float getAbsoluteValue (float time, int frame, float alpha, MixFrom from, boolean add, float current, float setup) {
			if (frame < 0) return beforeFirstKey(from, alpha, current, setup);
			float value = getCurveValue(time, frame);
			return from == MixFrom.setup ? setup + (add ? value : value - setup) * alpha
				: current + (add ? value : value - current) * alpha;
		}

		/** Returns the interpolated value for properties set as absolute values, using the specified timeline value rather than
		 * calling {@link #getCurveValue(float)}.
		 * <p>
		 * See {@link #apply(Skeleton, float, float, Array, float, MixFrom, boolean, boolean, boolean, int)}.
		 * @param frame The frame before {@code time} or -1 before the first frame. See {@link #frame(float, int)}.
		 * @param current The current value for the property.
		 * @param setup The setup value for the property.
		 * @param value The timeline value to apply. */
		public float getAbsoluteValue (float time, int frame, float alpha, MixFrom from, boolean add, float current, float setup,
			float value) {
			if (frame < 0) return beforeFirstKey(from, alpha, current, setup);
			return from == MixFrom.setup ? setup + (add ? value : value - setup) * alpha
				: current + (add ? value : value - current) * alpha;
		}

		/** Returns the interpolated value for scale properties. The timeline and setup values are multiplied and sign adjusted.
		 * <p>
		 * See {@link #apply(Skeleton, float, float, Array, float, MixFrom, boolean, boolean, boolean, int)}.
		 * @param frame The frame before {@code time} or -1 before the first frame. See {@link #frame(float, int)}.
		 * @param current The current value for the property.
		 * @param setup The setup value for the property. */
		public float getScaleValue (float time, int frame, float alpha, MixFrom from, boolean add, boolean mixOut, float current,
			float setup) {
			if (frame < 0) return beforeFirstKey(from, alpha, current, setup);
			float value = getCurveValue(time, frame) * setup;
			if (alpha == 1 && !add) return value;
			float baseValue = from == MixFrom.setup ? setup : current;
			if (add) return baseValue + (value - setup) * alpha;
			if (mixOut) return baseValue + (Math.abs(value) * Math.signum(baseValue) - baseValue) * alpha;
			baseValue = Math.abs(baseValue) * Math.signum(value);
			return baseValue + (value - baseValue) * alpha;
		}

		static private float beforeFirstKey (MixFrom from, float alpha, float current, float setup) {
			return switch (from) {
			case setup -> setup;
			case first -> current + (setup - current) * alpha;
			case current -> current;
			};
		}
	}

	/** An interface for timelines that change a bone's properties. */
	static public interface BoneTimeline {
		/** The {@link Skeleton#bones} index of the bone that is changed by this timeline. */
		public int getBoneIndex ();
	}

	/** The base class for timelines that change 1 bone property with a curve. */
	static abstract public class BoneTimeline1 extends CurveTimeline1 implements BoneTimeline {
		final int boneIndex;

		public BoneTimeline1 (int frameCount, int bezierCount, int boneIndex, long property) {
			super(frameCount, bezierCount, property << 58 | boneIndex);
			this.boneIndex = boneIndex;
			additive = true;
		}

		public int getBoneIndex () {
			return boneIndex;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			Bone bone = skeleton.bones.items[boneIndex];
			if (!bone.active) return lastFrame;
			int frame = frame(time, lastFrame);
			apply(constrained ? bone.modifyLocal(skeleton) : bone.pose, bone.data.setupPose, time, frame, alpha, from, add, mixOut);
			return frame < 0 ? lastFrame : frame;
		}

		abstract protected void apply (BonePose pose, BonePose setup, float time, int frame, float alpha, MixFrom from, boolean add,
			boolean mixOut);
	}

	/** The base class for timelines that change two bone properties with a curve. */
	static abstract public class BoneTimeline2 extends CurveTimeline implements BoneTimeline {
		static public final int ENTRIES = 3;
		static final int VALUE1 = 1, VALUE2 = 2;

		final int boneIndex;

		/** @param bezierCount The maximum number of Bezier curves. See {@link #shrink(int)}. */
		public BoneTimeline2 (int frameCount, int bezierCount, int boneIndex, long property1, long property2) {
			super(frameCount, bezierCount, property1 << 58 | boneIndex, property2 << 58 | boneIndex);
			this.boneIndex = boneIndex;
			additive = true;
		}

		public int getFrameEntries () {
			return ENTRIES;
		}

		/** Sets the time and values for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param time The frame time in seconds. */
		public void setFrame (int frame, float time, float value1, float value2) {
			frame *= ENTRIES;
			frames[frame] = time;
			frames[frame + VALUE1] = value1;
			frames[frame + VALUE2] = value2;
		}

		public int getBoneIndex () {
			return boneIndex;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			Bone bone = skeleton.bones.items[boneIndex];
			if (!bone.active) return lastFrame;
			return apply(constrained ? bone.modifyLocal(skeleton) : bone.pose, bone.data.setupPose, time, alpha, from, add, mixOut,
				lastFrame);
		}

		abstract protected int apply (BonePose pose, BonePose setup, float time, float alpha, MixFrom from, boolean add,
			boolean mixOut, int lastFrame);
	}

	/** Changes {@link BonePose#rotation}. */
	static public class RotateTimeline extends BoneTimeline1 {
		public RotateTimeline (int frameCount, int bezierCount, int boneIndex) {
			super(frameCount, bezierCount, boneIndex, Property.rotate.ordinal());
		}

		protected void apply (BonePose pose, BonePose setup, float time, int frame, float alpha, MixFrom from, boolean add,
			boolean mixOut) {
			pose.rotation = getRelativeValue(time, frame, alpha, from, add, pose.rotation, setup.rotation);
		}
	}

	/** Changes {@link BonePose#x} and {@link BonePose#y}. */
	static public class TranslateTimeline extends BoneTimeline2 {
		public TranslateTimeline (int frameCount, int bezierCount, int boneIndex) {
			super(frameCount, bezierCount, boneIndex, Property.x.ordinal(), Property.y.ordinal());
		}

		protected int apply (BonePose pose, BonePose setup, float time, float alpha, MixFrom from, boolean add, boolean mixOut,
			int lastFrame) {
			float[] frames = this.frames;
			if (time < frames[0]) {
				switch (from) {
				case setup -> {
					pose.x = setup.x;
					pose.y = setup.y;
				}
				case first -> {
					pose.x += (setup.x - pose.x) * alpha;
					pose.y += (setup.y - pose.y) * alpha;
				}
				}
				return lastFrame;
			}

			float x, y;
			int i = search(frames, time, ENTRIES, lastFrame), curveType = (int)curves[i / ENTRIES];
			switch (curveType) {
			case LINEAR -> {
				float before = frames[i];
				x = frames[i + VALUE1];
				y = frames[i + VALUE2];
				float t = (time - before) / (frames[i + ENTRIES] - before);
				x += (frames[i + ENTRIES + VALUE1] - x) * t;
				y += (frames[i + ENTRIES + VALUE2] - y) * t;
			}
			case STEPPED -> {
				x = frames[i + VALUE1];
				y = frames[i + VALUE2];
			}
			default -> {
				x = getBezierValue(time, i, VALUE1, curveType - BEZIER);
				y = getBezierValue(time, i, VALUE2, curveType + BEZIER_SIZE - BEZIER);
			}
			}

			if (from == MixFrom.setup) {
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

	/** Changes {@link BonePose#x}. */
	static public class TranslateXTimeline extends BoneTimeline1 {
		public TranslateXTimeline (int frameCount, int bezierCount, int boneIndex) {
			super(frameCount, bezierCount, boneIndex, Property.x.ordinal());
		}

		protected void apply (BonePose pose, BonePose setup, float time, int frame, float alpha, MixFrom from, boolean add,
			boolean mixOut) {
			pose.x = getRelativeValue(time, frame, alpha, from, add, pose.x, setup.x);
		}
	}

	/** Changes {@link BonePose#y}. */
	static public class TranslateYTimeline extends BoneTimeline1 {
		public TranslateYTimeline (int frameCount, int bezierCount, int boneIndex) {
			super(frameCount, bezierCount, boneIndex, Property.y.ordinal());
		}

		protected void apply (BonePose pose, BonePose setup, float time, int frame, float alpha, MixFrom from, boolean add,
			boolean mixOut) {
			pose.y = getRelativeValue(time, frame, alpha, from, add, pose.y, setup.y);
		}
	}

	/** Changes {@link BonePose#scaleX} and {@link BonePose#scaleY}. */
	static public class ScaleTimeline extends BoneTimeline2 {
		public ScaleTimeline (int frameCount, int bezierCount, int boneIndex) {
			super(frameCount, bezierCount, boneIndex, Property.scaleX.ordinal(), Property.scaleY.ordinal());
		}

		protected int apply (BonePose pose, BonePose setup, float time, float alpha, MixFrom from, boolean add, boolean mixOut,
			int lastFrame) {
			float[] frames = this.frames;
			if (time < frames[0]) {
				switch (from) {
				case setup -> {
					pose.scaleX = setup.scaleX;
					pose.scaleY = setup.scaleY;
				}
				case first -> {
					pose.scaleX += (setup.scaleX - pose.scaleX) * alpha;
					pose.scaleY += (setup.scaleY - pose.scaleY) * alpha;
				}
				}
				return lastFrame;
			}

			float x, y;
			int i = search(frames, time, ENTRIES, lastFrame), curveType = (int)curves[i / ENTRIES];
			switch (curveType) {
			case LINEAR -> {
				float before = frames[i];
				x = frames[i + VALUE1];
				y = frames[i + VALUE2];
				float t = (time - before) / (frames[i + ENTRIES] - before);
				x += (frames[i + ENTRIES + VALUE1] - x) * t;
				y += (frames[i + ENTRIES + VALUE2] - y) * t;
			}
			case STEPPED -> {
				x = frames[i + VALUE1];
				y = frames[i + VALUE2];
			}
			default -> {
				x = getBezierValue(time, i, VALUE1, curveType - BEZIER);
				y = getBezierValue(time, i, VALUE2, curveType + BEZIER_SIZE - BEZIER);
			}
			}
			x *= setup.scaleX;
			y *= setup.scaleY;

			if (alpha == 1 && !add) {
				pose.scaleX = x;
				pose.scaleY = y;
			} else {
				float bx, by;
				if (from == MixFrom.setup) {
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
					pose.scaleX = bx + (Math.abs(x) * Math.signum(bx) - bx) * alpha;
					pose.scaleY = by + (Math.abs(y) * Math.signum(by) - by) * alpha;
				} else {
					bx = Math.abs(bx) * Math.signum(x);
					by = Math.abs(by) * Math.signum(y);
					pose.scaleX = bx + (x - bx) * alpha;
					pose.scaleY = by + (y - by) * alpha;
				}
			}
			return i;
		}
	}

	/** Changes {@link BonePose#scaleX}. */
	static public class ScaleXTimeline extends BoneTimeline1 {
		public ScaleXTimeline (int frameCount, int bezierCount, int boneIndex) {
			super(frameCount, bezierCount, boneIndex, Property.scaleX.ordinal());
		}

		protected void apply (BonePose pose, BonePose setup, float time, int frame, float alpha, MixFrom from, boolean add,
			boolean mixOut) {
			pose.scaleX = getScaleValue(time, frame, alpha, from, add, mixOut, pose.scaleX, setup.scaleX);
		}
	}

	/** Changes {@link BonePose#scaleY}. */
	static public class ScaleYTimeline extends BoneTimeline1 {
		public ScaleYTimeline (int frameCount, int bezierCount, int boneIndex) {
			super(frameCount, bezierCount, boneIndex, Property.scaleY.ordinal());
		}

		protected void apply (BonePose pose, BonePose setup, float time, int frame, float alpha, MixFrom from, boolean add,
			boolean mixOut) {
			pose.scaleY = getScaleValue(time, frame, alpha, from, add, mixOut, pose.scaleY, setup.scaleY);
		}
	}

	/** Changes {@link BonePose#shearX} and {@link BonePose#shearY}. */
	static public class ShearTimeline extends BoneTimeline2 {
		public ShearTimeline (int frameCount, int bezierCount, int boneIndex) {
			super(frameCount, bezierCount, boneIndex, Property.shearX.ordinal(), Property.shearY.ordinal());
		}

		protected int apply (BonePose pose, BonePose setup, float time, float alpha, MixFrom from, boolean add, boolean mixOut,
			int lastFrame) {
			float[] frames = this.frames;
			if (time < frames[0]) {
				switch (from) {
				case setup -> {
					pose.shearX = setup.shearX;
					pose.shearY = setup.shearY;
				}
				case first -> {
					pose.shearX += (setup.shearX - pose.shearX) * alpha;
					pose.shearY += (setup.shearY - pose.shearY) * alpha;
				}
				}
				return lastFrame;
			}

			float x, y;
			int i = search(frames, time, ENTRIES, lastFrame), curveType = (int)curves[i / ENTRIES];
			switch (curveType) {
			case LINEAR -> {
				float before = frames[i];
				x = frames[i + VALUE1];
				y = frames[i + VALUE2];
				float t = (time - before) / (frames[i + ENTRIES] - before);
				x += (frames[i + ENTRIES + VALUE1] - x) * t;
				y += (frames[i + ENTRIES + VALUE2] - y) * t;
			}
			case STEPPED -> {
				x = frames[i + VALUE1];
				y = frames[i + VALUE2];
			}
			default -> {
				x = getBezierValue(time, i, VALUE1, curveType - BEZIER);
				y = getBezierValue(time, i, VALUE2, curveType + BEZIER_SIZE - BEZIER);
			}
			}

			if (from == MixFrom.setup) {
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

	/** Changes {@link BonePose#shearX}. */
	static public class ShearXTimeline extends BoneTimeline1 {
		public ShearXTimeline (int frameCount, int bezierCount, int boneIndex) {
			super(frameCount, bezierCount, boneIndex, Property.shearX.ordinal());
		}

		protected void apply (BonePose pose, BonePose setup, float time, int frame, float alpha, MixFrom from, boolean add,
			boolean mixOut) {
			pose.shearX = getRelativeValue(time, frame, alpha, from, add, pose.shearX, setup.shearX);
		}
	}

	/** Changes {@link BonePose#shearY}. */
	static public class ShearYTimeline extends BoneTimeline1 {
		public ShearYTimeline (int frameCount, int bezierCount, int boneIndex) {
			super(frameCount, bezierCount, boneIndex, Property.shearY.ordinal());
		}

		protected void apply (BonePose pose, BonePose setup, float time, int frame, float alpha, MixFrom from, boolean add,
			boolean mixOut) {
			pose.shearY = getRelativeValue(time, frame, alpha, from, add, pose.shearY, setup.shearY);
		}
	}

	/** Changes {@link BonePose#inherit}. */
	static public class InheritTimeline extends Timeline implements BoneTimeline {
		static public final int ENTRIES = 2;
		static private final int INHERIT = 1;

		final int boneIndex;

		public InheritTimeline (int frameCount, int boneIndex) {
			super(frameCount, (long)Property.inherit.ordinal() << 58 | boneIndex);
			this.boneIndex = boneIndex;
			instant = true;
		}

		public int getBoneIndex () {
			return boneIndex;
		}

		public int getFrameEntries () {
			return ENTRIES;
		}

		/** Sets the inherit transform mode for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param time The frame time in seconds. */
		public void setFrame (int frame, float time, Inherit inherit) {
			frame *= ENTRIES;
			frames[frame] = time;
			frames[frame + INHERIT] = inherit.ordinal();
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			boolean before = mixOut || time < frames[0];
			if (before && from == MixFrom.current) return lastFrame;
			Bone bone = skeleton.bones.items[boneIndex];
			if (!bone.active) return lastFrame;

			Inherit inherit;
			int frame = lastFrame;
			if (before)
				inherit = bone.data.setupPose.inherit;
			else {
				frame = search(frames, time, ENTRIES, lastFrame);
				inherit = Inherit.values[(int)frames[frame + INHERIT]];
			}
			if (!constrained)
				bone.pose.inherit = inherit;
			else if (bone.appliedPose.inherit != inherit) //
				bone.modifyLocal(skeleton).inherit = inherit;
			return frame;
		}
	}

	/** The base class for timelines that change a {@link Color}. */
	static abstract public class RGBATimeline extends CurveTimeline {
		static public final int ENTRIES = 5;
		static private final int R = 1, G = 2, B = 3, A = 4;

		public RGBATimeline (int frameCount, int bezierCount, long... propertyIds) {
			super(frameCount, bezierCount, propertyIds);
		}

		public int getFrameEntries () {
			return ENTRIES;
		}

		/** Sets the time and color for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param time The frame time in seconds. */
		public void setFrame (int frame, float time, float r, float g, float b, float a) {
			frame *= ENTRIES;
			frames[frame] = time;
			frames[frame + R] = r;
			frames[frame + G] = g;
			frames[frame + B] = b;
			frames[frame + A] = a;
		}

		int apply (Color color, Color setup, float time, float alpha, MixFrom from, int lastFrame) {
			float[] frames = this.frames;
			if (time < frames[0]) {
				switch (from) {
				case setup -> color.set(setup);
				case first -> color.add((setup.r - color.r) * alpha, (setup.g - color.g) * alpha, (setup.b - color.b) * alpha,
					(setup.a - color.a) * alpha);
				}
				return lastFrame;
			}

			float r, g, b, a;
			int i = search(frames, time, ENTRIES, lastFrame), curveType = (int)curves[i / ENTRIES];
			switch (curveType) {
			case LINEAR -> {
				float before = frames[i];
				r = frames[i + R];
				g = frames[i + G];
				b = frames[i + B];
				a = frames[i + A];
				float t = (time - before) / (frames[i + ENTRIES] - before);
				r += (frames[i + ENTRIES + R] - r) * t;
				g += (frames[i + ENTRIES + G] - g) * t;
				b += (frames[i + ENTRIES + B] - b) * t;
				a += (frames[i + ENTRIES + A] - a) * t;
			}
			case STEPPED -> {
				r = frames[i + R];
				g = frames[i + G];
				b = frames[i + B];
				a = frames[i + A];
			}
			default -> {
				r = getBezierValue(time, i, R, curveType - BEZIER);
				g = getBezierValue(time, i, G, curveType + BEZIER_SIZE - BEZIER);
				b = getBezierValue(time, i, B, curveType + BEZIER_SIZE * 2 - BEZIER);
				a = getBezierValue(time, i, A, curveType + BEZIER_SIZE * 3 - BEZIER);
			}
			}

			if (alpha == 1)
				color.set(r, g, b, a);
			else {
				if (from == MixFrom.setup) {
					color.set(setup.r + (r - setup.r) * alpha, setup.g + (g - setup.g) * alpha, setup.b + (b - setup.b) * alpha,
						setup.a + (a - setup.a) * alpha);
				} else
					color.add((r - color.r) * alpha, (g - color.g) * alpha, (b - color.b) * alpha, (a - color.a) * alpha);
			}
			return i;
		}
	}

	/** Changes {@link SlotPose#color}. */
	static public class SlotRGBATimeline extends RGBATimeline implements SlotTimeline {
		final int slotIndex;

		public SlotRGBATimeline (int frameCount, int bezierCount, int slotIndex) {
			super(frameCount, bezierCount, //
				(long)Property.rgb.ordinal() << 58 | slotIndex, //
				(long)Property.alpha.ordinal() << 58 | slotIndex);
			this.slotIndex = slotIndex;
		}

		public int getSlotIndex () {
			return slotIndex;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			Slot slot = skeleton.slots.items[slotIndex];
			if (!slot.bone.active) return lastFrame;
			return apply((constrained ? slot.constrain(skeleton) : slot.pose).color, slot.data.setupPose.color, time, alpha, from,
				lastFrame);
		}
	}

	/** Changes {@link GroupPose#color}. */
	static public class GroupRGBATimeline extends RGBATimeline implements GroupTimeline {
		final int groupIndex;

		public GroupRGBATimeline (int frameCount, int bezierCount, int groupIndex) {
			super(frameCount, bezierCount, //
				(long)Property.groupRgb.ordinal() << 58 | groupIndex, //
				(long)Property.groupAlpha.ordinal() << 58 | groupIndex);
			this.groupIndex = groupIndex;
		}

		public int getGroupIndex () {
			return groupIndex;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			Group group = skeleton.groups.items[groupIndex];
			return apply((constrained ? group.constrain(skeleton) : group.pose).color, group.data.setupPose.color, time, alpha, from,
				lastFrame);
		}
	}

	/** The base class for timelines that change the RGB of a {@link Color}. */
	static abstract public class RGBTimeline extends CurveTimeline {
		static public final int ENTRIES = 4;
		static private final int R = 1, G = 2, B = 3;

		public RGBTimeline (int frameCount, int bezierCount, long... propertyIds) {
			super(frameCount, bezierCount, propertyIds);
		}

		public int getFrameEntries () {
			return ENTRIES;
		}

		/** Sets the time and color for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param time The frame time in seconds. */
		public void setFrame (int frame, float time, float r, float g, float b) {
			frame <<= 2;
			frames[frame] = time;
			frames[frame + R] = r;
			frames[frame + G] = g;
			frames[frame + B] = b;
		}

		int apply (Color color, Color setup, float time, float alpha, MixFrom from, int lastFrame) {
			float r, g, b;
			float[] frames = this.frames;
			if (time < frames[0]) {
				switch (from) {
				case setup -> {
					color.r = setup.r;
					color.g = setup.g;
					color.b = setup.b;
				}
				case first -> {
					color.r += (setup.r - color.r) * alpha;
					color.g += (setup.g - color.g) * alpha;
					color.b += (setup.b - color.b) * alpha;
				}
				}
				return lastFrame;
			}

			int i = search(frames, time, ENTRIES, lastFrame), curveType = (int)curves[i >> 2];
			switch (curveType) {
			case LINEAR -> {
				float before = frames[i];
				r = frames[i + R];
				g = frames[i + G];
				b = frames[i + B];
				float t = (time - before) / (frames[i + ENTRIES] - before);
				r += (frames[i + ENTRIES + R] - r) * t;
				g += (frames[i + ENTRIES + G] - g) * t;
				b += (frames[i + ENTRIES + B] - b) * t;
			}
			case STEPPED -> {
				r = frames[i + R];
				g = frames[i + G];
				b = frames[i + B];
			}
			default -> {
				r = getBezierValue(time, i, R, curveType - BEZIER);
				g = getBezierValue(time, i, G, curveType + BEZIER_SIZE - BEZIER);
				b = getBezierValue(time, i, B, curveType + BEZIER_SIZE * 2 - BEZIER);
			}
			}

			if (alpha != 1) {
				if (from == MixFrom.setup) {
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

	/** Changes RGB for a slot's {@link SlotPose#color}. */
	static public class SlotRGBTimeline extends RGBTimeline implements SlotTimeline {
		final int slotIndex;

		public SlotRGBTimeline (int frameCount, int bezierCount, int slotIndex) {
			super(frameCount, bezierCount, (long)Property.rgb.ordinal() << 58 | slotIndex);
			this.slotIndex = slotIndex;
		}

		public int getSlotIndex () {
			return slotIndex;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			Slot slot = skeleton.slots.items[slotIndex];
			if (!slot.bone.active) return lastFrame;
			return apply((constrained ? slot.constrain(skeleton) : slot.pose).color, slot.data.setupPose.color, time, alpha, from,
				lastFrame);
		}
	}

	/** Changes RGB for a group's {@link GroupPose#color}. */
	static public class GroupRGBTimeline extends RGBTimeline implements GroupTimeline {
		final int groupIndex;

		public GroupRGBTimeline (int frameCount, int bezierCount, int groupIndex) {
			super(frameCount, bezierCount, (long)Property.groupRgb.ordinal() << 58 | groupIndex);
			this.groupIndex = groupIndex;
		}

		public int getGroupIndex () {
			return groupIndex;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			Group group = skeleton.groups.items[groupIndex];
			return apply((constrained ? group.constrain(skeleton) : group.pose).color, group.data.setupPose.color, time, alpha, from,
				lastFrame);
		}
	}

	/** The base class for timelines that change the alpha of a {@link Color}. */
	static abstract public class AlphaTimeline extends CurveTimeline1 {
		public AlphaTimeline (int frameCount, int bezierCount, long propertyId) {
			super(frameCount, bezierCount, propertyId);
		}

		int apply (Color color, Color setup, float time, float alpha, MixFrom from, int lastFrame) {
			float[] frames = this.frames;
			if (time < frames[0]) {
				switch (from) {
				case setup -> color.a = setup.a;
				case first -> color.a += (setup.a - color.a) * alpha;
				}
				return lastFrame;
			}

			int frame = search(frames, time, ENTRIES, lastFrame);
			float a = getCurveValue(time, frame);
			if (alpha != 1) {
				if (from == MixFrom.setup)
					a = setup.a + (a - setup.a) * alpha;
				else
					a = color.a + (a - color.a) * alpha;
			}
			color.a = a < 0 ? 0 : (a > 1 ? 1 : a);
			return frame;
		}
	}

	/** Changes alpha for a slot's {@link SlotPose#color}. */
	static public class SlotAlphaTimeline extends AlphaTimeline implements SlotTimeline {
		final int slotIndex;

		public SlotAlphaTimeline (int frameCount, int bezierCount, int slotIndex) {
			super(frameCount, bezierCount, (long)Property.alpha.ordinal() << 58 | slotIndex);
			this.slotIndex = slotIndex;
		}

		public int getSlotIndex () {
			return slotIndex;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			Slot slot = skeleton.slots.items[slotIndex];
			if (!slot.bone.active) return lastFrame;
			return apply((constrained ? slot.constrain(skeleton) : slot.pose).color, slot.data.setupPose.color, time, alpha, from,
				lastFrame);
		}
	}

	/** Changes alpha for a group's {@link GroupPose#color}. */
	static public class GroupAlphaTimeline extends AlphaTimeline implements GroupTimeline {
		final int groupIndex;

		public GroupAlphaTimeline (int frameCount, int bezierCount, int groupIndex) {
			super(frameCount, bezierCount, (long)Property.groupAlpha.ordinal() << 58 | groupIndex);
			this.groupIndex = groupIndex;
		}

		public int getGroupIndex () {
			return groupIndex;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			Group group = skeleton.groups.items[groupIndex];
			return apply((constrained ? group.constrain(skeleton) : group.pose).color, group.data.setupPose.color, time, alpha, from,
				lastFrame);
		}
	}

	/** The base class for timelines that change a blend mode, fallback, spill, and amount. The blend mode, fallback, and spill are
	 * stepped. The blend amount isn't comparable between blend modes, so it is held when the next frame has a different blend mode
	 * and set rather than mixed when the pose has a different blend mode. */
	static abstract public class BlendTimeline extends CurveTimeline {
		static public final int ENTRIES = 3;
		static final int AMOUNT = 1, BLEND = 2; // Blend: mode | fallback << 5 | spill << 10.

		public BlendTimeline (int frameCount, int bezierCount, long propertyId) {
			super(frameCount, bezierCount, propertyId);
		}

		public int getFrameEntries () {
			return ENTRIES;
		}

		/** Sets the time, blend mode, blend fallback, blend spill, and blend amount for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param time The frame time in seconds.
		 * @param fallback Not a {@link BlendMode#isSpecial() special} blend mode, as
		 *           {@link BlendPose#setBlendFallback(BlendMode)}. */
		public void setFrame (int frame, float time, BlendMode mode, BlendMode fallback, boolean spill, float amount) {
			if (fallback.isSpecial()) throw new IllegalArgumentException("fallback cannot be a special blend mode.");
			frame *= ENTRIES;
			frames[frame] = time;
			frames[frame + AMOUNT] = amount;
			frames[frame + BLEND] = mode.ordinal() | fallback.ordinal() << 5 | (spill ? 1024 : 0);
		}

		float amount (float time, int frame) {
			float[] frames = this.frames;
			int curveType = (int)curves[frame / ENTRIES];
			if (curveType != STEPPED && (((int)frames[frame + BLEND] ^ (int)frames[frame + ENTRIES + BLEND]) & 31) != 0)
				return frames[frame + AMOUNT];
			return switch (curveType) {
			case LINEAR -> {
				float before = frames[frame], amount = frames[frame + AMOUNT];
				yield amount + (time - before) / (frames[frame + ENTRIES] - before) * (frames[frame + ENTRIES + AMOUNT] - amount);
			}
			case STEPPED -> frames[frame + AMOUNT];
			default -> getBezierValue(time, frame, AMOUNT, curveType - BEZIER);
			};
		}

		int apply (BlendPose pose, BlendPose setup, float time, float alpha, MixFrom from, boolean mixOut, int lastFrame) {
			float[] frames = this.frames;
			if (time < frames[0]) {
				if (from == MixFrom.current) return lastFrame;
				if (from == MixFrom.setup || pose.blendMode != setup.blendMode)
					pose.blendAmount = setup.blendAmount;
				else
					pose.blendAmount += (setup.blendAmount - pose.blendAmount) * alpha;
				pose.blendMode = setup.blendMode;
				pose.blendFallback = setup.blendFallback;
				pose.blendSpill = setup.blendSpill;
				return lastFrame;
			}

			int frame = search(frames, time, ENTRIES, lastFrame), blend = (int)frames[frame + BLEND];
			BlendPose base = from == MixFrom.setup ? setup : pose;
			BlendMode mode = BlendMode.values[blend & 31];
			float amount = amount(time, frame), baseAmount = base.blendAmount;
			if (mode == base.blendMode) amount = baseAmount + (amount - baseAmount) * alpha;
			if (mixOut) {
				pose.blendAmount = mode == base.blendMode ? amount : baseAmount;
				pose.blendMode = base.blendMode;
				pose.blendFallback = base.blendFallback;
				pose.blendSpill = base.blendSpill;
			} else {
				pose.blendAmount = amount;
				pose.blendMode = mode;
				pose.blendFallback = BlendMode.values[blend >> 5 & 31];
				pose.blendSpill = (blend & 1024) != 0;
			}
			return frame;
		}
	}

	/** Changes {@link SlotPose#getBlendMode()}, {@link SlotPose#getBlendFallback()}, {@link SlotPose#getBlendSpill()}, and
	 * {@link SlotPose#getBlendAmount()}. */
	static public class SlotBlendTimeline extends BlendTimeline implements SlotTimeline {
		final int slotIndex;

		public SlotBlendTimeline (int frameCount, int bezierCount, int slotIndex) {
			super(frameCount, bezierCount, (long)Property.slotBlend.ordinal() << 58 | slotIndex);
			this.slotIndex = slotIndex;
		}

		public int getSlotIndex () {
			return slotIndex;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			Slot slot = skeleton.slots.items[slotIndex];
			if (!slot.bone.active) return lastFrame;
			return apply(constrained ? slot.constrain(skeleton) : slot.pose, slot.data.setupPose, time, alpha, from, mixOut,
				lastFrame);
		}
	}

	/** Changes {@link GroupPose#getBlendMode()}, {@link GroupPose#getBlendFallback()}, {@link GroupPose#getBlendSpill()}, and
	 * {@link GroupPose#getBlendAmount()}. */
	static public class GroupBlendTimeline extends BlendTimeline implements GroupTimeline {
		final int groupIndex;

		public GroupBlendTimeline (int frameCount, int bezierCount, int groupIndex) {
			super(frameCount, bezierCount, (long)Property.groupBlend.ordinal() << 58 | groupIndex);
			this.groupIndex = groupIndex;
		}

		public int getGroupIndex () {
			return groupIndex;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			Group group = skeleton.groups.items[groupIndex];
			return apply(constrained ? group.constrain(skeleton) : group.pose, group.data.setupPose, time, alpha, from, mixOut,
				lastFrame);
		}
	}

	/** The base class for timelines that change a light {@link Color}, alpha, and the RGB of a dark {@link Color} for tint
	 * black. */
	static abstract public class RGBA2Timeline extends CurveTimeline {
		static public final int ENTRIES = 8;
		static private final int R = 1, G = 2, B = 3, A = 4, R2 = 5, G2 = 6, B2 = 7;

		public RGBA2Timeline (int frameCount, int bezierCount, long... propertyIds) {
			super(frameCount, bezierCount, propertyIds);
		}

		public int getFrameEntries () {
			return ENTRIES;
		}

		/** Sets the time, light color, and dark color for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param time The frame time in seconds. */
		public void setFrame (int frame, float time, float r, float g, float b, float a, float r2, float g2, float b2) {
			frame <<= 3;
			frames[frame] = time;
			frames[frame + R] = r;
			frames[frame + G] = g;
			frames[frame + B] = b;
			frames[frame + A] = a;
			frames[frame + R2] = r2;
			frames[frame + G2] = g2;
			frames[frame + B2] = b2;
		}

		int apply (Color light, Color dark, Color setupLight, Color setupDark, float time, float alpha, MixFrom from,
			int lastFrame) {
			float r2, g2, b2;
			float[] frames = this.frames;
			if (time < frames[0]) {
				switch (from) {
				case setup -> {
					light.set(setupLight);
					dark.r = setupDark.r;
					dark.g = setupDark.g;
					dark.b = setupDark.b;
				}
				case first -> {
					light.add((setupLight.r - light.r) * alpha, (setupLight.g - light.g) * alpha, (setupLight.b - light.b) * alpha,
						(setupLight.a - light.a) * alpha);
					dark.r += (setupDark.r - dark.r) * alpha;
					dark.g += (setupDark.g - dark.g) * alpha;
					dark.b += (setupDark.b - dark.b) * alpha;
				}
				}
				return lastFrame;
			}

			float r, g, b, a;
			int i = search(frames, time, ENTRIES, lastFrame), curveType = (int)curves[i >> 3];
			switch (curveType) {
			case LINEAR -> {
				float before = frames[i];
				r = frames[i + R];
				g = frames[i + G];
				b = frames[i + B];
				a = frames[i + A];
				r2 = frames[i + R2];
				g2 = frames[i + G2];
				b2 = frames[i + B2];
				float t = (time - before) / (frames[i + ENTRIES] - before);
				r += (frames[i + ENTRIES + R] - r) * t;
				g += (frames[i + ENTRIES + G] - g) * t;
				b += (frames[i + ENTRIES + B] - b) * t;
				a += (frames[i + ENTRIES + A] - a) * t;
				r2 += (frames[i + ENTRIES + R2] - r2) * t;
				g2 += (frames[i + ENTRIES + G2] - g2) * t;
				b2 += (frames[i + ENTRIES + B2] - b2) * t;
			}
			case STEPPED -> {
				r = frames[i + R];
				g = frames[i + G];
				b = frames[i + B];
				a = frames[i + A];
				r2 = frames[i + R2];
				g2 = frames[i + G2];
				b2 = frames[i + B2];
			}
			default -> {
				r = getBezierValue(time, i, R, curveType - BEZIER);
				g = getBezierValue(time, i, G, curveType + BEZIER_SIZE - BEZIER);
				b = getBezierValue(time, i, B, curveType + BEZIER_SIZE * 2 - BEZIER);
				a = getBezierValue(time, i, A, curveType + BEZIER_SIZE * 3 - BEZIER);
				r2 = getBezierValue(time, i, R2, curveType + BEZIER_SIZE * 4 - BEZIER);
				g2 = getBezierValue(time, i, G2, curveType + BEZIER_SIZE * 5 - BEZIER);
				b2 = getBezierValue(time, i, B2, curveType + BEZIER_SIZE * 6 - BEZIER);
			}
			}

			if (alpha == 1)
				light.set(r, g, b, a);
			else if (from == MixFrom.setup) {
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

	/** Changes {@link SlotPose#color} and {@link SlotPose#darkColor} for tint black. */
	static public class SlotRGBA2Timeline extends RGBA2Timeline implements SlotTimeline {
		final int slotIndex;

		public SlotRGBA2Timeline (int frameCount, int bezierCount, int slotIndex) {
			super(frameCount, bezierCount, //
				(long)Property.rgb.ordinal() << 58 | slotIndex, //
				(long)Property.alpha.ordinal() << 58 | slotIndex, //
				(long)Property.rgb2.ordinal() << 58 | slotIndex);
			this.slotIndex = slotIndex;
		}

		public int getSlotIndex () {
			return slotIndex;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			Slot slot = skeleton.slots.items[slotIndex];
			if (!slot.bone.active) return lastFrame;
			SlotPose pose = constrained ? slot.constrain(skeleton) : slot.pose, setup = slot.data.setupPose;
			return apply(pose.color, pose.darkColor, setup.color, setup.darkColor, time, alpha, from, lastFrame);
		}
	}

	/** Changes {@link GroupPose#color} and {@link GroupPose#darkColor} for tint black. */
	static public class GroupRGBA2Timeline extends RGBA2Timeline implements GroupTimeline {
		final int groupIndex;

		public GroupRGBA2Timeline (int frameCount, int bezierCount, int groupIndex) {
			super(frameCount, bezierCount, //
				(long)Property.groupRgb.ordinal() << 58 | groupIndex, //
				(long)Property.groupAlpha.ordinal() << 58 | groupIndex, //
				(long)Property.groupRgb2.ordinal() << 58 | groupIndex);
			this.groupIndex = groupIndex;
		}

		public int getGroupIndex () {
			return groupIndex;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			Group group = skeleton.groups.items[groupIndex];
			GroupPose pose = constrained ? group.constrain(skeleton) : group.pose, setup = group.data.setupPose;
			return apply(pose.color, pose.darkColor, setup.color, setup.darkColor, time, alpha, from, lastFrame);
		}
	}

	/** The base class for timelines that change the RGB of a light {@link Color} and a dark {@link Color} for tint black. */
	static abstract public class RGB2Timeline extends CurveTimeline {
		static public final int ENTRIES = 7;
		static private final int R = 1, G = 2, B = 3, R2 = 4, G2 = 5, B2 = 6;

		public RGB2Timeline (int frameCount, int bezierCount, long... propertyIds) {
			super(frameCount, bezierCount, propertyIds);
		}

		public int getFrameEntries () {
			return ENTRIES;
		}

		/** Sets the time, light color, and dark color for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param time The frame time in seconds. */
		public void setFrame (int frame, float time, float r, float g, float b, float r2, float g2, float b2) {
			frame *= ENTRIES;
			frames[frame] = time;
			frames[frame + R] = r;
			frames[frame + G] = g;
			frames[frame + B] = b;
			frames[frame + R2] = r2;
			frames[frame + G2] = g2;
			frames[frame + B2] = b2;
		}

		int apply (Color light, Color dark, Color setupLight, Color setupDark, float time, float alpha, MixFrom from,
			int lastFrame) {
			float r, g, b, r2, g2, b2;
			float[] frames = this.frames;
			if (time < frames[0]) {
				switch (from) {
				case setup -> {
					light.r = setupLight.r;
					light.g = setupLight.g;
					light.b = setupLight.b;
					dark.r = setupDark.r;
					dark.g = setupDark.g;
					dark.b = setupDark.b;
				}
				case first -> {
					light.r += (setupLight.r - light.r) * alpha;
					light.g += (setupLight.g - light.g) * alpha;
					light.b += (setupLight.b - light.b) * alpha;
					dark.r += (setupDark.r - dark.r) * alpha;
					dark.g += (setupDark.g - dark.g) * alpha;
					dark.b += (setupDark.b - dark.b) * alpha;
				}
				}
				return lastFrame;
			}

			int i = search(frames, time, ENTRIES, lastFrame), curveType = (int)curves[i / ENTRIES];
			switch (curveType) {
			case LINEAR -> {
				float before = frames[i];
				r = frames[i + R];
				g = frames[i + G];
				b = frames[i + B];
				r2 = frames[i + R2];
				g2 = frames[i + G2];
				b2 = frames[i + B2];
				float t = (time - before) / (frames[i + ENTRIES] - before);
				r += (frames[i + ENTRIES + R] - r) * t;
				g += (frames[i + ENTRIES + G] - g) * t;
				b += (frames[i + ENTRIES + B] - b) * t;
				r2 += (frames[i + ENTRIES + R2] - r2) * t;
				g2 += (frames[i + ENTRIES + G2] - g2) * t;
				b2 += (frames[i + ENTRIES + B2] - b2) * t;
			}
			case STEPPED -> {
				r = frames[i + R];
				g = frames[i + G];
				b = frames[i + B];
				r2 = frames[i + R2];
				g2 = frames[i + G2];
				b2 = frames[i + B2];
			}
			default -> {
				r = getBezierValue(time, i, R, curveType - BEZIER);
				g = getBezierValue(time, i, G, curveType + BEZIER_SIZE - BEZIER);
				b = getBezierValue(time, i, B, curveType + BEZIER_SIZE * 2 - BEZIER);
				r2 = getBezierValue(time, i, R2, curveType + BEZIER_SIZE * 3 - BEZIER);
				g2 = getBezierValue(time, i, G2, curveType + BEZIER_SIZE * 4 - BEZIER);
				b2 = getBezierValue(time, i, B2, curveType + BEZIER_SIZE * 5 - BEZIER);
			}
			}

			if (alpha != 1) {
				if (from == MixFrom.setup) {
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

	/** Changes RGB for a slot's {@link SlotPose#color} and {@link SlotPose#darkColor} for tint black. */
	static public class SlotRGB2Timeline extends RGB2Timeline implements SlotTimeline {
		final int slotIndex;

		public SlotRGB2Timeline (int frameCount, int bezierCount, int slotIndex) {
			super(frameCount, bezierCount, //
				(long)Property.rgb.ordinal() << 58 | slotIndex, //
				(long)Property.rgb2.ordinal() << 58 | slotIndex);
			this.slotIndex = slotIndex;
		}

		public int getSlotIndex () {
			return slotIndex;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			Slot slot = skeleton.slots.items[slotIndex];
			if (!slot.bone.active) return lastFrame;
			SlotPose pose = constrained ? slot.constrain(skeleton) : slot.pose, setup = slot.data.setupPose;
			return apply(pose.color, pose.darkColor, setup.color, setup.darkColor, time, alpha, from, lastFrame);
		}
	}

	/** Changes RGB for a group's {@link GroupPose#color} and {@link GroupPose#darkColor} for tint black. */
	static public class GroupRGB2Timeline extends RGB2Timeline implements GroupTimeline {
		final int groupIndex;

		public GroupRGB2Timeline (int frameCount, int bezierCount, int groupIndex) {
			super(frameCount, bezierCount, //
				(long)Property.groupRgb.ordinal() << 58 | groupIndex, //
				(long)Property.groupRgb2.ordinal() << 58 | groupIndex);
			this.groupIndex = groupIndex;
		}

		public int getGroupIndex () {
			return groupIndex;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			Group group = skeleton.groups.items[groupIndex];
			GroupPose pose = constrained ? group.constrain(skeleton) : group.pose, setup = group.data.setupPose;
			return apply(pose.color, pose.darkColor, setup.color, setup.darkColor, time, alpha, from, lastFrame);
		}
	}

	/** Changes {@link GroupPose#getClipThreshold()} and {@link GroupPose#getClipSoftness()}. Not additive. */
	static public class GroupClipTimeline extends CurveTimeline implements GroupTimeline {
		static public final int ENTRIES = 3;
		static private final int THRESHOLD = 1, SOFTNESS = 2;

		final int groupIndex;

		public GroupClipTimeline (int frameCount, int bezierCount, int groupIndex) {
			super(frameCount, bezierCount, (long)Property.groupClip.ordinal() << 58 | groupIndex);
			this.groupIndex = groupIndex;
		}

		public int getFrameEntries () {
			return ENTRIES;
		}

		public int getGroupIndex () {
			return groupIndex;
		}

		/** Sets the time, threshold, and softness for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param time The frame time in seconds. */
		public void setFrame (int frame, float time, float threshold, float softness) {
			frame *= ENTRIES;
			frames[frame] = time;
			frames[frame + THRESHOLD] = threshold;
			frames[frame + SOFTNESS] = softness;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			Group group = skeleton.groups.items[groupIndex];
			GroupPose pose = constrained ? group.constrain(skeleton) : group.pose, setup = group.data.setupPose;

			float[] frames = this.frames;
			if (time < frames[0]) {
				switch (from) {
				case setup -> {
					pose.clipThreshold = setup.clipThreshold;
					pose.clipSoftness = setup.clipSoftness;
				}
				case first -> {
					pose.clipThreshold += (setup.clipThreshold - pose.clipThreshold) * alpha;
					pose.clipSoftness += (setup.clipSoftness - pose.clipSoftness) * alpha;
				}
				}
				return lastFrame;
			}

			float threshold, softness;
			int i = search(frames, time, ENTRIES, lastFrame), curveType = (int)curves[i / ENTRIES];
			switch (curveType) {
			case LINEAR -> {
				float before = frames[i];
				threshold = frames[i + THRESHOLD];
				softness = frames[i + SOFTNESS];
				float t = (time - before) / (frames[i + ENTRIES] - before);
				threshold += (frames[i + ENTRIES + THRESHOLD] - threshold) * t;
				softness += (frames[i + ENTRIES + SOFTNESS] - softness) * t;
			}
			case STEPPED -> {
				threshold = frames[i + THRESHOLD];
				softness = frames[i + SOFTNESS];
			}
			default -> {
				threshold = getBezierValue(time, i, THRESHOLD, curveType - BEZIER);
				softness = getBezierValue(time, i, SOFTNESS, curveType + BEZIER_SIZE - BEZIER);
			}
			}

			GroupPose base = from == MixFrom.setup ? setup : pose;
			pose.clipThreshold = base.clipThreshold + (threshold - base.clipThreshold) * alpha;
			pose.clipSoftness = base.clipSoftness + (softness - base.clipSoftness) * alpha;
			return i;
		}
	}

	/** Changes {@link SlotPose#attachment}. */
	static public class AttachmentTimeline extends Timeline implements SlotTimeline {
		final int slotIndex;
		final String[] attachmentNames;

		public AttachmentTimeline (int frameCount, int slotIndex) {
			super(frameCount, (long)Property.attachment.ordinal() << 58 | slotIndex);
			this.slotIndex = slotIndex;
			attachmentNames = new String[frameCount];
			instant = true;
		}

		public int getFrameCount () {
			return frames.length;
		}

		public int getSlotIndex () {
			return slotIndex;
		}

		/** The attachment name for each frame. May contain null values to clear the attachment. */
		public String[] getAttachmentNames () {
			return attachmentNames;
		}

		/** Sets the time and attachment name for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param time The frame time in seconds. */
		public void setFrame (int frame, float time, @Null String attachmentName) {
			frames[frame] = time;
			attachmentNames[frame] = attachmentName;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			boolean before = mixOut || time < frames[0];
			if (before && from == MixFrom.current) return lastFrame;
			Slot slot = skeleton.slots.items[slotIndex];
			if (!slot.bone.active) return lastFrame;

			String name;
			int frame = lastFrame;
			if (before)
				name = slot.data.attachmentName;
			else {
				frame = search(frames, time, lastFrame);
				name = attachmentNames[frame];
			}
			Attachment attachment = name == null ? null : skeleton.getAttachment(slotIndex, name);
			if (!constrained)
				slot.pose.setAttachment(attachment);
			else if (slot.appliedPose.attachment != attachment) //
				slot.constrain(skeleton).setAttachment(attachment);
			return frame;
		}
	}

	/** Changes {@link SlotPose#deform} to deform a {@link VertexAttachment}. */
	static public class DeformTimeline extends PercentTimeline implements SlotTimeline {
		final int slotIndex;
		final VertexAttachment attachment;
		private final float[][] vertices;

		public DeformTimeline (int frameCount, int bezierCount, int slotIndex, VertexAttachment attachment) {
			super(frameCount, bezierCount, propertyId(Property.deform, attachment.getId(), slotIndex, 0));
			this.slotIndex = slotIndex;
			this.attachment = attachment;
			vertices = new float[frameCount][];
			additive = true;
		}

		public int getFrameCount () {
			return frames.length;
		}

		public int getSlotIndex () {
			return slotIndex;
		}

		/** The attachment that will be deformed.
		 * <p>
		 * See {@link VertexAttachment#getTimelineAttachment()}. */
		public VertexAttachment getAttachment () {
			return attachment;
		}

		/** The vertices for each frame. */
		public float[][] getVertices () {
			return vertices;
		}

		/** Sets the time and vertices for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param time The frame time in seconds.
		 * @param vertices Absolute vertex positions and deform offsets, {@link VertexAttachment#getDeformLength()} values. */
		public void setFrame (int frame, float time, float[] vertices) {
			frames[frame] = time;
			this.vertices[frame] = vertices;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			Slot[] slots = skeleton.slots.items;
			if (!attachment.isTimelineActive(slots, slotIndex, constrained)) return lastFrame;
			int[] timelineSlots = attachment.getTimelineSlots();

			float[] frames = this.frames;
			if (time < frames[0]) {
				applyBeforeFirst(slots[slotIndex], constrained, alpha, from);
				for (int s : timelineSlots)
					applyBeforeFirst(slots[s], constrained, alpha, from);
				return lastFrame;
			}

			float[] v1, v2;
			float percent;
			int frame = frames.length - 1;
			if (time >= frames[frame]) {
				percent = 0;
				v1 = vertices[frame];
				v2 = null;
			} else {
				frame = search(frames, time, lastFrame);
				percent = getCurvePercent(time, frame);
				v1 = vertices[frame];
				v2 = vertices[frame + 1];
			}

			int vertexCount = vertices[0].length;
			applyToSlot(slots[slotIndex], constrained, v1, v2, percent, vertexCount, alpha, from, add);
			for (int s : timelineSlots)
				applyToSlot(slots[s], constrained, v1, v2, percent, vertexCount, alpha, from, add);
			return frame;
		}

		private void applyBeforeFirst (Slot slot, boolean constrained, float alpha, MixFrom from) {
			SlotPose pose = timelinePose(slot, attachment, constrained);
			if (pose == null) return;
			if (pose.deform.size == 0) from = MixFrom.setup;
			switch (from) {
			case setup -> pose.writableDeform(false).clear();
			case first -> {
				if (alpha == 1) {
					pose.writableDeform(false).clear();
					return;
				}
				int vertexCount = vertices[0].length;
				float[] deform = pose.writableDeform(true).setSize(vertexCount);
				var vertexAttachment = (VertexAttachment)pose.attachment;
				int split = vertexAttachment.getUnweightedVertexCount();
				float[] setupVertices = vertexAttachment.getVertices();
				for (int i = 0; i < split; i++)
					deform[i] += (setupVertices[i] - deform[i]) * alpha;
				alpha = 1 - alpha;
				for (int i = split; i < vertexCount; i++)
					deform[i] *= alpha;
			}
			}
		}

		private void applyToSlot (Slot slot, boolean constrained, float[] v1, @Null float[] v2, float percent, int vertexCount,
			float alpha, MixFrom from, boolean add) {
			SlotPose pose = timelinePose(slot, attachment, constrained);
			if (pose == null) return;
			var vertexAttachment = (VertexAttachment)pose.attachment;
			if (pose.deform.size == 0) from = MixFrom.setup;
			boolean fromSetup = from == MixFrom.setup;
			float[] deform = pose.writableDeform(!fromSetup && (add || alpha != 1)).setSize(vertexCount);
			int split = vertexAttachment.getUnweightedVertexCount();

			if (v2 == null) { // Time is after last frame.
				if (alpha == 1) {
					if (add && !fromSetup) { // No alpha.
						float[] setupVertices = vertexAttachment.getVertices();
						for (int i = 0; i < split; i++)
							deform[i] += v1[i] - setupVertices[i];
						for (int i = split; i < vertexCount; i++)
							deform[i] += v1[i];
					} else // Positions or offsets, no alpha.
						System.arraycopy(v1, 0, deform, 0, vertexCount);
				} else if (fromSetup) { // With alpha.
					float[] setupVertices = vertexAttachment.getVertices();
					for (int i = 0; i < split; i++) {
						float setup = setupVertices[i];
						deform[i] = setup + (v1[i] - setup) * alpha;
					}
					for (int i = split; i < vertexCount; i++)
						deform[i] = v1[i] * alpha;
				} else if (add) { // With alpha.
					float[] setupVertices = vertexAttachment.getVertices();
					for (int i = 0; i < split; i++)
						deform[i] += (v1[i] - setupVertices[i]) * alpha;
					for (int i = split; i < vertexCount; i++)
						deform[i] += v1[i] * alpha;
				} else { // Positions or offsets, with alpha.
					for (int i = 0; i < vertexCount; i++)
						deform[i] += (v1[i] - deform[i]) * alpha;
				}
			} else { // Between frames.
				if (alpha == 1) {
					if (add && !fromSetup) { // No alpha.
						float[] setupVertices = vertexAttachment.getVertices();
						for (int i = 0; i < split; i++) {
							float prev = v1[i];
							deform[i] += prev + (v2[i] - prev) * percent - setupVertices[i];
						}
						for (int i = split; i < vertexCount; i++) {
							float prev = v1[i];
							deform[i] += prev + (v2[i] - prev) * percent;
						}
					} else if (percent == 0)
						System.arraycopy(v1, 0, deform, 0, vertexCount);
					else { // Positions or offsets, no alpha.
						for (int i = 0; i < vertexCount; i++) {
							float prev = v1[i];
							deform[i] = prev + (v2[i] - prev) * percent;
						}
					}
				} else if (fromSetup) { // With alpha.
					float[] setupVertices = vertexAttachment.getVertices();
					for (int i = 0; i < split; i++) {
						float prev = v1[i], setup = setupVertices[i];
						deform[i] = setup + (prev + (v2[i] - prev) * percent - setup) * alpha;
					}
					for (int i = split; i < vertexCount; i++) {
						float prev = v1[i];
						deform[i] = (prev + (v2[i] - prev) * percent) * alpha;
					}
				} else if (add) { // With alpha.
					float[] setupVertices = vertexAttachment.getVertices();
					for (int i = 0; i < split; i++) {
						float prev = v1[i];
						deform[i] += (prev + (v2[i] - prev) * percent - setupVertices[i]) * alpha;
					}
					for (int i = split; i < vertexCount; i++) {
						float prev = v1[i];
						deform[i] += (prev + (v2[i] - prev) * percent) * alpha;
					}
				} else { // Positions or offsets, with alpha.
					for (int i = 0; i < vertexCount; i++) {
						float prev = v1[i];
						deform[i] += (prev + (v2[i] - prev) * percent - deform[i]) * alpha;
					}
				}
			}
		}
	}

	static private long propertyId (Property property, int attachmentId, int slotIndex, int blockIndex) {
		return (long)property.ordinal() << 58 | (attachmentId & 0x7FFFFFL) << 35 | (long)slotIndex << 15 | blockIndex;
	}

	/** The setup block of the pose's attachment, which may be a linked shape of the timeline's. */
	static private float[] setup (SlotPose pose) {
		return pose.attachment.getSetupBlock();
	}

	static private @Null SlotPose timelinePose (Slot slot, Attachment attachment, boolean constrained) {
		if (!slot.bone.active) return null;
		SlotPose pose = constrained ? slot.appliedPose : slot.pose;
		Attachment current = pose.attachment;
		if (current == null || current.getTimelineAttachment() != attachment) return null;
		return constrained ? slot.constrain(slot.skeleton) : pose;
	}

	/** An interface for timelines that change a property in the {@link SlotPose#getBlock() block} of a slot's
	 * {@link ShapeAttachment}, and of the attachment's {@link VertexAttachment#getTimelineSlots() timeline slots}. Not
	 * additive. */
	static public interface StyleTimeline extends SlotTimeline {
		public ShapeAttachment getAttachment ();

		public int getBlockIndex ();
	}

	/** Changes a float property in the {@link SlotPose#getBlock() block} of a slot's {@link ShapeAttachment}. */
	static public class StyleTimeline1 extends CurveTimeline1 implements StyleTimeline {
		final int slotIndex, blockIndex;
		final ShapeAttachment attachment;

		public StyleTimeline1 (int frameCount, int bezierCount, int slotIndex, ShapeAttachment attachment, int blockIndex) {
			super(frameCount, bezierCount, propertyId(Property.style, attachment.getId(), slotIndex, blockIndex));
			this.slotIndex = slotIndex;
			this.attachment = attachment;
			this.blockIndex = blockIndex;
		}

		public int getSlotIndex () {
			return slotIndex;
		}

		public ShapeAttachment getAttachment () {
			return attachment;
		}

		public int getBlockIndex () {
			return blockIndex;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			Slot[] slots = skeleton.slots.items;
			int frame = apply(slots[slotIndex], time, alpha, from, constrained, lastFrame);
			for (int s : attachment.getTimelineSlots()) {
				int f = apply(slots[s], time, alpha, from, constrained, lastFrame);
				if (f != lastFrame) frame = f;
			}
			return frame;
		}

		private int apply (Slot slot, float time, float alpha, MixFrom from, boolean constrained, int lastFrame) {
			if (time < frames[0] && from == MixFrom.current) return lastFrame;
			SlotPose pose = timelinePose(slot, attachment, constrained);
			if (pose == null) return lastFrame;
			float[] block = pose.writableBlock();
			int frame = frame(time, lastFrame);
			block[blockIndex] = getAbsoluteValue(time, frame, alpha, from, false, block[blockIndex], setup(pose)[blockIndex]);
			return frame < 0 ? lastFrame : frame;
		}
	}

	/** Changes an RGBA color property in the {@link SlotPose#getBlock() block} of a slot's {@link ShapeAttachment}. */
	static public class StyleColorTimeline extends CurveTimeline implements StyleTimeline {
		static public final int ENTRIES = 5;
		static private final int R = 1, G = 2, B = 3, A = 4;

		final int slotIndex, blockIndex;
		final ShapeAttachment attachment;

		/** @param blockIndex The color's index in the block. */
		public StyleColorTimeline (int frameCount, int bezierCount, int slotIndex, ShapeAttachment attachment, int blockIndex) {
			super(frameCount, bezierCount, propertyId(Property.style, attachment.getId(), slotIndex, blockIndex));
			this.slotIndex = slotIndex;
			this.attachment = attachment;
			this.blockIndex = blockIndex;
		}

		public int getFrameEntries () {
			return ENTRIES;
		}

		public int getSlotIndex () {
			return slotIndex;
		}

		public ShapeAttachment getAttachment () {
			return attachment;
		}

		public int getBlockIndex () {
			return blockIndex;
		}

		/** Sets the time and color for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param time The frame time in seconds. */
		public void setFrame (int frame, float time, float r, float g, float b, float a) {
			frame *= ENTRIES;
			frames[frame] = time;
			frames[frame + R] = r;
			frames[frame + G] = g;
			frames[frame + B] = b;
			frames[frame + A] = a;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			Slot[] slots = skeleton.slots.items;
			int frame = apply(slots[slotIndex], time, alpha, from, constrained, lastFrame);
			for (int s : attachment.getTimelineSlots()) {
				int f = apply(slots[s], time, alpha, from, constrained, lastFrame);
				if (f != lastFrame) frame = f;
			}
			return frame;
		}

		private int apply (Slot slot, float time, float alpha, MixFrom from, boolean constrained, int lastFrame) {
			if (time < frames[0] && from == MixFrom.current) return lastFrame;
			SlotPose pose = timelinePose(slot, attachment, constrained);
			if (pose == null) return lastFrame;
			float[] setup = setup(pose);
			float[] block = pose.writableBlock();
			int bi = blockIndex;

			float[] frames = this.frames;
			if (time < frames[0]) {
				switch (from) {
				case setup -> {
					block[bi] = setup[bi];
					block[bi + 1] = setup[bi + 1];
					block[bi + 2] = setup[bi + 2];
					block[bi + 3] = setup[bi + 3];
				}
				case first -> {
					block[bi] += (setup[bi] - block[bi]) * alpha;
					block[bi + 1] += (setup[bi + 1] - block[bi + 1]) * alpha;
					block[bi + 2] += (setup[bi + 2] - block[bi + 2]) * alpha;
					block[bi + 3] += (setup[bi + 3] - block[bi + 3]) * alpha;
				}
				}
				return lastFrame;
			}

			float r, g, b, a;
			int i = search(frames, time, ENTRIES, lastFrame), curveType = (int)curves[i / ENTRIES];
			switch (curveType) {
			case LINEAR -> {
				float before = frames[i];
				r = frames[i + R];
				g = frames[i + G];
				b = frames[i + B];
				a = frames[i + A];
				float t = (time - before) / (frames[i + ENTRIES] - before);
				r += (frames[i + ENTRIES + R] - r) * t;
				g += (frames[i + ENTRIES + G] - g) * t;
				b += (frames[i + ENTRIES + B] - b) * t;
				a += (frames[i + ENTRIES + A] - a) * t;
			}
			case STEPPED -> {
				r = frames[i + R];
				g = frames[i + G];
				b = frames[i + B];
				a = frames[i + A];
			}
			default -> {
				r = getBezierValue(time, i, R, curveType - BEZIER);
				g = getBezierValue(time, i, G, curveType + BEZIER_SIZE - BEZIER);
				b = getBezierValue(time, i, B, curveType + BEZIER_SIZE * 2 - BEZIER);
				a = getBezierValue(time, i, A, curveType + BEZIER_SIZE * 3 - BEZIER);
			}
			}

			if (alpha != 1) {
				if (from == MixFrom.setup) {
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

	/** Changes consecutive float properties in the {@link SlotPose#getBlock() block} of a slot's {@link ShapeAttachment}, such as
	 * a gradient's stops or a dash pattern. */
	static public class StyleArrayTimeline extends PercentTimeline implements StyleTimeline {
		final int slotIndex, blockIndex, count;
		final ShapeAttachment attachment;
		private final float[][] values;

		/** @param blockIndex The index in the block of the first property.
		 * @param count The number of consecutive properties. */
		public StyleArrayTimeline (int frameCount, int bezierCount, int slotIndex, ShapeAttachment attachment, int blockIndex,
			int count) {
			super(frameCount, bezierCount, propertyId(Property.style, attachment.getId(), slotIndex, blockIndex));
			this.slotIndex = slotIndex;
			this.attachment = attachment;
			this.blockIndex = blockIndex;
			this.count = count;
			values = new float[frameCount][];
		}

		public int getSlotIndex () {
			return slotIndex;
		}

		public ShapeAttachment getAttachment () {
			return attachment;
		}

		public int getBlockIndex () {
			return blockIndex;
		}

		/** The number of properties the timeline changes. */
		public int getCount () {
			return count;
		}

		/** The property values for each frame. */
		public float[][] getValues () {
			return values;
		}

		/** Sets the time and values for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param time The frame time in seconds.
		 * @param values The values, {@link #getCount()} of them. The array is stored, not copied. */
		public void setFrame (int frame, float time, float[] values) {
			frames[frame] = time;
			this.values[frame] = values;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			Slot[] slots = skeleton.slots.items;
			int frame = apply(slots[slotIndex], time, alpha, from, constrained, lastFrame);
			for (int s : attachment.getTimelineSlots()) {
				int f = apply(slots[s], time, alpha, from, constrained, lastFrame);
				if (f != lastFrame) frame = f;
			}
			return frame;
		}

		private int apply (Slot slot, float time, float alpha, MixFrom from, boolean constrained, int lastFrame) {
			if (time < frames[0] && from == MixFrom.current) return lastFrame;
			SlotPose pose = timelinePose(slot, attachment, constrained);
			if (pose == null) return lastFrame;
			float[] setup = setup(pose);
			float[] block = pose.writableBlock();
			int i = blockIndex, count = this.count;

			float[] frames = this.frames;
			if (time < frames[0]) {
				switch (from) {
				case setup -> System.arraycopy(setup, i, block, i, count);
				case first -> {
					for (int v = 0; v < count; v++)
						block[i + v] += (setup[i + v] - block[i + v]) * alpha;
				}
				}
				return lastFrame;
			}

			float[] v1, v2;
			float percent;
			int frame = frames.length - 1;
			if (time >= frames[frame]) { // Time is after last frame.
				percent = 0;
				v1 = values[frame];
				v2 = v1;
			} else {
				frame = search(frames, time, lastFrame);
				percent = getCurvePercent(time, frame);
				v1 = values[frame];
				v2 = values[frame + 1];
			}

			if (alpha == 1) {
				if (percent == 0)
					System.arraycopy(v1, 0, block, i, count);
				else {
					for (int v = 0; v < count; v++) {
						float value = v1[v];
						block[i + v] = value + (v2[v] - value) * percent;
					}
				}
			} else {
				float[] baseValues = from == MixFrom.setup ? setup : block;
				for (int v = 0; v < count; v++) {
					float value = v1[v], b = baseValues[i + v];
					block[i + v] = b + (value + (v2[v] - value) * percent - b) * alpha;
				}
			}
			return frame;
		}
	}

	/** Changes a boolean property in the {@link SlotPose#getBlock() block} of a slot's {@link ShapeAttachment}, such as a style's
	 * visibility. */
	static public class StyleBoolTimeline extends Timeline implements StyleTimeline {
		static public final int ENTRIES = 2;
		static private final int VALUE = 1;

		final int slotIndex, blockIndex;
		final ShapeAttachment attachment;

		public StyleBoolTimeline (int frameCount, int slotIndex, ShapeAttachment attachment, int blockIndex) {
			super(frameCount, propertyId(Property.style, attachment.getId(), slotIndex, blockIndex));
			this.slotIndex = slotIndex;
			this.attachment = attachment;
			this.blockIndex = blockIndex;
			instant = true;
		}

		public int getFrameEntries () {
			return ENTRIES;
		}

		public int getSlotIndex () {
			return slotIndex;
		}

		public ShapeAttachment getAttachment () {
			return attachment;
		}

		public int getBlockIndex () {
			return blockIndex;
		}

		/** Sets the time and value for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param time The frame time in seconds. */
		public void setFrame (int frame, float time, boolean value) {
			frame *= ENTRIES;
			frames[frame] = time;
			frames[frame + VALUE] = value ? 1 : 0;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			Slot[] slots = skeleton.slots.items;
			int frame = apply(slots[slotIndex], time, from, mixOut, constrained, lastFrame);
			for (int s : attachment.getTimelineSlots()) {
				int f = apply(slots[s], time, from, mixOut, constrained, lastFrame);
				if (f != lastFrame) frame = f;
			}
			return frame;
		}

		private int apply (Slot slot, float time, MixFrom from, boolean mixOut, boolean constrained, int lastFrame) {
			boolean before = mixOut || time < frames[0];
			if (before && from == MixFrom.current) return lastFrame;
			SlotPose pose = timelinePose(slot, attachment, constrained);
			if (pose == null) return lastFrame;
			if (before) {
				pose.writableBlock()[blockIndex] = setup(pose)[blockIndex];
				return lastFrame;
			}
			int i = search(frames, time, ENTRIES, lastFrame);
			pose.writableBlock()[blockIndex] = frames[i + VALUE];
			return i;
		}
	}

	/** Changes the frame index ({@link Style#getBlockTexture()} + {@link Style#TEXTURE_SEQUENCE}) for a texture
	 * {@link Paint#getSequence()} in the {@link SlotPose#getBlock() block} of a slot's {@link ShapeAttachment}. */
	static public class StyleSequenceTimeline extends Timeline implements StyleTimeline {
		static public final int ENTRIES = 3;
		static final int MODE = 1, DELAY = 2;

		final int slotIndex, blockIndex;
		final ShapeAttachment attachment;

		/** @param blockIndex The block index of the sequence frame index. */
		public StyleSequenceTimeline (int frameCount, int slotIndex, ShapeAttachment attachment, int blockIndex) {
			super(frameCount, propertyId(Property.style, attachment.getId(), slotIndex, blockIndex));
			this.slotIndex = slotIndex;
			this.attachment = attachment;
			this.blockIndex = blockIndex;
			instant = true;
		}

		public int getFrameEntries () {
			return ENTRIES;
		}

		public int getSlotIndex () {
			return slotIndex;
		}

		public ShapeAttachment getAttachment () {
			return attachment;
		}

		public int getBlockIndex () {
			return blockIndex;
		}

		/** Sets the time, mode, index, and frame time for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param delay Seconds between frames. */
		public void setFrame (int frame, float time, SequenceMode mode, int index, float delay) {
			frame *= ENTRIES;
			frames[frame] = time;
			frames[frame + MODE] = mode.ordinal() | (index << 4);
			frames[frame + DELAY] = delay;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			Slot[] slots = skeleton.slots.items;
			int frame = apply(slots[slotIndex], time, from, mixOut, constrained, lastFrame);
			for (int s : attachment.getTimelineSlots()) {
				int f = apply(slots[s], time, from, mixOut, constrained, lastFrame);
				if (f != lastFrame) frame = f;
			}
			return frame;
		}

		private int apply (Slot slot, float time, MixFrom from, boolean mixOut, boolean constrained, int lastFrame) {
			float[] frames = this.frames;
			boolean before = mixOut || time < frames[0];
			if (before && from == MixFrom.current) return lastFrame;
			SlotPose pose = timelinePose(slot, attachment, constrained);
			if (pose == null) return lastFrame;
			if (before) {
				pose.writableBlock()[blockIndex] = setup(pose)[blockIndex];
				return lastFrame;
			}

			int i = search(frames, time, ENTRIES, lastFrame);
			int modeAndIndex = (int)frames[i + MODE];
			pose.writableBlock()[blockIndex] = sequence(pose) //
				.indexAt(time, SequenceMode.values[modeAndIndex & 0xf], modeAndIndex >> 4, frames[i], frames[i + DELAY]);
			return i;
		}

		private Sequence sequence (SlotPose pose) {
			Array<Style> styles = ((ShapeAttachment)pose.getAttachment()).getStyles();
			Object[] items = styles.items;
			for (int i = 0, n = styles.size; i < n; i++) {
				int blockTexture = ((Style)items[i]).getBlockTexture();
				if (blockTexture != -1 && blockTexture + Style.TEXTURE_SEQUENCE == blockIndex)
					return ((Style)items[i]).getTexture().getSequence();
			}
			throw new IllegalStateException("No sequence at block index: " + blockIndex);
		}
	}

	/** Changes {@link SlotPose#sequenceIndex} for an attachment's {@link Sequence}. */
	static public class SequenceTimeline extends Timeline implements SlotTimeline {
		static public final int ENTRIES = 3;
		static private final int MODE = 1, DELAY = 2;

		final int slotIndex;
		final Attachment attachment;

		public SequenceTimeline (int frameCount, int slotIndex, Attachment attachment) {
			super(frameCount, propertyId(Property.sequence, ((HasSequence)attachment).getSequence().getId(), slotIndex, 0));
			this.slotIndex = slotIndex;
			this.attachment = attachment;
			instant = true;
		}

		public int getFrameEntries () {
			return ENTRIES;
		}

		public int getSlotIndex () {
			return slotIndex;
		}

		/** The attachment for which {@link SlotPose#sequenceIndex} will be set.
		 * <p>
		 * See {@link VertexAttachment#getTimelineAttachment()}. */
		public Attachment getAttachment () {
			return attachment;
		}

		/** Sets the time, mode, index, and frame time for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param delay Seconds between frames. */
		public void setFrame (int frame, float time, SequenceMode mode, int index, float delay) {
			frame *= ENTRIES;
			frames[frame] = time;
			frames[frame + MODE] = mode.ordinal() | (index << 4);
			frames[frame + DELAY] = delay;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			Slot[] slots = skeleton.slots.items;
			if (!attachment.isTimelineActive(slots, slotIndex, constrained)) return lastFrame;
			int[] timelineSlots = attachment.getTimelineSlots();

			float[] frames = this.frames;
			if (mixOut || time < frames[0]) {
				if (from != MixFrom.current) {
					setupPose(slots[slotIndex], constrained);
					for (int s : timelineSlots)
						setupPose(slots[s], constrained);
				}
				return lastFrame;
			}

			int i = search(frames, time, ENTRIES, lastFrame);
			float before = frames[i];
			int modeAndIndex = (int)frames[i + MODE];
			float delay = frames[i + DELAY];

			applyToSlot(slots[slotIndex], constrained, time, before, modeAndIndex, delay);
			for (int s : timelineSlots)
				applyToSlot(slots[s], constrained, time, before, modeAndIndex, delay);
			return i;
		}

		private void setupPose (Slot slot, boolean constrained) {
			SlotPose pose = timelinePose(slot, attachment, constrained);
			if (pose != null) pose.setSequenceIndex(-1);
		}

		private void applyToSlot (Slot slot, boolean constrained, float time, float before, int modeAndIndex, float delay) {
			SlotPose pose = timelinePose(slot, attachment, constrained);
			if (pose == null) return;
			pose.setSequenceIndex(((HasSequence)pose.attachment).getSequence() //
				.indexAt(time, SequenceMode.values[modeAndIndex & 0xf], modeAndIndex >> 4, before, delay));
		}
	}

	/** Changes the width and height in the {@link SlotPose#getBlock() block} of a slot's {@link ScissorAttachment}. Not
	 * additive. */
	static public class ScissorTimeline extends CurveTimeline implements SlotTimeline {
		static public final int ENTRIES = 3;
		static private final int WIDTH = 1, HEIGHT = 2;

		final int slotIndex;
		final ScissorAttachment attachment;

		public ScissorTimeline (int frameCount, int bezierCount, int slotIndex, ScissorAttachment attachment) {
			super(frameCount, bezierCount, propertyId(Property.scissor, attachment.getId(), slotIndex, 0));
			this.slotIndex = slotIndex;
			this.attachment = attachment;
		}

		public int getFrameEntries () {
			return ENTRIES;
		}

		public int getSlotIndex () {
			return slotIndex;
		}

		public ScissorAttachment getAttachment () {
			return attachment;
		}

		/** Sets the time, width, and height for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param time The frame time in seconds. */
		public void setFrame (int frame, float time, float width, float height) {
			frame *= ENTRIES;
			frames[frame] = time;
			frames[frame + WIDTH] = width;
			frames[frame + HEIGHT] = height;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			Slot[] slots = skeleton.slots.items;
			int frame = apply(slots[slotIndex], time, alpha, from, constrained, lastFrame);
			for (int s : attachment.getTimelineSlots()) {
				int f = apply(slots[s], time, alpha, from, constrained, lastFrame);
				if (f != lastFrame) frame = f;
			}
			return frame;
		}

		private int apply (Slot slot, float time, float alpha, MixFrom from, boolean constrained, int lastFrame) {
			if (time < frames[0] && from == MixFrom.current) return lastFrame;
			SlotPose pose = timelinePose(slot, attachment, constrained);
			if (pose == null) return lastFrame;
			float[] setup = setup(pose);
			float[] block = pose.writableBlock();
			int w = ScissorAttachment.WIDTH, h = ScissorAttachment.HEIGHT;

			float[] frames = this.frames;
			if (time < frames[0]) {
				switch (from) {
				case setup -> {
					block[w] = setup[w];
					block[h] = setup[h];
				}
				case first -> {
					block[w] += (setup[w] - block[w]) * alpha;
					block[h] += (setup[h] - block[h]) * alpha;
				}
				}
				return lastFrame;
			}

			float width, height;
			int i = search(frames, time, ENTRIES, lastFrame), curveType = (int)curves[i / ENTRIES];
			switch (curveType) {
			case LINEAR -> {
				float before = frames[i];
				width = frames[i + WIDTH];
				height = frames[i + HEIGHT];
				float t = (time - before) / (frames[i + ENTRIES] - before);
				width += (frames[i + ENTRIES + WIDTH] - width) * t;
				height += (frames[i + ENTRIES + HEIGHT] - height) * t;
			}
			case STEPPED -> {
				width = frames[i + WIDTH];
				height = frames[i + HEIGHT];
			}
			default -> {
				width = getBezierValue(time, i, WIDTH, curveType - BEZIER);
				height = getBezierValue(time, i, HEIGHT, curveType + BEZIER_SIZE - BEZIER);
			}
			}

			if (alpha != 1) {
				float[] base = from == MixFrom.setup ? setup : block;
				width = base[w] + (width - base[w]) * alpha;
				height = base[h] + (height - base[h]) * alpha;
			}
			block[w] = width;
			block[h] = height;
			return i;
		}
	}

	/** Fires an {@link Event} when specific animation times are reached. */
	static public class EventTimeline extends Timeline {
		static private final long[] IDS = {(long)Property.event.ordinal() << 58};

		private final Event[] events;

		public EventTimeline (int frameCount) {
			super(frameCount, IDS);
			events = new Event[frameCount];
			instant = true;
		}

		public int getFrameCount () {
			return frames.length;
		}

		/** The event for each frame. */
		public Event[] getEvents () {
			return events;
		}

		/** Sets the time and event for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive. */
		public void setFrame (int frame, Event event) {
			frames[frame] = event.time;
			events[frame] = event;
		}

		/** Fires events for frames > {@code lastTime} and <= {@code time}. */
		public int apply (@Null Skeleton skeleton, float lastTime, float time, @Null Array<Event> firedEvents, float alpha,
			MixFrom from, boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (firedEvents == null) return lastFrame;

			float[] frames = this.frames;
			int frameCount = frames.length;

			if (lastTime > time) { // Apply after lastTime for looped animations.
				apply(null, lastTime, Integer.MAX_VALUE, firedEvents, 0, null, false, false, false, lastFrame);
				lastTime = -1f;
			} else if (lastTime >= frames[frameCount - 1]) // Last time is after last frame.
				return lastFrame;
			if (time < frames[0]) return lastFrame;

			int i;
			if (lastTime < frames[0])
				i = 0;
			else {
				i = search(frames, lastTime, lastFrame) + 1;
				float frameTime = frames[i];
				while (i > 0) { // Fire multiple events with the same frame.
					if (frames[i - 1] != frameTime) break;
					i--;
				}
			}
			for (; i < frameCount && time >= frames[i]; i++)
				firedEvents.add(events[i]);
			return i - 1; // time >= frames[0], so at least one frame was passed.
		}
	}

	/** Changes the {@link Skeleton#getDrawOrder()}. */
	static public class DrawOrderTimeline extends Timeline {
		static final long ID = (long)Property.drawOrder.ordinal() << 58;
		static private final long[] IDS = {ID};

		private final int[][] drawOrders;

		public DrawOrderTimeline (int frameCount) {
			super(frameCount, IDS);
			drawOrders = new int[frameCount][];
			instant = true;
		}

		public int getFrameCount () {
			return frames.length;
		}

		/** The draw order for each frame. See {@link #setFrame(int, float, int[])}. */
		public int[][] getDrawOrders () {
			return drawOrders;
		}

		/** Sets the time and draw order for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param time The frame time in seconds.
		 * @param drawOrder Ordered {@link Skeleton#slots} indices, or null to use setup pose order. */
		public void setFrame (int frame, float time, @Null int[] drawOrder) {
			frames[frame] = time;
			drawOrders[frame] = drawOrder;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			boolean before = mixOut || time < frames[0];
			if (before && from == MixFrom.current) return lastFrame;
			Slot[] pose = (constrained ? skeleton.drawOrder.constrain(false) : skeleton.drawOrder.pose).items;
			Slot[] setup = skeleton.slots.items;
			if (before) {
				System.arraycopy(setup, 0, pose, 0, skeleton.slots.size);
				return lastFrame;
			}

			int frame = search(frames, time, lastFrame);
			int[] order = drawOrders[frame];
			if (order == null)
				System.arraycopy(setup, 0, pose, 0, skeleton.slots.size);
			else {
				for (int i = 0, n = order.length; i < n; i++)
					pose[i] = setup[order[i]];
			}
			return frame;
		}
	}

	/** Changes a subset of the {@link Skeleton#getDrawOrder() draw order}. */
	static public class DrawOrderFolderTimeline extends Timeline {
		static private final long ID = (long)Property.drawOrderFolder.ordinal() << 58;

		private final int[] slots;
		private final boolean[] inFolder;
		private final int[][] drawOrders;

		/** @param slots {@link Skeleton#slots} indices controlled by this timeline, in setup order.
		 * @param slotCount The maximum number of slots in the skeleton. */
		public DrawOrderFolderTimeline (int frameCount, int[] slots, int slotCount) {
			super(frameCount, propertyIds(slots));
			this.slots = slots;
			drawOrders = new int[frameCount][];
			inFolder = new boolean[slotCount];
			for (int s : slots)
				inFolder[s] = true;
			instant = true;
		}

		static private long[] propertyIds (int[] slots) {
			int n = slots.length;
			var ids = new long[n];
			for (int i = 0; i < n; i++)
				ids[i] = ID | slots[i];
			return ids;
		}

		public int getFrameCount () {
			return frames.length;
		}

		/** The {@link Skeleton#slots} indices that this timeline affects, in setup order. */
		public int[] getSlots () {
			return slots;
		}

		/** The draw order for each frame. See {@link #setFrame(int, float, int[])}. */
		public int[][] getDrawOrders () {
			return drawOrders;
		}

		/** Sets the time and draw order for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param time The frame time in seconds.
		 * @param drawOrder Ordered {@link #slots} indices, or null to use setup pose order. */
		public void setFrame (int frame, float time, @Null int[] drawOrder) {
			frames[frame] = time;
			drawOrders[frame] = drawOrder;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			boolean before = mixOut || time < frames[0];
			if (before && from == MixFrom.current) return lastFrame;
			Slot[] pose = (constrained ? skeleton.drawOrder.constrain(true) : skeleton.drawOrder.pose).items;
			Slot[] setup = skeleton.slots.items;
			if (before) {
				setup(pose, setup);
				return lastFrame;
			}
			int frame = search(frames, time, lastFrame);
			int[] order = drawOrders[frame];
			if (order == null)
				setup(pose, setup);
			else {
				boolean[] inFolder = this.inFolder;
				int[] slots = this.slots;
				for (int i = 0, found = 0, done = slots.length;; i++) {
					if (inFolder[pose[i].data.index]) {
						pose[i] = setup[slots[order[found]]];
						if (++found == done) break;
					}
				}
			}
			return frame;
		}

		private void setup (Slot[] pose, Slot[] setup) {
			boolean[] inFolder = this.inFolder;
			int[] slots = this.slots;
			for (int i = 0, found = 0, done = slots.length;; i++) {
				if (inFolder[pose[i].data.index]) {
					pose[i] = setup[slots[found]];
					if (++found == done) break;
				}
			}
		}
	}

	static public interface ConstraintTimeline {
		/** The {@link Skeleton#constraints} index of the constraint that will be changed when this timeline is applied, or -1 if a
		 * specific constraint will not be changed. */
		public int getConstraintIndex ();
	}

	/** Changes {@link IkConstraintPose#mix}, {@link IkConstraintPose#softness}, {@link IkConstraintPose#bendDirection},
	 * {@link IkConstraintPose#stretch}, and {@link IkConstraintPose#compress}. */
	static public class IkConstraintTimeline extends CurveTimeline implements ConstraintTimeline {
		static public final int ENTRIES = 6;
		static private final int MIX = 1, SOFTNESS = 2, BEND_DIRECTION = 3, COMPRESS = 4, STRETCH = 5;

		final int constraintIndex;

		public IkConstraintTimeline (int frameCount, int bezierCount, int constraintIndex) {
			super(frameCount, bezierCount, (long)Property.ikConstraint.ordinal() << 58 | constraintIndex);
			this.constraintIndex = constraintIndex;
		}

		public int getFrameEntries () {
			return ENTRIES;
		}

		public int getConstraintIndex () {
			return constraintIndex;
		}

		/** Sets the time, mix, softness, bend direction, compress, and stretch for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param time The frame time in seconds.
		 * @param bendDirection 1 or -1. */
		public void setFrame (int frame, float time, float mix, float softness, int bendDirection, boolean compress,
			boolean stretch) {
			frame *= ENTRIES;
			frames[frame] = time;
			frames[frame + MIX] = mix;
			frames[frame + SOFTNESS] = softness;
			frames[frame + BEND_DIRECTION] = bendDirection;
			frames[frame + COMPRESS] = compress ? 1 : 0;
			frames[frame + STRETCH] = stretch ? 1 : 0;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			var constraint = (IkConstraint)skeleton.constraints.items[constraintIndex];
			if (!constraint.active) return lastFrame;
			IkConstraintPose pose = constrained ? constraint.constrain(skeleton) : constraint.pose;

			float[] frames = this.frames;
			if (time < frames[0]) {
				IkConstraintPose setup = constraint.data.setupPose;
				switch (from) {
				case setup -> {
					pose.mix = setup.mix;
					pose.softness = setup.softness;
					pose.bendDirection = setup.bendDirection;
					pose.compress = setup.compress;
					pose.stretch = setup.stretch;
				}
				case first -> {
					pose.mix += (setup.mix - pose.mix) * alpha;
					pose.softness += (setup.softness - pose.softness) * alpha;
					pose.bendDirection = setup.bendDirection;
					pose.compress = setup.compress;
					pose.stretch = setup.stretch;
				}
				}
				return lastFrame;
			}

			float mix, softness;
			int i = search(frames, time, ENTRIES, lastFrame), curveType = (int)curves[i / ENTRIES];
			switch (curveType) {
			case LINEAR -> {
				float before = frames[i];
				mix = frames[i + MIX];
				softness = frames[i + SOFTNESS];
				float t = (time - before) / (frames[i + ENTRIES] - before);
				mix += (frames[i + ENTRIES + MIX] - mix) * t;
				softness += (frames[i + ENTRIES + SOFTNESS] - softness) * t;
			}
			case STEPPED -> {
				mix = frames[i + MIX];
				softness = frames[i + SOFTNESS];
			}
			default -> {
				mix = getBezierValue(time, i, MIX, curveType - BEZIER);
				softness = getBezierValue(time, i, SOFTNESS, curveType + BEZIER_SIZE - BEZIER);
			}
			}

			IkConstraintPose basePose = from == MixFrom.setup ? constraint.data.setupPose : pose;
			pose.mix = basePose.mix + (mix - basePose.mix) * alpha;
			pose.softness = basePose.softness + (softness - basePose.softness) * alpha;
			if (mixOut) {
				if (from == MixFrom.setup) {
					pose.bendDirection = basePose.bendDirection;
					pose.compress = basePose.compress;
					pose.stretch = basePose.stretch;
				}
			} else {
				pose.bendDirection = (int)frames[i + BEND_DIRECTION];
				pose.compress = frames[i + COMPRESS] != 0;
				pose.stretch = frames[i + STRETCH] != 0;
			}
			return i;
		}
	}

	/** Changes {@link TransformConstraintPose#mixRotate}, {@link TransformConstraintPose#mixX},
	 * {@link TransformConstraintPose#mixY}, {@link TransformConstraintPose#mixScaleX}, {@link TransformConstraintPose#mixScaleY},
	 * and {@link TransformConstraintPose#mixShearY}. */
	static public class TransformConstraintTimeline extends CurveTimeline implements ConstraintTimeline {
		static public final int ENTRIES = 9;
		static private final int ROTATE = 1, X = 2, Y = 3, SCALEX = 4, SCALEY = 5, SHEARY = 6, DISTANCE = 7, DIRECTION = 8;

		final int constraintIndex;

		public TransformConstraintTimeline (int frameCount, int bezierCount, int constraintIndex) {
			super(frameCount, bezierCount, (long)Property.transformConstraint.ordinal() << 58 | constraintIndex);
			this.constraintIndex = constraintIndex;
			additive = true;
		}

		public int getFrameEntries () {
			return ENTRIES;
		}

		public int getConstraintIndex () {
			return constraintIndex;
		}

		/** Sets the time, rotate mix, translate mix, scale mix, shear mix, distance mix, and direction mix for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param time The frame time in seconds. */
		public void setFrame (int frame, float time, float mixRotate, float mixX, float mixY, float mixScaleX, float mixScaleY,
			float mixShearY, float mixDistance, float mixDirection) {
			frame *= ENTRIES;
			frames[frame] = time;
			frames[frame + ROTATE] = mixRotate;
			frames[frame + X] = mixX;
			frames[frame + Y] = mixY;
			frames[frame + SCALEX] = mixScaleX;
			frames[frame + SCALEY] = mixScaleY;
			frames[frame + SHEARY] = mixShearY;
			frames[frame + DISTANCE] = mixDistance;
			frames[frame + DIRECTION] = mixDirection;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			var constraint = (TransformConstraint)skeleton.constraints.items[constraintIndex];
			if (!constraint.active) return lastFrame;
			TransformConstraintPose pose = constrained ? constraint.constrain(skeleton) : constraint.pose;

			float[] frames = this.frames;
			if (time < frames[0]) {
				TransformConstraintPose setup = constraint.data.setupPose;
				switch (from) {
				case setup -> {
					pose.mixRotate = setup.mixRotate;
					pose.mixX = setup.mixX;
					pose.mixY = setup.mixY;
					pose.mixScaleX = setup.mixScaleX;
					pose.mixScaleY = setup.mixScaleY;
					pose.mixShearY = setup.mixShearY;
					pose.mixDistance = setup.mixDistance;
					pose.mixDirection = setup.mixDirection;
				}
				case first -> {
					pose.mixRotate += (setup.mixRotate - pose.mixRotate) * alpha;
					pose.mixX += (setup.mixX - pose.mixX) * alpha;
					pose.mixY += (setup.mixY - pose.mixY) * alpha;
					pose.mixScaleX += (setup.mixScaleX - pose.mixScaleX) * alpha;
					pose.mixScaleY += (setup.mixScaleY - pose.mixScaleY) * alpha;
					pose.mixShearY += (setup.mixShearY - pose.mixShearY) * alpha;
					pose.mixDistance += (setup.mixDistance - pose.mixDistance) * alpha;
					pose.mixDirection += (setup.mixDirection - pose.mixDirection) * alpha;
				}
				}
				return lastFrame;
			}

			float rotate, x, y, scaleX, scaleY, shearY, distance, direction;
			int i = search(frames, time, ENTRIES, lastFrame), curveType = (int)curves[i / ENTRIES];
			switch (curveType) {
			case LINEAR -> {
				float before = frames[i];
				rotate = frames[i + ROTATE];
				x = frames[i + X];
				y = frames[i + Y];
				scaleX = frames[i + SCALEX];
				scaleY = frames[i + SCALEY];
				shearY = frames[i + SHEARY];
				distance = frames[i + DISTANCE];
				direction = frames[i + DIRECTION];
				float t = (time - before) / (frames[i + ENTRIES] - before);
				rotate += (frames[i + ENTRIES + ROTATE] - rotate) * t;
				x += (frames[i + ENTRIES + X] - x) * t;
				y += (frames[i + ENTRIES + Y] - y) * t;
				scaleX += (frames[i + ENTRIES + SCALEX] - scaleX) * t;
				scaleY += (frames[i + ENTRIES + SCALEY] - scaleY) * t;
				shearY += (frames[i + ENTRIES + SHEARY] - shearY) * t;
				distance += (frames[i + ENTRIES + DISTANCE] - distance) * t;
				direction += (frames[i + ENTRIES + DIRECTION] - direction) * t;
			}
			case STEPPED -> {
				rotate = frames[i + ROTATE];
				x = frames[i + X];
				y = frames[i + Y];
				scaleX = frames[i + SCALEX];
				scaleY = frames[i + SCALEY];
				shearY = frames[i + SHEARY];
				distance = frames[i + DISTANCE];
				direction = frames[i + DIRECTION];
			}
			default -> {
				rotate = getBezierValue(time, i, ROTATE, curveType - BEZIER);
				x = getBezierValue(time, i, X, curveType + BEZIER_SIZE - BEZIER);
				y = getBezierValue(time, i, Y, curveType + BEZIER_SIZE * 2 - BEZIER);
				scaleX = getBezierValue(time, i, SCALEX, curveType + BEZIER_SIZE * 3 - BEZIER);
				scaleY = getBezierValue(time, i, SCALEY, curveType + BEZIER_SIZE * 4 - BEZIER);
				shearY = getBezierValue(time, i, SHEARY, curveType + BEZIER_SIZE * 5 - BEZIER);
				distance = getBezierValue(time, i, DISTANCE, curveType + BEZIER_SIZE * 6 - BEZIER);
				direction = getBezierValue(time, i, DIRECTION, curveType + BEZIER_SIZE * 7 - BEZIER);
			}
			}

			TransformConstraintPose basePose = from == MixFrom.setup ? constraint.data.setupPose : pose;
			if (add) {
				pose.mixRotate = basePose.mixRotate + rotate * alpha;
				pose.mixX = basePose.mixX + x * alpha;
				pose.mixY = basePose.mixY + y * alpha;
				pose.mixScaleX = basePose.mixScaleX + scaleX * alpha;
				pose.mixScaleY = basePose.mixScaleY + scaleY * alpha;
				pose.mixShearY = basePose.mixShearY + shearY * alpha;
				pose.mixDistance = basePose.mixDistance + distance * alpha;
				pose.mixDirection = basePose.mixDirection + direction * alpha;
			} else {
				pose.mixRotate = basePose.mixRotate + (rotate - basePose.mixRotate) * alpha;
				pose.mixX = basePose.mixX + (x - basePose.mixX) * alpha;
				pose.mixY = basePose.mixY + (y - basePose.mixY) * alpha;
				pose.mixScaleX = basePose.mixScaleX + (scaleX - basePose.mixScaleX) * alpha;
				pose.mixScaleY = basePose.mixScaleY + (scaleY - basePose.mixScaleY) * alpha;
				pose.mixShearY = basePose.mixShearY + (shearY - basePose.mixShearY) * alpha;
				pose.mixDistance = basePose.mixDistance + (distance - basePose.mixDistance) * alpha;
				pose.mixDirection = basePose.mixDirection + (direction - basePose.mixDirection) * alpha;
			}
			return i;
		}
	}

	/** The base class for timelines that change 1 constraint property with a curve. */
	static abstract public class ConstraintTimeline1 extends CurveTimeline1 implements ConstraintTimeline {
		final int constraintIndex;

		public ConstraintTimeline1 (int frameCount, int bezierCount, int constraintIndex, long property) {
			super(frameCount, bezierCount, property << 58 | (constraintIndex & 0xffffffffL));
			this.constraintIndex = constraintIndex;
		}

		public int getConstraintIndex () {
			return constraintIndex;
		}
	}

	/** Changes {@link PathConstraintPose#position}. */
	static public class PathConstraintPositionTimeline extends ConstraintTimeline1 {
		public PathConstraintPositionTimeline (int frameCount, int bezierCount, int constraintIndex) {
			super(frameCount, bezierCount, constraintIndex, Property.pathConstraintPosition.ordinal());
			additive = true;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			var constraint = (PathConstraint)skeleton.constraints.items[constraintIndex];
			if (!constraint.active) return lastFrame;
			PathConstraintPose pose = constrained ? constraint.constrain(skeleton) : constraint.pose;
			int frame = frame(time, lastFrame);
			pose.position = getAbsoluteValue(time, frame, alpha, from, add, pose.position, constraint.data.setupPose.position);
			return frame < 0 ? lastFrame : frame;
		}
	}

	/** Changes {@link PathConstraintPose#spacing}. */
	static public class PathConstraintSpacingTimeline extends ConstraintTimeline1 {
		public PathConstraintSpacingTimeline (int frameCount, int bezierCount, int constraintIndex) {
			super(frameCount, bezierCount, constraintIndex, Property.pathConstraintSpacing.ordinal());
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			var constraint = (PathConstraint)skeleton.constraints.items[constraintIndex];
			if (!constraint.active) return lastFrame;
			PathConstraintPose pose = constrained ? constraint.constrain(skeleton) : constraint.pose;
			int frame = frame(time, lastFrame);
			pose.spacing = getAbsoluteValue(time, frame, alpha, from, false, pose.spacing, constraint.data.setupPose.spacing);
			return frame < 0 ? lastFrame : frame;
		}
	}

	/** Changes {@link PathConstraintPose#mixRotate}, {@link PathConstraintPose#mixX}, and {@link PathConstraintPose#mixY}. */
	static public class PathConstraintMixTimeline extends CurveTimeline implements ConstraintTimeline {
		static public final int ENTRIES = 4;
		static private final int ROTATE = 1, X = 2, Y = 3;

		final int constraintIndex;

		public PathConstraintMixTimeline (int frameCount, int bezierCount, int constraintIndex) {
			super(frameCount, bezierCount, (long)Property.pathConstraintMix.ordinal() << 58 | constraintIndex);
			this.constraintIndex = constraintIndex;
		}

		public int getFrameEntries () {
			return ENTRIES;
		}

		public int getConstraintIndex () {
			return constraintIndex;
		}

		/** Sets the time and color for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param time The frame time in seconds. */
		public void setFrame (int frame, float time, float mixRotate, float mixX, float mixY) {
			frame <<= 2;
			frames[frame] = time;
			frames[frame + ROTATE] = mixRotate;
			frames[frame + X] = mixX;
			frames[frame + Y] = mixY;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			var constraint = (PathConstraint)skeleton.constraints.items[constraintIndex];
			if (!constraint.active) return lastFrame;
			PathConstraintPose pose = constrained ? constraint.constrain(skeleton) : constraint.pose;

			float[] frames = this.frames;
			if (time < frames[0]) {
				PathConstraintPose setup = constraint.data.setupPose;
				switch (from) {
				case setup -> {
					pose.mixRotate = setup.mixRotate;
					pose.mixX = setup.mixX;
					pose.mixY = setup.mixY;
				}
				case first -> {
					pose.mixRotate += (setup.mixRotate - pose.mixRotate) * alpha;
					pose.mixX += (setup.mixX - pose.mixX) * alpha;
					pose.mixY += (setup.mixY - pose.mixY) * alpha;
				}
				}
				return lastFrame;
			}

			float rotate, x, y;
			int i = search(frames, time, ENTRIES, lastFrame), curveType = (int)curves[i >> 2];
			switch (curveType) {
			case LINEAR -> {
				float before = frames[i];
				rotate = frames[i + ROTATE];
				x = frames[i + X];
				y = frames[i + Y];
				float t = (time - before) / (frames[i + ENTRIES] - before);
				rotate += (frames[i + ENTRIES + ROTATE] - rotate) * t;
				x += (frames[i + ENTRIES + X] - x) * t;
				y += (frames[i + ENTRIES + Y] - y) * t;
			}
			case STEPPED -> {
				rotate = frames[i + ROTATE];
				x = frames[i + X];
				y = frames[i + Y];
			}
			default -> {
				rotate = getBezierValue(time, i, ROTATE, curveType - BEZIER);
				x = getBezierValue(time, i, X, curveType + BEZIER_SIZE - BEZIER);
				y = getBezierValue(time, i, Y, curveType + BEZIER_SIZE * 2 - BEZIER);
			}
			}

			PathConstraintPose basePose = from == MixFrom.setup ? constraint.data.setupPose : pose;
			if (add) {
				pose.mixRotate = basePose.mixRotate + rotate * alpha;
				pose.mixX = basePose.mixX + x * alpha;
				pose.mixY = basePose.mixY + y * alpha;
			} else {
				pose.mixRotate = basePose.mixRotate + (rotate - basePose.mixRotate) * alpha;
				pose.mixX = basePose.mixX + (x - basePose.mixX) * alpha;
				pose.mixY = basePose.mixY + (y - basePose.mixY) * alpha;
			}
			return i;
		}
	}

	/** The base class for most {@link PhysicsConstraint} timelines. */
	static abstract public class PhysicsConstraintTimeline extends ConstraintTimeline1 {
		/** @param constraintIndex -1 for all physics constraints in the skeleton. */
		public PhysicsConstraintTimeline (int frameCount, int bezierCount, int constraintIndex, long property) {
			super(frameCount, bezierCount, constraintIndex, property);
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			if (add && !additive) add = false;
			int frame;
			if (constraintIndex == -1) {
				frame = frame(time, lastFrame);
				float value = frame < 0 ? 0 : getCurveValue(time, frame);
				PhysicsConstraint[] constraints = skeleton.physics.items;
				for (int i = 0, n = skeleton.physics.size; i < n; i++) {
					PhysicsConstraint constraint = constraints[i];
					if (constraint.active && global(constraint.data)) {
						PhysicsConstraintPose pose = constrained ? constraint.constrain(skeleton) : constraint.pose;
						set(pose, getAbsoluteValue(time, frame, alpha, from, add, get(pose), get(constraint.data.setupPose), value));
					}
				}
			} else {
				var constraint = (PhysicsConstraint)skeleton.constraints.items[constraintIndex];
				if (!constraint.active) return lastFrame;
				PhysicsConstraintPose pose = constrained ? constraint.constrain(skeleton) : constraint.pose;
				frame = frame(time, lastFrame);
				set(pose, getAbsoluteValue(time, frame, alpha, from, add, get(pose), get(constraint.data.setupPose)));
			}
			return frame < 0 ? lastFrame : frame;
		}

		abstract protected float get (PhysicsConstraintPose pose);

		abstract protected void set (PhysicsConstraintPose pose, float value);

		abstract protected boolean global (PhysicsConstraintData constraint);
	}

	/** Changes {@link PhysicsConstraintPose#inertia}. */
	static public class PhysicsConstraintInertiaTimeline extends PhysicsConstraintTimeline {
		public PhysicsConstraintInertiaTimeline (int frameCount, int bezierCount, int constraintIndex) {
			super(frameCount, bezierCount, constraintIndex, Property.physicsConstraintInertia.ordinal());
		}

		protected float get (PhysicsConstraintPose pose) {
			return pose.inertia;
		}

		protected void set (PhysicsConstraintPose pose, float value) {
			pose.inertia = value;
		}

		protected boolean global (PhysicsConstraintData constraint) {
			return constraint.inertiaGlobal;
		}
	}

	/** Changes {@link PhysicsConstraintPose#strength}. */
	static public class PhysicsConstraintStrengthTimeline extends PhysicsConstraintTimeline {
		public PhysicsConstraintStrengthTimeline (int frameCount, int bezierCount, int constraintIndex) {
			super(frameCount, bezierCount, constraintIndex, Property.physicsConstraintStrength.ordinal());
		}

		protected float get (PhysicsConstraintPose pose) {
			return pose.strength;
		}

		protected void set (PhysicsConstraintPose pose, float value) {
			pose.strength = value;
		}

		protected boolean global (PhysicsConstraintData constraint) {
			return constraint.strengthGlobal;
		}
	}

	/** Changes {@link PhysicsConstraintPose#damping}. */
	static public class PhysicsConstraintDampingTimeline extends PhysicsConstraintTimeline {
		public PhysicsConstraintDampingTimeline (int frameCount, int bezierCount, int constraintIndex) {
			super(frameCount, bezierCount, constraintIndex, Property.physicsConstraintDamping.ordinal());
		}

		protected float get (PhysicsConstraintPose pose) {
			return pose.damping;
		}

		protected void set (PhysicsConstraintPose pose, float value) {
			pose.damping = value;
		}

		protected boolean global (PhysicsConstraintData constraint) {
			return constraint.dampingGlobal;
		}
	}

	/** Changes {@link PhysicsConstraintPose#massInverse}. The timeline values are not inverted. */
	static public class PhysicsConstraintMassTimeline extends PhysicsConstraintTimeline {
		public PhysicsConstraintMassTimeline (int frameCount, int bezierCount, int constraintIndex) {
			super(frameCount, bezierCount, constraintIndex, Property.physicsConstraintMass.ordinal());
		}

		protected float get (PhysicsConstraintPose pose) {
			return 1 / pose.massInverse;
		}

		protected void set (PhysicsConstraintPose pose, float value) {
			pose.massInverse = 1 / value;
		}

		protected boolean global (PhysicsConstraintData constraint) {
			return constraint.massGlobal;
		}
	}

	/** Changes {@link PhysicsConstraintPose#wind}. */
	static public class PhysicsConstraintWindTimeline extends PhysicsConstraintTimeline {
		public PhysicsConstraintWindTimeline (int frameCount, int bezierCount, int constraintIndex) {
			super(frameCount, bezierCount, constraintIndex, Property.physicsConstraintWind.ordinal());
			additive = true;
		}

		protected float get (PhysicsConstraintPose pose) {
			return pose.wind;
		}

		protected void set (PhysicsConstraintPose pose, float value) {
			pose.wind = value;
		}

		protected boolean global (PhysicsConstraintData constraint) {
			return constraint.windGlobal;
		}
	}

	/** Changes {@link PhysicsConstraintPose#gravity}. */
	static public class PhysicsConstraintGravityTimeline extends PhysicsConstraintTimeline {
		public PhysicsConstraintGravityTimeline (int frameCount, int bezierCount, int constraintIndex) {
			super(frameCount, bezierCount, constraintIndex, Property.physicsConstraintGravity.ordinal());
			additive = true;
		}

		protected float get (PhysicsConstraintPose pose) {
			return pose.gravity;
		}

		protected void set (PhysicsConstraintPose pose, float value) {
			pose.gravity = value;
		}

		protected boolean global (PhysicsConstraintData constraint) {
			return constraint.gravityGlobal;
		}
	}

	/** Changes {@link PhysicsConstraintPose#mix}. */
	static public class PhysicsConstraintMixTimeline extends PhysicsConstraintTimeline {
		public PhysicsConstraintMixTimeline (int frameCount, int bezierCount, int constraintIndex) {
			super(frameCount, bezierCount, constraintIndex, Property.physicsConstraintMix.ordinal());
		}

		protected float get (PhysicsConstraintPose pose) {
			return pose.mix;
		}

		protected void set (PhysicsConstraintPose pose, float value) {
			pose.mix = value;
		}

		protected boolean global (PhysicsConstraintData constraint) {
			return constraint.mixGlobal;
		}
	}

	/** Resets a physics constraint when specific animation times are reached. */
	static public class PhysicsConstraintResetTimeline extends Timeline implements ConstraintTimeline {
		static private final long[] IDS = {(long)Property.physicsConstraintReset.ordinal() << 58};

		final int constraintIndex;

		/** @param constraintIndex -1 for all physics constraints in the skeleton. */
		public PhysicsConstraintResetTimeline (int frameCount, int constraintIndex) {
			super(frameCount, IDS);
			this.constraintIndex = constraintIndex;
			instant = true;
		}

		/** The {@link Skeleton#constraints} index of the physics constraint that will be reset when this timeline is applied, or -1
		 * if all physics constraints in the skeleton will be reset. */
		public int getConstraintIndex () {
			return constraintIndex;
		}

		public int getFrameCount () {
			return frames.length;
		}

		/** Sets the time for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive. */
		public void setFrame (int frame, float time) {
			frames[frame] = time;
		}

		/** Resets the physics constraint when frames > {@code lastTime} and <= {@code time}. */
		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			PhysicsConstraint constraint = null;
			if (constraintIndex != -1) {
				constraint = (PhysicsConstraint)skeleton.constraints.items[constraintIndex];
				if (!constraint.active) return lastFrame;
			}

			float[] frames = this.frames;

			if (lastTime > time) { // Apply after lastTime for looped animations.
				apply(skeleton, lastTime, Integer.MAX_VALUE, null, alpha, null, false, false, false, lastFrame);
				lastTime = -1f;
			} else if (lastTime >= frames[frames.length - 1]) // Last time is after last frame.
				return lastFrame;
			if (time < frames[0]) return lastFrame;

			int frame = 0;
			boolean reset = true;
			if (lastTime >= frames[0]) {
				frame = search(frames, lastTime, lastFrame);
				reset = time >= frames[frame + 1];
			}
			if (reset) {
				if (constraint != null)
					constraint.reset(skeleton);
				else {
					PhysicsConstraint[] constraints = skeleton.physics.items;
					for (int i = 0, n = skeleton.physics.size; i < n; i++) {
						constraint = constraints[i];
						if (constraint.active) constraint.reset(skeleton);
					}
				}
			}
			return frame;
		}
	}

	/** Changes {@link SliderPose#time}. */
	static public class SliderTimeline extends ConstraintTimeline1 {
		public SliderTimeline (int frameCount, int bezierCount, int constraintIndex) {
			super(frameCount, bezierCount, constraintIndex, Property.sliderTime.ordinal());
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			var constraint = (Slider)skeleton.constraints.items[constraintIndex];
			if (!constraint.active) return lastFrame;
			SliderPose pose = constrained ? constraint.constrain(skeleton) : constraint.pose;
			int frame = frame(time, lastFrame);
			pose.time = getAbsoluteValue(time, frame, alpha, from, add, pose.time, constraint.data.setupPose.time);
			return frame < 0 ? lastFrame : frame;
		}
	}

	/** Changes {@link SliderPose#mix}. */
	static public class SliderMixTimeline extends ConstraintTimeline1 {
		public SliderMixTimeline (int frameCount, int bezierCount, int constraintIndex) {
			super(frameCount, bezierCount, constraintIndex, Property.sliderMix.ordinal());
			additive = true;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			var constraint = (Slider)skeleton.constraints.items[constraintIndex];
			if (!constraint.active) return lastFrame;
			SliderPose pose = constrained ? constraint.constrain(skeleton) : constraint.pose;
			int frame = frame(time, lastFrame);
			pose.mix = getAbsoluteValue(time, frame, alpha, from, add, pose.mix, constraint.data.setupPose.mix);
			return frame < 0 ? lastFrame : frame;
		}
	}

	/** Changes {@link RangeConstraintPose#getSoftness()} and the {@link RangeConstraintPose#getLimits() limits} of all
	 * properties. */
	static public class RangeConstraintTimeline extends CurveTimeline implements ConstraintTimeline {
		static private final int SOFTNESS = 1, LIMITS = 2;

		final int constraintIndex, entries;

		/** @param bezierCount The maximum number of Bezier curves, up to the number of frames times the number of values per frame
		 *           (excluding the time). See {@link #shrink(int)}.
		 * @param propertyCount The number of {@link RangeConstraintData#getProperties() properties}. */
		public RangeConstraintTimeline (int frameCount, int bezierCount, int constraintIndex, int propertyCount) {
			super(frameCount, LIMITS + (propertyCount << 1), bezierCount,
				new long[] {(long)Property.rangeConstraint.ordinal() << 58 | constraintIndex});
			this.constraintIndex = constraintIndex;
			entries = LIMITS + (propertyCount << 1);
		}

		/** The time, softness, then the minimum and maximum for each property. */
		public int getFrameEntries () {
			return entries;
		}

		public int getConstraintIndex () {
			return constraintIndex;
		}

		/** Sets the time and softness for the specified frame. See {@link #setLimits(int, int, float, float)}.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param time The frame time in seconds. */
		public void setFrame (int frame, float time, float softness) {
			frame *= entries;
			frames[frame] = time;
			frames[frame + SOFTNESS] = softness;
		}

		/** Sets the minimum and maximum of a property for the specified frame.
		 * @param frame Between 0 and <code>frameCount</code>, inclusive.
		 * @param property The index of the property in {@link RangeConstraintData#getProperties()}. */
		public void setLimits (int frame, int property, float min, float max) {
			frame = frame * entries + LIMITS + (property << 1);
			frames[frame] = min;
			frames[frame + 1] = max;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			var constraint = (RangeConstraint)skeleton.constraints.items[constraintIndex];
			if (!constraint.active) return lastFrame;
			RangeConstraintPose pose = constrained ? constraint.constrain(skeleton) : constraint.pose;
			RangeConstraintPose setup = constraint.data.setupPose;
			float[] limits = pose.limits, setupLimits = setup.limits;
			int entries = this.entries, limitCount = entries - LIMITS;

			float[] frames = this.frames;
			if (time < frames[0]) {
				switch (from) {
				case setup -> {
					pose.softness = setup.softness;
					System.arraycopy(setupLimits, 0, limits, 0, limitCount);
				}
				case first -> {
					pose.softness += (setup.softness - pose.softness) * alpha;
					for (int i = 0; i < limitCount; i++)
						limits[i] += (setupLimits[i] - limits[i]) * alpha;
				}
				}
				return lastFrame;
			}

			int i = search(frames, time, entries, lastFrame), curveType = (int)curves[i / entries];
			RangeConstraintPose base = from == MixFrom.setup ? setup : pose;
			float[] baseLimits = base.limits;
			switch (curveType) {
			case LINEAR -> {
				float before = frames[i], t = (time - before) / (frames[i + entries] - before);
				float value = frames[i + SOFTNESS];
				pose.softness = base.softness + (value + (frames[i + entries + SOFTNESS] - value) * t - base.softness) * alpha;
				for (int v = 0, f = i + LIMITS; v < limitCount; v++, f++) {
					value = frames[f];
					limits[v] = baseLimits[v] + (value + (frames[f + entries] - value) * t - baseLimits[v]) * alpha;
				}
			}
			case STEPPED -> {
				pose.softness = base.softness + (frames[i + SOFTNESS] - base.softness) * alpha;
				for (int v = 0, f = i + LIMITS; v < limitCount; v++, f++)
					limits[v] = baseLimits[v] + (frames[f] - baseLimits[v]) * alpha;
			}
			default -> {
				int bezier = curveType - BEZIER;
				pose.softness = base.softness + (getBezierValue(time, i, SOFTNESS, bezier) - base.softness) * alpha;
				for (int v = 0; v < limitCount; v++) {
					bezier += BEZIER_SIZE;
					limits[v] = baseLimits[v] + (getBezierValue(time, i, LIMITS + v, bezier) - baseLimits[v]) * alpha;
				}
			}
			}
			return i;
		}
	}

	/** Changes {@link RangeConstraintPose#getMix()}. */
	static public class RangeConstraintMixTimeline extends ConstraintTimeline1 {
		public RangeConstraintMixTimeline (int frameCount, int bezierCount, int constraintIndex) {
			super(frameCount, bezierCount, constraintIndex, Property.rangeConstraintMix.ordinal());
			additive = true;
		}

		public int apply (Skeleton skeleton, float lastTime, float time, @Null Array<Event> events, float alpha, MixFrom from,
			boolean add, boolean mixOut, boolean constrained, int lastFrame) {
			if (constrained && from == MixFrom.current && time < frames[0]) return lastFrame;
			var constraint = (RangeConstraint)skeleton.constraints.items[constraintIndex];
			if (!constraint.active) return lastFrame;
			RangeConstraintPose pose = constrained ? constraint.constrain(skeleton) : constraint.pose;
			int frame = frame(time, lastFrame);
			pose.mix = getAbsoluteValue(time, frame, alpha, from, add, pose.mix, constraint.data.setupPose.mix);
			return frame < 0 ? lastFrame : frame;
		}
	}
}
