#!/usr/bin/env node

import { execFileSync, spawnSync } from 'child_process';
import { existsSync, mkdirSync, readdirSync, rmSync, statSync, writeFileSync } from 'fs';
import { basename, dirname, extname, join, relative, resolve } from 'path';
import { fileURLToPath } from 'url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = dirname(__filename);
const SPINE_ROOT = resolve(__dirname, '../..');
const EXAMPLES_DIR = join(SPINE_ROOT, 'examples');
const FIXTURES_DIR = join(SPINE_ROOT, 'tests', 'fixtures');
/** Invalid files that must fail to load with an error: compare-all checks them under the sanitizers, they are not compared. */
const MALFORMED_FIXTURES_DIR = join(FIXTURES_DIR, 'malformed');
const JAVA_DIR = join(SPINE_ROOT, 'spine-libgdx');
const OUTPUT_DIR = join(SPINE_ROOT, 'tests', 'output', 'java-load-all');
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

interface ExportFile {
	path: string;
	atlasPath?: string;
	pairKey: string;
}

interface FileResult {
	file: string;
	atlas: string | null;
	status: 'pass' | 'fail';
	animationsApplied: number | null;
	animationSteps: number | null;
	pair: 'identical' | 'different' | 'missing' | 'not-checked';
	error?: string;
	difference?: string;
	differenceSummary?: string;
	differenceCategories?: DifferenceCategories;
	skeletonData?: string;
}

type DifferenceCategoryName =
	| 'hashFormat'
	| 'floatQuantization'
	| 'orderingIds'
	| 'boneVisibility'
	| 'slotDarkAlpha'
	| 'ikBendDirection'
	| 'other';

interface DifferenceCategory {
	count: number;
	maxDifference?: number;
	examples: string[];
}

type DifferenceCategories = Record<DifferenceCategoryName, DifferenceCategory>;

function restoreEclipseMetadata (): void {
	execFileSync('git', ['checkout', '--', ...ECLIPSE_METADATA], { cwd: SPINE_ROOT, stdio: 'ignore' });
	for (const path of GENERATED_FACTORY_PATHS) rmSync(join(SPINE_ROOT, path), { force: true });
}

function buildJava (): string {
	const gradlew = join(JAVA_DIR, 'gradlew');
	try {
		execFileSync(gradlew, [':spine-libgdx-tests:fatJar'], { cwd: JAVA_DIR, stdio: 'inherit' });
	} finally {
		restoreEclipseMetadata();
	}

	const libsDir = join(JAVA_DIR, 'spine-libgdx-tests', 'build', 'libs');
	const jars = readdirSync(libsDir)
		.filter(file => file.startsWith('spine-headless-test-') && file.endsWith('.jar'))
		.map(file => join(libsDir, file))
		.sort((a, b) => statSync(b).mtimeMs - statSync(a).mtimeMs);
	if (jars.length === 0) throw new Error(`No headless test jar found in ${libsDir}`);
	return jars[0];
}

function findExistingJar (): string {
	const libsDir = join(JAVA_DIR, 'spine-libgdx-tests', 'build', 'libs');
	if (!existsSync(libsDir)) throw new Error('Java test jar is missing; run without --no-build.');
	const jars = readdirSync(libsDir)
		.filter(file => file.startsWith('spine-headless-test-') && file.endsWith('.jar'))
		.map(file => join(libsDir, file))
		.sort((a, b) => statSync(b).mtimeMs - statSync(a).mtimeMs);
	if (jars.length === 0) throw new Error('Java test jar is missing; run without --no-build.');
	return jars[0];
}

function commonPrefixLength (a: string, b: string): number {
	let length = 0;
	while (length < a.length && length < b.length && a[length] === b[length]) length++;
	return length;
}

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
			exports.push({
				path,
				atlasPath: chooseAtlas(path, atlasPaths),
				pairKey: join(exportDir, basename(name, extname(name)))
			});
		}
	}
	for (const path of discoverFixtures()) exports.push({ path, pairKey: join(dirname(path), basename(path, extname(path))) });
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

