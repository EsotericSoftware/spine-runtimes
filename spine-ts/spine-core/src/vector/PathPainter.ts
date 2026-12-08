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

import type { CommandWriter } from "../render/CommandWriter.js";
import { RenderCommands } from "../render/RenderCommands.js";
import type { TextureRegion } from "../Texture.js";
import { MathUtils, type NumberArrayLike } from "../Utils.js";
import type { Binner } from "./Binner.js";
import { type Paint, PaintType, Tile } from "./Paint.js";
import { Painter } from "./Painter.js";
import { ShapeCompiler } from "./ShapeCompiler.js";
import { Style } from "./Style.js";

/** The paint space to world 2x3, after a paint's kind. */
const MATRIX = 1, MATRIX_SIZE = 6;

/** Writes paint and feather records into the values for {@link PathEmitter} in bin space, which the fill maps to world.
 * @internal */
export class PathPainter extends Painter {
	/** The paint space to world 2x3, after a paint's kind. */
	static readonly MATRIX = MATRIX;
	static readonly MATRIX_SIZE = MATRIX_SIZE;
	/** The most bin units a linear offset translates the 2x3, for float precision. The rest moves the points. */
	static readonly MAX_TRANSLATION = 65536;

	/** Set before painting. */
	out: CommandWriter | null = null;
	/** The last IMAGE paint's texture as `~object`. */
	texture = RenderCommands.NONE;
	/** The IMAGE paint chained to the last gradient. */
	image = -1;

	private readonly stopValues = new Float32Array(Painter.MAX_GRADIENT_STOPS * 5);
	private readonly doubled = new Float32Array(Painter.MAX_GRADIENT_STOPS * 10);
	private readonly rampValues = new Float32Array(RenderCommands.MAX_PAINT_STOPS * 5);
	private stopCount = 0;
	private rampCount = 0;
	private rampTile = 0;

	constructor (binner: Binner) {
		super(binner);
	}

	chain (gradient: number, texture: number): number {
		this.image = texture;
		// biome-ignore lint/style/noNonNullAssertion: set before painting.
		const v = this.out!.values;
		const i = texture + MATRIX + MATRIX_SIZE + 12; // The gradient's stops carry the dark path's style color.
		v[i] = 1;
		v[i + 1] = 1;
		v[i + 2] = 1;
		v[i + 3] = 1;
		return gradient;
	}

