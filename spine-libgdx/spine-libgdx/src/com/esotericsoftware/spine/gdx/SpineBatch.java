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

import static com.badlogic.gdx.Gdx.*;
import static com.badlogic.gdx.graphics.GL20.*;
import static com.esotericsoftware.spine.gdx.GdxShaders.*;
import static com.esotericsoftware.spine.utils.SpineUtils.*;

import com.badlogic.gdx.graphics.Color;
import com.badlogic.gdx.graphics.Mesh;
import com.badlogic.gdx.graphics.Mesh.VertexDataType;
import com.badlogic.gdx.graphics.Texture;
import com.badlogic.gdx.graphics.VertexAttribute;
import com.badlogic.gdx.graphics.VertexAttributes.Usage;
import com.badlogic.gdx.graphics.g2d.Batch;
import com.badlogic.gdx.graphics.g2d.PolygonBatch;
import com.badlogic.gdx.graphics.g2d.PolygonRegion;
import com.badlogic.gdx.graphics.g2d.TextureRegion;
import com.badlogic.gdx.graphics.glutils.ShaderProgram;
import com.badlogic.gdx.math.Affine2;
import com.badlogic.gdx.math.Matrix4;
import com.badlogic.gdx.utils.Null;

/** A {@link PolygonBatch} that tints with a light and a dark color (tint black). {@link SkeletonRenderer} renders skeletons with
 * it, and it can draw the application's other content.
 * <p>
 * The {@link Batch} and {@link PolygonBatch} methods taking float[] vertices have no dark color, so they don't tint black.
 * {@link #drawTintBlack(Texture, float[], int, int)} and {@link #drawTintBlack(Texture, float[], int, int, short[], int, int)}
 * take vertices with both colors.
 * <p>
 * A polygon or vertex array draw larger than the batch grows it permanently, up to {@value #MAX_VERTICES} vertices, else throws
 * {@link IllegalArgumentException}.
 * <p>
 * Custom shaders use libGDX's names, so stock {@link com.badlogic.gdx.graphics.g2d.SpriteBatch} shaders work: attributes
 * {@code a_position}, {@code a_color} (the light color, alpha packed to at most 254, so scale it by 255/254 as
 * {@link #vertexShader()} does), {@code a_dark}, and {@code a_texCoord0}, and uniforms {@code u_projTrans} and {@code u_texture}.
 * They may sample texture units 1-3: 0 is {@code u_texture} and {@link SkeletonRenderer} uses 4-7. {@code LINEAR_COLOR} shaders
 * take the dark color's alpha as how additive a vertex is: the batch's dark color has 0 and
 * {@link #drawTintBlack(Texture, float[], int, int) drawTintBlack} vertices should too.
 * <p>
 * {@link SkeletonRenderer} renders skeletons with premultiplied alpha, so shaders must output premultiplied color for them. A
 * shader using any component of the optional {@code uniform vec4 u_flags} (an active uniform, not merely declared) must apply x
 * and y, as {@link #createDefaultShader()} does:
 * <ul>
 * <li>x: 0 for straight textures and output (the application's content, see {@link #setPmaDrawing(boolean)}), 1 for premultiplied
 * textures and output, 2 to premultiply straight texture samples for premultiplied output.
 * <li>y: 1 for lighten, 2 for darken, 3 for linear burn, 4 for multiply2, else 0. Lighten and darken blend with GL_MAX and
 * GL_MIN, which ignore blend factors, so darken must output {@code rgb + 1 - alpha}. Linear burn blends with
 * GL_FUNC_REVERSE_SUBTRACT, so must output {@code alpha - rgb}. Multiply2 doubles the product, so must output
 * {@code rgb + (1 - alpha) / 2}.
 * <li>z, w: 0.
 * </ul>
 * A shader without {@code u_flags} must premultiply straight texture samples itself, as vertex colors are always premultiplied,
 * and is replaced for darken, lighten, linear burn, and multiply2 by a built-in shader, without its effects. Without
 * {@link com.esotericsoftware.spine.render.Capabilities#blendMinMax}, darken and lighten blend as normal. These rules apply to
 * {@link SkeletonRenderer#setGroupClipShader(ShaderProgram) group clip shaders} too, which aren't replaced, so need
 * {@code u_flags} for darken, lighten, linear burn, and multiply2.
 * <p>
 * The batch owns the GL blend state between {@link #begin()} and {@link #end()}. */
public class SpineBatch implements PolygonBatch {
	static final int VERTEX_SIZE = 2 + 1 + 1 + 2, SPRITE_SIZE = 4 * VERTEX_SIZE;
	/** The maximum vertices for the batch and for a single draw. */
	static public final int MAX_VERTICES = 32767;

	private Mesh mesh;
	private float[] vertices;
	private short[] triangles;
	private final Matrix4 transformMatrix = new Matrix4(), projectionMatrix = new Matrix4(), combinedMatrix = new Matrix4();
	private boolean blendingDisabled;

	private ShaderProgram defaultShader, shader;
	private boolean ownsDefaultShader;

	private int vertexIndex, triangleIndex;
	private @Null Texture lastTexture, flushTexture; // Null lastTexture forces a switch.
	private float invTexWidth = 0, invTexHeight = 0;
	private boolean drawing;
	private int blendSrcFunc = GL_SRC_ALPHA, blendSrcFuncAlpha = GL_SRC_ALPHA;
	private int blendDstFunc = GL_ONE_MINUS_SRC_ALPHA, blendDstFuncAlpha = GL_ONE_MINUS_SRC_ALPHA;
	private int appliedSrc = -2, appliedDst, appliedSrcAlpha, appliedDstAlpha;
	int pmaMode;
	private int appliedPmaMode, preblend, appliedPreblend;
	private float blendAmount;

	private final Color light = new Color(1, 1, 1, 1), dark = new Color(0, 0, 0, 1);
	private float lightPacked = Color.WHITE.toFloatBits(), darkPacked;

	/** Render calls since the batch was created, unless reset manually. */
	public int totalRenderCalls = 0;

	/** Constructs a new batch with 2000 max vertices, 4000 max triangles, and the default shader. */
	public SpineBatch () {
		this(2000);
	}

	/** Constructs a new batch with the specified max vertices, twice that for the max triangles, and the default shader. */
	public SpineBatch (int size) {
		this(size, size << 1, null);
	}

	/** Constructs a new batch with the specified max vertices and max triangles and the default shader. */
	public SpineBatch (int maxVertices, int maxTriangles) {
		this(maxVertices, maxTriangles, null);
	}

