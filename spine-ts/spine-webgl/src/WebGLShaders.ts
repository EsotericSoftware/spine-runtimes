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

import type { Color } from "@esotericsoftware/spine-core";
import { GL_RGBA, GL_TEXTURE_2D, GL_UNSIGNED_BYTE } from "./GL.js";
import { GLTexture, type TextureData } from "./GLTexture.js";
import { Shader } from "./Shader.js";
import { ShaderSources } from "./ShaderSources.js";
import type { ManagedWebGLRenderingContext } from "./WebGL.js";

/** Loads the programs' shader files and creates the textures bound for unused samplers. */
// biome-ignore lint/complexity/noStaticOnlyClass: a namespace of shader functions
export class WebGLShaders {
	/** Diagnostic build switch forcing mobile shader precision qualifiers to highp. */
	static readonly DEBUG_FORCE_HIGHP = false;

	/** Returns a new 1x1 texture of the color. */
	static solidTexture (context: ManagedWebGLRenderingContext, color: Color): GLTexture {
		return new GLTexture(context, new SolidTextureData(color));
	}

	/** Returns a shader file's source from {@link ShaderSources}, with its includes expanded. */
	static shaderSource (file: string): string {
		const source = ShaderSources[file];
		if (source === undefined) throw new Error(`Shader file not found: ${file}`);
		return WebGLShaders.includes(source);
	}

	/** Replaces each `#include "file"` with that shader file's source, eg `raster.inc` in a host shader. */
	static includes (source: string): string {
		for (let start: number; (start = source.indexOf("#include \"")) !== -1;) {
			const end = source.indexOf('"', start + 10);
			source = source.substring(0, start) + WebGLShaders.shaderSource(source.substring(start + 10, end)) + source.substring(end + 1);
		}
		return source;
	}

	/** Compiles a program from shader files without a version directive (GLSL ES 1.00), throwing with the log on failure. While
	 * the context is lost it returns the uncompiled shader, which compiles when the context is restored.
	 * @param defines Variant defines, one per line. */
	static program (context: ManagedWebGLRenderingContext, name: string, vertexFile: string, fragmentFile: string, defines: string): Shader {
		const shader = WebGLShaders.shaderProgram(context, "", defines, WebGLShaders.shaderSource(vertexFile),
			WebGLShaders.shaderSource(fragmentFile));
		if (!shader.isCompiled() && !context.gl.isContextLost()) {
			const log = shader.getLog();
			shader.dispose();
			throw new Error(`Error compiling ${name} shader: ${log}`);
		}
		return shader;
	}

	/** Returns a program, compiled or not.
	 * @param version Empty for none. */
	static shaderProgram (context: ManagedWebGLRenderingContext, version: string, defines: string, vertex: string, fragment: string): Shader {
		const header = (version.length === 0 ? "" : `#version ${version}\n`)
			+ (WebGLShaders.DEBUG_FORCE_HIGHP ? "#define DEBUG_FORCE_HIGHP\n" : "") + defines;
		return new Shader(context, header + vertex, header + fragment);
	}
}

class SolidTextureData implements TextureData {
	readonly width = 1;
	readonly height = 1;
	private readonly pixel: Uint8Array;

	constructor (color: Color) {
		this.pixel = new Uint8Array([color.r * 255, color.g * 255, color.b * 255, color.a * 255]);
	}

	upload (context: ManagedWebGLRenderingContext) {
		context.gl.texImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, this.pixel);
	}
}
