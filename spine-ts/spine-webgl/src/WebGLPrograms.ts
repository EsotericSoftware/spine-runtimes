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

import { RenderSettings } from "@esotericsoftware/spine-core";
import type { Shader } from "./Shader.js";
import type { ManagedWebGLRenderingContext } from "./WebGL.js";
import { WebGLShaders } from "./WebGLShaders.js";

const SHADER_COMPOSITE = 0, SHADER_COMPOSITE_SCREEN = 1, SHADER_GROUP_CLIP = 2, SHADER_RASTER = 3, SHADER_POLYGON = 4,
	SHADER_POLYGON_GROUP_CLIP = 5, SHADER_COVERAGE = 6, SHADER_COMPOSITE_BACKDROP = 7, SHADER_COMPOSITE_SCREEN_BACKDROP = 8,
	SHADERS = 9;
const NAMES = ["u_projection", "u_data", "u_paint", "u_clip", "u_feather", "u_viewport", "u_clipMap", "u_textureMap", "u_flags"];

/** The renderer's programs, compiled at first use, and the bound program's uniforms, set only when changed.
 * @internal */
export class WebGLPrograms {
	static readonly LOCATION_PROJECTION = 0;
	static readonly LOCATION_DATA = 1;
	static readonly LOCATION_PAINT = 2;
	static readonly LOCATION_CLIP = 3;
	static readonly LOCATION_FEATHER = 4;
	static readonly LOCATION_VIEWPORT = 5;
	static readonly LOCATION_CLIP_MAP = 6;
	static readonly LOCATION_TEXTURE_MAP = 7;
	static readonly LOCATION_FLAGS = 8;
	private static readonly VEC4 = WebGLPrograms.LOCATION_VIEWPORT;
	private static readonly PROJECTION = WebGLPrograms.VEC4 + 16;
	static readonly BATCH_DEFINES = "#define a_light a_color\n#define a_textureCoords a_texCoord0\n"
		+ "#define u_projection u_projTrans\n#define ALPHA_254\n";

	readonly context: ManagedWebGLRenderingContext;
	bitops = false;
	/** Compiles the `LINEAR_COLOR` variants. */
	linear = false;
	private readonly programs: (Shader | null)[] = new Array(SHADERS).fill(null);

	private bound: Shader | null = null;
	private boundProgram: WebGLProgram | null = null;
	private readonly locations: (WebGLUniformLocation | null)[] = new Array(NAMES.length).fill(null);
	private readonly values = new Float64Array(WebGLPrograms.PROJECTION + 16); // Doubles: callers' values compare exactly.

	constructor (context: ManagedWebGLRenderingContext) {
		this.context = context;
	}

	/** @param backdrop The `BACKDROP` variant, else `PREBLEND`, which also draws composites without a preblend. */
	composite (backdrop: boolean): Shader {
		const index = backdrop ? SHADER_COMPOSITE_BACKDROP : SHADER_COMPOSITE;
		const shader = this.programs[index];
		if (shader) return shader;
		return this.programs[index] = WebGLShaders.program(this.context, "composite", "raster.vert", "composite.frag",
			WebGLPrograms.BATCH_DEFINES + (backdrop ? "#define BACKDROP\n" : "#define PREBLEND\n") + this.linearDefine());
	}

	compositeScreen (backdrop: boolean): Shader {
		const index = backdrop ? SHADER_COMPOSITE_SCREEN_BACKDROP : SHADER_COMPOSITE_SCREEN;
		const shader = this.programs[index];
		if (shader) return shader;
		return this.programs[index] = WebGLShaders.program(this.context, "screen composite", "raster.vert", "composite.frag",
			`${WebGLPrograms.BATCH_DEFINES}#define WINDOW\n#define SCREEN\n${backdrop ? "#define BACKDROP\n" : "#define PREBLEND\n"}${this.linearDefine()}`);
	}

	groupClip (): Shader {
		const shader = this.programs[SHADER_GROUP_CLIP];
		if (shader) return shader;
		return this.programs[SHADER_GROUP_CLIP] = WebGLShaders.program(this.context, "group clip", "raster.vert", "raster.frag",
			`${WebGLPrograms.BATCH_DEFINES}#define WINDOW\n#define GROUP_CLIP\n#define PREBLEND\n${this.linearDefine()}`);
	}

	coverage (): Shader {
		const shader = this.programs[SHADER_COVERAGE];
		if (shader) return shader;
		return this.programs[SHADER_COVERAGE] = WebGLShaders.program(this.context, "coverage", "raster.vert", "coverage.frag",
			WebGLPrograms.BATCH_DEFINES + this.linearDefine());
	}

	/** The batch default's program, owned by the renderer: unclipped composites, nested multiplies, and darken, lighten, linear
	 * burn, and multiply2 draws when the host shader lacks `u_flags`. */
	raster (): Shader {
		const shader = this.programs[SHADER_RASTER];
		if (shader) return shader;
		return this.programs[SHADER_RASTER] = WebGLShaders.program(this.context, "raster", "raster.vert", "raster.frag",
			`${WebGLPrograms.BATCH_DEFINES}#define PREBLEND\n${this.linearDefine()}`);
	}

