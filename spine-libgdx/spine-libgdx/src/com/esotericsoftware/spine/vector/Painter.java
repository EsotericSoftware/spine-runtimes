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

package com.esotericsoftware.spine.vector;

import com.badlogic.gdx.graphics.g2d.TextureAtlas.AtlasRegion;
import com.badlogic.gdx.graphics.g2d.TextureRegion;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.vector.Paint.Tile;

/** Writes a style's paint and feather records for {@link Binner}: {@link SlabPainter} into the data page, {@link PathPainter}
 * into the command values. */
abstract class Painter {
	static final int MAX_GRADIENT_STOPS = 16;
	static final float MAX_OFFSET = 1e6f;

	final Binner binner;

	Painter (Binner binner) {
		this.binner = binner;
	}

	/** @param blockPaint The paint's {@link Style#getBlockGradient()} or {@link Style#getBlockTexture()}. */
	abstract int paint (Paint paint, @Null TextureRegion region, float[] points, int anchor, float[] block, int blockPaint);

	/** Multiplies a gradient's record by the texture record written right after it, returning the style's paint record. */
	abstract int chain (int gradient, int texture);

	/** Returns the feather record of a cache hit, whose offset is the capture's, already in bin space. */
	abstract int feather (float strength, float binX, float binY);

	/** Returns the feather record with the offset of the anchors at {@code anchor}. */
	abstract int featherAnchored (float[] points, int anchor, float strength, boolean inner);

	static int anchorLength (Paint.PaintType type) {
		return type == Paint.PaintType.focalRadial || type == Paint.PaintType.texture ? 6 : 4;
	}

	/** True when the atlas packed the region's image rotated. */
	static boolean rotated (TextureRegion region) {
		return region instanceof AtlasRegion atlasRegion && atlasRegion.degrees == 90;
	}

	/** Limits a stop position or color to 0-1. Timeline curves can take them past their keys. */
	static float unit (float value) {
		return value < 0 ? 0 : value > 1 ? 1 : value;
	}

	/** Limits a paint offset and wraps periodic modes. */
	static float offset (float offset, Tile tile) {
		if (tile == Tile.clamp || tile == Tile.none)
			return offset != offset ? 0 : Math.max(-MAX_OFFSET, Math.min(offset, MAX_OFFSET));
		float period = tile == Tile.reflect ? 2 : 1;
		offset -= (float)Math.floor(offset / period) * period;
		return offset >= 0 && offset < period ? offset : 0; // NaN from infinity, or rounded up to the period.
	}

	static int stopCount (Paint paint) {
		int n = paint.stops.length / 5;
		return n > MAX_GRADIENT_STOPS ? MAX_GRADIENT_STOPS : n;
	}
}
