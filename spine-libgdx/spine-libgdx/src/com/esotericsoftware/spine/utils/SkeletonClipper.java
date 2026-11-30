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

package com.esotericsoftware.spine.utils;

import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.FloatArray;
import com.badlogic.gdx.utils.IntArray;
import com.badlogic.gdx.utils.Null;
import com.badlogic.gdx.utils.ShortArray;

import com.esotericsoftware.spine.Skeleton;
import com.esotericsoftware.spine.Slot;
import com.esotericsoftware.spine.attachments.ClippingAttachment;

public class SkeletonClipper {
	private Triangulator triangulator;
	private final FloatArray clippingPolygon = new FloatArray(0);
	private final Array<FloatArray> clippingPolygons = new Array(true, 1, FloatArray[]::new);
	private final FloatArray clipOutput = new FloatArray(0);
	private final FloatArray clippedVertices = new FloatArray(0);
	private final ShortArray clippedTriangles = new ShortArray(0);
	private final FloatArray inverseVertices = new FloatArray(0);
	private final FloatArray scratch = new FloatArray(0);

	private ClippingAttachment clipAttachment;
	private boolean inverse, convex;
	private boolean prepared, single, decomposed, triangulated;
	private @Null ShortArray triangles;
	private int version, maxClippedVertices;
	private float minX, minY, maxX, maxY;

	public void clipStart (Skeleton skeleton, Slot slot, ClippingAttachment clip) {
		if (clipAttachment != null) return;
		int n = clip.getWorldVerticesLength();
		if (n < 6) return; // Do not port.
		clip.computeWorldVertices(skeleton, slot, clippingPolygon.setSize(n), 0);
		clipStart(clip);
	}

	/** Starts clipping with precomputed clip polygon world vertices, x,y pairs. */
	public void clipStart (ClippingAttachment clip, float[] vertices, int offset, int count) {
		if (clipAttachment != null) return;
		if (count < 6) return; // Do not port.
		System.arraycopy(vertices, offset, clippingPolygon.setSize(count), 0, count);
		clipStart(clip);
	}

	private void clipStart (ClippingAttachment clip) {
		version++;
		clipAttachment = clip;
		inverse = clip.getInverse();
		convex = clip.getConvex();
	}

	private void prepare () {
		if (prepared || clipAttachment == null) return;
		prepared = true;
		boolean convexPolygon = makeClockwise(clippingPolygon);
		single = convexPolygon || inverse || convex;
		if (single) {
			if (!convexPolygon) makeConvex(clippingPolygon);
			clippingPolygon.add(clippingPolygon.items[0], clippingPolygon.items[1]);
		}
	}

	private void prepareClip () {
		prepare();
		if (decomposed || clipAttachment == null) return;
		decomposed = true;
		if (single)
			clippingPolygons.add(clippingPolygon);
		else
			clippingPolygons.addAll(triangulator().decompose(clippingPolygon, triangulate()));
		FloatArray[] polygons = clippingPolygons.items;
		long count;
		if (inverse) {
			long edges = (polygons[0].size - 2) >> 1;
			count = edges * (edges + 5);
		} else {
			count = 0;
			for (int i = 0, n = clippingPolygons.size; i < n; i++)
				count += 3 + ((polygons[i].size - 2) >> 1);
		}
		maxClippedVertices = (int)Math.min(Integer.MAX_VALUE, count);
		float[] v = clippingPolygon.items;
		float minX = v[0], minY = v[1], maxX = minX, maxY = minY;
		for (int i = 2, n = clippingPolygon.size; i < n; i += 2) {
			float x = v[i], y = v[i + 1];
			if (x < minX) minX = x;
			if (y < minY) minY = y;
			if (x > maxX) maxX = x;
			if (y > maxY) maxY = y;
		}
		this.minX = minX;
		this.minY = minY;
		this.maxX = maxX;
		this.maxY = maxY;
	}

	public void clipEnd (Slot slot) {
		if (clipAttachment != null && clipAttachment.getEndSlot() == slot.getData()) clipEnd();
	}

	public void clipEnd () {
		if (clipAttachment == null) return;
		clipAttachment = null;
		prepared = false;
		triangulated = false;
		if (decomposed) {
			decomposed = false;
			clippingPolygons.clear();
		}
	}

	public boolean isClipping () {
		return clipAttachment != null;
	}

