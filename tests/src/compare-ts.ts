#!/usr/bin/env node

// Compares the Java reference runtime (spine-libgdx) against spine-ts for every examples/<name>/export/*.json and *.skel and
// every tests/fixtures/**/*.json and *.skel, like compare-all.ts does for spine-cpp: both HeadlessTests run in --compare mode,
// in the default and scaled variants (see compare-all.ts and HeadlessTest.java for what they cover).
//
// Unlike spine-cpp, spine-ts can't match Java bit for bit: JavaScript numbers are doubles. Floats are still written as their
// IEEE 754 bits, decoded here, and compared with a relative tolerance. Angles that differ by 360 degrees are equal. Property
// IDs (longs in Java, strings in spine-ts) are relabelled in order of first appearance. References (`<Type-N>`) must name the
// same object: both serializers number objects in the order first written. Differences are counted per section and the first
// ones are listed. Exits with 1 when a run fails or errors; files that fail to load in both are listed but don't fail.
//
// Uses the newest headless test jar in spine-libgdx/spine-libgdx-tests/build/libs, it doesn't build it.
//
// Usage: npx tsx src/compare-ts.ts [--filter <substring>] [--jobs <n>] [--tolerance <relative, default 1e-3>]
//        [--variant default|scaled] [--keep] [--ts-test <HeadlessTest.ts>]
// --keep keeps the Java and TS outputs of failed runs in tests/output/compare-ts (they can be hundreds of MB per file).
// --ts-test runs another copy of the TS HeadlessTest, eg one with experimental changes.

