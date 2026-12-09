#!/usr/bin/env node

// Compares the Java reference runtime (spine-libgdx) against spine-cpp for every examples/<name>/export/*.json and *.skel and
// every tests/fixtures/**/*.json and *.skel.
//
// Both HeadlessTests run in --compare mode, in two variants (HeadlessTest.java compareSnapshots and compareScaledSnapshots):
// - default: SkeletonData, the setup pose, and for every animation Skeleton + AnimationState snapshots at the start, middle and
//   one step past the end (non-looping), and while mixing to the next animation with a third layered on track 1.
// - scaled: loader scale 0.5 and skeleton scale -1.5, 0.75: the setup pose, every skin (and a copy made with the Skeleton copy
//   constructor), and every animation looping for 1.5 durations, a copy, then a reversed mix with a delayed alpha 0.6 animation
//   on track 1.
// Each snapshot also has a DERIVED section with values from methods that take parameters: world vertices, shape world bounds,
// scissor rectangles, point transforms, skeleton bounds with and without clipping, and per clipped region/mesh the clipper's
// visibility, maxClippedVertices and both clipTriangles overloads (positions, and positions + UVs as renderers use).
// Floats are written as their IEEE 754 bits, so sections are compared bit for bit: the outputs are streamed and hashed per
// section. Files with differing sections are run a second time to dump only the differing sections
// (tests/output/compare-all/<file>-<variant>/) and list the differing JSON paths (with the bits decoded as floats).
//
// The C++ side runs from a release build with SPINE_STRICT_MATH (tests/output/cpp-build-release). Unless --no-sanitize is given,
// a debug build with address and undefined behavior sanitizers (tests/output/cpp-build-sanitize) then runs the same steps for
// every file and variant in --apply-only mode (no printing, but DERIVED is computed), and loads truncated and byte-flipped
// variants of every file (--malformed), which must fail with an error or load and be usable, never crash. A sanitizer build of
// spine-c (tests/output/spine-c-build-sanitize) loads, poses, animates and renders every file through the generated C API
// (spine-c/tests/smoke-test.c). A sanitizer build without SPINE_STRICT_MATH (tests/output/cpp-build-sanitize-float) runs the
// default variant with the default float math. Every tests/fixtures/malformed file must fail to load with an error (C++ and
// spine-c, under the sanitizers).
//
// STALE_EXPORTS lists binary exports written before a binary format change, which Java cannot load until they are re-exported.
// They are reported as "stale export (Java cannot load)" and not compared, but C++ (and spine-c, under the sanitizers) must also
// fail to load them with an error: the run fails if exactly one runtime loads such a file. A listed file both runtimes load is
// compared like any other (remove it from the list).
//
// Usage: compare-all.sh [--no-build] [--no-sanitize] [--filter <substring>] [--jobs <n>]

import { execFileSync, spawn } from 'child_process';
import { createHash, type Hash } from 'crypto';
import { existsSync, mkdirSync, readdirSync, rmSync, statSync, writeFileSync } from 'fs';
import { cpus } from 'os';
import { basename, dirname, extname, join, relative, resolve } from 'path';
import { fileURLToPath } from 'url';

const __dirname = dirname(fileURLToPath(import.meta.url));
const SPINE_ROOT = resolve(__dirname, '../..');
const EXAMPLES_DIR = join(SPINE_ROOT, 'examples');
const FIXTURES_DIR = join(SPINE_ROOT, 'tests', 'fixtures');
/** Invalid files that must fail to load with an error: compare-all checks them under the sanitizers, they are not compared. */
const MALFORMED_FIXTURES_DIR = join(FIXTURES_DIR, 'malformed');
const JAVA_DIR = join(SPINE_ROOT, 'spine-libgdx');
const CPP_DIR = join(SPINE_ROOT, 'spine-cpp');
const TESTS_OUTPUT_DIR = join(SPINE_ROOT, 'tests', 'output');
const OUTPUT_DIR = join(TESTS_OUTPUT_DIR, 'compare-all');
const CPP_RELEASE_DIR = join(TESTS_OUTPUT_DIR, 'cpp-build-release');
const CPP_SANITIZE_DIR = join(TESTS_OUTPUT_DIR, 'cpp-build-sanitize');
const SPINE_C_DIR = join(SPINE_ROOT, 'spine-c');
const SPINE_C_SANITIZE_DIR = join(TESTS_OUTPUT_DIR, 'spine-c-build-sanitize');
const CPP_SANITIZE_FLOAT_DIR = join(TESTS_OUTPUT_DIR, 'cpp-build-sanitize-float');
const ECLIPSE_METADATA = [
	'spine-libgdx/spine-libgdx/.classpath',
	'spine-libgdx/spine-libgdx/.project',
	'spine-libgdx/spine-libgdx/.settings',
	'spine-libgdx/spine-libgdx-tests/.classpath',
	'spine-libgdx/spine-libgdx-tests/.project',
	'spine-libgdx/spine-libgdx-tests/.settings',
	'spine-libgdx/.settings/org.eclipse.buildship.core.prefs',
	'spine-libgdx/spine-skeletonviewer/.classpath',
	'spine-libgdx/spine-skeletonviewer/.project',
	'spine-libgdx/spine-skeletonviewer/.settings'
];
const GENERATED_FACTORY_PATHS = [
	'spine-libgdx/spine-libgdx/.factorypath',
	'spine-libgdx/spine-libgdx-tests/.factorypath',
	'spine-libgdx/spine-skeletonviewer/.factorypath'
];
const MAX_DUMPED_SECTIONS = 4;
/** Binary exports older than the current binary format: Java cannot load them until they are re-exported. Relative to the
 * repository root. Empty while all exports are current; list files here only until they can be re-exported. */
