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

package com.esotericsoftware.spine.render;

/** Renderer functionality, quality, and resource settings. */
public class RenderSettings {
	/** Includes vector shape rendering. */
	static public final boolean RENDER_VECTOR = true;

	/** Compile time {@link Metrics} collection and a one time omission warning. Costs CPU, most for cached crowds. Published
	 * spine-libgdx builds set it false. */
	static public final boolean RENDER_METRICS = true;

	/** False disables antialiasing for aliased edges, a cheaper shader, and less upload. */
	static public final boolean VECTOR_AA = true;

	/** Minimum size in screen pixels, 1 or more, of geometry prepared by the CPU. Doesn't reduce output detail. Raise (3-4) for
	 * less CPU and upload but more fill, lower to 1 when fill bound. */
	static public final float VECTOR_MERGE_SIZE = 2;

	/** Maximum pixels a stroke's outline can deviate from its exact shape. Raise (5-15) for less CPU and upload but more fill,
	 * lower (0.25-1) if thick stroke curves look flattened when zoomed. */
	static public final float VECTOR_STROKE_TOLERANCE = 2;

	/** Maximum pixels that contours bent by bones deviate from their exact cubics when converted to quadratics each frame
	 * ({@link com.esotericsoftware.spine.vector.ShapeAttachment#getSplitContours()}). Lower if bent curves look flattened when
	 * zoomed. */
	static public final float VECTOR_CUBIC_TOLERANCE = 0.25f;

	/** Arc length samples per curve for trim and dash spacing, 1 or more. Lower for less CPU, raise if dashes space unevenly on
	 * tight curves. */
	static public final int VECTOR_ARC_SAMPLES = 10;

	/** Screen pixels below which contours drop whole, and connected segments spanning less than half that collapse into one. 0
	 * disables both. Raise when zoomed out dense scenes are CPU or upload bound, lower if pixel scale details disappear. */
	static public final float VECTOR_CONTOUR_DROP = 3;

	/** Feather blur quality, 0-6: 0 is fastest but shows artifacts. Lower when feather heavy scenes are GPU bound, raise if large
	 * feathers show stepping. */
	static public final int VECTOR_FEATHER_QUALITY = 3;

	/** Feather radius in screen pixels above which feathers blur at reduced resolution into a feather atlas, 0 to disable. Lower
	 * for less fill, raise for fewer passes, or disable to keep feathers analytic. */
	static public final float VECTOR_FEATHER_BUFFER = 32;

	/** Samples taken over a buffered feather's blur width, regardless of how wide the blur is on screen. At most twice
	 * {@link #VECTOR_FEATHER_BUFFER}. Raise for accuracy, lower for less fill and smaller atlas pages. */
	static public final float VECTOR_FEATHER_RESOLUTION = 16;

	/** Screen pixels times segments that a slab must cover for the CPU to look for an interior gap, where pixels skip the slab's
	 * segments. Lower (1000-4000) when fill bound, raise for less CPU when many shapes change every frame. Doesn't change
	 * output. */
	static public final float VECTOR_INTERIOR_SKIP = 10000;

	/** Dithers alpha to hide RGBA8 banding in broad feathers, adding noise to all partial alpha, including AA edges. */
	static public final boolean VECTOR_ALPHA_DITHER = false;

	/** Dithers opaque gradient colors to hide RGBA8 banding. Disable if grain shows in slow gradients or exact colors are
	 * required. */
	static public final boolean VECTOR_COLOR_DITHER = true;

	/** Cached states per shape style: each scale beyond {@link #VECTOR_CACHE_SCALE_TOLERANCE} and each stroke, dash, trim, or
	 * feather value needs an entry. Raise when instances at many scales cause {@link Metrics#cacheMisses} without animation, lower
	 * to use less memory. */
	static public final int VECTOR_CACHE_ENTRIES = 8;

	/** Relative pixel scale drift (bone scale, zoom, or perspective depth) within which instances share a cached scale's entry,
	 * drifting stroke accuracy and detail thresholds by up to it. Lower for quality, raise to recache less often. */
	static public final float VECTOR_CACHE_SCALE_TOLERANCE = 0.05f;

	/** Minimum frames an undrawn static or rigid shape stays cached, and the cadence at which the vector data, feather, and
	 * polygon clip pools reclaim. */
	static public final int EVICT_IDLE_FRAMES = 240;

	/** Idle milliseconds before pooled group pages and unused or oversized group clip pages are reclaimed. */
	static public final int EVICT_IDLE_MILLIS = 3000;

	/** Maximum quadratic Bezier segments a vector shape may be subdivided into, else it drops whole, bounding extreme
	 * magnification. Each segment needs 24 bytes of CPU memory and 32 bytes of GPU data. */
	static public final int BUDGET_SHAPE_SEGMENTS = 32768;

	/** Maximum buffered feather atlas page dimension, capped by the device texture limit. Oversized feathers drop whole. */
	static public final int BUDGET_FEATHER_PAGE_SIZE = 4096;

	/** Preferred group and polygon clip page dimension. Pages stretch within device limits, clips beyond that drop whole. */
	static public final int BUDGET_CLIP_PAGE_SIZE = 4096;

	/** Preferred width of the pages combined groups' buffers share, including a slot's special blend mode buffer, capped by the
	 * device texture limit. Wider buffers start a row of their own. */
	static public final int BUDGET_GROUP_PAGE_SIZE = 4096;

	/** Times the vector CPU stages per shape into the {@link Metrics} stage times. Requires {@link #RENDER_METRICS}. */
	static public final boolean DEBUG_PROFILE = false;

	private RenderSettings () {
	}
}
