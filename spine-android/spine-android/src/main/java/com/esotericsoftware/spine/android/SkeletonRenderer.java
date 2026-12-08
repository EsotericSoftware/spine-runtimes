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

package com.esotericsoftware.spine.android;

import static com.esotericsoftware.spine.render.RenderCommands.*;

import java.util.Arrays;

import com.badlogic.gdx.math.Matrix4;
import com.badlogic.gdx.math.Vector2;
import com.badlogic.gdx.utils.FloatArray;
import com.badlogic.gdx.utils.IntArray;
import com.badlogic.gdx.utils.IntMap;
import com.badlogic.gdx.utils.ShortArray;
import com.esotericsoftware.spine.BlendMode;
import com.esotericsoftware.spine.Skeleton;
import com.esotericsoftware.spine.render.RenderCommands;
import com.esotericsoftware.spine.render.RenderConfig;
import com.esotericsoftware.spine.render.RenderCompiler;

import android.graphics.Bitmap;
import android.graphics.BitmapShader;
import android.graphics.BlurMaskFilter;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.ColorFilter;
import android.graphics.ColorMatrixColorFilter;
import android.graphics.ComposeShader;
import android.graphics.LinearGradient;
import android.graphics.Matrix;
import android.graphics.Paint;
import android.graphics.Path;
import android.graphics.PorterDuff;
import android.graphics.PorterDuffXfermode;
import android.graphics.RadialGradient;
import android.graphics.RectF;
import android.graphics.Region;
import android.graphics.Shader;
import android.graphics.SweepGradient;
import android.os.Build;
import android.os.SystemClock;

/** Renders a {@link Skeleton}'s current pose to a {@link Canvas}: a {@link RenderCompiler} with {@link RenderConfig#canvas()}
 * emits the pose as {@link RenderCommands}, which {@link #renderToCanvas(Canvas, RenderCommands)} draws. Blend modes Canvas lacks
 * (subtract, linear burn, multiply2, and before API 29 multiply and exclusion) draw as normal. Of the special blend modes Canvas
 * has color burn, color dodge, overlay, soft light, hard light, difference, hue, saturation, color, and luminosity, from API 29.
 * The others use their fallback. A layer with a special blend mode is also drawn where the backdrop is transparent, whatever its
 * spill setting. */
public class SkeletonRenderer {
	static private final int MAX_VERTICES = 32000, FILTERS = 32, COVERAGE_FILTERS = 8, GRADIENTS = 64, COMPOSES = 16,
		MAX_BLURS = 128;
	static private final int LAYER = 0, DIRECT = 1, FOLD = 2;
	/** Feather masks are scaled down so the blur sigma is this many mask pixels. Smaller sigmas blur with a mask filter. */
	static private final float MASK_SIGMA = 2;
	static private final PorterDuffXfermode dstIn = new PorterDuffXfermode(PorterDuff.Mode.DST_IN),
		dstOut = new PorterDuffXfermode(PorterDuff.Mode.DST_OUT);

	private final RenderCompiler compiler;
	private final Matrix4 projection = new Matrix4(), transform = new Matrix4();
	private int frame, viewWidth, viewHeight;
	private float scale = 1;
	private final Matrix view = new Matrix(), viewInverse = new Matrix();

	private final FloatArray vertices = new FloatArray(256), uvs = new FloatArray(256);
	private final IntArray colors = new IntArray(128);
	private final ShortArray indices = new ShortArray(256);
	private int[] colorsCopy = new int[0];
	private AndroidTexture batchTexture;
	private int batchBlend, batchLight, batchDark;

	private final Paint layerPaint = new Paint(), maskPaint = new Paint(), fillPaint = new Paint(Paint.ANTI_ALIAS_FLAG),
		cutPaint = new Paint(Paint.ANTI_ALIAS_FLAG | Paint.FILTER_BITMAP_FLAG), featherPaint = new Paint(Paint.ANTI_ALIAS_FLAG);
	private final Path path = new Path(), maskPath = new Path();
	private final Matrix matrix = new Matrix(), inverse = new Matrix(), scaleMatrix = new Matrix(), featherMatrix = new Matrix(),
		maskToWorld = new Matrix(), pixelsToWorld = new Matrix();
	private final Canvas maskCanvas = new Canvas();
	private Bitmap[] masks = new Bitmap[4];
	private int maskCount;
	private final IntArray groupModes = new IntArray();
	private int foldBlend = -1;
	private float foldAlpha;
	private final RectF bounds = new RectF();
	private final FloatArray groupBounds = new FloatArray();
	private final float[] matrixValues = new float[9], colorValues = new float[20];
	private final int[][] stopColors = new int[MAX_PAINT_STOPS + 1][];
	private final float[][] stopPositions = new float[MAX_PAINT_STOPS + 1][];
	private final long[][] stopColorsPacked = new long[MAX_PAINT_STOPS + 1][];
	private final int[][] decalColors = new int[MAX_PAINT_STOPS + 5][];
	private final float[][] decalPositions = new float[MAX_PAINT_STOPS + 5][];
	private int maskSources;
	private boolean hardware;