	/** The active clipping attachment, or null. */
	public @Null ClippingAttachment getClipAttachment () {
		return clipAttachment;
	}

	/** Incremented each time clipping starts. */
	public int getVersion () {
		return version;
	}

	/** Inverse set when clipping started. */
	public boolean getInverse () {
		return inverse;
	}

	/** The world space clip polygon, made convex for non-convex inverse clips. */
	public FloatArray getPolygon () {
		prepare();
		return clippingPolygon;
	}

	/** Triangulates {@link #getPolygon()}, once per clip. The returned array is reused. */
	public ShortArray triangulate () {
		prepare();
		if (triangulated) return triangles;
		triangulated = true;
		FloatArray polygon = clippingPolygon;
		int size = polygon.size;
		if (single) polygon.size = size - 2; // Without the closing point.
		triangles = triangulator().triangulate(polygon);
		polygon.size = size;
		return triangles;
	}

	private Triangulator triangulator () {
		if (triangulator == null) triangulator = new Triangulator();
		return triangulator;
	}

	/** Classifies x,y vertices against the active clip by their bounds: {@link Visibility#visible} when no triangle needs
	 * clipping, {@link Visibility#hidden} when clipping removes them all, else {@link Visibility#partial}. Requires
	 * {@link #isClipping()}. */
	public Visibility visibility (float[] vertices, int offset, int vertexCount) {
		prepareClip();
		float minX = Float.MAX_VALUE, minY = Float.MAX_VALUE, maxX = -Float.MAX_VALUE, maxY = -Float.MAX_VALUE;
		for (int i = offset, n = offset + (vertexCount << 1); i < n; i += 2) {
			float x = vertices[i], y = vertices[i + 1];
			if (x < minX) minX = x;
			if (y < minY) minY = y;
			if (x > maxX) maxX = x;
			if (y > maxY) maxY = y;
		}
		if (maxX <= this.minX || minX >= this.maxX || maxY <= this.minY || minY >= this.maxY)
			return inverse ? Visibility.visible : Visibility.hidden;
		if (clippingPolygons.size == 1 && minX >= this.minX && maxX <= this.maxX && minY >= this.minY && maxY <= this.maxY) {
			FloatArray polygon = clippingPolygons.items[0];
			if (inside(polygon, minX, minY) && inside(polygon, maxX, minY) && inside(polygon, maxX, maxY)
				&& inside(polygon, minX, maxY)) return inverse ? Visibility.hidden : Visibility.visible;
		}
		return Visibility.partial;
	}

	/** Conservative maximum vertices the clipTriangles methods can output per source triangle for the active clip. Requires
	 * {@link #isClipping()}. */
	public int maxClippedVertices () {
		prepareClip();
		return maxClippedVertices;
	}

