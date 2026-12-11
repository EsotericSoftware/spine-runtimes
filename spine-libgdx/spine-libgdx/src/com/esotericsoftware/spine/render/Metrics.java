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

/** Live rendering diagnostics. Values require {@link RenderSettings#RENDER_METRICS}, except memory byte totals (all but
 * {@link #uploadBytes}). Counters cover either the skeletons and shapes drawn since the last plans rendered, the current frame,
 * or the current allocations. */
public class Metrics {
	/** Shape attachments omitted because shapes or clipping them was unavailable, and feathered path styles omitted by
	 * {@link RenderConfig.PathFeathers#OMIT}. */
	public int unsupportedShapes;

	/** Draws whose blend mode the backend doesn't support ({@link RenderConfig#blendModes}), drawn as normal. */
	public int unsupportedBlends;

	/** Groups and their content omitted during recording because a clip was unavailable. */
	public int unsupportedGroups;

	/** Combined group and special blend mode buffers dropped by render target limits, budgets, or unavailable clipping, and
	 * special blend modes drawn with their fallback because their backdrop copy was over budget. */
	public int droppedGroupBuffers;

	/** Group clips dropped by size or atlas limits, or because a parent clip was dropped. */
	public int droppedGroupClips;

	/** Shape styles, buffered feathers, and polygon clips dropped by resource limits, including dashed strokes over 1024 dashes.
	 * This frame. */
	public int droppedVectorContent;

	/** Vector content dropped by feather atlas limits, subset of {@link #droppedVectorContent}. This frame. */
	public int droppedFeathers;

	/** Vector content dropped by polygon clip atlas limits, subset of {@link #droppedVectorContent}. This frame. */
	public int droppedPolygonClips;

	/** Segments binned, excluding cache replays: the vector CPU work. This frame.
	 * <p>
	 * See {@link #vectorWorkPixels()} for the vector CPU work. */
	public int binnedSegments;

	/** Vector slabs drawn: quadrilaterals whose pixels each check the slab's segments. This frame. */
	public int slabs;

	/** Each slab's segment count, totaled: the content complexity. This frame. */
	public int slabSegments;

	/** Total segment checks performed by the fragment shader. This frame. */
	public float segmentChecks;

	/** The segments per pixel for the most expensive slab. Shapes that exceed 256 are dropped. This frame. */
	public int maxSegmentsPerPixel;

	/** Vector shaded fragments in pixels. This frame. */
	public float vectorPixels;

	/** Currently allocated bytes for vector mesh pages: CPU staging plus GPU vertex and index buffers. */
	public long meshBytes;

	/** Vector bytes uploaded: mesh vertices and data texture rows. This frame. */
	public long uploadBytes;

	/** Currently allocated bytes for data, feather, and polygon clip textures. */
	public long dataPageBytes, featherPageBytes, polygonClipPageBytes;

	/** Currently allocated bytes for group clip textures. */
	public long groupClipPageBytes;

	/** Currently allocated bytes for the pages of combined group buffers and special blend modes' backdrop copies. */
	public long groupPageBytes;

	/** Currently allocated bytes for cached segment lists and slab geometry. With a
	 * {@link com.esotericsoftware.spine.vector.BinCache}, only the compiler's private captures. */
	public long cacheBytes;

	/** Vector styles drawn from the cache. This frame. */
	public int cacheHits;

	/** Cacheable vector styles binned instead of drawn from the cache. Without animation, misses mean more distinct scales than
	 * the cache keeps or content too large to cache. This frame. */
	public int cacheMisses;

	/** Vector styles binned without a cache because their geometry is dynamic: deform, or weighted controls when the style isn't
	 * rigid. This frame. */
	public int dynamicStyles;

	/** Binning stage times, accumulated only when {@link RenderSettings#DEBUG_PROFILE} is true. Preparation time:
	 * <code>bin - sort - sweep</code>. Cache is the replay of cache hits, outside bin. This frame. */
	public long binNanos, sortNanos, sweepNanos, cacheNanos;