const STALE_EXPORTS = new Set<string>([]);
const STALE_NOTE = 'stale export (Java cannot load)';

interface ExportFile {
	path: string;
	atlasPath?: string;
}

interface AnimationResult {
	index: number;
	name: string;
	status: 'pass' | 'fail';
	failedSections: string[];
}

type Variant = 'default' | 'scaled';
const VARIANTS: Variant[] = ['default', 'scaled'];

interface FileResult {
	file: string;
	variant: Variant;
	atlas: string | null;
	status: 'pass' | 'fail' | 'stale';
	data: 'pass' | 'fail' | 'not-run';
	setup: 'pass' | 'fail' | 'not-run';
	animations: AnimationResult[];
	sanitize?: 'pass' | 'fail';
	malformed?: string;
	spineC?: string;
	floatMath?: string;
	error?: string;
	differences: string[];
}

interface Section {
	name: string;
	hash: string;
	content?: string;
}

interface RunOutput {
	status: number | null;
	stderr: string;
	sections: Section[];
}

function restoreEclipseMetadata (): void {
	execFileSync('git', ['checkout', '--', ...ECLIPSE_METADATA], { cwd: SPINE_ROOT, stdio: 'ignore' });
	for (const path of GENERATED_FACTORY_PATHS) rmSync(join(SPINE_ROOT, path), { force: true });
}

function newestJar (): string {
	const libsDir = join(JAVA_DIR, 'spine-libgdx-tests', 'build', 'libs');
	const jars = existsSync(libsDir) ? readdirSync(libsDir)
		.filter(file => file.startsWith('spine-headless-test-') && file.endsWith('.jar'))
		.map(file => join(libsDir, file))
		.sort((a, b) => statSync(b).mtimeMs - statSync(a).mtimeMs) : [];
	if (jars.length === 0) throw new Error(`No headless test jar found in ${libsDir}; run without --no-build.`);
	return jars[0];
}

function buildJava (): void {
	try {
		execFileSync(join(JAVA_DIR, 'gradlew'), [':spine-libgdx-tests:fatJar'], { cwd: JAVA_DIR, stdio: ['ignore', 'ignore', 'inherit'] });
	} finally {
		restoreEclipseMetadata();
	}
}

function buildSpineC (buildDir: string): void {
	execFileSync('cmake', ['-S', SPINE_C_DIR, '-B', buildDir, '-G', 'Ninja', '-DCMAKE_BUILD_TYPE=Debug', '-DSPINE_SANITIZE=ON'],
		{ stdio: ['ignore', 'ignore', 'inherit'] });
	execFileSync('cmake', ['--build', buildDir, '--target', 'smoke-test'], { stdio: ['ignore', 'ignore', 'inherit'] });
}

function buildCpp (buildDir: string, buildType: string, sanitize: boolean, strictMath = true): void {
	execFileSync('cmake', ['-S', CPP_DIR, '-B', buildDir, '-G', 'Ninja', `-DCMAKE_BUILD_TYPE=${buildType}`,
		`-DSPINE_SANITIZE=${sanitize ? 'ON' : 'OFF'}`, `-DSPINE_STRICT_MATH=${strictMath ? 'ON' : 'OFF'}`], { stdio: ['ignore', 'ignore', 'inherit'] });
	execFileSync('cmake', ['--build', buildDir, '--target', 'headless-test'], { stdio: ['ignore', 'ignore', 'inherit'] });
}

