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

package com.esotericsoftware.spine.gdx;

import static com.badlogic.gdx.Gdx.*;
import static com.badlogic.gdx.graphics.GL20.*;
import static com.esotericsoftware.spine.gdx.GLState.*;
import static com.esotericsoftware.spine.gdx.GdxShaders.*;
import static com.esotericsoftware.spine.render.RenderCommands.*;
import static com.esotericsoftware.spine.render.RenderCommands.size;
import static com.esotericsoftware.spine.render.RenderResources.*;
import static com.esotericsoftware.spine.render.RenderSettings.*;
import static com.esotericsoftware.spine.utils.SpineUtils.*;

import java.nio.FloatBuffer;

import com.badlogic.gdx.graphics.Color;
import com.badlogic.gdx.graphics.GL30;
import com.badlogic.gdx.graphics.Mesh;
import com.badlogic.gdx.graphics.Mesh.VertexDataType;
import com.badlogic.gdx.graphics.Pixmap.Format;
import com.badlogic.gdx.graphics.Texture;
import com.badlogic.gdx.graphics.Texture.TextureFilter;
import com.badlogic.gdx.graphics.Texture.TextureWrap;
import com.badlogic.gdx.graphics.VertexAttribute;
import com.badlogic.gdx.graphics.VertexAttributes.Usage;
import com.badlogic.gdx.graphics.glutils.FloatTextureData;
import com.badlogic.gdx.graphics.glutils.FrameBuffer;
import com.badlogic.gdx.graphics.glutils.GLFrameBuffer.FrameBufferBuilder;
import com.badlogic.gdx.graphics.glutils.ShaderProgram;
import com.badlogic.gdx.math.Matrix4;
import com.badlogic.gdx.scenes.scene2d.utils.UIUtils;
import com.badlogic.gdx.utils.BufferUtils;
import com.badlogic.gdx.utils.Disposable;
import com.badlogic.gdx.utils.IntArray;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.attachments.RegionAttachment;
import com.esotericsoftware.spine.render.RenderCommands;
import com.esotericsoftware.spine.render.RenderCompiler;
import com.esotericsoftware.spine.render.RenderResources;

/** Executes {@link RenderCommands} sections with GL. Raster, coverage, and composite draws batch with host content in the
 * {@link SpineBatch}, vector and polygon draws flush it. */
class GdxExecutor implements Disposable {
	static private final int INITIAL_ROWS = 1, UNBOUND = Integer.MIN_VALUE;
	static private final int RUN_NONE = 0, RUN_VECTOR = 1, RUN_POLYGON = 2;

	final RenderCommands commands;
	final RenderResources resources;
	final GLState glState;
	final GdxPrograms programs = new GdxPrograms();
	@Null ShaderProgram vectorShader, hostShader, groupClipShader;
	private @Null Texture white, zero;

	private Disposable[] objects = new Disposable[16];
	private int[] generations = new int[16], dataRows = new int[16];
	private FloatBuffer dataBuffer = BufferUtils.newFloatBuffer(DATA_WIDTH * 4);
	private int unpackBuffer = -1;
	private final IntArray dataPeakRows = new IntArray();
	private int frameId = -1, evictFrame;

	private int cursor, main, end, openTarget = -1, openPass;
	private boolean producing, viewportUnknown, cullOff, coverage, uploaded;
	private final IntArray lastUploads = new IntArray();
	private int rasterState = -1, groupClip = NONE, preblend;
	private float blendAmount;
	private final float[] groupClipMap = new float[8];
	private int run = RUN_NONE;
	private @Null Mesh runMesh;
	private @Null ShaderProgram runShader;
	private int runBlend;
	private boolean runClip;
	private final int[] runBindings = new int[4]; // Paint, feather, clip, data.
	private final float[] quad = new float[24];
	private final Matrix4 hostCombined = new Matrix4(), hostProjection = new Matrix4(), hostTransform = new Matrix4();
	private final Matrix4 stateProjection = new Matrix4(), identity = new Matrix4();
	private boolean hostKnown, projected;

	GdxExecutor (RenderCompiler compiler, GLState glState, boolean vector, boolean linearColorSpace) {
		programs.linear = linearColorSpace;
		commands = compiler.getCommands();
		resources = compiler.getResources();
		this.glState = glState;
		if (vector) {
			vectorShader = programs.vector(null);
			white = solidTexture(Color.WHITE);
			zero = solidTexture(Color.CLEAR);
		}
	}

	/** Moves to a {@link RenderCommands#sections section}'s start for {@link #produce(SpineBatch)}, disposing released resources
	 * and, on a new frame, invalidating programs and periodically shrinking data pages. */
	void begin (int section) {
		int[] s = commands.sections.items;
		int base = section * SECTION_SIZE;
		cursor = s[base + SECTION_COMMANDS];
		main = s[base + SECTION_MAIN];
		end = s[base + SECTION_END];
		producing = false;
		rasterState = -1;
		int frame = (int)graphics.getFrameId();
		if (frame != frameId) {
			frameId = frame;
			programs.invalidate(); // A lost context recompiles programs with default values.
			if (frame - evictFrame > EVICT_IDLE_FRAMES) {
				evictFrame = frame;
				shrinkData();
			}
		}
		scan();
	}

	/** Disposes the objects of released or recreated resources. */
	void scan () {
		RenderResources resources = this.resources;
		Disposable[] objects = this.objects;
		for (int slot = 0, n = Math.min(resources.slots(), objects.length); slot < n; slot++) {
			Disposable object = objects[slot];
			if (object == null) continue;
			int id = resources.idBase | slot;
			if ((resources.flags(id) & RELEASED) != 0 || resources.generation(id) != generations[slot]) {
				disposeObject(object);
				objects[slot] = null;
			}
		}
	}

	void produce (SpineBatch batch) {
		int[] c = commands.commands;
		if (cursor < main) {
			batch.flush();
			resetBlendEquation(batch);
			while (cursor < main) {
				int i = cursor;
				cursor += size(c[i]);
				switch (c[i]) {
				case UPLOAD -> {
					if (!uploaded) upload(c, i);
				}
				case PASS_BEGIN -> passBegin(batch, i);
				case CLEAR -> clear(batch, c, i);
				case DRAW -> draw(batch, i);
				case PASS_END -> passEnd(batch);
				}
			}
			batch.blendChanged();
		}
		cursor += PASS_BEGIN_SIZE;
		if (producing) {
			endRun(batch);
			endCoverage(batch);
			batch.flush();
			if (cullOff) {
				glState.restoreCullFace();
				cullOff = false;
			}
			glState.restore();
		}
		rasterState = -1;
	}

