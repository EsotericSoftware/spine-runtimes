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

import {
	Color, type Disposable, IntArray, MathUtils, Matrix4, RegionAttachment, RenderCommands, type RenderCompiler,
	RenderResources, TextureFilter, TextureWrap
} from "@esotericsoftware/spine-core";
import { FrameBuffer } from "./FrameBuffer.js";
import {
	GL_ARRAY_BUFFER, GL_BLEND, GL_COLOR_BUFFER_BIT, GL_DST_ALPHA, GL_DST_COLOR, GL_ELEMENT_ARRAY_BUFFER, GL_FLOAT, GL_FUNC_ADD,
	GL_ONE, GL_ONE_MINUS_SRC_ALPHA, GL_RED, GL_RGBA, GL_RGBA32F, GL_TEXTURE_2D, GL_TEXTURE0, GL_TRIANGLES, GL_UNSIGNED_BYTE, GL_ZERO
} from "./GL.js";
import { GLState } from "./GLState.js";
import { GLTexture, type TextureData } from "./GLTexture.js";
import { Mesh, VertexAttribute } from "./Mesh.js";
import type { Shader } from "./Shader.js";
import { SpineBatch } from "./SpineBatch.js";
import type { ManagedWebGLRenderingContext } from "./WebGL.js";
import { WebGLBlend } from "./WebGLBlend.js";
import { WebGLCapabilities } from "./WebGLCapabilities.js";
import { WebGLPrograms } from "./WebGLPrograms.js";
import { WebGLShaders } from "./WebGLShaders.js";

const {
	UPLOAD, UPLOAD_RESOURCE, UPLOAD_OBJECT, UPLOAD_OFFSET, UPLOAD_COUNT, UPLOAD_INDEX_OBJECT, UPLOAD_INDEX_OFFSET, UPLOAD_INDEX_COUNT,
	PASS_BEGIN, PASS_BEGIN_SIZE, PASS_TARGET, PASS_REGION, PASS_END, PASS_END_SIZE, CLEAR, CLEAR_RECT, CLEAR_VALUE, DRAW,
	DRAW_SIZE, DRAW_STATE, DRAW_TEXTURE, RUN_END, RUN_MARKER, RASTER_POSITIONS, RASTER_POSITION_OFFSET, RASTER_UVS,
	RASTER_UV_OFFSET, RASTER_INDICES, RASTER_INDEX_OFFSET, RASTER_INDEX_COUNT, RASTER_VERTEX_COUNT, RASTER_LIGHT, RASTER_DARK,
	QUAD_VALUES, QUAD_COUNT, QUAD_COLOR, MESH_RESOURCE, MESH_FIRST, MESH_COUNT, STATE_PROGRAM, STATE_VARIANT, STATE_BLEND,
	STATE_FLAGS, STATE_VIEWPORT, STATE_SCISSOR, STATE_UNIFORMS, STATE_DATA, STATE_PAINT, STATE_CLIP, STATE_FEATHER, NONE,
	SCISSOR_HOST, SCISSOR_OFF, SCISSOR_RECT, SCISSOR_HOST_RECT, SCISSOR_MASK, VIEWPORT_HOST, CULL_OFF, PROGRAM_RASTER,
	PROGRAM_VECTOR, PROGRAM_POLYGON, PROGRAM_COVERAGE, PROGRAM_COMPOSITE_SCREEN, RASTER_GROUP_CLIP, POLYGON_GROUP_CLIP,
	BLEND_COVERAGE, BLEND_COVERAGE_INVERSE, BLEND_MULTIPLY_DST, BLEND_COMPOSITE, BLEND_REPLACE, BLEND_BACKDROP,
	UNIFORM_PROJECTION, UNIFORM_VIEWPORT, UNIFORM_CLIP_MAP, UNIFORM_TEXTURE_MAP, UNIFORM_FLAGS, SECTION_SIZE, SECTION_COMMANDS,
	SECTION_MAIN, SECTION_END, DATA_WIDTH
} = RenderCommands;
const { DATA, MESH, POLYGON_MESH, COVERAGE, COLOR, RELEASED, LINEAR, ID_MASK } = RenderResources;
const { UNIT_DATA, UNIT_CLIP, UNIT_PAINT, UNIT_FEATHER, TARGET, VIEWPORT, SCISSOR, CLEAR_COLOR } = GLState;
const {
	LOCATION_DATA, LOCATION_PAINT, LOCATION_CLIP, LOCATION_FEATHER, LOCATION_VIEWPORT, LOCATION_CLIP_MAP, LOCATION_TEXTURE_MAP,
	LOCATION_FLAGS
} = WebGLPrograms;

const INITIAL_ROWS = 1, UNBOUND = -2147483648;
const RUN_NONE = 0, RUN_VECTOR = 1, RUN_POLYGON = 2;

// Reinterprets int bits as a float.
const bitsInt = new Int32Array(1), bitsFloat = new Float32Array(bitsInt.buffer);

type ResourceObject = GLTexture | Mesh | FrameBuffer;

/** Executes {@link RenderCommands} sections with WebGL. Raster, coverage, and composite draws batch with host content in the
 * {@link SpineBatch}, vector and polygon draws flush it. Data pages are respecified from client memory.
 * @internal */
export class WebGLExecutor implements Disposable {
	readonly context: ManagedWebGLRenderingContext;
	readonly commands: RenderCommands;
	readonly resources: RenderResources;
	readonly glState: GLState;
	readonly programs: WebGLPrograms;
	vectorShader: Shader | null = null;
	hostShader: Shader | null = null;
	groupClipShader: Shader | null = null;
	private white: GLTexture | null = null;
	private zero: GLTexture | null = null;

	private objects: (ResourceObject | null)[] = new Array(16).fill(null);
	private generations = new Int32Array(16);
	private dataRows = new Int32Array(16);
	private dataBuffer = new Float32Array(DATA_WIDTH * 4);
	private frameId = -1;

	private cursor = 0;
	private main = 0;
	private end = 0;
	private openTarget = -1;
	private openPass = 0;
	private producing = false;
	private viewportUnknown = false;
	private cullOff = false;
	private coverage = false;
	private uploaded = false;
	private readonly lastUploads = new IntArray();
	private rasterState = -1;
	private groupClip = NONE;
	private preblend = 0;
	private blendAmount = 0;
	private readonly groupClipMap = new Float32Array(8);
	private run = RUN_NONE;
	private runMesh: Mesh | null = null;
	private runShader: Shader | null = null;
	private runBlend = 0;
	private runClip = false;
	private readonly runBindings = new Int32Array(4); // Paint, feather, clip, data.
	private readonly quadVertices = new Float32Array(24);
	private readonly hostCombined = new Matrix4();
	private readonly hostProjection = new Matrix4();
	private readonly hostTransform = new Matrix4();
	private readonly stateProjection = new Matrix4();
	private readonly identity = new Matrix4();
	private hostKnown = false;
	private projected = false;