function commonPrefixLength (a: string, b: string): number {
	let length = 0;
	while (length < a.length && length < b.length && a[length] === b[length]) length++;
	return length;
}

// Same atlas choice as java-load-all.ts.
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

/** Every *.json and *.skel under tests/fixtures: atlas-less 5.0 feature fixtures, loaded with the regionless '-' mode. */
function discoverFixtures (dir = FIXTURES_DIR): string[] {
	if (!existsSync(dir)) return [];
	return readdirSync(dir, { withFileTypes: true }).flatMap(entry => {
		const path = join(dir, entry.name);
		if (entry.isDirectory()) return path === MALFORMED_FIXTURES_DIR ? [] : discoverFixtures(path);
		return entry.name.endsWith('.json') || entry.name.endsWith('.skel') ? [path] : [];
	});
}

const HEADER_START = Buffer.from('\n=== ');
const HEADER_PATTERN = /^=== (.+) ===$/;

/** Splits a stream into `=== NAME ===` sections and hashes each section's bytes. The content of sections in `keep` is retained. */
class SectionSplitter {
	sections: Section[] = [];
	private pending: Buffer = Buffer.from('\n'); // The first header is at the start of the stream, not after a newline.
	private name: string | null = null;
	private hash: Hash | null = null;
	private kept: Buffer[] | null = null;

	constructor (private keep?: Set<string>) { }

	private content (data: Buffer): void {
		if (!this.hash || data.length === 0) return;
		this.hash.update(data);
		if (this.kept) this.kept.push(Buffer.from(data));
	}

	private finishSection (): void {
		if (this.name === null) return;
		const section: Section = { name: this.name, hash: this.hash!.digest('hex') };
		if (this.kept) section.content = Buffer.concat(this.kept).toString('utf8').trim();
		this.sections.push(section);
		this.name = null;
		this.hash = null;
		this.kept = null;
	}

	write (chunk: Buffer): void {
		const data = this.pending.length > 0 ? Buffer.concat([this.pending, chunk]) : chunk;
		this.pending = Buffer.alloc(0);
		let position = 0;
		for (; ;) {
			const start = data.indexOf(HEADER_START, position);
			if (start === -1) {
				// Keep a possible partial header start for the next chunk.
				const keepFrom = Math.max(position, data.length - (HEADER_START.length - 1));
				this.content(data.subarray(position, keepFrom));
				this.pending = Buffer.from(data.subarray(keepFrom));
				return;
			}
			const end = data.indexOf(10, start + 1);
			if (end === -1) {
				this.content(data.subarray(position, start));
				this.pending = Buffer.from(data.subarray(start));
				return;
			}
			const match = HEADER_PATTERN.exec(data.subarray(start + 1, end).toString('utf8'));
			if (!match) {
				this.content(data.subarray(position, end));
				position = end;
				continue;
			}
			this.content(data.subarray(position, start));
			this.finishSection();
			this.name = match[1];
			this.hash = createHash('sha1');
			this.kept = this.keep?.has(this.name) ? [] : null;
			position = end + 1;
		}
	}

	end (): void {
		this.content(this.pending);
		this.pending = Buffer.alloc(0);
		this.finishSection();
	}
}

function run (command: string, args: string[], keep?: Set<string>, env?: NodeJS.ProcessEnv): Promise<RunOutput> {
	return new Promise(resolvePromise => {
		const child = spawn(command, args, { cwd: SPINE_ROOT, stdio: ['ignore', 'pipe', 'pipe'], env: env ?? process.env });
		const splitter = new SectionSplitter(keep);
		let stderr = '';
		child.stdout.on('data', (data: Buffer) => splitter.write(data));
		child.stderr.on('data', data => { if (stderr.length < 64 * 1024) stderr += data; });
		child.on('error', error => { stderr += error.message; });
		child.on('close', status => {
			splitter.end();
			resolvePromise({ status, stderr, sections: splitter.sections });
		});
	});
}

function bitsToFloat (bits: number): number {
	const view = new DataView(new ArrayBuffer(4));
	view.setInt32(0, bits);
	return view.getFloat32(0);
}

