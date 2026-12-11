#!/usr/bin/env npx -y tsx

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

// Measures the render compiler's CPU work for the benchmark scenes and dumps the command stream, like RenderBench.java in
// spine-libgdx-tests: tests/src/compare-render.ts diffs the dumps. Usage: RenderBench bench <spine root> [frames] or
// RenderBench dump <spine root> <scene> [frames].

import { readFileSync } from "node:fs";
import * as spine from "../src/index.js";

const WIDTH = 1280, HEIGHT = 720;

interface Scene {
	name: string, file: string, atlas: string | null, animation: string | null, time: number, count: number, cover: boolean,
	animate: boolean
}

const scenes: Scene[] = [
	{ name: "fullscreen", file: "tests/fixtures/export-copy/shapes.json", atlas: null, animation: "anim", time: 0.5, count: 1, cover: true, animate: false },
	{ name: "crowd", file: "tests/fixtures/export-copy/shapes.json", atlas: null, animation: "anim", time: 0, count: 20, cover: false, animate: true },
	{ name: "blend", file: "tests/fixtures/blend/blend-modes.json", atlas: null, animation: null, time: 0, count: 20, cover: false, animate: false },
	{ name: "clips", file: "tests/fixtures/render/group-clips.json", atlas: null, animation: null, time: 0, count: 20, cover: false, animate: false },
	{ name: "spineboy", file: "spine-ts/assets/spineboy-pro.json", atlas: "spine-ts/assets/spineboy-pma.atlas", animation: "walk", time: 0, count: 20, cover: false, animate: true },
];

/** Pages are 1024x1024 like RenderBench.java's mock textures, so UVs match (see HeadlessTest.ts). */
function loadAtlas (atlasPath: string): spine.TextureAtlas {
	const atlas = new spine.TextureAtlas(readFileSync(atlasPath, "utf8"));
	for (const page of atlas.pages) {
		page.width = 1024;
		page.height = 1024;
		page.setTexture(new spine.FakeTexture({} as HTMLImageElement));
	}
	for (const region of atlas.regions) {
		const page = region.page;
		region.u = region.x / page.width;
		region.v = region.y / page.height;
		if (region.degrees === 90) {
			region.u2 = (region.x + region.height) / page.width;
			region.v2 = (region.y + region.width) / page.height;
		} else {
			region.u2 = (region.x + region.width) / page.width;
			region.v2 = (region.y + region.height) / page.height;
		}
	}
	return atlas;
}

class Instance {
	readonly skeletons: spine.Skeleton[] = [];
	readonly states: spine.AnimationState[] = [];
	readonly projection = new spine.Matrix4();

	constructor (readonly scene: Scene, root: string) {
		let loader: spine.AttachmentLoaderAtlas;
		if (scene.atlas)
			loader = new spine.AttachmentLoaderAtlas(loadAtlas(`${root}/${scene.atlas}`));
		else {
			// Fixtures have no atlas: every region resolves to the same region of an example atlas, as in bench.js.
			const atlas = loadAtlas(`${root}/spine-ts/assets/spineboy-pma.atlas`);
			const goggles = atlas.findRegion("goggles");
			loader = new spine.AttachmentLoaderAtlas(atlas);
			loader.findRegion = () => goggles;
		}
		const data = new spine.SkeletonJson(loader).readSkeletonData(readFileSync(`${root}/${scene.file}`, "utf8"));
		for (let i = 0; i < scene.count; i++) {
			const skeleton = new spine.Skeleton(data);
			const state = new spine.AnimationState(new spine.AnimationStateData(data));
			if (scene.animation) state.setAnimation(0, scene.animation, true);
			state.update(Math.fround(scene.time + (scene.animate ? Math.fround(i * Math.fround(0.137)) : 0)));
			state.apply(skeleton);
			skeleton.updateWorldTransform(spine.Physics.update);
			this.skeletons.push(skeleton);
			this.states.push(state);
		}
		const offset = new spine.Vector2(), size = new spine.Vector2();
		this.skeletons[0].getBounds(offset, size, []);
		let cx: number, cy: number, zoom: number;
		if (scene.cover) {
			zoom = Math.fround(Math.min(size.x / WIDTH, size.y / HEIGHT) * 0.5);
			cx = offset.x + size.x / 2;
			cy = offset.y + size.y / 2;
		} else {
			const n = scene.count, columns = Math.ceil(Math.sqrt(n * WIDTH / HEIGHT)), rows = Math.ceil(n / columns);
			const cellW = Math.fround(size.x * 1.1), cellH = Math.fround(size.y * 1.1);
			for (let i = 0; i < n; i++) {
				const skeleton = this.skeletons[i];
				skeleton.x = Math.fround((i % columns) * cellW - offset.x);
				skeleton.y = Math.fround(Math.floor(i / columns) * cellH - offset.y);
				skeleton.updateWorldTransform(spine.Physics.update);
			}
			const totalW = columns * cellW, totalH = rows * cellH;
			cx = totalW / 2;
			cy = totalH / 2;
			zoom = Math.max(totalW / WIDTH, totalH / HEIGHT);
		}
		const halfW = WIDTH * zoom / 2, halfH = HEIGHT * zoom / 2;
		this.projection.ortho(cx - halfW, cx + halfW, cy - halfH, cy + halfH, 0, 1);
	}

