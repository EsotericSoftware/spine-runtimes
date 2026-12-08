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

import type { Disposable, Matrix4, Restorable } from "@esotericsoftware/spine-core";
import { ManagedWebGLRenderingContext } from "./WebGL.js";

/** A vertex and fragment shader program. Compiling doesn't throw: check {@link isCompiled} and
 * {@link getLog}. A lost context recompiles the program on restore. */
export class Shader implements Disposable, Restorable {
	/** When true, setting a uniform by name throws if the program doesn't have it. */
	static pedantic = true;

	readonly context: ManagedWebGLRenderingContext;
	readonly vertexShaderSource: string;
	readonly fragmentShaderSource: string;
	private vertexShader: WebGLShader | null = null;
	private fragmentShader: WebGLShader | null = null;
	private program: WebGLProgram | null = null;
	private compiled = false;
	private log = "";
	private readonly uniforms = new Map<string, WebGLUniformLocation | null>();
	private readonly attributes = new Map<string, number>();
	private readonly matrix = new Float32Array(16);

	constructor (context: ManagedWebGLRenderingContext | WebGLRenderingContext, vertexShader: string, fragmentShader: string) {
		this.context = context instanceof ManagedWebGLRenderingContext ? context : new ManagedWebGLRenderingContext(context);
		this.vertexShaderSource = vertexShader;
		this.fragmentShaderSource = fragmentShader;
		this.compile();
		this.context.addRestorable(this);
	}

	private compile () {
		const gl = this.context.gl;
		this.uniforms.clear();
		this.attributes.clear();
		this.log = "";
		this.compiled = false;
		this.vertexShader = this.loadShader(gl.VERTEX_SHADER, this.vertexShaderSource);
		this.fragmentShader = this.loadShader(gl.FRAGMENT_SHADER, this.fragmentShaderSource);
		if (!this.vertexShader || !this.fragmentShader) return;
		const program = gl.createProgram();
		if (!program) {
			this.log += "Couldn't create program.\n";
			return;
		}
		this.program = program;
		gl.attachShader(program, this.vertexShader);
		gl.attachShader(program, this.fragmentShader);
		gl.linkProgram(program);
		if (!gl.getProgramParameter(program, gl.LINK_STATUS)) {
			this.log += `Program: ${gl.getProgramInfoLog(program)}\n`;
			return;
		}
		this.compiled = true;
	}

	private loadShader (type: number, source: string): WebGLShader | null {
		const gl = this.context.gl;
		const shader = gl.createShader(type);
		if (!shader) {
			this.log += "Couldn't create shader.\n";
			return null;
		}
		gl.shaderSource(shader, source);
		gl.compileShader(shader);
		if (!gl.getShaderParameter(shader, gl.COMPILE_STATUS)) {
			this.log += `${type === gl.VERTEX_SHADER ? "Vertex" : "Fragment"} shader: ${gl.getShaderInfoLog(shader)}\n`;
			gl.deleteShader(shader);
			return null;
		}
		return shader;
	}

	/** True if the program compiled and linked, else see {@link getLog}. */
	isCompiled (): boolean {
		return this.compiled;
	}

	/** Returns the compile and link errors. */
	getLog (): string {
		return this.log;
	}

	getProgram (): WebGLProgram | null {
		return this.program;
	}

	restore () {
		this.program = null;
		this.vertexShader = null;
		this.fragmentShader = null;
		this.compile();
	}

	bind () {
		this.context.gl.useProgram(this.program);
	}

	/** Returns a uniform's location, or null if the program doesn't have it.
	 * @param pedantic If true, throws when the program doesn't have it. */
	fetchUniformLocation (name: string, pedantic: boolean): WebGLUniformLocation | null {
		const uniforms = this.uniforms;
		let location = uniforms.get(name);
		if (location === undefined) {
			location = this.program ? this.context.gl.getUniformLocation(this.program, name) : null;
			uniforms.set(name, location);
		}
		if (location === null && pedantic && !this.context.gl.isContextLost())
			throw new Error(`Uniform not found: ${name}`);
		return location;
	}

	hasUniform (name: string): boolean {
		return this.fetchUniformLocation(name, false) !== null;
	}

	/** Returns an attribute's location, or -1 if the program doesn't have it. */
	getAttributeLocation (name: string): number {
		const attributes = this.attributes;
		let location = attributes.get(name);
		if (location === undefined) {
			location = this.program ? this.context.gl.getAttribLocation(this.program, name) : -1;
			attributes.set(name, location);
		}
		return location;
	}

	hasAttribute (name: string): boolean {
		return this.getAttributeLocation(name) !== -1;
	}

	/** Sets an int or sampler uniform of the bound program.
	 * @param uniform A name, or a location from {@link fetchUniformLocation}. */
	setUniformi (uniform: string | WebGLUniformLocation | null, value: number) {
		this.context.gl.uniform1i(this.location(uniform), value);
	}

	setUniformf (uniform: string | WebGLUniformLocation | null, value: number) {
		this.context.gl.uniform1f(this.location(uniform), value);
	}

	setUniform2f (uniform: string | WebGLUniformLocation | null, value: number, value2: number) {
		this.context.gl.uniform2f(this.location(uniform), value, value2);
	}

	setUniform3f (uniform: string | WebGLUniformLocation | null, value: number, value2: number, value3: number) {
		this.context.gl.uniform3f(this.location(uniform), value, value2, value3);
	}

	setUniform4f (uniform: string | WebGLUniformLocation | null, value: number, value2: number, value3: number, value4: number) {
		this.context.gl.uniform4f(this.location(uniform), value, value2, value3, value4);
	}

	/** Sets a mat4 uniform of the bound program. */
	setUniformMatrix (uniform: string | WebGLUniformLocation | null, matrix: Matrix4) {
		this.context.gl.uniformMatrix4fv(this.location(uniform), false, matrix.values);
	}

	/** Sets a mat4 uniform of the bound program from 16 values. */
	setUniformMatrix4fv (uniform: string | WebGLUniformLocation | null, values: ArrayLike<number>, offset: number) {
		const matrix = this.matrix;
		for (let i = 0; i < 16; i++)
			matrix[i] = values[offset + i];
		this.context.gl.uniformMatrix4fv(this.location(uniform), false, matrix);
	}

	private location (uniform: string | WebGLUniformLocation | null): WebGLUniformLocation | null {
		return typeof uniform === "string" ? this.fetchUniformLocation(uniform, Shader.pedantic) : uniform;
	}

	dispose () {
		this.context.removeRestorable(this);
		const gl = this.context.gl;
		if (this.vertexShader) {
			gl.deleteShader(this.vertexShader);
			this.vertexShader = null;
		}
		if (this.fragmentShader) {
			gl.deleteShader(this.fragmentShader);
			this.fragmentShader = null;
		}
		if (this.program) {
			gl.deleteProgram(this.program);
			this.program = null;
		}
		this.compiled = false;
	}
}
