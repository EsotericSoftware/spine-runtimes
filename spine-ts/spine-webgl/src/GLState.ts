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
	GL_BLEND_EQUATION_ALPHA, GL_BLEND_EQUATION_RGB, GL_COLOR_CLEAR_VALUE, GL_CULL_FACE, GL_FRAMEBUFFER, GL_FRAMEBUFFER_BINDING,
	GL_FUNC_ADD, GL_SCISSOR_BOX, GL_SCISSOR_TEST, GL_VIEWPORT
} from "./GL.js";
import type { ManagedWebGLRenderingContext } from "./WebGL.js";

/** Tracks the host framebuffer, viewport, scissor, clear color, blend equation, and face culling, which the renderer changes and
 * restores. See {@link SkeletonRenderer.getGLState}.
 *
 * Undeclared state is queried from GL at most once per recording, only when rendering needs it. A query waits for the GPU
 * process to catch up, so a host that tracks this state should declare it. Declarations are the host state restored after
 * renderer work, take effect immediately, remain until undeclared, and must be kept current by the host. An undeclared blend
 * equation is assumed to be `FUNC_ADD`. */
export class GLState {
	/** Diagnostic build switch that throws when declared state doesn't match GL. */
	static readonly DEBUG_GLSTATE = false;

	/** Texture units of the renderer's samplers. Units 1-3 are left to batch shaders. Raster and vector clips share a unit. */
	static readonly UNIT_DATA = 0;
	static readonly UNIT_CLIP = 4;
	static readonly UNIT_PAINT = 5;
	static readonly UNIT_FEATHER = 6;

	/** @internal */
	static readonly TARGET = 1;
	/** @internal */
	static readonly VIEWPORT = 2;
	/** @internal */
	static readonly SCISSOR = 4;
	/** @internal */
	static readonly CLEAR_COLOR = 8;
	/** @internal */
	static readonly BLEND_EQUATION = 16;
	/** @internal */
	static readonly CULL_FACE = 32;

	private readonly context: ManagedWebGLRenderingContext;
	private declared = 0;
	private known = 0;

	private baseTarget: WebGLFramebuffer | null = null;
	/** @internal */
	baseViewportX = 0;
	/** @internal */
	baseViewportY = 0;
	/** @internal */
	baseViewportWidth = 0;
	/** @internal */
	baseViewportHeight = 0;
	/** @internal */
	baseScissor = false;
	/** @internal */
	baseScissorX = 0;
	/** @internal */
	baseScissorY = 0;
	/** @internal */
	baseScissorWidth = 0;
	/** @internal */
	baseScissorHeight = 0;
	private baseClearR = 0;
	private baseClearG = 0;
	private baseClearB = 0;
	private baseClearA = 0;
	/** @internal */
	baseEquationRgb = GL_FUNC_ADD;
	/** @internal */
	baseEquationAlpha = GL_FUNC_ADD;
	private baseCull = false;

	private targetHandle: WebGLFramebuffer | null = null;
	/** @internal */
	viewportX = 0;
	/** @internal */
	viewportY = 0;
	/** @internal */
	viewportWidth = 0;
	/** @internal */
	viewportHeight = 0;
	/** @internal */
	scissor = false;
	/** @internal */
	scissorX = 0;
	/** @internal */
	scissorY = 0;
	/** @internal */
	scissorWidth = 0;
	/** @internal */
	scissorHeight = 0;
	/** @internal */
	clearR = 0;
	/** @internal */
	clearG = 0;
	/** @internal */
	clearB = 0;
	/** @internal */
	clearA = 0;
	/** @internal */
	equationRgb = GL_FUNC_ADD;
	/** @internal */
	equationAlpha = GL_FUNC_ADD;
	private cull = false;
	private readonly clearCheck = new Float32Array(4);

	/** @internal */
	constructor (context: ManagedWebGLRenderingContext) {
		this.context = context;
	}

	/** @param framebuffer Null for the default framebuffer. */
	declareTarget (framebuffer: WebGLFramebuffer | null) {
		this.declared |= GLState.TARGET;
		this.baseTarget = framebuffer;
		this.targetHandle = framebuffer;
	}

