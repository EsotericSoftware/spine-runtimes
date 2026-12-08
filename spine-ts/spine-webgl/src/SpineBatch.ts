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

import { type Affine2, Color, Matrix4, MathUtils, type TextureRegion } from "@esotericsoftware/spine-core";
import { GL_BLEND, GL_ONE_MINUS_SRC_ALPHA, GL_SRC_ALPHA, GL_TRIANGLES } from "./GL.js";
import type { GLTexture } from "./GLTexture.js";
import { Mesh, VertexAttribute, VertexAttributeType } from "./Mesh.js";
import type { Shader } from "./Shader.js";
import type { ManagedWebGLRenderingContext } from "./WebGL.js";
import { WebGLPrograms } from "./WebGLPrograms.js";
import { WebGLShaders } from "./WebGLShaders.js";

const VERTEX_SIZE = 2 + 1 + 1 + 2, SPRITE_SIZE = 4 * VERTEX_SIZE;

// Reinterprets packed color bits as a float.
const bitsInt = new Int32Array(1), bitsFloat = new Float32Array(bitsInt.buffer);

/** A polygon batch that tints with a light and a dark color (tint black). {@link SkeletonRenderer} renders skeletons with it,
 * and it can draw the application's other content.
 *
 * Vertices are 6 floats: x, y, the light color, the dark color, u, v. Colors are packed as ABGR bytes in a float's
 * bits, see {@link toFloatBits}. The `draw` methods taking 5 float vertices (x, y, color, u, v) have no dark color, so they
 * don't tint black. {@link drawTintBlack} and {@link drawPolygonTintBlack} take vertices with both colors.
 *
 * A polygon or vertex array draw larger than the batch grows it permanently, up to {@link MAX_VERTICES} vertices, else throws.
 *
 * Custom shaders use these names: attributes `a_position`, `a_color` (the light color, alpha packed to at most 254, so scale
 * it by 255/254 as {@link vertexShader} does), `a_dark`, and `a_texCoord0`, and uniforms `u_projTrans` and `u_texture`. They
 * may sample texture units 1-3: 0 is `u_texture` and {@link SkeletonRenderer} uses 4-7. `LINEAR_COLOR` shaders take the dark
 * color's alpha as how additive a vertex is: the batch's dark color has 0 and {@link drawTintBlack} vertices should too.
 *
 * {@link SkeletonRenderer} renders skeletons with premultiplied alpha, so shaders must output premultiplied color for them. A
 * shader using any component of the optional `uniform vec4 u_flags` (an active uniform, not merely declared) must apply x and y,
 * as {@link createDefaultShader} does:
 * - x: 0 for straight textures and output (the application's content, see {@link setPmaDrawing}), 1 for premultiplied textures
 *   and output, 2 to premultiply straight texture samples for premultiplied output.
 * - y: 1 for lighten, 2 for darken, 3 for linear burn, 4 for multiply2, else 0. Lighten and darken blend with `MAX` and `MIN`,
 *   which ignore blend factors, so darken must output `rgb + 1 - alpha`. Linear burn blends with `FUNC_REVERSE_SUBTRACT`, so
 *   must output `alpha - rgb`. Multiply2 doubles the product, so must output `rgb + (1 - alpha) / 2`.
 * - z, w: 0.
 *
 * A shader without `u_flags` must premultiply straight texture samples itself, as vertex colors are always premultiplied, and is
 * replaced for darken, lighten, linear burn, and multiply2 by a built-in shader, without its effects. Without
 * {@link Capabilities.blendMinMax}, darken and lighten blend as normal. These rules apply to
 * {@link SkeletonRenderer.setGroupClipShader | group clip shaders} too, which aren't replaced, so need `u_flags` for darken,
 * lighten, linear burn, and multiply2.
 *
 * The batch owns the GL blend state between {@link begin} and {@link end}. */
export class SpineBatch {
	/** The maximum vertices for the batch and for a single draw. */
	static readonly MAX_VERTICES = 32767;

	readonly context: ManagedWebGLRenderingContext;
	private mesh: Mesh;
	private vertices: Float32Array;
	private triangles: Uint16Array;
	private readonly transformMatrix = new Matrix4();
	private readonly projectionMatrix = new Matrix4();
	private readonly combinedMatrix = new Matrix4();
	private blendingDisabled = false;

	private defaultShader: Shader;
	private shader: Shader;
	private ownsDefaultShader: boolean;

	private vertexIndex = 0;
	private triangleIndex = 0;
	private lastTexture: GLTexture | null = null; // Null forces a switch.
	private flushTexture: GLTexture | null = null;
	private invTexWidth = 0;
	private invTexHeight = 0;
	private drawing = false;
	private blendSrcFunc = GL_SRC_ALPHA;
	private blendSrcFuncAlpha = GL_SRC_ALPHA;
	private blendDstFunc = GL_ONE_MINUS_SRC_ALPHA;
	private blendDstFuncAlpha = GL_ONE_MINUS_SRC_ALPHA;
	private appliedSrc = -2;
	private appliedDst = 0;
	private appliedSrcAlpha = 0;
	private appliedDstAlpha = 0;
	/** @internal */
	pmaMode = 0;
	private appliedPmaMode = 0;
	private preblend = 0;
	private appliedPreblend = 0;
	private blendAmount = 0;

