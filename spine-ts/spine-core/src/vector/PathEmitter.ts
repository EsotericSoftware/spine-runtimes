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
import type { Matrix4 } from "../Matrix4.js";
import type { CommandWriter } from "../render/CommandWriter.js";
import type { Metrics } from "../render/Metrics.js";
import { RenderCommands } from "../render/RenderCommands.js";
import { RenderSettings } from "../render/RenderSettings.js";
import type { RenderSnapshot } from "../render/RenderSnapshot.js";
import { MathUtils } from "../Utils.js";
import { Binner } from "./Binner.js";
import { PathPainter } from "./PathPainter.js";
import { ShapeCompiler } from "./ShapeCompiler.js";

const { NONE, PATH_QUADRATICS, PAINT_SOLID, FEATHER_SIGMA, FILL_PATH, FILL_PATH_PATH, FILL_PATH_PAINT, FILL_PATH_TEXTURE,
	FILL_PATH_BLEND, FILL_PATH_LIGHT, FILL_PATH_DARK, FILL_PATH_FEATHER, FILL_PATH_IMAGE } = RenderCommands;
const INT_MAX = 2147483647;

/** Emits {@link ShapeAttachment} styles as {@link RenderCommands.FILL_PATH} commands for {@link Shapes.Paths}: the
 * {@link ShapeCompiler} pipeline runs as for GPU shapes, with the binner handing each style's outline to {@link fill} to map to
 * world space. Driven by {@link RenderCompiler}: its public methods are cross-package plumbing, not a stable API. */
export class PathEmitter extends ShapeCompiler {
	private readonly pathPainter: PathPainter;
	private out: CommandWriter | null = null;
	private reach = 0;
	private pmaColors = false;
	private fills = 0;
	private blend = -1;
	private evictFrame = 0;

	/** @param omitFeathers True to omit feathered styles, see {@link PathFeathers.Omit}. */
	constructor (metrics: Metrics, omitFeathers: boolean) {
		const binner = new Binner();
		super(binner, new PathPainter(binner), metrics, true);
		this.pathPainter = this.painter as PathPainter;
		binner.pathEmitter = this;
		binner.maxDataFloats = INT_MAX; // Only BUDGET_SHAPE_SEGMENTS limits a shape.
		this.omitFeathers = omitFeathers;
	}

	/** Does nothing when the frame id is unchanged. */
	override beginFrame (frameId: number) {
		if (frameId === this.frameId) return;
		if (RenderSettings.RENDER_METRICS) this.metrics.droppedVectorContent = 0;
		if (frameId - this.evictFrame > RenderSettings.EVICT_IDLE_FRAMES) {
			this.evictFrame = frameId;
			this.evict(frameId);
		}
		super.beginFrame(frameId);
	}

	/** @param pmaColors True to emit premultiplied light and dark colors, and additive as normal with zero light alpha. */
	begin (out: CommandWriter, combined: Matrix4, viewportX: number, viewportY: number, viewportWidth: number,
		viewportHeight: number, pmaColors: boolean) {
		this.out = out;
		this.pathPainter.out = out;
		this.pmaColors = pmaColors;
		this.reach = 0;
		this.omitted = false;
		this.view(combined, viewportX, viewportY, viewportWidth, viewportHeight);
	}

	/** Appends the fills of a {@link RenderSnapshot.VECTOR} entry's styles, returning their count. With `styleStart` and
	 * `styleEnd`, only the styles from start to before end.
	 * @param blend The fills' blend, or -1 for the styles'. */
	shape (snapshot: RenderSnapshot, entry: number, blend: number, styleStart?: number, styleEnd?: number): number {
		if (styleStart !== undefined) {
			this.styleStart = styleStart;
			this.styleEnd = styleEnd ?? INT_MAX;
			const count = this.shape(snapshot, entry, blend);
			this.styleStart = 0;
			this.styleEnd = INT_MAX;
			return count;
		}
		const start = this.fills;
		this.blend = blend;
		this.compile(snapshot, entry);
		this.blend = -1;
		return this.fills - start;
	}

	/** Appends the fills of a shape clip source entry in its coverage color (its colors for luminance), returning their count.
	 * @returns -1, appending nothing, when content was dropped or an inverse clip's feathered style was omitted (an omitted style
	 *          must not pass inverse content unclipped): the clip then hides everything. A non-inverse clip clips to the styles
	 *          that remain. */
	coverage (snapshot: RenderSnapshot, entry: number, inverse: boolean, luminance: boolean): number {
		// biome-ignore lint/style/noNonNullAssertion: begin sets the writer.
		const out = this.out!;
		const start = this.fills, commandsSize = out.commandsSize, valuesSize = out.valuesSize;
		const reach = this.reach;
		const omitted = this.omitted;
		this.omitted = false;
		const complete = this.compileCoverage(snapshot, entry, luminance) && !(inverse && this.omitted);
		this.omitted ||= omitted;
		if (complete) return this.fills - start;
		this.fills = start;
		out.commandsSize = commandsSize;
		out.valuesSize = valuesSize;
		this.reach = reach;
		return -1;
	}

	/** Starts measuring a group's feather reach.
	 * @returns The enclosing group's reach so far, for {@link endGroup}. */
	beginGroup (): number {
		const outer = this.reach;
		this.reach = 0;
		return outer;
	}

	/** Ends a group, returning the largest 3 blur sigmas (world) of its feathers, which the enclosing group's reach includes.
	 * @param outer {@link beginGroup}'s value. */
	endGroup (outer: number): number {
		const inner = this.reach;
		this.reach = Math.max(outer, inner);
		return inner;
	}