/** Lists the first differing JSON paths between the Java and C++ sections. */
function describeDifferences (javaText: string, cppText: string, limit: number): string[] {
	let javaValue: any, cppValue: any;
	try {
		javaValue = JSON.parse(javaText);
	} catch (error: any) {
		return [`Java output is not valid JSON: ${error.message}`];
	}
	try {
		cppValue = JSON.parse(cppText);
	} catch (error: any) {
		return [`C++ output is not valid JSON: ${error.message}`];
	}
	const differences: string[] = [];
	function compare (a: any, b: any, path: string): void {
		if (differences.length >= limit || a === b) return;
		if (Array.isArray(a) && Array.isArray(b)) {
			if (a.length !== b.length) differences.push(`${path}.length: java ${a.length} != cpp ${b.length}`);
			for (let i = 0; i < Math.min(a.length, b.length); i++) compare(a[i], b[i], `${path}[${i}]`);
			return;
		}
		if (a !== null && b !== null && typeof a === 'object' && typeof b === 'object' && !Array.isArray(a) && !Array.isArray(b)) {
			for (const key of new Set([...Object.keys(a), ...Object.keys(b)])) {
				if (!Object.hasOwn(a, key)) differences.push(`${path}.${key}: missing in java`);
				else if (!Object.hasOwn(b, key)) differences.push(`${path}.${key}: missing in cpp`);
				else compare(a[key], b[key], `${path}.${key}`);
			}
			return;
		}
		const javaJson = JSON.stringify(a), cppJson = JSON.stringify(b);
		if (javaJson !== cppJson) {
			// Floats are written as their bits: show the float values too.
			const decode = (value: any) => Number.isInteger(value) ? ` (float ${bitsToFloat(value)})` : '';
			differences.push(`${path}: java ${javaJson.slice(0, 200)}${decode(a)} != cpp ${cppJson.slice(0, 200)}${decode(b)}`);
		}
	}
	compare(javaValue, cppValue, '$');
	if (differences.length === 0) differences.push('JSON values are equal but the text differs (whitespace or key order)');
	return differences;
}

function animationNames (skeletonDataJson: string | undefined): string[] {
	if (!skeletonDataJson) return [];
	try {
		const data = JSON.parse(skeletonDataJson);
		return (data.animations || []).map((animation: any) => typeof animation === 'object' && animation ? animation.name : String(animation));
	} catch {
		return [];
	}
}

function safeName (name: string): string {
	return name.replace(/[^A-Za-z0-9._-]+/g, '_');
}