	constructor (context: ManagedWebGLRenderingContext, compiler: RenderCompiler, glState: GLState, vector: boolean,
		linearColorSpace: boolean) {
		this.context = context;
		this.programs = new WebGLPrograms(context);
		this.programs.linear = linearColorSpace;
		this.commands = compiler.getCommands();
		this.resources = compiler.getResources();
		this.glState = glState;
		if (vector) {
			this.vectorShader = this.programs.vector(null);
			this.white = WebGLShaders.solidTexture(context, Color.WHITE);
			this.zero = WebGLShaders.solidTexture(context, new Color(0, 0, 0, 0));
		}
	}

	/** Moves to a {@link RenderCommands.sections | section}'s start for {@link produce}, disposing released resources and, on a
	 * new frame, invalidating programs. */
	begin (section: number) {
		const s = this.commands.sections.items;
		const base = section * SECTION_SIZE;
		this.cursor = s[base + SECTION_COMMANDS];
		this.main = s[base + SECTION_MAIN];
		this.end = s[base + SECTION_END];
		this.producing = false;
		this.rasterState = -1;
		const frame = this.context.frameId();
		if (frame !== this.frameId) {
			this.frameId = frame;
			this.programs.invalidate(); // A lost context recompiles programs with default values.
		}
		this.scan();
	}

	/** Disposes the objects of released or recreated resources. */
	scan () {
		const resources = this.resources;
		const objects = this.objects;
		for (let slot = 0, n = Math.min(resources.slots(), objects.length); slot < n; slot++) {
			const object = objects[slot];
			if (object === null) continue;
			const id = resources.idBase | slot;
			if ((resources.flags(id) & RELEASED) !== 0 || resources.generation(id) !== this.generations[slot]) {
				this.disposeObject(object);
				objects[slot] = null;
			}
		}
	}

	produce (batch: SpineBatch) {
		const c = this.commands.commands;
		if (this.cursor < this.main) {
			batch.flush();
			this.resetBlendEquation(batch);
			while (this.cursor < this.main) {
				const i = this.cursor;
				this.cursor += RenderCommands.size(c[i]);
				switch (c[i]) {
					case UPLOAD:
						if (!this.uploaded) this.upload(c, i);
						break;
					case PASS_BEGIN:
						this.passBegin(batch, i);
						break;
					case CLEAR:
						this.clear(batch, c, i);
						break;
					case DRAW:
						this.draw(batch, i);
						break;
					case PASS_END:
						this.passEnd(batch);
						break;
				}
			}
			batch.blendChanged();
		}
		this.cursor += PASS_BEGIN_SIZE;
		if (this.producing) {
			this.endRun(batch);
			this.endCoverage(batch);
			batch.flush();
			if (this.cullOff) {
				this.glState.restoreCullFace();
				this.cullOff = false;
			}
			this.glState.restore();
		}
		this.rasterState = -1;
	}

	/** Runs the uploads of one product's sections, the last per resource as each is a superset of earlier ones, then every
	 * section's producers, so no upload separates draws. */
	prepare (batch: SpineBatch, sections: IntArray) {
		const s = sections.items, c = this.commands.commands, table = this.commands.sections.items;
		batch.flush();
		this.begin(s[sections.size - 1]); // Scans the final resource table.
		const lastUploads = this.lastUploads;
		for (let i = 0, n = sections.size; i < n; i++) {
			const base = s[i] * SECTION_SIZE;
			for (let u = table[base + SECTION_COMMANDS], main = table[base + SECTION_MAIN]; u < main; u += RenderCommands.size(c[u])) {
				if (c[u] !== UPLOAD) continue;
				const slot = c[u + UPLOAD_RESOURCE] & ID_MASK;
				while (lastUploads.size <= slot)
					lastUploads.add(-1);
				lastUploads.items[slot] = u;
			}
		}
		const last = lastUploads.items;
		for (let slot = 0, n = lastUploads.size; slot < n; slot++) {
			if (last[slot] === -1) continue;
			this.upload(c, last[slot]);
			last[slot] = -1;
		}
		this.uploaded = true;
		try {
			for (let i = 0, n = sections.size; i < n; i++) {
				this.begin(s[i]);
				this.produce(batch);
			}
		} finally {
			this.uploaded = false;
		}
	}

	/** Moves to a {@link RenderCommands.sections | section}'s main pass for {@link drawRun}, for backends that run every
	 * section's producers with {@link produce} first. */
	beginMain (section: number) {
		const s = this.commands.sections.items;
		const base = section * SECTION_SIZE;
		this.main = s[base + SECTION_MAIN];
		this.cursor = this.main + PASS_BEGIN_SIZE;
		this.end = s[base + SECTION_END];
		this.rasterState = -1;
	}

	/** Draws the main pass to the next run end, returning its marker index or -1 after the final run. */
	drawRun (batch: SpineBatch): number {
		const c = this.commands.commands;
		const objects = this.commands.objects;
		let cursor = this.cursor, rasterState = this.rasterState;
		while (true) {
			const i = cursor, op = c[i];
			if (op === DRAW && c[i + DRAW_STATE] === rasterState) {
				cursor = i + DRAW_SIZE;
				this.drawRaster(batch, this.texture(c[i + DRAW_TEXTURE]), objects[c[i + RASTER_POSITIONS]] as Float32Array,
					c[i + RASTER_POSITION_OFFSET], objects[c[i + RASTER_UVS]] as ArrayLike<number>, c[i + RASTER_UV_OFFSET],
					objects[c[i + RASTER_INDICES]] as ArrayLike<number>, c[i + RASTER_INDEX_OFFSET], c[i + RASTER_INDEX_COUNT],
					c[i + RASTER_VERTEX_COUNT], c[i + RASTER_LIGHT], c[i + RASTER_DARK]);
				continue;
			}
			cursor = i + RenderCommands.size(op);
			this.cursor = cursor;
			if (op === RUN_END) {
				this.endRun(batch);
				this.restoreScissor(batch);
				this.rasterState = -1;
				return c[i + RUN_MARKER];
			}
			this.draw(batch, i);
			rasterState = this.rasterState;
		}
	}

	finished (): boolean {
		return this.cursor >= this.end - PASS_END_SIZE;
	}

	/** True when only the section's final run end remains: the empty run after a separator ending the section's content. */
	finalRunEmpty (): boolean {
		const c = this.commands.commands;
		return c[this.cursor] === RUN_END && c[this.cursor + RUN_MARKER] === -1;
	}

	finish (batch: SpineBatch) {
		this.cursor = this.end;
		this.endRun(batch);
		this.restoreScissor(batch);
		this.clearGroupClip(batch);
		this.setPreblend(batch, 0, 0);
	}

