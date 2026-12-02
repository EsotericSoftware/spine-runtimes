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

package com.esotericsoftware.spine.render;

import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.BlendMode;

/** Configures a {@link RenderCompiler} for a backend: the kinds of commands it emits, their colors and blends, and its budgets.
 * <p>
 * Presets: {@link #raster()}, {@link #canvas()}, {@link #gpu(Capabilities)}. A compiler copies the config at its construction,
 * later changes have no effect ({@link RenderCompiler#setPmaTextures(boolean)} changes {@link #pmaTextures}). */
public class RenderConfig {
	/** The blend modes that draw, every mode but {@link BlendMode#hidden}. */
	static public final int ALL_BLENDS = (1 << BlendMode.hidden.ordinal()) - 1;

	public Groups groups = Groups.BUFFERED;
	public Shapes shapes = Shapes.GPU;
	public PolygonClips polygonClips = PolygonClips.CPU;

	/** True if the backend runs the runtime's programs, whose output is premultiplied. When false, colors and blends follow
	 * {@link #pmaColors}. Default is true. */
	public boolean shaders = true;
	/** True if attachment and texture paint textures are premultiplied alpha, else the shaders premultiply after sampling. All of
	 * a recording's textures must match. Default is true. */
	public boolean pmaTextures = true;
	/** True if light and dark colors are premultiplied alpha, which then fold additive into normal by scaling the light alpha down,
	 * to zero when fully additive. Must be true with {@link #shaders}, else is the host shader's color representation: canvas
	 * toolkits take straight colors. Default is true. */
	public boolean pmaColors = true;
	/** False ignores slot and group dark colors, for one color backends. Default is true. */
	public boolean tintBlack = true;
	/** True if the backend blends in linear space with the {@code LINEAR_COLOR} variants of the runtime's programs, which convert
	 * colors from sRGB. How additive a raster draw is then arrives in its dark alpha. Textures must be straight and sampled with
	 * sRGB decoding. Requires {@link #shaders}, not {@link #pmaTextures} or {@link Shapes#PATHS}. Default is false. */
	public boolean linearColorSpace;
	/** Bits {@code 1 << BlendMode.ordinal()} of the blend modes the backend supports. Others draw as normal, or for a
	 * {@link BlendMode#isSpecial() special} mode with the slot's or group's fallback, counted by {@link Metrics#unsupportedBlends}
	 * and {@link RenderSnapshot#omitted}. Special modes need {@link Groups#NESTED} groups, or {@link Groups#BUFFERED} with
	 * {@link Capabilities#combinedGroups}, else they use their fallback. Hidden slots never draw, so {@link BlendMode#hidden} is
	 * excluded. Default is {@link #ALL_BLENDS}. */
	public int blendModes = ALL_BLENDS;
	/** Default is {@link PathFeathers#BLUR}. */
	public PathFeathers pathFeathers = PathFeathers.BLUR;
	/** The most vertices a raster draw may have: CPU clipped output and larger attachments copy into the clip arenas in draws that
	 * fit. Default is 65536 (uint16 indices). */
	public int maxRasterVertices = 65536;
	/** The device capabilities, required for {@link Groups#BUFFERED} and {@link Shapes#GPU}. */
	public @Null Capabilities capabilities;

	/** Render target bytes shared by the sections between {@link RenderCompiler#reset() resets}: scope buffers, group and polygon
	 * clip pages, and buffered feather pages, at 1 byte per R8 texel and 4 per RGBA8 texel. Units (the skeletons and shapes of
	 * {@link RenderCompiler#record} calls) beyond it compile as the next plan. A single unit's excess groups, clips, or shapes
	 * drop whole. Budgets apply per compiler. Default 256MiB. */
	public long maxTargetBytes = 256 * 1024 * 1024;
	/** Mesh buffer bytes for vector shapes between resets, counting CPU staging plus GPU vertex and index buffers. Units beyond it
	 * compile as the next plan. A single unit's excess shapes drop whole. Default 32MiB. */
	public int maxMeshBytes = 32 * 1024 * 1024;
	/** Maximum vector data page size, floored to 4KiB rows and capped by the device texture size. Default 16MiB. */
	public int maxDataPageBytes = 16 * 1024 * 1024;
	/** Maximum vector data pages between resets. Units beyond them compile as the next plan. A single unit's excess shapes drop
	 * whole. Default 4. */
	public int maxDataPages = 4;

	public RenderConfig () {
	}

	public RenderConfig (RenderConfig config) {
		groups = config.groups;
		shapes = config.shapes;
		polygonClips = config.polygonClips;
		shaders = config.shaders;
		pmaTextures = config.pmaTextures;
		pmaColors = config.pmaColors;
		tintBlack = config.tintBlack;
		linearColorSpace = config.linearColorSpace;
		blendModes = config.blendModes;
		pathFeathers = config.pathFeathers;
		maxRasterVertices = config.maxRasterVertices;
		capabilities = config.capabilities;
		maxTargetBytes = config.maxTargetBytes;
		maxMeshBytes = config.maxMeshBytes;
		maxDataPageBytes = config.maxDataPageBytes;
		maxDataPages = config.maxDataPages;
	}