async function compareFile (jar: string, cppBinary: string, file: ExportFile, variant: Variant): Promise<FileResult> {
	const displayFile = relative(SPINE_ROOT, file.path);
	const atlasArgument = file.atlasPath || '-';
	const result: FileResult = {
		file: displayFile,
		variant,
		atlas: file.atlasPath ? relative(SPINE_ROOT, file.atlasPath) : null,
		status: 'fail',
		data: 'not-run',
		setup: 'not-run',
		animations: [],
		differences: []
	};
	const javaArgs = ['-cp', jar, 'com.esotericsoftware.spine.HeadlessTest', '--compare', file.path, atlasArgument, variant];
	const cppArgs = ['--compare', file.path, atlasArgument, variant];
	// The SkeletonData section is always kept: it provides the animation names.
	const keepData = new Set(['SKELETON DATA']);
	const [java, cpp] = await Promise.all([run('java', javaArgs, keepData), run(cppBinary, cppArgs)]);

	const errors: string[] = [];
	const javaLoaded = java.sections.some(section => section.name === 'SKELETON DATA');
	const cppLoaded = cpp.sections.some(section => section.name === 'SKELETON DATA');
	if (javaLoaded !== cppLoaded) errors.push(javaLoaded ? 'Java loads the file but C++ doesn\'t.' : 'C++ loads the file but Java doesn\'t.');
	if (java.status !== 0) errors.push(`Java exited with ${java.status}:\n${java.stderr.trim()}`);
	if (cpp.status !== 0) errors.push(`C++ exited with ${cpp.status}:\n${cpp.stderr.trim()}`);

	const names = animationNames(java.sections.find(section => section.name === 'SKELETON DATA')?.content);
	const animationResults = new Map<number, AnimationResult>();
	const failedSections: string[] = [];
	const count = Math.max(java.sections.length, cpp.sections.length);
	for (let i = 0; i < count; i++) {
		const javaSection = java.sections[i], cppSection = cpp.sections[i];
		if (!javaSection || !cppSection || javaSection.name !== cppSection.name) {
			errors.push(`Section mismatch at ${i}: java ${javaSection?.name ?? '<end>'} vs cpp ${cppSection?.name ?? '<end>'}`);
			break;
		}
		const name = javaSection.name;
		const pass = javaSection.hash === cppSection.hash;
		if (!pass) failedSections.push(name);
		if (name === 'SKELETON DATA')
			result.data = pass ? 'pass' : 'fail';
		else if (/^(SETUP|SKIN \d+( COPY)?) (SKELETON|DERIVED)$/.test(name)) {
			if (result.setup !== 'fail') result.setup = pass ? 'pass' : 'fail';
		}
		else {
			const match = /^ANIMATION (\d+) (\w+) (SKELETON|ANIMATION STATE|DERIVED)$/.exec(name);
			if (!match) {
				errors.push(`Unexpected section: ${name}`);
				continue;
			}
			const index = Number(match[1]);
			let animation = animationResults.get(index);
			if (!animation) {
				animation = { index, name: names[index] ?? `#${index}`, status: 'pass', failedSections: [] };
				animationResults.set(index, animation);
			}
			if (!pass) {
				animation.status = 'fail';
				animation.failedSections.push(`${match[2]} ${match[3]}`);
			}
		}
	}
	result.animations = [...animationResults.values()].sort((a, b) => a.index - b.index);
	if (errors.length === 0 && result.animations.length !== names.length)
		errors.push(`Expected ${names.length} animations, compared ${result.animations.length}`);

	// Second run for failing files: keep and dump only the first differing sections.
	if (failedSections.length > 0) {
		const keep = new Set(failedSections.slice(0, MAX_DUMPED_SECTIONS));
		const [javaDump, cppDump] = await Promise.all([run('java', javaArgs, keep), run(cppBinary, cppArgs, keep)]);
		const dumpDir = join(OUTPUT_DIR, safeName(`${displayFile.replace(/^examples\//, '')}-${variant}`));
		mkdirSync(dumpDir, { recursive: true });
		for (const name of keep) {
			const javaContent = javaDump.sections.find(section => section.name === name)?.content ?? '';
			const cppContent = cppDump.sections.find(section => section.name === name)?.content ?? '';
			writeFileSync(join(dumpDir, `${safeName(name)}.java.json`), `${javaContent}\n`);
			writeFileSync(join(dumpDir, `${safeName(name)}.cpp.json`), `${cppContent}\n`);
			result.differences.push(`[${name}]`);
			result.differences.push(...describeDifferences(javaContent, cppContent, 20).map(line => `  ${line}`));
		}
		if (failedSections.length > keep.size) result.differences.push(`... ${failedSections.length - keep.size} more differing sections`);
	}

	if (errors.length > 0) result.error = errors.join('\n');
	result.status = !result.error && failedSections.length === 0 ? 'pass' : 'fail';
	return result;
}

const SANITIZER_ENV = { ...process.env, UBSAN_OPTIONS: 'halt_on_error=1:print_stacktrace=1', ASAN_OPTIONS: 'abort_on_error=0' };

interface LoadCheck {
	loaded: boolean;
	/** Failed to load with an error, without crashing. */
	loadError: boolean;
	output: string;
}

/** Runs a loader in --load-check mode (or the spine-c smoke test): the skeleton data loaded if it was printed. */
async function loadCheck (command: string, args: string[], env?: NodeJS.ProcessEnv): Promise<LoadCheck> {
	const output = await run(command, args, new Set(), env);
	const loaded = output.status === 0 && output.sections.some(section => section.name === 'SKELETON DATA');
	const crashed = /runtime error|AddressSanitizer|UndefinedBehaviorSanitizer/.test(output.stderr) || output.status === null || output.status > 1;
	const loadError = !crashed && output.status === 1 &&
		/Unable to load skeleton|Failed to load skeleton data|Error reading binary skeleton data|Error reading JSON skeleton data/.test(output.stderr);
	return { loaded, loadError, output: `exited with ${output.status}:\n${output.stderr.trim().split('\n').slice(0, 8).join('\n')}` };
}

/** For a STALE_EXPORTS file: Java and C++ (and spine-c under the sanitizers) must all fail to load it with an error. Returns null
 * when both Java and C++ load it, so it is compared normally. */