	// Color filters by light, dark, and color, replaced round robin.
	private final int[] filterKeys = new int[FILTERS * 3];
	private final ColorFilter[] filters = new ColorFilter[FILTERS];
	private int filterNext;
	// Mask coverage filters by flags, edge center, and softness, replaced round robin.
	private final float[] coverageKeys = new float[COVERAGE_FILTERS * 3];
	private final ColorFilter[] coverageFilters = new ColorFilter[COVERAGE_FILTERS];
	private int coverageNext;
	// Gradient shaders by kind, paint space geometry and stops, light, and dark, replaced round robin.
	private final Shader[] gradients = new Shader[GRADIENTS];
	private final float[][] gradientKeys = new float[GRADIENTS][];
	private final int[] gradientHashes = new int[GRADIENTS], gradientTints = new int[GRADIENTS * 2];
	private int gradientNext;
	// Gradient times image shaders by their shaders, replaced round robin.
	private final Shader[] composes = new Shader[COMPOSES], composeKeys = new Shader[COMPOSES * 2];
	private int composeNext;
	private final Matrix rotation = new Matrix(), imageSpace = new Matrix(), paintInverse = new Matrix();
	private final IntMap<BlurMaskFilter> blurs = new IntMap<BlurMaskFilter>();

	public SkeletonRenderer () {
		RenderConfig config = RenderConfig.canvas();
		config.maxRasterVertices = MAX_VERTICES;
		config.blendModes &= ~(1 << BlendMode.BLEND_SUBTRACT | 1 << BlendMode.BLEND_LINEAR_BURN | 1 << BlendMode.BLEND_MULTIPLY2
			| 1 << BlendMode.BLEND_DARKER_COLOR | 1 << BlendMode.BLEND_LIGHTER_COLOR | 1 << BlendMode.BLEND_VIVID_LIGHT
			| 1 << BlendMode.BLEND_LINEAR_LIGHT | 1 << BlendMode.BLEND_PIN_LIGHT | 1 << BlendMode.BLEND_HARD_MIX
			| 1 << BlendMode.BLEND_DIVIDE);
		if (Build.VERSION.SDK_INT < 29) {
			config.blendModes &= ~(1 << BlendMode.BLEND_MULTIPLY | 1 << BlendMode.BLEND_EXCLUSION);
			config.blendModes &= (1 << BlendMode.BLEND_DARKER_COLOR) - 1; // No special blend modes.
		}
		compiler = new RenderCompiler(config, 0);
		cutPaint.setXfermode(dstOut);
		cutPaint.setColor(Color.BLACK);
	}

	/** Emits the skeleton's current pose, valid until the next render.
	 * @param worldToView The canvas transform from skeleton world coordinates to view pixels.
	 * @param viewWidth The view size in pixels. */
	public RenderCommands render (Skeleton skeleton, Matrix worldToView, int viewWidth, int viewHeight) {
		RenderCompiler compiler = this.compiler;
		compiler.reset();
		compiler.clearOmitted();
		compiler.beginFrame(++frame, SystemClock.uptimeMillis());
		compiler.begin();
		compiler.record(skeleton, null, null);
		float[] v = matrixValues;
		worldToView.getValues(v);
		float[] m = transform.idt().val;
		m[Matrix4.M00] = v[Matrix.MSCALE_X];
		m[Matrix4.M01] = v[Matrix.MSKEW_X];
		m[Matrix4.M03] = v[Matrix.MTRANS_X];
		m[Matrix4.M10] = v[Matrix.MSKEW_Y];
		m[Matrix4.M11] = v[Matrix.MSCALE_Y];
		m[Matrix4.M13] = v[Matrix.MTRANS_Y];
		scale = (float)Math.sqrt(Math.abs(v[Matrix.MSCALE_X] * v[Matrix.MSCALE_Y] - v[Matrix.MSKEW_X] * v[Matrix.MSKEW_Y]));
		view.set(worldToView);
		view.invert(viewInverse);
		this.viewWidth = viewWidth;
		this.viewHeight = viewHeight;
		projection.setToOrtho2D(0, viewHeight, viewWidth, -viewHeight).mul(transform); // View pixels are y down.
		compiler.plan(0, 1, projection, 0, 0, viewWidth, viewHeight);
		compiler.emit();
		return compiler.getCommands();
	}

	/** True if the last {@link #render} omitted content, see {@link RenderCompiler}. */
	public boolean getOmitted () {
		return compiler.getOmitted();
	}

	/** Renders the {@link Skeleton} with its current pose to a {@link Bitmap}.
	 *
	 * @param width The width of the bitmap in pixels.
	 * @param height The height of the bitmap in pixels.
	 * @param bgColor The background color.
	 * @param skeleton The skeleton to render. */
	public Bitmap renderToBitmap (float width, float height, int bgColor, Skeleton skeleton) {
		Vector2 offset = new Vector2(), size = new Vector2();
		skeleton.getBounds(offset, size, new FloatArray());
		RectF bounds = new RectF(offset.x, offset.y, offset.x + size.x, offset.y + size.y);
		float scale = (1 / (bounds.width() > bounds.height() ? bounds.width() / width : bounds.height() / height));

		Bitmap bitmap = Bitmap.createBitmap((int)width, (int)height, Bitmap.Config.ARGB_8888);
		Canvas canvas = new Canvas(bitmap);
		canvas.drawColor(bgColor);
		Matrix transform = new Matrix();
		transform.setTranslate(width / 2, height / 2);
		transform.preScale(scale, -scale);
		transform.preTranslate(-(bounds.left + bounds.width() / 2), -(bounds.top + bounds.height() / 2));
		canvas.concat(transform);
		renderToCanvas(canvas, render(skeleton, transform, (int)width, (int)height));
		return bitmap;
	}

