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

import { IntArray } from "../Arrays.js";
import { BlendMode } from "../BlendMode.js";
import { MathUtils, Utils } from "../Utils.js";
import { Marker } from "./Marker.js";
import { RenderCommands } from "./RenderCommands.js";

/** Internal. Appends {@link RenderCommands} records for {@link RenderCompiler} and its emitters. */
export class CommandWriter extends RenderCommands {
	private readonly passTargets = new IntArray();
	private clamping = false;
	private clampX = 0;
	private clampY = 0;
	private clampWidth = 0;
	private clampHeight = 0;

	/** Appends a record with zeroed fields, returning its offset. */
	command (op: number): number {
		const c = this.commandsSize, size = RenderCommands.size(op);
		if (this.commands.length < c + size) this.commands = Utils.grow(this.commands, c, size);
		const commands = this.commands;
		commands[c] = op;
		commands.fill(0, c + 1, c + size);
		this.commandsSize = c + size;
		return c;
	}

	/** @param keep Loads the target when an earlier pass of the product wrote it, else the pass clears what it samples. */
	passBegin (target: number, x: number, y: number, width: number, height: number, keep: boolean): number {
		let load = RenderCommands.DONT_CARE;
		if (keep) {
			if (this.passTargets.contains(target))
				load = RenderCommands.LOAD;
			else
				this.passTargets.add(target);
		}
		const p = this.command(RenderCommands.PASS_BEGIN);
		const commands = this.commands;
		commands[p + RenderCommands.PASS_TARGET] = target;
		commands[p + RenderCommands.PASS_LOAD] = load;
		commands[p + RenderCommands.PASS_REGION] = x;
		commands[p + RenderCommands.PASS_REGION + 1] = y;
		commands[p + RenderCommands.PASS_REGION + 2] = width;
		commands[p + RenderCommands.PASS_REGION + 3] = height;
		return p;
	}

	/** Grows a PASS_BEGIN's region to include a rect. */
	passRegion (pass: number, x: number, y: number, width: number, height: number) {
		const commands = this.commands;
		const r = pass + RenderCommands.PASS_REGION, x1 = Math.min(commands[r], x), y1 = Math.min(commands[r + 1], y);
		const x2 = Math.max(commands[r] + commands[r + 2], x + width), y2 = Math.max(commands[r + 1] + commands[r + 3], y + height);
		commands[r] = x1;
		commands[r + 1] = y1;
		commands[r + 2] = x2 - x1;
		commands[r + 3] = y2 - y1;
	}

	/** Scissors the states appended until {@link unclamp} to the rect: unscissored states get it as their scissor, others their
	 * scissor within it. For producer passes into a region of a shared target. */
	clamp (x: number, y: number, width: number, height: number) {
		this.clamping = true;
		this.clampX = x;
		this.clampY = y;
		this.clampWidth = width;
		this.clampHeight = height;
	}

	unclamp () {
		this.clamping = false;
	}