async function staleCheck (jar: string, cppBinary: string, smokeTest: string | null, file: ExportFile): Promise<FileResult[] | null> {
	const atlas = file.atlasPath || '-';
	const java = await loadCheck('java', ['-cp', jar, 'com.esotericsoftware.spine.HeadlessTest', '--load-check', file.path, atlas]);
	const cpp = await loadCheck(cppBinary, ['--load-check', file.path, atlas], SANITIZER_ENV);
	if (java.loaded && cpp.loaded) {
		process.stderr.write(`${relative(SPINE_ROOT, file.path)} is listed in STALE_EXPORTS but loads in Java and C++: comparing it.\n`);
		return null;
	}
	const errors: string[] = [];
	if (java.loaded) errors.push(`Listed as a stale export, but Java loads it while C++ doesn't. C++ ${cpp.output}`);
	else if (!java.loadError) errors.push(`Java must fail to load it with an error, ${java.output}`);
	if (cpp.loaded) errors.push(`C++ loads it while Java doesn't. Java ${java.output}`);
	else if (!cpp.loadError) errors.push(`C++ must fail to load it with an error, ${cpp.output}`);
	if (smokeTest) {
		const spineC = await loadCheck(smokeTest, [file.path, atlas], SANITIZER_ENV);
		if (!spineC.loadError) errors.push(`spine-c must fail to load it with an error, ${spineC.output}`);
	}
	return VARIANTS.map(variant => ({
		file: relative(SPINE_ROOT, file.path),
		variant,
		atlas: file.atlasPath ? relative(SPINE_ROOT, file.atlasPath) : null,
		status: errors.length === 0 ? 'stale' : 'fail',
		data: 'not-run',
		setup: 'not-run',
		animations: [],
		error: errors.length === 0 ? undefined : errors.join('\n'),
		differences: []
	}));
}

function sanitizerFailed (output: RunOutput): boolean {
	return output.status !== 0 || /runtime error|AddressSanitizer|UndefinedBehaviorSanitizer/.test(output.stderr);
}

/** Runs the variant's compare steps without printing, including the DERIVED computations, under the sanitizers. */
async function sanitizeCheck (sanitizeBinary: string, file: ExportFile, result: FileResult): Promise<void> {
	const output = await run(sanitizeBinary, ['--apply-only', file.path, file.atlasPath || '-', result.variant], new Set(), SANITIZER_ENV);
	const failed = sanitizerFailed(output);
	result.sanitize = failed ? 'fail' : 'pass';
	if (failed) {
		result.status = 'fail';
		result.error = `${result.error ? `${result.error}\n` : ''}Sanitizer check exited with ${output.status}:\n${output.stderr.trim()}`;
	}
}

/** Runs the default variant's steps with the default float math (no SPINE_STRICT_MATH) under the sanitizers. */
async function floatMathCheck (binary: string, file: ExportFile, result: FileResult): Promise<void> {
	const output = await run(binary, ['--apply-only', file.path, file.atlasPath || '-', 'default'], new Set(), SANITIZER_ENV);
	const failed = sanitizerFailed(output);
	result.floatMath = failed ? 'fail' : 'pass';
	if (failed) {
		result.status = 'fail';
		result.error = `${result.error ? `${result.error}\n` : ''}Float math sanitizer check exited with ${output.status}:\n${output.stderr.trim()}`;
	}
}

/** Every tests/fixtures/malformed file must fail to load with an error, in C++ and through spine-c, under the sanitizers. */
async function malformedFixturesCheck (sanitizeBinary: string, smokeTest: string): Promise<string[]> {
	const failures: string[] = [];
	if (!existsSync(MALFORMED_FIXTURES_DIR)) return failures;
	for (const name of readdirSync(MALFORMED_FIXTURES_DIR).filter(name => name.endsWith('.json') || name.endsWith('.skel')).sort()) {
		const path = join(MALFORMED_FIXTURES_DIR, name);
		for (const [label, command, args] of [['C++', sanitizeBinary, ['--load-check', path, '-']], ['spine-c', smokeTest, [path, '-']]] as [string, string, string[]][]) {
			const output = await run(command, args, new Set(), SANITIZER_ENV);
			const crashed = /runtime error|AddressSanitizer|UndefinedBehaviorSanitizer/.test(output.stderr) || output.status === null || output.status > 1;
			if (crashed || output.status !== 1 || !/Unable to load skeleton|Failed to load skeleton data/.test(output.stderr))
				failures.push(`${relative(SPINE_ROOT, path)} (${label}): expected a load error, exited with ${output.status}:\n${output.stderr.trim()}`);
		}
	}
	return failures;
}

/** Loads, poses, animates and renders the file through the generated spine-c API (spine-c/tests/smoke-test.c), under the
 * sanitizers. */
