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

import static com.esotericsoftware.spine.render.RenderSnapshot.*;
import static com.esotericsoftware.spine.utils.SpineUtils.*;

import com.esotericsoftware.spine.utils.SkeletonClipper;

/** The geometry and colors of one raster draw, referencing arrays in place. Snapshot ranges are valid until the next
 * {@link RenderSnapshot#begin(boolean)}, unclipped UVs and indices are the attachment's arrays.
 * <p>
 * Before a {@link RenderSnapshot#RASTER} entry draws, apply {@link #tint(float[], int)} with its tint state, then
 * {@link #additive(boolean)} when its blend mode is additive with PMA colors. */
class Vertices {
	/** x,y pairs starting at {@link #positionOffset}. */
	float[] positions;
	/** u,v pairs starting at {@link #uvOffset}. */
	float[] uvs;
	/** Unsigned 16-bit triangle indices starting at {@link #indexOffset}, relative to the draw's first vertex. */
	short[] indices;
	int positionOffset, uvOffset, indexOffset;
	int vertexCount, indexCount;
	/** The light and dark color of every vertex, {@code 0xRRGGBBAA}. */
	int color, darkColor;
	/** True if light and dark RGB were multiplied by source alpha. */
	boolean pmaColors;

	void clear () {
		positions = null;
		uvs = null;
		indices = null;
	}

	/** Zeroes the light alpha, so PMA additive draws with normal blending.
	 * @param linear Scales the colors first, for {@link RenderConfig#linearColorSpace}. */
	void additive (boolean linear) {
		int light = color, alpha = light & 0xff;
		if (linear && alpha != 0) {
			float a = alpha / 255f, f = linearToSrgb(a) / a;
			int dark = darkColor;
			color = rgba(Math.min(255, (light >>> 24) * f), Math.min(255, (light >>> 16 & 0xff) * f),
				Math.min(255, (light >>> 8 & 0xff) * f), 0);
			darkColor = rgba(Math.min(255, (dark >>> 24) * f), Math.min(255, (dark >>> 16 & 0xff) * f),
				Math.min(255, (dark >>> 8 & 0xff) * f), dark & 0xff);
		} else
			color = light & 0xffffff00;
	}

	/** Applies a frozen {@link RenderSnapshot#TINT_SIZE tint state} to the colors. */
	void tint (float[] state, int offset) {
		if (state[offset + TINT_MUL] == 1 && state[offset + TINT_MUL + 1] == 1 && state[offset + TINT_MUL + 2] == 1
			&& state[offset + TINT_ADD] == 0 && state[offset + TINT_ADD + 1] == 0 && state[offset + TINT_ADD + 2] == 0
			&& state[offset + TINT_ALPHA] == 1) return;
		float smulR = state[offset + TINT_MUL], smulG = state[offset + TINT_MUL + 1], smulB = state[offset + TINT_MUL + 2];
		float saddR = state[offset + TINT_ADD], saddG = state[offset + TINT_ADD + 1], saddB = state[offset + TINT_ADD + 2];
		float sa = state[offset + TINT_ALPHA];
		int light = color;
		float lr = light >>> 24, lg = light >>> 16 & 0xff, lb = light >>> 8 & 0xff, alpha = light & 0xff;
		int dark = darkColor;
		float dr = dark >>> 24, dg = dark >>> 16 & 0xff, db = dark >>> 8 & 0xff;
		if (pmaColors) {
			float ndr = dr * smulR + alpha * saddR;
			float ndg = dg * smulG + alpha * saddG;
			float ndb = db * smulB + alpha * saddB;
			lr = Math.max(0, (lr - dr) * smulR + ndr);
			lg = Math.max(0, (lg - dg) * smulG + ndg);
			lb = Math.max(0, (lb - db) * smulB + ndb);
			dr = Math.max(0, ndr);
			dg = Math.max(0, ndg);
			db = Math.max(0, ndb);
		} else if (sa != 0) {
			float inv = 1 / sa, inv255 = 255 * inv;
			float mulR = smulR * inv, mulG = smulG * inv, mulB = smulB * inv;
			float addR = saddR * inv255, addG = saddG * inv255, addB = saddB * inv255;
			lr = Math.min(255, Math.max(0, lr * mulR + addR));
			lg = Math.min(255, Math.max(0, lg * mulG + addG));
			lb = Math.min(255, Math.max(0, lb * mulB + addB));
			dr = Math.min(255, Math.max(0, dr * mulR + addR));
			dg = Math.min(255, Math.max(0, dg * mulG + addG));
			db = Math.min(255, Math.max(0, db * mulB + addB));
		}
		color = rgba(lr, lg, lb, alpha * sa);
		darkColor = rgba(dr, dg, db, dark & 0xff); // Custom shaders may use dark alpha.
	}

	/** Source indices per clipTriangles call so the worst case output fits a vertex limit. At least one triangle, whose output can
	 * exceed the limit. */
	static int clipChunk (SkeletonClipper clipper, int maxVertices) {
		return Math.max(3, maxVertices / clipper.maxClippedVertices() * 3);
	}
}
