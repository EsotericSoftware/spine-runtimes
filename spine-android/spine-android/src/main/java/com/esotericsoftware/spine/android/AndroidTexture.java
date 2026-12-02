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

import com.badlogic.gdx.graphics.Texture;
import com.badlogic.gdx.utils.Array;
import com.esotericsoftware.spine.BlendMode;

import android.graphics.Bitmap;
import android.graphics.BitmapShader;
import android.graphics.Canvas;
import android.graphics.Matrix;
import android.graphics.Paint;
import android.graphics.PorterDuff;
import android.graphics.PorterDuffXfermode;
import android.graphics.Shader;
import android.os.Build;

/** A class holding an {@link Bitmap} of an {@link AndroidTextureAtlas} page image with it's associated blend modes and paints. */
public class AndroidTexture extends Texture {
	/** Shader.TileMode.DECAL needs API 31. Before it, {@code TILE_NONE} is emulated: image regions get a transparent texel border
	 * that clamps, gradients transparent hard stops. */
	static final boolean DECAL = Build.VERSION.SDK_INT >= 31;
	static private final PorterDuffXfermode[] xfermodes = new PorterDuffXfermode[BlendMode.values.length];
	static {
		for (BlendMode blendMode : BlendMode.values)
			xfermodes[blendMode.ordinal()] = new PorterDuffXfermode(porterDuff(blendMode));
	}

	private Bitmap bitmap;
	private final Paint[] paints = new Paint[BlendMode.values.length];
	private final Array<RegionShader> regions = new Array(RegionShader[]::new);
	private boolean linear = true;

	protected AndroidTexture (Bitmap bitmap) {
		super();
		this.bitmap = bitmap;
		BitmapShader shader = new BitmapShader(bitmap, Shader.TileMode.CLAMP, Shader.TileMode.CLAMP);
		Matrix uvs = new Matrix();
		uvs.setScale(1f / bitmap.getWidth(), 1f / bitmap.getHeight());
		shader.setLocalMatrix(uvs);
		for (BlendMode blendMode : BlendMode.values) {
			Paint paint = new Paint(Paint.FILTER_BITMAP_FLAG);
			paint.setShader(shader);
			blend(paint, blendMode);
			paints[blendMode.ordinal()] = paint;
		}
	}

	/** Subtract, linear burn, multiply2, darker color, lighter color, vivid light, linear light, pin light, hard mix, and divide
	 * have no Canvas equivalent and draw as normal. Soft light is the Canvas formula, slightly different from Spine's. */
	static private android.graphics.BlendMode blendMode (BlendMode blendMode) {
		switch (blendMode) {
		case colorBurn:
			return android.graphics.BlendMode.COLOR_BURN;
		case colorDodge:
			return android.graphics.BlendMode.COLOR_DODGE;
		case overlay:
			return android.graphics.BlendMode.OVERLAY;
		case softLight:
			return android.graphics.BlendMode.SOFT_LIGHT;
		case hardLight:
			return android.graphics.BlendMode.HARD_LIGHT;
		case difference:
			return android.graphics.BlendMode.DIFFERENCE;
		case hue:
			return android.graphics.BlendMode.HUE;
		case saturation:
			return android.graphics.BlendMode.SATURATION;
		case color:
			return android.graphics.BlendMode.COLOR;
		case luminosity:
			return android.graphics.BlendMode.LUMINOSITY;
		case additive:
			return android.graphics.BlendMode.PLUS;
		case multiply:
			return android.graphics.BlendMode.MULTIPLY;
		case screen:
			return android.graphics.BlendMode.SCREEN;
		case darken:
			return android.graphics.BlendMode.DARKEN;
		case lighten:
			return android.graphics.BlendMode.LIGHTEN;
		case exclusion:
			return android.graphics.BlendMode.EXCLUSION;
		default:
			return android.graphics.BlendMode.SRC_OVER;
		}
	}

	/** Before API 29: multiply, exclusion, subtract, linear burn, multiply2, and the special blend modes draw as normal. */
	static private PorterDuff.Mode porterDuff (BlendMode blendMode) {
		switch (blendMode) {
		case additive:
			return PorterDuff.Mode.ADD;
		case screen:
			return PorterDuff.Mode.SCREEN;
		case darken:
			return PorterDuff.Mode.DARKEN;
		case lighten:
			return PorterDuff.Mode.LIGHTEN;
		default:
			return PorterDuff.Mode.SRC_OVER;
		}
	}

