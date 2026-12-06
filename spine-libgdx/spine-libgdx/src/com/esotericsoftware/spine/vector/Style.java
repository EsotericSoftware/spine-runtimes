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

import com.badlogic.gdx.graphics.Color;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.BlendMode;
import com.esotericsoftware.spine.SlotData;
import com.esotericsoftware.spine.SlotPose;
import com.esotericsoftware.spine.vector.Paint.PaintType;

/** Base fill or stroke style, drawn in attachment order. Setters update setup data and, for keyable values, the style block.
 * {@link SlotPose#setBlockValue(int, float)} writes per-slot values. */
abstract public class Style {
	/** Block offsets of the keyable properties common to all styles, relative to {@link #getOffset()}. */
	static public final int VISIBLE = 0, R = 1, G = 2, B = 3, A = 4;
	/** Block offsets relative to {@link #getTrimOffset()}. */
	static public final int TRIM_START = 0, TRIM_END = 1, TRIM_OFFSET = 2;

	String name = "";
	boolean visible = true;
	final Color color = new Color(1, 1, 1, 1);
	@Null BlendMode blend;
	@Null Paint gradient, texture;
	@Null Trim trim;
	@Null Feather feather;
	boolean local = true;
	@Null int[] contours;
	boolean rotated;
	int bone = -1;

	ShapeAttachment attachment;
	int offset = -1;
	int trimOffset = -1, featherOffset = -1, stopsOffset = -1, sequenceOffset = -1;
	long contoursHash; // 0 isn't reserved for null: test null separately.
	final float[] bounds = new float[4];

	public Style () {
	}

	public Style (Style other) {
		name = other.name;
		visible = other.visible;
		color.set(other.color);
		blend = other.blend;
		gradient = other.gradient == null ? null : new Paint(other.gradient);
		texture = other.texture == null ? null : new Paint(other.texture);
		trim = other.trim == null ? null : new Trim(other.trim);
		feather = other.feather == null ? null : new Feather(other.feather);
		local = other.local;
		if (other.contours != null) {
			contours = Arrays.copyOf(other.contours, other.contours.length);
			contoursHash = hash(contours);
		}
		rotated = other.rotated;
		bone = other.bone;
	}

	int layout (int offset) {
		this.offset = offset;
		return offset + A + 1;
	}

	int layoutTail (int offset) {
		if (trim != null) {
			trimOffset = offset;
			offset += TRIM_OFFSET + 1;
		} else
			trimOffset = -1;
		featherOffset = feather == null ? -1 : offset++;
		if (gradient != null && gradient.stops.length > 0) {
			stopsOffset = offset;
			offset += gradient.stops.length;
		} else
			stopsOffset = -1;
		sequenceOffset = texture == null || texture.sequence == null || !texture.sequence.hasPathSuffix() ? -1 : offset++;
		return offset;
	}

	void write (float[] block) {
		int i = offset;
		block[i + VISIBLE] = visible ? 1 : 0;
		block[i + R] = color.r;
		block[i + G] = color.g;
		block[i + B] = color.b;
		block[i + A] = color.a;
		if (trimOffset != -1) {
			block[trimOffset + TRIM_START] = trim.start;
			block[trimOffset + TRIM_END] = trim.end;
			block[trimOffset + TRIM_OFFSET] = trim.offset;
		}
		if (featherOffset != -1) block[featherOffset] = feather.strength;
		if (stopsOffset != -1) System.arraycopy(gradient.stops, 0, block, stopsOffset, gradient.stops.length);
		if (sequenceOffset != -1) block[sequenceOffset] = texture.sequence.getSetupIndex();
	}

	/** The style name, unique within the attachment. */
	public String getName () {
		return name;
	}

	public void setName (String name) {
		if (name == null) throw new IllegalArgumentException("name cannot be null.");
		this.name = name;
	}

	public boolean getVisible () {
		return visible;
	}

	public void setVisible (boolean visible) {
		this.visible = visible;
		if (offset != -1) attachment.styleBlock[offset + VISIBLE] = visible ? 1 : 0;
	}

	/** The style's setup color, multiplied by the paints. Mutations don't reach the style block, use
	 * {@link #setColor(float, float, float, float)}. */
	public Color getColor () {
		return color;
	}

	public void setColor (float r, float g, float b, float a) {
		color.set(r, g, b, a);
		if (offset == -1) return;
		float[] block = attachment.styleBlock;
		int i = offset;
		block[i + R] = r;
		block[i + G] = g;
		block[i + B] = b;
		block[i + A] = a;
	}

	/** The blend mode used instead of the slot's {@link SlotPose#getBlendMode()}, or null for the slot's. A
	 * {@link BlendMode#isSimple() simple} mode. Not keyable. */
	public @Null BlendMode getBlend () {
		return blend;
	}

	public void setBlend (@Null BlendMode blend) {
		if (blend == BlendMode.hidden) throw new IllegalArgumentException("blend cannot be hidden.");
		if (blend != null && blend.isSpecial())
			throw new IllegalArgumentException("blend cannot be a special blend mode: " + blend);
		this.blend = blend;
		if (attachment != null) attachment.updateStyleFlags();
	}

	/** The linear, radial, focal radial, or conic paint multiplied with the {@link #getColor()} and {@link #getTexture()}, or
	 * null. */
	public @Null Paint getGradient () {
		return gradient;
	}

