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

import { BlendMode } from "../BlendMode.js";
import type { Capabilities } from "./Capabilities.js";
import { RenderCommands } from "./RenderCommands.js";

/** How groups render. */
export enum Groups {
	/** Tint folds per draw, groups with clip slots are omitted. */
	Uncombined,
	/** Draw order group commands, the backend buffers each group: {@link RenderCommands.GROUP_BEGIN}. */
	Nested,
	/** Producer passes, clip pages, and composites. */
	Buffered
}

/** How shapes render. */
export enum Shapes {
	Omit,
	/** Shapes as fill paths for backends that draw with a canvas API (Skia, Android Canvas, CoreGraphics, Canvas2D) rather than
	 * this runtime's shaders: {@link RenderCommands.FILL_PATH_PATH}. */
	Paths,
	/** Shapes drawn by this runtime's vector shaders. */
	Gpu
}

/** How clipping attachments clip. */
export enum PolygonClips {
	/** CPU clipped raster, GPU clip pages for GPU shapes. */
	Cpu,
	/** Clip path push and pop: {@link RenderCommands.CLIP_PATH_PUSH}. */
	Path
}

/** How {@link Shapes.Paths} draw feathers. */
export enum PathFeathers {
	Omit,
	/** Feathers are {@link RenderCommands.FILL_PATH} feather records: a Gaussian blur of the path. */
	Blur
}

/** Configures a {@link RenderCompiler} for a backend: the kinds of commands it emits, their colors and blends, and its budgets.
 *
 * Presets: {@link raster}, {@link canvas}, {@link gpu}. A compiler copies the config at its construction,
 * later changes have no effect ({@link RenderCompiler.setPmaTextures} changes {@link pmaTextures}). */
export class RenderConfig {
	/** The blend modes that draw, every mode but {@link BlendMode.Hidden}. */
	static readonly ALL_BLENDS = (1 << BlendMode.Hidden) - 1;

	groups = Groups.Buffered;
	shapes = Shapes.Gpu;
	polygonClips = PolygonClips.Cpu;

	/** True if the backend runs the runtime's programs, whose output is premultiplied. When false, colors and blends follow
	 * {@link pmaColors}. Default is true. */
	shaders = true;

	/** True if attachment and texture paint textures are premultiplied alpha, else the shaders premultiply after sampling. All of
	 * a recording's textures must match. Default is true. */
	pmaTextures = true;

	/** True if light and dark colors are premultiplied alpha, which then fold additive into normal by scaling the light alpha down,
	 * to zero when fully additive. Must be true with {@link shaders}, else is the host shader's color representation: canvas
	 * toolkits take straight colors. Default is true. */
	pmaColors = true;

	/** False ignores slot and group dark colors, for one color backends. Default is true. */
	tintBlack = true;

	/** True if the backend blends in linear space with the `LINEAR_COLOR` variants of the runtime's programs, which convert
	 * colors from sRGB. How additive a raster draw is then arrives in its dark alpha. Textures must be straight and sampled with
	 * sRGB decoding. Requires {@link shaders}, not {@link pmaTextures} or {@link Shapes.Paths}. Default is false. */
	linearColorSpace = false;

	/** Bits `1 << BlendMode.ordinal()` of the blend modes the backend supports. Others draw as normal, or for a
	 * {@link BlendMode.isSpecial | special} mode with the slot's or group's fallback, counted by {@link Metrics.unsupportedBlends}
	 * and {@link RenderSnapshot.omitted}. Special modes need {@link Groups.Nested} groups, or {@link Groups.Buffered} with
	 * {@link Capabilities.combinedGroups}, else they use their fallback. Hidden slots never draw, so {@link BlendMode.Hidden} is
	 * excluded. Default is {@link ALL_BLENDS}. */
	blendModes = RenderConfig.ALL_BLENDS;

	/** Default is {@link PathFeathers.Blur}. */
	pathFeathers = PathFeathers.Blur;

	/** The most vertices a raster draw may have: CPU clipped output and larger attachments copy into the clip arenas in draws that
	 * fit. Default is 65536 (uint16 indices). */
	maxRasterVertices = 65536;

	/** The device capabilities, required for {@link Groups.Buffered} and {@link Shapes.Gpu}. */
	capabilities: Capabilities | null = null;

	/** Render target bytes shared by the sections between {@link RenderCompiler.reset | resets}: scope buffers, group and polygon
	 * clip pages, and buffered feather pages, at 1 byte per R8 texel and 4 per RGBA8 texel. Units (the skeletons and shapes of
	 * {@link RenderCompiler.record} calls) beyond it compile as the next plan. A single unit's excess groups, clips, or shapes
	 * drop whole. Budgets apply per compiler. Default 256MiB. */
	maxTargetBytes = 256 * 1024 * 1024;

	/** Mesh buffer bytes for vector shapes between resets, counting CPU staging plus GPU vertex and index buffers. Units beyond it
	 * compile as the next plan. A single unit's excess shapes drop whole. Default 32MiB. */
	maxMeshBytes = 32 * 1024 * 1024;

	/** Maximum vector data page size, floored to 4KiB rows and capped by the device texture size. Default 16MiB. */
	maxDataPageBytes = 16 * 1024 * 1024;

	/** Maximum vector data pages between resets. Units beyond them compile as the next plan. A single unit's excess shapes drop
	 * whole. Default 4. */
	maxDataPages = 4;