	step (delta: number) {
		if (!this.scene.animate) return;
		for (let i = 0; i < this.skeletons.length; i++) {
			this.states[i].update(delta);
			this.states[i].apply(this.skeletons[i]);
			this.skeletons[i].updateWorldTransform(spine.Physics.update);
		}
	}
}

/** A typical WebGL2 / GLES 3 device, fixed so outputs don't depend on the machine. */
function capabilities () {
	return new spine.Capabilities(true, true, true, 16, 4096, true, true, true);
}

function compile (compiler: spine.RenderCompiler, instance: Instance, frame: number) {
	compiler.beginFrame(frame, frame * 16);
	compiler.begin();
	for (const skeleton of instance.skeletons) compiler.record(skeleton, null, null);
	for (let next = 0, count = compiler.unitCount(); next < count;) {
		next = compiler.plan(next, count, instance.projection, 0, 0, WIDTH, HEIGHT);
		compiler.emit();
	}
}

function count (commands: spine.RenderCommands): number[] {
	const RC = spine.RenderCommands, counts = [0, 0, 0, 0], c = commands.commands;
	for (let i = 0, n = commands.commandsSize; i < n; i += RC.size(c[i])) {
		switch (c[i]) {
			case RC.PASS_BEGIN: counts[0]++; break;
			case RC.DRAW: counts[1]++; break;
			case RC.UPLOAD:
				counts[2]++;
				counts[3] += c[i + RC.UPLOAD_COUNT] * 4;
				if (c[i + RC.UPLOAD_INDEX_COUNT] > 0) counts[3] += c[i + RC.UPLOAD_INDEX_COUNT] * 2;
				break;
		}
	}
	return counts;
}

function bench (root: string, frames: number) {
	const lines = ["scene       n   compile ms (median, p90)  passes  draws  uploads  upload KB"];
	for (const scene of scenes) {
		const instance = new Instance(scene, root);
		const compiler = new spine.RenderCompiler(spine.RenderConfig.gpu(capabilities()), 0);
		const warmup = 20, times: number[] = [];
		let counts: number[] = [];
		for (let frame = 0; frame < warmup + frames; frame++) {
			instance.step(1 / 60);
			const start = performance.now();
			compile(compiler, instance, frame);
			const end = performance.now();
			if (frame >= warmup) times.push(end - start);
			if (frame === 0) counts = count(compiler.getCommands());
			compiler.reset();
		}
		times.sort((a, b) => a - b);
		const median = times[Math.floor(frames / 2)], p90 = times[Math.floor(frames * 9 / 10)];
		lines.push(`${scene.name.padEnd(10)} ${String(scene.count).padStart(2)}   ${median.toFixed(3).padStart(6)} ${p90.toFixed(3).padStart(6)}`
			+ `                ${String(counts[0]).padStart(5)}  ${String(counts[1]).padStart(5)}  ${String(counts[2]).padStart(7)}`
			+ `  ${String(Math.floor(counts[3] / 1024)).padStart(9)}`);
	}
	console.log(lines.join("\n"));
}

type ArrayLikeObject = ArrayLike<number> | { items: ArrayLike<number> };

function items (array: unknown): ArrayLike<number> {
	const a = array as ArrayLikeObject;
	return "items" in a ? a.items : a;
}

function objectField (op: number, field: number, geometry: number): boolean {
	const RC = spine.RenderCommands;
	if (op === RC.UPLOAD) return field === RC.UPLOAD_OBJECT || field === RC.UPLOAD_INDEX_OBJECT;
	if (op === RC.DRAW) {
		if (field === RC.DRAW_TEXTURE) return true;
		if (geometry === RC.GEOMETRY_RASTER)
			return field === RC.RASTER_POSITIONS || field === RC.RASTER_UVS || field === RC.RASTER_INDICES
				|| field === RC.RASTER_POSITION_OFFSET || field === RC.RASTER_UV_OFFSET || field === RC.RASTER_INDEX_OFFSET;
		if (geometry === RC.GEOMETRY_QUAD) return field === RC.QUAD_VALUES || field === RC.QUAD_COLOR;
	}
	if (op === RC.GROUP_BEGIN) return field === RC.GROUP_BOUNDS || field === RC.GROUP_COLOR;
	return false;
}