	/** Draws the last section of the commands to a canvas whose matrix is the last render's world to view transform. */
	public void renderToCanvas (Canvas canvas, RenderCommands commands) {
		int[] c = commands.commands, s = commands.sections.items;
		int section = (commands.sections.size / SECTION_SIZE - 1) * SECTION_SIZE;
		float[] values = commands.values;
		maskSources = 0;
		maskCount = 0;
		hardware = canvas.isHardwareAccelerated();
		groupBounds.clear();
		groupModes.clear();
		for (int i = s[section + SECTION_MAIN], n = s[section + SECTION_END]; i < n; i += size(c[i])) {
			switch (c[i]) {
			case DRAW:
				raster(canvas, commands, i);
				source(canvas);
				break;
			case GROUP_BEGIN: {
				flush(canvas);
				int b = c[i + GROUP_BOUNDS], o = c[i + GROUP_COLOR], blend = c[i + GROUP_BLEND];
				int light = rgba(values[o], values[o + 1], values[o + 2], 1),
					dark = rgba(values[o + 4], values[o + 5], values[o + 6], 0);
				float alpha = values[o + 3];
				groupBounds.addAll(values, b, 4);
				int mode = groupMode(commands, i, n, light == -1 && dark == 0, alpha, blend);
				groupModes.add(mode);
				if (mode == FOLD) {
					foldBlend = blend;
					foldAlpha = alpha;
				} else if (mode == LAYER) {
					bounds.set(values[b], values[b + 1], values[b + 2], values[b + 3]);
					layerPaint.setAlpha(Math.round(alpha * 255));
					layerPaint.setColorFilter(light == -1 && dark == 0 ? null : filter(light, dark, -1));
					AndroidTexture.blend(layerPaint, BlendMode.values[blend]);
					canvas.saveLayer(bounds, layerPaint);
				}
				break;
			}
			case GROUP_CLIP: {
				flush(canvas);
				float[] group = groupBounds.items;
				int b = groupBounds.size - 4;
				bounds.set(group[b], group[b + 1], group[b + 2], group[b + 3]);
				boolean inverse = c[i + GROUP_CLIP_INVERSE] != 0, luminance = c[i + GROUP_CLIP_LUMINANCE] != 0;
				int remap = c[i + GROUP_CLIP_REMAP];
				if (!luminance && remap == -1) {
					maskPaint.setXfermode(inverse ? dstOut : dstIn);
					maskPaint.setColorFilter(null);
				} else {
					maskPaint.setXfermode(dstIn);
					maskPaint.setColorFilter(
						coverageFilter(luminance, inverse, remap == -1 ? 0.5f : values[remap], remap == -1 ? 1 : values[remap + 1]));
				}
				canvas.saveLayer(bounds, maskPaint); // A layer: drawing with DST_IN leaves pixels outside the source untouched.
				if (luminance) canvas.drawColor(Color.BLACK); // Opaque, so the filter's straight rgb is premultiplied.
				maskSources = c[i + GROUP_CLIP_COUNT];
				if (maskSources == 0) canvas.restore();
				break;
			}
			case GROUP_END:
				flush(canvas);
				if (groupModes.pop() == LAYER) canvas.restore();
				foldBlend = -1;
				groupBounds.size -= 4;
				break;
			case FILL_PATH:
				flush(canvas);
				fill(canvas, commands, c, i);
				source(canvas);
				break;
			case CLIP_PATH_PUSH:
				flush(canvas);
				path(values, c[i + CLIP_PATH_PATH]);
				canvas.save();
				if (c[i + CLIP_PATH_INVERSE] == 0)
					canvas.clipPath(path);
				else if (Build.VERSION.SDK_INT >= 26)
					canvas.clipOutPath(path);
				else
					canvas.clipPath(path, Region.Op.DIFFERENCE);
				break;
			case CLIP_PATH_POP:
				flush(canvas);
				canvas.restore();
				break;
			case RUN_END:
			case PASS_BEGIN:
			case PASS_END:
				break;
			default:
				throw new IllegalStateException("Unexpected command: " + c[i]);
			}
		}
		flush(canvas);
	}

	/** Returns {@link #DIRECT} when compositing the group is a no-op (untinted, normal, without a clip, with normal members), or
	 * {@link #FOLD} when its one member is a normal draw that can take the group's alpha and blend, else {@link #LAYER}. */
	private int groupMode (RenderCommands commands, int begin, int end, boolean untinted, float alpha, int blend) {
		if (!untinted) return LAYER;
		int[] c = commands.commands;
		int depth = 0, members = 0;
		boolean nested = false;
		loop:
		for (int i = begin + GROUP_BEGIN_SIZE; i < end; i += size(c[i])) {
			int memberBlend;
			switch (c[i]) {
			case GROUP_BEGIN:
				if (depth++ > 0) continue;
				nested = true;
				memberBlend = c[i + GROUP_BLEND];
				break;
			case GROUP_END:
				if (depth-- == 0) break loop;
				continue;
			case GROUP_CLIP:
				if (depth == 0) return LAYER;
				continue;
			case DRAW:
				if (depth > 0) continue;
				memberBlend = commands.states[c[i + DRAW_STATE] + STATE_BLEND];
				break;
			case FILL_PATH:
				if (depth > 0) continue;
				memberBlend = c[i + FILL_PATH_BLEND];
				break;
			default:
				continue;
			}
			if (memberBlend != BlendMode.BLEND_NORMAL) return LAYER;
			members++;
		}
		if (alpha == 1 && blend == BlendMode.BLEND_NORMAL) return DIRECT;
		return members == 1 && !nested ? FOLD : LAYER;
	}

	/** Ends a mask {@code saveLayer} after its last clip source. */
	private void source (Canvas canvas) {
		if (maskSources > 0 && --maskSources == 0) {
			flush(canvas);
			canvas.restore();
		}
	}