function parseSuccessfulOutput (output: string): { skeletonData: string; animationsApplied: number; animationSteps: number } {
	const dataMarker = '=== SKELETON DATA ===';
	const checkMarker = '=== LOAD CHECK ===';
	const dataStart = output.indexOf(dataMarker);
	const checkStart = output.indexOf(checkMarker);
	if (dataStart === -1 || checkStart === -1 || checkStart <= dataStart) throw new Error('HeadlessTest output markers are missing.');
	const skeletonData = output.slice(dataStart + dataMarker.length, checkStart).trim();
	JSON.parse(skeletonData);
	const summaryText = output.slice(checkStart + checkMarker.length).trim().split(/\r?\n/)[0];
	const summary = JSON.parse(summaryText) as { animationsApplied: number; animationSteps: number };
	return { skeletonData, animationsApplied: summary.animationsApplied, animationSteps: summary.animationSteps };
}

function safeOutputName (file: string): string {
	return relative(file.startsWith(EXAMPLES_DIR) ? EXAMPLES_DIR : SPINE_ROOT, file).replaceAll('/', '__').replace(/\.(json|skel)$/, '');
}

function runFile (jar: string, file: ExportFile): FileResult {
	const displayFile = relative(SPINE_ROOT, file.path);
	const atlasArgument = file.atlasPath || '-';
	const atlasDisplay = file.atlasPath ? relative(SPINE_ROOT, file.atlasPath) : null;
	const process = spawnSync('java', ['-cp', jar, 'com.esotericsoftware.spine.HeadlessTest', '--load-check', file.path, atlasArgument], {
		cwd: SPINE_ROOT,
		encoding: 'utf8',
		maxBuffer: 256 * 1024 * 1024
	});
	if (process.status !== 0) {
		return {
			file: displayFile,
			atlas: atlasDisplay,
			status: 'fail',
			animationsApplied: null,
			animationSteps: null,
			pair: 'not-checked',
			error: [process.stderr, process.stdout, process.error?.message].filter(Boolean).join('\n').trim()
		};
	}

	try {
		const parsed = parseSuccessfulOutput(process.stdout);
		writeFileSync(join(OUTPUT_DIR, `${safeOutputName(file.path)}-${extname(file.path).slice(1)}.json`), `${parsed.skeletonData}\n`);
		return {
			file: displayFile,
			atlas: atlasDisplay,
			status: 'pass',
			animationsApplied: parsed.animationsApplied,
			animationSteps: parsed.animationSteps,
			pair: 'not-checked',
			skeletonData: parsed.skeletonData
		};
	} catch (error: any) {
		return {
			file: displayFile,
			atlas: atlasDisplay,
			status: 'fail',
			animationsApplied: null,
			animationSteps: null,
			pair: 'not-checked',
			error: `${error.message}\n${process.stdout}`.trim()
		};
	}
}

function createDifferenceCategories (): DifferenceCategories {
	return {
		hashFormat: { count: 0, examples: [] },
		floatQuantization: { count: 0, maxDifference: 0, examples: [] },
		orderingIds: { count: 0, examples: [] },
		boneVisibility: { count: 0, examples: [] },
		slotDarkAlpha: { count: 0, examples: [] },
		ikBendDirection: { count: 0, examples: [] },
		other: { count: 0, examples: [] }
	};
}

function addDifference (
	categories: DifferenceCategories,
	categoryName: DifferenceCategoryName,
	path: string,
	jsonValue: any,
	binaryValue: any
): void {
	const category = categories[categoryName];
	category.count++;
	if (categoryName === 'floatQuantization') {
		const difference = Math.abs(jsonValue - binaryValue);
		category.maxDifference = Math.max(category.maxDifference || 0, difference);
	}
	if (category.examples.length < 8)
		category.examples.push(`${path}: ${JSON.stringify(jsonValue)} != ${JSON.stringify(binaryValue)}`);
}

function timelineKey (value: any): string | undefined {
	if (value === null || typeof value !== 'object' || typeof value.type !== 'string') return undefined;
	const fields = ['type', 'name', 'slotIndex', 'boneIndex', 'groupIndex', 'constraintIndex', 'attachment', 'offset'];
	return JSON.stringify(fields.map(field => value[field] ?? null));
}