	private draw (batch: SpineBatch, d: number) {
		const program = this.commands.states[this.commands.commands[d + DRAW_STATE] + STATE_PROGRAM];
		switch (program) {
			case PROGRAM_VECTOR:
				this.vector(batch, d);
				break;
			case PROGRAM_POLYGON:
				this.polygon(batch, d);
				break;
			default:
				this.endRun(batch);
				switch (program) {
					case PROGRAM_RASTER:
						this.raster(batch, d);
						break;
					case PROGRAM_COVERAGE:
						this.coverageDraw(batch, d);
						break;
					default:
						this.quad(batch, d);
				}
		}
	}

	private passBegin (batch: SpineBatch, p: number) {
		const target = this.commands.commands[p + PASS_TARGET];
		batch.flush();
		if (!this.producing) {
			this.producing = true;
			this.hostKnown = false;
			this.glState.ensure(TARGET | VIEWPORT | SCISSOR | CLEAR_COLOR);
		}
		this.beginTarget(target);
		this.openTarget = target;
		this.openPass = p;
		this.viewportUnknown = true;
		this.rasterState = -1;
		this.unbound();
	}

	private passEnd (batch: SpineBatch) {
		this.endRun(batch); // Runs never span passes: the batch shader restores below would unbind the run's program.
		batch.flush();
		this.restoreProjection(batch);
		const target = this.openTarget;
		this.openTarget = -1;
		if (this.resources.kind(target) === COLOR) this.clearGroupClip(batch);
		const c = this.commands.commands;
		const p = this.openPass + PASS_REGION;
		this.endTarget(target, c[p], c[p + 1], c[p + 2], c[p + 3]);
		this.viewportUnknown = true;
		this.unbound();
	}

	/** Forgets the run's texture bindings. */
	private unbound () {
		this.runBindings.fill(UNBOUND);
	}

	private clear (batch: SpineBatch, c: Int32Array, i: number) {
		batch.flush();
		const glState = this.glState;
		this.scissorRect(c[i + CLEAR_RECT], c[i + CLEAR_RECT + 1], c[i + CLEAR_RECT + 2], c[i + CLEAR_RECT + 3]);
		bitsInt[0] = c[i + CLEAR_VALUE];
		const value = bitsFloat[0];
		if (glState.clearR !== value || glState.clearG !== value || glState.clearB !== value || glState.clearA !== value)
			glState.clearColor(value, value, value, value);
		this.context.gl.clear(GL_COLOR_BUFFER_BIT);
	}

	private scissorRect (x: number, y: number, width: number, height: number) {
		const glState = this.glState;
		if (!glState.scissor) glState.scissorTest(true);
		if (glState.scissorX !== x || glState.scissorY !== y || glState.scissorWidth !== width || glState.scissorHeight !== height)
			glState.scissorBox(x, y, width, height);
	}

	/** Restores the host scissor a main pass draw under a scissor changed. */
	private restoreScissor (batch: SpineBatch) {
		if (!this.glState.scissorChanged()) return;
		batch.flush();
		this.glState.restoreScissor();
	}

	private passState (batch: SpineBatch, s: number) {
		const t = this.commands.states;
		const flags = t[s + STATE_FLAGS];
		const glState = this.glState;
		if ((flags & VIEWPORT_HOST) === 0) {
			const x = t[s + STATE_VIEWPORT], y = t[s + STATE_VIEWPORT + 1], w = t[s + STATE_VIEWPORT + 2], h = t[s + STATE_VIEWPORT + 3];
			if (this.viewportUnknown || glState.viewportX !== x || glState.viewportY !== y || glState.viewportWidth !== w
				|| glState.viewportHeight !== h) {
				batch.flush();
				this.viewportUnknown = false;
				glState.viewport(x, y, w, h);
			}
		}
		switch (flags & SCISSOR_MASK) {
			case SCISSOR_HOST:
				this.restoreScissor(batch);
				break;
			case SCISSOR_OFF:
				if (glState.scissor) {
					batch.flush();
					glState.scissorTest(false);
				}
				break;
			case SCISSOR_RECT: {
				const x = t[s + STATE_SCISSOR], y = t[s + STATE_SCISSOR + 1], w = t[s + STATE_SCISSOR + 2], h = t[s + STATE_SCISSOR + 3];
				if (!glState.scissor || glState.scissorX !== x || glState.scissorY !== y || glState.scissorWidth !== w
					|| glState.scissorHeight !== h) {
					batch.flush();
					this.scissorRect(x, y, w, h);
				}
				break;
			}
			case SCISSOR_HOST_RECT: {
				let x = t[s + STATE_SCISSOR], y = t[s + STATE_SCISSOR + 1], w = t[s + STATE_SCISSOR + 2], h = t[s + STATE_SCISSOR + 3];
				glState.ensure(SCISSOR);
				if (glState.baseScissor) {
					const x2 = Math.min(x + w, glState.baseScissorX + glState.baseScissorWidth);
					const y2 = Math.min(y + h, glState.baseScissorY + glState.baseScissorHeight);
					x = Math.max(x, glState.baseScissorX);
					y = Math.max(y, glState.baseScissorY);
					w = Math.max(x2 - x, 0);
					h = Math.max(y2 - y, 0);
				}
				if (!glState.scissor || glState.scissorX !== x || glState.scissorY !== y || glState.scissorWidth !== w
					|| glState.scissorHeight !== h) {
					batch.flush();
					this.scissorRect(x, y, w, h);
				}
				break;
			}
		}
		if ((flags & CULL_OFF) !== 0) {
			if (!this.cullOff) {
				batch.flush();
				glState.cullFace(false);
				this.cullOff = true;
			}
		} else if (this.cullOff) {
			batch.flush();
			glState.restoreCullFace();
			this.cullOff = false;
		}
	}

	/** Maps a producer pass draw through the batch with its state's projection. Main pass draws keep the host's camera. */
	private projection (batch: SpineBatch, values: Float32Array, u: number) {
		if (this.openTarget === -1) return;
		const host = this.hostCombined;
		if (!this.hostKnown) {
			this.hostKnown = true;
			host.set(batch.getProjectionMatrix()).multiply(batch.getTransformMatrix());
		}
		u += UNIFORM_PROJECTION;
		if (WebGLExecutor.equal(values, u, host.values)) {
			this.restoreProjection(batch);
			return;
		}
		if (this.projected && WebGLExecutor.equal(values, u, this.stateProjection.values)) return;
		if (!this.projected) {
			this.projected = true;
			this.hostProjection.set(batch.getProjectionMatrix());
			this.hostTransform.set(batch.getTransformMatrix());
			batch.setTransformMatrix(this.identity);
		}
		this.stateProjection.values.set(values.subarray(u, u + 16));
		batch.setProjectionMatrix(this.stateProjection);
	}

	private restoreProjection (batch: SpineBatch) {
		if (!this.projected) return;
		this.projected = false;
		batch.setProjectionMatrix(this.hostProjection);
		batch.setTransformMatrix(this.hostTransform);
	}