function dump (root: string, sceneName: string, frames: number) {
	const RC = spine.RenderCommands;
	const scene = scenes.find(s => s.name === sceneName);
	if (!scene) throw new Error(`Unknown scene: ${sceneName}`);
	const instance = new Instance(scene, root);
	for (let i = 0; i < frames; i++) instance.step(1 / 60);
	const compiler = new spine.RenderCompiler(spine.RenderConfig.gpu(capabilities()), 0);
	compile(compiler, instance, 0);
	const commands = compiler.getCommands(), resources = compiler.getResources(), c = commands.commands;
	const out: string[] = [];
	const floats = (name: string, array: unknown, offset: number, n: number) => {
		const a = items(array), parts = [name];
		for (let i = 0; i < n; i++) parts.push(String(Math.fround(a[offset + i])));
		out.push(parts.join(" "));
	};
	const shorts = (name: string, array: unknown, offset: number, n: number) => {
		const a = items(array), parts = [name];
		for (let i = 0; i < n; i++) parts.push(String(a[offset + i]));
		out.push(parts.join(" "));
	};
	const sections = commands.sections;
	out.push(`sections ${sections.size / RC.SECTION_SIZE}`);
	for (let s = 0; s < sections.size; s += RC.SECTION_SIZE) {
		out.push(`section ${s / RC.SECTION_SIZE}`);
		const start = sections.items[s + RC.SECTION_COMMANDS], main = sections.items[s + RC.SECTION_MAIN];
		const end = sections.items[s + RC.SECTION_END];
		for (let i = start; i < end; i += RC.size(c[i])) {
			const op = c[i], size = RC.size(op), parts = [i < main ? "P" : "M", String(op)];
			for (let f = 1; f < size; f++) {
				if (op === RC.DRAW && f === RC.DRAW_STATE) continue;
				parts.push(objectField(op, f, c[i + 3]) ? "o" : String(c[i + f]));
			}
			out.push(parts.join(" "));
			switch (op) {
				case RC.UPLOAD:
					floats("  data", commands.objects[c[i + RC.UPLOAD_OBJECT]], c[i + RC.UPLOAD_OFFSET], c[i + RC.UPLOAD_COUNT]);
					if (c[i + RC.UPLOAD_INDEX_COUNT] > 0)
						shorts("  indices", commands.objects[c[i + RC.UPLOAD_INDEX_OBJECT]], c[i + RC.UPLOAD_INDEX_OFFSET], c[i + RC.UPLOAD_INDEX_COUNT]);
					break;
				case RC.DRAW: {
					const state = c[i + RC.DRAW_STATE], parts2 = ["  state"];
					for (let f = 0; f < RC.STATE_SIZE; f++) parts2.push(f === RC.STATE_UNIFORMS ? "u" : String(commands.states[state + f]));
					out.push(parts2.join(" "));
					floats("  uniforms", commands.values, commands.states[state + RC.STATE_UNIFORMS], RC.UNIFORMS_SIZE);
					if (c[i + RC.DRAW_GEOMETRY] === RC.GEOMETRY_RASTER) {
						const vertices = c[i + RC.RASTER_VERTEX_COUNT];
						floats("  positions", commands.objects[c[i + RC.RASTER_POSITIONS]], c[i + RC.RASTER_POSITION_OFFSET], vertices * 2);
						floats("  uvs", commands.objects[c[i + RC.RASTER_UVS]], c[i + RC.RASTER_UV_OFFSET], vertices * 2);
						shorts("  indices", commands.objects[c[i + RC.RASTER_INDICES]], c[i + RC.RASTER_INDEX_OFFSET], c[i + RC.RASTER_INDEX_COUNT]);
					} else if (c[i + RC.DRAW_GEOMETRY] === RC.GEOMETRY_QUAD) {
						floats("  quads", commands.values, c[i + RC.QUAD_VALUES], c[i + RC.QUAD_COUNT] * 16);
						floats("  color", commands.values, c[i + RC.QUAD_COLOR], RC.COLOR_PAIR_SIZE);
					}
					break;
				}
				case RC.GROUP_BEGIN:
					floats("  group", commands.values, c[i + RC.GROUP_BOUNDS], 4);
					break;
			}
		}
	}
	const parts = ["resources"];
	for (let slot = 0, n = resources.slots(); slot < n; slot++) {
		const id = resources.idBase + slot;
		parts.push(`${resources.kind(id)}:${resources.width(id)}x${resources.height(id)}:${resources.flags(id)}`);
	}
	out.push(parts.join(" "));
	compiler.reset();
	console.log(out.join("\n"));
}

const args = process.argv.slice(2);
if (args[0] === "dump") dump(args[1], args[2], Number(args[3] || 0));
else if (args[0] === "bench") bench(args[1], Number(args[2] || 200));
else {
	console.error("Usage: RenderBench bench <spine root> [frames] | dump <spine root> <scene> [frames]");
	process.exit(1);
}
