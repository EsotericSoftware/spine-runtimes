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

package com.esotericsoftware.spine;

import static com.esotericsoftware.spine.render.RenderCommands.*;

import java.io.PrintStream;
import java.util.Arrays;
import java.util.Locale;

import com.badlogic.gdx.ApplicationAdapter;
import com.badlogic.gdx.Gdx;
import com.badlogic.gdx.backends.headless.HeadlessApplication;
import com.badlogic.gdx.backends.headless.HeadlessApplicationConfiguration;
import com.badlogic.gdx.graphics.g2d.TextureAtlas;
import com.badlogic.gdx.graphics.g2d.TextureAtlas.AtlasRegion;
import com.badlogic.gdx.math.Matrix4;
import com.badlogic.gdx.math.Vector2;
import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.FloatArray;
import com.badlogic.gdx.utils.IntArray;
import com.badlogic.gdx.utils.ShortArray;

import com.esotericsoftware.spine.attachments.AttachmentLoaderAtlas;
import com.esotericsoftware.spine.render.Capabilities;
import com.esotericsoftware.spine.render.RenderCommands;
import com.esotericsoftware.spine.render.RenderCompiler;
import com.esotericsoftware.spine.render.RenderConfig;
import com.esotericsoftware.spine.render.RenderResources;

/** Measures the render compiler's CPU work for the benchmark scenes (tests/render-bench/bench.js has the same scenes) and dumps
 * the command stream for comparison with spine-ts (RenderBench.ts, tests/src/compare-render.ts). No graphics API is used: the
 * compiler is portable and textures are mocks.
 * <p>
 * Usage: {@code RenderBench bench <spine root> [frames]} or {@code RenderBench dump <spine root> <scene> [frames]}. A dump
 * records the scene's skeletons after stepping {@code frames} frames (default 0) and prints every section's records with the
 * arrays they reference. */
public class RenderBench extends ApplicationAdapter {
	static final int WIDTH = 1280, HEIGHT = 720;

	/** The benchmark scenes. Copies are spaced in a grid; "cover" zooms on the first copy so its shapes cover the view. */
	static final Scene[] scenes = { //
		new Scene("fullscreen", "tests/fixtures/export-copy/shapes.json", null, "anim", 0.5f, 1, true, false),
		new Scene("crowd", "tests/fixtures/export-copy/shapes.json", null, "anim", 0, 20, false, true),
		new Scene("blend", "tests/fixtures/blend/blend-modes.json", null, null, 0, 20, false, false),
		new Scene("clips", "tests/fixtures/render/group-clips.json", null, null, 0, 20, false, false), new Scene("spineboy",
			"spine-ts/assets/spineboy-pro.json", "spine-ts/assets/spineboy-pma.atlas", "walk", 0, 20, false, true)};

	final String mode, root, sceneName;
	final int frames;

	RenderBench (String mode, String root, String sceneName, int frames) {
		this.mode = mode;
		this.root = root;
		this.sceneName = sceneName;
		this.frames = frames;
	}

	public void create () {
		try {
			if (mode.equals("dump"))
				dump(System.out);
			else
				bench();
		} catch (Throwable ex) {
			ex.printStackTrace();
			System.exit(1);
		}
		Gdx.app.exit();
	}

	/** Device capabilities of a typical WebGL2 / GLES 3 device, fixed so outputs don't depend on the machine. */
	static Capabilities capabilities () {
		return new Capabilities(true, true, true, 16, 4096, true, true, true);
	}

	static Scene scene (String name) {
		for (Scene scene : scenes)
			if (scene.name.equals(name)) return scene;
		throw new IllegalArgumentException("Unknown scene: " + name);
	}