	/** Constructs a new batch with the specified max vertices, max triangles, and default shader.
	 * @param defaultShader If null, the batch creates {@link #createDefaultShader()} and disposes it. A shader passed in isn't
	 *           disposed.
	 * @throws IllegalArgumentException If maxVertices is over {@link #MAX_VERTICES}. */
	public SpineBatch (int maxVertices, int maxTriangles, @Null ShaderProgram defaultShader) {
		if (maxVertices > MAX_VERTICES)
			throw new IllegalArgumentException("Can't have more than " + MAX_VERTICES + " vertices per batch: " + maxVertices);

		mesh = newMesh(maxVertices, maxTriangles);
		vertices = new float[maxVertices * VERTEX_SIZE];
		triangles = new short[maxTriangles * 3];

		ownsDefaultShader = defaultShader == null;
		if (ownsDefaultShader) defaultShader = createDefaultShader();
		this.defaultShader = defaultShader;
		shader = defaultShader;

		projectionMatrix.setToOrtho2D(0, 0, graphics.getWidth(), graphics.getHeight());
	}

	public void begin () {
		if (drawing) throw new IllegalStateException("end must be called before begin.");
		gl.glDepthMask(false);
		shader.bind();
		setupMatrices();
		if (blendingDisabled)
			gl.glDisable(GL_BLEND);
		else
			gl.glEnable(GL_BLEND);
		appliedSrc = -2;
		applyBlend();
		drawing = true;
	}

	public void end () {
		if (!drawing) throw new IllegalStateException("begin must be called before end.");
		if (vertexIndex > 0) flush();
		gl.glDepthMask(true);
		if (!blendingDisabled) gl.glDisable(GL_BLEND);

		lastTexture = null;
		flushTexture = null;
		drawing = false;
	}

	public void setColor (Color tint) {
		light.set(tint);
		lightPacked = tint.toFloatBits();
	}

	public void setColor (float r, float g, float b, float a) {
		light.set(r, g, b, a);
		lightPacked = light.toFloatBits();
	}

	public void setPackedColor (float packedColor) {
		Color.abgr8888ToColor(light, packedColor);
		lightPacked = packedColor;
	}

	public Color getColor () {
		return light;
	}

	public float getPackedColor () {
		return lightPacked;
	}

	public void setDarkColor (Color tint) {
		dark.set(tint);
		darkPacked = darkBits(tint.toFloatBits());
	}

	public void setDarkColor (float r, float g, float b, float a) {
		dark.set(r, g, b, a);
		darkPacked = darkBits(dark.toFloatBits());
	}

	public void setPackedDarkColor (float packedColor) {
		Color.abgr8888ToColor(dark, packedColor);
		darkPacked = darkBits(packedColor);
	}

	public Color getDarkColor () {
		return dark;
	}

	public float getPackedDarkColor () {
		return darkPacked;
	}

	/** Draws a polygon region with the bottom left corner at x,y having the width and height of the region. */
	public void draw (PolygonRegion region, float x, float y) {
		if (!drawing) throw new IllegalStateException("begin must be called before draw.");

		short[] regionTriangles = region.getTriangles();
		float[] regionVertices = region.getVertices();
		int regionTrianglesLength = regionTriangles.length, regionVerticesLength = regionVertices.length;
		int verticesCount = (regionVerticesLength >> 1) * VERTEX_SIZE;

		Texture texture = region.getRegion().getTexture();
		if (texture != lastTexture)
			switchTexture(texture);
		else if (triangleIndex + regionTrianglesLength > triangles.length || vertexIndex + verticesCount > vertices.length) //
			flush();
		if (verticesCount > vertices.length || regionTrianglesLength > triangles.length) grow(verticesCount, regionTrianglesLength);

		short[] triangles = this.triangles;
		int triangleIndex = this.triangleIndex, vertexIndex = this.vertexIndex, startVertex = vertexIndex / VERTEX_SIZE;

		for (int i = 0; i < regionTrianglesLength; i++)
			triangles[triangleIndex++] = (short)(regionTriangles[i] + startVertex);
		this.triangleIndex = triangleIndex;

		float[] vertices = this.vertices, textureCoords = region.getTextureCoords();
		float light = this.lightPacked, dark = this.darkPacked;

		for (int i = 0; i < regionVerticesLength; i += 2) {
			vertices[vertexIndex++] = regionVertices[i] + x;
			vertices[vertexIndex++] = regionVertices[i + 1] + y;
			vertices[vertexIndex++] = light;
			vertices[vertexIndex++] = dark;
			vertices[vertexIndex++] = textureCoords[i];
			vertices[vertexIndex++] = textureCoords[i + 1];
		}
		this.vertexIndex = vertexIndex;
	}

	/** Draws a polygon region with the bottom left corner at x,y and stretching the region to cover the given width and height. */
	public void draw (PolygonRegion region, float x, float y, float width, float height) {
		if (!drawing) throw new IllegalStateException("begin must be called before draw.");

		short[] regionTriangles = region.getTriangles();
		float[] regionVertices = region.getVertices();
		int regionTrianglesLength = regionTriangles.length, regionVerticesLength = regionVertices.length;
		int verticesCount = (regionVerticesLength >> 1) * VERTEX_SIZE;
		TextureRegion textureRegion = region.getRegion();

		Texture texture = textureRegion.getTexture();
		if (texture != lastTexture)
			switchTexture(texture);
		else if (triangleIndex + regionTrianglesLength > triangles.length || vertexIndex + verticesCount > vertices.length) //
			flush();
		if (verticesCount > vertices.length || regionTrianglesLength > triangles.length) grow(verticesCount, regionTrianglesLength);

		short[] triangles = this.triangles;
		int triangleIndex = this.triangleIndex, vertexIndex = this.vertexIndex, startVertex = vertexIndex / VERTEX_SIZE;

		for (int i = 0, n = regionTriangles.length; i < n; i++)
			triangles[triangleIndex++] = (short)(regionTriangles[i] + startVertex);
		this.triangleIndex = triangleIndex;

		float[] vertices = this.vertices, textureCoords = region.getTextureCoords();
		float light = this.lightPacked, dark = this.darkPacked;
		float sX = width / textureRegion.getRegionWidth(), sY = height / textureRegion.getRegionHeight();

		for (int i = 0; i < regionVerticesLength; i += 2) {
			vertices[vertexIndex++] = regionVertices[i] * sX + x;
			vertices[vertexIndex++] = regionVertices[i + 1] * sY + y;
			vertices[vertexIndex++] = light;
			vertices[vertexIndex++] = dark;
			vertices[vertexIndex++] = textureCoords[i];
			vertices[vertexIndex++] = textureCoords[i + 1];
		}
		this.vertexIndex = vertexIndex;
	}

