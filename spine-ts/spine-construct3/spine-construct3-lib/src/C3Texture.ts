/******************************************************************************
 * Spine Runtimes License Agreement
 * Last updated April 5, 2025. Replaces all prior versions.
 *
 * Copyright (c) 2013-2025, Esoteric Software LLC
 *
 * Integration of the Spine Runtimes into software or otherwise creating
 * derivative works of the Spine Runtimes is permitted under the terms and
 * conditions of Section 2 of the Spine Editor License Agreement:
 * http://esotericsoftware.com/spine-editor-license
 *
 * Otherwise, it is permitted to integrate the Spine Runtimes into software
 * or otherwise create derivative works of the Spine Runtimes (collectively,
 * "Products"), provided that each user of the Products must obtain their own
 * Spine Editor license and redistribution of the Products in any form must
 * include this license and copyright notice.
 *
 * THE SPINE RUNTIMES ARE PROVIDED BY ESOTERIC SOFTWARE LLC "AS IS" AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL ESOTERIC SOFTWARE LLC BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES,
 * BUSINESS INTERRUPTION, OR LOSS OF USE, DATA, OR PROFITS) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THE SPINE RUNTIMES, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *****************************************************************************/

import { BlendMode, Texture, type TextureAtlasPage, TextureFilter, TextureWrap } from "@esotericsoftware/spine-core";

export class C3TextureEditor extends Texture {
	texture: SDK.Gfx.IWebGLTexture;
	renderer?: SDK.Gfx.IWebGLRenderer;

	constructor (image: HTMLImageElement | ImageBitmap, renderer: SDK.Gfx.IWebGLRenderer, page: TextureAtlasPage) {
		super(image);
		this.renderer = renderer;
		const options: TextureCreateOptions = {
			wrapX: toC3TextureWrap(page.uWrap),
			wrapY: toC3TextureWrap(page.vWrap),
			defaultSampling: toC3Filter(page.minFilter),
			mipMap: toC3MipMap(page.minFilter),
		};
		this.texture = renderer.CreateDynamicTexture(image.width, image.height, options);
		renderer.UpdateTexture(image, this.texture, { premultiplyAlpha: !page.pma });
		if (image instanceof ImageBitmap) image.close();
		this._image = undefined;
	}

	setFilters () {
		// cannot change filter after texture creation
	}

	setWraps () {
		// cannot change wraps after texture creation
	}

	dispose () {
		this.renderer?.DeleteTexture(this.texture);
		this.renderer = undefined;
	}
}

export class C3TextureRuntime extends Texture {
	// tracks every live texture, including those of atlases still loading or cached without users
	private static textures = new Set<C3TextureRuntime>();
	private static contextLost = false;
	private static restorePromise: Promise<void> = Promise.resolve();

	/** Undefined while the renderer context is lost and until the texture is uploaded again. */
	texture?: ITexture;
	renderer?: IRenderer;
	private page: TextureAtlasPage;
	// the image is closed after the upload, so it must be loaded again to restore the texture
	private loadImage: () => Promise<ImageBitmap>;

	constructor (image: ImageBitmap, renderer: IRenderer, page: TextureAtlasPage, loadImage: () => Promise<ImageBitmap>) {
		super(image);
		this.renderer = renderer;
		this.page = page;
		this.loadImage = loadImage;
		this._image = undefined;
		this.upload(image);
		C3TextureRuntime.textures.add(this);
	}

	/** Drops all texture references, already released by the lost context. Called by each instance, only the first call has effect. */
	static onContextLost () {
		if (C3TextureRuntime.contextLost) return;
		C3TextureRuntime.contextLost = true;
		for (const texture of C3TextureRuntime.textures) texture.texture = undefined;
	}

	/** Uploads all textures again. Called by each instance, all calls for the same context loss share the same promise. */
	static onContextRestored (): Promise<void> {
		if (C3TextureRuntime.contextLost) {
			C3TextureRuntime.contextLost = false;
			C3TextureRuntime.restorePromise = Promise.all(Array.from(C3TextureRuntime.textures, texture => texture.restore())).then(() => { });
		}
		return C3TextureRuntime.restorePromise;
	}

	private async restore () {
		try {
			this.upload(await this.loadImage());
		} catch (error) {
			console.error(`[Spine] Cannot restore texture after renderer context loss: ${this.page.name}`, error);
		}
	}

	private upload (image: ImageBitmap) {
		const { renderer, page } = this;
		try {
			// the texture might have been disposed, or the context lost again, while the image was loading
			if (!renderer || this.texture || C3TextureRuntime.contextLost) return;
			const options: TextureCreateOptions = {
				wrapX: toC3TextureWrap(page.uWrap),
				wrapY: toC3TextureWrap(page.vWrap),
				defaultSampling: toC3Filter(page.minFilter),
				mipMap: toC3MipMap(page.minFilter),
			};
			const texture = renderer.createDynamicTexture(image.width, image.height, options);
			renderer.updateTexture(image, texture, { premultiplyAlpha: !page.pma });
			this.texture = texture;
		} finally {
			image.close();
		}
	}

	setFilters () {
		// cannot change filter after texture creation
	}

	setWraps () {
		// cannot change wraps after texture creation
	}

	dispose () {
		C3TextureRuntime.textures.delete(this);
		if (this.texture) this.renderer?.deleteTexture(this.texture);
		this.texture = undefined;
		this.renderer = undefined;
	}
}

function toC3TextureWrap (wrap: TextureWrap): TextureWrapMode {
	if (wrap === TextureWrap.ClampToEdge) return "clamp-to-edge";
	else if (wrap === TextureWrap.MirroredRepeat) return "mirror-repeat";
	else if (wrap === TextureWrap.Repeat) return "repeat";
	else throw new Error(`Unknown texture wrap: ${wrap}`);
}

function toC3MipMap (filter: TextureFilter): boolean {
	switch (filter) {
		case TextureFilter.MipMap:
		case TextureFilter.MipMapLinearLinear:
		case TextureFilter.MipMapLinearNearest:
		case TextureFilter.MipMapNearestLinear:
		case TextureFilter.MipMapNearestNearest:
			return true;

		case TextureFilter.Linear:
		case TextureFilter.Nearest:
			return false;

		default:
			throw new Error(`Unknown texture filter: ${filter}`);
	}
}

function toC3Filter (filter: TextureFilter): SamplingModeType {
	switch (filter) {
		case TextureFilter.Nearest:
		case TextureFilter.MipMapNearestNearest:
			return "nearest";

		case TextureFilter.Linear:
		case TextureFilter.MipMapLinearNearest:
		case TextureFilter.MipMapNearestLinear:
			return "bilinear";

		case TextureFilter.MipMap:
		case TextureFilter.MipMapLinearLinear:
			return "trilinear";
		default:
			throw new Error(`Unknown texture filter: ${filter}`);
	}
}

export const BlendingModeSpineToC3: Record<BlendMode, BlendModeParameter> = {
	[BlendMode.Normal]: "normal",
	[BlendMode.Additive]: "additive",
	[BlendMode.Multiply]: "multiply",
	[BlendMode.Screen]: "screen",
}