import { spawn } from 'node:child_process';
import { closeSync, existsSync, mkdirSync, openSync, readdirSync, readSync, rmSync, statSync, writeFileSync } from 'node:fs';
import { cpus } from 'node:os';
import { basename, dirname, extname, join, relative, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = dirname(fileURLToPath(import.meta.url));
const SPINE_ROOT = resolve(__dirname, '../..');
const EXAMPLES_DIR = join(SPINE_ROOT, 'examples');
const FIXTURES_DIR = join(SPINE_ROOT, 'tests', 'fixtures');
const MALFORMED_FIXTURES_DIR = join(FIXTURES_DIR, 'malformed');
const OUTPUT_DIR = join(SPINE_ROOT, 'tests', 'output', 'compare-ts');
const DEFAULT_TS_TEST = join(SPINE_ROOT, 'spine-ts', 'spine-core', 'tests', 'HeadlessTest.ts');
const TSX = join(SPINE_ROOT, 'tests', 'node_modules', '.bin', 'tsx');

type Variant = 'default' | 'scaled';

interface ExportFile {
	path: string;
	atlasPath?: string;
}

interface FileResult {
	file: string;
	variant: Variant;
	status: 'pass' | 'fail' | 'both-fail-to-load' | 'error';
	sections: number;
	failedSections: string[];
	/** Values equal only within the tolerance, and angles equal modulo 360 degrees. */
	tolerated: number;
	differences: string[];
	error?: string;
}

function newestJar (): string {
	const libsDir = join(SPINE_ROOT, 'spine-libgdx', 'spine-libgdx-tests', 'build', 'libs');
	const jars = existsSync(libsDir) ? readdirSync(libsDir)
		.filter(file => file.startsWith('spine-headless-test-') && file.endsWith('.jar'))
		.map(file => join(libsDir, file))
		.sort((a, b) => statSync(b).mtimeMs - statSync(a).mtimeMs) : [];
	if (jars.length === 0) throw new Error(`No headless test jar found in ${libsDir}.`);
	return jars[0];
}

function commonPrefixLength (a: string, b: string): number {
	let length = 0;
	while (length < a.length && length < b.length && a[length] === b[length]) length++;
	return length;
}

// Same atlas choice as compare-all.ts.
function chooseAtlas (skeletonPath: string, atlasPaths: string[]): string | undefined {
	if (atlasPaths.length === 0) return undefined;
	const skeletonStem = basename(skeletonPath, extname(skeletonPath));
	return [...atlasPaths].sort((a, b) => {
		function score (atlasPath: string): number {
			const atlasStem = basename(atlasPath, '.atlas');
			const atlasBase = atlasStem.replace(/-pma$/, '');
			let value = commonPrefixLength(skeletonStem, atlasBase);
			if (skeletonStem === atlasBase || skeletonStem.startsWith(`${atlasBase}-`)) value += 1000;
			if (atlasStem.endsWith('-pma')) value += 10000;
			return value;
		}
		return score(b) - score(a) || a.localeCompare(b);
	})[0];
}

function discoverFixtures (dir = FIXTURES_DIR): string[] {
	if (!existsSync(dir)) return [];
	return readdirSync(dir, { withFileTypes: true }).flatMap(entry => {
		const path = join(dir, entry.name);
		if (entry.isDirectory()) return path === MALFORMED_FIXTURES_DIR ? [] : discoverFixtures(path);
		return entry.name.endsWith('.json') || entry.name.endsWith('.skel') ? [path] : [];
	});
}

function discoverExports (): ExportFile[] {
	const exports: ExportFile[] = [];
	for (const example of readdirSync(EXAMPLES_DIR, { withFileTypes: true }).filter(entry => entry.isDirectory())) {
		const exportDir = join(EXAMPLES_DIR, example.name, 'export');
		if (!existsSync(exportDir)) continue;
		const names = readdirSync(exportDir).sort();
		const atlasPaths = names.filter(name => name.endsWith('.atlas')).map(name => join(exportDir, name));
		for (const name of names) {
			if (!name.endsWith('.json') && !name.endsWith('.skel')) continue;
			const path = join(exportDir, name);
			exports.push({ path, atlasPath: chooseAtlas(path, atlasPaths) });
		}
	}
	for (const path of discoverFixtures()) exports.push({ path });
	return exports.sort((a, b) => a.path.localeCompare(b.path));
}

/** Runs a command with stdout written to a file: the output of a file with many skins is too large to keep in memory. */
function runToFile (command: string, args: string[], outputPath: string): Promise<{ status: number | null, stderr: string }> {
	return new Promise(resolvePromise => {
		const fd = openSync(outputPath, 'w');
		const child = spawn(command, args, { cwd: join(SPINE_ROOT, 'tests'), stdio: ['ignore', fd, 'pipe'] });
		let stderr = '';
		child.stderr?.on('data', data => { if (stderr.length < 64 * 1024) stderr += data; });
		child.on('error', error => { stderr += error.message; });
		child.on('close', status => {
			closeSync(fd);
			resolvePromise({ status, stderr });
		});
	});
}

/** Reads `=== NAME ===` sections from a file one at a time. */
function* readSections (path: string): Generator<{ name: string, content: string }> {
	const fd = openSync(path, 'r');
	try {
		const buffer = Buffer.alloc(1 << 20);
		let pending = '', name: string | null = null, lines: string[] = [];
		const decoder = new TextDecoder();
		for (; ;) {
			const read = readSync(fd, buffer, 0, buffer.length, null);
			const text = pending + (read > 0 ? decoder.decode(buffer.subarray(0, read), { stream: true }) : '');
			const parts = text.split('\n');
			pending = read > 0 ? parts.pop() ?? '' : '';
			for (const line of parts) {
				const match = line.startsWith('=== ') ? /^=== (.+) ===$/.exec(line) : null;
				if (match) {
					if (name !== null) yield { name, content: lines.join('\n') };
					name = match[1];
					lines = [];
				} else if (name !== null)
					lines.push(line);
			}
			if (read <= 0) break;
		}
		if (name !== null) yield { name, content: lines.join('\n') };
	} finally {
		closeSync(fd);
	}
}

const floatView = new DataView(new ArrayBuffer(4));

function bitsToFloat (bits: number): number {
	floatView.setInt32(0, bits);
	return floatView.getFloat32(0);
}

/** True if the integer may be the bits of a float that is zero or not denormal. Small integers (counts, indices, enum
 * ordinals) are denormals as floats, so they are compared exactly. */
function floatLike (value: number): boolean {
	return value === 0 || value === -2147483648 || Math.abs(value) >= 0x00800000;
}

const REFERENCE = /^<([A-Za-z0-9]+)-(.+)>$/;

function parseSection (content: string): any {
	// Java writes property IDs as bare longs: keep 16+ digit integers exact.
	return JSON.parse(content.replace(/(?<=[[,:\s])(-?\d{16,})(?=\s*[,\]}])/g, '"$1"'));
}

function relabelPropertyIds (value: any, ids = new Map<string, number>()): void {
	if (Array.isArray(value)) {
		for (const item of value) relabelPropertyIds(item, ids);
	} else if (value !== null && typeof value === 'object') {
		for (const key of Object.keys(value)) {
			const item = value[key];
			if (key === 'propertyIds' && Array.isArray(item)) {
				value[key] = item.map(id => {
					const text = String(id);
					let label = ids.get(text);
					if (label === undefined) {
						label = ids.size;
						ids.set(text, label);
					}
					return `id${label}`;
				});
			} else
				relabelPropertyIds(item, ids);
		}
	}
}