	private readonly light = new Color(1, 1, 1, 1);
	private readonly dark = new Color(0, 0, 0, 1);
	private lightPacked = SpineBatch.toFloatBits(1, 1, 1, 1);
	private darkPacked = 0;

	/** Render calls since the batch was created, unless reset manually. */
	totalRenderCalls = 0;

	/** @param maxVertices Default is 2000.
	 * @param maxTriangles Default is twice the max vertices.
	 * @param defaultShader If null, the batch creates {@link createDefaultShader} and disposes it. A shader passed in isn't
	 *           disposed.
	 * @throws Error If maxVertices is over {@link MAX_VERTICES}. */
	constructor (context: ManagedWebGLRenderingContext, maxVertices = 2000, maxTriangles = maxVertices << 1,
		defaultShader: Shader | null = null) {
		if (maxVertices > SpineBatch.MAX_VERTICES)
			throw new Error(`Can't have more than ${SpineBatch.MAX_VERTICES} vertices per batch: ${maxVertices}`);
		this.context = context;

		this.mesh = SpineBatch.newMesh(context, maxVertices, maxTriangles);
		this.vertices = new Float32Array(maxVertices * VERTEX_SIZE);
		this.triangles = new Uint16Array(maxTriangles * 3);

		this.ownsDefaultShader = defaultShader === null;
		if (defaultShader === null) defaultShader = SpineBatch.createDefaultShader(context);
		this.defaultShader = defaultShader;
		this.shader = defaultShader;

		this.projectionMatrix.ortho2d(0, 0, context.canvas.width, context.canvas.height);
	}

	begin () {
		if (this.drawing) throw new Error("end must be called before begin.");
		const gl = this.context.gl;
		this.context.beginVertexArray();
		gl.depthMask(false);
		this.shader.bind();
		this.setupMatrices();
		if (this.blendingDisabled)
			gl.disable(GL_BLEND);
		else
			gl.enable(GL_BLEND);
		this.appliedSrc = -2;
		this.applyBlend();
		this.drawing = true;
	}

	end () {
		if (!this.drawing) throw new Error("begin must be called before end.");
		if (this.vertexIndex > 0) this.flush();
		const gl = this.context.gl;
		gl.depthMask(true);
		if (!this.blendingDisabled) gl.disable(GL_BLEND);

		this.lastTexture = null;
		this.flushTexture = null;
		this.drawing = false;
		this.context.endVertexArray();
	}

	setColorFrom (tint: Color) {
		this.light.setFromColor(tint);
		this.lightPacked = SpineBatch.toFloatBits(tint.r, tint.g, tint.b, tint.a);
	}

	setColor (r: number, g: number, b: number, a: number) {
		this.light.set(r, g, b, a);
		this.lightPacked = SpineBatch.toFloatBits(r, g, b, a);
	}

	setPackedColor (packedColor: number) {
		SpineBatch.abgr8888ToColor(this.light, packedColor);
		this.lightPacked = packedColor;
	}

	getColor (): Color {
		return this.light;
	}

	getPackedColor (): number {
		return this.lightPacked;
	}

	setDarkColorFrom (tint: Color) {
		this.dark.setFromColor(tint);
		this.darkPacked = SpineBatch.darkBits(SpineBatch.toFloatBits(tint.r, tint.g, tint.b, tint.a));
	}

	setDarkColor (r: number, g: number, b: number, a: number) {
		this.dark.set(r, g, b, a);
		this.darkPacked = SpineBatch.darkBits(SpineBatch.toFloatBits(r, g, b, a));
	}

	setPackedDarkColor (packedColor: number) {
		SpineBatch.abgr8888ToColor(this.dark, packedColor);
		this.darkPacked = SpineBatch.darkBits(packedColor);
	}

	getDarkColor (): Color {
		return this.dark;
	}

	getPackedDarkColor (): number {
		return this.darkPacked;
	}

	/** Draws a rectangle with the bottom left corner at x,y, flipping, scaling, and rotating around the origin, with a part of
	 * the texture in pixels. */
	drawTransformed (texture: GLTexture, x: number, y: number, originX: number, originY: number, width: number, height: number,
		scaleX: number, scaleY: number, rotation: number, srcX: number, srcY: number, srcWidth: number, srcHeight: number,
		flipX: boolean, flipY: boolean) {
		if (!this.drawing) throw new Error("begin must be called before draw.");
		if (texture !== this.lastTexture)
			this.switchTexture(texture);
		else if (this.triangleIndex + 6 > this.triangles.length || this.vertexIndex + SPRITE_SIZE > this.vertices.length) //
			this.flush();

		let u = srcX * this.invTexWidth, v = (srcY + srcHeight) * this.invTexHeight;
		let u2 = (srcX + srcWidth) * this.invTexWidth, v2 = srcY * this.invTexHeight;
		if (flipX) {
			const tmp = u;
			u = u2;
			u2 = tmp;
		}
		if (flipY) {
			const tmp = v;
			v = v2;
			v2 = tmp;
		}
		this.transformedQuad(x, y, originX, originY, width, height, scaleX, scaleY, rotation, u, v, u, v2, u2, v2, u2, v);
	}

