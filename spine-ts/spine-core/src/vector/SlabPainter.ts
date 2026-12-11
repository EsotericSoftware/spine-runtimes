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

import type { TextureRegion } from "../Texture.js";
import { MathUtils, type NumberArrayLike } from "../Utils.js";
import type { Binner } from "./Binner.js";
import { type Paint, PaintType, Tile } from "./Paint.js";
import { Painter } from "./Painter.js";
import { ShapeCompiler } from "./ShapeCompiler.js";
import { Style } from "./Style.js";

/** Writes paint and feather records into the data page, in bin space, for the vector shader.
 * @internal */
export class SlabPainter extends Painter {
	/** A record's second texel links the record multiplying it, by texel offset: a gradient's w, a texture's x / 16, above the
	 * tiles. A feather page record's x is 16 when inverted (inner). */
	static readonly RECORD_LINEAR = 0;
	static readonly RECORD_RADIAL = 1;
	static readonly RECORD_FOCAL = 2;
	static readonly RECORD_CONIC = 3;
	static readonly RECORD_TEXTURE = 4;
	static readonly RECORD_FEATHER = 5;
	static readonly RECORD_FEATHER_WINDOW = 6;
	static readonly TEXTURE_FLOATS = 12;

	constructor (binner: Binner) {
		super(binner);
	}

	paint (paint: Paint, region: TextureRegion | null, points: NumberArrayLike, anchor: number, block: NumberArrayLike,
		blockPaint: number): number {
		const binner = this.binner, E30 = ShapeCompiler.E30;
		const p = anchor;
		let ax = points[p], ay = points[p + 1];
		switch (paint.type) {
			case PaintType.Linear: {
				const dx = points[p + 2] - ax, dy = points[p + 3] - ay, len2 = dx * dx + dy * dy;
				const invLen2 = len2 > E30 ? 1 / len2 : 0, offset = Painter.offset(block[blockPaint + Style.GRADIENT_OFFSET], paint.tile);
				ax += offset * dx;
				ay += offset * dy;
				const texel = binner.record();
				if (binner.rotated)
					binner.addData(ay, -ax, dy * invLen2, -dx * invLen2);
				else
					binner.addData(ax, ay, dx * invLen2, dy * invLen2);
				this.stops(SlabPainter.RECORD_LINEAR, paint, block, blockPaint);
				return texel;
			}
			case PaintType.Radial: {
				const dx = points[p + 2] - ax, dy = points[p + 3] - ay;
				return this.radial(ax, ay, Math.sqrt(dx * dx + dy * dy), paint, block, blockPaint);
			}
			case PaintType.FocalRadial: {
				const dx = points[p + 2] - ax, dy = points[p + 3] - ay;
				const radius = Math.sqrt(dx * dx + dy * dy);
				let fx = points[p + 4], fy = points[p + 5];
				if (!(radius > E30) || (fx === ax && fy === ay)) return this.radial(ax, ay, radius, paint, block, blockPaint);
				const texel = binner.record();
				const invR = 1 / radius;
				let ex = (ax - fx) * invR, ey = (ay - fy) * invR, e2 = ex * ex + ey * ey;
				if (e2 > 1 - ShapeCompiler.E4) {
					const s = Math.sqrt((1 - ShapeCompiler.E4) / e2);
					ex *= s;
					ey *= s;
					fx = ax - ex * radius;
					fy = ay - ey * radius;
					e2 = 1 - ShapeCompiler.E4;
				}
				const k = 1 - e2, offset = Painter.offset(block[blockPaint + Style.GRADIENT_OFFSET], paint.tile);
				if (binner.rotated)
					binner.addData(fy, -fx, invR, offset);
				else
					binner.addData(fx, fy, invR, offset);
				binner.addData(Painter.stopCount(paint) - 1, SlabPainter.RECORD_FOCAL, paint.tile, 0);
				if (binner.rotated)
					binner.addData(ey, -ex, 1 / k, k);
				else
					binner.addData(ex, ey, 1 / k, k);
				this.ramp(block, blockPaint + Style.GRADIENT_STOPS, Painter.stopCount(paint));
				return texel;
			}
			case PaintType.Conic: {
				let dx = points[p + 2] - ax, dy = points[p + 3] - ay;
				const turn = Painter.offset(block[blockPaint + Style.GRADIENT_OFFSET], Tile.Repeat) * MathUtils.PI2;
				if (turn !== 0) {
					const cos = Math.cos(turn), sin = Math.sin(turn), x = dx;
					dx = x * cos - dy * sin;
					dy = x * sin + dy * cos;
				}
				const texel = binner.record();
				if (binner.rotated)
					binner.addData(ay, -ax, dy, -dx);
				else
					binner.addData(ax, ay, dx, dy);
				this.stops(SlabPainter.RECORD_CONIC, paint, block, blockPaint);
				return texel;
			}
			default: { // Texture.
				// biome-ignore lint/style/noNonNullAssertion: a texture paint has a region.
				region = region!;
				let a = points[p + 2] - ax, c = points[p + 3] - ay;
				let b = points[p + 4] - ax, d = points[p + 5] - ay;
				let tx = ax, ty = ay;
				if (binner.rotated) {
					const ta = a, tb = b, ttx = tx;
					a = c;
					b = d;
					c = -ta;
					d = -tb;
					tx = ty;
					ty = -ttx;
				}
				const det = a * d - b * c, invDet = Math.abs(det) > E30 ? 1 / det : 0;
				let ia = d * invDet, ib = -b * invDet, ic = -c * invDet, id = a * invDet;
				// V flipped: shape space is y-up, region v is the image top.
				let u = region.u, du = region.u2 - u;
				const v = region.v2, dv = region.v - v;
				let tile = paint.tileX + paint.tileY * 4;
				let s = Painter.offset(block[blockPaint + Style.TEXTURE_OFFSET_X], paint.tileX);
				let t = Painter.offset(block[blockPaint + Style.TEXTURE_OFFSET_Y], paint.tileY);
				if (Painter.rotated(region)) {
					let temp = ia;
					ia = ic;
					ic = temp;
					temp = ib;
					ib = id;
					id = temp;
					temp = s;
					s = t;
					t = temp;
					u = region.u2;
					du = -du;
					tile = paint.tileY + paint.tileX * 4;
				}
				const texel = binner.record();
				binner.addData2(ia, ib, ic, id, tile, SlabPainter.RECORD_TEXTURE, u, v);
				binner.addData(du, dv, -ia * tx - ib * ty - s, -ic * tx - id * ty - t);
				return texel;
			}
		}
	}