	/** World units per view pixel, 0 without a view. */
	pixelSize (): number {
		const ppu = this.binner.pixelsPerUnit;
		return ppu > 0 ? 1 / ppu : 0;
	}

	/** True if content was omitted since {@link begin}: feathered styles with {@link PathFeathers.Omit}, shapes over the shape
	 * segment budget. */
	wasOmitted (): boolean {
		return this.omitted;
	}

	/** Releases the references to the last emit's attachments. */
	override clear () {
		super.clear();
		this.out = null;
		this.pathPainter.out = null;
	}

	/** Appends a style's outline as a world space fill, mapping its segments from bin space.
	 * @internal */
	fillPath (binner: Binner, s: Float32Array, count: number) {
		const painter = this.pathPainter;
		const paintTexture = painter.texture, image = painter.image;
		painter.texture = NONE;
		painter.image = -1;
		if (binner.drop) {
			this.omitted = true;
			binner.droppedContent++;
			if (RenderSettings.RENDER_METRICS) binner.metrics.droppedVectorContent++;
			return;
		}
		const bone = binner.bone;
		if (count === 0 || bone.degenerate || binner.shapeA <= 0) return;
		// biome-ignore lint/style/noNonNullAssertion: begin sets the writer.
		const out = this.out!;
		const a = bone.a, b = bone.b, c = bone.c, d = bone.d, tx = bone.worldX, ty = bone.worldY;

		const path = out.reserveValues(1 + (count / 6) * 8);
		let v = out.values;
		let o = path + 1, header = -1, contours = 0;
		let px = 0, py = 0;
		for (let i = 0; i < count; i += 6) {
			const x0 = s[i], y0 = s[i + 1];
			if (header === -1 || x0 !== px || y0 !== py) {
				if (header !== -1) v[header + 1] = (o - header - 2) >> 1;
				header = o;
				v[o] = PATH_QUADRATICS;
				v[o + 2] = a * x0 + b * y0 + tx;
				v[o + 3] = c * x0 + d * y0 + ty;
				o += 4;
				contours++;
			}
			const cx = s[i + 2], cy = s[i + 3];
			px = s[i + 4];
			py = s[i + 5];
			v[o] = a * cx + b * cy + tx;
			v[o + 1] = c * cx + d * cy + ty;
			v[o + 2] = a * px + b * py + tx;
			v[o + 3] = c * px + d * py + ty;
			o += 4;
		}
		v[header + 1] = (o - header - 2) >> 1;
		v[path] = contours;
		out.valuesSize = o;

		let paint = binner.paintRecord;
		if (paint !== -1) {
			if (v[paint] !== PAINT_SOLID) PathEmitter.matrix(v, paint, a, b, c, d, tx, ty);
			if (image !== -1) PathEmitter.matrix(v, image, a, b, c, d, tx, ty);
		} else if (binner.hasDark) { // Paths have no style record: a paint record carries it.
			paint = out.reserveValues(5);
			v = out.values;
			v[paint] = PAINT_SOLID;
			v[paint + 1] = binner.styleR;
			v[paint + 2] = binner.styleG;
			v[paint + 3] = binner.styleB;
			v[paint + 4] = binner.styleA;
		}
		const feather = binner.featherRecord;
		if (feather !== -1) {
			const ox = v[feather + 1], oy = v[feather + 2];
			v[feather] *= Math.sqrt(Math.abs(a * d - b * c));
			const strength = v[feather];
			v[feather + 1] = a * ox + b * oy;
			v[feather + 2] = c * ox + d * oy;
			this.reach = Math.max(this.reach, strength * FEATHER_SIGMA * 3);
		}

		const alpha = binner.shapeA, m = this.pmaColors ? alpha : 1;
		let light = MathUtils.rgba(MathUtils.pack255(binner.shapeR * m), MathUtils.pack255(binner.shapeG * m),
			MathUtils.pack255(binner.shapeB * m), MathUtils.pack255(alpha));
		const dark = binner.hasDark
			? MathUtils.rgba(MathUtils.pack255(binner.darkR * m), MathUtils.pack255(binner.darkG * m), MathUtils.pack255(binner.darkB * m), 0)
			: 0;
		let blend = binner.blendMode;
		if (blend === BlendMode.Additive && this.pmaColors) {
			blend = BlendMode.Normal;
			light = light & 0xffffff00 | (((light & 0xff) * (255 - binner.additive) + 127) / 255 | 0);
		}
		if (this.blend !== -1) blend = this.blend;
		const f = out.command(FILL_PATH);
		const commands = out.commands;
		commands[f + FILL_PATH_PATH] = path;
		commands[f + FILL_PATH_PAINT] = paint;
		commands[f + FILL_PATH_TEXTURE] = paintTexture;
		commands[f + FILL_PATH_BLEND] = blend;
		commands[f + FILL_PATH_LIGHT] = light;
		commands[f + FILL_PATH_DARK] = dark;
		commands[f + FILL_PATH_FEATHER] = feather;
		commands[f + FILL_PATH_IMAGE] = image;
		this.fills++;
	}

	private static matrix (v: Float32Array, paint: number, a: number, b: number, c: number, d: number, tx: number, ty: number) {
		const m = paint + PathPainter.MATRIX;
		const pa = v[m], pb = v[m + 1], pc = v[m + 2], pd = v[m + 3], px = v[m + 4], py = v[m + 5];
		v[m] = a * pa + b * pc;
		v[m + 1] = a * pb + b * pd;
		v[m + 2] = c * pa + d * pc;
		v[m + 3] = c * pb + d * pd;
		v[m + 4] = a * px + b * py + tx;
		v[m + 5] = c * px + d * py + ty;
	}
}