	/** Runs the uploads of one product's sections, the last per resource as each is a superset of earlier ones, then every
	 * section's producers, so no upload separates draws. */
	void prepare (SpineBatch batch, IntArray sections) {
		int[] s = sections.items, c = commands.commands, table = commands.sections.items;
		batch.flush();
		begin(s[sections.size - 1]); // Scans the final resource table.
		IntArray lastUploads = this.lastUploads;
		for (int i = 0, n = sections.size; i < n; i++) {
			int base = s[i] * SECTION_SIZE;
			for (int u = table[base + SECTION_COMMANDS], main = table[base + SECTION_MAIN]; u < main; u += size(c[u])) {
				if (c[u] != UPLOAD) continue;
				int slot = c[u + UPLOAD_RESOURCE] & ID_MASK;
				while (lastUploads.size <= slot)
					lastUploads.add(-1);
				lastUploads.items[slot] = u;
			}
		}
		int[] last = lastUploads.items;
		for (int slot = 0, n = lastUploads.size; slot < n; slot++) {
			if (last[slot] == -1) continue;
			upload(c, last[slot]);
			last[slot] = -1;
		}
		uploaded = true;
		try {
			for (int i = 0, n = sections.size; i < n; i++) {
				begin(s[i]);
				produce(batch);
			}
		} finally {
			uploaded = false;
		}
	}

	/** Moves to a {@link RenderCommands#sections section}'s main pass for {@link #drawRun(SpineBatch)}, for backends that run
	 * every section's producers with {@link #produce(SpineBatch)} first. */
	void beginMain (int section) {
		int[] s = commands.sections.items;
		int base = section * SECTION_SIZE;
		main = s[base + SECTION_MAIN];
		cursor = main + PASS_BEGIN_SIZE;
		end = s[base + SECTION_END];
		rasterState = -1;
	}

	/** Draws the main pass to the next run end, returning its marker index or -1 after the final run. */
	int drawRun (SpineBatch batch) {
		int[] c = commands.commands;
		Object[] objects = commands.objects;
		int cursor = this.cursor, rasterState = this.rasterState;
		while (true) {
			int i = cursor, op = c[i];
			if (op == DRAW && c[i + DRAW_STATE] == rasterState) {
				cursor = i + DRAW_SIZE;
				drawRaster(batch, texture(c[i + DRAW_TEXTURE]), (float[])objects[c[i + RASTER_POSITIONS]],
					c[i + RASTER_POSITION_OFFSET], (float[])objects[c[i + RASTER_UVS]], c[i + RASTER_UV_OFFSET],
					(short[])objects[c[i + RASTER_INDICES]], c[i + RASTER_INDEX_OFFSET], c[i + RASTER_INDEX_COUNT],
					c[i + RASTER_VERTEX_COUNT], c[i + RASTER_LIGHT], c[i + RASTER_DARK]);
				continue;
			}
			cursor = i + size(op);
			this.cursor = cursor;
			if (op == RUN_END) {
				endRun(batch);
				restoreScissor(batch);
				this.rasterState = -1;
				return c[i + RUN_MARKER];
			}
			draw(batch, i);
			cursor = this.cursor; // A composite takes the draws that join it.
			rasterState = this.rasterState;
		}
	}

	boolean finished () {
		return cursor >= end - PASS_END_SIZE;
	}

	/** True when only the section's final run end remains: the empty run after a separator ending the section's content. */
	boolean finalRunEmpty () {
		int[] c = commands.commands;
		return c[cursor] == RUN_END && c[cursor + RUN_MARKER] == -1;
	}

	void finish (SpineBatch batch) {
		cursor = end;
		endRun(batch);
		restoreScissor(batch);
		clearGroupClip(batch);
		preblend(batch, 0, 0);
	}

	private void draw (SpineBatch batch, int d) {
		int program = commands.states[commands.commands[d + DRAW_STATE] + STATE_PROGRAM];
		switch (program) {
		case PROGRAM_VECTOR -> vector(batch, d);
		case PROGRAM_POLYGON -> polygon(batch, d);
		default -> {
			endRun(batch);
			switch (program) {
			case PROGRAM_RASTER -> raster(batch, d);
			case PROGRAM_COVERAGE -> coverage(batch, d);
			default -> quad(batch, d);
			}
		}
		}
	}

	private void passBegin (SpineBatch batch, int p) {
		int target = commands.commands[p + PASS_TARGET];
		batch.flush();
		if (!producing) {
			producing = true;
			hostKnown = false;
			glState.ensure(TARGET | VIEWPORT | SCISSOR | CLEAR_COLOR);
		}
		beginTarget(target);
		openTarget = target;
		openPass = p;
		viewportUnknown = true;
		rasterState = -1;
		unbound();
	}

	private void passEnd (SpineBatch batch) {
		endRun(batch); // Runs never span passes: the batch shader restores below would unbind the run's program.
		batch.flush();
		restoreProjection(batch);
		int target = openTarget;
		openTarget = -1;
		if (resources.kind(target) == COLOR) clearGroupClip(batch);
		int[] c = commands.commands;
		int p = openPass + PASS_REGION;
		endTarget(target, c[p], c[p + 1], c[p + 2], c[p + 3]);
		viewportUnknown = true;
		unbound();
	}

	/** Forgets the run's texture bindings. */
	private void unbound () {
		int[] bound = runBindings;
		bound[0] = bound[1] = bound[2] = bound[3] = UNBOUND;
	}

	private void clear (SpineBatch batch, int[] c, int i) {
		batch.flush();
		GLState glState = this.glState;
		scissorRect(c[i + CLEAR_RECT], c[i + CLEAR_RECT + 1], c[i + CLEAR_RECT + 2], c[i + CLEAR_RECT + 3]);
		float value = Float.intBitsToFloat(c[i + CLEAR_VALUE]);
		if (glState.clearR != value || glState.clearG != value || glState.clearB != value || glState.clearA != value)
			glState.clearColor(value, value, value, value);
		gl.glClear(GL_COLOR_BUFFER_BIT);
	}

	private void scissorRect (int x, int y, int width, int height) {
		GLState glState = this.glState;
		if (!glState.scissor) glState.scissorTest(true);
		if (glState.scissorX != x || glState.scissorY != y || glState.scissorWidth != width || glState.scissorHeight != height)
			glState.scissorBox(x, y, width, height);
	}

	/** Restores the host scissor a main pass draw under a scissor changed. */
	private void restoreScissor (SpineBatch batch) {
		if (!glState.scissorChanged()) return;
		batch.flush();
		glState.restoreScissor();
	}