	/** Appends a raster draw to the batch. Without a dark color the light color fills the vertex colors; with one a color filter
	 * tints, so the batch also ends when the light color changes. */
	private void raster (Canvas canvas, RenderCommands commands, int d) {
		int[] c = commands.commands;
		Object[] objects = commands.objects;
		AndroidTexture texture = (AndroidTexture)objects[~c[d + DRAW_TEXTURE]];
		int blend = commands.states[c[d + DRAW_STATE] + STATE_BLEND], count = c[d + RASTER_VERTEX_COUNT], floats = count << 1;
		int rgba = c[d + RASTER_LIGHT], dark = c[d + RASTER_DARK] & 0xffffff00;
		if (foldBlend != -1) {
			blend = foldBlend;
			rgba = rgba & ~0xff | Math.round((rgba & 0xff) * foldAlpha);
		}
		int light = dark == 0 ? 0 : rgba | 0xff;
		if (texture != batchTexture || blend != batchBlend || dark != batchDark || light != batchLight
			|| vertices.size + floats > MAX_VERTICES * 2) {
			flush(canvas);
			batchTexture = texture;
			batchBlend = blend;
			batchLight = light;
			batchDark = dark;
		}
		int firstVertex = vertices.size >> 1;
		vertices.addAll((float[])objects[c[d + RASTER_POSITIONS]], c[d + RASTER_POSITION_OFFSET], floats);
		uvs.addAll((float[])objects[c[d + RASTER_UVS]], c[d + RASTER_UV_OFFSET], floats); // The page shader scales UVs to pixels.
		int argb = (rgba & 0xff) << 24 | (dark == 0 ? rgba >>> 8 : 0xffffff), colorStart = colors.size;
		if (argb != -1 || colorStart != 0) { // Batches of white draws have no colors.
			int[] colorItems = colors.setSize(firstVertex + count);
			if (colorStart < firstVertex) Arrays.fill(colorItems, colorStart, firstVertex, -1);
			Arrays.fill(colorItems, firstVertex, firstVertex + count, argb);
		}
		short[] source = (short[])objects[c[d + RASTER_INDICES]];
		int indexCount = c[d + RASTER_INDEX_COUNT], indexStart = indices.size, offset = c[d + RASTER_INDEX_OFFSET];
		short[] indexItems = indices.setSize(indexStart + indexCount);
		if (firstVertex == 0)
			System.arraycopy(source, offset, indexItems, 0, indexCount);
		else {
			for (int i = 0; i < indexCount; i++) // Indices are relative to the draw's first vertex.
				indexItems[indexStart + i] = (short)((source[offset + i] & 0xffff) + firstVertex);
		}
	}

	private void flush (Canvas canvas) {
		if (indices.size == 0) return;
		int[] colors = null;
		if (this.colors.size != 0) {
			colors = this.colors.items;
			if (Build.VERSION.SDK_INT < 29) { // See https://github.com/EsotericSoftware/spine-runtimes/issues/2638
				if (colorsCopy.length < vertices.size) colorsCopy = new int[vertices.size];
				System.arraycopy(colors, 0, colorsCopy, 0, this.colors.size);
				colors = colorsCopy;
			}
		}
		Paint paint = batchTexture.getPaint(batchBlend);
		if (batchDark != 0) paint.setColorFilter(filter(batchLight, batchDark, -1));
		canvas.drawVertices(Canvas.VertexMode.TRIANGLES, vertices.size, vertices.items, 0, uvs.items, 0, colors, 0, indices.items,
			0, indices.size, paint);
		if (batchDark != 0) paint.setColorFilter(null);
		vertices.size = 0;
		uvs.size = 0;
		this.colors.size = 0;
		indices.size = 0;
	}

	private void fill (Canvas canvas, RenderCommands commands, int[] c, int f) {
		float[] values = commands.values;
		path(values, c[f + FILL_PATH_PATH]);
		Paint paint = fillPaint;
		paint.setShader(null);
		paint.setColorFilter(null);
		int blend = c[f + FILL_PATH_BLEND], light = c[f + FILL_PATH_LIGHT], dark = c[f + FILL_PATH_DARK] & 0xffffff00,
			p = c[f + FILL_PATH_PAINT], texture = c[f + FILL_PATH_TEXTURE], image = c[f + FILL_PATH_IMAGE];
		if (foldBlend != -1) {
			blend = foldBlend;
			light = light & ~0xff | Math.round((light & 0xff) * foldAlpha);
		}
		boolean shaded = false;
		AndroidTexture paintTexture = texture == NONE ? null : (AndroidTexture)commands.objects[~texture];
		if (p == -1)
			paint.setColor(tintColor(light, dark, -1));
		else if (image == -1)
			shaded = paint(paint, values, p, paintTexture, light, dark);
		else
			shaded = compose(paint, values, p, image, paintTexture, light, dark);
		int feather = c[f + FILL_PATH_FEATHER];
		if (feather != -1) {
			feather(canvas, paint, shaded, BlendMode.values[blend], values, feather);
			return;
		}
		AndroidTexture.blend(paint, BlendMode.values[blend]);
		if (!shaded)
			canvas.drawPath(path, paint);
		else
			drawPaintSpace(canvas, paint, 0, 0);
	}

