// Renderer benchmark for spine-webgl: the same scenes as RenderBench.java, plus GPU timing and screenshots.
//
// Scenes:
// - fullscreen: the shapes fixture zoomed so its shapes cover the whole view (per pixel vector shader cost).
// - crowd: 20 animated copies of the shapes fixture in a grid (CPU compile and upload cost).
// - blend: 20 copies of the blend modes fixture (offscreen passes: groups, group clips, special blend modes).
// - clips: 20 copies of the blend modes fixture with group clips on its combined groups (not in the default set).
// - spineboy: 20 animated spineboys (raster only reference).
//
// Query parameters: scenes=<comma list>, frames=<n> (default 120), warmup=<n> (default 20), size=<w>x<h> (default the
// window), webgl=1 (WebGL1 only), shots=1 (capture each scene's first frame as RGBA), dpr=<n> (canvas pixels per CSS
// pixel when sized by the window).
//
// Results are in window.benchResults when window.benchDone is true, and shown on the page.

const params = new URLSearchParams(location.search);
const ROOT = params.get("root") || "../..";
const FIXTURES = ROOT + "/tests/fixtures";
const ASSETS = ROOT + "/spine-ts/assets";

const SCENES = {
	fullscreen: { file: FIXTURES + "/export-copy/shapes.json", anim: "anim", time: 0.5, count: 1, fit: "cover", animate: false },
	crowd: { file: FIXTURES + "/export-copy/shapes.json", anim: "anim", time: 0, count: 20, fit: "grid", animate: true },
	blend: { file: FIXTURES + "/blend/blend-modes.json", anim: null, time: 0, count: 20, fit: "grid", animate: false },
	clips: { file: FIXTURES + "/render/group-clips.json", anim: null, time: 0, count: 20, fit: "grid", animate: false },
	spineboy: { file: ASSETS + "/spineboy-pro.json", atlas: ASSETS + "/spineboy-pma.atlas", anim: "walk", time: 0, count: 20, fit: "grid", animate: true }
};

/** Counts the GL work a frame issues: draws, render target binds, clears, uploads. */
function instrument (gl) {
	const counts = { draws: 0, targetBinds: 0, hostBinds: 0, clears: 0, uploadBytes: 0, invalidates: 0 };
	const wrap = (name, f) => {
		const original = gl[name];
		if (!original) return;
		gl[name] = function () {
			f(arguments);
			return original.apply(gl, arguments);
		};
	};
	wrap("drawElements", () => counts.draws++);
	wrap("drawArrays", () => counts.draws++);
	wrap("drawElementsInstanced", () => counts.draws++);
	wrap("drawArraysInstanced", () => counts.draws++);
	wrap("clear", () => counts.clears++);
	wrap("invalidateFramebuffer", () => counts.invalidates++);
	wrap("bindFramebuffer", (a) => {
		if (a[1]) counts.targetBinds++;
		else counts.hostBinds++;
	});
	const bytes = (a) => {
		for (const v of a) if (v && v.byteLength !== undefined) return v.byteLength;
		return 0;
	};
	wrap("bufferData", (a) => counts.uploadBytes += typeof a[1] === "number" ? 0 : bytes(a));
	wrap("bufferSubData", (a) => counts.uploadBytes += bytes(a));
	wrap("texImage2D", (a) => counts.uploadBytes += bytes(a));
	wrap("texSubImage2D", (a) => counts.uploadBytes += bytes(a));
	return {
		counts,
		reset () {
			for (const k in counts) counts[k] = 0;
		}
	};
}

function loadScene (am, scene) {
	if (scene.atlas) am.loadTextureAtlas(scene.atlas);
	am.loadJson(scene.file);
}

function createSkeletons (am, scene, fallbackAtlas) {
	let loader;
	if (scene.atlas)
		loader = new spine.AttachmentLoaderAtlas(am.require(scene.atlas));
	else {
		// Fixtures have no atlas: every region resolves to the same region of an example atlas.
		const atlas = am.require(fallbackAtlas);
		loader = new spine.AttachmentLoaderAtlas(atlas);
		loader.findRegion = () => atlas.findRegion("goggles");
	}
	const json = new spine.SkeletonJson(loader);
	const data = json.readSkeletonData(am.require(scene.file));
	const items = [];
	for (let i = 0; i < scene.count; i++) {
		const skeleton = new spine.Skeleton(data);
		const state = new spine.AnimationState(new spine.AnimationStateData(data));
		if (scene.anim) state.setAnimation(0, scene.anim, true);
		// Copies start at different times so animated crowds don't share poses.
		state.update(scene.time + (scene.animate ? i * 0.137 : 0));
		state.apply(skeleton);
		skeleton.updateWorldTransform(spine.Physics.update);
		items.push({ skeleton, state });
	}
	const offset = new spine.Vector2(), size = new spine.Vector2();
	items[0].skeleton.getBounds(offset, size, []);
	return { items, bounds: { x: offset.x, y: offset.y, w: size.x, h: size.y } };
}