	declareViewport (x: number, y: number, width: number, height: number) {
		this.declared |= GLState.VIEWPORT;
		this.baseViewportX = x;
		this.baseViewportY = y;
		this.baseViewportWidth = width;
		this.baseViewportHeight = height;
		this.viewportX = x;
		this.viewportY = y;
		this.viewportWidth = width;
		this.viewportHeight = height;
	}

	/** Declares the current host scissor test and box, including when disabled. */
	declareScissor (enabled: boolean, x: number, y: number, width: number, height: number) {
		this.declared |= GLState.SCISSOR;
		this.baseScissor = enabled;
		this.baseScissorX = x;
		this.baseScissorY = y;
		this.baseScissorWidth = width;
		this.baseScissorHeight = height;
		this.scissor = enabled;
		this.scissorX = x;
		this.scissorY = y;
		this.scissorWidth = width;
		this.scissorHeight = height;
	}

	declareClearColor (r: number, g: number, b: number, a: number) {
		this.declared |= GLState.CLEAR_COLOR;
		this.baseClearR = r;
		this.baseClearG = g;
		this.baseClearB = b;
		this.baseClearA = a;
		this.clearR = r;
		this.clearG = g;
		this.clearB = b;
		this.clearA = a;
	}

	declareBlendEquation (rgb: number, alpha: number) {
		this.declared |= GLState.BLEND_EQUATION;
		this.baseEquationRgb = rgb;
		this.baseEquationAlpha = alpha;
		this.equationRgb = rgb;
		this.equationAlpha = alpha;
	}

	declareCullFace (enabled: boolean) {
		this.declared |= GLState.CULL_FACE;
		this.baseCull = enabled;
		this.cull = enabled;
	}

	/** Resumes framebuffer queries at the next recording. */
	undeclareTarget () {
		this.declared &= ~GLState.TARGET;
	}

	/** Resumes viewport queries at the next recording. */
	undeclareViewport () {
		this.declared &= ~GLState.VIEWPORT;
	}

	/** Resumes scissor queries at the next recording. */
	undeclareScissor () {
		this.declared &= ~GLState.SCISSOR;
	}

	/** Resumes clear color queries at the next recording. */
	undeclareClearColor () {
		this.declared &= ~GLState.CLEAR_COLOR;
	}

	/** Resumes assuming `FUNC_ADD` at the next recording. */
	undeclareBlendEquation () {
		this.declared &= ~GLState.BLEND_EQUATION;
	}

	/** Resumes face culling queries at the next recording. */
	undeclareCullFace () {
		this.declared &= ~GLState.CULL_FACE;
	}

	/** Resumes queries for all components at the next recording. */
	undeclareAll () {
		this.declared = 0;
	}

	/** @internal */
	beginBuild () {
		this.known = this.declared;
		if ((this.declared & GLState.BLEND_EQUATION) === 0) {
			this.baseEquationRgb = this.equationRgb = GL_FUNC_ADD;
			this.baseEquationAlpha = this.equationAlpha = GL_FUNC_ADD;
		}
		if (GLState.DEBUG_GLSTATE) this.verify();
	}

	/** @internal */
	ensure (components: number) {
		const missing = components & ~this.known;
		if (missing === 0) return;
		this.known |= missing;
		for (let component = GLState.TARGET; component <= GLState.CULL_FACE; component <<= 1)
			if ((missing & component) !== 0) this.query(component);
		if (GLState.DEBUG_GLSTATE) this.verify();
	}

