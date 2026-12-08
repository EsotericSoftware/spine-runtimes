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

import { Capabilities } from "@esotericsoftware/spine-core";
import { FrameBuffer } from "./FrameBuffer.js";
import {
	GL_FLOAT, GL_FRAMEBUFFER, GL_FRAMEBUFFER_BINDING, GL_MAX_TEXTURE_IMAGE_UNITS, GL_MAX_TEXTURE_SIZE, GL_NO_ERROR, GL_R8, GL_RED,
	GL_RENDERBUFFER, GL_RENDERBUFFER_BINDING, GL_RGBA, GL_TEXTURE_2D, GL_TEXTURE_BINDING_2D, GL_UNSIGNED_BYTE
} from "./GL.js";
import type { ManagedWebGLRenderingContext } from "./WebGL.js";

const instances = new WeakMap<WebGLRenderingContext, Capabilities>();

/** Probes a WebGL context for its {@link Capabilities}. */
// biome-ignore lint/complexity/noStaticOnlyClass: a namespace of probes
export class WebGLCapabilities {
	/** Texture units left to batch shaders: 1-3. */
	static readonly RESERVED_UNITS = 3;

	/** Returns the context's immutable capabilities. The first call for a context probes it, enabling the extensions the
	 * renderer uses, and enables them again when the context is restored, before the objects created later are. While the
	 * context is lost the probe can't run: the capabilities are then empty (no vector rendering) and not cached, so a call after
	 * the restore probes them. */
	static get (context: ManagedWebGLRenderingContext): Capabilities {
		const gl = context.gl;
		let instance = instances.get(gl);
		if (!instance) {
			if (gl.isContextLost()) return new Capabilities(false, false, false, 0, 0, false, false, false);
			const gl2 = context.gl2 !== null;
			const samplers: number = gl.getParameter(GL_MAX_TEXTURE_IMAGE_UNITS);
			const textureSize: number = gl.getParameter(GL_MAX_TEXTURE_SIZE);

			let highp = gl2;
			if (!highp) {
				const format = gl.getShaderPrecisionFormat(gl.FRAGMENT_SHADER, gl.HIGH_FLOAT);
				highp = format !== null && format.precision > 0;
			}

			const boundTarget = gl.getParameter(GL_FRAMEBUFFER_BINDING) as WebGLFramebuffer | null;
			const boundRenderbuffer = gl.getParameter(GL_RENDERBUFFER_BINDING) as WebGLRenderbuffer | null;
			const boundTexture = gl.getParameter(GL_TEXTURE_BINDING_2D) as WebGLTexture | null;

			instance = new Capabilities(
				WebGLCapabilities.probeFloatTexture(context),
				highp,
				gl2 || gl.getExtension("OES_standard_derivatives") !== null,
				Math.max(0, samplers - WebGLCapabilities.RESERVED_UNITS), textureSize,
				WebGLCapabilities.probeRgba8Target(context),
				WebGLCapabilities.probeR8Target(context),
				gl2 || gl.getExtension("EXT_blend_minmax") !== null); // On WebGL1 this also enables it.

			WebGLCapabilities.drainErrors(gl);
			gl.bindFramebuffer(GL_FRAMEBUFFER, boundTarget);
			gl.bindRenderbuffer(GL_RENDERBUFFER, boundRenderbuffer);
			gl.bindTexture(GL_TEXTURE_2D, boundTexture);
			instances.set(gl, instance);
			if (!gl2) {
				context.addRestorable({
					restore: () => {
						gl.getExtension("OES_texture_float");
						gl.getExtension("OES_standard_derivatives");
						gl.getExtension("EXT_blend_minmax");
					}
				});
			}
		}
		return instance;
	}

	private static probeFloatTexture (context: ManagedWebGLRenderingContext): boolean {
		if (context.gl2) return true;
		const gl = context.gl;
		if (gl.getExtension("OES_texture_float") === null) return false;
		WebGLCapabilities.drainErrors(gl);
		const handle = gl.createTexture();
		gl.bindTexture(GL_TEXTURE_2D, handle);
		context.beginUpload(); // A host's pixel unpack buffer would be read for the null data.
		gl.texImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 4, 4, 0, GL_RGBA, GL_FLOAT, null);
		context.endUpload();
		const success = gl.getError() === GL_NO_ERROR;
		gl.deleteTexture(handle);
		return success;
	}

	private static probeRgba8Target (context: ManagedWebGLRenderingContext): boolean {
		try {
			new FrameBuffer(context, 4, 4).dispose();
			return true;
		} catch (_) {
			return false;
		}
	}

	/** WebGL1 has no R8 textures. */
	private static probeR8Target (context: ManagedWebGLRenderingContext): boolean {
		if (!context.gl2) return false;
		try {
			new FrameBuffer(context, 4, 4, WebGLCapabilities.r8Format(context), GL_RED, GL_UNSIGNED_BYTE).dispose();
			return true;
		} catch (_) {
			return false;
		}
	}

	/** The internal format of R8 targets.
	 * @internal */
	static r8Format (context: ManagedWebGLRenderingContext): number {
		return context.gl2 ? GL_R8 : GL_RED;
	}

	private static drainErrors (gl: WebGLRenderingContext) {
		for (let i = 0; i < 8 && gl.getError() !== GL_NO_ERROR; i++) {
			// Discard.
		}
	}
}
