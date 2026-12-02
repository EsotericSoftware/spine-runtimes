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

package com.esotericsoftware.spine.gdx;

import static com.esotericsoftware.spine.gdx.GdxShaders.*;
import static com.esotericsoftware.spine.render.RenderSettings.*;

import java.util.Arrays;

import com.badlogic.gdx.graphics.glutils.ShaderProgram;
import com.badlogic.gdx.utils.Null;

class GdxPrograms {
	static final int LOCATION_PROJECTION = 0, LOCATION_DATA = 1, LOCATION_PAINT = 2, LOCATION_CLIP = 3, LOCATION_FEATHER = 4,
		LOCATION_VIEWPORT = 5, LOCATION_CLIP_MAP = 6, LOCATION_TEXTURE_MAP = 7, LOCATION_FLAGS = 8;
	static private final String[] NAMES = {"u_projection", "u_data", "u_paint", "u_clip", "u_feather", "u_viewport", "u_clipMap",
		"u_textureMap", "u_flags"};
	static private final int VEC4 = LOCATION_VIEWPORT, PROJECTION = VEC4 + 16;
	static private final int SHADER_COMPOSITE = 0, SHADER_COMPOSITE_SCREEN = 1, SHADER_GROUP_CLIP = 2, SHADER_RASTER = 3,
		SHADER_POLYGON = 4, SHADER_POLYGON_GROUP_CLIP = 5, SHADER_COVERAGE = 6, SHADER_COMPOSITE_BACKDROP = 7,
		SHADER_COMPOSITE_SCREEN_BACKDROP = 8, SHADERS = 9;
	static final String BATCH_DEFINES = "#define a_light a_color\n#define a_textureCoords a_texCoord0\n"
		+ "#define u_projection u_projTrans\n#define ALPHA_254\n";
	static boolean noBitops; // Do not port (tests).

	boolean bitops;
	/** Compiles the {@code LINEAR_COLOR} variants. */
	boolean linear;
	private final ShaderProgram[] programs = new ShaderProgram[SHADERS];

	private @Null ShaderProgram bound;
	private final int[] locations = new int[NAMES.length];
	private final float[] values = new float[PROJECTION + 16];

	/** @param backdrop The {@code BACKDROP} variant, else {@code PREBLEND}, which also draws composites without a preblend. */
	ShaderProgram composite (boolean backdrop) {
		int index = backdrop ? SHADER_COMPOSITE_BACKDROP : SHADER_COMPOSITE;
		ShaderProgram shader = programs[index];
		if (shader != null) return shader;
		return programs[index] = program("composite", "raster.vert", "composite.frag",
			BATCH_DEFINES + (backdrop ? "#define BACKDROP\n" : "#define PREBLEND\n") + linear());
	}

	ShaderProgram compositeScreen (boolean backdrop) {
		int index = backdrop ? SHADER_COMPOSITE_SCREEN_BACKDROP : SHADER_COMPOSITE_SCREEN;
		ShaderProgram shader = programs[index];
		if (shader != null) return shader;
		return programs[index] = program("screen composite", "raster.vert", "composite.frag", BATCH_DEFINES
			+ "#define WINDOW\n#define SCREEN\n" + (backdrop ? "#define BACKDROP\n" : "#define PREBLEND\n") + linear());
	}

	ShaderProgram groupClip () {
		ShaderProgram shader = programs[SHADER_GROUP_CLIP];
		if (shader != null) return shader;
		return programs[SHADER_GROUP_CLIP] = program("group clip", "raster.vert", "raster.frag",
			BATCH_DEFINES + "#define WINDOW\n#define GROUP_CLIP\n#define PREBLEND\n" + linear());
	}

	ShaderProgram coverage () {
		ShaderProgram shader = programs[SHADER_COVERAGE];
		if (shader != null) return shader;
		return programs[SHADER_COVERAGE] = program("coverage", "raster.vert", "coverage.frag", BATCH_DEFINES + linear());
	}

	/** The batch default's program, owned by the renderer: unclipped composites, nested multiplies, and darken, lighten, linear
	 * burn, and multiply2 draws when the host shader lacks {@code u_flags}. */
	ShaderProgram raster () {
		ShaderProgram shader = programs[SHADER_RASTER];
		if (shader != null) return shader;
		return programs[SHADER_RASTER] = program("raster", "raster.vert", "raster.frag",
			BATCH_DEFINES + "#define PREBLEND\n" + linear());
	}

	ShaderProgram polygon (boolean groupClip) {
		if (programs[SHADER_POLYGON] == null) {
			programs[SHADER_POLYGON] = program("polygon clip", "polygon.vert", "polygon.frag", "");
			programs[SHADER_POLYGON_GROUP_CLIP] = program("polygon group clip", "polygon.vert", "polygon.frag",
				"#define GROUP_CLIP\n");
		}
		return programs[groupClip ? SHADER_POLYGON_GROUP_CLIP : SHADER_POLYGON];
	}