	paint (paint: Paint, region: TextureRegion | null, points: NumberArrayLike, p: number, block: NumberArrayLike,
		blockPaint: number): number {
		// biome-ignore lint/style/noNonNullAssertion: set before painting.
		const binner = this.binner, out = this.out!, E30 = ShapeCompiler.E30;
		let ax = points[p], ay = points[p + 1];
		let o: number;
		switch (paint.type) {
			case PaintType.Linear: {
				const dx = points[p + 2] - ax, dy = points[p + 3] - ay;
				const offset = Painter.offset(block[blockPaint + Style.GRADIENT_OFFSET], paint.tile);
				let fold = offset;
				const limit = 2 + PathPainter.MAX_TRANSLATION / Math.sqrt(dx * dx + dy * dy);
				if (Math.abs(offset) > limit) fold = offset < 0 ? -limit : limit;
				o = PathPainter.begin(out, RenderCommands.PAINT_LINEAR, 4);
				const v = out.values;
				v[o + MATRIX + 4] = fold * dx;
				v[o + MATRIX + 5] = fold * dy;
				let bx = points[p + 2], by = points[p + 3];
				if (fold !== offset) {
					const rest = offset - fold, rx = rest * dx, ry = rest * dy;
					ax += rx;
					ay += ry;
					bx += rx;
					by += ry;
				}
				const i = o + MATRIX + MATRIX_SIZE;
				v[i] = ax;
				v[i + 1] = ay;
				v[i + 2] = bx;
				v[i + 3] = by;
				this.stops(out, paint, block, blockPaint, true);
				break;
			}
			case PaintType.Radial: {
				const dx = points[p + 2] - ax, dy = points[p + 3] - ay;
				o = this.radial(out, ax, ay, Math.sqrt(dx * dx + dy * dy), paint, block, blockPaint);
				break;
			}
			case PaintType.FocalRadial: {
				const dx = points[p + 2] - ax, dy = points[p + 3] - ay;
				const radius = Math.sqrt(dx * dx + dy * dy);
				let fx = points[p + 4], fy = points[p + 5];
				if (!(radius > E30) || (fx === ax && fy === ay)) {
					o = this.radial(out, ax, ay, radius, paint, block, blockPaint);
					break;
				}
				const ex = (ax - fx) / radius, ey = (ay - fy) / radius, e2 = ex * ex + ey * ey;
				if (e2 > 1 - ShapeCompiler.E4) {
					const s = Math.sqrt((1 - ShapeCompiler.E4) / e2);
					fx = ax - ex * s * radius;
					fy = ay - ey * s * radius;
				}
				const scale = this.ramp(paint, block, blockPaint);
				if (!(radius * scale > E30)) { // Offset past -1: degenerate.
					o = PathPainter.begin(out, RenderCommands.PAINT_RADIAL, 3);
					const v = out.values;
					const i = o + MATRIX + MATRIX_SIZE;
					v[i] = ax;
					v[i + 1] = ay;
					v[i + 2] = 0;
				} else {
					o = PathPainter.begin(out, RenderCommands.PAINT_FOCAL, 5);
					const v = out.values;
					const i = o + MATRIX + MATRIX_SIZE;
					v[i] = fx + (ax - fx) * scale;
					v[i + 1] = fy + (ay - fy) * scale;
					v[i + 2] = radius * scale;
					v[i + 3] = fx;
					v[i + 4] = fy;
				}
				this.writeRamp(out);
				break;
			}
			case PaintType.Conic: {
				const turn = Painter.offset(block[blockPaint + Style.GRADIENT_OFFSET], Tile.Repeat) * MathUtils.PI2;
				o = PathPainter.begin(out, RenderCommands.PAINT_CONIC, 4);
				const v = out.values;
				if (turn !== 0) {
					const cos = Math.cos(turn), sin = Math.sin(turn);
					const m = o + MATRIX;
					v[m] = cos;
					v[m + 1] = -sin;
					v[m + 2] = sin;
					v[m + 3] = cos;
					v[m + 4] = ax - cos * ax + sin * ay;
					v[m + 5] = ay - sin * ax - cos * ay;
				}
				const i = o + MATRIX + MATRIX_SIZE;
				v[i] = ax;
				v[i + 1] = ay;
				v[i + 2] = points[p + 2] - ax;
				v[i + 3] = points[p + 3] - ay;
				this.stops(out, paint, block, blockPaint, false);
				break;
			}
			default: { // Texture.
				// biome-ignore lint/style/noNonNullAssertion: a texture paint has a region.
				region = region!;
				const a = points[p + 2] - ax, c = points[p + 3] - ay;
				const b = points[p + 4] - ax, d = points[p + 5] - ay;
				const det = a * d - b * c, invDet = Math.abs(det) > E30 ? 1 / det : 0;
				let ia = d * invDet, ib = -b * invDet, ic = -c * invDet, id = a * invDet;
				let s0 = region.u, s1 = region.u2; // V flipped: shape space is y-up, region v is the image top.
				let tileS: number = paint.tileX, tileT: number = paint.tileY;
				let s = Painter.offset(block[blockPaint + Style.TEXTURE_OFFSET_X], paint.tileX);
				let t = Painter.offset(block[blockPaint + Style.TEXTURE_OFFSET_Y], paint.tileY);
				if (Painter.rotated(region)) {
					let temp = ia;
					ia = ic;
					ic = temp;
					temp = ib;
					ib = id;
					id = temp;
					s0 = s1;
					s1 = region.u;
					tileS = tileT;
					tileT = paint.tileX;
					temp = s;
					s = t;
					t = temp;
				}
				o = PathPainter.begin(out, RenderCommands.PAINT_IMAGE, 16);
				const v = out.values;
				const i = o + MATRIX + MATRIX_SIZE;
				v[i] = ia;
				v[i + 1] = ib;
				v[i + 2] = ic;
				v[i + 3] = id;
				v[i + 4] = -ia * ax - ib * ay - s;
				v[i + 5] = -ic * ax - id * ay - t;
				v[i + 6] = s0;
				v[i + 7] = region.v2;
				v[i + 8] = s1;
				v[i + 9] = region.v;
				v[i + 10] = tileS;
				v[i + 11] = tileT;
				if (binner.hasDark) {
					v[i + 12] = binner.styleR;
					v[i + 13] = binner.styleG;
					v[i + 14] = binner.styleB;
					v[i + 15] = binner.styleA;
				} else {
					v[i + 12] = 1;
					v[i + 13] = 1;
					v[i + 14] = 1;
					v[i + 15] = 1;
				}
				this.texture = ~out.object(region.texture);
			}
		}
		return o;
	}