	/** Appends a DRAW state, bindings {@link NONE}. A {@link clamp} rect applies. */
	state (program: number, variant: number, blend: number, flags: number, viewportX: number, viewportY: number,
		viewportWidth: number, viewportHeight: number, uniforms: number): number {
		const t = this.statesSize;
		if (this.states.length < t + RenderCommands.STATE_SIZE) this.states = Utils.grow(this.states, t, RenderCommands.STATE_SIZE);
		this.statesSize = t + RenderCommands.STATE_SIZE;
		const states = this.states;
		states[t + RenderCommands.STATE_PROGRAM] = program;
		states[t + RenderCommands.STATE_VARIANT] = variant;
		states[t + RenderCommands.STATE_BLEND] = blend;
		states[t + RenderCommands.STATE_FLAGS] = flags;
		states[t + RenderCommands.STATE_VIEWPORT] = viewportX;
		states[t + RenderCommands.STATE_VIEWPORT + 1] = viewportY;
		states[t + RenderCommands.STATE_VIEWPORT + 2] = viewportWidth;
		states[t + RenderCommands.STATE_VIEWPORT + 3] = viewportHeight;
		states[t + RenderCommands.STATE_SCISSOR] = 0;
		states[t + RenderCommands.STATE_SCISSOR + 1] = 0;
		states[t + RenderCommands.STATE_SCISSOR + 2] = 0;
		states[t + RenderCommands.STATE_SCISSOR + 3] = 0;
		if (this.clamping) {
			if ((flags & RenderCommands.SCISSOR_MASK) === RenderCommands.SCISSOR_OFF)
				states[t + RenderCommands.STATE_FLAGS] = (flags & ~RenderCommands.SCISSOR_MASK) | RenderCommands.SCISSOR_RECT;
			states[t + RenderCommands.STATE_SCISSOR] = this.clampX;
			states[t + RenderCommands.STATE_SCISSOR + 1] = this.clampY;
			states[t + RenderCommands.STATE_SCISSOR + 2] = this.clampWidth;
			states[t + RenderCommands.STATE_SCISSOR + 3] = this.clampHeight;
		}
		states[t + RenderCommands.STATE_UNIFORMS] = uniforms;
		states[t + RenderCommands.STATE_DATA] = RenderCommands.NONE;
		states[t + RenderCommands.STATE_PAINT] = RenderCommands.NONE;
		states[t + RenderCommands.STATE_CLIP] = RenderCommands.NONE;
		states[t + RenderCommands.STATE_FEATHER] = RenderCommands.NONE;
		return t;
	}

	scissor (state: number, x: number, y: number, width: number, height: number) {
		if (this.clamping) {
			const x2 = Math.min(x + width, this.clampX + this.clampWidth), y2 = Math.min(y + height, this.clampY + this.clampHeight);
			x = Math.max(x, this.clampX);
			y = Math.max(y, this.clampY);
			width = Math.max(x2 - x, 0);
			height = Math.max(y2 - y, 0);
		}
		const states = this.states;
		states[state + RenderCommands.STATE_SCISSOR] = x;
		states[state + RenderCommands.STATE_SCISSOR + 1] = y;
		states[state + RenderCommands.STATE_SCISSOR + 2] = width;
		states[state + RenderCommands.STATE_SCISSOR + 3] = height;
	}

	/** Appends a DRAW with the state and geometry kind, texture {@link NONE}, geometry fields zeroed, draw order -1. */
	draw (state: number, geometry: number): number {
		const c = this.commandsSize;
		if (this.commands.length < c + RenderCommands.DRAW_SIZE) this.commands = Utils.grow(this.commands, c, RenderCommands.DRAW_SIZE);
		this.commandsSize = c + RenderCommands.DRAW_SIZE;
		const commands = this.commands;
		commands[c] = RenderCommands.DRAW;
		commands[c + RenderCommands.DRAW_STATE] = state;
		commands[c + RenderCommands.DRAW_TEXTURE] = RenderCommands.NONE;
		commands[c + RenderCommands.DRAW_GEOMETRY] = geometry;
		commands.fill(0, c + RenderCommands.DRAW_GEOMETRY + 1, c + RenderCommands.DRAW_ORDER);
		commands[c + RenderCommands.DRAW_ORDER] = -1;
		return c;
	}

	clearRegion (x: number, y: number, width: number, height: number, value: number) {
		const c = this.command(RenderCommands.CLEAR);
		const commands = this.commands;
		commands[c + RenderCommands.CLEAR_RECT] = x;
		commands[c + RenderCommands.CLEAR_RECT + 1] = y;
		commands[c + RenderCommands.CLEAR_RECT + 2] = width;
		commands[c + RenderCommands.CLEAR_RECT + 3] = height;
		commands[c + RenderCommands.CLEAR_VALUE] = MathUtils.floatToRawIntBits(value);
	}

