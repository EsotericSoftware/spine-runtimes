#!/usr/bin/env node

// Runs the spine-webgl renderer benchmark (tests/render-bench) in headless Chromium and writes the results, and optionally
// screenshots of each scene's first frame, and compares them against an earlier run's.
//
// Usage: npx tsx src/render-bench.ts [--scenes fullscreen,crowd,blend,spineboy] [--frames 120] [--warmup 20]
//        [--size 1280x720] [--webgl1] [--out <dir>] [--shots] [--compare <dir with earlier shots>] [--tolerance 2]
//        [--runtime <spine-webgl.js path relative to the repository root>] [--serve <port>]
// --serve only serves the repository root (for opening tests/render-bench/index.html on another device) and waits.
//
// The browser is the Playwright headless shell: CHROMIUM=<path> or the newest one in ~/.cache/ms-playwright. Without a GPU
// Chromium renders WebGL with SwiftShader, so absolute GPU times are CPU times; compare runs on the same machine only.

import { existsSync, mkdirSync, readdirSync, readFileSync, writeFileSync } from 'node:fs';
import { createServer } from 'node:http';
import { homedir } from 'node:os';
import { dirname, extname, join, normalize, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { deflateSync, inflateSync } from 'node:zlib';
import { chromium } from 'playwright-core';

const __dirname = dirname(fileURLToPath(import.meta.url));
const SPINE_ROOT = resolve(__dirname, '../..');

function arg (name: string, fallback?: string): string | undefined {
	const i = process.argv.indexOf('--' + name);
	if (i === -1) return fallback;
	const value = process.argv[i + 1];
	return value === undefined || value.startsWith('--') ? 'true' : value;
}

const TYPES: Record<string, string> = {
	'.html': 'text/html', '.js': 'text/javascript', '.json': 'application/json', '.atlas': 'text/plain', '.png': 'image/png',
	'.skel': 'application/octet-stream', '.map': 'application/json'
};

function serve (port: number): Promise<{ port: number, close: () => void }> {
	const server = createServer((request, response) => {
		const path = normalize(join(SPINE_ROOT, decodeURIComponent((request.url || '/').split('?')[0])));
		if (!path.startsWith(SPINE_ROOT) || !existsSync(path)) {
			response.writeHead(404);
			response.end();
			return;
		}
		try {
			const data = readFileSync(path);
			response.writeHead(200, { 'content-type': TYPES[extname(path)] || 'application/octet-stream', 'cache-control': 'no-store' });
			response.end(data);
		} catch {
			response.writeHead(404);
			response.end();
		}
	});
	return new Promise(done => server.listen(port, () => {
		const address = server.address();
		done({ port: typeof address === 'object' && address ? address.port : port, close: () => server.close() });
	}));
}

function chromiumPath (): string {
	if (process.env.CHROMIUM) return process.env.CHROMIUM;
	const cache = join(homedir(), '.cache', 'ms-playwright');
	const shells = existsSync(cache) ? readdirSync(cache).filter(d => d.startsWith('chromium_headless_shell-')).sort().reverse() : [];
	for (const shell of shells) {
		const path = join(cache, shell, 'chrome-linux', 'headless_shell');
		if (existsSync(path)) return path;
	}
	throw new Error('No Chromium found: set CHROMIUM.');
}

// PNG without dependencies: RGBA8, rows flipped from GL's bottom-up order.
const CRC_TABLE = new Int32Array(256).map((_, n) => {
	let c = n;
	for (let k = 0; k < 8; k++) c = c & 1 ? 0xedb88320 ^ (c >>> 1) : c >>> 1;
	return c;
});

function crc32 (data: Buffer): number {
	let c = -1;
	for (const byte of data) c = CRC_TABLE[(c ^ byte) & 0xff] ^ (c >>> 8);
	return (c ^ -1) >>> 0;
}

function chunk (type: string, data: Buffer): Buffer {
	const length = Buffer.alloc(4), crc = Buffer.alloc(4), typed = Buffer.concat([Buffer.from(type, 'ascii'), data]);
	length.writeUInt32BE(data.length);
	crc.writeUInt32BE(crc32(typed));
	return Buffer.concat([length, typed, crc]);
}

function encodePng (width: number, height: number, rgba: Uint8Array): Buffer {
	const raw = Buffer.alloc((width * 4 + 1) * height);
	for (let y = 0; y < height; y++) {
		const source = (height - 1 - y) * width * 4;
		raw[y * (width * 4 + 1)] = 0;
		raw.set(rgba.subarray(source, source + width * 4), y * (width * 4 + 1) + 1);
	}
	const header = Buffer.alloc(13);
	header.writeUInt32BE(width, 0);
	header.writeUInt32BE(height, 4);
	header[8] = 8;
	header[9] = 6;
	return Buffer.concat([Buffer.from([137, 80, 78, 71, 13, 10, 26, 10]), chunk('IHDR', header),
		chunk('IDAT', deflateSync(raw)), chunk('IEND', Buffer.alloc(0))]);
}

/** Decodes the PNGs encodePng writes (RGBA8, filter 0), back to bottom-up rows. */
function decodePng (png: Buffer): { width: number, height: number, rgba: Uint8Array } {
	let offset = 8, width = 0, height = 0;
	const idat: Buffer[] = [];
	while (offset < png.length) {
		const length = png.readUInt32BE(offset), type = png.toString('ascii', offset + 4, offset + 8);
		const data = png.subarray(offset + 8, offset + 8 + length);
		if (type === 'IHDR') {
			width = data.readUInt32BE(0);
			height = data.readUInt32BE(4);
		} else if (type === 'IDAT') idat.push(data);
		offset += 12 + length;
	}
	const raw = inflateSync(Buffer.concat(idat)), rgba = new Uint8Array(width * height * 4);
	for (let y = 0; y < height; y++) {
		const row = y * (width * 4 + 1) + 1;
		rgba.set(raw.subarray(row, row + width * 4), (height - 1 - y) * width * 4);
	}
	return { width, height, rgba };
}

interface Diff { pixels: number, differing: number, maxDelta: number }

function diffImages (a: Uint8Array, b: Uint8Array, width: number, height: number, tolerance: number, out: Uint8Array): Diff {
	let differing = 0, maxDelta = 0;
	for (let i = 0; i < width * height; i++) {
		let delta = 0;
		for (let c = 0; c < 4; c++) delta = Math.max(delta, Math.abs(a[i * 4 + c] - b[i * 4 + c]));
		maxDelta = Math.max(maxDelta, delta);
		const bad = delta > tolerance;
		if (bad) differing++;
		out[i * 4] = bad ? 255 : a[i * 4] >> 2;
		out[i * 4 + 1] = bad ? 0 : a[i * 4 + 1] >> 2;
		out[i * 4 + 2] = bad ? 0 : a[i * 4 + 2] >> 2;
		out[i * 4 + 3] = 255;
	}
	return { pixels: width * height, differing, maxDelta };
}

async function main () {
	const port = Number(arg('serve', '0'));
	if (arg('serve')) {
		const server = await serve(port);
		console.log(`Serving ${SPINE_ROOT} at http://localhost:${server.port}/tests/render-bench/index.html`);
		return;
	}

	const out = resolve(arg('out', join(SPINE_ROOT, 'tests', 'output', 'render-bench'))!);
	mkdirSync(out, { recursive: true });
	const shots = arg('shots') === 'true' || !!arg('compare');
	const query = new URLSearchParams({
		scenes: arg('scenes', 'fullscreen,crowd,blend,spineboy')!,
		frames: arg('frames', '120')!,
		warmup: arg('warmup', '20')!,
		size: arg('size', '1280x720')!,
		dpr: '1'
	});
	if (arg('webgl1')) query.set('webgl', '1');
	const runtime = arg('runtime'); // Another spine-webgl IIFE build, relative to the repository root.
	if (runtime) query.set('runtime', '/' + runtime);
	if (shots) query.set('shots', '1');

	const server = await serve(0);
	const browser = await chromium.launch({
		executablePath: chromiumPath(),
		args: ['--use-angle=swiftshader', '--enable-unsafe-swiftshader', '--ignore-gpu-blocklist', '--enable-webgl-draft-extensions']
	});
	try {
		const page = await browser.newPage({ viewport: { width: 800, height: 600 } });
		const logs: string[] = [];
		page.on('console', m => logs.push(m.type() + ': ' + m.text()));
		page.on('pageerror', e => logs.push('pageerror: ' + e.message));
		await page.goto(`http://localhost:${server.port}/tests/render-bench/index.html?${query}`);
		await page.waitForFunction(() => (window as any).benchDone === true, null, { timeout: 30 * 60 * 1000, polling: 500 });
		const error = await page.evaluate(() => (window as any).benchError);
		if (error) throw new Error(error + '\n' + logs.join('\n'));
		const results = await page.evaluate(() => {
			const r = (window as any).benchResults;
			for (const scene of r.results) {
				if (scene.shot) scene.shot.rgba = Array.from(scene.shot.rgba);
			}
			return r;
		});

		const tolerance = Number(arg('tolerance', '2'));
		const compare = arg('compare');
		let failed = false;
		for (const scene of results.results) {
			const shot = scene.shot;
			delete scene.shot;
			const line = [`${scene.scene.padEnd(10)} ${scene.size} n=${scene.skeletons}`, `cpu ${scene.cpuMs.median} ms`,
				`frame ${scene.frameMs.median} ms (p90 ${scene.frameMs.p90})`, `gpu ${scene.gpuMs ? scene.gpuMs.median + ' ms' : '-'}`,
				`draws ${scene.gl.draws}`, `target binds ${scene.gl.targetBinds}`, `clears ${scene.gl.clears}`,
				`upload ${Math.round(scene.gl.uploadBytes / 1024)} KB`];
			if (scene.metrics) line.push(`segment checks ${scene.metrics.segmentChecks}`, `vector px ${scene.metrics.vectorPixels}`);
			if (!shot) {
				console.log(line.join(', '));
				continue;
			}
			const rgba = Uint8Array.from(shot.rgba);
			writeFileSync(join(out, `${scene.scene}.png`), encodePng(shot.width, shot.height, rgba));
			if (compare) {
				const baselinePath = join(resolve(compare), `${scene.scene}.png`);
				if (!existsSync(baselinePath)) line.push('no baseline');
				else {
					const baseline = decodePng(readFileSync(baselinePath));
					if (baseline.width !== shot.width || baseline.height !== shot.height) {
						line.push('size differs from baseline');
						failed = true;
					} else {
						const diff = new Uint8Array(rgba.length);
						const d = diffImages(rgba, baseline.rgba, shot.width, shot.height, tolerance, diff);
						scene.diff = d;
						line.push(`diff ${d.differing} px over ${tolerance} (max ${d.maxDelta})`);
						if (d.differing > 0) {
							failed = true;
							writeFileSync(join(out, `${scene.scene}-diff.png`), encodePng(shot.width, shot.height, diff));
						}
					}
				}
			}
			console.log(line.join(', '));
		}
		console.log(results.renderer);
		writeFileSync(join(out, 'results.json'), JSON.stringify(results, null, '\t'));
		if (failed) process.exitCode = 1;
	} finally {
		await browser.close();
		server.close();
	}
}

main().catch(e => {
	console.error(e);
	process.exit(1);
});
