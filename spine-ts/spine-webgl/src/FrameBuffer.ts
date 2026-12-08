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

import { type Disposable, type Restorable, TextureFilter, TextureWrap } from "@esotericsoftware/spine-core";
import { GL_COLOR_ATTACHMENT0, GL_FRAMEBUFFER, GL_FRAMEBUFFER_BINDING, GL_FRAMEBUFFER_COMPLETE, GL_RGBA, GL_TEXTURE_2D, GL_UNSIGNED_BYTE } from "./GL.js";
import { GLTexture, type TextureData } from "./GLTexture.js";
import { ManagedWebGLRenderingContext } from "./WebGL.js";

/** A framebuffer with a color texture attachment and no depth or stencil. The texture is linear
 * filtered and clamped to edge. A lost context recreates both, with undefined pixels. Creating or restoring keeps the bound
 * framebuffer. */
export class FrameBuffer implements Disposable, Restorable {
	readonly context: ManagedWebGLRenderingContext;
	readonly width: number;
	readonly height: number;
	private readonly texture: GLTexture;
	private framebuffer: WebGLFramebuffer | null = null;

	/** @param internalFormat Default is `RGBA`.
	 * @param format Default is `RGBA`.
	 * @param type Default is `UNSIGNED_BYTE`.
	 * @throws Error If the framebuffer is incomplete. */
	constructor (context: ManagedWebGLRenderingContext | WebGLRenderingContext, width: number, height: number,
		internalFormat = GL_RGBA, format = GL_RGBA, type = GL_UNSIGNED_BYTE) {
		this.context = context instanceof ManagedWebGLRenderingContext ? context : new ManagedWebGLRenderingContext(context);
		this.width = width;
		this.height = height;
		this.texture = new GLTexture(this.context, new ColorTextureData(width, height, internalFormat, format, type));
		this.texture.setFilters(TextureFilter.Linear, TextureFilter.Linear);
		this.texture.setWraps(TextureWrap.ClampToEdge, TextureWrap.ClampToEdge);
		try {
			this.build();
		} catch (e) {
			this.texture.dispose();
			throw e;
		}
		this.context.addRestorable(this); // After the texture's, which restores first.
	}

	private build () {
		const gl = this.context.gl;
		const bound = gl.getParameter(GL_FRAMEBUFFER_BINDING) as WebGLFramebuffer | null;
		this.framebuffer = gl.createFramebuffer();
		gl.bindFramebuffer(GL_FRAMEBUFFER, this.framebuffer);
		gl.framebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, this.texture.getHandle(), 0);
		const status = gl.checkFramebufferStatus(GL_FRAMEBUFFER);
		gl.bindFramebuffer(GL_FRAMEBUFFER, bound);
		if (status !== GL_FRAMEBUFFER_COMPLETE && !gl.isContextLost()) {
			gl.deleteFramebuffer(this.framebuffer);
			this.framebuffer = null;
			throw new Error(`Framebuffer incomplete: 0x${status.toString(16)}`);
		}
	}

	getColorBufferTexture (): GLTexture {
		return this.texture;
	}

	/** Returns the GL framebuffer object. */
	getFramebufferHandle (): WebGLFramebuffer | null {
		return this.framebuffer;
	}

	restore () {
		this.build();
	}

	dispose () {
		this.context.removeRestorable(this);
		this.context.gl.deleteFramebuffer(this.framebuffer);
		this.framebuffer = null;
		this.texture.dispose();
	}
}

class ColorTextureData implements TextureData {
	constructor (readonly width: number, readonly height: number, private readonly internalFormat: number,
		private readonly format: number, private readonly type: number) {
	}

	upload (context: ManagedWebGLRenderingContext) {
		context.gl.texImage2D(GL_TEXTURE_2D, 0, this.internalFormat, this.width, this.height, 0, this.format, this.type, null);
	}
}