	/** Reserves floats in {@link values}, returning the offset. */
	reserveValues (count: number): number {
		const v = this.valuesSize;
		if (this.values.length < v + count) this.values = Utils.grow(this.values, v, count);
		this.valuesSize = v + count;
		return v;
	}

	/** @internal */
	refreshArenas () {
		const items = this.objects;
		items[RenderCommands.OBJECT_VALUES] = this.values;
		items[RenderCommands.OBJECT_CLIP_POSITIONS] = this.clipPositions.items;
		items[RenderCommands.OBJECT_CLIP_UVS] = this.clipUvs.items;
		items[RenderCommands.OBJECT_CLIP_INDICES] = this.clipIndices.items;
	}

	/** Reserves a uniform block with the projection and zeros, returning its offset. */
	uniforms (projection: Float32Array): number {
		const u = this.reserveValues(RenderCommands.UNIFORMS_SIZE);
		const values = this.values;
		values.set(projection.length === 16 ? projection : projection.subarray(0, 16), u);
		values.fill(0, u + RenderCommands.UNIFORM_VIEWPORT, u + RenderCommands.UNIFORMS_SIZE);
		return u;
	}

	/** The {@link UNIFORM_FLAGS} preblend of a blend mode whose equation needs the program's output adjusted, else 0. */
	static preblend (blend: number): number {
		return blend === BlendMode.Lighten ? 1
			: blend === BlendMode.Darken ? 2 : blend === BlendMode.LinearBurn ? 3 : blend === BlendMode.Multiply2 ? 4 : 0;
	}

	/** Sets a block's viewport uniform: center x, y, half width, height. */
	viewport (uniforms: number, x: number, y: number, width: number, height: number) {
		const w = width * 0.5, h = height * 0.5;
		const values = this.values;
		values[uniforms + RenderCommands.UNIFORM_VIEWPORT] = x + w;
		values[uniforms + RenderCommands.UNIFORM_VIEWPORT + 1] = y + h;
		values[uniforms + RenderCommands.UNIFORM_VIEWPORT + 2] = w;
		values[uniforms + RenderCommands.UNIFORM_VIEWPORT + 3] = h;
	}

	vec4 (offset: number, x: number, y: number, z: number, w: number) {
		const values = this.values;
		values[offset] = x;
		values[offset + 1] = y;
		values[offset + 2] = z;
		values[offset + 3] = w;
	}

	/** Appends a group color pair, returning its offset.
	 * @internal */
	colors (r: number, g: number, b: number, a: number, darkR: number, darkG: number, darkB: number): number {
		const o = this.reserveValues(RenderCommands.COLOR_PAIR_SIZE);
		const values = this.values;
		values[o] = r;
		values[o + 1] = g;
		values[o + 2] = b;
		values[o + 3] = a;
		values[o + 4] = darkR;
		values[o + 5] = darkG;
		values[o + 6] = darkB;
		values[o + 7] = 0;
		return o;
	}

	/** Returns the object's index, adding it unless it is the last. */
	object (object: unknown): number {
		const index = this.objectsSize;
		const objects = this.objects;
		if (objects[index - 1] === object) return index - 1;
		objects[index] = object;
		this.objectsSize = index + 1;
		return index;
	}

	/** Appends the objects from `start` to `end`, returning the index of the first.
	 * @internal */
	addObjects (objects: unknown[], start: number, end: number): number {
		const index = this.objectsSize, count = end - start;
		const items = this.objects;
		for (let i = 0; i < count; i++)
			items[index + i] = objects[start + i];
		this.objectsSize = index + count;
		return index;
	}

	/** @internal */
	marker (): Marker {
		const index = this.markerCount++;
		if (this.markersUsed < this.markerCount) this.markersUsed = this.markerCount;
		return Marker.pooled(this.markers, index);
	}

	/** @internal */
	override clear () {
		super.clear();
		this.passTargets.clear();
		this.clamping = false;
	}
}
