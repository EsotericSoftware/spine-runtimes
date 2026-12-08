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

import { BlendMode } from "../BlendMode.js";
import type { SlotPose } from "../SlotPose.js";
import { Color, type NumberArrayLike, Utils } from "../Utils.js";
import type { Feather } from "./Feather.js";
import { Hash64 } from "./Hash64.js";
import { type Paint, PaintType } from "./Paint.js";
import type { ShapeAttachment } from "./ShapeAttachment.js";
import type { Trim } from "./Trim.js";

/** Base fill or stroke style, drawn in attachment order. Setters update setup data and, for keyable values, the style block.
 * {@link SlotPose.setBlockValue} writes per-slot values. */
export abstract class Style {
	/** Block indices of the keyable properties common to all styles, relative to {@link blockIndex}. */
	static readonly VISIBLE = 0;
	static readonly R = 1;
	static readonly G = 2;
	static readonly B = 3;
	static readonly A = 4;
	/** Block indices relative to {@link blockTrim}. */
	static readonly TRIM_START = 0;
	static readonly TRIM_END = 1;
	static readonly TRIM_OFFSET = 2;
	/** Block indices relative to {@link blockGradient}. */
	static readonly GRADIENT_OFFSET = 0;
	static readonly GRADIENT_STOPS = 1;
	/** Block indices relative to {@link blockTexture}. */
	static readonly TEXTURE_OFFSET_X = 0;
	static readonly TEXTURE_OFFSET_Y = 1;
	static readonly TEXTURE_SEQUENCE = 2;

	private _name = "";
	private visible = true;

	/** The style's setup color, multiplied by the paints. Mutations don't reach the style block, use {@link setColor}. */
	readonly color = new Color(1, 1, 1, 1);

	private blend: BlendMode | null = null;
	private _gradient: Paint | null = null;
	private _texture: Paint | null = null;

	/** The trim window, or null for the whole contours. Changing it changes the style block layout: call
	 * {@link ShapeAttachment.updateStyleBlock} after. */
	trim: Trim | null = null;

	/** The feather blur, or null for crisp edges. Changing it changes the style block layout: call
	 * {@link ShapeAttachment.updateStyleBlock} after. */
	feather: Feather | null = null;

	/** True if stroke widths, dash lengths, and the feather are in shape space, where bone scale affects them. Otherwise they are
	 * in world space, uniform despite bone scale or shear. */
	local = true;

	private contours: number[] | null = null;

	/** True if the style bins in vertical slabs: 90 degree binning is more efficient for its contours. */
	rotated = false;

	private bone = -1;

	/** The shape the style belongs to, set by {@link ShapeAttachment.updateStyleBlock}. */
	attachment: ShapeAttachment | null = null;

	/** The style's index in the attachment style block, assigned by {@link ShapeAttachment.updateStyleBlock}. */
	blockIndex = -1;

	/** The trim properties' index in the style block, or -1. */
	blockTrim = -1;

	/** The feather strength's index in the style block, or -1 when the style has no feather. */
	blockFeather = -1;

	/** The gradient properties' index in the style block, or -1 when there is no gradient. */
	blockGradient = -1;

	/** The texture properties' index in the style block, or -1 when there is no texture. */
	blockTexture = -1;

	/** Hash of the {@link getContours | contours}. 0 isn't reserved for null: test null separately.
	 * @internal */
	readonly contoursHash = new Hash64();

	/** The contours' bounds, minX,minY,maxX,maxY, derived by the shape. */
	readonly bounds = Utils.newFloatArray(4);

	protected copyStyleTo (style: Style) {
		style._name = this._name;
		style.visible = this.visible;
		style.color.setFromColor(this.color);
		style.blend = this.blend;
		style._gradient = this._gradient == null ? null : this._gradient.copy();
		style._texture = this._texture == null ? null : this._texture.copy();
		style.trim = this.trim == null ? null : this.trim.copy();
		style.feather = this.feather == null ? null : this.feather.copy();
		style.local = this.local;
		if (this.contours != null) {
			style.contours = this.contours.slice();
			Style.hash(style.contours, style.contoursHash);
		}
		style.rotated = this.rotated;
		style.bone = this.bone;
	}

	/** Returns a copy of the style. */
	abstract copy (): Style;

	/** Assigns the style's block indices starting at the specified index, returning the index after them. */
	layout (blockIndex: number): number {
		this.blockIndex = blockIndex;
		return blockIndex + Style.A + 1;
	}