	private radial (out: CommandWriter, cx: number, cy: number, radius: number, paint: Paint, block: NumberArrayLike,
		blockPaint: number): number {
		const scale = this.ramp(paint, block, blockPaint);
		const o = PathPainter.begin(out, RenderCommands.PAINT_RADIAL, 3);
		const v = out.values;
		const i = o + MATRIX + MATRIX_SIZE;
		v[i] = cx;
		v[i + 1] = cy;
		v[i + 2] = radius * scale;
		this.writeRamp(out);
		return o;
	}

	private stops (out: CommandWriter, paint: Paint, block: NumberArrayLike, blockPaint: number, tile: boolean) {
		this.limitStops(paint, block, blockPaint);
		const count = this.stopCount;
		let o = out.reserveValues((tile ? 2 : 1) + count * 5);
		const v = out.values;
		if (tile) v[o++] = paint.tile;
		v[o++] = count;
		v.set(this.stopValues.subarray(0, count * 5), o);
	}

	private limitStops (paint: Paint, block: NumberArrayLike, blockPaint: number) {
		const binner = this.binner, stops = this.stopValues, unit = Painter.unit;
		const count = Painter.stopCount(paint);
		let sr = 1, sg = 1, sb = 1, sa = 1;
		if (binner.hasDark) {
			sr = binner.styleR;
			sg = binner.styleG;
			sb = binner.styleB;
			sa = binner.styleA;
		}
		let position = 0;
		for (let i = 0, s = 0; i < count; i++, s += 5) {
			const b = blockPaint + Style.GRADIENT_STOPS + i * 5;
			position = Math.max(unit(block[b]), position);
			stops[s] = position;
			stops[s + 1] = unit(block[b + 1]) * sr;
			stops[s + 2] = unit(block[b + 2]) * sg;
			stops[s + 3] = unit(block[b + 3]) * sb;
			stops[s + 4] = unit(block[b + 4]) * sa;
		}
		this.stopCount = count;
	}

	/** Rewrites a radial or focal ramp for its offset into {@link ramp}, returning the scale for the end circle. Inserted stops
	 * interpolate straight colors, as canvases do. */
	private ramp (paint: Paint, block: NumberArrayLike, blockPaint: number): number {
		this.limitStops(paint, block, blockPaint);
		const stops = this.stopValues, ramp = this.rampValues;
		const n = this.stopCount;
		const tile = paint.tile;
		const offset = Painter.offset(block[blockPaint + Style.GRADIENT_OFFSET], tile);
		this.rampTile = tile;
		if (offset === 0) {
			ramp.set(stops.subarray(0, n * 5));
			this.rampCount = n;
			return 1;
		}
		this.rampCount = 0;
		switch (tile) {
			case Tile.Clamp:
			case Tile.None: {
				if (offset <= -1) {
					ramp.set(stops.subarray(0, n * 5));
					this.rampCount = n;
					return 0;
				}
				const scale = 1 + offset, inverse = 1 / scale;
				if (offset > 0) {
					if (tile === Tile.None) { // The hole.
						const hole = offset * inverse;
						this.addRgba(hole, stops[1], stops[2], stops[3], 0);
						this.addRgba(hole, stops[1], stops[2], stops[3], stops[4]);
					}
					for (let i = 0; i < n; i++)
						this.add((stops[i * 5] + offset) * inverse, stops, i * 5);
				} else {
					this.addColor(stops, n, 0, -offset, true);
					for (let i = 0; i < n; i++)
						if (stops[i * 5] > -offset) this.add((stops[i * 5] + offset) * inverse, stops, i * 5);
				}
				return scale;
			}
			case Tile.Repeat:
				this.rotate(stops, n, offset, true);
				return 1;
			default: { // Reflect.
				const doubled = this.doubled;
				for (let i = 0; i < n; i++) {
					const s = i * 5, d = (n * 2 - 1 - i) * 5;
					doubled.set(stops.subarray(s, s + 5), s);
					doubled[s] = stops[s] * 0.5;
					doubled.set(stops.subarray(s, s + 5), d);
					doubled[d] = 1 - stops[s] * 0.5;
				}
				this.rampTile = Tile.Repeat;
				this.rotate(doubled, n * 2, offset * 0.5, false);
				return 2;
			}
		}
	}