	/** Draws a rectangle with the bottom left corner at x,y, flipping, with a part of the texture in pixels. */
	drawSourceFlipped (texture: GLTexture, x: number, y: number, width: number, height: number, srcX: number, srcY: number,
		srcWidth: number, srcHeight: number, flipX: boolean, flipY: boolean) {
		if (!this.drawing) throw new Error("begin must be called before draw.");
		if (texture !== this.lastTexture)
			this.switchTexture(texture);
		else if (this.triangleIndex + 6 > this.triangles.length || this.vertexIndex + SPRITE_SIZE > this.vertices.length) //
			this.flush();

		let u = srcX * this.invTexWidth, v = (srcY + srcHeight) * this.invTexHeight;
		let u2 = (srcX + srcWidth) * this.invTexWidth, v2 = srcY * this.invTexHeight;
		const fx2 = x + width, fy2 = y + height;
		if (flipX) {
			const tmp = u;
			u = u2;
			u2 = tmp;
		}
		if (flipY) {
			const tmp = v;
			v = v2;
			v2 = tmp;
		}
		this.quad(x, y, x, fy2, fx2, fy2, fx2, y, u, v, u, v2, u2, v2, u2, v);
	}

	/** Draws a part of the texture in pixels at its size, with the bottom left corner at x,y. */
	drawSource (texture: GLTexture, x: number, y: number, srcX: number, srcY: number, srcWidth: number, srcHeight: number) {
		if (!this.drawing) throw new Error("begin must be called before draw.");
		if (texture !== this.lastTexture)
			this.switchTexture(texture);
		else if (this.triangleIndex + 6 > this.triangles.length || this.vertexIndex + SPRITE_SIZE > this.vertices.length) //
			this.flush();

		const u = srcX * this.invTexWidth, v = (srcY + srcHeight) * this.invTexHeight;
		const u2 = (srcX + srcWidth) * this.invTexWidth, v2 = srcY * this.invTexHeight;
		const fx2 = x + srcWidth, fy2 = y + srcHeight;
		this.quad(x, y, x, fy2, fx2, fy2, fx2, y, u, v, u, v2, u2, v2, u2, v);
	}

	/** Draws a rectangle with the bottom left corner at x,y with the specified texture coordinates. */
	drawUV (texture: GLTexture, x: number, y: number, width: number, height: number, u: number, v: number, u2: number, v2: number) {
		if (!this.drawing) throw new Error("begin must be called before draw.");
		if (texture !== this.lastTexture)
			this.switchTexture(texture);
		else if (this.triangleIndex + 6 > this.triangles.length || this.vertexIndex + SPRITE_SIZE > this.vertices.length) //
			this.flush();

		const fx2 = x + width, fy2 = y + height;
		this.quad(x, y, x, fy2, fx2, fy2, fx2, y, u, v, u, v2, u2, v2, u2, v);
	}

	/** Draws the texture with the bottom left corner at x,y, stretched to the width and height, by default the texture's size. */
	draw (texture: GLTexture, x: number, y: number, width = texture.getWidth(), height = texture.getHeight()) {
		if (!this.drawing) throw new Error("begin must be called before draw.");
		if (texture !== this.lastTexture)
			this.switchTexture(texture);
		else if (this.triangleIndex + 6 > this.triangles.length || this.vertexIndex + SPRITE_SIZE > this.vertices.length) //
			this.flush();

		const fx2 = x + width, fy2 = y + height;
		this.quad(x, y, x, fy2, fx2, fy2, fx2, y, 0, 1, 0, 0, 1, 0, 1, 1);
	}

	/** Draws polygons using the given vertices and triangles. Each vertex is made up of 6 elements: x, y, lightColor, darkColor,
	 * u, v. The batch's {@link getColor | color} and {@link getDarkColor | dark color} aren't applied. */
	drawPolygonTintBlack (texture: GLTexture, polygonVertices: ArrayLike<number>, verticesOffset: number, verticesCount: number,
		polygonTriangles: ArrayLike<number>, trianglesOffset: number, trianglesCount: number) {
		if (!this.drawing) throw new Error("begin must be called before draw.");

		if (texture !== this.lastTexture)
			this.switchTexture(texture);
		else if (this.triangleIndex + trianglesCount > this.triangles.length || this.vertexIndex + verticesCount > this.vertices.length) //
			this.flush();
		if (verticesCount > this.vertices.length || trianglesCount > this.triangles.length) this.grow(verticesCount, trianglesCount);

		const triangles = this.triangles;
		const vertices = this.vertices;

		let triangleIndex = this.triangleIndex;
		const vertexIndex = this.vertexIndex, startVertex = vertexIndex / VERTEX_SIZE;

		for (let i = trianglesOffset, n = i + trianglesCount; i < n; i++)
			triangles[triangleIndex++] = polygonTriangles[i] + startVertex;
		this.triangleIndex = triangleIndex;

		SpineBatch.copy(polygonVertices, verticesOffset, vertices, vertexIndex, verticesCount);
		this.vertexIndex += verticesCount;
	}