	protected layoutTail (blockIndex: number): number {
		if (this.trim != null) {
			this.blockTrim = blockIndex;
			blockIndex += Style.TRIM_OFFSET + 1;
		} else
			this.blockTrim = -1;
		this.blockFeather = this.feather == null ? -1 : blockIndex++;
		if (this._gradient != null) {
			this.blockGradient = blockIndex;
			blockIndex += Style.GRADIENT_STOPS + this._gradient.stops.length;
		} else
			this.blockGradient = -1;
		if (this._texture != null) {
			this.blockTexture = blockIndex;
			blockIndex += Style.TEXTURE_SEQUENCE + 1;
		} else
			this.blockTexture = -1;
		return blockIndex;
	}

	/** Writes the style's setup values to the block at its indices. */
	write (block: NumberArrayLike) {
		const i = this.blockIndex;
		block[i + Style.VISIBLE] = this.visible ? 1 : 0;
		block[i + Style.R] = this.color.r;
		block[i + Style.G] = this.color.g;
		block[i + Style.B] = this.color.b;
		block[i + Style.A] = this.color.a;
		const trim = this.trim, feather = this.feather, gradient = this._gradient, texture = this._texture;
		if (this.blockTrim !== -1 && trim != null) {
			block[this.blockTrim + Style.TRIM_START] = trim.start;
			block[this.blockTrim + Style.TRIM_END] = trim.end;
			block[this.blockTrim + Style.TRIM_OFFSET] = trim.offset;
		}
		if (this.blockFeather !== -1 && feather != null) block[this.blockFeather] = feather.strength;
		if (this.blockGradient !== -1 && gradient != null) {
			block[this.blockGradient + Style.GRADIENT_OFFSET] = gradient.offset;
			Utils.arrayCopy(gradient.stops, 0, block, this.blockGradient + Style.GRADIENT_STOPS, gradient.stops.length);
		}
		if (this.blockTexture !== -1 && texture != null) {
			block[this.blockTexture + Style.TEXTURE_OFFSET_X] = texture.offsetX;
			block[this.blockTexture + Style.TEXTURE_OFFSET_Y] = texture.offsetY;
			block[this.blockTexture + Style.TEXTURE_SEQUENCE] = texture.sequence != null ? texture.sequence.setupIndex : 0;
		}
	}

	/** The style name, unique within the attachment. */
	get name (): string {
		return this._name;
	}

	set name (name: string) {
		if (name == null) throw new Error("name cannot be null.");
		this._name = name;
	}

	getVisible (): boolean {
		return this.visible;
	}

	setVisible (visible: boolean) {
		this.visible = visible;
		// biome-ignore lint/style/noNonNullAssertion: the index is set only when the style is in an attachment
		if (this.blockIndex !== -1) this.attachment!.styleBlock[this.blockIndex + Style.VISIBLE] = visible ? 1 : 0;
	}

	setColor (r: number, g: number, b: number, a: number) {
		this.color.set(r, g, b, a);
		if (this.blockIndex === -1) return;
		// biome-ignore lint/style/noNonNullAssertion: the index is set only when the style is in an attachment
		const block = this.attachment!.styleBlock;
		const i = this.blockIndex;
		block[i + Style.R] = r;
		block[i + Style.G] = g;
		block[i + Style.B] = b;
		block[i + Style.A] = a;
	}

	/** The blend mode used instead of the slot's {@link SlotPose.blendMode}, or null for the slot's. A
	 * {@link BlendMode.isSimple | simple} mode. Not keyable. */
	getBlend (): BlendMode | null {
		return this.blend;
	}

	setBlend (blend: BlendMode | null) {
		if (blend === BlendMode.Hidden) throw new Error("blend cannot be hidden.");
		if (blend != null && BlendMode.isSpecial(blend)) throw new Error(`blend cannot be a special blend mode: ${BlendMode[blend]}`);
		this.blend = blend;
		if (this.attachment != null) this.attachment.updateStyleFlags();
	}

	/** The linear, radial, focal radial, or conic paint multiplied with the {@link color} and {@link texture}, or null. Changing
	 * it changes the style block layout: call {@link ShapeAttachment.updateStyleBlock} after. */
	get gradient (): Paint | null {
		return this._gradient;
	}

	set gradient (gradient: Paint | null) {
		if (gradient != null && gradient.type === PaintType.Texture) throw new Error("gradient cannot be a texture paint.");
		this._gradient = gradient;
	}

	/** The texture paint multiplied with the {@link color} and {@link gradient}, or null. Changing it changes the style block
	 * layout: call {@link ShapeAttachment.updateStyleBlock} after. */
	get texture (): Paint | null {
		return this._texture;
	}

	set texture (texture: Paint | null) {
		if (texture != null && texture.type !== PaintType.Texture)
			throw new Error(`texture must be a texture paint: ${PaintType[texture.type]}`);
		this._texture = texture;
	}

	/** Indices into {@link ShapeAttachment.contours} of the contours the style paints, ascending and unique. Null paints every
	 * contour, an empty array paints nothing. Call {@link setContours} after changing the values. */
	getContours (): number[] | null {
		return this.contours;
	}