	/** @internal */
	query (component: number) {
		const gl = this.context.gl;
		if (gl.isContextLost()) return; // Queries return null and drawing does nothing until the context is restored.
		switch (component) {
			case GLState.TARGET:
				this.baseTarget = this.targetHandle = gl.getParameter(GL_FRAMEBUFFER_BINDING);
				break;
			case GLState.VIEWPORT: {
				const box: Int32Array = gl.getParameter(GL_VIEWPORT);
				this.baseViewportX = this.viewportX = box[0];
				this.baseViewportY = this.viewportY = box[1];
				this.baseViewportWidth = this.viewportWidth = box[2];
				this.baseViewportHeight = this.viewportHeight = box[3];
				break;
			}
			case GLState.SCISSOR: {
				this.baseScissor = this.scissor = gl.isEnabled(GL_SCISSOR_TEST);
				const box: Int32Array = gl.getParameter(GL_SCISSOR_BOX); // Even when disabled, producer clears change the box.
				this.baseScissorX = this.scissorX = box[0];
				this.baseScissorY = this.scissorY = box[1];
				this.baseScissorWidth = this.scissorWidth = box[2];
				this.baseScissorHeight = this.scissorHeight = box[3];
				break;
			}
			case GLState.CLEAR_COLOR: {
				const color: Float32Array = gl.getParameter(GL_COLOR_CLEAR_VALUE);
				this.baseClearR = this.clearR = color[0];
				this.baseClearG = this.clearG = color[1];
				this.baseClearB = this.clearB = color[2];
				this.baseClearA = this.clearA = color[3];
				break;
			}
			case GLState.CULL_FACE:
				this.baseCull = this.cull = gl.isEnabled(GL_CULL_FACE);
				break;
		}
	}

	/** @internal */
	restore () {
		this.target(this.baseTarget);
		this.restoreView();
	}

	/** @internal */
	abandon () {
		const known = this.known;
		if ((known & GLState.TARGET) !== 0) this.target(this.baseTarget);
		if ((known & GLState.VIEWPORT) !== 0)
			this.viewport(this.baseViewportX, this.baseViewportY, this.baseViewportWidth, this.baseViewportHeight);
		if ((known & GLState.SCISSOR) !== 0) {
			this.scissorBox(this.baseScissorX, this.baseScissorY, this.baseScissorWidth, this.baseScissorHeight);
			this.scissorTest(this.baseScissor);
		}
		if ((known & GLState.CLEAR_COLOR) !== 0) this.clearColor(this.baseClearR, this.baseClearG, this.baseClearB, this.baseClearA);
		if ((known & GLState.CULL_FACE) !== 0) this.cullFace(this.baseCull);
		this.blendEquation(this.baseEquationRgb, this.baseEquationAlpha);
	}

	/** @internal */
	restoreView () {
		this.viewport(this.baseViewportX, this.baseViewportY, this.baseViewportWidth, this.baseViewportHeight);
		this.restoreScissor();
		this.clearColor(this.baseClearR, this.baseClearG, this.baseClearB, this.baseClearA);
	}

	/** @internal */
	restoreScissor () {
		this.scissorBox(this.baseScissorX, this.baseScissorY, this.baseScissorWidth, this.baseScissorHeight);
		this.scissorTest(this.baseScissor);
	}

	/** True when the scissor differs from the host's.
	 * @internal */
	scissorChanged (): boolean {
		return this.scissor !== this.baseScissor || this.scissorX !== this.baseScissorX || this.scissorY !== this.baseScissorY
			|| this.scissorWidth !== this.baseScissorWidth || this.scissorHeight !== this.baseScissorHeight;
	}

	/** @internal */
	target (framebuffer: WebGLFramebuffer | null) {
		this.targetHandle = framebuffer;
		this.context.gl.bindFramebuffer(GL_FRAMEBUFFER, framebuffer);
	}

	/** @internal */
	viewport (x: number, y: number, width: number, height: number) {
		this.viewportX = x;
		this.viewportY = y;
		this.viewportWidth = width;
		this.viewportHeight = height;
		this.context.gl.viewport(x, y, width, height);
	}

	/** @internal */
	scissorTest (enabled: boolean) {
		this.scissor = enabled;
		if (enabled)
			this.context.gl.enable(GL_SCISSOR_TEST);
		else
			this.context.gl.disable(GL_SCISSOR_TEST);
	}

	/** @internal */
	scissorBox (x: number, y: number, width: number, height: number) {
		this.scissorX = x;
		this.scissorY = y;
		this.scissorWidth = width;
		this.scissorHeight = height;
		this.context.gl.scissor(x, y, width, height);
	}