	private raster (batch: SpineBatch, d: number) {
		const c = this.commands.commands;
		const s = c[d + DRAW_STATE];
		if (s !== this.rasterState) {
			this.rasterState = s;
			this.endCoverage(batch);
			this.passState(batch, s);
			const t = this.commands.states;
			const blend = t[s + STATE_BLEND], u = t[s + STATE_UNIFORMS];
			const values = this.commands.values;
			this.projection(batch, values, u);
			if ((t[s + STATE_VARIANT] & RASTER_GROUP_CLIP) !== 0)
				this.setGroupClip(batch, t[s + STATE_CLIP], values, u);
			else
				this.clearGroupClip(batch);
			this.blendEquation(batch, WebGLBlend.EQUATION[blend], values[u + UNIFORM_FLAGS + 1] | 0, 0);
			batch.setPmaMode(values[u + UNIFORM_FLAGS] | 0);
			this.applyBlend(batch, blend);
		}
		this.rasterDraw(batch, c, d);
	}

	private rasterDraw (batch: SpineBatch, c: Int32Array, d: number) {
		const objects = this.commands.objects;
		this.drawRaster(batch, this.texture(c[d + DRAW_TEXTURE]), objects[c[d + RASTER_POSITIONS]] as Float32Array,
			c[d + RASTER_POSITION_OFFSET], objects[c[d + RASTER_UVS]] as ArrayLike<number>, c[d + RASTER_UV_OFFSET],
			objects[c[d + RASTER_INDICES]] as ArrayLike<number>, c[d + RASTER_INDEX_OFFSET], c[d + RASTER_INDEX_COUNT],
			c[d + RASTER_VERTEX_COUNT], c[d + RASTER_LIGHT], c[d + RASTER_DARK]);
	}

	private coverageDraw (batch: SpineBatch, d: number) {
		const c = this.commands.commands;
		const s = c[d + DRAW_STATE];
		if (s !== this.rasterState) {
			this.rasterState = s;
			this.passState(batch, s);
			const t = this.commands.states;
			const u = t[s + STATE_UNIFORMS];
			const values = this.commands.values;
			this.projection(batch, values, u);
			this.blendFunc(batch, t[s + STATE_BLEND]);
			batch.setPmaMode(values[u + UNIFORM_FLAGS] | 0);
			this.coverage = true;
			this.coverageShader(batch, true, values, u);
		}
		this.rasterDraw(batch, c, d);
	}

	private endCoverage (batch: SpineBatch) {
		if (!this.coverage) return;
		this.coverage = false;
		this.coverageShader(batch, false, null, 0);
	}

	private quad (batch: SpineBatch, d: number) {
		this.endCoverage(batch);
		this.rasterState = -1;
		const c = this.commands.commands, t = this.commands.states;
		const s = c[d + DRAW_STATE], blend = t[s + STATE_BLEND], u = t[s + STATE_UNIFORMS], clipId = t[s + STATE_CLIP];
		const backdropId = t[s + STATE_PAINT];
		const values = this.commands.values;
		this.blendEquation(batch, blend < BLEND_COVERAGE ? WebGLBlend.EQUATION[blend] : GL_FUNC_ADD, values[u + UNIFORM_FLAGS + 1] | 0,
			values[u + UNIFORM_FLAGS + 2]);
		this.clearGroupClip(batch);
		this.passState(batch, s);
		this.projection(batch, values, u);
		batch.flush();
		batch.setPmaMode(1); // Rasters set it again: rasterState is reset.
		this.blendFunc(batch, blend);
		const texture = this.texture(c[d + DRAW_TEXTURE]), clip = clipId === NONE ? null : this.texture(clipId);
		const backdrop = backdropId === NONE ? null : this.texture(backdropId);
		if (t[s + STATE_PROGRAM] === PROGRAM_COMPOSITE_SCREEN) {
			const shader = this.programs.compositeScreen(backdrop !== null);
			batch.setShader(shader);
			this.bindClip(shader, clip);
			if (backdrop !== null) this.bindBackdrop(shader, backdrop);
			shader.setUniform4f("u_clipMap", values[u + UNIFORM_CLIP_MAP], values[u + UNIFORM_CLIP_MAP + 1],
				values[u + UNIFORM_CLIP_MAP + 2], values[u + UNIFORM_CLIP_MAP + 3]);
			shader.setUniform4f("u_textureMap", values[u + UNIFORM_TEXTURE_MAP], values[u + UNIFORM_TEXTURE_MAP + 1],
				values[u + UNIFORM_TEXTURE_MAP + 2], values[u + UNIFORM_TEXTURE_MAP + 3]);
			WebGLExecutor.viewport(shader, values, u);
		} else
			this.beginComposite(batch, clip, backdrop, values, u);
		const light = this.packLight(values, c[d + QUAD_COLOR]), dark = this.packDark(values, c[d + QUAD_COLOR]);
		const quad = this.quadVertices;
		for (let q = 0, o = c[d + QUAD_VALUES], n = c[d + QUAD_COUNT]; q < n; q++) {
			for (let i = 0; i < 24; i += 6, o += 4) {
				quad[i] = values[o];
				quad[i + 1] = values[o + 1];
				quad[i + 2] = light;
				quad[i + 3] = dark;
				quad[i + 4] = values[o + 2];
				quad[i + 5] = values[o + 3];
			}
			this.drawQuad(batch, texture, quad);
		}
		batch.flush();
		this.endComposite(batch, clip, backdrop);
		this.setPreblend(batch, 0, 0);
	}

	private beginRun (batch: SpineBatch, run: number) {
		this.endRun(batch);
		this.endCoverage(batch);
		batch.flush();
		this.run = run;
		this.rasterState = -1;
		this.runBlend = -1;
		this.unbound();
	}

	private vector (batch: SpineBatch, d: number) {
		const c = this.commands.commands;
		// biome-ignore lint/style/noNonNullAssertion: vector commands are only emitted with vector rendering
		const shader = this.vectorShader!;
		if (this.run !== RUN_VECTOR) {
			this.beginRun(batch, RUN_VECTOR);
			this.context.gl.enable(GL_BLEND);
			const programs = this.programs;
			programs.bind(shader);
			programs.seti(LOCATION_DATA, UNIT_DATA);
			programs.seti(LOCATION_PAINT, UNIT_PAINT);
			programs.seti(LOCATION_CLIP, UNIT_CLIP);
			programs.seti(LOCATION_FEATHER, UNIT_FEATHER);
		}
		const mesh = this.object(c[d + MESH_RESOURCE]) as Mesh;
		if (mesh !== this.runMesh) {
			if (this.runMesh !== null) this.runMesh.unbind(shader);
			this.runMesh = mesh;
			mesh.bind(shader);
		}
		this.vectorState(batch, c[d + DRAW_STATE]);
		mesh.render(shader, GL_TRIANGLES, c[d + MESH_FIRST] * 6, c[d + MESH_COUNT] * 6, false);
	}