	/** Clips x,y positions into {@link #getClippedVertices()} and {@link #getClippedTriangles()}. Triangles are uint16: output
	 * over 65,536 vertices ({@link #maxClippedVertices()} per triangle) wraps them. */
	public boolean clipTriangles (float[] vertices, short[] triangles, int trianglesLength) {
		prepareClip();
		FloatArray clippedVertices = this.clippedVertices;
		clippedVertices.size = 0;
		ShortArray clippedTriangles = this.clippedTriangles;
		clippedTriangles.size = 0;
		short index = 0;

		if (inverse) {
			FloatArray polygon = clippingPolygons.items[0];
			for (int i = 0; i < trianglesLength; i += 3) {
				int t = (triangles[i] & 0xffff) << 1;
				float x1 = vertices[t], y1 = vertices[t + 1];
				t = (triangles[i + 1] & 0xffff) << 1;
				float x2 = vertices[t], y2 = vertices[t + 1];
				t = (triangles[i + 2] & 0xffff) << 1;
				float x3 = vertices[t], y3 = vertices[t + 1];
				clipInverse(x1, y1, x2, y2, x3, y3, polygon);

				float[] iv = inverseVertices.items;
				for (int offset = 0, nn = inverseVertices.size; offset < nn;) {
					int polygonSize = (int)iv[offset++];
					int vertexCount = polygonSize >> 1, s = clippedVertices.size;

					float[] cv = clippedVertices.setSize(s + polygonSize);
					System.arraycopy(iv, offset, cv, s, polygonSize);

					s = clippedTriangles.size;
					short[] ct = clippedTriangles.setSize(s + 3 * (vertexCount - 2));
					for (int ii = 1; ii < vertexCount - 1; ii++, s += 3) {
						ct[s] = index;
						ct[s + 1] = (short)(index + ii);
						ct[s + 2] = (short)(index + ii + 1);
					}
					index += vertexCount;
					offset += polygonSize;
				}
			}
			return true;
		}

		FloatArray clipOutput = this.clipOutput;
		FloatArray[] polygons = clippingPolygons.items;
		int polygonsCount = clippingPolygons.size;
		float[] clipOutputItems = null;
		boolean hidden = false;
		for (int i = 0; i < trianglesLength; i += 3) {
			int t = (triangles[i] & 0xffff) << 1;
			float x1 = vertices[t], y1 = vertices[t + 1];
			t = (triangles[i + 1] & 0xffff) << 1;
			float x2 = vertices[t], y2 = vertices[t + 1];
			t = (triangles[i + 2] & 0xffff) << 1;
			float x3 = vertices[t], y3 = vertices[t + 1];
			Visibility visibility = triangleVisibility(x1, y1, x2, y2, x3, y3);
			if (visibility == Visibility.hidden) {
				hidden = true;
				continue;
			}
			for (int p = 0; p < polygonsCount; p++) {
				int s = clippedVertices.size;
				if (visibility == Visibility.partial && clip(x1, y1, x2, y2, x3, y3, polygons[p])) {
					clipOutputItems = clipOutput.items;
					int clipOutputLength = clipOutput.size;
					if (clipOutputLength == 0) continue;
					int clipOutputCount = clipOutputLength >> 1;

					float[] cv = clippedVertices.setSize(s + clipOutputLength);
					System.arraycopy(clipOutputItems, 0, cv, s, clipOutputLength);

					s = clippedTriangles.size;
					short[] ct = clippedTriangles.setSize(s + 3 * (clipOutputCount - 2));
					for (int ii = 1, nn = clipOutputCount - 1; ii < nn; ii++, s += 3) {
						ct[s] = index;
						ct[s + 1] = (short)(index + ii);
						ct[s + 2] = (short)(index + ii + 1);
					}
					index += clipOutputCount;
				} else {
					float[] cv = clippedVertices.setSize(s + 3 * 2);
					cv[s] = x1;
					cv[s + 1] = y1;
					cv[s + 2] = x2;
					cv[s + 3] = y2;
					cv[s + 4] = x3;
					cv[s + 5] = y3;

					s = clippedTriangles.size;
					short[] ct = clippedTriangles.setSize(s + 3);
					ct[s] = index;
					ct[s + 1] = (short)(index + 1);
					ct[s + 2] = (short)(index + 2);
					index += 3;
					break;
				}
			}
		}
		return clipOutputItems != null || hidden;
	}

	/** Clips x,y positions and UVs, interpolated for vertices the clip introduces, appending to the arrays. Triangles index from
	 * the first vertex this call appends, as uint16: output over 65,536 vertices ({@link #maxClippedVertices()} per triangle)
	 * wraps them, see the {@link IntArray} overload. Unclipped triangles are copied.
	 * @return False when no triangle crossed the clip, to draw the source unchanged. */
	public boolean clipTriangles (float[] positions, int positionOffset, short[] triangles, int trianglesOffset,
		int trianglesLength, float[] uvs, int uvsOffset, FloatArray clippedVertices, FloatArray clippedUvs,
		ShortArray clippedTriangles) {
		return clipTriangles(positions, positionOffset, triangles, trianglesOffset, trianglesLength, uvs, uvsOffset,
			clippedVertices, clippedUvs, clippedTriangles, null);
	}

	/** Like {@link #clipTriangles(float[], int, short[], int, int, float[], int, FloatArray, FloatArray, ShortArray)}, with int
	 * triangles for output that may be over the uint16 range ({@link #maxClippedVertices()}). */
	public boolean clipTriangles (float[] positions, int positionOffset, short[] triangles, int trianglesOffset,
		int trianglesLength, float[] uvs, int uvsOffset, FloatArray clippedVertices, FloatArray clippedUvs,
		IntArray clippedTriangles) {
		return clipTriangles(positions, positionOffset, triangles, trianglesOffset, trianglesLength, uvs, uvsOffset,
			clippedVertices, clippedUvs, null, clippedTriangles);
	}

