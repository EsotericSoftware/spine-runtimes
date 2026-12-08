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

package com.esotericsoftware.spine.vector;

import static com.esotericsoftware.spine.BlendMode.*;
import static com.esotericsoftware.spine.render.RenderCommands.*;
import static com.esotericsoftware.spine.render.RenderSettings.*;
import static com.esotericsoftware.spine.render.RenderSnapshot.*;
import static com.esotericsoftware.spine.utils.SpineUtils.*;
import static com.esotericsoftware.spine.vector.PathPainter.*;

import com.badlogic.gdx.math.Matrix4;

import com.esotericsoftware.spine.render.CommandWriter;
import com.esotericsoftware.spine.render.Metrics;
import com.esotericsoftware.spine.render.RenderCommands;
import com.esotericsoftware.spine.render.RenderCompiler;
import com.esotericsoftware.spine.render.RenderConfig.PathFeathers;
import com.esotericsoftware.spine.render.RenderConfig.Shapes;
import com.esotericsoftware.spine.render.RenderSnapshot;

/** Emits {@link ShapeAttachment} styles as {@link RenderCommands#FILL_PATH} commands for {@link Shapes#PATHS}: the
 * {@link ShapeCompiler} pipeline runs as for GPU shapes, with the binner handing each style's outline to {@link #fill} to map to
 * world space. Driven by {@link RenderCompiler}: its public methods are cross-package plumbing, not a stable API. */
public class PathEmitter extends ShapeCompiler {
	private final PathPainter pathPainter;
	private CommandWriter out;
	private float reach;
	private boolean pmaColors;
	private int fills, blend = -1, evictFrame;

	/** @param omitFeathers True to omit feathered styles, see {@link PathFeathers#OMIT}. */
	public PathEmitter (Metrics metrics, boolean omitFeathers) {
		this(new Binner(), metrics, omitFeathers);
	}

	private PathEmitter (Binner binner, Metrics metrics, boolean omitFeathers) {
		super(binner, new PathPainter(binner), metrics, true);
		pathPainter = (PathPainter)painter;
		binner.pathEmitter = this;
		binner.maxDataFloats = Integer.MAX_VALUE; // Only BUDGET_SHAPE_SEGMENTS limits a shape.
		this.omitFeathers = omitFeathers;
	}

	/** Does nothing when the frame id is unchanged. */
	public void beginFrame (int frameId) {
		if (frameId == this.frameId) return;
		if (RENDER_METRICS) metrics.droppedVectorContent = 0;
		if (frameId - evictFrame > EVICT_IDLE_FRAMES) {
			evictFrame = frameId;
			evict(frameId);
		}
		super.beginFrame(frameId);
	}

	/** @param pmaColors True to emit premultiplied light and dark colors, and additive as normal with zero light alpha. */
	public void begin (CommandWriter out, Matrix4 combined, int viewportX, int viewportY, int viewportWidth, int viewportHeight,
		boolean pmaColors) {
		this.out = out;
		pathPainter.out = out;
		this.pmaColors = pmaColors;
		reach = 0;
		omitted = false;
		view(combined, viewportX, viewportY, viewportWidth, viewportHeight);
	}

	/** Appends the fills of a {@link RenderSnapshot#VECTOR} entry's styles, returning their count.
	 * @param blend The fills' blend, or -1 for the styles'. */
	public int shape (RenderSnapshot snapshot, int entry, int blend) {
		int start = fills;
		this.blend = blend;
		compile(snapshot, entry);
		this.blend = -1;
		return fills - start;
	}

	/** {@link #shape(RenderSnapshot, int, int)} for the styles from {@code styleStart} to before {@code styleEnd}. */
	public int shape (RenderSnapshot snapshot, int entry, int blend, int styleStart, int styleEnd) {
		this.styleStart = styleStart;
		this.styleEnd = styleEnd;
		int count = shape(snapshot, entry, blend);
		this.styleStart = 0;
		this.styleEnd = Integer.MAX_VALUE;
		return count;
	}

	/** Appends the fills of a shape clip source entry in its coverage color (its colors for luminance), returning their count.
	 * @return -1, appending nothing, when content was dropped or an inverse clip's feathered style was omitted (an omitted style
	 *         must not pass inverse content unclipped): the clip then hides everything. A non-inverse clip clips to the styles
	 *         that remain. */
	public int coverage (RenderSnapshot snapshot, int entry, boolean inverse, boolean luminance) {
		CommandWriter out = this.out;
		int start = fills, commandsSize = out.commandsSize, valuesSize = out.valuesSize;
		float reach = this.reach;
		boolean omitted = this.omitted;
		this.omitted = false;
		boolean complete = compileCoverage(snapshot, entry, luminance) && !(inverse && this.omitted);
		this.omitted |= omitted;
		if (complete) return fills - start;
		fills = start;
		out.commandsSize = commandsSize;
		out.valuesSize = valuesSize;
		this.reach = reach;
		return -1;
	}

	/** Starts measuring a group's feather reach.
	 * @return The enclosing group's reach so far, for {@link #endGroup(float)}. */
	public float beginGroup () {
		float outer = reach;
		reach = 0;
		return outer;
	}

	/** Ends a group, returning the largest 3 blur sigmas (world) of its feathers, which the enclosing group's reach includes.
	 * @param outer {@link #beginGroup()}'s value. */
	public float endGroup (float outer) {
		float inner = reach;
		reach = Math.max(outer, inner);
		return inner;
	}

	/** World units per view pixel, 0 without a view. */
	public float pixelSize () {
		float ppu = binner.pixelsPerUnit;
		return ppu > 0 ? 1 / ppu : 0;
	}