function summarizeDifferences (jsonText: string, binaryText: string): DifferenceCategories {
	const categories = createDifferenceCategories();

	function categoryFor (path: string, jsonValue: any, binaryValue: any): DifferenceCategoryName {
		if (path === '$.hash') return 'hashFormat';
		if (/^\$\.bones\[\d+\]\.visible$/.test(path)) return 'boneVisibility';
		if (/^\$\.slots\[\d+\]\.setupPose\.darkColor\.a$/.test(path)) return 'slotDarkAlpha';
		if (/^\$\.constraints\[\d+\]\.setupPose\.bendDirection$/.test(path)) return 'ikBendDirection';
		if (/\.(?:id|refString)$/.test(path) || /\.propertyIds\[\d+\]$/.test(path)) return 'orderingIds';
		if (typeof jsonValue === 'number' && typeof binaryValue === 'number') return 'floatQuantization';
		return 'other';
	}

	function compare (jsonValue: any, binaryValue: any, path: string): void {
		if (jsonValue === binaryValue) return;

		if (Array.isArray(jsonValue) && Array.isArray(binaryValue)) {
			if (/\.timelines$/.test(path) && jsonValue.length === binaryValue.length) {
				const jsonKeys = jsonValue.map(timelineKey);
				const binaryKeys = binaryValue.map(timelineKey);
				const validKeys = jsonKeys.every(key => key !== undefined)
					&& binaryKeys.every(key => key !== undefined)
					&& new Set(jsonKeys).size === jsonKeys.length
					&& new Set(binaryKeys).size === binaryKeys.length
					&& [...jsonKeys].sort().join('\0') === [...binaryKeys].sort().join('\0');
				if (validKeys) {
					if (jsonKeys.some((key, index) => key !== binaryKeys[index])) {
						const category = categories.orderingIds;
						category.count++;
						if (category.examples.length < 8) category.examples.push(`${path}: same timelines, different order`);
					}
					const binaryByKey = new Map(binaryKeys.map((key, index) => [key!, binaryValue[index]]));
					for (let i = 0; i < jsonValue.length; i++)
						compare(jsonValue[i], binaryByKey.get(jsonKeys[i]!)!, `${path}[${i}]`);
					return;
				}
			}
			if (jsonValue.length !== binaryValue.length)
				addDifference(categories, 'other', `${path}.length`, jsonValue.length, binaryValue.length);
			for (let i = 0; i < Math.min(jsonValue.length, binaryValue.length); i++)
				compare(jsonValue[i], binaryValue[i], `${path}[${i}]`);
			return;
		}

		if (jsonValue !== null && binaryValue !== null && typeof jsonValue === 'object' && typeof binaryValue === 'object') {
			const jsonKeys = Object.keys(jsonValue).sort();
			const binaryKeys = Object.keys(binaryValue).sort();
			if (jsonKeys.join('\0') !== binaryKeys.join('\0'))
				addDifference(categories, 'other', `${path} keys`, jsonKeys, binaryKeys);
			for (const key of jsonKeys)
				if (Object.hasOwn(binaryValue, key)) compare(jsonValue[key], binaryValue[key], `${path}.${key}`);
			return;
		}

		addDifference(categories, categoryFor(path, jsonValue, binaryValue), path, jsonValue, binaryValue);
	}

	compare(JSON.parse(jsonText), JSON.parse(binaryText), '$');
	return categories;
}

function formatDifferenceCategories (categories: DifferenceCategories): string {
	const labels: Record<DifferenceCategoryName, string> = {
		hashFormat: 'hash format',
		floatQuantization: 'float quantization',
		orderingIds: 'ordering/IDs',
		boneVisibility: 'BoneData.visible',
		slotDarkAlpha: 'slot dark alpha',
		ikBendDirection: 'IK bendDirection',
		other: 'other'
	};
	return (Object.keys(categories) as DifferenceCategoryName[])
		.filter(name => categories[name].count > 0)
		.map(name => {
			const category = categories[name];
			const max = name === 'floatQuantization' ? `, max ${category.maxDifference}` : '';
			return `${labels[name]}: ${category.count}${max}`;
		})
		.join('; ');
}