	/** Draws a feathered fill. Hardware canvases blur with a mask filter using offscreen textures each frame, so they draw
	 * feathers with downscaled masks. Software canvases do for inner feathers, which cut with a mask, but not outer ones: Skia's
	 * box blur at full size costs less than scaling up a mask with a shader. */
	private void feather (Canvas canvas, Paint paint, boolean shaded, BlendMode blend, float[] values, int feather) {
		float ox = values[feather + 1], oy = values[feather + 2], sigma = FEATHER_SIGMA * values[feather] * scale;
		boolean inner = values[feather + 3] != 0;
		Bitmap mask = null;
		if (sigma >= MASK_SIGMA && (hardware || inner)) {
			mask = mask(sigma, ox, oy, inner);
			if (mask == null) return;
		}
		if (!inner) {
			AndroidTexture.blend(paint, blend);
			canvas.save();
			if (mask != null) {
				if (shaded) local(paint.getShader(), ox, oy, maskToWorld);
				canvas.concat(maskToWorld);
				paint.setFilterBitmap(true);
				canvas.drawBitmap(mask, 0, 0, paint);
			} else {
				pixels(canvas, ox, oy);
				if (shaded) local(paint.getShader(), ox, oy, pixelsToWorld);
				paint.setMaskFilter(blur(sigma));
				canvas.drawPath(path, paint);
				paint.setMaskFilter(null);
			}
			canvas.restore();
			return;
		}
		path.computeBounds(bounds, true);
		float pad = 1 / scale;
		bounds.inset(-pad, -pad);
		AndroidTexture.blend(layerPaint, blend);
		layerPaint.setAlpha(255);
		layerPaint.setColorFilter(null);
		canvas.saveLayer(bounds, layerPaint);
		AndroidTexture.blend(paint, BlendMode.normal);
		if (!shaded)
			canvas.drawPath(path, paint);
		else
			drawPaintSpace(canvas, paint, ox, oy);
		if (mask != null) {
			canvas.concat(maskToWorld);
			canvas.drawBitmap(mask, 0, 0, cutPaint);
		} else {
			pixels(canvas, ox, oy);
			cutPaint.setMaskFilter(blur(sigma));
			canvas.drawPath(path, cutPaint);
			cutPaint.setMaskFilter(null);
		}
		canvas.restore();
	}

	/** Returns an alpha mask of the path moved by the offset and blurred, or null when the feather is outside the view. Sets
	 * {@link #maskToWorld}: a mask draws unscaled, as drawing a bitmap into a rect scales the paint's shader on some backends. */
	private Bitmap mask (float sigma, float ox, float oy, boolean inner) {
		RectF r = bounds;
		path.computeBounds(r, false);
		if (!inner) r.offset(ox, oy);
		view.mapRect(r);
		float pad = inner ? 1 : 3 * sigma + 1;
		float left = Math.max(r.left - pad, 0), top = Math.max(r.top - pad, 0);
		float right = Math.min(r.right + pad, viewWidth), bottom = Math.min(r.bottom + pad, viewHeight);
		if (left >= right || top >= bottom) return null;
		float k = sigma / MASK_SIGMA;
		// Sizes in steps of 16 let hardware canvases reuse the mask's texture.
		Bitmap mask = mask(((int)Math.ceil((right - left) / k) + 15) & ~15, ((int)Math.ceil((bottom - top) / k) + 15) & ~15);
		Matrix m = maskToWorld;
		m.setScale(k, k);
		m.postTranslate(left, top);
		m.postConcat(viewInverse);
		m.invert(featherMatrix);
		featherMatrix.preTranslate(ox, oy);
		path.transform(featherMatrix, maskPath); // In mask pixels: a canvas matrix would scale the blur.
		maskCanvas.setBitmap(mask);
		featherPaint.setMaskFilter(blur(MASK_SIGMA));
		maskCanvas.drawPath(maskPath, featherPaint);
		return mask;
	}

	/** Sets a shader's local matrix to its paint space moved by the offset, in a draw space. */
	private void local (Shader shader, float ox, float oy, Matrix drawToWorld) {
		Matrix local = featherMatrix;
		if (shader instanceof BitmapShader)
			shader.getLocalMatrix(local); // Set by paint.
		else
			local.reset();
		local.postConcat(matrix);
		local.postTranslate(ox, oy);
		drawToWorld.invert(inverse);
		local.postConcat(inverse);
		shader.setLocalMatrix(local);
	}

	/** Concatenates the offset and the view pixel scale and scales the path to view pixels, where blur radii are exact. */
	private void pixels (Canvas canvas, float ox, float oy) {
		canvas.translate(ox, oy);
		canvas.scale(1 / scale, 1 / scale);
		pixelsToWorld.setScale(1 / scale, 1 / scale);
		pixelsToWorld.postTranslate(ox, oy);
		scaleMatrix.setScale(scale, scale);
		path.transform(scaleMatrix);
	}

	/** Draws the path with the paint moved by an offset. It draws in paint space ({@link #matrix} to world), so shaders keep their
	 * local matrix: changing it rebuilds the native shader. */
	private void drawPaintSpace (Canvas canvas, Paint paint, float ox, float oy) {
		Shader shader = paint.getShader();
		if (!(shader instanceof BitmapShader)) shader.setLocalMatrix(null); // Outer feathers set it.
		matrix.postTranslate(ox, oy);
		if (!matrix.invert(inverse)) return;
		path.transform(inverse, maskPath);
		canvas.save();
		canvas.concat(matrix);
		canvas.drawPath(maskPath, paint);
		canvas.restore();
	}

	/** Returns a cleared alpha mask, reused across frames. A frame uses each mask once: hardware canvases upload masks when the
	 * frame syncs. */
	private Bitmap mask (int width, int height) {
		if (maskCount == masks.length) masks = Arrays.copyOf(masks, maskCount << 1);
		Bitmap mask = masks[maskCount];
		if (mask == null || mask.getAllocationByteCount() < width * height) {
			masks[maskCount] = mask = Bitmap.createBitmap(width + 32, height + 32, Bitmap.Config.ALPHA_8);
			mask.reconfigure(width, height, Bitmap.Config.ALPHA_8);
		} else if (mask.getWidth() != width || mask.getHeight() != height) //
			mask.reconfigure(width, height, Bitmap.Config.ALPHA_8);
		maskCount++;
		mask.eraseColor(0);
		return mask;
	}