async function spineCCheck (smokeTest: string, file: ExportFile, result: FileResult): Promise<void> {
	const output = await run(smokeTest, [file.path, file.atlasPath || '-'], new Set(), SANITIZER_ENV);
	const failed = sanitizerFailed(output);
	result.spineC = failed ? 'fail' : 'pass';
	if (failed) {
		result.status = 'fail';
		result.error = `${result.error ? `${result.error}\n` : ''}spine-c smoke test exited with ${output.status}:\n${output.stderr.trim()}`;
	}
}

/** Loads truncated and byte-flipped variants of the file under the sanitizers: each must fail with an error or load and be
 * usable, never crash (HeadlessTest.cpp malformedCheck). */
async function malformedCheck (sanitizeBinary: string, file: ExportFile, result: FileResult): Promise<void> {
	const output = await run(sanitizeBinary, ['--malformed', file.path, file.atlasPath || '-'], new Set(), SANITIZER_ENV);
	const failed = sanitizerFailed(output);
	result.malformed = failed ? 'fail' : 'pass';
	if (failed) {
		result.status = 'fail';
		result.error = `${result.error ? `${result.error}\n` : ''}Malformed input check exited with ${output.status}:\n${output.stderr.trim()}`;
	}
}

async function runParallel<T> (items: T[], jobs: number, task: (item: T, index: number) => Promise<void>): Promise<void> {
	let next = 0;
	async function worker (): Promise<void> {
		while (next < items.length) {
			const index = next++;
			await task(items[index], index);
		}
	}
	await Promise.all(Array.from({ length: Math.min(jobs, items.length) }, worker));
}

function printTable (results: FileResult[]): void {
	const sanitized = results.some(result => result.sanitize);
	const malformed = results.some(result => result.malformed);
	const spineC = results.some(result => result.spineC);
	const floatMath = results.some(result => result.floatMath);
	console.log(`| file | variant | data | setup/skins | animations (pass/total) |${sanitized ? ' sanitize |' : ''}${malformed ? ' malformed |' : ''}${spineC ? ' spine-c |' : ''}${floatMath ? ' float math |' : ''} status | failing animations |`);
	console.log(`|---|---|---|---|---:|${sanitized ? '---|' : ''}${malformed ? '---|' : ''}${spineC ? '---|' : ''}${floatMath ? '---|' : ''}---|---|`);
	for (const result of results) {
		const passed = result.animations.filter(animation => animation.status === 'pass').length;
		const failing = result.animations.filter(animation => animation.status === 'fail')
			.map(animation => `${animation.name} (${animation.failedSections.join(', ')})`).join('; ');
		console.log(`| ${result.file} | ${result.variant} | ${result.data} | ${result.setup} | ${passed}/${result.animations.length} |${sanitized ? ` ${result.sanitize ?? '-'} |` : ''}${malformed ? ` ${result.malformed ?? '-'} |` : ''}${spineC ? ` ${result.spineC ?? '-'} |` : ''}${floatMath ? ` ${result.floatMath ?? '-'} |` : ''} ${result.status} | ${result.status === 'stale' ? STALE_NOTE : failing || (result.error ? 'error' : '')} |`);
	}
	const filesPassed = results.filter(result => result.status === 'pass').length;
	const stale = results.filter(result => result.status === 'stale');
	const compared = results.length - stale.length;
	const animations = results.flatMap(result => result.animations);
	console.log(`\n${filesPassed}/${compared} file variants pass, ${animations.filter(a => a.status === 'pass').length}/${animations.length} animation variants pass.`);
	if (stale.length > 0) {
		const files = [...new Set(stale.map(result => result.file))];
		console.log(`Skipped ${files.length} ${STALE_NOTE}, which C++ also fails to load: ${files.join(', ')}.`);
	}
}