	/** Draws the polygon region scaled and rotated with the bottom left corner at x,y and stretching the region to cover the given
	 * width and height. */
	public void draw (PolygonRegion region, float x, float y, float originX, float originY, float width, float height,
		float scaleX, float scaleY, float rotation) {
		if (!drawing) throw new IllegalStateException("begin must be called before draw.");

		short[] regionTriangles = region.getTriangles();
		float[] regionVertices = region.getVertices();
		int regionTrianglesLength = regionTriangles.length, regionVerticesLength = regionVertices.length;
		int verticesCount = (regionVerticesLength >> 1) * VERTEX_SIZE;
		TextureRegion textureRegion = region.getRegion();

		Texture texture = textureRegion.getTexture();
		if (texture != lastTexture)
			switchTexture(texture);
		else if (triangleIndex + regionTrianglesLength > triangles.length || vertexIndex + verticesCount > vertices.length) //
			flush();
		if (verticesCount > vertices.length || regionTrianglesLength > triangles.length) grow(verticesCount, regionTrianglesLength);

		short[] triangles = this.triangles;
		int triangleIndex = this.triangleIndex, vertexIndex = this.vertexIndex, startVertex = vertexIndex / VERTEX_SIZE;

		for (int i = 0; i < regionTrianglesLength; i++)
			triangles[triangleIndex++] = (short)(regionTriangles[i] + startVertex);
		this.triangleIndex = triangleIndex;

		float[] vertices = this.vertices, textureCoords = region.getTextureCoords();
		float light = this.lightPacked, dark = this.darkPacked;
		float worldOriginX = x + originX, worldOriginY = y + originY;
		float sX = width / textureRegion.getRegionWidth(), sY = height / textureRegion.getRegionHeight();
		float cos = cosDeg(rotation), sin = sinDeg(rotation);

		float fx, fy;
		for (int i = 0; i < regionVerticesLength; i += 2) {
			fx = (regionVertices[i] * sX - originX) * scaleX;
			fy = (regionVertices[i + 1] * sY - originY) * scaleY;
			vertices[vertexIndex++] = cos * fx - sin * fy + worldOriginX;
			vertices[vertexIndex++] = sin * fx + cos * fy + worldOriginY;
			vertices[vertexIndex++] = light;
			vertices[vertexIndex++] = dark;
			vertices[vertexIndex++] = textureCoords[i];
			vertices[vertexIndex++] = textureCoords[i + 1];
		}
		this.vertexIndex = vertexIndex;
	}