	private boolean clipTriangles (float[] positions, int positionOffset, short[] triangles, int trianglesOffset,
		int trianglesLength, float[] uvs, int uvsOffset, FloatArray clippedVertices, FloatArray clippedUvs, @Null ShortArray shorts,
		@Null IntArray ints) {
		prepareClip();
		int index = 0;
		int trianglesEnd = trianglesOffset + trianglesLength;

		if (inverse) {
			FloatArray polygon = clippingPolygons.items[0];
			for (int i = trianglesOffset; i < trianglesEnd; i += 3) {
				int t1 = triangles[i] & 0xffff, t2 = triangles[i + 1] & 0xffff, t3 = triangles[i + 2] & 0xffff;
				int p = positionOffset + (t1 << 1);
				float x1 = positions[p], y1 = positions[p + 1];
				p = positionOffset + (t2 << 1);
				float x2 = positions[p], y2 = positions[p + 1];
				p = positionOffset + (t3 << 1);
				float x3 = positions[p], y3 = positions[p + 1];
				clipInverse(x1, y1, x2, y2, x3, y3, polygon);
				int nn = inverseVertices.size;
				if (nn == 0) continue;

				int uv = uvsOffset + (t1 << 1);
				float u1 = uvs[uv], v1 = uvs[uv + 1];
				uv = uvsOffset + (t2 << 1);
				float u2 = uvs[uv], v2 = uvs[uv + 1];
				uv = uvsOffset + (t3 << 1);
				float u3 = uvs[uv], v3 = uvs[uv + 1];
				float d0 = y2 - y3, d1 = x3 - x2, d2 = x1 - x3, d4 = y3 - y1, d = 1 / (d0 * d2 + d1 * (y1 - y3));
				float[] iv = inverseVertices.items;
				for (int offset = 0; offset < nn;) {
					int polygonSize = (int)iv[offset++];
					int vertexCount = polygonSize >> 1;
					int s = clippedVertices.size;
					float[] cv = clippedVertices.setSize(s + polygonSize), cu = clippedUvs.setSize(s + polygonSize);
					for (int ii = 0; ii < polygonSize; ii += 2, s += 2) {
						float x = iv[offset + ii], y = iv[offset + ii + 1];
						cv[s] = x;
						cv[s + 1] = y;
						float c0 = x - x3, c1 = y - y3, a = (d0 * c0 + d1 * c1) * d, b = (d4 * c0 + d2 * c1) * d, c = 1 - a - b;
						cu[s] = u1 * a + u2 * b + u3 * c;
						cu[s + 1] = v1 * a + v2 * b + v3 * c;
					}

					fan(shorts, ints, index, vertexCount);
					index += vertexCount;
					offset += polygonSize;
				}
			}
			return true;
		}

		FloatArray clipOutput = this.clipOutput;
		FloatArray[] polygons = clippingPolygons.items;
		int polygonsCount = clippingPolygons.size;
		float[] clipOutputItems = null;
		boolean hidden = false;
		for (int i = trianglesOffset; i < trianglesEnd; i += 3) {
			int t1 = triangles[i] & 0xffff, t2 = triangles[i + 1] & 0xffff, t3 = triangles[i + 2] & 0xffff;
			int p = positionOffset + (t1 << 1);
			float x1 = positions[p], y1 = positions[p + 1];
			p = positionOffset + (t2 << 1);
			float x2 = positions[p], y2 = positions[p + 1];
			p = positionOffset + (t3 << 1);
			float x3 = positions[p], y3 = positions[p + 1];
			Visibility visibility = triangleVisibility(x1, y1, x2, y2, x3, y3);
			if (visibility == Visibility.hidden) {
				hidden = true;
				continue;
			}
			int uv = uvsOffset + (t1 << 1);
			float u1 = uvs[uv], v1 = uvs[uv + 1];
			uv = uvsOffset + (t2 << 1);
			float u2 = uvs[uv], v2 = uvs[uv + 1];
			uv = uvsOffset + (t3 << 1);
			float u3 = uvs[uv], v3 = uvs[uv + 1];
			float d0 = 0, d1 = 0, d2 = 0, d4 = 0, d = 0;
			for (int pi = 0; pi < polygonsCount; pi++) {
				int s = clippedVertices.size;
				if (visibility == Visibility.partial && clip(x1, y1, x2, y2, x3, y3, polygons[pi])) {
					clipOutputItems = clipOutput.items;
					int clipOutputLength = clipOutput.size;
					if (clipOutputLength == 0) continue;
					int clipOutputCount = clipOutputLength >> 1;
					if (d == 0) {
						d0 = y2 - y3;
						d1 = x3 - x2;
						d2 = x1 - x3;
						d4 = y3 - y1;
						d = 1 / (d0 * d2 - d1 * d4);
					}

					float[] cv = clippedVertices.setSize(s + clipOutputLength), cu = clippedUvs.setSize(s + clipOutputLength);
					for (int ii = 0; ii < clipOutputLength; ii += 2, s += 2) {
						float x = clipOutputItems[ii], y = clipOutputItems[ii + 1];
						cv[s] = x;
						cv[s + 1] = y;
						float c0 = x - x3, c1 = y - y3, a = (d0 * c0 + d1 * c1) * d, b = (d4 * c0 + d2 * c1) * d, c = 1 - a - b;
						cu[s] = u1 * a + u2 * b + u3 * c;
						cu[s + 1] = v1 * a + v2 * b + v3 * c;
					}

					fan(shorts, ints, index, clipOutputCount);
					index += clipOutputCount;
				} else {
					float[] cv = clippedVertices.setSize(s + 6), cu = clippedUvs.setSize(s + 6);
					cv[s] = x1;
					cv[s + 1] = y1;
					cv[s + 2] = x2;
					cv[s + 3] = y2;
					cv[s + 4] = x3;
					cv[s + 5] = y3;
					cu[s] = u1;
					cu[s + 1] = v1;
					cu[s + 2] = u2;
					cu[s + 3] = v2;
					cu[s + 4] = u3;
					cu[s + 5] = v3;

					fan(shorts, ints, index, 3);
					index += 3;
					break;
				}
			}
		}
		return clipOutputItems != null || hidden;
	}