	/** Draws positions and UVs as float pairs with indices from the first vertex and `0xRRGGBBAA` colors.
	 * @internal */
	drawBlock (texture: GLTexture, positions: ArrayLike<number>, positionOffset: number, uvs: ArrayLike<number>, uvOffset: number,
		blockIndices: ArrayLike<number>, indexOffset: number, trianglesCount: number, vertexCount: number, light: number,
		dark: number) {
		if (!this.drawing) throw new Error("begin must be called before draw.");

		const verticesCount = vertexCount * VERTEX_SIZE;
		if (texture !== this.lastTexture)
			this.switchTexture(texture);
		else if (this.triangleIndex + trianglesCount > this.triangles.length || this.vertexIndex + verticesCount > this.vertices.length) //
			this.flush();
		if (verticesCount > this.vertices.length || trianglesCount > this.triangles.length) this.grow(verticesCount, trianglesCount);

		const triangles = this.triangles;
		const vertices = this.vertices;

		let triangleIndex = this.triangleIndex;
		const startVertex = this.vertexIndex / VERTEX_SIZE;
		for (let i = indexOffset, n = i + trianglesCount; i < n; i++)
			triangles[triangleIndex++] = blockIndices[i] + startVertex;
		this.triangleIndex = triangleIndex;

		const lightBits = SpineBatch.abgrFloat(light), darkBits = SpineBatch.abgrFloat(dark);
		let idx = this.vertexIndex, p = positionOffset, u = uvOffset;
		for (let i = 0; i < vertexCount; i++, p += 2, u += 2) {
			vertices[idx++] = positions[p];
			vertices[idx++] = positions[p + 1];
			vertices[idx++] = lightBits;
			vertices[idx++] = darkBits;
			vertices[idx++] = uvs[u];
			vertices[idx++] = uvs[u + 1];
		}
		this.vertexIndex = idx;
	}

	private grow (verticesCount: number, trianglesCount: number) {
		let maxVertices = this.vertices.length / VERTEX_SIZE, maxTriangles = this.triangles.length / 3;
		if (verticesCount > this.vertices.length) {
			const needed = Math.floor((verticesCount + VERTEX_SIZE - 1) / VERTEX_SIZE);
			if (needed > SpineBatch.MAX_VERTICES) throw new Error(`Can't draw more than ${SpineBatch.MAX_VERTICES} vertices: ${needed}`);
			maxVertices = Math.min(SpineBatch.MAX_VERTICES, needed + 256);
			this.vertices = new Float32Array(maxVertices * VERTEX_SIZE);
		}
		if (trianglesCount > this.triangles.length) {
			maxTriangles = Math.floor((trianglesCount + 2) / 3) + 256;
			this.triangles = new Uint16Array(maxTriangles * 3);
		}
		const mesh = SpineBatch.newMesh(this.context, maxVertices, maxTriangles); // Create first: on failure the old mesh remains valid.
		this.mesh.dispose();
		this.mesh = mesh;
	}

	/** Draws polygons using the given vertices and triangles. Each vertex is made up of 5 elements: x, y, color, u, v. The
	 * batch's {@link getColor | color} isn't applied, and there is no dark color. */
	drawPolygon (texture: GLTexture, polygonVertices: ArrayLike<number>, verticesOffset: number, verticesCount: number,
		polygonTriangles: ArrayLike<number>, trianglesOffset: number, trianglesCount: number) {
		if (!this.drawing) throw new Error("begin must be called before draw.");

		const floats = verticesCount / 5 * VERTEX_SIZE;
		if (texture !== this.lastTexture)
			this.switchTexture(texture);
		else if (this.triangleIndex + trianglesCount > this.triangles.length || this.vertexIndex + floats > this.vertices.length) //
			this.flush();
		if (floats > this.vertices.length || trianglesCount > this.triangles.length) this.grow(floats, trianglesCount);

		const triangles = this.triangles;
		const vertices = this.vertices;

		let triangleIndex = this.triangleIndex;
		const startVertex = this.vertexIndex / VERTEX_SIZE;

		for (let i = trianglesOffset, n = i + trianglesCount; i < n; i++)
			triangles[triangleIndex++] = polygonTriangles[i] + startVertex;
		this.triangleIndex = triangleIndex;

		let idx = this.vertexIndex;
		for (let i = verticesOffset, n = verticesOffset + verticesCount; i < n; i += 5) {
			vertices[idx++] = polygonVertices[i];
			vertices[idx++] = polygonVertices[i + 1];
			vertices[idx++] = polygonVertices[i + 2];
			vertices[idx++] = 0;
			vertices[idx++] = polygonVertices[i + 3];
			vertices[idx++] = polygonVertices[i + 4];
		}
		this.vertexIndex = idx;
	}

	/** Draws rectangles using the given vertices. Each rectangle is 4 vertices, each vertex made up of 6 elements: x, y,
	 * lightColor, darkColor, u, v. The batch's {@link getColor | color} and {@link getDarkColor | dark color} aren't applied. */
	drawTintBlack (texture: GLTexture, spriteVertices: ArrayLike<number>, offset: number, count: number) {
		if (!this.drawing) throw new Error("begin must be called before draw.");

		const triangleCount = Math.floor(count / SPRITE_SIZE) * 6;
		if (texture !== this.lastTexture)
			this.switchTexture(texture);
		else if (this.triangleIndex + triangleCount > this.triangles.length || this.vertexIndex + count > this.vertices.length) //
			this.flush();
		if (count > this.vertices.length || triangleCount > this.triangles.length) this.grow(count, triangleCount);

		const vertexIndex = this.vertexIndex;
		this.spriteTriangles(triangleCount);
		SpineBatch.copy(spriteVertices, offset, this.vertices, vertexIndex, count);
		this.vertexIndex += count;
	}

