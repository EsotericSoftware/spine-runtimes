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

import java.util.Arrays;

import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.attachments.Sequence;

/** A {@link Style#getGradient() gradient} or {@link Style#getTexture() texture} paint for a {@link Style} with anchors. */
public class Paint {
	PaintType type = PaintType.linear;
	Tile tile = Tile.clamp, tileX = Tile.clamp, tileY = Tile.clamp;
	float offset, offsetX, offsetY;
	float[] stops = {0, 1, 1, 1, 1, 1, 0, 0, 0, 1};
	int anchor;
	@Null String path;
	@Null Sequence sequence;

	public Paint () {
	}

	public Paint (Paint other) {
		type = other.type;
		tile = other.tile;
		tileX = other.tileX;
		tileY = other.tileY;
		offset = other.offset;
		offsetX = other.offsetX;
		offsetY = other.offsetY;
		stops = Arrays.copyOf(other.stops, other.stops.length);
		anchor = other.anchor;
		path = other.path;
		sequence = other.sequence == null ? null : new Sequence(other.sequence);
	}

	public PaintType getType () {
		return type;
	}

	public void setType (PaintType type) {
		if (type == null) throw new IllegalArgumentException("type cannot be null.");
		this.type = type;
	}

	/** Tiling for a gradient paint. */
	public Tile getTile () {
		return tile;
	}

	public void setTile (Tile tile) {
		if (tile == null) throw new IllegalArgumentException("tile cannot be null.");
		this.tile = tile;
	}

	/** Tiling on X for a texture paint. */
	public Tile getTileX () {
		return tileX;
	}

	public void setTileX (Tile tileX) {
		if (tileX == null) throw new IllegalArgumentException("tileX cannot be null.");
		this.tileX = tileX;
	}

	/** Tiling on Y for a texture paint. */
	public Tile getTileY () {
		return tileY;
	}

	public void setTileY (Tile tileY) {
		if (tileY == null) throw new IllegalArgumentException("tileY cannot be null.");
		this.tileY = tileY;
	}

	/** Setup shift for a gradient paint before tiling, where 1 is the ramp's length. Positive is toward the linear end point,
	 * outward for radial and focal radial, and counterclockwise (y up) for conic. */
	public float getOffset () {
		return offset;
	}

	public void setOffset (float offset) {
		this.offset = offset;
	}

	/** Setup shift on X for a texture paint before tiling, where 1 is the image's width. Positive is toward the U axis point. */
	public float getOffsetX () {
		return offsetX;
	}

	public void setOffsetX (float offsetX) {
		this.offsetX = offsetX;
	}

	/** Setup shift on Y for a texture paint before tiling, where 1 is the image's height. Positive is toward the V axis point. */
	public float getOffsetY () {
		return offsetY;
	}

	public void setOffsetY (float offsetY) {
		this.offsetY = offsetY;
	}

	/** Setup stops of a gradient, up to 16 position,r,g,b,a groups. Positions are 0 to 1 and don't decrease. Colors are straight
	 * alpha. Changing the count changes the style block layout. */
	public float[] getStops () {
		return stops;
	}

	public void setStops (float[] stops) {
		if (stops == null) throw new IllegalArgumentException("stops cannot be null.");
		if (stops.length % 5 != 0) throw new IllegalArgumentException("stops length must be a multiple of 5: " + stops.length);
		if (stops.length > Painter.MAX_GRADIENT_STOPS * 5)
			throw new IllegalArgumentException("stops cannot exceed " + Painter.MAX_GRADIENT_STOPS + ": " + stops.length / 5);
		this.stops = stops;
	}

	/** The offset in the {@link ShapeAttachment} world vertices of the paint's first anchor point. See {@link PaintType} for the
	 * points. */
	public int getAnchor () {
		return anchor;
	}

	public void setAnchor (int anchor) {
		this.anchor = anchor;
	}

	/** The name used to find the {@link #getSequence()} regions for {@link PaintType#texture}. */
	public @Null String getPath () {
		return path;
	}

	public void setPath (@Null String path) {
		this.path = path;
	}

	/** The sequence that provides texture regions for a texture paint. */
	public @Null Sequence getSequence () {
		return sequence;
	}

	public void setSequence (@Null Sequence sequence) {
		this.sequence = sequence;
	}

	/** Anchor points:
	 * <ul>
	 * <li>linear start and end,
	 * <li>radial center and a point on the radius,
	 * <li>focal radial center, a point on the radius, and the focal point,
	 * <li>conic center and the direction of angle 0,
	 * <li>texture origin, U axis point, and V axis point.
	 * </ul>
	 */
	static public enum PaintType {
		linear, radial, focalRadial, conic, texture;

		static public final PaintType[] values = values();
	}

	/** How a paint continues outside its 0 to 1 range: a gradient past its end points, a texture past its edges. None draws
	 * nothing there, and nothing at all for degenerate anchors (coincident linear points, a zero radius, collinear texture
	 * points). */
	static public enum Tile {
		clamp, repeat, reflect, none;

		static public final Tile[] values = values();
	}
}