	/** The offset is 0 to 1 exclusive. Without a seam the ramp's end colors match. */
	private rotate (stops: Float32Array, n: number, offset: number, seam: boolean) {
		const start = 1 - offset;
		this.addColor(stops, n, 0, start, true);
		for (let i = 0; i < n; i++)
			if (stops[i * 5] > start) this.add(stops[i * 5] - start, stops, i * 5);
		if (seam) { // The last color, then the first, where the ramp wraps.
			const last = (n - 1) * 5;
			if (stops[last] < 1) this.add(offset, stops, last);
			if (stops[0] > 0) this.add(offset, stops, 0);
		}
		for (let i = 0; i < n; i++)
			if (stops[i * 5] < start) this.add(stops[i * 5] + offset, stops, i * 5);
		this.addColor(stops, n, 1, start, false);
	}

	/** Adds a stop of the source ramp's color at t, from the right (after a hard step there) or the left. */
	private addColor (stops: Float32Array, n: number, position: number, t: number, right: boolean) {
		let j = 0;
		while (j < n && (right ? stops[j * 5] <= t : stops[j * 5] < t))
			j++;
		if (j === 0 || j === n) {
			this.add(position, stops, j === 0 ? 0 : (n - 1) * 5);
			return;
		}
		const a = (j - 1) * 5, b = j * 5;
		const f = (t - stops[a]) / (stops[b] - stops[a]);
		this.addRgba(position, stops[a + 1] + (stops[b + 1] - stops[a + 1]) * f, stops[a + 2] + (stops[b + 2] - stops[a + 2]) * f,
			stops[a + 3] + (stops[b + 3] - stops[a + 3]) * f, stops[a + 4] + (stops[b + 4] - stops[a + 4]) * f);
	}

	private add (position: number, stops: Float32Array, s: number) {
		this.addRgba(position, stops[s + 1], stops[s + 2], stops[s + 3], stops[s + 4]);
	}

	/** Float error can put a position outside 0 to 1 or before the last stop. */
	private addRgba (position: number, r: number, g: number, b: number, a: number) {
		const ramp = this.rampValues;
		const o = this.rampCount++ * 5;
		position = Painter.unit(position);
		if (o > 0 && position < ramp[o - 5]) position = ramp[o - 5];
		ramp[o] = position;
		ramp[o + 1] = r;
		ramp[o + 2] = g;
		ramp[o + 3] = b;
		ramp[o + 4] = a;
	}

	private writeRamp (out: CommandWriter) {
		const count = this.rampCount;
		const o = out.reserveValues(2 + count * 5);
		const v = out.values;
		v[o] = this.rampTile;
		v[o + 1] = count;
		v.set(this.rampValues.subarray(0, count * 5), o + 2);
	}

	featherAnchored (points: NumberArrayLike, p: number, strength: number, inner: boolean): number {
		// biome-ignore lint/style/noNonNullAssertion: set before painting.
		const out = this.out!;
		const o = out.reserveValues(4);
		const v = out.values;
		v[o] = strength;
		v[o + 1] = points[p + 2] - points[p];
		v[o + 2] = points[p + 3] - points[p + 1];
		v[o + 3] = inner ? 1 : 0;
		return o;
	}

	feather (strength: number, binX: number, binY: number): number {
		throw new Error("Path feathers don't slide.");
	}

	private static begin (out: CommandWriter, kind: number, geometry: number): number {
		const o = out.reserveValues(1 + MATRIX_SIZE + geometry);
		const v = out.values;
		v[o] = kind;
		v[o + MATRIX] = 1;
		v[o + MATRIX + 1] = 0;
		v[o + MATRIX + 2] = 0;
		v[o + MATRIX + 3] = 1;
		v[o + MATRIX + 4] = 0;
		v[o + MATRIX + 5] = 0;
		return o;
	}
}