	/** Draws rectangles using the given vertices. Each rectangle is 4 vertices, each vertex made up of 5 elements: x, y, color,
	 * u, v. The batch's {@link getColor | color} isn't applied, and there is no dark color. */
	drawVertices (texture: GLTexture, spriteVertices: ArrayLike<number>, offset: number, count: number) {
		if (!this.drawing) throw new Error("begin must be called before draw.");

		const triangleCount = Math.floor(count / 20) * 6, floats = count / 5 * VERTEX_SIZE;
		if (texture !== this.lastTexture)
			this.switchTexture(texture);
		else if (this.triangleIndex + triangleCount > this.triangles.length || this.vertexIndex + floats > this.vertices.length) //
			this.flush();
		if (floats > this.vertices.length || triangleCount > this.triangles.length) this.grow(floats, triangleCount);

		this.spriteTriangles(triangleCount);
		const vertices = this.vertices;
		let idx = this.vertexIndex;
		for (let i = offset, n = offset + count; i < n; i += 5) {
			vertices[idx++] = spriteVertices[i];
			vertices[idx++] = spriteVertices[i + 1];
			vertices[idx++] = spriteVertices[i + 2];
			vertices[idx++] = 0;
			vertices[idx++] = spriteVertices[i + 3];
			vertices[idx++] = spriteVertices[i + 4];
		}
		this.vertexIndex = idx;
	}

	/** Draws the region with the bottom left corner at x,y, stretched to the width and height, by default the region's size. */
	drawRegion (region: TextureRegion, x: number, y: number, width = region.width, height = region.height) {
		if (!this.drawing) throw new Error("begin must be called before draw.");
		const texture = region.texture as GLTexture;
		if (texture !== this.lastTexture)
			this.switchTexture(texture);
		else if (this.triangleIndex + 6 > this.triangles.length || this.vertexIndex + SPRITE_SIZE > this.vertices.length) //
			this.flush();

		const fx2 = x + width, fy2 = y + height;
		const u = region.u, v = region.v2, u2 = region.u2, v2 = region.v;
		this.quad(x, y, x, fy2, fx2, fy2, fx2, y, u, v, u, v2, u2, v2, u2, v);
	}

	/** Draws the region with the bottom left corner at x,y, scaling and rotating around the origin. */
	drawRegionTransformed (region: TextureRegion, x: number, y: number, originX: number, originY: number, width: number,
		height: number, scaleX: number, scaleY: number, rotation: number) {
		if (!this.drawing) throw new Error("begin must be called before draw.");
		const texture = region.texture as GLTexture;
		if (texture !== this.lastTexture)
			this.switchTexture(texture);
		else if (this.triangleIndex + 6 > this.triangles.length || this.vertexIndex + SPRITE_SIZE > this.vertices.length) //
			this.flush();

		const u = region.u, v = region.v2, u2 = region.u2, v2 = region.v;
		this.transformedQuad(x, y, originX, originY, width, height, scaleX, scaleY, rotation, u, v, u, v2, u2, v2, u2, v);
	}

	/** Draws a region whose image is rotated 90 degrees in its texture, with the bottom left corner at x,y, scaling and rotating
	 * around the origin.
	 * @param clockwise The direction the image is rotated in the texture. */
	drawRegionRotated90 (region: TextureRegion, x: number, y: number, originX: number, originY: number, width: number,
		height: number, scaleX: number, scaleY: number, rotation: number, clockwise: boolean) {
		if (!this.drawing) throw new Error("begin must be called before draw.");
		const texture = region.texture as GLTexture;
		if (texture !== this.lastTexture)
			this.switchTexture(texture);
		else if (this.triangleIndex + 6 > this.triangles.length || this.vertexIndex + SPRITE_SIZE > this.vertices.length) //
			this.flush();

		if (clockwise) {
			this.transformedQuad(x, y, originX, originY, width, height, scaleX, scaleY, rotation, region.u2, region.v2, region.u,
				region.v2, region.u, region.v, region.u2, region.v);
		} else {
			this.transformedQuad(x, y, originX, originY, width, height, scaleX, scaleY, rotation, region.u, region.v, region.u2,
				region.v, region.u2, region.v2, region.u, region.v2);
		}
	}

	/** Draws the region with the width and height transformed by the affine transform. */
	drawRegionAffine (region: TextureRegion, width: number, height: number, transform: Affine2) {
		if (!this.drawing) throw new Error("begin must be called before draw.");
		const texture = region.texture as GLTexture;
		if (texture !== this.lastTexture)
			this.switchTexture(texture);
		else if (this.triangleIndex + 6 > this.triangles.length || this.vertexIndex + SPRITE_SIZE > this.vertices.length) //
			this.flush();

		const x1 = transform.m02;
		const y1 = transform.m12;
		const x2 = transform.m01 * height + transform.m02;
		const y2 = transform.m11 * height + transform.m12;
		const x3 = transform.m00 * width + transform.m01 * height + transform.m02;
		const y3 = transform.m10 * width + transform.m11 * height + transform.m12;
		const x4 = transform.m00 * width + transform.m02;
		const y4 = transform.m10 * width + transform.m12;

		const u = region.u, v = region.v2, u2 = region.u2, v2 = region.v;
		this.quad(x1, y1, x2, y2, x3, y3, x4, y4, u, v, u, v2, u2, v2, u2, v);
	}