interface Comparison {
	tolerated: number;
	differences: string[];
	count: number;
}

function compareValues (java: any, ts: any, tolerance: number, limit: number): Comparison {
	const result: Comparison = { tolerated: 0, differences: [], count: 0 };
	function differ (text: string): void {
		result.count++;
		if (result.differences.length < limit) result.differences.push(text);
	}
	function compare (a: any, b: any, path: string): void {
		if (a === b) return;
		if (Array.isArray(a) && Array.isArray(b)) {
			if (a.length !== b.length) {
				differ(`${path}.length: java ${a.length} != ts ${b.length}`);
				return;
			}
			for (let i = 0; i < a.length; i++) compare(a[i], b[i], `${path}[${i}]`);
			return;
		}
		if (a !== null && b !== null && typeof a === 'object' && typeof b === 'object' && !Array.isArray(a) && !Array.isArray(b)) {
			for (const key of new Set([...Object.keys(a), ...Object.keys(b)])) {
				if (key === 'refString') continue;
				if (!Object.hasOwn(a, key)) differ(`${path}.${key}: missing in java`);
				else if (!Object.hasOwn(b, key)) differ(`${path}.${key}: missing in ts`);
				else compare(a[key], b[key], `${path}.${key}`);
			}
			return;
		}
		if (typeof a === 'string' && typeof b === 'string') {
			// References are numbered in the order objects are first written, the same in both serializers: equal numbers are the
			// same object, so a reference to another object of the same type is a difference.
			const ra = REFERENCE.exec(a), rb = REFERENCE.exec(b);
			if (ra && rb && ra[1] === rb[1] && ra[2] === rb[2]) return;
			differ(`${path}: java ${JSON.stringify(a).slice(0, 80)} != ts ${JSON.stringify(b).slice(0, 80)}`);
			return;
		}
		if (typeof a === 'number' && typeof b === 'number' && Number.isInteger(a) && Number.isInteger(b) && floatLike(a) && floatLike(b)) {
			const fa = bitsToFloat(a), fb = bitsToFloat(b);
			if (fa === fb || (Number.isNaN(fa) && Number.isNaN(fb))) return; // 0 and -0.
			const difference = Math.abs(fa - fb);
			if (difference <= tolerance * Math.max(1, Math.abs(fa))
				|| (/otation/.test(path) && Math.abs(difference - 360) <= 360 * tolerance)) {
				result.tolerated++;
				return;
			}
			differ(`${path}: java ${fa} != ts ${fb}`);
			return;
		}
		differ(`${path}: java ${JSON.stringify(a)?.slice(0, 80)} != ts ${JSON.stringify(b)?.slice(0, 80)}`);
	}
	compare(java, ts, '$');
	return result;
}

function safeName (name: string): string {
	return name.replace(/[^A-Za-z0-9._-]+/g, '_');
}