	/** Appends a polygon's fan triangles. */
	static private void fan (@Null ShortArray shorts, @Null IntArray ints, int index, int vertexCount) {
		int count = 3 * (vertexCount - 2);
		if (shorts != null) {
			int s = shorts.size;
			short[] t = shorts.setSize(s + count);
			for (int i = 1, n = vertexCount - 1; i < n; i++, s += 3) {
				t[s] = (short)index;
				t[s + 1] = (short)(index + i);
				t[s + 2] = (short)(index + i + 1);
			}
		} else {
			int s = ints.size;
			int[] t = ints.setSize(s + count);
			for (int i = 1, n = vertexCount - 1; i < n; i++, s += 3) {
				t[s] = index;
				t[s + 1] = index + i;
				t[s + 2] = index + i + 1;
			}
		}
	}

	/** For non-inverse clips. {@link Visibility#visible} uses {@link #clip}'s edge test, so skipping it is exact. */
	private Visibility triangleVisibility (float x1, float y1, float x2, float y2, float x3, float y3) {
		float minX = Math.min(x1, Math.min(x2, x3)), maxX = Math.max(x1, Math.max(x2, x3));
		float minY = Math.min(y1, Math.min(y2, y3)), maxY = Math.max(y1, Math.max(y2, y3));
		if (maxX <= this.minX || minX >= this.maxX || maxY <= this.minY || minY >= this.maxY) return Visibility.hidden;
		if (clippingPolygons.size != 1 || minX < this.minX || maxX > this.maxX || minY < this.minY || maxY > this.maxY)
			return Visibility.partial;
		FloatArray polygon = clippingPolygons.items[0];
		float[] v = polygon.items;
		for (int i = 0, last = polygon.size - 4; i <= last; i += 2) {
			float edgeX = v[i], edgeY = v[i + 1], ex = edgeX - v[i + 2], ey = edgeY - v[i + 3];
			if (ey * (edgeX - x1) - ex * (edgeY - y1) <= 0 || ey * (edgeX - x2) - ex * (edgeY - y2) <= 0
				|| ey * (edgeX - x3) - ex * (edgeY - y3) <= 0) return Visibility.partial;
		}
		return Visibility.visible;
	}