	/** True if content was omitted since {@link #begin}: feathered styles with {@link PathFeathers#OMIT}, shapes over the shape
	 * segment budget. */
	public boolean omitted () {
		return omitted;
	}

	public long cacheBytes () {
		return super.cacheBytes();
	}

	/** Releases the references to the last emit's attachments. */
	public void clear () {
		super.clear();
		out = null;
		pathPainter.out = null;
	}

	/** Appends a style's outline as a world space fill, mapping its segments from bin space. */
	void fill (Binner binner, float[] s, int count) {
		PathPainter painter = pathPainter;
		int paintTexture = painter.texture, image = painter.image;
		painter.texture = NONE;
		painter.image = -1;
		if (binner.drop) {
			omitted = true;
			binner.droppedContent++;
			if (RENDER_METRICS) binner.metrics.droppedVectorContent++;
			return;
		}
		Space bone = binner.bone;
		if (count == 0 || bone.degenerate || binner.shapeA <= 0) return;
		CommandWriter out = this.out;
		float a = bone.a, b = bone.b, c = bone.c, d = bone.d, tx = bone.worldX, ty = bone.worldY;

		int path = out.values(1 + count / 6 * 8);
		float[] v = out.values;
		int o = path + 1, header = -1, contours = 0;
		float px = 0, py = 0;
		for (int i = 0; i < count; i += 6) {
			float x0 = s[i], y0 = s[i + 1];
			if (header == -1 || x0 != px || y0 != py) {
				if (header != -1) v[header + 1] = (o - header - 2) >> 1;
				header = o;
				v[o] = PATH_QUADRATICS;
				v[o + 2] = a * x0 + b * y0 + tx;
				v[o + 3] = c * x0 + d * y0 + ty;
				o += 4;
				contours++;
			}
			float cx = s[i + 2], cy = s[i + 3];
			px = s[i + 4];
			py = s[i + 5];
			v[o] = a * cx + b * cy + tx;
			v[o + 1] = c * cx + d * cy + ty;
			v[o + 2] = a * px + b * py + tx;
			v[o + 3] = c * px + d * py + ty;
			o += 4;
		}
		v[header + 1] = (o - header - 2) >> 1;
		v[path] = contours;
		out.valuesSize = o;

		int paint = binner.paintRecord;
		if (paint != -1) {
			if (v[paint] != PAINT_SOLID) matrix(v, paint, a, b, c, d, tx, ty);
			if (image != -1) matrix(v, image, a, b, c, d, tx, ty);
		} else if (binner.hasDark) { // Paths have no style record: a paint record carries it.
			paint = out.values(5);
			v = out.values;
			v[paint] = PAINT_SOLID;
			v[paint + 1] = binner.styleR;
			v[paint + 2] = binner.styleG;
			v[paint + 3] = binner.styleB;
			v[paint + 4] = binner.styleA;
		}
		int feather = binner.featherRecord;
		if (feather != -1) {
			float ox = v[feather + 1], oy = v[feather + 2];
			float strength = v[feather] *= (float)Math.sqrt(Math.abs(a * d - b * c));
			v[feather + 1] = a * ox + b * oy;
			v[feather + 2] = c * ox + d * oy;
			reach = Math.max(reach, strength * FEATHER_SIGMA * 3);
		}

		float alpha = binner.shapeA, m = pmaColors ? alpha : 1;
		int light = rgba(pack255(binner.shapeR * m), pack255(binner.shapeG * m), pack255(binner.shapeB * m), pack255(alpha));
		int dark = binner.hasDark ? rgba(pack255(binner.darkR * m), pack255(binner.darkG * m), pack255(binner.darkB * m), 0) : 0;
		int blend = binner.blendMode;
		if (blend == BLEND_ADDITIVE && pmaColors) {
			blend = BLEND_NORMAL;
			light = light & 0xffffff00 | ((light & 0xff) * (255 - binner.additive) + 127) / 255;
		}
		if (this.blend != -1) blend = this.blend;
		int f = out.command(FILL_PATH);
		int[] commands = out.commands;
		commands[f + FILL_PATH_PATH] = path;
		commands[f + FILL_PATH_PAINT] = paint;
		commands[f + FILL_PATH_TEXTURE] = paintTexture;
		commands[f + FILL_PATH_BLEND] = blend;
		commands[f + FILL_PATH_LIGHT] = light;
		commands[f + FILL_PATH_DARK] = dark;
		commands[f + FILL_PATH_FEATHER] = feather;
		commands[f + FILL_PATH_IMAGE] = image;
		fills++;
	}

	/** Returns the {@link RenderSnapshot#geometry} offset of a VECTOR entry's style blend modes, or -1 without
	 * {@link RenderSnapshot#VECTOR_FLAG_BLENDS}. */
	static public int styleBlends (int[] entries, int entry, ShapeAttachment shape) {
		int flags = entries[entry + ENTRY_FLAGS];
		if ((flags & VECTOR_FLAG_BLENDS) == 0) return -1;
		return entries[entry + ENTRY_STATE] + VECTOR_STATE_RIGID + ((flags & VECTOR_FLAG_RIGID) != 0 ? shape.rigidStyles * 6 : 0);
	}

	static private void matrix (float[] v, int paint, float a, float b, float c, float d, float tx, float ty) {
		int m = paint + MATRIX;
		float pa = v[m], pb = v[m + 1], pc = v[m + 2], pd = v[m + 3], px = v[m + 4], py = v[m + 5];
		v[m] = a * pa + b * pc;
		v[m + 1] = a * pb + b * pd;
		v[m + 2] = c * pa + d * pc;
		v[m + 3] = c * pb + d * pd;
		v[m + 4] = a * px + b * py + tx;
		v[m + 5] = c * px + d * py + ty;
	}
}