	polygon (groupClip: boolean): Shader {
		if (!this.programs[SHADER_POLYGON]) {
			this.programs[SHADER_POLYGON] = WebGLShaders.program(this.context, "polygon clip", "polygon.vert", "polygon.frag", "");
			this.programs[SHADER_POLYGON_GROUP_CLIP] = WebGLShaders.program(this.context, "polygon group clip", "polygon.vert",
				"polygon.frag", "#define GROUP_CLIP\n");
		}
		// biome-ignore lint/style/noNonNullAssertion: created above
		return this.programs[groupClip ? SHADER_POLYGON_GROUP_CLIP : SHADER_POLYGON]!;
	}

	/** @param shade GLSL defining vector.frag's `shade`, or null. */
	vector (shade: string | null): Shader {
		const vertex = WebGLShaders.shaderSource("vector.vert");
		let fragment = WebGLShaders.shaderSource("vector.frag"), defines = WebGLPrograms.qualityDefines() + this.linearDefine();
		if (shade !== null) {
			defines += "#define SHADE\n";
			fragment += `\n${shade}`;
		}
		this.bitops = true;
		let shader: Shader | null = null;
		if (this.context.gl2) { // WebGL1 has no GLSL ES 3.00.
			shader = WebGLShaders.shaderProgram(this.context, "300 es", `#define BITOPS\n${defines}`, vertex, fragment);
			// While the context is lost it compiles when the context is restored, as WebGL2 has GLSL ES 3.00.
			if (!this.context.gl.isContextLost()) shader = WebGLPrograms.compiled(shader);
		}
		if (!shader) { // WebGL1.
			this.bitops = false;
			shader = WebGLShaders.shaderProgram(this.context, "", defines, vertex, fragment);
			if (!shader.isCompiled() && !this.context.gl.isContextLost()) {
				const log = shader.getLog();
				shader.dispose();
				throw new Error(`Error compiling vector shader: ${log}`);
			}
		}
		return shader;
	}

	private linearDefine (): string {
		return this.linear ? "#define LINEAR_COLOR\n" : "";
	}

	bind (shader: Shader) {
		shader.bind();
		// A restored context recompiles the same shader, whose new program needs new locations.
		if (shader === this.bound && shader.getProgram() === this.boundProgram) return;
		this.bound = shader;
		this.boundProgram = shader.getProgram();
		for (let i = 0; i < NAMES.length; i++)
			this.locations[i] = shader.fetchUniformLocation(NAMES[i], false);
		this.invalidate();
	}

	/** Called each frame: a lost context recompiles programs with default values. */
	invalidate () {
		this.values.fill(NaN); // NaN equals nothing.
	}

	seti (uniform: number, value: number) {
		if (this.values[uniform] === value) return;
		this.values[uniform] = value;
		// biome-ignore lint/style/noNonNullAssertion: set by bind
		this.bound!.setUniformi(this.locations[uniform], value);
	}

	vec4 (uniform: number, x: number, y: number, z: number, w: number) {
		const values = this.values;
		const i = WebGLPrograms.VEC4 + ((uniform - WebGLPrograms.VEC4) << 2);
		if (values[i] === x && values[i + 1] === y && values[i + 2] === z && values[i + 3] === w) return;
		values[i] = x;
		values[i + 1] = y;
		values[i + 2] = z;
		values[i + 3] = w;
		// biome-ignore lint/style/noNonNullAssertion: set by bind
		this.bound!.setUniform4f(this.locations[uniform], x, y, z, w);
	}

	vec4From (uniform: number, source: Float32Array, offset: number) {
		this.vec4(uniform, source[offset], source[offset + 1], source[offset + 2], source[offset + 3]);
	}

	projection (source: Float32Array, offset: number) {
		const values = this.values;
		for (let i = 0, v = WebGLPrograms.PROJECTION; i < 16; i++, v++) {
			if (values[v] !== source[offset + i]) {
				values.set(source.subarray(offset, offset + 16), WebGLPrograms.PROJECTION);
				// biome-ignore lint/style/noNonNullAssertion: set by bind
				this.bound!.setUniformMatrix4fv(this.locations[WebGLPrograms.LOCATION_PROJECTION], source, offset);
				return;
			}
		}
	}

	dispose () {
		const programs = this.programs;
		for (let i = 0; i < programs.length; i++) {
			programs[i]?.dispose();
			programs[i] = null;
		}
		this.bound = null;
	}

	private static qualityDefines (): string {
		let featherFixed = false;
		let featherMin = 2, featherMax = 3;
		switch (RenderSettings.VECTOR_FEATHER_QUALITY as number) {
			case 0:
				featherFixed = true;
				featherMin = featherMax = 1;
				break;
			case 1:
				featherMin = 1;
				featherMax = 2;
				break;
			case 2:
				featherFixed = true;
				featherMax = 2;
				break;
			case 4:
				featherFixed = true;
				featherMin = 3;
				break;
			case 5:
				featherMax = 4;
				break;
			case 6:
				featherFixed = true;
				featherMin = featherMax = 4;
				break;
		}
		return `#define VECTOR_AA ${RenderSettings.VECTOR_AA}\n`
			+ `#define VECTOR_ALPHA_DITHER ${RenderSettings.VECTOR_ALPHA_DITHER}\n`
			+ `#define VECTOR_COLOR_DITHER ${RenderSettings.VECTOR_COLOR_DITHER}\n`
			+ `#define VECTOR_FEATHER_FIXED ${featherFixed}\n`
			+ `#define VECTOR_FEATHER_MIN ${featherMin}\n`
			+ `#define VECTOR_FEATHER_MAX ${featherMax}\n`;
	}

	private static compiled (shader: Shader): Shader | null {
		if (shader.isCompiled()) return shader;
		shader.dispose();
		return null;
	}
}