async function main (): Promise<void> {
	const args = process.argv.slice(2);
	const option = (name: string) => {
		const index = args.indexOf(name);
		return index !== -1 ? args[index + 1] : undefined;
	};
	const noBuild = args.includes('--no-build');
	const sanitize = !args.includes('--no-sanitize');
	const filter = option('--filter');
	const jobs = Number(option('--jobs') ?? Math.max(2, Math.floor(cpus().length / 2)));
	const cppBinary = join(CPP_RELEASE_DIR, 'headless-test');
	const sanitizeBinary = join(CPP_SANITIZE_DIR, 'headless-test');

	rmSync(OUTPUT_DIR, { recursive: true, force: true });
	mkdirSync(OUTPUT_DIR, { recursive: true });
	if (!noBuild) {
		process.stderr.write('Building Java headless test...\n');
		buildJava();
		process.stderr.write('Building C++ headless test (release)...\n');
		buildCpp(CPP_RELEASE_DIR, 'Release', false);
		if (sanitize) {
			process.stderr.write('Building C++ headless test (debug, sanitizers)...\n');
			buildCpp(CPP_SANITIZE_DIR, 'Debug', true);
			process.stderr.write('Building spine-c smoke test (debug, sanitizers)...\n');
			buildSpineC(SPINE_C_SANITIZE_DIR);
			process.stderr.write('Building C++ headless test (debug, sanitizers, float math)...\n');
			buildCpp(CPP_SANITIZE_FLOAT_DIR, 'Debug', true, false);
		}
	}
	const jar = newestJar();
	if (!existsSync(cppBinary)) throw new Error(`C++ headless test not found: ${cppBinary}; run without --no-build.`);
	if (sanitize && !existsSync(sanitizeBinary)) throw new Error(`C++ sanitizer headless test not found: ${sanitizeBinary}; run without --no-build.`);

	const files = discoverExports().filter(file => !filter || relative(SPINE_ROOT, file.path).includes(filter));
	const tasks = files.flatMap(file => VARIANTS.map(variant => ({ file, variant })));
	const results: FileResult[] = new Array(tasks.length);
	let done = 0;
	const startTime = Date.now();
	// Stale exports are checked once per file, for both variants.
	const staleChecks = new Map<string, Promise<FileResult[] | null>>();
	const smokeTest = sanitize ? join(SPINE_C_SANITIZE_DIR, 'smoke-test') : null;
	await runParallel(tasks, jobs, async ({ file, variant }, index) => {
		if (STALE_EXPORTS.has(relative(SPINE_ROOT, file.path))) {
			let check = staleChecks.get(file.path);
			if (!check) staleChecks.set(file.path, check = staleCheck(jar, sanitize ? sanitizeBinary : cppBinary, smokeTest, file));
			const staleResults = await check;
			if (staleResults) {
				const result = results[index] = staleResults[VARIANTS.indexOf(variant)];
				process.stderr.write(`[${++done}/${tasks.length}] ${result.file} (${variant}): ${result.status === 'stale' ? STALE_NOTE : 'fail'}\n`);
				return;
			}
		}
		const result = await compareFile(jar, cppBinary, file, variant);
		if (sanitize) {
			await sanitizeCheck(sanitizeBinary, file, result);
			if (variant === 'default') {
				await malformedCheck(sanitizeBinary, file, result);
				await spineCCheck(join(SPINE_C_SANITIZE_DIR, 'smoke-test'), file, result);
				await floatMathCheck(join(CPP_SANITIZE_FLOAT_DIR, 'headless-test'), file, result);
			}
		}
		results[index] = result;
		const passed = result.animations.filter(animation => animation.status === 'pass').length;
		process.stderr.write(`[${++done}/${tasks.length}] ${result.file} (${variant}): ${result.status} (data ${result.data}, ${passed}/${result.animations.length} animations${result.sanitize ? `, sanitize ${result.sanitize}` : ''}${result.malformed ? `, malformed ${result.malformed}` : ''})\n`);
	});
	const malformedFailures = sanitize && !filter ? await malformedFixturesCheck(sanitizeBinary, join(SPINE_C_SANITIZE_DIR, 'smoke-test')) : [];
	process.stderr.write(`Compared ${files.length} files (${tasks.length} variants) in ${((Date.now() - startTime) / 1000).toFixed(1)}s.\n`);

	writeFileSync(join(OUTPUT_DIR, 'results.json'), `${JSON.stringify(results, null, 2)}\n`);
	printTable(results);
	for (const result of results) {
		if (result.status !== 'fail') continue;
		console.error(`\nFAIL ${result.file} (${result.variant})`);
		if (result.error) console.error(result.error);
		console.error(result.differences.slice(0, 40).join('\n'));
	}
	if (sanitize && !filter) {
		const count = existsSync(MALFORMED_FIXTURES_DIR) ? readdirSync(MALFORMED_FIXTURES_DIR).filter(name => /\.(json|skel)$/.test(name)).length : 0;
		console.log(`Malformed fixtures: ${count - new Set(malformedFailures.map(f => f.split(' ')[0])).size}/${count} fail to load with an error (C++ and spine-c).`);
		for (const failure of malformedFailures) console.error(`\nFAIL ${failure}`);
	}
	if (results.some(result => result.status === 'fail') || malformedFailures.length > 0) process.exitCode = 1;
}

main().catch(error => {
	console.error(error);
	process.exitCode = 1;
});