	setContours (contours: number[] | null) {
		this.contours = contours;
		if (contours == null)
			this.contoursHash.set(0, 0);
		else
			Style.hash(contours, this.contoursHash);
		if (this.attachment != null) this.attachment.updateStyle(this);
	}

	/** The index of the bone the style's contours are rigidly bound to: every control point of the contours is weighted 1 to it.
	 * -1 when not rigid. Ignored when the shape's controls are unweighted. */
	getBone (): number {
		return this.bone;
	}

	setBone (bone: number) {
		this.bone = bone;
		if (this.attachment != null) this.attachment.updateStyle(this);
	}

	setTrimStart (start: number) {
		// biome-ignore lint/style/noNonNullAssertion: requires a trim
		this.trim!.start = start;
		// biome-ignore lint/style/noNonNullAssertion: the index is set only when the style is in an attachment
		if (this.blockTrim !== -1) this.attachment!.styleBlock[this.blockTrim + Style.TRIM_START] = start;
	}

	setTrimEnd (end: number) {
		// biome-ignore lint/style/noNonNullAssertion: requires a trim
		this.trim!.end = end;
		// biome-ignore lint/style/noNonNullAssertion: the index is set only when the style is in an attachment
		if (this.blockTrim !== -1) this.attachment!.styleBlock[this.blockTrim + Style.TRIM_END] = end;
	}

	setTrimOffset (offset: number) {
		// biome-ignore lint/style/noNonNullAssertion: requires a trim
		this.trim!.offset = offset;
		// biome-ignore lint/style/noNonNullAssertion: the index is set only when the style is in an attachment
		if (this.blockTrim !== -1) this.attachment!.styleBlock[this.blockTrim + Style.TRIM_OFFSET] = offset;
	}

	setFeatherStrength (strength: number) {
		// biome-ignore lint/style/noNonNullAssertion: requires a feather
		this.feather!.strength = strength;
		// biome-ignore lint/style/noNonNullAssertion: the index is set only when the style is in an attachment
		if (this.blockFeather !== -1) this.attachment!.styleBlock[this.blockFeather] = strength;
	}

	setGradientOffset (offset: number) {
		// biome-ignore lint/style/noNonNullAssertion: requires a gradient
		this._gradient!.offset = offset;
		// biome-ignore lint/style/noNonNullAssertion: the index is set only when the style is in an attachment
		if (this.blockGradient !== -1) this.attachment!.styleBlock[this.blockGradient + Style.GRADIENT_OFFSET] = offset;
	}

	setTextureOffsetX (offsetX: number) {
		// biome-ignore lint/style/noNonNullAssertion: requires a texture
		this._texture!.offsetX = offsetX;
		// biome-ignore lint/style/noNonNullAssertion: the index is set only when the style is in an attachment
		if (this.blockTexture !== -1) this.attachment!.styleBlock[this.blockTexture + Style.TEXTURE_OFFSET_X] = offsetX;
	}

	setTextureOffsetY (offsetY: number) {
		// biome-ignore lint/style/noNonNullAssertion: requires a texture
		this._texture!.offsetY = offsetY;
		// biome-ignore lint/style/noNonNullAssertion: the index is set only when the style is in an attachment
		if (this.blockTexture !== -1) this.attachment!.styleBlock[this.blockTexture + Style.TEXTURE_OFFSET_Y] = offsetY;
	}

	setSequenceIndex (index: number) {
		// biome-ignore lint/style/noNonNullAssertion: requires a texture with a sequence
		this._texture!.sequence!.setupIndex = index;
		// biome-ignore lint/style/noNonNullAssertion: the index is set only when the style is in an attachment
		if (this.blockTexture !== -1) this.attachment!.styleBlock[this.blockTexture + Style.TEXTURE_SEQUENCE] = index;
	}

	/** Sets a gradient stop. The stop count is not keyable. */
	setStop (index: number, position: number, r: number, g: number, b: number, a: number) {
		// biome-ignore lint/style/noNonNullAssertion: requires a gradient
		const stops = this._gradient!.stops;
		let i = index * 5;
		stops[i] = position;
		stops[i + 1] = r;
		stops[i + 2] = g;
		stops[i + 3] = b;
		stops[i + 4] = a;
		if (this.blockGradient === -1) return;
		// biome-ignore lint/style/noNonNullAssertion: the index is set only when the style is in an attachment
		const block = this.attachment!.styleBlock;
		i += this.blockGradient + Style.GRADIENT_STOPS;
		block[i] = position;
		block[i + 1] = r;
		block[i + 2] = g;
		block[i + 3] = b;
		block[i + 4] = a;
	}

	private static hash (contours: number[], hash: Hash64) {
		hash.basis().hashInt(contours.length);
		for (const c of contours)
			hash.hashInt(c);
	}
}