	private boolean clip (float x1, float y1, float x2, float y2, float x3, float y3, FloatArray polygon) {
		FloatArray originalOutput = clipOutput;
		boolean clipped = false;

		FloatArray input, output; // Avoid copy at the end.
		if (polygon.size % 4 >= 2) {
			input = clipOutput;
			output = scratch;
		} else {
			input = scratch;
			output = clipOutput;
		}

		float[] v = polygon.items, iv = input.setSize(8);
		iv[0] = x1;
		iv[1] = y1;
		iv[2] = x2;
		iv[3] = y2;
		iv[4] = x3;
		iv[5] = y3;
		iv[6] = x1;
		iv[7] = y1;

		for (int i = 0, last = polygon.size - 4; i <= last; i += 2) {
			float edgeX = v[i], edgeY = v[i + 1], ex = edgeX - v[i + 2], ey = edgeY - v[i + 3];
			int n = input.size, o = 0;
			iv = input.items;
			float[] ov = output.setSize(n << 1); // At most 2 vertices per edge.
			x1 = iv[0];
			y1 = iv[1];
			float s1 = ey * (edgeX - x1) - ex * (edgeY - y1);
			for (int ii = 2; ii < n; ii += 2) {
				x2 = iv[ii];
				y2 = iv[ii + 1];
				float s2 = ey * (edgeX - x2) - ex * (edgeY - y2);
				if (s1 > 0 && s2 > 0) { // v1 in, v2 in
					ov[o] = x2;
					ov[o + 1] = y2;
					o += 2;
				} else if (s1 > 0 || s2 > 0) { // Crossing.
					float t = s1 / (s1 - s2); // From the classifying distances, so 0 <= t <= 1.
					ov[o] = x1 + (x2 - x1) * t;
					ov[o + 1] = y1 + (y2 - y1) * t;
					o += 2;
					clipped = true;
					if (s2 > 0) { // v1 out, v2 in
						ov[o] = x2;
						ov[o + 1] = y2;
						o += 2;
					}
				} else // v1 out, v2 out
					clipped = true;
				x1 = x2;
				y1 = y2;
				s1 = s2;
			}
			if (o == 0) { // All outside.
				originalOutput.size = 0;
				return true;
			}
			ov[o] = ov[0];
			ov[o + 1] = ov[1];
			output.size = o + 2;

			FloatArray temp = output;
			output = input;
			input = temp;
		}

		if (originalOutput != input) {
			originalOutput.size = 0;
			originalOutput.addAll(input.items, 0, input.size - 2);
		} else
			originalOutput.setSize(originalOutput.size - 2);

		return clipped;
	}

	private void clipInverse (float x1, float y1, float x2, float y2, float x3, float y3, FloatArray polygon) {
		inverseVertices.size = 0;

		FloatArray input, output; // Avoid copy at the end.
		if (polygon.size % 4 >= 2) {
			input = clipOutput;
			output = scratch;
		} else {
			input = scratch;
			output = clipOutput;
		}

		float[] v = polygon.items, iv = input.setSize(8);
		iv[0] = x1;
		iv[1] = y1;
		iv[2] = x2;
		iv[3] = y2;
		iv[4] = x3;
		iv[5] = y3;
		iv[6] = x1;
		iv[7] = y1;

		for (int i = 0, last = polygon.size - 4; i <= last; i += 2) {
			float edgeX = v[i], edgeY = v[i + 1], ex = edgeX - v[i + 2], ey = edgeY - v[i + 3];
			int n = input.size, o = 0, fragmentStart = inverseVertices.size, f = fragmentStart + 1;
			iv = input.items;
			float[] ov = output.setSize(n << 1), fv = inverseVertices.ensureCapacity(n << 1); // At most 2 vertices per edge.
			x1 = iv[0];
			y1 = iv[1];
			float s1 = ey * (edgeX - x1) - ex * (edgeY - y1);
			for (int ii = 2; ii < n; ii += 2) {
				x2 = iv[ii];
				y2 = iv[ii + 1];
				float s2 = ey * (edgeX - x2) - ex * (edgeY - y2);
				if (s1 > 0 && s2 > 0) { // v1 in, v2 in
					ov[o] = x2;
					ov[o + 1] = y2;
					o += 2;
				} else if (s1 > 0 || s2 > 0) { // Crossing.
					float t = s1 / (s1 - s2), cx = x1 + (x2 - x1) * t, cy = y1 + (y2 - y1) * t;
					ov[o] = cx;
					ov[o + 1] = cy;
					o += 2;
					fv[f] = cx;
					fv[f + 1] = cy;
					f += 2;
					if (s2 > 0) { // v1 out, v2 in
						ov[o] = x2;
						ov[o + 1] = y2;
						o += 2;
					} else { // v1 in, v2 out
						fv[f] = x2;
						fv[f + 1] = y2;
						f += 2;
					}
				} else { // v1 out, v2 out
					fv[f] = x2;
					fv[f + 1] = y2;
					f += 2;
				}
				x1 = x2;
				y1 = y2;
				s1 = s2;
			}

			int fragmentSize = f - fragmentStart - 1;
			if (fragmentSize >= 6) {
				fv[fragmentStart] = fragmentSize;
				inverseVertices.size = f;
			}

			if (o == 0) break; // All outside.
			ov[o] = ov[0];
			ov[o + 1] = ov[1];
			output.size = o + 2;

			FloatArray temp = output;
			output = input;
			input = temp;
		}
	}