	/** Writes a rectangle scaled and rotated around the origin. */
	private transformedQuad (x: number, y: number, originX: number, originY: number, width: number, height: number, scaleX: number,
		scaleY: number, rotation: number, u1: number, v1: number, u2: number, v2: number, u3: number, v3: number, u4: number,
		v4: number) {
		const worldOriginX = x + originX, worldOriginY = y + originY;
		let fx = -originX, fy = -originY, fx2 = width - originX, fy2 = height - originY;

		if (scaleX !== 1 || scaleY !== 1) {
			fx *= scaleX;
			fy *= scaleY;
			fx2 *= scaleX;
			fy2 *= scaleY;
		}

		const p1x = fx, p1y = fy, p2x = fx, p2y = fy2, p3x = fx2, p3y = fy2, p4x = fx2, p4y = fy;
		let x1: number, y1: number, x2: number, y2: number, x3: number, y3: number, x4: number, y4: number;

		if (rotation !== 0) {
			const cos = MathUtils.cosDeg(rotation), sin = MathUtils.sinDeg(rotation);

			x1 = cos * p1x - sin * p1y;
			y1 = sin * p1x + cos * p1y;

			x2 = cos * p2x - sin * p2y;
			y2 = sin * p2x + cos * p2y;

			x3 = cos * p3x - sin * p3y;
			y3 = sin * p3x + cos * p3y;

			x4 = x1 + (x3 - x2);
			y4 = y3 - (y2 - y1);
		} else {
			x1 = p1x;
			y1 = p1y;

			x2 = p2x;
			y2 = p2y;

			x3 = p3x;
			y3 = p3y;

			x4 = p4x;
			y4 = p4y;
		}

		this.quad(x1 + worldOriginX, y1 + worldOriginY, x2 + worldOriginX, y2 + worldOriginY, x3 + worldOriginX, y3 + worldOriginY,
			x4 + worldOriginX, y4 + worldOriginY, u1, v1, u2, v2, u3, v3, u4, v4);
	}

	/** Writes a rectangle's 2 triangles and 4 vertices with the batch's colors. */
	private quad (x1: number, y1: number, x2: number, y2: number, x3: number, y3: number, x4: number, y4: number, u1: number,
		v1: number, u2: number, v2: number, u3: number, v3: number, u4: number, v4: number) {
		this.spriteTriangles(6);

		const vertices = this.vertices;
		const light = this.lightPacked, dark = this.darkPacked;
		let idx = this.vertexIndex;
		vertices[idx++] = x1;
		vertices[idx++] = y1;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u1;
		vertices[idx++] = v1;

		vertices[idx++] = x2;
		vertices[idx++] = y2;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u2;
		vertices[idx++] = v2;

		vertices[idx++] = x3;
		vertices[idx++] = y3;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u3;
		vertices[idx++] = v3;

		vertices[idx++] = x4;
		vertices[idx++] = y4;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u4;
		vertices[idx++] = v4;
		this.vertexIndex = idx;
	}

	/** Writes 2 triangles per rectangle from the next vertex. */
	private spriteTriangles (triangleCount: number) {
		const triangles = this.triangles;
		let triangleIndex = this.triangleIndex;
		let vertex = this.vertexIndex / VERTEX_SIZE;
		for (const n = triangleIndex + triangleCount; triangleIndex < n; triangleIndex += 6, vertex += 4) {
			triangles[triangleIndex] = vertex;
			triangles[triangleIndex + 1] = vertex + 1;
			triangles[triangleIndex + 2] = vertex + 2;
			triangles[triangleIndex + 3] = vertex + 2;
			triangles[triangleIndex + 4] = vertex + 3;
			triangles[triangleIndex + 5] = vertex;
		}
		this.triangleIndex = triangleIndex;
	}

	flush () {
		if (this.vertexIndex === 0) return;

		this.totalRenderCalls++;

		// biome-ignore lint/style/noNonNullAssertion: set by the draw that wrote vertices
		this.bind(this.flushTexture!);
		const mesh = this.mesh;
		mesh.setVertices(this.vertices, 0, this.vertexIndex);
		mesh.setIndices(this.triangles, 0, this.triangleIndex);
		mesh.render(this.shader, GL_TRIANGLES, 0, this.triangleIndex);

		this.vertexIndex = 0;
		this.triangleIndex = 0;
	}

	/** @internal */
	discard () {
		this.vertexIndex = 0;
		this.triangleIndex = 0;
	}

	protected bind (texture: GLTexture) {
		texture.bind();
	}

	disableBlending () {
		if (this.blendingDisabled) return;
		this.flush();
		this.blendingDisabled = true;
		if (this.drawing) this.context.gl.disable(GL_BLEND);
	}

	enableBlending () {
		if (!this.blendingDisabled) return;
		this.flush();
		this.blendingDisabled = false;
		if (this.drawing) this.context.gl.enable(GL_BLEND);
	}

	dispose () {
		this.mesh.dispose();
		if (this.ownsDefaultShader) this.defaultShader.dispose();
	}

	getProjectionMatrix (): Matrix4 {
		return this.projectionMatrix;
	}

	getTransformMatrix (): Matrix4 {
		return this.transformMatrix;
	}

	/** Flushes the batch if drawing. */
	setProjectionMatrix (projection: Matrix4) {
		if (this.drawing) this.flush();
		this.projectionMatrix.set(projection);
		if (this.drawing) this.setupMatrices();
	}

