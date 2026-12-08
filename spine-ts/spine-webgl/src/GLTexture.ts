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

import { type Disposable, type Restorable, Texture, TextureFilter, TextureWrap } from "@esotericsoftware/spine-core";
import { GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_TEXTURE_MIN_FILTER, GL_TEXTURE_WRAP_S, GL_TEXTURE_WRAP_T, GL_TEXTURE0 } from "./GL.js";
import { ManagedWebGLRenderingContext } from "./WebGL.js";

/** Specifies a {@link GLTexture}'s storage and pixels. */
export interface TextureData {
	readonly width: number;
	readonly height: number;
	/** Specifies the bound `TEXTURE_2D`'s level 0. Called again when a lost context is restored. */
	upload (context: ManagedWebGLRenderingContext): void;
}

/** A GL texture from an image or {@link TextureData}. A lost context uploads it again. */
export class GLTexture extends Texture implements Disposable, Restorable {
	readonly context: ManagedWebGLRenderingContext;
	/** Null for an image texture. */
	readonly data: TextureData | null;
	private texture: WebGLTexture | null = null;
	private boundUnit = 0;
	private pma: boolean;
	private useMipMaps: boolean;
	private minFilter = TextureFilter.Linear;
	private magFilter = TextureFilter.Linear;
	private uWrap = TextureWrap.ClampToEdge;
	private vWrap = TextureWrap.ClampToEdge;
	private anisotropicFilter = 1;

	/** @param image An image, or texture data with nearest filtering.
	 * @param pma For an image, true if its colors are premultiplied by alpha, else they are premultiplied on upload. */
	constructor (context: ManagedWebGLRenderingContext | WebGLRenderingContext, image: HTMLImageElement | ImageBitmap | TextureData,
		pma = false, useMipMaps = false) {
		const data = GLTexture.isData(image) ? image : null;
		super(data ? null : image);
		this.context = context instanceof ManagedWebGLRenderingContext ? context : new ManagedWebGLRenderingContext(context);
		this.data = data;
		this.pma = pma;
		this.useMipMaps = useMipMaps;
		if (data) {
			this.minFilter = TextureFilter.Nearest;
			this.magFilter = TextureFilter.Nearest;
		} else if (useMipMaps)
			this.minFilter = TextureFilter.MipMapLinearLinear;
		this.restore();
		this.context.addRestorable(this);
	}

	private static isData (image: HTMLImageElement | ImageBitmap | TextureData): image is TextureData {
		return typeof (image as TextureData).upload === "function";
	}

	getWidth (): number {
		return this.data ? this.data.width : this._image.width;
	}

	getHeight (): number {
		return this.data ? this.data.height : this._image.height;
	}

	/** Returns the GL texture object. */
	getHandle (): WebGLTexture | null {
		return this.texture;
	}

	setFilters (minFilter: TextureFilter, magFilter: TextureFilter) {
		const gl = this.context.gl;
		this.bind();
		this.minFilter = minFilter;
		this.magFilter = GLTexture.validateMagFilter(magFilter);
		gl.texParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, this.minFilter);
		gl.texParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, this.magFilter);
		this.useMipMaps = GLTexture.usesMipMaps(minFilter);
		if (this.useMipMaps) gl.generateMipmap(GL_TEXTURE_2D);
	}

	static validateMagFilter (magFilter: TextureFilter) {
		switch (magFilter) {
			case TextureFilter.MipMapLinearLinear:
			case TextureFilter.MipMapLinearNearest:
			case TextureFilter.MipMapNearestLinear:
			case TextureFilter.MipMapNearestNearest:
				return TextureFilter.Linear;
			default:
				return magFilter;
		}
	}

	static usesMipMaps (filter: TextureFilter) {
		switch (filter) {
			case TextureFilter.MipMapLinearLinear:
			case TextureFilter.MipMapLinearNearest:
			case TextureFilter.MipMapNearestLinear:
			case TextureFilter.MipMapNearestNearest:
				return true;
			default:
				return false;
		}
	}

	/** Sets the anisotropic filter level, kept when the context is restored. Has no effect without the
	 * `EXT_texture_filter_anisotropic` extension; the level is clamped to the device's maximum.
	 * @returns The level applied, or 1 without the extension. */
	setAnisotropicFilter (level: number): number {
		this.anisotropicFilter = level;
		this.bind();
		return this.applyAnisotropicFilter();
	}

	getAnisotropicFilter (): number {
		return this.anisotropicFilter;
	}

	/** Applies the anisotropic filter level to the bound texture. */
	private applyAnisotropicFilter (): number {
		const gl = this.context.gl, extension = gl.getExtension("EXT_texture_filter_anisotropic");
		if (!extension) return 1;
		const level = Math.min(this.anisotropicFilter, gl.getParameter(extension.MAX_TEXTURE_MAX_ANISOTROPY_EXT));
		gl.texParameterf(GL_TEXTURE_2D, extension.TEXTURE_MAX_ANISOTROPY_EXT, level);
		return level;
	}

	setWraps (uWrap: TextureWrap, vWrap: TextureWrap) {
		const gl = this.context.gl;
		this.bind();
		this.uWrap = uWrap;
		this.vWrap = vWrap;
		gl.texParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, uWrap);
		gl.texParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, vWrap);
	}

	/** Uploads the image or data to new storage, binding the texture to the active unit. */
	update () {
		const gl = this.context.gl;
		if (!this.texture) this.texture = gl.createTexture();
		this.bind();
		this.context.beginUpload();
		if (this.data)
			this.data.upload(this.context);
		else {
			if (!this.pma) gl.pixelStorei(gl.UNPACK_PREMULTIPLY_ALPHA_WEBGL, true);
			gl.texImage2D(GL_TEXTURE_2D, 0, gl.RGBA, gl.RGBA, gl.UNSIGNED_BYTE, this._image);
			if (!this.pma) gl.pixelStorei(gl.UNPACK_PREMULTIPLY_ALPHA_WEBGL, false);
		}
		this.context.endUpload();
		gl.texParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, this.minFilter);
		gl.texParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, this.magFilter);
		gl.texParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, this.uWrap);
		gl.texParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, this.vWrap);
		if (this.anisotropicFilter !== 1) this.applyAnisotropicFilter();
		if (this.useMipMaps) gl.generateMipmap(GL_TEXTURE_2D);
	}

	restore () {
		this.texture = null;
		this.update();
	}

	/** Binds the texture to the specified unit, making it active, or to the active unit if unspecified. */
	bind (unit?: number) {
		const gl = this.context.gl;
		if (unit !== undefined) {
			this.boundUnit = unit;
			gl.activeTexture(GL_TEXTURE0 + unit);
		}
		gl.bindTexture(GL_TEXTURE_2D, this.texture);
	}

	unbind () {
		const gl = this.context.gl;
		gl.activeTexture(GL_TEXTURE0 + this.boundUnit);
		gl.bindTexture(GL_TEXTURE_2D, null);
	}

	dispose () {
		this.context.removeRestorable(this);
		this.context.gl.deleteTexture(this.texture);
		this.texture = null;
	}
}