	public void set (Metrics other) {
		unsupportedShapes = other.unsupportedShapes;
		unsupportedBlends = other.unsupportedBlends;
		unsupportedGroups = other.unsupportedGroups;
		droppedGroupBuffers = other.droppedGroupBuffers;
		droppedGroupClips = other.droppedGroupClips;
		droppedVectorContent = other.droppedVectorContent;
		droppedFeathers = other.droppedFeathers;
		droppedPolygonClips = other.droppedPolygonClips;
		binnedSegments = other.binnedSegments;
		slabs = other.slabs;
		slabSegments = other.slabSegments;
		segmentChecks = other.segmentChecks;
		maxSegmentsPerPixel = other.maxSegmentsPerPixel;
		vectorPixels = other.vectorPixels;
		meshBytes = other.meshBytes;
		uploadBytes = other.uploadBytes;
		dataPageBytes = other.dataPageBytes;
		featherPageBytes = other.featherPageBytes;
		polygonClipPageBytes = other.polygonClipPageBytes;
		groupClipPageBytes = other.groupClipPageBytes;
		groupPageBytes = other.groupPageBytes;
		cacheBytes = other.cacheBytes;
		cacheHits = other.cacheHits;
		cacheMisses = other.cacheMisses;
		dynamicStyles = other.dynamicStyles;
		binNanos = other.binNanos;
		sortNanos = other.sortNanos;
		sweepNanos = other.sweepNanos;
		cacheNanos = other.cacheNanos;
	}

	/** Adds the other's values, except {@link #maxSegmentsPerPixel} uses the maximum. */
	public void add (Metrics other) {
		unsupportedShapes += other.unsupportedShapes;
		unsupportedBlends += other.unsupportedBlends;
		unsupportedGroups += other.unsupportedGroups;
		droppedGroupBuffers += other.droppedGroupBuffers;
		droppedGroupClips += other.droppedGroupClips;
		droppedVectorContent += other.droppedVectorContent;
		droppedFeathers += other.droppedFeathers;
		droppedPolygonClips += other.droppedPolygonClips;
		binnedSegments += other.binnedSegments;
		slabs += other.slabs;
		slabSegments += other.slabSegments;
		segmentChecks += other.segmentChecks;
		maxSegmentsPerPixel = Math.max(maxSegmentsPerPixel, other.maxSegmentsPerPixel);
		vectorPixels += other.vectorPixels;
		meshBytes += other.meshBytes;
		uploadBytes += other.uploadBytes;
		dataPageBytes += other.dataPageBytes;
		featherPageBytes += other.featherPageBytes;
		polygonClipPageBytes += other.polygonClipPageBytes;
		groupClipPageBytes += other.groupClipPageBytes;
		groupPageBytes += other.groupPageBytes;
		cacheBytes += other.cacheBytes;
		cacheHits += other.cacheHits;
		cacheMisses += other.cacheMisses;
		dynamicStyles += other.dynamicStyles;
		binNanos += other.binNanos;
		sortNanos += other.sortNanos;
		sweepNanos += other.sweepNanos;
		cacheNanos += other.cacheNanos;
	}

	/** Vector styles drawn, excluding hidden and culled styles and styles dropped when reserving their data. This frame. */
	public int vectorStyles () {
		return cacheHits + cacheMisses + dynamicStyles;
	}

	/** Average segment checks per shaded vector pixel. This frame. */
	public float segmentsPerPixel () {
		return vectorPixels > 0 ? segmentChecks / vectorPixels : 0;
	}

	/** Vector fragment work as equivalent fill pixels: the vector GPU work. This frame.
	 * <p>
	 * See {@link #binnedSegments} for the vector CPU work. */
	public float vectorWorkPixels () {
		return vectorPixels + segmentChecks / 3;
	}

	/** Total currently allocated data, feather, group clip, polygon clip, and group page texture bytes. */
	public long textureBytes () {
		return dataPageBytes + featherPageBytes + polygonClipPageBytes + groupClipPageBytes + groupPageBytes;
	}
}