	private boolean makeClockwise (FloatArray polygon) {
		float[] v = polygon.items;
		int n = polygon.size, flips = 0;
		boolean noCW = true, noCCW = true;
		float x = v[n - 2], y = v[n - 1], dx = x - v[n - 4], dy = y - v[n - 3], dir = dx != 0 ? dx : dy, area = 0;
		for (int i = 0; i < n; i += 2) {
			float nx = v[i], ny = v[i + 1], ndx = nx - x, ndy = ny - y, ndir = ndx != 0 ? ndx : ndy;
			area += x * ny - nx * y;
			float cross = dx * ndy - dy * ndx;
			noCCW &= cross <= 0;
			noCW &= cross >= 0;
			if (dir * ndir <= 0) flips++;
			x = nx;
			y = ny;
			dx = ndx;
			dy = ndy;
			dir = ndir;
		}
		if (area >= 0) {
			for (int i = 0, lastX = n - 2, half = n >> 1; i < half; i += 2) {
				float tx = v[i], ty = v[i + 1];
				int other = lastX - i;
				v[i] = v[other];
				v[i + 1] = v[other + 1];
				v[other] = tx;
				v[other + 1] = ty;
			}
			return noCW && flips <= 2;
		}
		return noCCW && flips <= 2;
	}

	private void makeConvex (FloatArray polygon) {
		int n = polygon.size;
		float[] v = polygon.ensureCapacity(n), sorted = clipOutput.setSize(n);
		sorted[0] = v[0];
		sorted[1] = v[1];
		for (int i = 2; i < n; i += 2) {
			float x = v[i], y = v[i + 1];
			int p = i - 2;
			for (; p >= 0 && (sorted[p] > x || (sorted[p] == x && sorted[p + 1] > y)); p -= 2) {
				sorted[p + 2] = sorted[p];
				sorted[p + 3] = sorted[p + 1];
			}
			sorted[p + 2] = x;
			sorted[p + 3] = y;
		}
		v[0] = sorted[0];
		v[1] = sorted[1];
		v[2] = sorted[2];
		v[3] = sorted[3];
		int s = 4;
		for (int i = 4; i < n; i += 2, s += 2) {
			float x = sorted[i], y = sorted[i + 1];
			while ((v[s - 2] - v[s - 4]) * (y - v[s - 3]) - (v[s - 1] - v[s - 3]) * (x - v[s - 4]) >= 0) {
				s -= 2;
				if (s == 2) break;
			}
			v[s] = x;
			v[s + 1] = y;
		}
		v[s] = sorted[n - 4];
		v[s + 1] = sorted[n - 3];
		int t = s;
		s += 2;
		for (int i = n - 6; i >= 0; i -= 2, s += 2) {
			float x = sorted[i], y = sorted[i + 1];
			while ((v[s - 2] - v[s - 4]) * (y - v[s - 3]) - (v[s - 1] - v[s - 3]) * (x - v[s - 4]) >= 0) {
				s -= 2;
				if (s == t) break;
			}
			v[s] = x;
			v[s + 1] = y;
		}
		polygon.size = s - 2;
	}

	public FloatArray getClippedVertices () {
		return clippedVertices;
	}

	public ShortArray getClippedTriangles () {
		return clippedTriangles;
	}

	static private boolean inside (FloatArray polygon, float x, float y) {
		float[] v = polygon.items;
		for (int i = 0, last = polygon.size - 4; i <= last; i += 2) {
			float edgeX = v[i], edgeY = v[i + 1], ex = edgeX - v[i + 2], ey = edgeY - v[i + 3];
			if (ey * (edgeX - x) - ex * (edgeY - y) <= 0) return false;
		}
		return true;
	}

	/** {@link SkeletonClipper#visibility(float[], int, int)} results. */
	static public enum Visibility {
		visible, hidden, partial
	}
}
