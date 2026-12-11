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

/** Live rendering diagnostics. Values require {@link RenderSettings.RENDER_METRICS}, except memory byte totals (all but
 * {@link uploadBytes}). Counters cover either the skeletons and shapes drawn since the last plans rendered, the current frame,
 * or the current allocations. */
export class Metrics {
	/** Shape attachments omitted because shapes or clipping them was unavailable, and feathered path styles omitted by
	 * {@link PathFeathers.Omit}. */
	unsupportedShapes = 0;

	/** Draws whose blend mode the backend doesn't support ({@link RenderConfig.blendModes}), drawn as normal. */
	unsupportedBlends = 0;

	/** Groups and their content omitted during recording because a clip was unavailable. */
	unsupportedGroups = 0;

	/** Combined group and special blend mode buffers dropped by render target limits, budgets, or unavailable clipping, and special
	 * blend modes drawn with their fallback because their backdrop copy was over budget. */
	droppedGroupBuffers = 0;

	/** Group clips dropped by size or atlas limits, or because a parent clip was dropped. */
	droppedGroupClips = 0;

	/** Shape styles, buffered feathers, and polygon clips dropped by resource limits, including dashed strokes over 1024 dashes.
	 * This frame. */
	droppedVectorContent = 0;

	/** Vector content dropped by feather atlas limits, subset of {@link droppedVectorContent}. This frame. */
	droppedFeathers = 0;

	/** Vector content dropped by polygon clip atlas limits, subset of {@link droppedVectorContent}. This frame. */
	droppedPolygonClips = 0;

	/** Segments binned, excluding cache replays: the vector CPU work. This frame.
	 *
	 * See {@link vectorWorkPixels} for the vector CPU work. */
	binnedSegments = 0;

	/** Vector slabs drawn: quadrilaterals whose pixels each check the slab's segments. This frame. */
	slabs = 0;

	/** Each slab's segment count, totaled: the content complexity. This frame. */
	slabSegments = 0;

	/** Total segment checks performed by the fragment shader. This frame. */
	segmentChecks = 0;

	/** The segments per pixel for the most expensive slab. Shapes that exceed 256 are dropped. This frame. */
	maxSegmentsPerPixel = 0;

	/** Vector shaded fragments in pixels. This frame. */
	vectorPixels = 0;

	/** Currently allocated bytes for vector mesh pages: CPU staging plus GPU vertex and index buffers. */
	meshBytes = 0;

	/** Vector bytes uploaded: mesh vertices and data texture rows. This frame. */
	uploadBytes = 0;

	/** Currently allocated bytes for data, feather, and polygon clip textures. */
	dataPageBytes = 0; featherPageBytes = 0; polygonClipPageBytes = 0;

	/** Currently allocated bytes for group clip textures. */
	groupClipPageBytes = 0;

	/** Currently allocated bytes for the pages of combined group buffers and special blend modes' backdrop copies. */
	groupPageBytes = 0;

	/** Currently allocated bytes for cached segment lists and slab geometry. With a
	 * {@link BinCache}, only the compiler's private captures. */
	cacheBytes = 0;

	/** Vector styles drawn from the cache. This frame. */
	cacheHits = 0;

	/** Cacheable vector styles binned instead of drawn from the cache. Without animation, misses mean more distinct scales than
	 * the cache keeps or content too large to cache. This frame. */
	cacheMisses = 0;

	/** Vector styles binned without a cache because their geometry is dynamic: deform, or weighted controls when the style isn't
	 * rigid. This frame. */
	dynamicStyles = 0;

	/** Binning stage times, accumulated only when {@link RenderSettings.DEBUG_PROFILE} is true. Preparation time:
	 * `bin - sort - sweep`. Cache is the replay of cache hits, outside bin. This frame. */
	binNanos = 0; sortNanos = 0; sweepNanos = 0; cacheNanos = 0;