	/** @throws IllegalArgumentException For an invalid or unimplemented configuration. */
	public void validate () {
		String config = groups + "/" + shapes + "/" + polygonClips;
		if (shapes == Shapes.GPU) {
			if (groups != Groups.BUFFERED) throw new IllegalArgumentException("GPU shapes require BUFFERED groups: " + config);
			if (polygonClips == PolygonClips.PATH)
				throw new IllegalArgumentException("GPU shapes require CPU polygon clips: " + config);
		}
		if (groups == Groups.BUFFERED) {
			if (!shaders) throw new IllegalArgumentException("BUFFERED groups require shaders: " + config);
			if (shapes == Shapes.PATHS)
				throw new IllegalArgumentException("BUFFERED groups with PATHS shapes are not implemented: " + config);
			if (polygonClips == PolygonClips.PATH)
				throw new IllegalArgumentException("BUFFERED groups with PATH polygon clips are not implemented: " + config);
		}
		if (shaders && !pmaColors) throw new IllegalArgumentException("Shaders require PMA colors: " + config);
		if (linearColorSpace) {
			if (!shaders) throw new IllegalArgumentException("Linear color space requires shaders: " + config);
			if (pmaTextures) throw new IllegalArgumentException("Linear color space requires straight alpha textures: " + config);
			if (shapes == Shapes.PATHS)
				throw new IllegalArgumentException("Linear color space with PATHS shapes is not supported: " + config);
		}
		if ((blendModes & ~ALL_BLENDS) != 0) throw new IllegalArgumentException("Invalid blendModes: " + blendModes);
		if (maxRasterVertices < 3 || maxRasterVertices > 65536)
			throw new IllegalArgumentException("maxRasterVertices must be 3 to 65536: " + maxRasterVertices);
		if (maxTargetBytes < 0) throw new IllegalArgumentException("maxTargetBytes must be >= 0: " + maxTargetBytes);
		if (maxMeshBytes < 1) throw new IllegalArgumentException("maxMeshBytes must be > 0: " + maxMeshBytes);
		if (maxDataPageBytes < 4096) throw new IllegalArgumentException("maxDataPageBytes must be >= 4096: " + maxDataPageBytes);
		if (maxDataPages < 1) throw new IllegalArgumentException("maxDataPages must be > 0: " + maxDataPages);
	}

	/** True when the output depends on the view: buffered groups, shapes, or shaders, whose raster uniforms hold the
	 * projection. */
	public boolean viewDependent () {
		return groups == Groups.BUFFERED || shapes != Shapes.OMIT || shaders;
	}

	/** The data page row cap: {@link #maxDataPageBytes} over a row's bytes, within the max texture size. Requires
	 * {@link #capabilities}. */
	public int maxDataPageRows () {
		return Math.max(1, Math.min(maxDataPageBytes / (RenderCommands.DATA_WIDTH * 16), capabilities.maxTextureSize));
	}

	/** Raster draws only, for backends drawing tinted textured triangles with their own pipeline: uncombined groups, shapes
	 * omitted, CPU polygon clips, no shaders. Needs no capabilities. */
	static public RenderConfig raster () {
		var config = new RenderConfig();
		config.groups = Groups.UNCOMBINED;
		config.shapes = Shapes.OMIT;
		config.shaders = false;
		return config;
	}

	/** Canvas toolkits (Skia, Android, Flutter, CoreGraphics, Canvas2D): nested groups, path shapes, path polygon clips, no
	 * shaders, straight textures and colors. Needs no capabilities. */
	static public RenderConfig canvas () {
		var config = new RenderConfig();
		config.groups = Groups.NESTED;
		config.shapes = Shapes.PATHS;
		config.polygonClips = PolygonClips.PATH;
		config.shaders = false;
		config.pmaTextures = false;
		config.pmaColors = false;
		return config;
	}

	/** A full GPU backend: buffered groups, GPU shapes, CPU polygon clips. Without {@link Capabilities#vector} shapes are omitted.
	 * Without {@link Capabilities#combinedGroups} combined groups render uncombined, and without {@link Capabilities#clipTargets}
	 * groups with clip slots are omitted. Without {@link Capabilities#blendMinMax} darken and lighten draw as normal. */
	static public RenderConfig gpu (Capabilities capabilities) {
		if (capabilities == null) throw new IllegalArgumentException("capabilities cannot be null.");
		var config = new RenderConfig();
		config.capabilities = capabilities;
		if (!capabilities.vector) config.shapes = Shapes.OMIT;
		return config;
	}

	/** How groups render. */
	static public enum Groups {
		/** Tint folds per draw, groups with clip slots are omitted. */
		UNCOMBINED,
		/** Draw order group commands, the backend buffers each group: {@link RenderCommands#GROUP_BEGIN}. */
		NESTED,
		/** Producer passes, clip pages, and composites. */
		BUFFERED
	}

	/** How shapes render. */
	static public enum Shapes {
		OMIT,
		/** Shapes as fill paths for backends that draw with a canvas API (Skia, Android Canvas, CoreGraphics, Canvas2D) rather than
		 * this runtime's shaders: {@link RenderCommands#FILL_PATH_PATH}. */
		PATHS,
		/** Shapes drawn by this runtime's vector shaders. */
		GPU
	}

	/** How clipping attachments clip. */
	static public enum PolygonClips {
		/** CPU clipped raster, GPU clip pages for GPU shapes. */
		CPU,
		/** Clip path push and pop: {@link RenderCommands#CLIP_PATH_PUSH}. */
		PATH
	}

	/** How {@link Shapes#PATHS} draw feathers. */
	static public enum PathFeathers {
		OMIT,
		/** Feathers are {@link RenderCommands#FILL_PATH} feather records: a Gaussian blur of the path. */
		BLUR
	}
}