	void bench () {
		System.out.println("scene       n   compile ms (median, p90)  passes  draws  uploads  upload KB");
		for (Scene scene : scenes) {
			Instance instance = new Instance(scene, root);
			RenderCompiler compiler = new RenderCompiler(RenderConfig.gpu(capabilities()), 0);
			int warmup = 20, total = warmup + frames;
			float[] times = new float[frames];
			int[] counts = null;
			for (int frame = 0; frame < total; frame++) {
				instance.step(1 / 60f);
				long start = System.nanoTime();
				compile(compiler, instance, frame);
				long end = System.nanoTime();
				if (frame >= warmup) times[frame - warmup] = (end - start) / 1e6f;
				if (frame == 0) counts = count(compiler.getCommands());
				compiler.reset();
			}
			Arrays.sort(times);
			System.out.println(String.format(Locale.ROOT, "%-10s %2d   %6.3f %6.3f                %5d  %5d  %7d  %9d", scene.name,
				scene.count, times[frames / 2], times[frames * 9 / 10], counts[0], counts[1], counts[2], counts[3] / 1024));
		}
	}

	/** Records, plans, and emits every unit; the sections stay in the compiler's commands until {@link RenderCompiler#reset()}. */
	static void compile (RenderCompiler compiler, Instance instance, int frame) {
		compiler.beginFrame(frame, frame * 16);
		compiler.begin();
		for (Skeleton skeleton : instance.skeletons)
			compiler.record(skeleton, null, null);
		for (int next = 0, count = compiler.unitCount(); next < count;) {
			next = compiler.plan(next, count, instance.projection, 0, 0, WIDTH, HEIGHT);
			compiler.emit();
		}
	}

	/** Passes, draws, uploads, and upload bytes of every section. */
	static int[] count (RenderCommands commands) {
		int[] counts = new int[4];
		int[] c = commands.commands;
		for (int i = 0, n = commands.commandsSize; i < n; i += RenderCommands.size(c[i])) {
			switch (c[i]) {
			case PASS_BEGIN -> counts[0]++;
			case DRAW -> counts[1]++;
			case UPLOAD -> {
				counts[2]++;
				counts[3] += c[i + UPLOAD_COUNT] * 4;
				if (c[i + UPLOAD_INDEX_COUNT] > 0) counts[3] += c[i + UPLOAD_INDEX_COUNT] * 2;
			}
			}
		}
		return counts;
	}

	void dump (PrintStream out) {
		Instance instance = new Instance(scene(sceneName), root);
		for (int i = 0; i < frames; i++)
			instance.step(1 / 60f);
		RenderCompiler compiler = new RenderCompiler(RenderConfig.gpu(capabilities()), 0);
		compile(compiler, instance, 0);
		dump(out, compiler.getCommands(), compiler.getResources());
		compiler.reset();
	}