	set (other: Metrics) {
		this.unsupportedShapes = other.unsupportedShapes;
		this.unsupportedBlends = other.unsupportedBlends;
		this.unsupportedGroups = other.unsupportedGroups;
		this.droppedGroupBuffers = other.droppedGroupBuffers;
		this.droppedGroupClips = other.droppedGroupClips;
		this.droppedVectorContent = other.droppedVectorContent;
		this.droppedFeathers = other.droppedFeathers;
		this.droppedPolygonClips = other.droppedPolygonClips;
		this.binnedSegments = other.binnedSegments;
		this.slabs = other.slabs;
		this.slabSegments = other.slabSegments;
		this.segmentChecks = other.segmentChecks;
		this.maxSegmentsPerPixel = other.maxSegmentsPerPixel;
		this.vectorPixels = other.vectorPixels;
		this.meshBytes = other.meshBytes;
		this.uploadBytes = other.uploadBytes;
		this.dataPageBytes = other.dataPageBytes;
		this.featherPageBytes = other.featherPageBytes;
		this.polygonClipPageBytes = other.polygonClipPageBytes;
		this.groupClipPageBytes = other.groupClipPageBytes;
		this.groupPageBytes = other.groupPageBytes;
		this.cacheBytes = other.cacheBytes;
		this.cacheHits = other.cacheHits;
		this.cacheMisses = other.cacheMisses;
		this.dynamicStyles = other.dynamicStyles;
		this.binNanos = other.binNanos;
		this.sortNanos = other.sortNanos;
		this.sweepNanos = other.sweepNanos;
		this.cacheNanos = other.cacheNanos;
	}

	/** Adds the other's values, except {@link maxSegmentsPerPixel} uses the maximum. */
	add (other: Metrics) {
		this.unsupportedShapes += other.unsupportedShapes;
		this.unsupportedBlends += other.unsupportedBlends;
		this.unsupportedGroups += other.unsupportedGroups;
		this.droppedGroupBuffers += other.droppedGroupBuffers;
		this.droppedGroupClips += other.droppedGroupClips;
		this.droppedVectorContent += other.droppedVectorContent;
		this.droppedFeathers += other.droppedFeathers;
		this.droppedPolygonClips += other.droppedPolygonClips;
		this.binnedSegments += other.binnedSegments;
		this.slabs += other.slabs;
		this.slabSegments += other.slabSegments;
		this.segmentChecks += other.segmentChecks;
		this.maxSegmentsPerPixel = Math.max(this.maxSegmentsPerPixel, other.maxSegmentsPerPixel);
		this.vectorPixels += other.vectorPixels;
		this.meshBytes += other.meshBytes;
		this.uploadBytes += other.uploadBytes;
		this.dataPageBytes += other.dataPageBytes;
		this.featherPageBytes += other.featherPageBytes;
		this.polygonClipPageBytes += other.polygonClipPageBytes;
		this.groupClipPageBytes += other.groupClipPageBytes;
		this.groupPageBytes += other.groupPageBytes;
		this.cacheBytes += other.cacheBytes;
		this.cacheHits += other.cacheHits;
		this.cacheMisses += other.cacheMisses;
		this.dynamicStyles += other.dynamicStyles;
		this.binNanos += other.binNanos;
		this.sortNanos += other.sortNanos;
		this.sweepNanos += other.sweepNanos;
		this.cacheNanos += other.cacheNanos;
	}

	/** Vector styles drawn, excluding hidden and culled styles and styles dropped when reserving their data. This frame. */
	vectorStyles (): number {
		return this.cacheHits + this.cacheMisses + this.dynamicStyles;
	}

	/** Average segment checks per shaded vector pixel. This frame. */
	segmentsPerPixel (): number {
		return this.vectorPixels > 0 ? this.segmentChecks / this.vectorPixels : 0;
	}

	/** Vector fragment work as equivalent fill pixels: the vector GPU work. This frame.
	 *
	 * See {@link binnedSegments} for the vector CPU work. */
	vectorWorkPixels (): number {
		return this.vectorPixels + this.segmentChecks / 3;
	}

	/** Total currently allocated data, feather, group clip, polygon clip, and group page texture bytes. */
	textureBytes (): number {
		return this.dataPageBytes + this.featherPageBytes + this.polygonClipPageBytes + this.groupClipPageBytes + this.groupPageBytes;
	}
}