	/** A blur for a sigma in view pixels, or null when it's too small to show. Cached by radius in 1/16 octave steps, so zooming
	 * allocates only when a radius changes by more than about 4%. */
	private BlurMaskFilter blur (float sigma) {
		float radius = (sigma - 0.5f) / 0.57735f; // Android's radius.
		if (radius < 1 / 32f) return null;
		int key = Math.round((float)Math.log(radius) * (float)(16 / Math.log(2)));
		BlurMaskFilter blur = blurs.get(key);
		if (blur == null) {
			if (blurs.size >= MAX_BLURS) blurs.clear();
			blurs.put(key, blur = new BlurMaskFilter((float)Math.pow(2, key / 16.0), BlurMaskFilter.Blur.NORMAL));
		}
		return blur;
	}

	/** Sets a paint record's color, or its shader, color filter, and alpha. The light alpha is the paint's alpha, so fading shapes
	 * reuse cached shaders and filters. Returns true for a shader, which is in paint space: {@link #matrix} is paint space to
	 * world. */
	private boolean paint (Paint paint, float[] v, int p, AndroidTexture texture, int light, int dark) {
		int kind = (int)v[p];
		if (kind == PAINT_SOLID) {
			paint.setColor(tintColor(light, dark, rgba(v[p + 1], v[p + 2], v[p + 3], v[p + 4])));
			return false;
		}
		affine(matrix, v[p + 1], v[p + 2], v[p + 3], v[p + 4], v[p + 5], v[p + 6]);
		int o = p + 7, alpha = light & 0xff;
		light |= 0xff;
		Shader shader;
		if (kind != PAINT_IMAGE) {
			shader = gradient(v, kind, o, light, dark);
			if (kind == PAINT_CONIC) matrix.preRotate((float)Math.toDegrees(Math.atan2(v[o + 3], v[o + 2])), v[o], v[o + 1]);
		} else {
			shader = image(paint, v, o, texture, null);
			int rgba = rgba(v[o + 12], v[o + 13], v[o + 14], 1);
			if (rgba != -1 || light != -1 || dark != 0) paint.setColorFilter(filter(light, dark, rgba));
			alpha = Math.round(alpha * v[o + 15]);
		}
		paint.setShader(shader);
		paint.setColor(alpha << 24);
		return true;
	}

	/** As {@link #paint} for a gradient paint record times an image paint record, in the gradient's paint space. */
	private boolean compose (Paint paint, float[] v, int gradient, int image, AndroidTexture texture, int light, int dark) {
		affine(matrix, v[gradient + 1], v[gradient + 2], v[gradient + 3], v[gradient + 4], v[gradient + 5], v[gradient + 6]);
		matrix.invert(paintInverse);
		affine(imageSpace, v[image + 1], v[image + 2], v[image + 3], v[image + 4], v[image + 5], v[image + 6]);
		imageSpace.postConcat(paintInverse); // The image's paint space to the gradient's.
		int kind = (int)v[gradient], o = gradient + 7;
		Shader gradientShader = gradient(v, kind, o, -1, 0);
		if (kind == PAINT_CONIC) {
			rotation.setRotate((float)Math.toDegrees(Math.atan2(v[o + 3], v[o + 2])), v[o], v[o + 1]);
			gradientShader.setLocalMatrix(rotation);
		} else
			gradientShader.setLocalMatrix(null);
		Shader imageShader = image(paint, v, image + 7, texture, imageSpace);
		Shader shader = null;
		if (Build.VERSION.SDK_INT >= 28) { // Composes see their shaders' later local matrices.
			for (int i = 0; i < COMPOSES; i++) {
				if (composeKeys[i << 1] == gradientShader && composeKeys[(i << 1) + 1] == imageShader) {
					shader = composes[i];
					break;
				}
			}
		}
		if (shader == null) {
			shader = new ComposeShader(gradientShader, imageShader, PorterDuff.Mode.MULTIPLY);
			int i = composeNext;
			composeNext = (i + 1) % COMPOSES;
			composes[i] = shader;
			composeKeys[i << 1] = gradientShader;
			composeKeys[(i << 1) + 1] = imageShader;
		}
		int alpha = light & 0xff;
		light |= 0xff;
		if (light != -1 || dark != 0) paint.setColorFilter(filter(light, dark, -1));
		paint.setShader(shader);
		paint.setColor(alpha << 24);
		return true;
	}

	/** Returns an image paint record's shader: the region as its own bitmap, so tiles repeat the region.
	 * @param space Maps the image's paint space to the shader's, or null when they're the same. */
	private Shader image (Paint paint, float[] v, int o, AndroidTexture texture, Matrix space) {
		float s0 = v[o + 6], t0 = v[o + 7], s1 = v[o + 8], t1 = v[o + 9];
		AndroidTexture.RegionShader region = texture.region(s0, t0, s1, t1, (int)v[o + 10], (int)v[o + 11]);
		Shader shader = region.shader;
		paint.setFilterBitmap(texture.isLinear());
		// Bitmap pixels to s, t (reversed on an axis where the region's coordinates decrease: a flip), then to paint space.
		Matrix local = inverse;
		affine(local, v[o], v[o + 1], v[o + 2], v[o + 3], v[o + 4], v[o + 5]);
		local.invert(local);
		float sx = 1f / region.width, sy = 1f / region.height, bx = region.borderX * sx, by = region.borderY * sy;
		boolean flipX = s0 > s1, flipY = t0 > t1;
		local.preConcat(affine(scaleMatrix, flipX ? -sx : sx, 0, 0, flipY ? -sy : sy, flipX ? 1 + bx : -bx, flipY ? 1 + by : -by));
		if (space != null) local.postConcat(space);
		shader.setLocalMatrix(local);
		return shader;
	}