	/** Sets a paint's blend mode. Modes Canvas lacks draw as normal: the renderer excludes them, see
	 * {@link com.esotericsoftware.spine.render.RenderConfig#blendModes}. */
	static void blend (Paint paint, BlendMode blendMode) {
		if (Build.VERSION.SDK_INT >= 29)
			paint.setBlendMode(blendMode(blendMode));
		else
			paint.setXfermode(xfermodes[blendMode.ordinal()]);
	}

	/** Returns a shader of a region of the page as its own bitmap, so tiles repeat the region, cached until {@link #dispose()}.
	 * @param s0 The region's texture coordinates at one corner, s1 and t1 at the opposite one.
	 * @param tileX A RenderCommands TILE_* mode. */
	RegionShader region (float s0, float t0, float s1, float t1, int tileX, int tileY) {
		int w = bitmap.getWidth(), h = bitmap.getHeight();
		int x = Math.round(Math.min(s0, s1) * w), y = Math.round(Math.min(t0, t1) * h);
		int width = Math.max(1, Math.round(Math.abs(s1 - s0) * w)), height = Math.max(1, Math.round(Math.abs(t1 - t0) * h));
		RegionShader[] items = regions.items;
		for (int i = 0, n = regions.size; i < n; i++) {
			RegionShader region = items[i];
			if (region.x == x && region.y == y && region.width == width && region.height == height && region.tileX == tileX
				&& region.tileY == tileY) return region;
		}
		RegionShader region = new RegionShader();
		region.x = x;
		region.y = y;
		region.width = width;
		region.height = height;
		region.tileX = tileX;
		region.tileY = tileY;
		region.bitmap = Bitmap.createBitmap(bitmap, x, y, width, height);
		if (!DECAL) {
			region.borderX = tileX == TILE_NONE ? 1 : 0;
			region.borderY = tileY == TILE_NONE ? 1 : 0;
			if (region.borderX + region.borderY > 0) {
				Bitmap bordered = Bitmap.createBitmap(width + region.borderX * 2, height + region.borderY * 2,
					Bitmap.Config.ARGB_8888);
				new Canvas(bordered).drawBitmap(region.bitmap, region.borderX, region.borderY, null);
				if (region.bitmap != bitmap) region.bitmap.recycle();
				region.bitmap = bordered;
			}
		}
		region.shader = new BitmapShader(region.bitmap, tileMode(tileX), tileMode(tileY));
		regions.add(region);
		return region;
	}

	public Bitmap getBitmap () {
		return bitmap;
	}

	/** Returns a paint for a {@link BlendMode} ordinal whose shader samples the page at texture coordinates (0 to 1). */
	Paint getPaint (int blendMode) {
		return paints[blendMode];
	}

	/** True to sample bilinearly (the atlas page's linear filter), false for nearest. Default true. */
	public void setLinear (boolean linear) {
		this.linear = linear;
		for (Paint paint : paints)
			paint.setFilterBitmap(linear);
	}

	public boolean isLinear () {
		return linear;
	}

	@Override
	public int getWidth () {
		return bitmap.getWidth();
	}

	@Override
	public int getHeight () {
		return bitmap.getHeight();
	}

	@Override
	public void dispose () {
		RegionShader[] items = regions.items;
		for (int i = 0, n = regions.size; i < n; i++)
			if (items[i].bitmap != bitmap) items[i].bitmap.recycle();
		regions.clear();
		bitmap.recycle();
	}

	/** Returns the shader tile mode for a RenderCommands TILE_* mode. Without {@link #DECAL} none is clamp. */
	static Shader.TileMode tileMode (int tile) {
		if (tile == TILE_REPEAT) return Shader.TileMode.REPEAT;
		if (tile == TILE_REFLECT) return Shader.TileMode.MIRROR;
		if (tile == TILE_NONE && Build.VERSION.SDK_INT >= 31) return Shader.TileMode.DECAL; // Inline for lint's API check.
		return Shader.TileMode.CLAMP;
	}

	static class RegionShader {
		int x, y, width, height, tileX, tileY;
		/** Transparent texels around the region on each side, emulating decal. */
		int borderX, borderY;
		Bitmap bitmap;
		BitmapShader shader;
	}
}