	/** Changes the style block layout: call {@link ShapeAttachment#updateStyleBlock()} after. */
	public void setGradient (@Null Paint gradient) {
		if (gradient != null && gradient.type == PaintType.texture)
			throw new IllegalArgumentException("gradient cannot be a texture paint.");
		this.gradient = gradient;
	}

	/** The texture paint multiplied with the {@link #getColor()} and {@link #getGradient()}, or null. */
	public @Null Paint getTexture () {
		return texture;
	}

	/** Changes the style block layout: call {@link ShapeAttachment#updateStyleBlock()} after. */
	public void setTexture (@Null Paint texture) {
		if (texture != null && texture.type != PaintType.texture)
			throw new IllegalArgumentException("texture must be a texture paint: " + texture.type);
		this.texture = texture;
	}

	/** The trim window, or null for the whole contours. */
	public @Null Trim getTrim () {
		return trim;
	}

	/** Changes the style block layout: call {@link ShapeAttachment#updateStyleBlock()} after. */
	public void setTrim (@Null Trim trim) {
		this.trim = trim;
	}

	/** The feather blur, or null for crisp edges. */
	public @Null Feather getFeather () {
		return feather;
	}

	/** Changes the style block layout: call {@link ShapeAttachment#updateStyleBlock()} after. */
	public void setFeather (@Null Feather feather) {
		this.feather = feather;
	}

	/** True if stroke widths, dash lengths, and the feather are in shape space, where bone scale affects them. Otherwise they are
	 * in world space, uniform despite bone scale or shear. */
	public boolean getLocal () {
		return local;
	}

	public void setLocal (boolean local) {
		this.local = local;
	}

	/** Indices into {@link ShapeAttachment#getContours()} of the contours the style paints, ascending and unique. Null paints
	 * every contour, an empty array paints nothing. Call {@link #setContours(int[])} after changing the values. */
	public @Null int[] getContours () {
		return contours;
	}

	public void setContours (@Null int[] contours) {
		this.contours = contours;
		contoursHash = contours == null ? 0 : hash(contours);
		if (attachment != null) attachment.updateStyle(this);
	}

	/** True if the style bins in vertical slabs: 90 degree binning is more efficient for its contours. */
	public boolean getRotated () {
		return rotated;
	}

	public void setRotated (boolean rotated) {
		this.rotated = rotated;
	}

	/** The index of the bone the style's contours are rigidly bound to: every control point of the contours is weighted 1 to it.
	 * -1 when not rigid. Ignored when the shape's controls are unweighted. */
	public int getBone () {
		return bone;
	}

	public void setBone (int bone) {
		this.bone = bone;
		if (attachment != null) attachment.updateStyle(this);
	}

	/** The style's offset in the attachment style block, assigned by {@link ShapeAttachment#updateStyleBlock()}. */
	public int getOffset () {
		return offset;
	}

	/** The trim properties offset in the style block, or -1. */
	public int getTrimOffset () {
		return trimOffset;
	}

	/** The feather strength's offset in the style block, or -1 when the style has no feather. */
	public int getFeatherOffset () {
		return featherOffset;
	}

	/** The offset in the style block of the gradient's first stop, or -1 when there is no gradient or it has no stops. Each stop
	 * is 5 values: position, r, g, b, a. */
	public int getStopsOffset () {
		return stopsOffset;
	}

	/** The offset in the style block of the texture's sequence frame index, or -1 when the texture has no frame sequence. */
	public int getSequenceOffset () {
		return sequenceOffset;
	}

	public void setTrimStart (float start) {
		trim.start = start;
		if (trimOffset != -1) attachment.styleBlock[trimOffset + TRIM_START] = start;
	}

	public void setTrimEnd (float end) {
		trim.end = end;
		if (trimOffset != -1) attachment.styleBlock[trimOffset + TRIM_END] = end;
	}

	public void setTrimOffset (float offset) {
		trim.offset = offset;
		if (trimOffset != -1) attachment.styleBlock[trimOffset + TRIM_OFFSET] = offset;
	}

	public void setFeatherStrength (float strength) {
		feather.strength = strength;
		if (featherOffset != -1) attachment.styleBlock[featherOffset] = strength;
	}

	public void setSequenceIndex (int index) {
		texture.sequence.setSetupIndex(index);
		if (sequenceOffset != -1) attachment.styleBlock[sequenceOffset] = index;
	}

	/** Sets a gradient stop. The stop count is not keyable. */
	public void setStop (int index, float position, float r, float g, float b, float a) {
		float[] stops = gradient.stops;
		int i = index * 5;
		stops[i] = position;
		stops[i + 1] = r;
		stops[i + 2] = g;
		stops[i + 3] = b;
		stops[i + 4] = a;
		if (stopsOffset == -1) return;
		float[] block = attachment.styleBlock;
		i += stopsOffset;
		block[i] = position;
		block[i + 1] = r;
		block[i + 2] = g;
		block[i + 3] = b;
		block[i + 4] = a;
	}

	static private long hash (int[] contours) {
		long hash = BinCacheEntry.hashInt(0xcbf29ce484222325L, contours.length);
		for (int c : contours)
			hash = BinCacheEntry.hashInt(hash, c);
		return hash;
	}
}