	/** Returns a cached gradient shader for a paint record. */
	private Shader gradient (float[] v, int kind, int o, int light, int dark) {
		int stops = o + (kind == PAINT_LINEAR ? 5 : kind == PAINT_FOCAL ? 6 : 4), n = stops + 1 + (int)v[stops] * 5 - o;
		int hash = (kind * 31 + light) * 31 + dark;
		for (int i = o, end = o + n; i < end; i++)
			hash = hash * 31 + Float.floatToRawIntBits(v[i]);
		float[][] keys = gradientKeys;
		int[] tints = gradientTints;
		outer:
		for (int i = 0; i < GRADIENTS; i++) {
			float[] key = keys[i];
			if (gradientHashes[i] != hash || key == null || key.length != n + 1 || key[0] != kind || tints[i << 1] != light
				|| tints[(i << 1) + 1] != dark) continue;
			for (int ii = 0; ii < n; ii++)
				if (key[ii + 1] != v[o + ii]) continue outer;
			return gradients[i];
		}
		Shader shader;
		switch (kind) {
		case PAINT_LINEAR:
			if (v[o + 4] == TILE_NONE && !AndroidTexture.DECAL) { // Extended, see decalColors.
				float dx = v[o + 2] - v[o], dy = v[o + 3] - v[o + 1];
				shader = new LinearGradient(v[o] - dx, v[o + 1] - dy, v[o + 2] + dx, v[o + 3] + dy,
					decalColors(stopColors(v, o + 5, light, dark), true), decalPositions(stopPositions(v, o + 5), true),
					Shader.TileMode.CLAMP);
			} else {
				shader = new LinearGradient(v[o], v[o + 1], v[o + 2], v[o + 3], stopColors(v, o + 5, light, dark),
					stopPositions(v, o + 5), tile(v[o + 4]));
			}
			break;
		case PAINT_RADIAL:
			shader = radial(v[o], v[o + 1], v[o + 2], stopColors(v, o + 4, light, dark), stopPositions(v, o + 4), v[o + 3]);
			break;
		case PAINT_FOCAL: {
			int[] colors = stopColors(v, o + 6, light, dark);
			if (Build.VERSION.SDK_INT >= 31) {
				long[] packed = stopColorsPacked[colors.length];
				if (packed == null) stopColorsPacked[colors.length] = packed = new long[colors.length];
				for (int i = 0; i < colors.length; i++)
					packed[i] = Color.pack(colors[i]);
				shader = new RadialGradient(v[o + 3], v[o + 4], 0, v[o], v[o + 1], v[o + 2], packed, stopPositions(v, o + 6),
					tile(v[o + 5]));
			} else
				shader = radial(v[o], v[o + 1], v[o + 2], colors, stopPositions(v, o + 6), v[o + 5]);
			break;
		}
		default:
			shader = new SweepGradient(v[o], v[o + 1], stopColors(v, o + 4, light, dark), stopPositions(v, o + 4));
		}
		int i = gradientNext;
		gradientNext = (i + 1) % GRADIENTS;
		float[] key = keys[i];
		if (key == null || key.length != n + 1) keys[i] = key = new float[n + 1];
		key[0] = kind;
		System.arraycopy(v, o, key, 1, n);
		gradientHashes[i] = hash;
		tints[i << 1] = light;
		tints[(i << 1) + 1] = dark;
		return gradients[i] = shader;
	}

	/** Sets x' = a x + b y + tx, y' = c x + d y + ty. */
	private Matrix affine (Matrix matrix, float a, float b, float c, float d, float tx, float ty) {
		float[] m = matrixValues;
		m[Matrix.MSCALE_X] = a;
		m[Matrix.MSKEW_X] = b;
		m[Matrix.MTRANS_X] = tx;
		m[Matrix.MSKEW_Y] = c;
		m[Matrix.MSCALE_Y] = d;
		m[Matrix.MTRANS_Y] = ty;
		m[Matrix.MPERSP_0] = 0;
		m[Matrix.MPERSP_1] = 0;
		m[Matrix.MPERSP_2] = 1;
		matrix.setValues(m);
		return matrix;
	}

	/** Loads a path record into {@link #path}. */
	private void path (float[] v, int record) {
		Path path = this.path;
		path.rewind(); // Keeps the storage, sets the fill type to winding.
		int o = record + 1;
		for (int i = 0, n = (int)v[record]; i < n; i++) {
			int kind = (int)v[o], count = (int)v[o + 1], p = o + 2;
			path.moveTo(v[p], v[p + 1]);
			if (kind == PATH_LINES) {
				for (int j = 1; j < count; j++)
					path.lineTo(v[p + j * 2], v[p + j * 2 + 1]);
			} else {
				for (int j = 1; j < count; j += 2)
					path.quadTo(v[p + j * 2], v[p + j * 2 + 1], v[p + j * 2 + 2], v[p + j * 2 + 3]);
			}
			path.close();
			o = p + count * 2;
		}
	}

	/** A color filter that multiplies by a color then tints: straight rgb * light + (1 - rgb) * dark, alpha * light. */
	private ColorFilter filter (int light, int dark, int rgba) {
		int[] keys = filterKeys;
		for (int i = 0; i < FILTERS; i++) {
			int k = i * 3;
			if (filters[i] != null && keys[k] == light && keys[k + 1] == dark && keys[k + 2] == rgba) return filters[i];
		}
		float kr = r(rgba), kg = g(rgba), kb = b(rgba), ka = a(rgba);
		float dr = r(dark), dg = g(dark), db = b(dark);
		float[] m = colorValues;
		Arrays.fill(m, 0);
		m[0] = kr * (r(light) - dr);
		m[4] = dr * 255;
		m[6] = kg * (g(light) - dg);
		m[9] = dg * 255;
		m[12] = kb * (b(light) - db);
		m[14] = db * 255;
		m[18] = ka * a(light);
		int i = filterNext;
		filterNext = (i + 1) % FILTERS;
		keys[i * 3] = light;
		keys[i * 3 + 1] = dark;
		keys[i * 3 + 2] = rgba;
		return filters[i] = new ColorMatrixColorFilter(m);
	}