	public void draw (Texture texture, float x, float y, float originX, float originY, float width, float height, float scaleX,
		float scaleY, float rotation, int srcX, int srcY, int srcWidth, int srcHeight, boolean flipX, boolean flipY) {
		if (!drawing) throw new IllegalStateException("begin must be called before draw.");

		short[] triangles = this.triangles;
		float[] vertices = this.vertices;

		if (texture != lastTexture)
			switchTexture(texture);
		else if (triangleIndex + 6 > triangles.length || vertexIndex + SPRITE_SIZE > vertices.length) //
			flush();

		int triangleIndex = this.triangleIndex, startVertex = vertexIndex / VERTEX_SIZE;
		triangles[triangleIndex++] = (short)startVertex;
		triangles[triangleIndex++] = (short)(startVertex + 1);
		triangles[triangleIndex++] = (short)(startVertex + 2);
		triangles[triangleIndex++] = (short)(startVertex + 2);
		triangles[triangleIndex++] = (short)(startVertex + 3);
		triangles[triangleIndex++] = (short)startVertex;
		this.triangleIndex = triangleIndex;

		float worldOriginX = x + originX, worldOriginY = y + originY;
		float fx = -originX, fy = -originY, fx2 = width - originX, fy2 = height - originY;

		if (scaleX != 1 || scaleY != 1) {
			fx *= scaleX;
			fy *= scaleY;
			fx2 *= scaleX;
			fy2 *= scaleY;
		}

		float p1x = fx, p1y = fy, p2x = fx, p2y = fy2, p3x = fx2, p3y = fy2, p4x = fx2, p4y = fy;
		float x1, y1, x2, y2, x3, y3, x4, y4;

		if (rotation != 0) {
			float cos = cosDeg(rotation), sin = sinDeg(rotation);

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

		x1 += worldOriginX;
		y1 += worldOriginY;
		x2 += worldOriginX;
		y2 += worldOriginY;
		x3 += worldOriginX;
		y3 += worldOriginY;
		x4 += worldOriginX;
		y4 += worldOriginY;

		float u = srcX * invTexWidth, v = (srcY + srcHeight) * invTexHeight;
		float u2 = (srcX + srcWidth) * invTexWidth, v2 = srcY * invTexHeight;

		if (flipX) {
			float tmp = u;
			u = u2;
			u2 = tmp;
		}

		if (flipY) {
			float tmp = v;
			v = v2;
			v2 = tmp;
		}

		float light = this.lightPacked, dark = this.darkPacked;
		int idx = this.vertexIndex;
		vertices[idx++] = x1;
		vertices[idx++] = y1;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u;
		vertices[idx++] = v;

		vertices[idx++] = x2;
		vertices[idx++] = y2;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u;
		vertices[idx++] = v2;

		vertices[idx++] = x3;
		vertices[idx++] = y3;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u2;
		vertices[idx++] = v2;

		vertices[idx++] = x4;
		vertices[idx++] = y4;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u2;
		vertices[idx++] = v;
		this.vertexIndex = idx;
	}

	public void draw (Texture texture, float x, float y, float width, float height, int srcX, int srcY, int srcWidth,
		int srcHeight, boolean flipX, boolean flipY) {
		if (!drawing) throw new IllegalStateException("begin must be called before draw.");

		short[] triangles = this.triangles;
		float[] vertices = this.vertices;

		if (texture != lastTexture)
			switchTexture(texture);
		else if (triangleIndex + 6 > triangles.length || vertexIndex + SPRITE_SIZE > vertices.length) //
			flush();

		int triangleIndex = this.triangleIndex, startVertex = vertexIndex / VERTEX_SIZE;
		triangles[triangleIndex++] = (short)startVertex;
		triangles[triangleIndex++] = (short)(startVertex + 1);
		triangles[triangleIndex++] = (short)(startVertex + 2);
		triangles[triangleIndex++] = (short)(startVertex + 2);
		triangles[triangleIndex++] = (short)(startVertex + 3);
		triangles[triangleIndex++] = (short)startVertex;
		this.triangleIndex = triangleIndex;

		float u = srcX * invTexWidth, v = (srcY + srcHeight) * invTexHeight;
		float u2 = (srcX + srcWidth) * invTexWidth, v2 = srcY * invTexHeight;
		float fx2 = x + width, fy2 = y + height;

		if (flipX) {
			float tmp = u;
			u = u2;
			u2 = tmp;
		}

		if (flipY) {
			float tmp = v;
			v = v2;
			v2 = tmp;
		}

		float light = this.lightPacked, dark = this.darkPacked;
		int idx = this.vertexIndex;
		vertices[idx++] = x;
		vertices[idx++] = y;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u;
		vertices[idx++] = v;

		vertices[idx++] = x;
		vertices[idx++] = fy2;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u;
		vertices[idx++] = v2;

		vertices[idx++] = fx2;
		vertices[idx++] = fy2;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u2;
		vertices[idx++] = v2;

		vertices[idx++] = fx2;
		vertices[idx++] = y;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u2;
		vertices[idx++] = v;
		this.vertexIndex = idx;
	}

	public void draw (Texture texture, float x, float y, int srcX, int srcY, int srcWidth, int srcHeight) {
		if (!drawing) throw new IllegalStateException("begin must be called before draw.");

		short[] triangles = this.triangles;
		float[] vertices = this.vertices;

		if (texture != lastTexture)
			switchTexture(texture);
		else if (triangleIndex + 6 > triangles.length || vertexIndex + SPRITE_SIZE > vertices.length) //
			flush();

		int triangleIndex = this.triangleIndex, startVertex = vertexIndex / VERTEX_SIZE;
		triangles[triangleIndex++] = (short)startVertex;
		triangles[triangleIndex++] = (short)(startVertex + 1);
		triangles[triangleIndex++] = (short)(startVertex + 2);
		triangles[triangleIndex++] = (short)(startVertex + 2);
		triangles[triangleIndex++] = (short)(startVertex + 3);
		triangles[triangleIndex++] = (short)startVertex;
		this.triangleIndex = triangleIndex;

		float u = srcX * invTexWidth, v = (srcY + srcHeight) * invTexHeight;
		float u2 = (srcX + srcWidth) * invTexWidth, v2 = srcY * invTexHeight;
		float fx2 = x + srcWidth, fy2 = y + srcHeight;

		float light = this.lightPacked, dark = this.darkPacked;
		int idx = this.vertexIndex;
		vertices[idx++] = x;
		vertices[idx++] = y;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u;
		vertices[idx++] = v;

		vertices[idx++] = x;
		vertices[idx++] = fy2;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u;
		vertices[idx++] = v2;

		vertices[idx++] = fx2;
		vertices[idx++] = fy2;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u2;
		vertices[idx++] = v2;

		vertices[idx++] = fx2;
		vertices[idx++] = y;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u2;
		vertices[idx++] = v;
		this.vertexIndex = idx;
	}

	public void draw (Texture texture, float x, float y, float width, float height, float u, float v, float u2, float v2) {
		if (!drawing) throw new IllegalStateException("begin must be called before draw.");

		short[] triangles = this.triangles;
		float[] vertices = this.vertices;

		if (texture != lastTexture)
			switchTexture(texture);
		else if (triangleIndex + 6 > triangles.length || vertexIndex + SPRITE_SIZE > vertices.length) //
			flush();

		int triangleIndex = this.triangleIndex, startVertex = vertexIndex / VERTEX_SIZE;
		triangles[triangleIndex++] = (short)startVertex;
		triangles[triangleIndex++] = (short)(startVertex + 1);
		triangles[triangleIndex++] = (short)(startVertex + 2);
		triangles[triangleIndex++] = (short)(startVertex + 2);
		triangles[triangleIndex++] = (short)(startVertex + 3);
		triangles[triangleIndex++] = (short)startVertex;
		this.triangleIndex = triangleIndex;

		float fx2 = x + width, fy2 = y + height;

		float light = this.lightPacked, dark = this.darkPacked;
		int idx = this.vertexIndex;
		vertices[idx++] = x;
		vertices[idx++] = y;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u;
		vertices[idx++] = v;

		vertices[idx++] = x;
		vertices[idx++] = fy2;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u;
		vertices[idx++] = v2;

		vertices[idx++] = fx2;
		vertices[idx++] = fy2;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u2;
		vertices[idx++] = v2;

		vertices[idx++] = fx2;
		vertices[idx++] = y;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u2;
		vertices[idx++] = v;
		this.vertexIndex = idx;
	}

	public void draw (Texture texture, float x, float y) {
		draw(texture, x, y, texture.getWidth(), texture.getHeight());
	}

	public void draw (Texture texture, float x, float y, float width, float height) {
		if (!drawing) throw new IllegalStateException("begin must be called before draw.");

		short[] triangles = this.triangles;
		float[] vertices = this.vertices;

		if (texture != lastTexture)
			switchTexture(texture);
		else if (triangleIndex + 6 > triangles.length || vertexIndex + SPRITE_SIZE > vertices.length) //
			flush();

		int triangleIndex = this.triangleIndex, startVertex = vertexIndex / VERTEX_SIZE;
		triangles[triangleIndex++] = (short)startVertex;
		triangles[triangleIndex++] = (short)(startVertex + 1);
		triangles[triangleIndex++] = (short)(startVertex + 2);
		triangles[triangleIndex++] = (short)(startVertex + 2);
		triangles[triangleIndex++] = (short)(startVertex + 3);
		triangles[triangleIndex++] = (short)startVertex;
		this.triangleIndex = triangleIndex;

		float fx2 = x + width, fy2 = y + height;
		float u = 0, v = 1, u2 = 1, v2 = 0;

		float light = this.lightPacked, dark = this.darkPacked;
		int idx = this.vertexIndex;
		vertices[idx++] = x;
		vertices[idx++] = y;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u;
		vertices[idx++] = v;

		vertices[idx++] = x;
		vertices[idx++] = fy2;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u;
		vertices[idx++] = v2;

		vertices[idx++] = fx2;
		vertices[idx++] = fy2;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u2;
		vertices[idx++] = v2;

		vertices[idx++] = fx2;
		vertices[idx++] = y;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u2;
		vertices[idx++] = v;
		this.vertexIndex = idx;
	}

	/** Draws polygons using the given vertices and triangles. Each vertex is made up of 6 elements: x, y, lightColor, darkColor,
	 * u, v. The batch's {@link #getColor() color} and {@link #getDarkColor() dark color} aren't applied. */
	public void drawTintBlack (Texture texture, float[] polygonVertices, int verticesOffset, int verticesCount,
		short[] polygonTriangles, int trianglesOffset, int trianglesCount) {
		if (!drawing) throw new IllegalStateException("begin must be called before draw.");

		if (texture != lastTexture)
			switchTexture(texture);
		else if (triangleIndex + trianglesCount > triangles.length || vertexIndex + verticesCount > vertices.length) //
			flush();
		if (verticesCount > vertices.length || trianglesCount > triangles.length) grow(verticesCount, trianglesCount);

		short[] triangles = this.triangles;
		float[] vertices = this.vertices;

		int triangleIndex = this.triangleIndex, vertexIndex = this.vertexIndex, startVertex = vertexIndex / VERTEX_SIZE;

		for (int i = trianglesOffset, n = i + trianglesCount; i < n; i++)
			triangles[triangleIndex++] = (short)(polygonTriangles[i] + startVertex);
		this.triangleIndex = triangleIndex;

		System.arraycopy(polygonVertices, verticesOffset, vertices, vertexIndex, verticesCount);
		this.vertexIndex += verticesCount;
	}

	/** Draws positions and UVs as float pairs with indices from the first vertex and {@code 0xRRGGBBAA} colors. */
	void drawTintBlack (Texture texture, float[] positions, int positionOffset, float[] uvs, int uvOffset, short[] blockIndices,
		int indexOffset, int trianglesCount, int vertexCount, int light, int dark) {
		if (!drawing) throw new IllegalStateException("begin must be called before draw.");

		int verticesCount = vertexCount * VERTEX_SIZE;
		if (texture != lastTexture)
			switchTexture(texture);
		else if (triangleIndex + trianglesCount > triangles.length || vertexIndex + verticesCount > vertices.length) //
			flush();
		if (verticesCount > vertices.length || trianglesCount > triangles.length) grow(verticesCount, trianglesCount);

		short[] triangles = this.triangles;
		float[] vertices = this.vertices;

		int triangleIndex = this.triangleIndex, startVertex = vertexIndex / VERTEX_SIZE;
		for (int i = indexOffset, n = i + trianglesCount; i < n; i++)
			triangles[triangleIndex++] = (short)(blockIndices[i] + startVertex);
		this.triangleIndex = triangleIndex;

		float lightBits = abgrFloat(light), darkBits = abgrFloat(dark);
		int idx = vertexIndex, p = positionOffset, u = uvOffset;
		for (int i = 0; i < vertexCount; i++, p += 2, u += 2) {
			vertices[idx++] = positions[p];
			vertices[idx++] = positions[p + 1];
			vertices[idx++] = lightBits;
			vertices[idx++] = darkBits;
			vertices[idx++] = uvs[u];
			vertices[idx++] = uvs[u + 1];
		}
		this.vertexIndex = idx;
	}

	private void grow (int verticesCount, int trianglesCount) {
		int maxVertices = vertices.length / VERTEX_SIZE, maxTriangles = triangles.length / 3;
		if (verticesCount > vertices.length) {
			int needed = (verticesCount + VERTEX_SIZE - 1) / VERTEX_SIZE;
			if (needed > MAX_VERTICES)
				throw new IllegalArgumentException("Can't draw more than " + MAX_VERTICES + " vertices: " + needed);
			maxVertices = Math.min(MAX_VERTICES, needed + 256);
			vertices = new float[maxVertices * VERTEX_SIZE];
		}
		if (trianglesCount > triangles.length) {
			maxTriangles = (trianglesCount + 2) / 3 + 256;
			triangles = new short[maxTriangles * 3];
		}
		Mesh mesh = newMesh(maxVertices, maxTriangles); // Create first: on failure the old mesh remains valid.
		this.mesh.dispose();
		this.mesh = mesh;
	}

	/** Draws polygons using the given vertices and triangles in the {@link PolygonBatch} format. Each vertex is made up of 5
	 * elements: x, y, color, u, v. The batch's {@link #getColor() color} isn't applied, and there is no dark color. */
	public void draw (Texture texture, float[] polygonVertices, int verticesOffset, int verticesCount, short[] polygonTriangles,
		int trianglesOffset, int trianglesCount) {
		if (!drawing) throw new IllegalStateException("begin must be called before draw.");

		int floats = verticesCount / 5 * VERTEX_SIZE;
		if (texture != lastTexture)
			switchTexture(texture);
		else if (triangleIndex + trianglesCount > triangles.length || vertexIndex + floats > vertices.length) //
			flush();
		if (floats > vertices.length || trianglesCount > triangles.length) grow(floats, trianglesCount);

		short[] triangles = this.triangles;
		float[] vertices = this.vertices;

		int triangleIndex = this.triangleIndex, vertexIndex = this.vertexIndex, startVertex = vertexIndex / VERTEX_SIZE;

		for (int i = trianglesOffset, n = i + trianglesCount; i < n; i++)
			triangles[triangleIndex++] = (short)(polygonTriangles[i] + startVertex);
		this.triangleIndex = triangleIndex;

		int idx = this.vertexIndex;
		for (int i = verticesOffset, n = verticesOffset + verticesCount; i < n; i += 5) {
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
	 * lightColor, darkColor, u, v. The batch's {@link #getColor() color} and {@link #getDarkColor() dark color} aren't applied. */
	public void drawTintBlack (Texture texture, float[] spriteVertices, int offset, int count) {
		if (!drawing) throw new IllegalStateException("begin must be called before draw.");

		int triangleCount = count / SPRITE_SIZE * 6;
		if (texture != lastTexture)
			switchTexture(texture);
		else if (triangleIndex + triangleCount > triangles.length || vertexIndex + count > vertices.length) //
			flush();
		if (count > vertices.length || triangleCount > triangles.length) grow(count, triangleCount);

		short[] triangles = this.triangles;
		float[] vertices = this.vertices;

		int vertexIndex = this.vertexIndex, triangleIndex = this.triangleIndex;
		short vertex = (short)(vertexIndex / VERTEX_SIZE);
		for (int n = triangleIndex + triangleCount; triangleIndex < n; triangleIndex += 6, vertex += 4) {
			triangles[triangleIndex] = vertex;
			triangles[triangleIndex + 1] = (short)(vertex + 1);
			triangles[triangleIndex + 2] = (short)(vertex + 2);
			triangles[triangleIndex + 3] = (short)(vertex + 2);
			triangles[triangleIndex + 4] = (short)(vertex + 3);
			triangles[triangleIndex + 5] = vertex;
		}
		this.triangleIndex = triangleIndex;

		System.arraycopy(spriteVertices, offset, vertices, vertexIndex, count);
		this.vertexIndex += count;
	}

	/** Draws rectangles using the given vertices in the {@link Batch} format. Each rectangle is 4 vertices, each vertex made up of
	 * 5 elements: x, y, color, u, v. The batch's {@link #getColor() color} isn't applied, and there is no dark color. */
	public void draw (Texture texture, float[] spriteVertices, int offset, int count) {
		if (!drawing) throw new IllegalStateException("begin must be called before draw.");

		int triangleCount = count / 20 * 6, floats = count / 5 * VERTEX_SIZE;
		if (texture != lastTexture)
			switchTexture(texture);
		else if (triangleIndex + triangleCount > triangles.length || vertexIndex + floats > vertices.length) //
			flush();
		if (floats > vertices.length || triangleCount > triangles.length) grow(floats, triangleCount);

		short[] triangles = this.triangles;
		float[] vertices = this.vertices;

		int vertexIndex = this.vertexIndex, triangleIndex = this.triangleIndex;
		short vertex = (short)(vertexIndex / VERTEX_SIZE);
		for (int n = triangleIndex + triangleCount; triangleIndex < n; triangleIndex += 6, vertex += 4) {
			triangles[triangleIndex] = vertex;
			triangles[triangleIndex + 1] = (short)(vertex + 1);
			triangles[triangleIndex + 2] = (short)(vertex + 2);
			triangles[triangleIndex + 3] = (short)(vertex + 2);
			triangles[triangleIndex + 4] = (short)(vertex + 3);
			triangles[triangleIndex + 5] = vertex;
		}
		this.triangleIndex = triangleIndex;

		int idx = this.vertexIndex;
		for (int i = offset, n = offset + count; i < n; i += 5) {
			vertices[idx++] = spriteVertices[i];
			vertices[idx++] = spriteVertices[i + 1];
			vertices[idx++] = spriteVertices[i + 2];
			vertices[idx++] = 0;
			vertices[idx++] = spriteVertices[i + 3];
			vertices[idx++] = spriteVertices[i + 4];
		}
		this.vertexIndex = idx;
	}

	public void draw (TextureRegion region, float x, float y) {
		draw(region, x, y, region.getRegionWidth(), region.getRegionHeight());
	}

	public void draw (TextureRegion region, float x, float y, float width, float height) {
		if (!drawing) throw new IllegalStateException("begin must be called before draw.");

		short[] triangles = this.triangles;
		float[] vertices = this.vertices;

		Texture texture = region.getTexture();
		if (texture != lastTexture)
			switchTexture(texture);
		else if (triangleIndex + 6 > triangles.length || vertexIndex + SPRITE_SIZE > vertices.length) //
			flush();

		int triangleIndex = this.triangleIndex, startVertex = vertexIndex / VERTEX_SIZE;
		triangles[triangleIndex++] = (short)startVertex;
		triangles[triangleIndex++] = (short)(startVertex + 1);
		triangles[triangleIndex++] = (short)(startVertex + 2);
		triangles[triangleIndex++] = (short)(startVertex + 2);
		triangles[triangleIndex++] = (short)(startVertex + 3);
		triangles[triangleIndex++] = (short)startVertex;
		this.triangleIndex = triangleIndex;

		float fx2 = x + width, fy2 = y + height;
		float u = region.getU(), v = region.getV2(), u2 = region.getU2(), v2 = region.getV();

		float light = this.lightPacked, dark = this.darkPacked;
		int idx = this.vertexIndex;
		vertices[idx++] = x;
		vertices[idx++] = y;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u;
		vertices[idx++] = v;

		vertices[idx++] = x;
		vertices[idx++] = fy2;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u;
		vertices[idx++] = v2;

		vertices[idx++] = fx2;
		vertices[idx++] = fy2;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u2;
		vertices[idx++] = v2;

		vertices[idx++] = fx2;
		vertices[idx++] = y;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u2;
		vertices[idx++] = v;
		this.vertexIndex = idx;
	}

	public void draw (TextureRegion region, float x, float y, float originX, float originY, float width, float height,
		float scaleX, float scaleY, float rotation) {
		if (!drawing) throw new IllegalStateException("begin must be called before draw.");

		short[] triangles = this.triangles;
		float[] vertices = this.vertices;

		Texture texture = region.getTexture();
		if (texture != lastTexture)
			switchTexture(texture);
		else if (triangleIndex + 6 > triangles.length || vertexIndex + SPRITE_SIZE > vertices.length) //
			flush();

		int triangleIndex = this.triangleIndex, startVertex = vertexIndex / VERTEX_SIZE;
		triangles[triangleIndex++] = (short)startVertex;
		triangles[triangleIndex++] = (short)(startVertex + 1);
		triangles[triangleIndex++] = (short)(startVertex + 2);
		triangles[triangleIndex++] = (short)(startVertex + 2);
		triangles[triangleIndex++] = (short)(startVertex + 3);
		triangles[triangleIndex++] = (short)startVertex;
		this.triangleIndex = triangleIndex;

		float worldOriginX = x + originX, worldOriginY = y + originY;
		float fx = -originX, fy = -originY, fx2 = width - originX, fy2 = height - originY;

		if (scaleX != 1 || scaleY != 1) {
			fx *= scaleX;
			fy *= scaleY;
			fx2 *= scaleX;
			fy2 *= scaleY;
		}

		float p1x = fx, p1y = fy, p2x = fx, p2y = fy2, p3x = fx2, p3y = fy2, p4x = fx2, p4y = fy;
		float x1, y1, x2, y2, x3, y3, x4, y4;

		if (rotation != 0) {
			float cos = cosDeg(rotation), sin = sinDeg(rotation);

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

		x1 += worldOriginX;
		y1 += worldOriginY;
		x2 += worldOriginX;
		y2 += worldOriginY;
		x3 += worldOriginX;
		y3 += worldOriginY;
		x4 += worldOriginX;
		y4 += worldOriginY;

		float u = region.getU(), v = region.getV2(), u2 = region.getU2(), v2 = region.getV();

		float light = this.lightPacked, dark = this.darkPacked;
		int idx = this.vertexIndex;
		vertices[idx++] = x1;
		vertices[idx++] = y1;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u;
		vertices[idx++] = v;

		vertices[idx++] = x2;
		vertices[idx++] = y2;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u;
		vertices[idx++] = v2;

		vertices[idx++] = x3;
		vertices[idx++] = y3;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u2;
		vertices[idx++] = v2;

		vertices[idx++] = x4;
		vertices[idx++] = y4;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u2;
		vertices[idx++] = v;
		this.vertexIndex = idx;
	}

	public void draw (TextureRegion region, float x, float y, float originX, float originY, float width, float height,
		float scaleX, float scaleY, float rotation, boolean clockwise) {
		if (!drawing) throw new IllegalStateException("begin must be called before draw.");

		short[] triangles = this.triangles;
		float[] vertices = this.vertices;

		Texture texture = region.getTexture();
		if (texture != lastTexture)
			switchTexture(texture);
		else if (triangleIndex + 6 > triangles.length || vertexIndex + SPRITE_SIZE > vertices.length) //
			flush();

		int triangleIndex = this.triangleIndex, startVertex = vertexIndex / VERTEX_SIZE;
		triangles[triangleIndex++] = (short)startVertex;
		triangles[triangleIndex++] = (short)(startVertex + 1);
		triangles[triangleIndex++] = (short)(startVertex + 2);
		triangles[triangleIndex++] = (short)(startVertex + 2);
		triangles[triangleIndex++] = (short)(startVertex + 3);
		triangles[triangleIndex++] = (short)startVertex;
		this.triangleIndex = triangleIndex;

		float worldOriginX = x + originX, worldOriginY = y + originY;
		float fx = -originX, fy = -originY, fx2 = width - originX, fy2 = height - originY;

		if (scaleX != 1 || scaleY != 1) {
			fx *= scaleX;
			fy *= scaleY;
			fx2 *= scaleX;
			fy2 *= scaleY;
		}

		float p1x = fx, p1y = fy, p2x = fx, p2y = fy2, p3x = fx2, p3y = fy2, p4x = fx2, p4y = fy;
		float x1, y1, x2, y2, x3, y3, x4, y4;

		if (rotation != 0) {
			float cos = cosDeg(rotation), sin = sinDeg(rotation);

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

		x1 += worldOriginX;
		y1 += worldOriginY;
		x2 += worldOriginX;
		y2 += worldOriginY;
		x3 += worldOriginX;
		y3 += worldOriginY;
		x4 += worldOriginX;
		y4 += worldOriginY;

		float u1, v1, u2, v2, u3, v3, u4, v4;
		if (clockwise) {
			u1 = region.getU2();
			v1 = region.getV2();
			u2 = region.getU();
			v2 = region.getV2();
			u3 = region.getU();
			v3 = region.getV();
			u4 = region.getU2();
			v4 = region.getV();
		} else {
			u1 = region.getU();
			v1 = region.getV();
			u2 = region.getU2();
			v2 = region.getV();
			u3 = region.getU2();
			v3 = region.getV2();
			u4 = region.getU();
			v4 = region.getV2();
		}

		float light = this.lightPacked, dark = this.darkPacked;
		int idx = this.vertexIndex;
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

	public void draw (TextureRegion region, float width, float height, Affine2 transform) {
		if (!drawing) throw new IllegalStateException("begin must be called before draw.");

		short[] triangles = this.triangles;
		float[] vertices = this.vertices;

		Texture texture = region.getTexture();
		if (texture != lastTexture)
			switchTexture(texture);
		else if (triangleIndex + 6 > triangles.length || vertexIndex + SPRITE_SIZE > vertices.length) //
			flush();

		int triangleIndex = this.triangleIndex, startVertex = vertexIndex / VERTEX_SIZE;
		triangles[triangleIndex++] = (short)startVertex;
		triangles[triangleIndex++] = (short)(startVertex + 1);
		triangles[triangleIndex++] = (short)(startVertex + 2);
		triangles[triangleIndex++] = (short)(startVertex + 2);
		triangles[triangleIndex++] = (short)(startVertex + 3);
		triangles[triangleIndex++] = (short)startVertex;
		this.triangleIndex = triangleIndex;

		float x1 = transform.m02;
		float y1 = transform.m12;
		float x2 = transform.m01 * height + transform.m02;
		float y2 = transform.m11 * height + transform.m12;
		float x3 = transform.m00 * width + transform.m01 * height + transform.m02;
		float y3 = transform.m10 * width + transform.m11 * height + transform.m12;
		float x4 = transform.m00 * width + transform.m02;
		float y4 = transform.m10 * width + transform.m12;

		float u = region.getU(), v = region.getV2(), u2 = region.getU2(), v2 = region.getV();

		float light = this.lightPacked, dark = this.darkPacked;
		int idx = vertexIndex;
		vertices[idx++] = x1;
		vertices[idx++] = y1;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u;
		vertices[idx++] = v;

		vertices[idx++] = x2;
		vertices[idx++] = y2;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u;
		vertices[idx++] = v2;

		vertices[idx++] = x3;
		vertices[idx++] = y3;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u2;
		vertices[idx++] = v2;

		vertices[idx++] = x4;
		vertices[idx++] = y4;
		vertices[idx++] = light;
		vertices[idx++] = dark;
		vertices[idx++] = u2;
		vertices[idx++] = v;
		vertexIndex = idx;
	}

	public void flush () {
		if (vertexIndex == 0) return;

		totalRenderCalls++;

		bind(flushTexture);
		Mesh mesh = this.mesh;
		mesh.setVertices(vertices, 0, vertexIndex);
		mesh.setIndices(triangles, 0, triangleIndex);
		mesh.render(shader, GL_TRIANGLES, 0, triangleIndex);

		vertexIndex = 0;
		triangleIndex = 0;
	}

	void discard () {
		vertexIndex = 0;
		triangleIndex = 0;
	}

	protected void bind (Texture texture) {
		texture.bind();
	}

	public void disableBlending () {
		if (blendingDisabled) return;
		flush();
		blendingDisabled = true;
		if (drawing) gl.glDisable(GL_BLEND);
	}

	public void enableBlending () {
		if (!blendingDisabled) return;
		flush();
		blendingDisabled = false;
		if (drawing) gl.glEnable(GL_BLEND);
	}

	public void dispose () {
		mesh.dispose();
		if (ownsDefaultShader) defaultShader.dispose();
	}

	public Matrix4 getProjectionMatrix () {
		return projectionMatrix;
	}

	public Matrix4 getTransformMatrix () {
		return transformMatrix;
	}

	/** Flushes the batch if drawing. */
	public void setProjectionMatrix (Matrix4 projection) {
		if (drawing) flush();
		projectionMatrix.set(projection);
		if (drawing) setupMatrices();
	}

	/** Flushes the batch if drawing. */
	public void setTransformMatrix (Matrix4 transform) {
		if (drawing) flush();
		transformMatrix.set(transform);
		if (drawing) setupMatrices();
	}

	/** Whether the application's own drawing through the batch has premultiplied alpha: its textures, vertex colors, and output.
	 * Must match the content for correct dark color tinting. Doesn't change the blend function or affect skeletons. Default is
	 * false. */
	public void setPmaDrawing (boolean pmaDrawing) {
		setPmaMode(pmaDrawing ? 1 : 0);
	}

	public boolean getPmaDrawing () {
		return pmaMode == 1;
	}

	void setPmaMode (int pmaMode) {
		this.pmaMode = pmaMode;
		pending();
	}

	void setPreblend (int preblend) {
		setPreblend(preblend, 0);
	}

	/** @param blendAmount A special blend mode's, for {@code u_flags.z}. */
	void setPreblend (int preblend, float blendAmount) {
		if (preblend == this.preblend && blendAmount == this.blendAmount) return;
		flush();
		this.preblend = preblend;
		this.blendAmount = blendAmount;
		if (drawing) {
			shader.bind();
			applyFlags();
			pending();
		}
	}

	private void pending () {
		if (pmaMode != appliedPmaMode || preblend != appliedPreblend || blendSrcFunc != appliedSrc || blendDstFunc != appliedDst
			|| blendSrcFuncAlpha != appliedSrcAlpha || blendDstFuncAlpha != appliedDstAlpha)
			lastTexture = null;
		else if (lastTexture == null) //
			lastTexture = flushTexture;
	}

	/** Call after changing the GL blend function directly between {@link #begin()} and {@link #end()}, which requires a
	 * {@link #flush()} first. The next draw applies the batch's blend function again. */
	public void blendChanged () {
		appliedSrc = -2;
		pending();
	}

	void applyPending () {
		if (!drawing) return;
		flush();
		if (appliedPmaMode != pmaMode || appliedPreblend != preblend) {
			shader.bind();
			applyFlags();
		}
		applyBlend();
		lastTexture = flushTexture;
	}

	protected void setupMatrices () {
		combinedMatrix.set(projectionMatrix).mul(transformMatrix);
		applyFlags();
		shader.setUniformMatrix("u_projTrans", combinedMatrix);
		shader.setUniformi("u_texture", 0);
	}

	private void applyFlags () {
		appliedPmaMode = pmaMode;
		appliedPreblend = preblend;
		int location = shader.fetchUniformLocation("u_flags", false);
		if (location != -1) shader.setUniformf(location, pmaMode, preblend, blendAmount, 0);
	}

	private void applyBlend () {
		if (appliedSrc == blendSrcFunc && appliedDst == blendDstFunc && appliedSrcAlpha == blendSrcFuncAlpha
			&& appliedDstAlpha == blendDstFuncAlpha) return;
		appliedSrc = blendSrcFunc;
		appliedDst = blendDstFunc;
		appliedSrcAlpha = blendSrcFuncAlpha;
		appliedDstAlpha = blendDstFuncAlpha;
		if (blendSrcFunc != -1) gl.glBlendFuncSeparate(blendSrcFunc, blendDstFunc, blendSrcFuncAlpha, blendDstFuncAlpha);
	}

	private void switchTexture (Texture texture) {
		flush();
		if (appliedPmaMode != pmaMode || appliedPreblend != preblend) {
			shader.bind(); // Vector or producer passes may have bound another program.
			applyFlags();
		}
		applyBlend();
		lastTexture = texture;
		flushTexture = texture;
		invTexWidth = 1.0f / texture.getWidth();
		invTexHeight = 1.0f / texture.getHeight();
	}

	/** Sets the shader {@link #setShader(ShaderProgram)} uses for null, flushing the batch if it's current and drawing. Disposes
	 * the replaced default shader if the batch created it. A shader passed in isn't disposed. */
	public void setDefaultShader (ShaderProgram newDefaultShader) {
		if (newDefaultShader == defaultShader) return;
		boolean current = shader == defaultShader;
		boolean flush = current && drawing;
		if (flush) flush();
		if (ownsDefaultShader) {
			ownsDefaultShader = false;
			defaultShader.dispose();
		}
		defaultShader = newDefaultShader;
		if (current) shader = newDefaultShader;
		if (flush) {
			newDefaultShader.bind();
			setupMatrices();
		}
	}

	/** Flushes the batch if drawing and the shader changed.
	 * @param newShader If null, the default shader is used. */
	public void setShader (@Null ShaderProgram newShader) {
		if (newShader == null) newShader = defaultShader;
		if (shader == newShader) return;
		if (drawing) {
			flush();
			if (appliedPreblend != 0) clearPreblend();
		}
		shader = newShader;
		if (drawing) {
			shader.bind();
			setupMatrices();
		}
	}

	private void clearPreblend () {
		int location = shader.fetchUniformLocation("u_flags", false);
		if (location == -1) return;
		shader.bind();
		shader.setUniformf(location, appliedPmaMode, 0, 0, 0);
	}

	public ShaderProgram getShader () {
		return shader;
	}

	public ShaderProgram getDefaultShader () {
		return defaultShader;
	}

	/** True when the default shader is the batch's own {@link #createDefaultShader()}. */
	boolean ownsDefaultShader () {
		return ownsDefaultShader;
	}

	public boolean isBlendingEnabled () {
		return !blendingDisabled;
	}

	public boolean isDrawing () {
		return drawing;
	}

	public void setBlendFunction (int srcFunc, int dstFunc) {
		setBlendFunctionSeparate(srcFunc, dstFunc, srcFunc, dstFunc);
	}

	/** Takes effect at the next draw, which first flushes the batch if the function changed. -1 leaves the GL blend function as it
	 * is. */
	public void setBlendFunctionSeparate (int srcFuncColor, int dstFuncColor, int srcFuncAlpha, int dstFuncAlpha) {
		blendSrcFunc = srcFuncColor;
		blendDstFunc = dstFuncColor;
		blendSrcFuncAlpha = srcFuncAlpha;
		blendDstFuncAlpha = dstFuncAlpha;
		pending();
	}

	public int getBlendSrcFunc () {
		return blendSrcFunc;
	}

	public int getBlendDstFunc () {
		return blendDstFunc;
	}

	public int getBlendSrcFuncAlpha () {
		return blendSrcFuncAlpha;
	}

	public int getBlendDstFuncAlpha () {
		return blendDstFuncAlpha;
	}

	/** Clears a packed color's alpha, which a dark color doesn't have. */
	static private float darkBits (float packedColor) {
		return Float.intBitsToFloat(Float.floatToRawIntBits(packedColor) & 0x00ffffff);
	}

	/** Packs {@code 0xRRGGBBAA} to libGDX's ABGR packed color float, clearing alpha's low bit as {@link Color#toFloatBits()}
	 * does. */
	static public float abgrFloat (int rgba) {
		return Float.intBitsToFloat(Integer.reverseBytes(rgba) & 0xfeffffff);
	}

	static private Mesh newMesh (int maxVertices, int maxTriangles) {
		VertexAttribute[] attributes = {new VertexAttribute(Usage.Position, 2, "a_position"), //
			new VertexAttribute(Usage.ColorPacked, 4, ShaderProgram.COLOR_ATTRIBUTE), //
			new VertexAttribute(Usage.ColorPacked, 4, "a_dark"), //
			new VertexAttribute(Usage.TextureCoordinates, 2, ShaderProgram.TEXCOORD_ATTRIBUTE + "0")};
		// Not VertexDataType.VertexBufferObjectWithVAO: its IndexBufferObjectSubData updates copy-on-write on tilers.
		if (gl30 != null) return new Mesh(false, maxVertices, maxTriangles * 3, attributes);
		return new Mesh(VertexDataType.VertexArray, false, maxVertices, maxTriangles * 3, attributes);
	}

	/** Returns a new default shader, {@code raster.frag} applying {@code u_flags}. */
	static public ShaderProgram createDefaultShader () {
		return createDefaultShader(false);
	}

	/** @param linearColorSpace True for the {@code LINEAR_COLOR} variant, for
	 *           {@link com.esotericsoftware.spine.render.RenderConfig#linearColorSpace}. It converts vertex colors as
	 *           premultiplied, so the application's straight content ({@link #setPmaDrawing(boolean)} false) needs opaque vertex
	 *           colors or its own shader. */
	static public ShaderProgram createDefaultShader (boolean linearColorSpace) {
		return program("tint black batch", "raster.vert", "raster.frag",
			GdxPrograms.BATCH_DEFINES + "#define PREBLEND\n" + (linearColorSpace ? "#define LINEAR_COLOR\n" : ""));
	}

	/** The default vertex shader, for custom batch shaders: {@code raster.vert} with its names mapped to the batch's and alpha
	 * scaled by 255/254. It passes {@code v_light}, {@code v_dark}, and {@code v_textureCoords}, and {@code v_position} (the clip
	 * space position's xyw) when {@code WINDOW} is defined. */
	static public String vertexShader () {
		return GdxPrograms.BATCH_DEFINES + shaderSource("raster.vert");
	}
}