async function compareFile (jar: string, tsTest: string, file: ExportFile, variant: Variant, tolerance: number,
	keep: boolean): Promise<FileResult> {
	const displayFile = relative(SPINE_ROOT, file.path);
	const result: FileResult = { file: displayFile, variant, status: 'fail', sections: 0, failedSections: [], tolerated: 0, differences: [] };
	const atlasArgument = file.atlasPath || '-';
	const base = join(OUTPUT_DIR, `${safeName(displayFile)}-${variant}`);
	const javaPath = `${base}.java.txt`, tsPath = `${base}.ts.txt`;
	const [java, ts] = await Promise.all([
		runToFile('java', ['-cp', jar, 'com.esotericsoftware.spine.HeadlessTest', '--compare', file.path, atlasArgument, variant], javaPath),
		runToFile(TSX, [tsTest, '--compare', file.path, atlasArgument, variant], tsPath)
	]);
	try {
		const javaSections = readSections(javaPath), tsSections = readSections(tsPath);
		for (; ;) {
			const a = javaSections.next(), b = tsSections.next();
			if (a.done && b.done) break;
			if (a.done || b.done || a.value.name !== b.value.name) {
				result.error = `Section mismatch at ${result.sections}: java ${a.done ? '<end>' : a.value.name} vs ts ${b.done ? '<end>' : b.value.name}`;
				break;
			}
			result.sections++;
			let javaValue: any, tsValue: any;
			try {
				javaValue = parseSection(a.value.content);
				tsValue = parseSection(b.value.content);
			} catch (error: any) {
				result.failedSections.push(a.value.name);
				if (result.differences.length < 6) result.differences.push(`${a.value.name}: not valid JSON: ${error.message}`);
				continue;
			}
			relabelPropertyIds(javaValue);
			relabelPropertyIds(tsValue);
			const comparison = compareValues(javaValue, tsValue, tolerance, 3);
			result.tolerated += comparison.tolerated;
			if (comparison.count > 0) {
				result.failedSections.push(a.value.name);
				if (result.differences.length < 6)
					result.differences.push(...comparison.differences.map(text => `${a.value.name} (${comparison.count}): ${text}`));
			}
		}
	} catch (error: any) {
		result.error = error.message;
	}
	// A section the TS serializer couldn't resolve is a difference too, even if the value is null on both sides.
	const missing = ts.stderr.split('\n').filter(line => line.startsWith('SkeletonSerializer: '));
	if (missing.length > 0) result.differences.push(`ts stderr: ${missing[0]}${missing.length > 1 ? ` (+${missing.length - 1})` : ''}`);

	if (java.status !== 0 && ts.status !== 0 && result.sections === 0)
		result.status = 'both-fail-to-load';
	else if (java.status !== 0 || ts.status !== 0 || result.error) {
		result.status = 'error';
		const javaError = java.status !== 0 ? `Java exited with ${java.status}: ${java.stderr.trim().split('\n')[0]}` : null;
		const tsError = ts.status !== 0 ? `ts exited with ${ts.status}: ${ts.stderr.trim().split('\n').slice(0, 3).join(' | ')}` : null;
		result.error = [result.error, javaError, tsError].filter(Boolean).join('; ');
	} else if (result.failedSections.length === 0 && missing.length === 0)
		result.status = 'pass';
	if (!keep || result.status === 'pass' || result.status === 'both-fail-to-load') {
		rmSync(javaPath, { force: true });
		rmSync(tsPath, { force: true });
	}
	return result;
}

async function main (): Promise<void> {
	const args = process.argv.slice(2);
	const option = (name: string) => args.includes(name) ? args[args.indexOf(name) + 1] : undefined;
	const filter = option('--filter');
	const jobs = Number(option('--jobs') ?? Math.max(1, Math.floor(cpus().length / 2)));
	const tolerance = Number(option('--tolerance') ?? 1e-3);
	const variants: Variant[] = option('--variant') ? [option('--variant') as Variant] : ['default', 'scaled'];
	const keep = args.includes('--keep');
	const tsTest = resolve(option('--ts-test') ?? DEFAULT_TS_TEST);

	const jar = newestJar();
	rmSync(OUTPUT_DIR, { recursive: true, force: true });
	mkdirSync(OUTPUT_DIR, { recursive: true });
	const tasks = discoverExports().filter(file => !filter || file.path.includes(filter))
		.flatMap(file => variants.map(variant => ({ file, variant })));
	const results: FileResult[] = [];
	let next = 0;
	await Promise.all(Array.from({ length: Math.min(jobs, tasks.length) }, async () => {
		while (next < tasks.length) {
			const task = tasks[next++];
			const result = await compareFile(jar, tsTest, task.file, task.variant, tolerance, keep);
			results.push(result);
			const detail = result.status === 'fail' ? ` ${result.failedSections.length}/${result.sections} sections differ`
				: result.status === 'error' ? ` ${result.error}` : '';
			console.log(`${result.status.toUpperCase().padEnd(17)} ${result.file} [${result.variant}]${detail}`);
		}
	}));
	results.sort((a, b) => a.file.localeCompare(b.file) || a.variant.localeCompare(b.variant));
	writeFileSync(join(OUTPUT_DIR, 'results.json'), JSON.stringify(results, null, '\t'));

	const count = (status: FileResult['status']) => results.filter(result => result.status === status).length;
	console.log(`\n${results.length} runs, tolerance ${tolerance}: ${count('pass')} pass, ${count('fail')} fail, ${count('error')} error, `
		+ `${count('both-fail-to-load')} fail to load in both.`);
	for (const result of results) {
		if (result.status !== 'fail' && result.status !== 'error') continue;
		console.log(`\n${result.file} [${result.variant}]: ${result.failedSections.length} of ${result.sections} sections differ${result.error ? `, ${result.error}` : ''}`);
		for (const difference of result.differences) console.log(`  ${difference}`);
	}
	console.log(`\nDetails: ${relative(SPINE_ROOT, join(OUTPUT_DIR, 'results.json'))}.${keep ? ' Outputs of failed runs are kept next to it.' : ''}`);
	process.exitCode = count('fail') + count('error') > 0 ? 1 : 0;
}

main();
