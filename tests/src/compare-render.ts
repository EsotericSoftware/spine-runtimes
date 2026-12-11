#!/usr/bin/env node

// Compares the render command streams of the Java reference (spine-libgdx RenderBench) and spine-ts (RenderBench.ts) for the
// renderer benchmark scenes: every section's records, their state blocks and uniforms, the floats and indices they reference
// (uploads, raster geometry, quads, group bounds), and the resource table. Object table indices print as "o", so only content
// is compared. Floats compare with a relative tolerance (JavaScript computes in doubles).
//
// Also checks that spine-webgl's ShaderSources.ts embeds the spine-libgdx shader files unchanged.
//
// Uses the newest headless test jar in spine-libgdx/spine-libgdx-tests/build/libs (./gradlew :spine-libgdx-tests:fatJar), or
// a java argument file (eg -cp and an IDE's classpath) given with --java-args.
//
// Usage: npx tsx src/compare-render.ts [--scenes fullscreen,crowd,blend,clips,spineboy] [--frames 0,7] [--tolerance 1e-3]
//        [--max 20] [--java-args file]

import { execFileSync } from 'node:child_process';
import { existsSync, readdirSync, readFileSync, statSync } from 'node:fs';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = dirname(fileURLToPath(import.meta.url));
const SPINE_ROOT = resolve(__dirname, '../..');
const TSX = join(SPINE_ROOT, 'tests', 'node_modules', 'tsx', 'dist', 'cli.mjs'); // Run by node: Windows can't spawn .bin shims.

function arg (name: string, fallback: string): string {
	const i = process.argv.indexOf('--' + name);
	return i === -1 || process.argv[i + 1] === undefined ? fallback : process.argv[i + 1];
}

function newestJar (): string {
	const libsDir = join(SPINE_ROOT, 'spine-libgdx', 'spine-libgdx-tests', 'build', 'libs');
	const jars = existsSync(libsDir) ? readdirSync(libsDir)
		.filter(file => file.startsWith('spine-headless-test-') && file.endsWith('.jar'))
		.map(file => join(libsDir, file))
		.sort((a, b) => statSync(b).mtimeMs - statSync(a).mtimeMs) : [];
	if (jars.length === 0) throw new Error(`No headless test jar found in ${libsDir}: ./gradlew :spine-libgdx-tests:fatJar`);
	return jars[0];
}

function run (command: string, args: string[]): string {
	return execFileSync(command, args, { cwd: SPINE_ROOT, maxBuffer: 1 << 30, encoding: 'utf8' });
}

function equalTokens (a: string, b: string, tolerance: number): boolean {
	if (a === b) return true;
	const x = Number(a), y = Number(b);
	if (Number.isNaN(x) || Number.isNaN(y)) return false;
	return Math.abs(x - y) <= tolerance * Math.max(1, Math.abs(x), Math.abs(y));
}

/** True when the tokens that differ are the same integers in another order. Slab segment lists (texel offsets) can order
 * segments with nearly equal sort keys differently: JavaScript computes the keys in doubles. The order doesn't change what
 * renders. */
function reordered (a: string[], b: string[], tolerance: number): boolean {
	if (a.length !== b.length || a[0] !== b[0]) return false;
	const x: number[] = [], y: number[] = [];
	for (let i = 1; i < a.length; i++) {
		if (equalTokens(a[i], b[i], tolerance)) continue;
		const p = Number(a[i]), q = Number(b[i]);
		if (!Number.isInteger(p) || !Number.isInteger(q)) return false;
		x.push(p);
		y.push(q);
	}
	x.sort((p, q) => p - q);
	y.sort((p, q) => p - q);
	return x.every((v, i) => v === y[i]);
}

function compare (java: string[], ts: string[], tolerance: number, max: number, notes: string[]): string[] {
	const differences: string[] = [];
	const n = Math.max(java.length, ts.length);
	for (let i = 0; i < n && differences.length < max; i++) {
		const a = java[i] ?? '<end>', b = ts[i] ?? '<end>';
		if (a === b) continue;
		const at = a.trim().split(/\s+/), bt = b.trim().split(/\s+/);
		let equal = at.length === bt.length;
		let first = -1;
		for (let t = 0; equal && t < at.length; t++) {
			if (!equalTokens(at[t], bt[t], tolerance)) {
				equal = false;
				first = t;
			}
		}
		if (equal) continue;
		if (reordered(at, bt, tolerance)) {
			notes.push(`line ${i + 1}: same values in another order`);
			continue;
		}
		const where = first >= 0 ? ` (token ${first}: java ${at[first]}, ts ${bt[first]})` : ` (java ${at.length} tokens, ts ${bt.length})`;
		differences.push(`line ${i + 1}${where}\n    java: ${a.slice(0, 160)}\n    ts:   ${b.slice(0, 160)}`);
	}
	return differences;
}

/** Returns the shader files whose ShaderSources.ts copy differs from the spine-libgdx file. */
function compareShaders (): string[] {
	const dir = join(SPINE_ROOT, 'spine-libgdx', 'spine-libgdx', 'assets', 'com', 'esotericsoftware', 'spine', 'render');
	const sources = readFileSync(join(SPINE_ROOT, 'spine-ts', 'spine-webgl', 'src', 'ShaderSources.ts'), 'utf8');
	const differing: string[] = [];
	const files = readdirSync(dir);
	for (const match of sources.matchAll(/\t"([a-z]+\.[a-z]+)": `([\s\S]*?)`,?\n/g)) {
		const name = match[1];
		if (!files.includes(name)) {
			differing.push(`${name}: not in spine-libgdx`);
			continue;
		}
		const java = readFileSync(join(dir, name), 'utf8').replace(/\r\n/g, '\n').replace(/^\/\*{3}[\s\S]*?\*\/\n\n?/, '').trim();
		const ts = match[2].replace(/\\`/g, '`').replace(/\\\$/g, '$').trim();
		if (java !== ts) differing.push(`${name}: differs`);
	}
	return differing;
}

function main () {
	const javaArgs = arg('java-args', '');
	const classpath = javaArgs ? ['@' + resolve(javaArgs)] : ['-cp', newestJar()];
	const scenes = arg('scenes', 'fullscreen,crowd,blend,clips,spineboy').split(',');
	const frames = arg('frames', '0,7').split(',');
	const tolerance = Number(arg('tolerance', '1e-3'));
	const max = Number(arg('max', '20'));
	let failed = false;
	const shaders = compareShaders();
	if (shaders.length === 0) console.log('shaders: pass');
	else {
		failed = true;
		console.log('shaders: FAIL\n  ' + shaders.join('\n  '));
	}
	for (const scene of scenes) {
		for (const frame of frames) {
			const java = run('java', [...classpath, 'com.esotericsoftware.spine.RenderBench', 'dump', SPINE_ROOT, scene, frame]).trimEnd().split('\n');
			const ts = run(process.execPath, [TSX, join(SPINE_ROOT, 'spine-ts', 'spine-core', 'tests', 'RenderBench.ts'), 'dump', SPINE_ROOT, scene, frame])
				.trimEnd().split('\n');
			const notes: string[] = [];
			const differences = compare(java, ts, tolerance, max, notes);
			if (differences.length === 0)
				console.log(`${scene} frame ${frame}: pass (${java.length} lines${notes.length ? `, ${notes.length} reordered` : ''})`);
			else {
				failed = true;
				console.log(`${scene} frame ${frame}: FAIL (java ${java.length} lines, ts ${ts.length})`);
				for (const d of differences) console.log('  ' + d);
			}
		}
	}
	if (failed) process.exit(1);
}

main();
