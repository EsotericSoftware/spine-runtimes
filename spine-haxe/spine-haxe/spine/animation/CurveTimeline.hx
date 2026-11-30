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

import spine.ArrayUtils;

/** The base class for timelines that interpolate between frame values using stepped, linear, or a Bezier curve. */
abstract class CurveTimeline extends Timeline {
	private static inline var LINEAR:Int = 0;
	private static inline var STEPPED:Int = 1;
	private static inline var BEZIER:Int = 2;
	private static inline var BEZIER_SIZE:Int = 18;

	private var curves:Array<Float>; // type, x, y, ...

	/** @param bezierCount The maximum number of Bezier curves. See CurveTimeline.shrink().
	 * @param propertyIds Unique identifiers for the properties the timeline modifies. */
	public function new(frameCount:Int, bezierCount:Int, propertyIds:...String) {
		super(frameCount, ...propertyIds);
		curves = ArrayUtils.resize(new Array<Float>(), frameCount + bezierCount * BEZIER_SIZE, 0);
		curves[frameCount - 1] = STEPPED;
	}

	/** Sets the specified frame to linear interpolation.
	 * @param frame Between 0 and frameCount - 1, inclusive. */
	public function setLinear(frame:Int):Void {
		curves[frame] = LINEAR;
	}

	/** Sets the specified frame to stepped interpolation.
	 * @param frame Between 0 and frameCount - 1, inclusive. */
	public function setStepped(frame:Int):Void {
		curves[frame] = STEPPED;
	}

	/** Shrinks the storage for Bezier curves, for use when bezierCount (specified in the constructor) was larger
	 * than the actual number of Bezier curves. */
	public function shrink(bezierCount:Int):Void {
		var size:Int = getFrameCount() + bezierCount * BEZIER_SIZE;
		curves.resize(size);
	}

	/** Stores the segments for the specified Bezier curve. For timelines that modify multiple values, there may be more than
	 * one curve per frame.
	 * @param bezier The ordinal of this Bezier curve for this timeline, between 0 and bezierCount - 1 (specified
	 *           in the constructor), inclusive.
	 * @param frame Between 0 and frameCount - 1, inclusive.
	 * @param value The index of the value for the frame this curve is used for.
	 * @param time1 The time for the first key.
	 * @param value1 The value for the first key.
	 * @param cx1 The time for the first Bezier handle.
	 * @param cy1 The value for the first Bezier handle.
	 * @param cx2 The time of the second Bezier handle.
	 * @param cy2 The value for the second Bezier handle.
	 * @param time2 The time for the second key.
	 * @param value2 The value for the second key. */
	public function setBezier(bezier:Int, frame:Int, value:Float, time1:Float, value1:Float, cx1:Float, cy1:Float, cx2:Float, cy2:Float, time2:Float,
			value2:Float):Void {
		var i:Int = getFrameCount() + bezier * BEZIER_SIZE;
		if (value == 0)
			curves[frame] = BEZIER + i;
		var tmpx:Float = (time1 - cx1 * 2 + cx2) * 0.03,
			tmpy:Float = (value1 - cy1 * 2 + cy2) * 0.03;
		var dddx:Float = ((cx1 - cx2) * 3 - time1 + time2) * 0.006,
			dddy:Float = ((cy1 - cy2) * 3 - value1 + value2) * 0.006;
		var ddx:Float = tmpx * 2 + dddx, ddy:Float = tmpy * 2 + dddy;
		var dx:Float = (cx1 - time1) * 0.3 + tmpx + dddx * 0.16666667,
			dy:Float = (cy1 - value1) * 0.3 + tmpy + dddy * 0.16666667;
		var x:Float = time1 + dx, y:Float = value1 + dy;
		var n:Int = i + BEZIER_SIZE;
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

	/** Returns the Bezier interpolated value for the specified time.
	 * @param frameIndex The index into Timeline.getFrames() for the values of the frame before time.
	 * @param valueOffset The offset from frameIndex to the value this curve is used for.
	 * @param i The index of the Bezier segments. See CurveTimeline.getCurveType(). */
	public function getBezierValue(time:Float, frameIndex:Int, valueOffset:Int, i:Int):Float {
		var x:Float, y:Float;
		if (curves[i] > time) {
			x = frames[frameIndex];
			y = frames[frameIndex + valueOffset];
			return y + (time - x) / (curves[i] - x) * (curves[i + 1] - y);
		}
		var n:Int = i + BEZIER_SIZE;
		i += 2;
		while (i < n) {
			if (curves[i] >= time) {
				x = curves[i - 2];
				y = curves[i - 1];
				return y + (time - x) / (curves[i] - x) * (curves[i + 1] - y);
			}

			i += 2;
		}
		frameIndex += getFrameEntries();
		x = curves[n - 2];
		y = curves[n - 1];
		return y + (time - x) / (frames[frameIndex] - x) * (frames[frameIndex + valueOffset] - y);
	}
}