	/** @internal */
	blendEquation (rgb: number, alpha: number) {
		if (this.equationRgb === rgb && this.equationAlpha === alpha) return;
		this.equationRgb = rgb;
		this.equationAlpha = alpha;
		this.context.gl.blendEquationSeparate(rgb, alpha);
	}

	/** @internal */
	cullFace (enabled: boolean) {
		this.ensure(GLState.CULL_FACE);
		if (this.cull === enabled) return;
		this.cull = enabled;
		if (enabled)
			this.context.gl.enable(GL_CULL_FACE);
		else
			this.context.gl.disable(GL_CULL_FACE);
	}

	/** @internal */
	restoreCullFace () {
		this.cullFace(this.baseCull);
	}

	/** @internal */
	clearColor (r: number, g: number, b: number, a: number) {
		this.clearR = r;
		this.clearG = g;
		this.clearB = b;
		this.clearA = a;
		this.context.gl.clearColor(r, g, b, a);
	}

	private verify () {
		const gl = this.context.gl;
		const declared = this.declared;
		const equationRgb: number = gl.getParameter(GL_BLEND_EQUATION_RGB), equationAlpha: number = gl.getParameter(GL_BLEND_EQUATION_ALPHA);
		if (equationRgb !== this.equationRgb || equationAlpha !== this.equationAlpha) {
			const detail = `${this.equationRgb},${this.equationAlpha} != ${equationRgb},${equationAlpha}`;
			if ((declared & GLState.BLEND_EQUATION) !== 0) throw GLState.stale("blend equation", detail);
			throw new Error(`Assumed GL state does not match actual blend equation: ${detail}`);
		}

		if ((declared & GLState.CULL_FACE) !== 0 && gl.isEnabled(GL_CULL_FACE) !== this.cull)
			throw GLState.stale("cull face", `${this.cull} != ${!this.cull}`);

		if ((declared & GLState.TARGET) !== 0) {
			const target = gl.getParameter(GL_FRAMEBUFFER_BINDING);
			if (target !== this.targetHandle) throw GLState.stale("target", `${this.targetHandle} != ${target}`);
		}

		if ((declared & GLState.VIEWPORT) !== 0) {
			const box: Int32Array = gl.getParameter(GL_VIEWPORT);
			if (box[0] !== this.viewportX || box[1] !== this.viewportY || box[2] !== this.viewportWidth || box[3] !== this.viewportHeight)
				throw GLState.stale("viewport", `${this.viewportX},${this.viewportY},${this.viewportWidth},${this.viewportHeight} != ${box.join(",")}`);
		}

		if ((declared & GLState.SCISSOR) !== 0) {
			const enabled = gl.isEnabled(GL_SCISSOR_TEST);
			const box: Int32Array = gl.getParameter(GL_SCISSOR_BOX);
			if (enabled !== this.scissor || box[0] !== this.scissorX || box[1] !== this.scissorY || box[2] !== this.scissorWidth
				|| box[3] !== this.scissorHeight)
				throw GLState.stale("scissor", `${this.scissor} ${this.scissorX},${this.scissorY},${this.scissorWidth},${this.scissorHeight} != ${enabled} ${box.join(",")}`);
		}

		if ((declared & GLState.CLEAR_COLOR) !== 0) {
			const color: Float32Array = gl.getParameter(GL_COLOR_CLEAR_VALUE);
			const expected = this.clearCheck; // GL stores the clear color as floats.
			expected[0] = this.clearR;
			expected[1] = this.clearG;
			expected[2] = this.clearB;
			expected[3] = this.clearA;
			if (color[0] !== expected[0] || color[1] !== expected[1] || color[2] !== expected[2] || color[3] !== expected[3])
				throw GLState.stale("clear color", `${this.clearR},${this.clearG},${this.clearB},${this.clearA} != ${color.join(",")}`);
		}
	}

	private static stale (component: string, detail: string): Error {
		return new Error(`Declared GL state does not match actual ${component}: ${detail}`);
	}
}