	/** Flushes the batch if drawing. */
	setTransformMatrix (transform: Matrix4) {
		if (this.drawing) this.flush();
		this.transformMatrix.set(transform);
		if (this.drawing) this.setupMatrices();
	}

	/** Whether the application's own drawing through the batch has premultiplied alpha: its textures, vertex colors, and output.
	 * Must match the content for correct dark color tinting. Doesn't change the blend function or affect skeletons. Default is
	 * false. */
	setPmaDrawing (pmaDrawing: boolean) {
		this.setPmaMode(pmaDrawing ? 1 : 0);
	}

	getPmaDrawing (): boolean {
		return this.pmaMode === 1;
	}

	/** @internal */
	setPmaMode (pmaMode: number) {
		this.pmaMode = pmaMode;
		this.pending();
	}

	/** @param blendAmount A special blend mode's, for `u_flags.z`.
	 * @internal */
	setPreblend (preblend: number, blendAmount = 0) {
		if (preblend === this.preblend && blendAmount === this.blendAmount) return;
		this.flush();
		this.preblend = preblend;
		this.blendAmount = blendAmount;
		if (this.drawing) {
			this.shader.bind();
			this.applyFlags();
			this.pending();
		}
	}

	private pending () {
		if (this.pmaMode !== this.appliedPmaMode || this.preblend !== this.appliedPreblend || this.blendSrcFunc !== this.appliedSrc
			|| this.blendDstFunc !== this.appliedDst || this.blendSrcFuncAlpha !== this.appliedSrcAlpha
			|| this.blendDstFuncAlpha !== this.appliedDstAlpha)
			this.lastTexture = null;
		else if (this.lastTexture === null) //
			this.lastTexture = this.flushTexture;
	}

	/** Call after changing the GL blend function directly between {@link begin} and {@link end}, which requires a {@link flush}
	 * first. The next draw applies the batch's blend function again. */
	blendChanged () {
		this.appliedSrc = -2;
		this.pending();
	}

	/** @internal */
	applyPending () {
		if (!this.drawing) return;
		this.flush();
		if (this.appliedPmaMode !== this.pmaMode || this.appliedPreblend !== this.preblend) {
			this.shader.bind();
			this.applyFlags();
		}
		this.applyBlend();
		this.lastTexture = this.flushTexture;
	}

	protected setupMatrices () {
		this.combinedMatrix.set(this.projectionMatrix).multiply(this.transformMatrix);
		this.applyFlags();
		this.shader.setUniformMatrix("u_projTrans", this.combinedMatrix);
		this.shader.setUniformi("u_texture", 0);
	}

	private applyFlags () {
		this.appliedPmaMode = this.pmaMode;
		this.appliedPreblend = this.preblend;
		const location = this.shader.fetchUniformLocation("u_flags", false);
		if (location !== null) this.shader.setUniform4f(location, this.pmaMode, this.preblend, this.blendAmount, 0);
	}

	private applyBlend () {
		if (this.appliedSrc === this.blendSrcFunc && this.appliedDst === this.blendDstFunc && this.appliedSrcAlpha === this.blendSrcFuncAlpha
			&& this.appliedDstAlpha === this.blendDstFuncAlpha) return;
		this.appliedSrc = this.blendSrcFunc;
		this.appliedDst = this.blendDstFunc;
		this.appliedSrcAlpha = this.blendSrcFuncAlpha;
		this.appliedDstAlpha = this.blendDstFuncAlpha;
		if (this.blendSrcFunc !== -1)
			this.context.gl.blendFuncSeparate(this.blendSrcFunc, this.blendDstFunc, this.blendSrcFuncAlpha, this.blendDstFuncAlpha);
	}

	private switchTexture (texture: GLTexture) {
		this.flush();
		if (this.appliedPmaMode !== this.pmaMode || this.appliedPreblend !== this.preblend) {
			this.shader.bind(); // Vector or producer passes may have bound another program.
			this.applyFlags();
		}
		this.applyBlend();
		this.lastTexture = texture;
		this.flushTexture = texture;
		this.invTexWidth = 1 / texture.getWidth();
		this.invTexHeight = 1 / texture.getHeight();
	}

	/** Sets the shader {@link setShader} uses for null, flushing the batch if it's current and drawing. Disposes the replaced
	 * default shader if the batch created it. A shader passed in isn't disposed. */
	setDefaultShader (newDefaultShader: Shader) {
		if (newDefaultShader === this.defaultShader) return;
		const current = this.shader === this.defaultShader;
		const flush = current && this.drawing;
		if (flush) this.flush();
		if (this.ownsDefaultShader) {
			this.ownsDefaultShader = false;
			this.defaultShader.dispose();
		}
		this.defaultShader = newDefaultShader;
		if (current) this.shader = newDefaultShader;
		if (flush) {
			newDefaultShader.bind();
			this.setupMatrices();
		}
	}

	/** Flushes the batch if drawing and the shader changed.
	 * @param newShader If null, the default shader is used. */
	setShader (newShader: Shader | null) {
		if (newShader === null) newShader = this.defaultShader;
		if (this.shader === newShader) return;
		if (this.drawing) {
			this.flush();
			if (this.appliedPreblend !== 0) this.clearPreblend();
		}
		this.shader = newShader;
		if (this.drawing) {
			this.shader.bind();
			this.setupMatrices();
		}
	}