	/** A color filter whose alpha is a mask's coverage: alpha or luminance, inverse, remapped by its edge center and softness. */
	private ColorFilter coverageFilter (boolean luminance, boolean inverse, float center, float softness) {
		float[] key = coverageKeys;
		float flags = (luminance ? 1 : 0) + (inverse ? 2 : 0);
		for (int i = 0; i < COVERAGE_FILTERS; i++) {
			int k = i * 3;
			if (coverageFilters[i] != null && key[k] == flags && key[k + 1] == center && key[k + 2] == softness)
				return coverageFilters[i];
		}
		float scale = 1 / softness, offset = 0.5f - center * scale, sign = 1;
		if (inverse) {
			offset += scale;
			sign = -1;
		}
		float[] m = colorValues;
		Arrays.fill(m, 0);
		if (luminance) {
			m[15] = sign * scale * LUMINANCE_R;
			m[16] = sign * scale * LUMINANCE_G;
			m[17] = sign * scale * LUMINANCE_B;
		} else
			m[18] = sign * scale;
		m[19] = offset * 255;
		int i = coverageNext;
		coverageNext = (i + 1) % COVERAGE_FILTERS;
		key[i * 3] = flags;
		key[i * 3 + 1] = center;
		key[i * 3 + 2] = softness;
		return coverageFilters[i] = new ColorMatrixColorFilter(m);
	}

	private int[] stopColors (float[] v, int o, int light, int dark) {
		int count = (int)v[o], n = Math.max(count, 2);
		int[] colors = stopColors[n];
		if (colors == null) stopColors[n] = colors = new int[n];
		for (int i = 0; i < count; i++) {
			int s = o + 1 + i * 5;
			colors[i] = tintColor(light, dark, rgba(v[s + 1], v[s + 2], v[s + 3], v[s + 4]));
		}
		if (count == 1) colors[1] = colors[0];
		return colors;
	}

	private float[] stopPositions (float[] v, int o) {
		int count = (int)v[o], n = Math.max(count, 2);
		float[] positions = stopPositions[n];
		if (positions == null) stopPositions[n] = positions = new float[n];
		for (int i = 0; i < count; i++)
			positions[i] = v[o + 1 + i * 5];
		if (count == 1) positions[1] = 1;
		return positions;
	}

	private Shader radial (float cx, float cy, float radius, int[] colors, float[] positions, float tile) {
		if (tile == TILE_NONE) {
			if (radius <= 0) return new LinearGradient(0, 0, 1, 0, 0, 0, Shader.TileMode.CLAMP); // Degenerate: nothing.
			if (!AndroidTexture.DECAL) {
				return new RadialGradient(cx, cy, radius * 2, decalColors(colors, false), decalPositions(positions, false),
					Shader.TileMode.CLAMP);
			}
		}
		return new RadialGradient(cx, cy, Math.max(radius, 1e-6f), colors, positions, tile(tile));
	}

	/** Decal emulated with clamp, for gradients spanning 3 times their t (2 times for radial): the edge stops extend to
	 * transparent hard stops at t 0 and 1. Extended, as Skia takes a clamped t at an end's hard stop from its inner side. Returns
	 * a scratch array. */
	private int[] decalColors (int[] colors, boolean linear) {
		int n = colors.length, first = linear ? 2 : 0, length = n + first + 2;
		int[] decal = decalColors[length];
		if (decal == null) decalColors[length] = decal = new int[length];
		if (linear) {
			decal[0] = 0;
			decal[1] = colors[0];
		}
		System.arraycopy(colors, 0, decal, first, n);
		decal[first + n] = colors[n - 1];
		decal[first + n + 1] = 0;
		return decal;
	}

	private float[] decalPositions (float[] positions, boolean linear) {
		int n = positions.length, first = linear ? 2 : 0, length = n + first + 2;
		float[] decal = decalPositions[length];
		if (decal == null) decalPositions[length] = decal = new float[length];
		float offset = linear ? 1 / 3f : 0, scale = linear ? 1 / 3f : 0.5f;
		if (linear) {
			decal[0] = offset;
			decal[1] = offset;
		}
		for (int i = 0; i < n; i++)
			decal[first + i] = offset + positions[i] * scale;
		decal[first + n] = offset + scale;
		decal[first + n + 1] = offset + scale;
		return decal;
	}

	static private Shader.TileMode tile (float tile) {
		return AndroidTexture.tileMode((int)tile);
	}

	/** Returns ARGB: a straight color tinted by straight light and dark colors. */
	static private int tintColor (int light, int dark, int rgba) {
		float r = r(rgba), g = g(rgba), b = b(rgba);
		return Color.argb(Math.round(a(rgba) * a(light) * 255), Math.round((r * r(light) + (1 - r) * r(dark)) * 255),
			Math.round((g * g(light) + (1 - g) * g(dark)) * 255), Math.round((b * b(light) + (1 - b) * b(dark)) * 255));
	}

	static private int rgba (float r, float g, float b, float a) {
		return Math.round(r * 255) << 24 | Math.round(g * 255) << 16 | Math.round(b * 255) << 8 | Math.round(a * 255);
	}

	static private float r (int rgba) {
		return (rgba >>> 24) / 255f;
	}

	static private float g (int rgba) {
		return (rgba >>> 16 & 0xff) / 255f;
	}

	static private float b (int rgba) {
		return (rgba >>> 8 & 0xff) / 255f;
	}

	static private float a (int rgba) {
		return (rgba & 0xff) / 255f;
	}
}