	private vectorState (batch: SpineBatch, s: number) {
		const t = this.commands.states;
		const programs = this.programs;
		this.passState(batch, s);
		const paint = t[s + STATE_PAINT], feather = t[s + STATE_FEATHER], clip = t[s + STATE_CLIP], data = t[s + STATE_DATA];
		const bound = this.runBindings;
		if (bound[0] !== paint || bound[1] !== feather || bound[2] !== clip || bound[3] !== data) {
			// biome-ignore-start lint/style/noNonNullAssertion: created with vector rendering
			if (bound[0] !== paint) (paint !== NONE ? this.texture(paint) : this.white!).bind(UNIT_PAINT);
			if (bound[1] !== feather) (feather !== NONE ? this.texture(feather) : this.zero!).bind(UNIT_FEATHER);
			if (bound[2] !== clip) (clip !== NONE ? this.texture(clip) : this.white!).bind(UNIT_CLIP);
			// biome-ignore-end lint/style/noNonNullAssertion: created with vector rendering
			this.context.gl.activeTexture(GL_TEXTURE0);
			if (bound[3] !== data) this.texture(data).bind();
			bound[0] = paint;
			bound[1] = feather;
			bound[2] = clip;
			bound[3] = data;
			this.runClip = true; // Even white: the unit is the raster group clip's.
		}

		const values = this.commands.values;
		const u = t[s + STATE_UNIFORMS];
		programs.projection(values, u + UNIFORM_PROJECTION);
		if (!programs.bitops) programs.vec4(LOCATION_TEXTURE_MAP, 1 / this.dataRows[data & ID_MASK], 0, 0, 0);
		programs.vec4From(LOCATION_VIEWPORT, values, u + UNIFORM_VIEWPORT);
		if (values[u + UNIFORM_FLAGS + 3] !== 0 || values[u + UNIFORM_FLAGS + 2] !== 0) // Clip or coverage only (remap).
			programs.vec4From(LOCATION_CLIP_MAP, values, u + UNIFORM_CLIP_MAP);
		programs.vec4From(LOCATION_FLAGS, values, u + UNIFORM_FLAGS);
		const blend = t[s + STATE_BLEND];
		if (blend !== this.runBlend) {
			this.runBlend = blend;
			const gl = this.context.gl;
			switch (blend) {
				case BLEND_COVERAGE:
				case BLEND_COMPOSITE:
					this.glState.blendEquation(GL_FUNC_ADD, GL_FUNC_ADD);
					gl.blendFuncSeparate(GL_ONE, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
					break;
				case BLEND_COVERAGE_INVERSE:
					this.glState.blendEquation(GL_FUNC_ADD, GL_FUNC_ADD);
					gl.blendFuncSeparate(GL_ZERO, GL_ONE_MINUS_SRC_ALPHA, GL_ZERO, GL_ONE_MINUS_SRC_ALPHA);
					break;
				default:
					this.glState.blendEquation(WebGLBlend.EQUATION[blend], GL_FUNC_ADD);
					gl.blendFuncSeparate(WebGLBlend.PMA_SOURCE[blend], WebGLBlend.DEST_COLOR[blend], WebGLBlend.SOURCE_ALPHA[blend],
						WebGLBlend.DEST_ALPHA[blend]);
			}
		}
	}

	private polygon (batch: SpineBatch, d: number) {
		const c = this.commands.commands;
		if (this.run !== RUN_POLYGON) {
			this.beginRun(batch, RUN_POLYGON);
			this.glState.blendEquation(GL_FUNC_ADD, GL_FUNC_ADD);
		}
		const mesh = this.object(c[d + MESH_RESOURCE]) as Mesh;
		this.polygonState(batch, c[d + DRAW_STATE]);
		// biome-ignore lint/style/noNonNullAssertion: set by polygonState
		const shader = this.runShader!;
		if (mesh !== this.runMesh) {
			if (this.runMesh !== null) this.runMesh.unbind(shader);
			this.runMesh = mesh;
			mesh.bind(shader);
		}
		mesh.render(shader, GL_TRIANGLES, c[d + MESH_FIRST], c[d + MESH_COUNT], false);
	}

	private polygonState (batch: SpineBatch, s: number) {
		const t = this.commands.states;
		const programs = this.programs;
		this.passState(batch, s);
		const clipped = (t[s + STATE_VARIANT] & POLYGON_GROUP_CLIP) !== 0;
		const shader = programs.polygon(clipped);
		if (shader !== this.runShader) {
			if (this.runMesh !== null) { // Attribute locations are per program.
				// biome-ignore lint/style/noNonNullAssertion: a run mesh has a run shader
				this.runMesh.unbind(this.runShader!);
				this.runMesh = null;
			}
			this.runShader = shader;
			programs.bind(shader);
			if (clipped) programs.seti(LOCATION_CLIP, UNIT_CLIP);
		}
		const values = this.commands.values;
		const u = t[s + STATE_UNIFORMS];
		programs.projection(values, u + UNIFORM_PROJECTION);
		if (clipped) {
			const clip = t[s + STATE_CLIP];
			if (this.runBindings[2] !== clip) {
				this.texture(clip).bind(UNIT_CLIP);
				this.context.gl.activeTexture(GL_TEXTURE0);
				this.runBindings[2] = clip;
				this.runClip = true;
			}
			programs.vec4From(LOCATION_CLIP_MAP, values, u + UNIFORM_CLIP_MAP);
		}
		const blend = t[s + STATE_BLEND];
		if (blend !== this.runBlend) {
			const gl = this.context.gl;
			if (blend === BLEND_REPLACE)
				gl.disable(GL_BLEND);
			else {
				if (this.runBlend === BLEND_REPLACE || this.runBlend === -1) gl.enable(GL_BLEND);
				if (blend === BLEND_COVERAGE_INVERSE)
					gl.blendFuncSeparate(GL_ZERO, GL_ONE_MINUS_SRC_ALPHA, GL_ZERO, GL_ONE_MINUS_SRC_ALPHA);
				else
					gl.blendFuncSeparate(GL_DST_COLOR, GL_ZERO, GL_DST_ALPHA, GL_ZERO);
			}
			this.runBlend = blend;
		}
	}

	private endRun (batch: SpineBatch) {
		if (this.run === RUN_NONE) return;
		const gl = this.context.gl;
		// biome-ignore lint/style/noNonNullAssertion: a run mesh has its run's shader
		if (this.runMesh !== null) this.runMesh.unbind(this.run === RUN_VECTOR ? this.vectorShader! : this.runShader!);
		if (this.runBlend === BLEND_REPLACE) gl.enable(GL_BLEND);
		this.run = RUN_NONE;
		this.runMesh = null;
		this.runShader = null;
		if (this.runClip) { // Outside runs, the clip unit holds the open raster group clip or nothing.
			this.runClip = false;
			gl.activeTexture(GL_TEXTURE0 + UNIT_CLIP);
			if (this.groupClip !== NONE)
				this.texture(this.groupClip).bind(); // Rasters after the run keep the group clip without rebinding it.
			else
				gl.bindTexture(GL_TEXTURE_2D, null);
			gl.activeTexture(GL_TEXTURE0);
		}
		if (!batch.isBlendingEnabled()) gl.disable(GL_BLEND);
		batch.getShader().bind();
		batch.blendChanged();
		this.rasterState = -1;
	}

	private upload (c: Int32Array, u: number) {
		const id = c[u + UPLOAD_RESOURCE];
		const objects = this.commands.objects;
		switch (this.resources.kind(id)) {
			case DATA:
				this.uploadData(id, objects[c[u + UPLOAD_OBJECT]] as Float32Array, c[u + UPLOAD_COUNT]);
				break;
			case MESH:
				(this.object(id) as Mesh).setVertices(objects[c[u + UPLOAD_OBJECT]] as Float32Array, c[u + UPLOAD_OFFSET],
					c[u + UPLOAD_COUNT]);
				break;
			case POLYGON_MESH: {
				const mesh = this.object(id) as Mesh;
				mesh.setVertices(objects[c[u + UPLOAD_OBJECT]] as Float32Array, c[u + UPLOAD_OFFSET], c[u + UPLOAD_COUNT]);
				mesh.setIndices(objects[c[u + UPLOAD_INDEX_OBJECT]] as Uint16Array, c[u + UPLOAD_INDEX_OFFSET], c[u + UPLOAD_INDEX_COUNT]);
				break;
			}
		}
	}

	/** Respecifies storage, as earlier plans' draws may still sample it. */
	private uploadData (id: number, arena: Float32Array, size: number) {
		const texture = this.object(id) as GLTexture;
		const rows = this.resources.height(id), floats = rows * DATA_WIDTH * 4, slot = id & ID_MASK;
		let pixels: Float32Array;
		if (arena.length >= floats)
			pixels = arena.subarray(0, floats); // The rows past size are unused.
		else {
			let buffer = this.dataBuffer;
			if (buffer.length < floats) this.dataBuffer = buffer = new Float32Array(floats);
			buffer.set(arena.subarray(0, size));
			pixels = buffer.subarray(0, floats);
		}
		const gl = this.context.gl;
		gl.activeTexture(GL_TEXTURE0);
		texture.bind();
		this.unbound(); // Rebound unit 0.
		this.context.beginUpload();
		gl.texImage2D(GL_TEXTURE_2D, 0, DataTextureData.format(this.context), DATA_WIDTH, rows, 0, GL_RGBA, GL_FLOAT, pixels);
		this.context.endUpload();
		this.dataRows[slot] = rows;
	}

	/** Returns the resource's object, creating it from the table. */
	object (id: number): ResourceObject {
		const slot = id & ID_MASK;
		if (slot >= this.objects.length) {
			const size = Math.max(slot + 1, this.objects.length << 1);
			const objects = this.objects;
			while (objects.length < size)
				objects.push(null);
			const generations = new Int32Array(size), rows = new Int32Array(size);
			generations.set(this.generations);
			rows.set(this.dataRows);
			this.generations = generations;
			this.dataRows = rows;
		}
		let object = this.objects[slot];
		if (object === null) {
			const resources = this.resources;
			this.objects[slot] = object = this.create(resources.kind(id), resources.width(id), resources.height(id), resources.flags(id));
			this.unbound(); // Creation binds.
			this.generations[slot] = resources.generation(id);
			this.dataRows[slot] = INITIAL_ROWS;
		}
		return object;
	}

	release (id: number) {
		const slot = id & ID_MASK;
		const object = slot < this.objects.length ? this.objects[slot] : null;
		if (object === null) return;
		this.disposeObject(object);
		this.objects[slot] = null;
	}

	texture (binding: number): GLTexture {
		const index = RenderCommands.objectBinding(binding);
		if (index !== -1) {
			const texture = this.commands.objects[index] as GLTexture | null | undefined;
			if (texture == null) throw new Error("A region's texture is not loaded: load its atlas page before drawing.");
			return texture;
		}
		const object = this.object(binding);
		return object instanceof FrameBuffer ? object.getColorBufferTexture() : object as GLTexture;
	}

	private create (kind: number, width: number, height: number, flags: number): ResourceObject {
		switch (kind) {
			case DATA:
				return new GLTexture(this.context, new DataTextureData()); // Nearest, clamped to edge.
			case MESH:
				return WebGLExecutor.createMesh(this.context, width);
			case POLYGON_MESH:
				return new Mesh(this.context, false, width, height, new VertexAttribute("a_position", 2));
			case COVERAGE:
				return WebGLExecutor.target(this.createCoverage(width, height, (flags & LINEAR) !== 0), flags);
			default:
				return WebGLExecutor.target(this.createColor(width, height), flags);
		}
	}

	private disposeObject (object: ResourceObject) {
		object.dispose();
	}

	abandon (batch: SpineBatch) {
		if (this.openTarget !== -1) {
			const target = this.openTarget;
			this.openTarget = -1;
			const c = this.commands.commands;
			const p = this.openPass + PASS_REGION;
			this.endTarget(target, c[p], c[p + 1], c[p + 2], c[p + 3]);
		}
		this.run = RUN_NONE;
		this.runMesh = null;
		this.runShader = null;
		this.runClip = false;
		this.coverage = false;
		this.cullOff = false;
		if (this.projected) {
			batch.getShader().bind(); // A run's program may be bound.
			this.restoreProjection(batch);
		}
		this.finish(batch);
		const gl = this.context.gl;
		for (let unit = UNIT_CLIP; unit <= UNIT_FEATHER; unit++) {
			gl.activeTexture(GL_TEXTURE0 + unit);
			gl.bindTexture(GL_TEXTURE_2D, null);
		}
		gl.activeTexture(GL_TEXTURE0);
		gl.bindBuffer(GL_ARRAY_BUFFER, null);
		gl.bindBuffer(GL_ELEMENT_ARRAY_BUFFER, null);
	}

	private blendEquation (batch: SpineBatch, equation: number, preblend: number, blendAmount: number) {
		this.setPreblend(batch, preblend, blendAmount);
		const glState = this.glState;
		if (glState.equationRgb === equation && glState.equationAlpha === GL_FUNC_ADD) return;
		batch.flush();
		glState.blendEquation(equation, GL_FUNC_ADD);
	}

	private resetBlendEquation (batch: SpineBatch) {
		this.blendEquation(batch, GL_FUNC_ADD, 0, 0);
	}

	restoreHostEquation (batch: SpineBatch) {
		this.setPreblend(batch, 0, 0);
		const glState = this.glState;
		if (glState.equationRgb === glState.baseEquationRgb && glState.equationAlpha === glState.baseEquationAlpha) return;
		batch.flush();
		glState.blendEquation(glState.baseEquationRgb, glState.baseEquationAlpha);
	}

	/** Sets the batch's preblend.
	 * @param blendAmount A special blend mode's. */
	private setPreblend (batch: SpineBatch, preblend: number, blendAmount: number) {
		if (preblend === this.preblend && blendAmount === this.blendAmount) return;
		this.preblend = preblend;
		this.blendAmount = blendAmount;
		batch.setPreblend(preblend, blendAmount);
		if (this.groupClip === NONE) this.unclippedShader(batch);
	}

	private unclippedShader (batch: SpineBatch) {
		// biome-ignore lint/style/noNonNullAssertion: set while drawing
		let shader = this.hostShader!;
		if (this.preblend !== 0 && shader.fetchUniformLocation("u_flags", false) === null) shader = this.programs.raster();
		batch.setShader(shader);
	}

	private setGroupClip (batch: SpineBatch, clip: number, values: Float32Array, u: number) {
		const map = this.groupClipMap;
		if (clip === this.groupClip && map[0] === values[u + UNIFORM_CLIP_MAP] && map[1] === values[u + UNIFORM_CLIP_MAP + 1]
			&& map[2] === values[u + UNIFORM_CLIP_MAP + 2] && map[3] === values[u + UNIFORM_CLIP_MAP + 3]
			&& map[4] === values[u + UNIFORM_VIEWPORT] && map[5] === values[u + UNIFORM_VIEWPORT + 1]
			&& map[6] === values[u + UNIFORM_VIEWPORT + 2] && map[7] === values[u + UNIFORM_VIEWPORT + 3]) return;
		batch.flush();
		this.groupClip = clip;
		map.set(values.subarray(u + UNIFORM_CLIP_MAP, u + UNIFORM_CLIP_MAP + 4), 0);
		map.set(values.subarray(u + UNIFORM_VIEWPORT, u + UNIFORM_VIEWPORT + 4), 4);
		this.rasterClip(batch, this.texture(clip), values, u);
	}

	clearGroupClip (batch: SpineBatch) {
		if (this.groupClip === NONE) return;
		batch.flush();
		this.groupClip = NONE;
		this.clearRasterClip(batch);
	}

	unbindClip () {
		const gl = this.context.gl;
		gl.activeTexture(GL_TEXTURE0 + UNIT_CLIP);
		gl.bindTexture(GL_TEXTURE_2D, null);
		gl.activeTexture(GL_TEXTURE0);
	}

	private bindClip (shader: Shader, clip: GLTexture | null) {
		if (clip === null) {
			if (this.white === null) this.white = WebGLShaders.solidTexture(this.context, Color.WHITE);
			clip = this.white;
		}
		clip.bind(UNIT_CLIP);
		this.context.gl.activeTexture(GL_TEXTURE0);
		shader.setUniformi("u_clip", UNIT_CLIP);
	}

	bindBackdrop (shader: Shader, backdrop: GLTexture) {
		backdrop.bind(UNIT_PAINT);
		this.context.gl.activeTexture(GL_TEXTURE0);
		shader.setUniformi("u_paint", UNIT_PAINT);
	}

	setVectorShade (shade: string | null) {
		const shader = this.programs.vector(shade);
		this.vectorShader?.dispose();
		this.vectorShader = shader;
	}

	dispose () {
		const objects = this.objects;
		for (let i = 0; i < objects.length; i++) {
			const object = objects[i];
			if (object !== null) this.disposeObject(object);
			objects[i] = null;
		}
		this.vectorShader?.dispose();
		this.vectorShader = null;
		this.white?.dispose();
		this.zero?.dispose();
		this.white = null;
		this.zero = null;
		this.programs.dispose();
	}

	dataRowsOf (id: number): number {
		return this.dataRows[id & ID_MASK];
	}

	// Backend seams, inline or do not port:

	dummyTextures (): (GLTexture | null)[] {
		return [this.white, this.zero];
	}

	// Targets have no stencil attachment, so STENCIL_OFF needs no GL state.
	createCoverage (width: number, height: number, feather: boolean): FrameBuffer {
		if (!this.resources.r8Target()) return new FrameBuffer(this.context, width, height);
		return new FrameBuffer(this.context, width, height, WebGLCapabilities.r8Format(this.context), GL_RED, GL_UNSIGNED_BYTE);
	}

	createColor (width: number, height: number): FrameBuffer {
		return new FrameBuffer(this.context, width, height);
	}

	beginTarget (target: number) {
		this.glState.target((this.object(target) as FrameBuffer).getFramebufferHandle());
	}

	/** The region x, y, width, height is the pass region: the texels later passes sample. */
	endTarget (target: number, x: number, y: number, width: number, height: number) {
	}

	applyBlend (batch: SpineBatch, blend: number) {
		WebGLBlend.apply(batch, blend, true);
	}

	blendFunc (batch: SpineBatch, blend: number) {
		switch (blend) {
			case BLEND_COVERAGE:
			case BLEND_COMPOSITE:
				this.blendFuncSeparate(batch, GL_ONE, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
				break;
			case BLEND_COVERAGE_INVERSE:
				this.blendFuncSeparate(batch, GL_ZERO, GL_ONE_MINUS_SRC_ALPHA, GL_ZERO, GL_ONE_MINUS_SRC_ALPHA);
				break;
			case BLEND_MULTIPLY_DST:
				this.blendFuncSeparate(batch, GL_DST_COLOR, GL_ZERO, GL_DST_ALPHA, GL_ZERO);
				break;
			case BLEND_BACKDROP:
				this.blendFuncSeparate(batch, GL_ONE, GL_ONE_MINUS_SRC_ALPHA, GL_ZERO, GL_ONE);
				break;
			default:
				this.applyBlend(batch, blend);
		}
	}

	blendFuncSeparate (batch: SpineBatch, src: number, dst: number, srcAlpha: number, dstAlpha: number) {
		batch.setBlendFunctionSeparate(src, dst, srcAlpha, dstAlpha);
	}

	/** @param values The {@link RenderCommands.PROGRAM_COVERAGE} uniforms at u when enabled, else null. */
	coverageShader (batch: SpineBatch, enabled: boolean, values: Float32Array | null, u: number) {
		if (!enabled) {
			batch.setShader(this.hostShader);
			return;
		}
		const shader = this.programs.coverage();
		batch.setShader(shader);
		batch.flush();
		shader.bind(); // setShader may skip binding after vector execution.
		// biome-ignore-start lint/style/noNonNullAssertion: given when enabled
		shader.setUniform4f("u_clipMap", values![u + UNIFORM_CLIP_MAP], values![u + UNIFORM_CLIP_MAP + 1],
			values![u + UNIFORM_CLIP_MAP + 2], values![u + UNIFORM_CLIP_MAP + 3]);
		// biome-ignore-end lint/style/noNonNullAssertion: given when enabled
	}

	/** Applies raster clipping sampled at `window * clipMap.xy + clipMap.zw`. */
	rasterClip (batch: SpineBatch, clip: GLTexture, values: Float32Array, u: number) {
		let shader = this.groupClipShader;
		if (shader === null) shader = this.programs.groupClip();
		batch.setShader(shader);
		shader.bind(); // setShader may skip binding after vector execution.
		clip.bind(UNIT_CLIP);
		this.context.gl.activeTexture(GL_TEXTURE0);
		let location = shader.fetchUniformLocation("u_clip", false);
		if (location !== null) shader.setUniformi(location, UNIT_CLIP);
		location = shader.fetchUniformLocation("u_clipMap", false);
		if (location !== null) shader.setUniform4f(location, values[u + UNIFORM_CLIP_MAP], values[u + UNIFORM_CLIP_MAP + 1],
			values[u + UNIFORM_CLIP_MAP + 2], values[u + UNIFORM_CLIP_MAP + 3]);
		WebGLExecutor.viewport(shader, values, u);
	}

	clearRasterClip (batch: SpineBatch) {
		this.unclippedShader(batch);
		this.unbindClip();
	}

	/** Prepares a PMA composite, optionally sampling clip coverage at `uv * clipMap.xy + clipMap.zw`. The batch's preblend is the
	 * composite's `u_flags.y`. */
	beginComposite (batch: SpineBatch, clip: GLTexture | null, backdrop: GLTexture | null, values: Float32Array, u: number) {
		if (clip === null && backdrop === null) {
			// The RASTER program outputs the same. The batch's own default often avoids a program switch.
			batch.setShader(batch.isDefaultShaderOwned() && !this.programs.linear ? null : this.programs.raster());
			return;
		}
		const shader = this.programs.composite(backdrop !== null);
		batch.setShader(shader);
		this.bindClip(shader, clip);
		if (backdrop !== null) this.bindBackdrop(shader, backdrop);
		shader.setUniform4f("u_clipMap", values[u + UNIFORM_CLIP_MAP], values[u + UNIFORM_CLIP_MAP + 1],
			values[u + UNIFORM_CLIP_MAP + 2], values[u + UNIFORM_CLIP_MAP + 3]);
	}

	endComposite (batch: SpineBatch, clip: GLTexture | null, backdrop: GLTexture | null) {
		batch.setShader(this.hostShader);
		if (clip !== null || backdrop !== null) this.unbindClip();
		if (backdrop !== null) {
			const gl = this.context.gl;
			gl.activeTexture(GL_TEXTURE0 + UNIT_PAINT);
			gl.bindTexture(GL_TEXTURE_2D, null);
			gl.activeTexture(GL_TEXTURE0);
		}
	}

	/** Submits RASTER geometry: positions and UVs as float pairs, indices from the first vertex, colors `0xRRGGBBAA`. */
	drawRaster (batch: SpineBatch, texture: GLTexture, positions: ArrayLike<number>, positionOffset: number, uvs: ArrayLike<number>,
		uvOffset: number, indices: ArrayLike<number>, indexOffset: number, indexCount: number, vertexCount: number, light: number,
		dark: number) {
		batch.drawBlock(texture, positions, positionOffset, uvs, uvOffset, indices, indexOffset, indexCount, vertexCount, light, dark);
	}

	/** Submits a quad of x,y,light,dark,u,v vertices. */
	drawQuad (batch: SpineBatch, texture: GLTexture, vertices: Float32Array) {
		batch.drawPolygonTintBlack(texture, vertices, 0, 24, RegionAttachment.QUAD_TRIANGLES, 0, 6);
	}

	/** Packs a PMA color pair's light as NaN safe ABGR float. */
	packLight (colors: Float32Array, offset: number): number {
		return SpineBatch.abgrFloat(WebGLExecutor.rgba(colors, offset, colors[offset + 3]));
	}

	/** Packs a PMA color pair's dark (add) color as ABGR float, its alpha how additive the pair is. */
	packDark (colors: Float32Array, offset: number): number {
		return SpineBatch.abgrFloat(WebGLExecutor.rgba(colors, offset + 4, colors[offset + 7]));
	}

	/** Samples as the table specifies: clamped to edge, linear when {@link RenderResources.LINEAR}, else 1:1 with any filter. */
	static target (buffer: FrameBuffer, flags: number): FrameBuffer {
		const texture = buffer.getColorBufferTexture();
		texture.setWraps(TextureWrap.ClampToEdge, TextureWrap.ClampToEdge);
		if ((flags & LINEAR) !== 0) texture.setFilters(TextureFilter.Linear, TextureFilter.Linear);
		return buffer;
	}

	private static equal (values: Float32Array, offset: number, matrix: Float32Array): boolean {
		for (let i = 0; i < 16; i++)
			if (values[offset + i] !== matrix[i]) return false;
		return true;
	}

	private static createMesh (context: ManagedWebGLRenderingContext, slabs: number): Mesh {
		const mesh = new Mesh(context, false, slabs * 4, slabs * 6, //
			new VertexAttribute("a_position", 2), //
			new VertexAttribute("a_local", 2), //
			new VertexAttribute("a_slab", 1));
		const indices = new Uint16Array(slabs * 6);
		for (let i = 0, v = 0; i < indices.length; i += 6, v += 4) {
			indices[i] = v;
			indices[i + 1] = v + 1;
			indices[i + 2] = v + 2;
			indices[i + 3] = v + 2;
			indices[i + 4] = v + 3;
			indices[i + 5] = v;
		}
		mesh.setIndices(indices);
		return mesh;
	}

	private static rgba (colors: Float32Array, offset: number, alpha: number): number {
		return MathUtils.pack255(colors[offset]) << 24 | MathUtils.pack255(colors[offset + 1]) << 16
			| MathUtils.pack255(colors[offset + 2]) << 8 | MathUtils.pack255(alpha);
	}

	static viewport (shader: Shader, values: Float32Array, u: number) {
		const location = shader.fetchUniformLocation("u_viewport", false);
		if (location !== null) shader.setUniform4f(location, values[u + UNIFORM_VIEWPORT], values[u + UNIFORM_VIEWPORT + 1],
			values[u + UNIFORM_VIEWPORT + 2], values[u + UNIFORM_VIEWPORT + 3]);
	}
}

/** A data page's storage, 1 row until the first upload respecifies it. */
class DataTextureData implements TextureData {
	readonly width = DATA_WIDTH;
	readonly height = 1;

	upload (context: ManagedWebGLRenderingContext) {
		context.gl.texImage2D(GL_TEXTURE_2D, 0, DataTextureData.format(context), DATA_WIDTH, 1, 0, GL_RGBA, GL_FLOAT, null);
	}

	/** WebGL1 selects float textures by type, with an unsized internal format. */
	static format (context: ManagedWebGLRenderingContext): number {
		return context.gl2 ? GL_RGBA32F : GL_RGBA;
	}
}