	private void passState (SpineBatch batch, int s) {
		int[] t = commands.states;
		int flags = t[s + STATE_FLAGS];
		GLState glState = this.glState;
		if ((flags & VIEWPORT_HOST) == 0) {
			int x = t[s + STATE_VIEWPORT], y = t[s + STATE_VIEWPORT + 1], w = t[s + STATE_VIEWPORT + 2],
				h = t[s + STATE_VIEWPORT + 3];
			if (viewportUnknown || glState.viewportX != x || glState.viewportY != y || glState.viewportWidth != w
				|| glState.viewportHeight != h) {
				batch.flush();
				viewportUnknown = false;
				glState.viewport(x, y, w, h);
			}
		}
		switch (flags & SCISSOR_MASK) {
		case SCISSOR_HOST -> restoreScissor(batch);
		case SCISSOR_OFF -> {
			if (glState.scissor) {
				batch.flush();
				glState.scissorTest(false);
			}
		}
		case SCISSOR_RECT -> {
			int x = t[s + STATE_SCISSOR], y = t[s + STATE_SCISSOR + 1], w = t[s + STATE_SCISSOR + 2], h = t[s + STATE_SCISSOR + 3];
			if (!glState.scissor || glState.scissorX != x || glState.scissorY != y || glState.scissorWidth != w
				|| glState.scissorHeight != h) {
				batch.flush();
				scissorRect(x, y, w, h);
			}
		}
		case SCISSOR_HOST_RECT -> {
			int x = t[s + STATE_SCISSOR], y = t[s + STATE_SCISSOR + 1], w = t[s + STATE_SCISSOR + 2], h = t[s + STATE_SCISSOR + 3];
			glState.ensure(SCISSOR);
			if (glState.baseScissor) {
				int x2 = Math.min(x + w, glState.baseScissorX + glState.baseScissorWidth);
				int y2 = Math.min(y + h, glState.baseScissorY + glState.baseScissorHeight);
				x = Math.max(x, glState.baseScissorX);
				y = Math.max(y, glState.baseScissorY);
				w = Math.max(x2 - x, 0);
				h = Math.max(y2 - y, 0);
			}
			if (!glState.scissor || glState.scissorX != x || glState.scissorY != y || glState.scissorWidth != w
				|| glState.scissorHeight != h) {
				batch.flush();
				scissorRect(x, y, w, h);
			}
		}
		}
		if ((flags & CULL_OFF) != 0) {
			if (!cullOff) {
				batch.flush();
				glState.cullFace(false);
				cullOff = true;
			}
		} else if (cullOff) {
			batch.flush();
			glState.restoreCullFace();
			cullOff = false;
		}
	}

	/** Maps a producer pass draw through the batch with its state's projection. Main pass draws keep the host's camera. */
	private void projection (SpineBatch batch, float[] values, int u) {
		if (openTarget == -1) return;
		Matrix4 host = hostCombined;
		if (!hostKnown) {
			hostKnown = true;
			host.set(batch.getProjectionMatrix()).mul(batch.getTransformMatrix());
		}
		u += UNIFORM_PROJECTION;
		if (equal(values, u, host.val)) {
			restoreProjection(batch);
			return;
		}
		if (projected && equal(values, u, stateProjection.val)) return;
		if (!projected) {
			projected = true;
			hostProjection.set(batch.getProjectionMatrix());
			hostTransform.set(batch.getTransformMatrix());
			batch.setTransformMatrix(identity);
		}
		System.arraycopy(values, u, stateProjection.val, 0, 16);
		batch.setProjectionMatrix(stateProjection);
	}

	private void restoreProjection (SpineBatch batch) {
		if (!projected) return;
		projected = false;
		batch.setProjectionMatrix(hostProjection);
		batch.setTransformMatrix(hostTransform);
	}

	private void raster (SpineBatch batch, int d) {
		int[] c = commands.commands;
		int s = c[d + DRAW_STATE];
		if (s != rasterState) {
			rasterState = s;
			endCoverage(batch);
			passState(batch, s);
			int[] t = commands.states;
			int blend = t[s + STATE_BLEND], u = t[s + STATE_UNIFORMS];
			float[] values = commands.values;
			projection(batch, values, u);
			if ((t[s + STATE_VARIANT] & RASTER_GROUP_CLIP) != 0)
				groupClip(batch, t[s + STATE_CLIP], values, u);
			else
				clearGroupClip(batch);
			blendEquation(batch, GdxBlend.EQUATION[blend], (int)values[u + UNIFORM_FLAGS + 1], 0);
			batch.setPmaMode((int)values[u + UNIFORM_FLAGS]);
			applyBlend(batch, blend);
		}
		rasterDraw(batch, c, d);
	}

	private void rasterDraw (SpineBatch batch, int[] c, int d) {
		Object[] objects = commands.objects;
		drawRaster(batch, texture(c[d + DRAW_TEXTURE]), (float[])objects[c[d + RASTER_POSITIONS]], c[d + RASTER_POSITION_OFFSET],
			(float[])objects[c[d + RASTER_UVS]], c[d + RASTER_UV_OFFSET], (short[])objects[c[d + RASTER_INDICES]],
			c[d + RASTER_INDEX_OFFSET], c[d + RASTER_INDEX_COUNT], c[d + RASTER_VERTEX_COUNT], c[d + RASTER_LIGHT],
			c[d + RASTER_DARK]);
	}

	private void coverage (SpineBatch batch, int d) {
		int[] c = commands.commands;
		int s = c[d + DRAW_STATE];
		if (s != rasterState) {
			rasterState = s;
			passState(batch, s);
			int[] t = commands.states;
			int u = t[s + STATE_UNIFORMS];
			float[] values = commands.values;
			projection(batch, values, u);
			blendFunc(batch, t[s + STATE_BLEND]);
			batch.setPmaMode((int)values[u + UNIFORM_FLAGS]);
			coverage = true;
			coverageShader(batch, true, values, u);
		}
		rasterDraw(batch, c, d);
	}

	private void endCoverage (SpineBatch batch) {
		if (!coverage) return;
		coverage = false;
		coverageShader(batch, false, null, 0);
	}