	private clearPreblend () {
		const location = this.shader.fetchUniformLocation("u_flags", false);
		if (location === null) return;
		this.shader.bind();
		this.shader.setUniform4f(location, this.appliedPmaMode, 0, 0, 0);
	}

	getShader (): Shader {
		return this.shader;
	}

	getDefaultShader (): Shader {
		return this.defaultShader;
	}

	/** True when the default shader is the batch's own {@link createDefaultShader}.
	 * @internal */
	isDefaultShaderOwned (): boolean {
		return this.ownsDefaultShader;
	}

	isBlendingEnabled (): boolean {
		return !this.blendingDisabled;
	}

	isDrawing (): boolean {
		return this.drawing;
	}

	setBlendFunction (srcFunc: number, dstFunc: number) {
		this.setBlendFunctionSeparate(srcFunc, dstFunc, srcFunc, dstFunc);
	}

	/** Takes effect at the next draw, which first flushes the batch if the function changed. -1 leaves the GL blend function as it
	 * is. */
	setBlendFunctionSeparate (srcFuncColor: number, dstFuncColor: number, srcFuncAlpha: number, dstFuncAlpha: number) {
		this.blendSrcFunc = srcFuncColor;
		this.blendDstFunc = dstFuncColor;
		this.blendSrcFuncAlpha = srcFuncAlpha;
		this.blendDstFuncAlpha = dstFuncAlpha;
		this.pending();
	}

	getBlendSrcFunc (): number {
		return this.blendSrcFunc;
	}

	getBlendDstFunc (): number {
		return this.blendDstFunc;
	}

	getBlendSrcFuncAlpha (): number {
		return this.blendSrcFuncAlpha;
	}

	getBlendDstFuncAlpha (): number {
		return this.blendDstFuncAlpha;
	}

	private static copy (source: ArrayLike<number>, sourceOffset: number, dest: Float32Array, destOffset: number, count: number) {
		if (source instanceof Float32Array)
			dest.set(source.subarray(sourceOffset, sourceOffset + count), destOffset);
		else {
			for (let i = 0; i < count; i++)
				dest[destOffset + i] = source[sourceOffset + i];
		}
	}

	/** Clears a packed color's alpha, which a dark color doesn't have. */
	private static darkBits (packedColor: number): number {
		bitsFloat[0] = packedColor;
		bitsInt[0] &= 0x00ffffff;
		return bitsFloat[0];
	}

	/** Packs a color to an ABGR packed color float, clearing alpha's low bit so the bits are never a NaN. */
	static toFloatBits (r: number, g: number, b: number, a: number): number {
		bitsInt[0] = (((255 * a) | 0) << 24 | ((255 * b) | 0) << 16 | ((255 * g) | 0) << 8 | ((255 * r) | 0)) & 0xfeffffff;
		return bitsFloat[0];
	}

	/** Packs `0xRRGGBBAA` to an ABGR packed color float, clearing alpha's low bit as {@link toFloatBits} does. */
	static abgrFloat (rgba: number): number {
		bitsInt[0] = ((rgba & 0xff) << 24 | (rgba >>> 8 & 0xff) << 16 | (rgba >>> 16 & 0xff) << 8 | rgba >>> 24) & 0xfeffffff;
		return bitsFloat[0];
	}

	/** Sets the color from an ABGR packed color float. */
	static abgr8888ToColor (color: Color, packedColor: number) {
		bitsFloat[0] = packedColor;
		const c = bitsInt[0];
		color.a = (c >>> 24) / 255;
		color.b = (c >>> 16 & 0xff) / 255;
		color.g = (c >>> 8 & 0xff) / 255;
		color.r = (c & 0xff) / 255;
	}

	private static newMesh (context: ManagedWebGLRenderingContext, maxVertices: number, maxTriangles: number): Mesh {
		return new Mesh(context, false, maxVertices, maxTriangles * 3, //
			new VertexAttribute("a_position", 2), //
			new VertexAttribute("a_color", 4, VertexAttributeType.ColorPacked), //
			new VertexAttribute("a_dark", 4, VertexAttributeType.ColorPacked), //
			new VertexAttribute("a_texCoord0", 2));
	}

	/** Returns a new default shader, `raster.frag` applying `u_flags`.
	 * @param linearColorSpace True for the `LINEAR_COLOR` variant, for {@link RenderConfig.linearColorSpace}. It converts vertex
	 *           colors as premultiplied, so the application's straight content ({@link setPmaDrawing} false) needs opaque vertex
	 *           colors or its own shader. */
	static createDefaultShader (context: ManagedWebGLRenderingContext, linearColorSpace = false): Shader {
		return WebGLShaders.program(context, "tint black batch", "raster.vert", "raster.frag",
			`${WebGLPrograms.BATCH_DEFINES}#define PREBLEND\n${linearColorSpace ? "#define LINEAR_COLOR\n" : ""}`);
	}

	/** The default vertex shader, for custom batch shaders: `raster.vert` with its names mapped to the batch's and alpha scaled
	 * by 255/254. It passes `v_light`, `v_dark`, and `v_textureCoords`, and `v_position` (the clip space position's xyw) when
	 * `WINDOW` is defined. */
	static vertexShader (): string {
		return WebGLPrograms.BATCH_DEFINES + WebGLShaders.shaderSource("raster.vert");
	}
}