/** Positions the copies in a grid, or zooms on the first one to cover the view. Returns the camera settings. */
function layout (scene, set, width, height) {
	const b = set.bounds;
	if (scene.fit === "cover") {
		// Zoom so the bounds' smaller side covers the view's larger side: shapes cover the view.
		const zoom = Math.min(b.w / width, b.h / height) * 0.5;
		return { x: b.x + b.w / 2, y: b.y + b.h / 2, zoom };
	}
	const n = set.items.length, columns = Math.ceil(Math.sqrt(n * width / height)), rows = Math.ceil(n / columns);
	const cellW = b.w * 1.1, cellH = b.h * 1.1;
	for (let i = 0; i < n; i++) {
		const skeleton = set.items[i].skeleton;
		skeleton.x = (i % columns) * cellW - b.x;
		skeleton.y = Math.floor(i / columns) * cellH - b.y;
		skeleton.updateWorldTransform(spine.Physics.update);
	}
	const totalW = columns * cellW, totalH = rows * cellH;
	return { x: totalW / 2, y: totalH / 2, zoom: Math.max(totalW / width, totalH / height) };
}

function percentile (values, p) {
	const sorted = values.slice().sort((a, b) => a - b);
	return sorted[Math.min(sorted.length - 1, Math.floor(p * sorted.length))];
}

async function runScene (name, scene, canvas, context, gl, probe, am, frames, warmup, shots) {
	const set = createSkeletons(am, scene, ASSETS + "/spineboy-pma.atlas");
	const renderer = new spine.SceneRenderer(canvas, context);
	const cam = layout(scene, set, canvas.width, canvas.height);
	const camera = renderer.camera;
	camera.setViewport(canvas.width, canvas.height);
	camera.position.x = cam.x;
	camera.position.y = cam.y;
	camera.zoom = cam.zoom;
	gl.viewport(0, 0, canvas.width, canvas.height);

	const timerExt = gl.getExtension("EXT_disjoint_timer_query_webgl2");
	const queries = [], gpuTimes = [];
	const sync = new Uint8Array(4);
	const cpuTimes = [], frameTimes = [];
	let shot = null, frameCounts = null;

	const draw = (animate) => {
		if (animate && scene.animate) {
			for (const { skeleton, state } of set.items) {
				state.update(1 / 60);
				state.apply(skeleton);
				skeleton.updateWorldTransform(spine.Physics.update);
			}
		}
		gl.clearColor(0.3, 0.3, 0.3, 1);
		gl.clear(gl.COLOR_BUFFER_BIT);
		renderer.begin();
		for (const { skeleton } of set.items) renderer.drawSkeleton(skeleton);
		renderer.end();
	};

	// First frame: counts and screenshot, before any animation.
	probe.reset();
	draw(false);
	frameCounts = Object.assign({}, probe.counts);
	if (shots) {
		const pixels = new Uint8Array(canvas.width * canvas.height * 4);
		gl.readPixels(0, 0, canvas.width, canvas.height, gl.RGBA, gl.UNSIGNED_BYTE, pixels);
		shot = { width: canvas.width, height: canvas.height, rgba: pixels };
	}
	const metrics = renderer.skeletonRenderer.metrics;
	const firstMetrics = metrics ? JSON.parse(JSON.stringify(metrics)) : null;

	for (let i = 0; i < warmup + frames; i++) {
		let query = null;
		if (timerExt && i >= warmup) {
			query = gl.createQuery();
			gl.beginQuery(timerExt.TIME_ELAPSED_EXT, query);
		}
		const start = performance.now();
		draw(true);
		const cpu = performance.now();
		if (query) {
			gl.endQuery(timerExt.TIME_ELAPSED_EXT);
			queries.push(query);
		}
		gl.readPixels(0, 0, 1, 1, gl.RGBA, gl.UNSIGNED_BYTE, sync); // Waits for the GPU.
		const end = performance.now();
		if (i >= warmup) {
			cpuTimes.push(cpu - start);
			frameTimes.push(end - start);
		}
		if (i % 10 === 9) await new Promise(r => setTimeout(r, 0));
	}
	if (timerExt) {
		for (let tries = 0; tries < 100 && queries.length; tries++) {
			while (queries.length && gl.getQueryParameter(queries[0], gl.QUERY_RESULT_AVAILABLE)) {
				const q = queries.shift();
				if (!gl.getParameter(timerExt.GPU_DISJOINT_EXT)) gpuTimes.push(gl.getQueryParameter(q, gl.QUERY_RESULT) / 1e6);
				gl.deleteQuery(q);
			}
			if (queries.length) await new Promise(r => setTimeout(r, 10));
		}
	}
	renderer.dispose();
	const round = (v) => v === undefined ? null : Math.round(v * 100) / 100;
	return {
		scene: name,
		size: canvas.width + "x" + canvas.height,
		skeletons: set.items.length,
		frames,
		cpuMs: { median: round(percentile(cpuTimes, 0.5)), p90: round(percentile(cpuTimes, 0.9)) },
		frameMs: { median: round(percentile(frameTimes, 0.5)), p90: round(percentile(frameTimes, 0.9)) },
		gpuMs: gpuTimes.length ? { median: round(percentile(gpuTimes, 0.5)), p90: round(percentile(gpuTimes, 0.9)) } : null,
		gl: frameCounts,
		metrics: firstMetrics && {
			slabs: firstMetrics.slabs, segmentChecks: Math.round(firstMetrics.segmentChecks),
			maxSegmentsPerPixel: firstMetrics.maxSegmentsPerPixel, vectorPixels: Math.round(firstMetrics.vectorPixels),
			scopeBufferBytes: firstMetrics.scopeBufferBytes, groupClipPageBytes: firstMetrics.groupClipPageBytes,
			uploadBytes: firstMetrics.uploadBytes
		},
		shot
	};
}