	/** @param shade GLSL defining vector.frag's {@code shade}, or null. */
	ShaderProgram vector (@Null String shade) {
		String vertex = shaderSource("vector.vert"), fragment = shaderSource("vector.frag"), defines = qualityDefines() + linear();
		if (shade != null) {
			defines += "#define SHADE\n";
			fragment += "\n" + shade;
		}
		bitops = true;
		ShaderProgram shader = null;
		if (!noBitops) {
			String bitopsDefines = "#define BITOPS\n" + defines;
			if (GdxCapabilities.desktopGL()) {
				shader = compiled(shaderProgram("130", bitopsDefines, vertex, fragment));
				if (shader == null) shader = compiled(shaderProgram("150", bitopsDefines, vertex, fragment)); // macOS core profiles.
			} else
				shader = compiled(shaderProgram("300 es", bitopsDefines, vertex, fragment));
		}
		if (shader == null) { // ES 1.00, WebGL1, GL 2.1.
			bitops = false;
			shader = shaderProgram("", defines, vertex, fragment);
			if (!shader.isCompiled()) {
				String log = shader.getLog();
				shader.dispose();
				throw new IllegalStateException("Error compiling vector shader: " + log);
			}
		}
		return shader;
	}

	private String linear () {
		return linear ? "#define LINEAR_COLOR\n" : "";
	}

	void bind (ShaderProgram shader) {
		shader.bind();
		if (shader == bound) return;
		bound = shader;
		for (int i = 0; i < NAMES.length; i++)
			locations[i] = shader.fetchUniformLocation(NAMES[i], false);
		invalidate();
	}

	/** Called each frame: a lost context recompiles programs with default values. */
	void invalidate () {
		Arrays.fill(values, Float.NaN); // Ports: NaN equals nothing, use a flag with fast math.
	}

	void seti (int uniform, int value) {
		if (values[uniform] == value) return;
		values[uniform] = value;
		bound.setUniformi(locations[uniform], value);
	}

	void vec4 (int uniform, float x, float y, float z, float w) {
		float[] values = this.values;
		int i = VEC4 + ((uniform - VEC4) << 2);
		if (values[i] == x && values[i + 1] == y && values[i + 2] == z && values[i + 3] == w) return;
		values[i] = x;
		values[i + 1] = y;
		values[i + 2] = z;
		values[i + 3] = w;
		bound.setUniformf(locations[uniform], x, y, z, w);
	}

	void vec4 (int uniform, float[] source, int offset) {
		vec4(uniform, source[offset], source[offset + 1], source[offset + 2], source[offset + 3]);
	}

	void projection (float[] source, int offset) {
		float[] values = this.values;
		for (int i = 0, v = PROJECTION; i < 16; i++, v++) {
			if (values[v] != source[offset + i]) {
				System.arraycopy(source, offset, values, PROJECTION, 16);
				bound.setUniformMatrix4fv(locations[LOCATION_PROJECTION], source, offset, 16);
				return;
			}
		}
	}

	void dispose () {
		for (int i = 0; i < programs.length; i++) {
			if (programs[i] != null) {
				programs[i].dispose();
				programs[i] = null;
			}
		}
		bound = null;
	}

	static private String qualityDefines () {
		boolean featherFixed = false;
		int featherMin = 2, featherMax = 3;
		switch (VECTOR_FEATHER_QUALITY) {
		case 0 -> {
			featherFixed = true;
			featherMin = featherMax = 1;
		}
		case 1 -> {
			featherMin = 1;
			featherMax = 2;
		}
		case 2 -> {
			featherFixed = true;
			featherMax = 2;
		}
		case 4 -> {
			featherFixed = true;
			featherMin = 3;
		}
		case 5 -> featherMax = 4;
		case 6 -> {
			featherFixed = true;
			featherMin = featherMax = 4;
		}
		}
		return "#define VECTOR_AA " + VECTOR_AA + "\n" //
			+ "#define VECTOR_ALPHA_DITHER " + VECTOR_ALPHA_DITHER + "\n" //
			+ "#define VECTOR_COLOR_DITHER " + VECTOR_COLOR_DITHER + "\n" //
			+ "#define VECTOR_FEATHER_FIXED " + featherFixed + "\n" //
			+ "#define VECTOR_FEATHER_MIN " + featherMin + "\n" //
			+ "#define VECTOR_FEATHER_MAX " + featherMax + "\n";
	}

	static private @Null ShaderProgram compiled (ShaderProgram shader) {
		if (shader.isCompiled()) return shader;
		shader.dispose();
		return null;
	}
}