	/** Prints one line per record: its fields, then the floats and indices it references. Object references print as kinds, so the
	 * dump doesn't depend on the order of the objects table. */
	static void dump (PrintStream out, RenderCommands commands, RenderResources resources) {
		int[] c = commands.commands;
		IntArray sections = commands.sections;
		out.println("sections " + sections.size / SECTION_SIZE);
		for (int s = 0; s < sections.size; s += SECTION_SIZE) {
			out.println("section " + (s / SECTION_SIZE));
			int start = sections.get(s + SECTION_COMMANDS), main = sections.get(s + SECTION_MAIN),
				end = sections.get(s + SECTION_END);
			for (int i = start; i < end; i += RenderCommands.size(c[i])) {
				int op = c[i], size = RenderCommands.size(op);
				StringBuilder line = new StringBuilder();
				line.append(i < main ? "P " : "M ").append(op);
				for (int f = 1; f < size; f++) {
					if (op == DRAW && f == DRAW_STATE) continue; // Offsets differ: the state block prints below.
					line.append(' ').append(objectField(op, f, c[i + 3]) ? "o" : String.valueOf(c[i + f]));
				}
				out.println(line);
				switch (op) {
				case UPLOAD -> {
					printFloats(out, "  data", commands.objects[c[i + UPLOAD_OBJECT]], c[i + UPLOAD_OFFSET], c[i + UPLOAD_COUNT]);
					if (c[i + UPLOAD_INDEX_COUNT] > 0) printShorts(out, "  indices", commands.objects[c[i + UPLOAD_INDEX_OBJECT]],
						c[i + UPLOAD_INDEX_OFFSET], c[i + UPLOAD_INDEX_COUNT]);
				}
				case DRAW -> {
					int state = c[i + DRAW_STATE];
					StringBuilder s2 = new StringBuilder("  state");
					for (int f = 0; f < STATE_SIZE; f++)
						s2.append(' ').append(f == STATE_UNIFORMS ? "u" : String.valueOf(commands.states[state + f]));
					out.println(s2);
					printFloats(out, "  uniforms", commands.values, commands.states[state + STATE_UNIFORMS], UNIFORMS_SIZE);
					switch (c[i + DRAW_GEOMETRY]) {
					case GEOMETRY_RASTER -> {
						int vertices = c[i + RASTER_VERTEX_COUNT];
						printFloats(out, "  positions", commands.objects[c[i + RASTER_POSITIONS]], c[i + RASTER_POSITION_OFFSET],
							vertices * 2);
						printFloats(out, "  uvs", commands.objects[c[i + RASTER_UVS]], c[i + RASTER_UV_OFFSET], vertices * 2);
						printShorts(out, "  indices", commands.objects[c[i + RASTER_INDICES]], c[i + RASTER_INDEX_OFFSET],
							c[i + RASTER_INDEX_COUNT]);
					}
					case GEOMETRY_QUAD -> {
						printFloats(out, "  quads", commands.values, c[i + QUAD_VALUES], c[i + QUAD_COUNT] * 16);
						printFloats(out, "  color", commands.values, c[i + QUAD_COLOR], COLOR_PAIR_SIZE);
					}
					}
				}
				case GROUP_BEGIN -> printFloats(out, "  group", commands.values, c[i + GROUP_BOUNDS], 4);
				}
			}
		}
		StringBuilder line = new StringBuilder("resources");
		for (int slot = 0, n = resources.slots(); slot < n; slot++) {
			int id = resources.idBase + slot;
			line.append(' ').append(resources.kind(id)).append(':').append(resources.width(id)).append('x')
				.append(resources.height(id)).append(':').append(resources.flags(id));
		}
		out.println(line);
	}

	/** True for fields holding indices into the objects table, or textures. */
	static boolean objectField (int op, int field, int geometry) {
		if (op == UPLOAD) return field == UPLOAD_OBJECT || field == UPLOAD_INDEX_OBJECT;
		if (op == DRAW) {
			if (field == DRAW_TEXTURE) return true;
			if (geometry == GEOMETRY_RASTER) return field == RASTER_POSITIONS || field == RASTER_UVS || field == RASTER_INDICES
				|| field == RASTER_POSITION_OFFSET || field == RASTER_UV_OFFSET || field == RASTER_INDEX_OFFSET;
			if (geometry == GEOMETRY_QUAD) return field == QUAD_VALUES || field == QUAD_COLOR;
		}
		if (op == GROUP_BEGIN) return field == GROUP_BOUNDS || field == GROUP_COLOR;
		return false;
	}

	static void printFloats (PrintStream out, String name, Object array, int offset, int count) {
		float[] items = array instanceof FloatArray floats ? floats.items : (float[])array;
		StringBuilder line = new StringBuilder(name);
		for (int i = 0; i < count; i++)
			line.append(' ').append(items[offset + i]);
		out.println(line);
	}

	static void printShorts (PrintStream out, String name, Object array, int offset, int count) {
		short[] items = array instanceof ShortArray shorts ? shorts.items : (short[])array;
		StringBuilder line = new StringBuilder(name);
		for (int i = 0; i < count; i++)
			line.append(' ').append(items[offset + i]);
		out.println(line);
	}

	static class Scene {
		final String name, file, atlas, animation;
		final float time;
		final int count;
		final boolean cover, animate;

		Scene (String name, String file, String atlas, String animation, float time, int count, boolean cover, boolean animate) {
			this.name = name;
			this.file = file;
			this.atlas = atlas;
			this.animation = animation;
			this.time = time;
			this.count = count;
			this.cover = cover;
			this.animate = animate;
		}
	}