	chain (gradient: number, texture: number): number {
		this.binner.data[((gradient + 1) << 2) + 3] = texture - gradient;
		return gradient;
	}

	private radial (cx: number, cy: number, radius: number, paint: Paint, block: NumberArrayLike, blockPaint: number): number {
		const binner = this.binner;
		const texel = binner.record();
		const invR = 1 / Math.max(radius, ShapeCompiler.E30), offset = Painter.offset(block[blockPaint + Style.GRADIENT_OFFSET], paint.tile);
		if (binner.rotated)
			binner.addData(cy, -cx, invR, offset);
		else
			binner.addData(cx, cy, invR, offset);
		this.stops(SlabPainter.RECORD_RADIAL, paint, block, blockPaint);
		return texel;
	}

	private stops (type: number, paint: Paint, block: NumberArrayLike, blockPaint: number) {
		const count = Painter.stopCount(paint);
		// Conic t is always 0 to 1, where every mode is clamp: none must not fade its seam.
		this.binner.addData(count - 1, type, type === SlabPainter.RECORD_CONIC ? Tile.Clamp : paint.tile, 0);
		this.ramp(block, blockPaint + Style.GRADIENT_STOPS, count);
	}

	private ramp (block: NumberArrayLike, index: number, count: number) {
		const binner = this.binner, unit = Painter.unit;
		let position = unit(block[index]), a = unit(block[index + 4]), m = a;
		let r = unit(block[index + 1]) * m, g = unit(block[index + 2]) * m, b = unit(block[index + 3]) * m;
		binner.addData(r, g, b, a);
		for (let i = 1; i < count; i++) {
			const o = index + i * 5;
			const position1 = Math.max(unit(block[o]), position), a1 = unit(block[o + 4]);
			m = a1;
			const r1 = unit(block[o + 1]) * m, g1 = unit(block[o + 2]) * m, b1 = unit(block[o + 3]) * m;
			const span = position1 - position;
			binner.addData2(position, 1 / (span > ShapeCompiler.E6 ? span : ShapeCompiler.E6), 0, 0, //
				r1 - r, g1 - g, b1 - b, a1 - a);
			position = position1;
			r = r1;
			g = g1;
			b = b1;
			a = a1;
		}
	}

	/** Writes a feather page record, mapped by {@link SlabCompiler.resolvePages}, ending the paint record's chain.
	 * @param paintRecord -1 for none. */
	featherPage (paintRecord: number, inner: boolean): number {
		const binner = this.binner;
		const texel = binner.record();
		binner.addData(0, 0, 0, 0);
		binner.addData2(inner ? 16 : 0, 0, 0, 0, 0, 0, 0, 0);
		if (paintRecord !== -1) {
			const data = binner.data;
			let record = paintRecord;
			if (data[((record + 1) << 2) + 1] < SlabPainter.RECORD_TEXTURE) { // A gradient.
				const link = ((record + 1) << 2) + 3;
				if (data[link] === 0) {
					data[link] = texel - record;
					return texel;
				}
				record += data[link] | 0;
			}
			data[(record + 1) << 2] += (texel - record) * 16;
		}
		return texel;
	}

	feather (strength: number, binX: number, binY: number): number {
		const texel = this.binner.record();
		this.binner.addData(strength, binX, binY, 0);
		return texel;
	}

	featherAnchored (points: NumberArrayLike, anchor: number, strength: number, inner: boolean): number {
		const binner = this.binner;
		const p = anchor;
		const offsetX = points[p + 2] - points[p], offsetY = points[p + 3] - points[p + 1];
		const texel = binner.record();
		if (binner.rotated)
			binner.addData(strength, offsetY, -offsetX, inner ? 1 : 0);
		else
			binner.addData(strength, offsetX, offsetY, inner ? 1 : 0);
		return texel;
	}

	/** The data floats of the paint's record. */
	static recordFloats (paint: Paint | null): number {
		if (paint == null) return 0;
		if (paint.type === PaintType.Texture) return SlabPainter.TEXTURE_FLOATS;
		let texels = Painter.stopCount(paint) * 2 + 1;
		if (paint.type === PaintType.FocalRadial) texels++;
		return texels * 4;
	}
}