	private void quad (SpineBatch batch, int d) {
		endCoverage(batch);
		rasterState = -1;
		int[] c = commands.commands, t = commands.states;
		int s = c[d + DRAW_STATE], blend = t[s + STATE_BLEND], u = t[s + STATE_UNIFORMS], clipId = t[s + STATE_CLIP];
		int backdropId = t[s + STATE_PAINT];
		float[] values = commands.values;
		blendEquation(batch, blend < BLEND_COVERAGE ? GdxBlend.EQUATION[blend] : GL_FUNC_ADD, (int)values[u + UNIFORM_FLAGS + 1],
			values[u + UNIFORM_FLAGS + 2]);
		clearGroupClip(batch);
		passState(batch, s);
		projection(batch, values, u);
		batch.flush();
		batch.setPmaMode(1); // Rasters set it again: rasterState is reset.
		blendFunc(batch, blend);
		Texture clip = clipId == NONE ? null : texture(clipId), backdrop = backdropId == NONE ? null : texture(backdropId);
		if (t[s + STATE_PROGRAM] == PROGRAM_COMPOSITE_SCREEN) {
			ShaderProgram shader = programs.compositeScreen(backdrop != null);
			batch.setShader(shader);
			bindClip(shader, clip);
			if (backdrop != null) bindBackdrop(shader, backdrop);
			shader.setUniformf("u_clipMap", values[u + UNIFORM_CLIP_MAP], values[u + UNIFORM_CLIP_MAP + 1],
				values[u + UNIFORM_CLIP_MAP + 2], values[u + UNIFORM_CLIP_MAP + 3]);
			shader.setUniformf("u_textureMap", values[u + UNIFORM_TEXTURE_MAP], values[u + UNIFORM_TEXTURE_MAP + 1],
				values[u + UNIFORM_TEXTURE_MAP + 2], values[u + UNIFORM_TEXTURE_MAP + 3]);
			viewport(shader, values, u);
		} else
			beginComposite(batch, clip, backdrop, values, u);
		float[] quad = this.quad;
		for (int joined = 1;; joined++) {
			Texture texture = texture(c[d + DRAW_TEXTURE]);
			float light = packLight(values, c[d + QUAD_COLOR]), dark = packDark(values, c[d + QUAD_COLOR]);
			for (int q = 0, o = c[d + QUAD_VALUES], n = c[d + QUAD_COUNT]; q < n; q++) {
				for (int i = 0; i < 24; i += 6, o += 4) {
					quad[i] = values[o];
					quad[i + 1] = values[o + 1];
					quad[i + 2] = light;
					quad[i + 3] = dark;
					quad[i + 4] = values[o + 2];
					quad[i + 5] = values[o + 3];
				}
				drawQuad(batch, texture, quad);
			}
			d = cursor;
			if (c[d] != DRAW || c[d + DRAW_STATE] != s) break; // Following draws with this state join it.
			cursor = d + DRAW_SIZE;
			// NVIDIA waits for its driver thread at client array draws over 4096 vertex bytes: 42 quads fit.
			if (gl30 == null && joined % 42 == 0) batch.flush();
		}
		batch.flush();
		endComposite(batch, clip, backdrop);
		preblend(batch, 0, 0);
	}

	private void beginRun (SpineBatch batch, int run) {
		endRun(batch);
		endCoverage(batch);
		batch.flush();
		this.run = run;
		rasterState = -1;
		runBlend = -1;
		unbound();
	}

	private void vector (SpineBatch batch, int d) {
		int[] c = commands.commands;
		ShaderProgram shader = vectorShader;
		if (run != RUN_VECTOR) {
			beginRun(batch, RUN_VECTOR);
			gl.glEnable(GL_BLEND);
			GdxPrograms programs = this.programs;
			programs.bind(shader);
			programs.seti(GdxPrograms.LOCATION_DATA, UNIT_DATA);
			programs.seti(GdxPrograms.LOCATION_PAINT, UNIT_PAINT);
			programs.seti(GdxPrograms.LOCATION_CLIP, UNIT_CLIP);
			programs.seti(GdxPrograms.LOCATION_FEATHER, UNIT_FEATHER);
		}
		Mesh mesh = (Mesh)object(c[d + MESH_RESOURCE]);
		if (mesh != runMesh) {
			if (runMesh != null) runMesh.unbind(shader);
			runMesh = mesh;
			mesh.bind(shader);
		}
		vectorState(batch, c[d + DRAW_STATE]);
		mesh.render(shader, GL_TRIANGLES, c[d + MESH_FIRST] * 6, c[d + MESH_COUNT] * 6, false);
	}