	/** A scene's skeletons, laid out like bench.js does, and the projection. */
	static class Instance {
		final Scene scene;
		final Array<Skeleton> skeletons = new Array();
		final Array<AnimationState> states = new Array();
		final Matrix4 projection = new Matrix4();

		Instance (Scene scene, String root) {
			this.scene = scene;
			AttachmentLoaderAtlas loader;
			if (scene.atlas != null)
				loader = new AttachmentLoaderAtlas(
					new HeadlessTest.HeadlessTextureAtlas(Gdx.files.absolute(root + "/" + scene.atlas)));
			else {
				// Fixtures have no atlas: every region resolves to the same region of an example atlas, as in bench.js.
				TextureAtlas atlas = new HeadlessTest.HeadlessTextureAtlas(
					Gdx.files.absolute(root + "/spine-ts/assets/spineboy-pma.atlas"));
				AtlasRegion goggles = atlas.findRegion("goggles");
				loader = new AttachmentLoaderAtlas(atlas) {
					protected AtlasRegion findRegion (String name, String path) {
						return goggles;
					}
				};
			}
			SkeletonData data = new SkeletonJson(loader).readSkeletonData(Gdx.files.absolute(root + "/" + scene.file));
			for (int i = 0; i < scene.count; i++) {
				var skeleton = new Skeleton(data);
				var state = new AnimationState(new AnimationStateData(data));
				if (scene.animation != null) state.setAnimation(0, scene.animation, true);
				state.update(scene.time + (scene.animate ? i * 0.137f : 0));
				state.apply(skeleton);
				skeleton.updateWorldTransform(Physics.update);
				skeletons.add(skeleton);
				states.add(state);
			}
			var offset = new Vector2();
			var size = new Vector2();
			skeletons.first().getBounds(offset, size, new FloatArray());
			float cx, cy, zoom;
			if (scene.cover) {
				zoom = Math.min(size.x / WIDTH, size.y / HEIGHT) * 0.5f;
				cx = offset.x + size.x / 2;
				cy = offset.y + size.y / 2;
			} else {
				int n = scene.count, columns = (int)Math.ceil(Math.sqrt(n * WIDTH / (double)HEIGHT)),
					rows = (int)Math.ceil(n / (double)columns);
				float cellW = size.x * 1.1f, cellH = size.y * 1.1f;
				for (int i = 0; i < n; i++) {
					Skeleton skeleton = skeletons.get(i);
					skeleton.setPosition((i % columns) * cellW - offset.x, (i / columns) * cellH - offset.y);
					skeleton.updateWorldTransform(Physics.update);
				}
				float totalW = columns * cellW, totalH = rows * cellH;
				cx = totalW / 2;
				cy = totalH / 2;
				zoom = Math.max(totalW / WIDTH, totalH / HEIGHT);
			}
			float halfW = WIDTH * zoom / 2, halfH = HEIGHT * zoom / 2;
			projection.setToOrtho(cx - halfW, cx + halfW, cy - halfH, cy + halfH, 0, 1);
		}

		void step (float delta) {
			if (!scene.animate) return;
			for (int i = 0; i < skeletons.size; i++) {
				AnimationState state = states.get(i);
				Skeleton skeleton = skeletons.get(i);
				state.update(delta);
				state.apply(skeleton);
				skeleton.updateWorldTransform(Physics.update);
			}
		}
	}

	public static void main (String[] args) {
		if (args.length < 2) {
			System.err.println("Usage: RenderBench bench <spine root> [frames] | dump <spine root> <scene> [frames]");
			System.exit(1);
		}
		String mode = args[0], root = args[1];
		boolean dump = mode.equals("dump");
		String scene = dump ? args[2] : null;
		int frames = Integer.parseInt(args.length > (dump ? 3 : 2) ? args[dump ? 3 : 2] : dump ? "0" : "200");
		var config = new HeadlessApplicationConfiguration();
		config.updatesPerSecond = -1;
		new HeadlessApplication(new RenderBench(mode, root, scene, frames), config);
	}
}
