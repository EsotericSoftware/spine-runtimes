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

import com.badlogic.gdx.Gdx;
import com.badlogic.gdx.graphics.Color;
import com.badlogic.gdx.graphics.Pixmap;
import com.badlogic.gdx.graphics.Pixmap.Blending;
import com.badlogic.gdx.graphics.Pixmap.Format;
import com.badlogic.gdx.graphics.Texture;
import com.badlogic.gdx.graphics.TextureData;
import com.badlogic.gdx.graphics.glutils.ShaderProgram;

/** Loads the programs' shader files and creates the textures bound for unused samplers. */
public class GdxShaders {
	/** Diagnostic build switch forcing mobile shader precision qualifiers to highp. */
	static public final boolean DEBUG_FORCE_HIGHP = false;

	/** Returns a new managed 1x1 texture of the color. */
	static public Texture solidTexture (Color color) {
		return new Texture(new SolidTextureData(Color.rgba8888(color)));
	}

	/** Returns a shader file's source from the classpath resources next to
	 * {@link com.esotericsoftware.spine.render.RenderCommands}, with its includes expanded. */
	static public String shaderSource (String file) {
		return includes(Gdx.files.classpath("com/esotericsoftware/spine/render/" + file).readString());
	}

	/** Replaces each {@code #include "file"} with that shader file's source, eg {@code raster.inc} in a host shader. */
	static public String includes (String source) {
		for (int start; (start = source.indexOf("#include \"")) != -1;) {
			int end = source.indexOf('"', start + 10);
			source = source.substring(0, start) + shaderSource(source.substring(start + 10, end)) + source.substring(end + 1);
		}
		return source;
	}

	/** Compiles a program from shader files without a version directive (GLSL 1.10, ES 1.00), or GLSL 1.50 where desktop core
	 * profiles reject that, throwing with the log on failure.
	 * @param defines Variant defines, one per line. */
	static public ShaderProgram program (String name, String vertexFile, String fragmentFile, String defines) {
		String vertex = shaderSource(vertexFile), fragment = shaderSource(fragmentFile);
		ShaderProgram shader = shaderProgram("", defines, vertex, fragment);
		if (!shader.isCompiled() && GdxCapabilities.desktopGL()) {
			shader.dispose();
			shader = shaderProgram("150", defines, vertex, fragment);
		}
		if (!shader.isCompiled()) {
			String log = shader.getLog();
			shader.dispose();
			throw new IllegalStateException("Error compiling " + name + " shader: " + log);
		}
		return shader;
	}

	/** Returns a program, compiled or not, ignoring {@link ShaderProgram#prependVertexCode} and
	 * {@link ShaderProgram#prependFragmentCode}.
	 * @param version Empty for none. */
	static public ShaderProgram shaderProgram (String version, String defines, String vertex, String fragment) {
		String header = (version.isEmpty() ? "" : "#version " + version + "\n") //
			+ (DEBUG_FORCE_HIGHP ? "#define DEBUG_FORCE_HIGHP\n" : "") + defines;
		String prependVertex = ShaderProgram.prependVertexCode, prependFragment = ShaderProgram.prependFragmentCode;
		ShaderProgram.prependVertexCode = "";
		ShaderProgram.prependFragmentCode = "";
		try {
			return new ShaderProgram(header + vertex, header + fragment);
		} finally {
			ShaderProgram.prependVertexCode = prependVertex;
			ShaderProgram.prependFragmentCode = prependFragment;
		}
	}

	static private class SolidTextureData implements TextureData {
		private final int rgba;

		SolidTextureData (int rgba) {
			this.rgba = rgba;
		}

		public TextureDataType getType () {
			return TextureDataType.Pixmap;
		}

		public boolean isPrepared () {
			return true;
		}

		public void prepare () {
		}

		public Pixmap consumePixmap () {
			var pixmap = new Pixmap(1, 1, Format.RGBA8888);
			pixmap.setBlending(Blending.None);
			pixmap.drawPixel(0, 0, rgba);
			return pixmap;
		}

		public boolean disposePixmap () {
			return true;
		}

		public void consumeCustomData (int target) {
			throw new UnsupportedOperationException();
		}

		public int getWidth () {
			return 1;
		}

		public int getHeight () {
			return 1;
		}

		public Format getFormat () {
			return Format.RGBA8888;
		}

		public boolean useMipMaps () {
			return false;
		}

		public boolean isManaged () {
			return true;
		}
	}
}