	private void vectorState (SpineBatch batch, int s) {
		int[] t = commands.states;
		GdxPrograms programs = this.programs;
		passState(batch, s);
		int paint = t[s + STATE_PAINT], feather = t[s + STATE_FEATHER], clip = t[s + STATE_CLIP], data = t[s + STATE_DATA];
		int[] bound = runBindings;
		if (bound[0] != paint || bound[1] != feather || bound[2] != clip || bound[3] != data) {
			if (bound[0] != paint) (paint != NONE ? texture(paint) : white).bind(UNIT_PAINT);
			if (bound[1] != feather) (feather != NONE ? texture(feather) : zero).bind(UNIT_FEATHER);
			if (bound[2] != clip) (clip != NONE ? texture(clip) : white).bind(UNIT_CLIP);
			gl.glActiveTexture(GL_TEXTURE0);
			if (bound[3] != data) texture(data).bind();
			bound[0] = paint;
			bound[1] = feather;
			bound[2] = clip;
			bound[3] = data;
			runClip = true; // Even white: the unit is the raster group clip's.
		}

		float[] values = commands.values;
		int u = t[s + STATE_UNIFORMS];
		programs.projection(values, u + UNIFORM_PROJECTION);
		if (!programs.bitops) programs.vec4(GdxPrograms.LOCATION_TEXTURE_MAP, 1f / dataRows[data & ID_MASK], 0, 0, 0);
		programs.vec4(GdxPrograms.LOCATION_VIEWPORT, values, u + UNIFORM_VIEWPORT);
		if (values[u + UNIFORM_FLAGS + 3] != 0 || values[u + UNIFORM_FLAGS + 2] != 0) // Clip or coverage only (remap).
			programs.vec4(GdxPrograms.LOCATION_CLIP_MAP, values, u + UNIFORM_CLIP_MAP);
		programs.vec4(GdxPrograms.LOCATION_FLAGS, values, u + UNIFORM_FLAGS);
		int blend = t[s + STATE_BLEND];
		if (blend != runBlend) {
			runBlend = blend;
			switch (blend) {
			case BLEND_COVERAGE, BLEND_COMPOSITE -> {
				glState.blendEquation(GL_FUNC_ADD, GL_FUNC_ADD);
				gl.glBlendFuncSeparate(GL_ONE, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
			}
			case BLEND_COVERAGE_INVERSE -> {
				glState.blendEquation(GL_FUNC_ADD, GL_FUNC_ADD);
				gl.glBlendFuncSeparate(GL_ZERO, GL_ONE_MINUS_SRC_ALPHA, GL_ZERO, GL_ONE_MINUS_SRC_ALPHA);
			}
			default -> {
				glState.blendEquation(GdxBlend.EQUATION[blend], GL_FUNC_ADD);
				gl.glBlendFuncSeparate(GdxBlend.PMA_SOURCE[blend], GdxBlend.DEST_COLOR[blend], GdxBlend.SOURCE_ALPHA[blend],
					GdxBlend.DEST_ALPHA[blend]);
			}
			}
		}
	}

	private void polygon (SpineBatch batch, int d) {
		int[] c = commands.commands;
		if (run != RUN_POLYGON) {
			beginRun(batch, RUN_POLYGON);
			glState.blendEquation(GL_FUNC_ADD, GL_FUNC_ADD);
		}
		Mesh mesh = (Mesh)object(c[d + MESH_RESOURCE]);
		polygonState(batch, c[d + DRAW_STATE]);
		ShaderProgram shader = runShader;
		if (mesh != runMesh) {
			if (runMesh != null) runMesh.unbind(shader);
			runMesh = mesh;
			mesh.bind(shader);
		}
		mesh.render(shader, GL_TRIANGLES, c[d + MESH_FIRST], c[d + MESH_COUNT], false);
	}

	private void polygonState (SpineBatch batch, int s) {
		int[] t = commands.states;
		GdxPrograms programs = this.programs;
		passState(batch, s);
		boolean clipped = (t[s + STATE_VARIANT] & POLYGON_GROUP_CLIP) != 0;
		ShaderProgram shader = programs.polygon(clipped);
		if (shader != runShader) {
			if (runMesh != null) { // Attribute locations are per program.
				runMesh.unbind(runShader);
				runMesh = null;
			}
			runShader = shader;
			programs.bind(shader);
			if (clipped) programs.seti(GdxPrograms.LOCATION_CLIP, UNIT_CLIP);
		}
		float[] values = commands.values;
		int u = t[s + STATE_UNIFORMS];
		programs.projection(values, u + UNIFORM_PROJECTION);
		if (clipped) {
			int clip = t[s + STATE_CLIP];
			if (runBindings[2] != clip) {
				texture(clip).bind(UNIT_CLIP);
				gl.glActiveTexture(GL_TEXTURE0);
				runBindings[2] = clip;
				runClip = true;
			}
			programs.vec4(GdxPrograms.LOCATION_CLIP_MAP, values, u + UNIFORM_CLIP_MAP);
		}
		int blend = t[s + STATE_BLEND];
		if (blend != runBlend) {
			if (blend == BLEND_REPLACE)
				gl.glDisable(GL_BLEND);
			else {
				if (runBlend == BLEND_REPLACE || runBlend == -1) gl.glEnable(GL_BLEND);
				if (blend == BLEND_COVERAGE_INVERSE)
					gl.glBlendFuncSeparate(GL_ZERO, GL_ONE_MINUS_SRC_ALPHA, GL_ZERO, GL_ONE_MINUS_SRC_ALPHA);
				else
					gl.glBlendFuncSeparate(GL_DST_COLOR, GL_ZERO, GL_DST_ALPHA, GL_ZERO);
			}
			runBlend = blend;
		}
	}

	private void endRun (SpineBatch batch) {
		if (run == RUN_NONE) return;
		if (runMesh != null) runMesh.unbind(run == RUN_VECTOR ? vectorShader : runShader);
		if (runBlend == BLEND_REPLACE) gl.glEnable(GL_BLEND);
		run = RUN_NONE;
		runMesh = null;
		runShader = null;
		if (runClip) { // Outside runs, the clip unit holds the open raster group clip or nothing.
			runClip = false;
			gl.glActiveTexture(GL_TEXTURE0 + UNIT_CLIP);
			if (groupClip != NONE)
				texture(groupClip).bind(); // Rasters after the run keep the group clip without rebinding it.
			else
				gl.glBindTexture(GL_TEXTURE_2D, 0);
			gl.glActiveTexture(GL_TEXTURE0);
		}
		if (!batch.isBlendingEnabled()) gl.glDisable(GL_BLEND);
		ShaderProgram batchShader = batch.getShader();
		if (batchShader != null) batchShader.bind();
		batch.blendChanged();
		rasterState = -1;
	}

	private void upload (int[] c, int u) {
		int id = c[u + UPLOAD_RESOURCE];
		Object[] objects = commands.objects;
		switch (resources.kind(id)) {
		case DATA -> uploadData(id, (float[])objects[c[u + UPLOAD_OBJECT]], c[u + UPLOAD_COUNT]);
		case MESH -> ((Mesh)object(id)).setVertices((float[])objects[c[u + UPLOAD_OBJECT]], c[u + UPLOAD_OFFSET],
			c[u + UPLOAD_COUNT]);
		case POLYGON_MESH -> {
			Mesh mesh = (Mesh)object(id);
			mesh.setVertices((float[])objects[c[u + UPLOAD_OBJECT]], c[u + UPLOAD_OFFSET], c[u + UPLOAD_COUNT]);
			mesh.setIndices((short[])objects[c[u + UPLOAD_INDEX_OBJECT]], c[u + UPLOAD_INDEX_OFFSET], c[u + UPLOAD_INDEX_COUNT]);
		}
		}
	}

	/** Respecifies storage, as earlier plans' draws may still sample it. Desktop uploads from a buffer: drivers convert client
	 * float uploads on the CPU. */
	private void uploadData (int id, float[] arena, int size) {
		Texture texture = (Texture)object(id);
		int rows = resources.height(id), floats = rows * DATA_WIDTH * 4, slot = id & ID_MASK;
		FloatBuffer buffer = dataBuffer;
		if (buffer.capacity() < floats) dataBuffer = buffer = BufferUtils.newFloatBuffer(floats);
		buffer.clear();
		BufferUtils.copy(arena, 0, size, buffer); // JNI memcpy, not per-element puts (slow on Android).
		gl.glActiveTexture(GL_TEXTURE0);
		texture.bind();
		unbound(); // Rebound unit 0.
		if (unpackBuffer == -1) {
			boolean desktop = GdxCapabilities.desktopGL();
			unpackBuffer = desktop && (gl30 != null || (UIUtils.isMac && GdxCapabilities.nullPixelsUnpack)) ? gl.glGenBuffer() : 0;
		}
		int format = DataTextureData.format();
		if (unpackBuffer == 0)
			gl.glTexImage2D(GL_TEXTURE_2D, 0, format, DATA_WIDTH, rows, 0, GL_RGBA, GL_FLOAT, buffer);
		else if (!UIUtils.isMac) {
			buffer.limit(floats);
			gl.glBindBuffer(GL30.GL_PIXEL_UNPACK_BUFFER, unpackBuffer);
			gl.glBufferData(GL30.GL_PIXEL_UNPACK_BUFFER, floats << 2, buffer, GL_STREAM_DRAW);
			gl30.glTexImage2D(GL_TEXTURE_2D, 0, format, DATA_WIDTH, rows, 0, GL_RGBA, GL_FLOAT, 0);
			gl.glBindBuffer(GL30.GL_PIXEL_UNPACK_BUFFER, 0);
		} else {
			// macOS blocks client uploads and respecification while draws sample the texture, but not buffered sub-image writes.
			var data = (DataTextureData)texture.getTextureData();
			if (data.rows < rows) {
				data.rows = Math.max(rows, Math.min(data.rows << 1, resources.maxDataPageRows()));
				gl.glTexImage2D(GL_TEXTURE_2D, 0, format, DATA_WIDTH, data.rows, 0, GL_RGBA, GL_FLOAT, null);
			}
			buffer.limit(floats);
			gl.glBindBuffer(GL30.GL_PIXEL_UNPACK_BUFFER, unpackBuffer);
			gl.glBufferData(GL30.GL_PIXEL_UNPACK_BUFFER, floats << 2, buffer, GL_STREAM_DRAW);
			if (gl30 != null)
				gl30.glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, DATA_WIDTH, rows, GL_RGBA, GL_FLOAT, 0);
			else
				gl.glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, DATA_WIDTH, rows, GL_RGBA, GL_FLOAT, null);
			gl.glBindBuffer(GL30.GL_PIXEL_UNPACK_BUFFER, 0);
			while (dataPeakRows.size <= slot)
				dataPeakRows.add(0);
			if (rows > dataPeakRows.items[slot]) dataPeakRows.items[slot] = rows;
			rows = data.rows; // The shader addresses the storage's rows.
		}
		dataRows[slot] = rows;
	}

	private void shrinkData () {
		Disposable[] objects = this.objects;
		int[] peaks = dataPeakRows.items;
		for (int slot = 0, n = objects.length; slot < n; slot++) {
			if (!(objects[slot] instanceof Texture texture) || !(texture.getTextureData() instanceof DataTextureData data)) continue;
			int peak = slot < dataPeakRows.size ? peaks[slot] : 0;
			if (data.rows > Math.max(peak, 1) * 2) data.rows = 0;
		}
		dataPeakRows.clear();
	}

	/** Returns the resource's object, creating it from the table. */
	Disposable object (int id) {
		int slot = id & ID_MASK;
		if (slot >= objects.length) {
			int size = Math.max(slot + 1, objects.length << 1);
			Disposable[] newObjects = new Disposable[size];
			System.arraycopy(objects, 0, newObjects, 0, objects.length);
			objects = newObjects;
			int[] newGenerations = new int[size], newRows = new int[size];
			System.arraycopy(generations, 0, newGenerations, 0, generations.length);
			System.arraycopy(dataRows, 0, newRows, 0, dataRows.length);
			generations = newGenerations;
			dataRows = newRows;
		}
		Disposable object = objects[slot];
		if (object == null) {
			RenderResources resources = this.resources;
			objects[slot] = object = create(resources.kind(id), resources.width(id), resources.height(id), resources.flags(id));
			unbound(); // Creation binds.
			generations[slot] = resources.generation(id);
			dataRows[slot] = INITIAL_ROWS;
		}
		return object;
	}

	void release (int id) {
		int slot = id & ID_MASK;
		if (slot >= objects.length || objects[slot] == null) return;
		disposeObject(objects[slot]);
		objects[slot] = null;
	}

	Texture texture (int binding) {
		int index = objectBinding(binding);
		if (index != -1) return (Texture)commands.objects[index];
		Disposable object = object(binding);
		return object instanceof FrameBuffer buffer ? buffer.getColorBufferTexture() : (Texture)object;
	}

	private Disposable create (int kind, int width, int height, int flags) {
		return switch (kind) {
		case DATA -> {
			Texture texture = new Texture(new DataTextureData(this));
			texture.setFilter(TextureFilter.Nearest, TextureFilter.Nearest);
			texture.setWrap(TextureWrap.ClampToEdge, TextureWrap.ClampToEdge);
			yield texture;
		}
		case MESH -> createMesh(width);
		// Not VertexDataType.VertexBufferObjectWithVAO: its IndexBufferObjectSubData updates copy-on-write on tilers.
		case POLYGON_MESH -> new Mesh(false, width, height, new VertexAttribute(Usage.Position, 2, "a_position"));
		case COVERAGE -> target(createCoverage(width, height, (flags & LINEAR) != 0), flags);
		default -> target(createColor(width, height), flags);
		};
	}

	private void disposeObject (Disposable object) {
		object.dispose();
	}

	void abandon (SpineBatch batch) {
		if (openTarget != -1) {
			int target = openTarget;
			openTarget = -1;
			int[] c = commands.commands;
			int p = openPass + PASS_REGION;
			endTarget(target, c[p], c[p + 1], c[p + 2], c[p + 3]);
		}
		run = RUN_NONE;
		runMesh = null;
		runShader = null;
		runClip = false;
		coverage = false;
		cullOff = false;
		if (projected) {
			batch.getShader().bind(); // A run's program may be bound.
			restoreProjection(batch);
		}
		finish(batch);
		for (int unit = UNIT_CLIP; unit <= UNIT_FEATHER; unit++) {
			gl.glActiveTexture(GL_TEXTURE0 + unit);
			gl.glBindTexture(GL_TEXTURE_2D, 0);
		}
		gl.glActiveTexture(GL_TEXTURE0);
		if (gl30 != null) gl30.glBindVertexArray(0);
		gl.glBindBuffer(GL_ARRAY_BUFFER, 0);
		if (gl30 == null) gl.glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	}

	private void blendEquation (SpineBatch batch, int equation, int preblend, float blendAmount) {
		preblend(batch, preblend, blendAmount);
		GLState glState = this.glState;
		if (glState.equationRgb == equation && glState.equationAlpha == GL_FUNC_ADD) return;
		batch.flush();
		glState.blendEquation(equation, GL_FUNC_ADD);
	}

	private void resetBlendEquation (SpineBatch batch) {
		blendEquation(batch, GL_FUNC_ADD, 0, 0);
	}

	void restoreHostEquation (SpineBatch batch) {
		preblend(batch, 0, 0);
		GLState glState = this.glState;
		if (glState.equationRgb == glState.baseEquationRgb && glState.equationAlpha == glState.baseEquationAlpha) return;
		batch.flush();
		glState.blendEquation(glState.baseEquationRgb, glState.baseEquationAlpha);
	}

	/** @param blendAmount A special blend mode's. */
	private void preblend (SpineBatch batch, int preblend, float blendAmount) {
		if (preblend == this.preblend && blendAmount == this.blendAmount) return;
		this.preblend = preblend;
		this.blendAmount = blendAmount;
		batch.setPreblend(preblend, blendAmount);
		if (groupClip == NONE) unclippedShader(batch);
	}

	private void unclippedShader (SpineBatch batch) {
		ShaderProgram shader = hostShader;
		if (preblend != 0 && shader.fetchUniformLocation("u_flags", false) == -1) shader = programs.raster();
		batch.setShader(shader);
	}

	private void groupClip (SpineBatch batch, int clip, float[] values, int u) {
		float[] map = groupClipMap;
		if (clip == groupClip && map[0] == values[u + UNIFORM_CLIP_MAP] && map[1] == values[u + UNIFORM_CLIP_MAP + 1]
			&& map[2] == values[u + UNIFORM_CLIP_MAP + 2] && map[3] == values[u + UNIFORM_CLIP_MAP + 3]
			&& map[4] == values[u + UNIFORM_VIEWPORT] && map[5] == values[u + UNIFORM_VIEWPORT + 1]
			&& map[6] == values[u + UNIFORM_VIEWPORT + 2] && map[7] == values[u + UNIFORM_VIEWPORT + 3]) return;
		batch.flush();
		groupClip = clip;
		System.arraycopy(values, u + UNIFORM_CLIP_MAP, map, 0, 4);
		System.arraycopy(values, u + UNIFORM_VIEWPORT, map, 4, 4);
		rasterClip(batch, texture(clip), values, u);
	}

	void clearGroupClip (SpineBatch batch) {
		if (groupClip == NONE) return;
		batch.flush();
		groupClip = NONE;
		clearRasterClip(batch);
	}

	void unbindClip () {
		gl.glActiveTexture(GL_TEXTURE0 + UNIT_CLIP);
		gl.glBindTexture(GL_TEXTURE_2D, 0);
		gl.glActiveTexture(GL_TEXTURE0);
	}

	private void bindClip (ShaderProgram shader, @Null Texture clip) {
		if (clip == null) {
			if (white == null) white = solidTexture(Color.WHITE);
			clip = white;
		}
		clip.bind(UNIT_CLIP);
		gl.glActiveTexture(GL_TEXTURE0);
		shader.setUniformi("u_clip", UNIT_CLIP);
	}

	void bindBackdrop (ShaderProgram shader, Texture backdrop) {
		backdrop.bind(UNIT_PAINT);
		gl.glActiveTexture(GL_TEXTURE0);
		shader.setUniformi("u_paint", UNIT_PAINT);
	}

	void setVectorShade (@Null String shade) {
		ShaderProgram shader = programs.vector(shade);
		vectorShader.dispose();
		vectorShader = shader;
	}

	public void dispose () {
		Disposable[] objects = this.objects;
		for (int i = 0; i < objects.length; i++) {
			if (objects[i] != null) disposeObject(objects[i]);
			objects[i] = null;
		}
		if (vectorShader != null) vectorShader.dispose();
		vectorShader = null;
		if (white != null) white.dispose();
		if (zero != null) zero.dispose();
		white = null;
		zero = null;
		if (unpackBuffer > 0) gl.glDeleteBuffer(unpackBuffer);
		unpackBuffer = -1;
		programs.dispose();
	}

	int dataRows (int id) {
		return dataRows[id & ID_MASK];
	}

	// Backend seams, inline or do not port:

	Texture[] dummyTextures () {
		return new Texture[] {white, zero};
	}

	// Targets have no stencil attachment, so STENCIL_OFF needs no GL state.
	FrameBuffer createCoverage (int width, int height, boolean feather) {
		if (!resources.r8Target()) return new FrameBuffer(Format.RGBA8888, width, height, false);
		return new FrameBufferBuilder(width, height)
			.addColorTextureAttachment(GdxCapabilities.r8Format(), GL30.GL_RED, GL_UNSIGNED_BYTE).build();
	}

	FrameBuffer createColor (int width, int height) {
		return new FrameBuffer(Format.RGBA8888, width, height, false);
	}

	void beginTarget (int target) {
		glState.target(((FrameBuffer)object(target)).getFramebufferHandle());
	}

	/** The region x, y, width, height is the pass region: the texels later passes sample. */
	void endTarget (int target, int x, int y, int width, int height) {
	}

	void applyBlend (SpineBatch batch, int blend) {
		GdxBlend.apply(batch, blend, true);
	}

	void blendFunc (SpineBatch batch, int blend) {
		switch (blend) {
		case BLEND_COVERAGE, BLEND_COMPOSITE -> blendFunc(batch, GL_ONE, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
		case BLEND_COVERAGE_INVERSE -> blendFunc(batch, GL_ZERO, GL_ONE_MINUS_SRC_ALPHA, GL_ZERO, GL_ONE_MINUS_SRC_ALPHA);
		case BLEND_MULTIPLY_DST -> blendFunc(batch, GL_DST_COLOR, GL_ZERO, GL_DST_ALPHA, GL_ZERO);
		case BLEND_BACKDROP -> blendFunc(batch, GL_ONE, GL_ONE_MINUS_SRC_ALPHA, GL_ZERO, GL_ONE);
		default -> applyBlend(batch, blend);
		}
	}

	void blendFunc (SpineBatch batch, int src, int dst, int srcAlpha, int dstAlpha) {
		batch.setBlendFunctionSeparate(src, dst, srcAlpha, dstAlpha);
	}

	/** @param values The {@link RenderCommands#PROGRAM_COVERAGE} uniforms at u when enabled, else null. */
	void coverageShader (SpineBatch batch, boolean enabled, @Null float[] values, int u) {
		if (!enabled) {
			batch.setShader(hostShader);
			return;
		}
		ShaderProgram shader = programs.coverage();
		batch.setShader(shader);
		batch.flush();
		shader.bind(); // setShader may skip binding after vector execution.
		shader.setUniformf("u_clipMap", values[u + UNIFORM_CLIP_MAP], values[u + UNIFORM_CLIP_MAP + 1],
			values[u + UNIFORM_CLIP_MAP + 2], values[u + UNIFORM_CLIP_MAP + 3]);
	}

	/** Applies raster clipping sampled at {@code window * clipMap.xy + clipMap.zw}. */
	void rasterClip (SpineBatch batch, Texture clip, float[] values, int u) {
		ShaderProgram shader = groupClipShader;
		if (shader == null) shader = programs.groupClip();
		batch.setShader(shader);
		shader.bind(); // setShader may skip binding after vector execution.
		clip.bind(UNIT_CLIP);
		gl.glActiveTexture(GL_TEXTURE0);
		int location = shader.fetchUniformLocation("u_clip", false);
		if (location != -1) shader.setUniformi(location, UNIT_CLIP);
		location = shader.fetchUniformLocation("u_clipMap", false);
		if (location != -1) shader.setUniformf(location, values[u + UNIFORM_CLIP_MAP], values[u + UNIFORM_CLIP_MAP + 1],
			values[u + UNIFORM_CLIP_MAP + 2], values[u + UNIFORM_CLIP_MAP + 3]);
		viewport(shader, values, u);
	}

	void clearRasterClip (SpineBatch batch) {
		unclippedShader(batch);
		unbindClip();
	}

	/** Prepares a PMA composite, optionally sampling clip coverage at {@code uv * clipMap.xy + clipMap.zw}. The batch's preblend
	 * is the composite's {@code u_flags.y}. */
	void beginComposite (SpineBatch batch, @Null Texture clip, @Null Texture backdrop, float[] values, int u) {
		if (clip == null && backdrop == null) {
			// The RASTER program outputs the same. The batch's own default often avoids a program switch.
			batch.setShader(batch.ownsDefaultShader() && !programs.linear ? null : programs.raster());
			return;
		}
		ShaderProgram shader = programs.composite(backdrop != null);
		batch.setShader(shader);
		bindClip(shader, clip);
		if (backdrop != null) bindBackdrop(shader, backdrop);
		shader.setUniformf("u_clipMap", values[u + UNIFORM_CLIP_MAP], values[u + UNIFORM_CLIP_MAP + 1],
			values[u + UNIFORM_CLIP_MAP + 2], values[u + UNIFORM_CLIP_MAP + 3]);
	}

	void endComposite (SpineBatch batch, @Null Texture clip, @Null Texture backdrop) {
		batch.setShader(hostShader);
		if (clip != null || backdrop != null) unbindClip();
		if (backdrop != null) {
			gl.glActiveTexture(GL_TEXTURE0 + UNIT_PAINT);
			gl.glBindTexture(GL_TEXTURE_2D, 0);
			gl.glActiveTexture(GL_TEXTURE0);
		}
	}

	/** Submits RASTER geometry: positions and UVs as float pairs, indices from the first vertex, colors {@code 0xRRGGBBAA}. */
	void drawRaster (SpineBatch batch, Texture texture, float[] positions, int positionOffset, float[] uvs, int uvOffset,
		short[] indices, int indexOffset, int indexCount, int vertexCount, int light, int dark) {
		batch.drawTintBlack(texture, positions, positionOffset, uvs, uvOffset, indices, indexOffset, indexCount, vertexCount, light,
			dark);
	}

	/** Submits a quad of x,y,light,dark,u,v vertices. */
	void drawQuad (SpineBatch batch, Texture texture, float[] vertices) {
		batch.drawTintBlack(texture, vertices, 0, 24, RegionAttachment.QUAD_TRIANGLES, 0, 6);
	}

	/** Packs a PMA color pair's light as NaN safe ABGR float. */
	float packLight (float[] colors, int offset) {
		return SpineBatch.abgrFloat(rgba(colors, offset, colors[offset + 3]));
	}

	/** Packs a PMA color pair's dark (add) color as ABGR float, its alpha how additive the pair is. */
	float packDark (float[] colors, int offset) {
		return SpineBatch.abgrFloat(rgba(colors, offset + 4, colors[offset + 7]));
	}

	/** Samples as the table specifies: clamped to edge, linear when {@link RenderResources#LINEAR}, else 1:1 with any filter. */
	static FrameBuffer target (FrameBuffer buffer, int flags) {
		Texture texture = buffer.getColorBufferTexture();
		texture.setWrap(TextureWrap.ClampToEdge, TextureWrap.ClampToEdge);
		if ((flags & LINEAR) != 0) texture.setFilter(TextureFilter.Linear, TextureFilter.Linear);
		return buffer;
	}

	static private boolean equal (float[] values, int offset, float[] matrix) {
		for (int i = 0; i < 16; i++)
			if (values[offset + i] != matrix[i]) return false;
		return true;
	}

	static private Mesh createMesh (int slabs) {
		// Core profile contexts require VAOs.
		Mesh mesh = new Mesh(gl30 != null ? VertexDataType.VertexBufferObjectWithVAO : VertexDataType.VertexBufferObject, false,
			slabs * 4, slabs * 6, //
			new VertexAttribute(Usage.Position, 2, "a_position"), //
			new VertexAttribute(Usage.Generic, 2, "a_local", 0), //
			new VertexAttribute(Usage.Generic, 1, "a_slab", 1));
		short[] indices = new short[slabs * 6];
		for (int i = 0, v = 0; i < indices.length; i += 6, v += 4) {
			indices[i] = (short)v;
			indices[i + 1] = (short)(v + 1);
			indices[i + 2] = (short)(v + 2);
			indices[i + 3] = (short)(v + 2);
			indices[i + 4] = (short)(v + 3);
			indices[i + 5] = (short)v;
		}
		mesh.setIndices(indices);
		return mesh;
	}

	static private int rgba (float[] colors, int offset, float alpha) {
		return pack255(colors[offset]) << 24 | pack255(colors[offset + 1]) << 16 | pack255(colors[offset + 2]) << 8
			| pack255(alpha);
	}

	static void viewport (ShaderProgram shader, float[] values, int u) {
		int location = shader.fetchUniformLocation("u_viewport", false);
		if (location != -1) shader.setUniformf(location, values[u + UNIFORM_VIEWPORT], values[u + UNIFORM_VIEWPORT + 1],
			values[u + UNIFORM_VIEWPORT + 2], values[u + UNIFORM_VIEWPORT + 3]);
	}

	static private class DataTextureData extends FloatTextureData {
		private final GdxExecutor executor;
		private boolean loaded;
		int rows;

		DataTextureData (GdxExecutor executor) {
			super(DATA_WIDTH, 1, GL30.GL_RGBA32F, GL_RGBA, GL_FLOAT, true);
			this.executor = executor;
		}

		public void consumeCustomData (int target) {
			gl.glTexImage2D(target, 0, format(), DATA_WIDTH, 1, 0, GL_RGBA, GL_FLOAT, null);
			rows = 1;
			if (loaded) executor.unpackBuffer = -1; // Reloaded after context loss, which deleted the buffer.
			loaded = true;
		}

		/** GLES and WebGL without GL30 select float textures by type, with an unsized internal format. */
		static int format () {
			return gl30 != null || GdxCapabilities.desktopGL() ? GL30.GL_RGBA32F : GL_RGBA;
		}
	}
}