function differenceDetails (categories: DifferenceCategories): string {
	const lines: string[] = [];
	for (const [name, category] of Object.entries(categories) as [DifferenceCategoryName, DifferenceCategory][]) {
		if (category.count === 0) continue;
		lines.push(`[${name}] ${category.count}`);
		lines.push(...category.examples);
	}
	return lines.join('\n');
}

function comparePairs (files: ExportFile[], results: FileResult[]): void {
	const resultByFile = new Map(results.map(result => [result.file, result]));
	const pairs = new Map<string, ExportFile[]>();
	for (const file of files) {
		const pair = pairs.get(file.pairKey) || [];
		pair.push(file);
		pairs.set(file.pairKey, pair);
	}

	for (const pairFiles of pairs.values()) {
		const jsonFile = pairFiles.find(file => file.path.endsWith('.json'));
		const skelFile = pairFiles.find(file => file.path.endsWith('.skel'));
		const pairResults = pairFiles.map(file => resultByFile.get(relative(SPINE_ROOT, file.path))!).filter(Boolean);
		if (!jsonFile || !skelFile) {
			for (const result of pairResults) result.pair = 'missing';
			continue;
		}
		const jsonResult = resultByFile.get(relative(SPINE_ROOT, jsonFile.path))!;
		const skelResult = resultByFile.get(relative(SPINE_ROOT, skelFile.path))!;
		if (jsonResult.status !== 'pass' || skelResult.status !== 'pass') {
			jsonResult.pair = skelResult.pair = 'not-checked';
			continue;
		}
		if (jsonResult.skeletonData === skelResult.skeletonData) {
			jsonResult.pair = skelResult.pair = 'identical';
		} else {
			const categories = summarizeDifferences(jsonResult.skeletonData!, skelResult.skeletonData!);
			const differenceSummary = formatDifferenceCategories(categories);
			const difference = differenceDetails(categories);
			jsonResult.pair = skelResult.pair = 'different';
			jsonResult.differenceCategories = skelResult.differenceCategories = categories;
			jsonResult.differenceSummary = skelResult.differenceSummary = differenceSummary;
			jsonResult.difference = skelResult.difference = difference;
			writeFileSync(join(OUTPUT_DIR, `${safeOutputName(jsonFile.path)}-difference.txt`), `${differenceSummary}\n${difference}\n`);
		}
	}
}

function printTable (results: FileResult[]): void {
	console.log('| file | status | animations | steps | JSON vs binary | atlas |');
	console.log('|---|---:|---:|---:|---|---|');
	for (const result of results) {
		const pair = result.differenceSummary ? `${result.pair}: ${result.differenceSummary}` : result.pair;
		console.log(
			`| ${result.file} | ${result.status} | ${result.animationsApplied ?? '-'} | ${result.animationSteps ?? '-'} | ${pair} | ${result.atlas ?? 'none'} |`
		);
	}
}

function main (): void {
	mkdirSync(OUTPUT_DIR, { recursive: true });
	const noBuild = process.argv.includes('--no-build');
	const jar = noBuild ? findExistingJar() : buildJava();
	const files = discoverExports();
	const results: FileResult[] = [];
	for (const [index, file] of files.entries()) {
		process.stderr.write(`[${index + 1}/${files.length}] ${relative(SPINE_ROOT, file.path)}... `);
		const result = runFile(jar, file);
		results.push(result);
		process.stderr.write(`${result.status}${result.animationsApplied == null ? '' : ` (${result.animationsApplied} animations)`}\n`);
	}
	comparePairs(files, results);
	writeFileSync(join(OUTPUT_DIR, 'results.json'), `${JSON.stringify(results.map(({ skeletonData, ...result }) => result), null, 2)}\n`);
	printTable(results);

	for (const result of results)
		if (result.error) console.error(`\nFAIL ${result.file}\n${result.error}`);

	// JSON/binary differences are informational. Only loading or animation application failures fail the run.
	const failed = results.some(result => result.status === 'fail');
	if (failed) process.exitCode = 1;
}

main();