function show (results, info) {
	const out = document.getElementById("results");
	let html = "<b>" + info + "</b><table><tr><th>scene</th><th>size</th><th>n</th><th>cpu ms</th><th>frame ms</th><th>gpu ms</th>"
		+ "<th>draws</th><th>target binds</th><th>clears</th><th>upload KB</th></tr>";
	for (const r of results) {
		html += "<tr><td>" + r.scene + "</td><td>" + r.size + "</td><td>" + r.skeletons + "</td><td>" + r.cpuMs.median + "</td><td>"
			+ r.frameMs.median + " (p90 " + r.frameMs.p90 + ")</td><td>" + (r.gpuMs ? r.gpuMs.median : "-") + "</td><td>" + r.gl.draws
			+ "</td><td>" + r.gl.targetBinds + "</td><td>" + r.gl.clears + "</td><td>" + Math.round(r.gl.uploadBytes / 1024) + "</td></tr>";
	}
	out.innerHTML = html + "</table>";
}

async function main () {
	const canvas = document.getElementById("canvas");
	const dpr = Number(params.get("dpr") || window.devicePixelRatio || 1);
	const size = params.get("size");
	if (size) {
		const [w, h] = size.split("x").map(Number);
		canvas.width = w;
		canvas.height = h;
		canvas.style.width = w / dpr + "px";
		canvas.style.height = h / dpr + "px";
	} else {
		canvas.width = Math.round(window.innerWidth * dpr);
		canvas.height = Math.round(window.innerHeight * dpr);
	}
	if (params.get("webgl") === "1") {
		const getContext = HTMLCanvasElement.prototype.getContext;
		HTMLCanvasElement.prototype.getContext = function (type, options) {
			return type === "webgl2" ? null : getContext.call(this, type, options);
		};
	}
	const context = new spine.ManagedWebGLRenderingContext(canvas, { alpha: false, antialias: false, preserveDrawingBuffer: true });
	const gl = context.gl;
	const probe = instrument(gl);
	const debug = gl.getExtension("WEBGL_debug_renderer_info");
	const info = (debug ? gl.getParameter(debug.UNMASKED_RENDERER_WEBGL) : gl.getParameter(gl.RENDERER))
		+ (typeof WebGL2RenderingContext !== "undefined" && gl instanceof WebGL2RenderingContext ? ", WebGL2" : ", WebGL1");
	const names = (params.get("scenes") || "fullscreen,crowd,blend,spineboy").split(",");
	const frames = Number(params.get("frames") || 120), warmup = Number(params.get("warmup") || 20);
	const shots = params.get("shots") === "1";

	const am = new spine.AssetManager(context, "");
	am.loadTextureAtlas(ASSETS + "/spineboy-pma.atlas");
	for (const name of names) loadScene(am, SCENES[name]);
	await am.loadAll();

	const results = [];
	for (const name of names) {
		document.getElementById("status").textContent = "Running " + name + "...";
		await new Promise(r => setTimeout(r, 0));
		results.push(await runScene(name, SCENES[name], canvas, context, gl, probe, am, frames, warmup, shots));
		show(results, info);
	}
	document.getElementById("status").textContent = "Done. Results to copy:";
	window.benchResults = { renderer: info, userAgent: navigator.userAgent, results };
	const text = document.createElement("textarea");
	text.value = JSON.stringify(window.benchResults, (key, value) => key === "shot" ? undefined : value);
	text.style.cssText = "width: 100%; height: 6em;";
	document.getElementById("overlay").appendChild(text);
	window.benchDone = true;
}

main().catch(e => {
	document.getElementById("status").textContent = "Error: " + e + "\n" + e.stack;
	window.benchError = String(e && e.stack || e);
	window.benchDone = true;
});