	/** Returns a copy of this config. */
	copy (): RenderConfig {
		const copy = new RenderConfig();
		copy.groups = this.groups;
		copy.shapes = this.shapes;
		copy.polygonClips = this.polygonClips;
		copy.shaders = this.shaders;
		copy.pmaTextures = this.pmaTextures;
		copy.pmaColors = this.pmaColors;
		copy.tintBlack = this.tintBlack;
		copy.linearColorSpace = this.linearColorSpace;
		copy.blendModes = this.blendModes;
		copy.pathFeathers = this.pathFeathers;
		copy.maxRasterVertices = this.maxRasterVertices;
		copy.capabilities = this.capabilities;
		copy.maxTargetBytes = this.maxTargetBytes;
		copy.maxMeshBytes = this.maxMeshBytes;
		copy.maxDataPageBytes = this.maxDataPageBytes;
		copy.maxDataPages = this.maxDataPages;
		return copy;
	}

	/** @throws IllegalArgumentException For an invalid or unimplemented configuration. */
	validate () {
		// Upper case names, as the messages below.
		const config = `${Groups[this.groups]}/${Shapes[this.shapes]}/${PolygonClips[this.polygonClips]}`.toUpperCase();
		if (this.shapes === Shapes.Gpu) {
			if (this.groups !== Groups.Buffered) throw new Error(`GPU shapes require BUFFERED groups: ${config}`);
			if (this.polygonClips === PolygonClips.Path) throw new Error(`GPU shapes require CPU polygon clips: ${config}`);
		}
		if (this.groups === Groups.Buffered) {
			if (!this.shaders) throw new Error(`BUFFERED groups require shaders: ${config}`);
			if (this.shapes === Shapes.Paths) throw new Error(`BUFFERED groups with PATHS shapes are not implemented: ${config}`);
			if (this.polygonClips === PolygonClips.Path)
				throw new Error(`BUFFERED groups with PATH polygon clips are not implemented: ${config}`);
		}
		if (this.shaders && !this.pmaColors) throw new Error(`Shaders require PMA colors: ${config}`);
		if (this.linearColorSpace) {
			if (!this.shaders) throw new Error(`Linear color space requires shaders: ${config}`);
			if (this.pmaTextures) throw new Error(`Linear color space requires straight alpha textures: ${config}`);
			if (this.shapes === Shapes.Paths) throw new Error(`Linear color space with PATHS shapes is not supported: ${config}`);
		}
		if ((this.blendModes & ~RenderConfig.ALL_BLENDS) !== 0) throw new Error(`Invalid blendModes: ${this.blendModes}`);
		if (this.maxRasterVertices < 3 || this.maxRasterVertices > 65536)
			throw new Error(`maxRasterVertices must be 3 to 65536: ${this.maxRasterVertices}`);
		if (this.maxTargetBytes < 0) throw new Error(`maxTargetBytes must be >= 0: ${this.maxTargetBytes}`);
		if (this.maxMeshBytes < 1) throw new Error(`maxMeshBytes must be > 0: ${this.maxMeshBytes}`);
		if (this.maxDataPageBytes < 4096) throw new Error(`maxDataPageBytes must be >= 4096: ${this.maxDataPageBytes}`);
		if (this.maxDataPages < 1) throw new Error(`maxDataPages must be > 0: ${this.maxDataPages}`);
	}

	/** True when the output depends on the view: buffered groups, shapes, or shaders, whose raster uniforms hold the
	 * projection. */
	viewDependent (): boolean {
		return this.groups === Groups.Buffered || this.shapes !== Shapes.Omit || this.shaders;
	}

	/** The data page row cap: {@link maxDataPageBytes} over a row's bytes, within the max texture size. Requires
	 * {@link capabilities}. */
	maxDataPageRows (): number {
		// biome-ignore lint/style/noNonNullAssertion: requires capabilities
		return Math.max(1, Math.min((this.maxDataPageBytes / (RenderCommands.DATA_WIDTH * 16)) | 0, this.capabilities!.maxTextureSize));
	}

	/** Raster draws only, for backends drawing tinted textured triangles with their own pipeline: uncombined groups, shapes
	 * omitted, CPU polygon clips, no shaders. Needs no capabilities. */
	static raster (): RenderConfig {
		const config = new RenderConfig();
		config.groups = Groups.Uncombined;
		config.shapes = Shapes.Omit;
		config.shaders = false;
		return config;
	}

	/** Canvas toolkits (Skia, Android, Flutter, CoreGraphics, Canvas2D): nested groups, path shapes, path polygon clips, no
	 * shaders, straight textures and colors. Needs no capabilities. */
	static canvas (): RenderConfig {
		const config = new RenderConfig();
		config.groups = Groups.Nested;
		config.shapes = Shapes.Paths;
		config.polygonClips = PolygonClips.Path;
		config.shaders = false;
		config.pmaTextures = false;
		config.pmaColors = false;
		return config;
	}

	/** A full GPU backend: buffered groups, GPU shapes, CPU polygon clips. Without {@link Capabilities.vector} shapes are omitted.
	 * Without {@link Capabilities.combinedGroups} combined groups render uncombined, and without {@link Capabilities.clipTargets}
	 * groups with clip slots are omitted. Without {@link Capabilities.blendMinMax} darken and lighten draw as normal. */
	static gpu (capabilities: Capabilities): RenderConfig {
		if (capabilities == null) throw new Error("capabilities cannot be null.");
		const config = new RenderConfig();
		config.capabilities = capabilities;
		if (!capabilities.vector) config.shapes = Shapes.Omit;
		return config;
	}
}
