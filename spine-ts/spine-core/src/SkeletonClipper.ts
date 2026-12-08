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

import type { FloatArray, IntArray, ShortArray } from "./Arrays.js";
import { ClippingAttachment } from "./attachments/ClippingAttachment.js";
import type { Skeleton } from "./Skeleton.js";
import type { Slot } from "./Slot.js";
import { Triangulator } from "./Triangulator.js";
import { type NumberArrayLike, Utils } from "./Utils.js";

/** {@link SkeletonClipper.visibility} results. */
export enum Visibility {
	Visible, Hidden, Partial
}

export class SkeletonClipper {
	private triangulator: Triangulator | null = null;
	private readonly clippingPolygon = [] as number[];
	private readonly clippingPolygons: number[][] = [];
	private readonly clipOutput = [] as number[];
	readonly clippedVertices = [] as number[];
	readonly clippedTriangles = [] as number[];
	private readonly inverseVertices = [] as number[];
	private readonly scratch = [] as number[];

	private _clipAttachment: ClippingAttachment | null = null;
	private _inverse = false;
	private convex = false;
	private prepared = false;
	private single = false;
	private decomposed = false;
	private triangulated = false;
	private triangles: number[] | null = null;
	private _version = 0;
	private _maxClippedVertices = 0;
	private minX = 0;
	private minY = 0;
	private maxX = 0;
	private maxY = 0;

	clipStart (skeleton: Skeleton, slot: Slot, clip: ClippingAttachment): void;

	/** Starts clipping with precomputed clip polygon world vertices, x,y pairs. */
	clipStart (clip: ClippingAttachment, vertices: NumberArrayLike, offset: number, count: number): void;

	clipStart (skeletonOrClip: Skeleton | ClippingAttachment, slotOrVertices: Slot | NumberArrayLike,
		clipOrOffset: ClippingAttachment | number, count?: number): void {
		if (this._clipAttachment != null) return;
		let clip: ClippingAttachment;
		if (skeletonOrClip instanceof ClippingAttachment) {
			clip = skeletonOrClip;
			// biome-ignore lint/style/noNonNullAssertion: the count is passed with precomputed vertices
			this.clippingPolygon.length = count!;
			// biome-ignore lint/style/noNonNullAssertion: the count is passed with precomputed vertices
			Utils.arrayCopy(slotOrVertices as NumberArrayLike, clipOrOffset as number, this.clippingPolygon, 0, count!);
		} else {
			clip = clipOrOffset as ClippingAttachment;
			this.clippingPolygon.length = clip.worldVerticesLength;
			clip.computeWorldVertices(skeletonOrClip, slotOrVertices as Slot, this.clippingPolygon, 0);
		}
		this._version++;
		this._clipAttachment = clip;
		this._inverse = clip.inverse;
		this.convex = clip.convex;
	}

	private prepare () {
		if (this.prepared || this._clipAttachment == null) return;
		this.prepared = true;
		const clippingPolygon = this.clippingPolygon;
		const convexPolygon = this.makeClockwise(clippingPolygon);
		this.single = convexPolygon || this._inverse || this.convex;
		if (this.single) {
			if (!convexPolygon) this.makeConvex(clippingPolygon);
			clippingPolygon.push(clippingPolygon[0], clippingPolygon[1]);
		}
	}

	private prepareClip () {
		this.prepare();
		if (this.decomposed || this._clipAttachment == null) return;
		this.decomposed = true;
		const clippingPolygon = this.clippingPolygon, polygons = this.clippingPolygons;
		if (this.single)
			polygons.push(clippingPolygon);
		else
			polygons.push(...this.getTriangulator().decompose(clippingPolygon, this.triangulate()));
		let count: number;
		if (this._inverse) {
			const edges = (polygons[0].length - 2) >> 1;
			count = edges * (edges + 5);
		} else {
			count = 0;
			for (let i = 0, n = polygons.length; i < n; i++)
				count += 3 + ((polygons[i].length - 2) >> 1);
		}
		this._maxClippedVertices = Math.min(2147483647, count);
		const v = clippingPolygon;
		let minX = v[0], minY = v[1], maxX = minX, maxY = minY;
		for (let i = 2, n = clippingPolygon.length; i < n; i += 2) {
			const x = v[i], y = v[i + 1];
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

	/** Ends clipping. If a slot is specified, clipping only ends if it is the clip attachment's end slot. */
	clipEnd (slot?: Slot) {
		if (this._clipAttachment == null) return;
		if (slot != null && this._clipAttachment.endSlot !== slot.data) return;
		this._clipAttachment = null;
		this.prepared = false;
		this.triangulated = false;
		if (this.decomposed) {
			this.decomposed = false;
			this.clippingPolygons.length = 0;
		}
	}

	isClipping (): boolean {
		return this._clipAttachment != null;
	}

	/** The active clipping attachment, or null. */
	get clipAttachment (): ClippingAttachment | null {
		return this._clipAttachment;
	}

	/** Incremented each time clipping starts. */
	get version (): number {
		return this._version;
	}

	/** Inverse set when clipping started. */
	get inverse (): boolean {
		return this._inverse;
	}

	/** The world space clip polygon, made convex for non-convex inverse clips. */
	getPolygon (): number[] {
		this.prepare();
		return this.clippingPolygon;
	}

	/** Triangulates {@link getPolygon}, once per clip. The returned array is reused. */
	triangulate (): number[] {
		this.prepare();
		// biome-ignore lint/style/noNonNullAssertion: set when triangulated
		if (this.triangulated) return this.triangles!;
		this.triangulated = true;
		const polygon = this.clippingPolygon;
		let triangles: number[];
		if (this.single) { // Without the closing point.
			const size = polygon.length, x = polygon[size - 2], y = polygon[size - 1];
			polygon.length = size - 2;
			triangles = this.getTriangulator().triangulate(polygon);
			polygon.push(x, y);
		} else
			triangles = this.getTriangulator().triangulate(polygon);
		this.triangles = triangles;
		return triangles;
	}

	private getTriangulator (): Triangulator {
		if (this.triangulator == null) this.triangulator = new Triangulator();
		return this.triangulator;
	}

	/** Classifies x,y vertices against the active clip by their bounds: {@link Visibility.Visible} when no triangle needs
	 * clipping, {@link Visibility.Hidden} when clipping removes them all, else {@link Visibility.Partial}. Requires
	 * {@link isClipping}. */
	visibility (vertices: NumberArrayLike, offset: number, vertexCount: number): Visibility {
		this.prepareClip();
		let minX = Number.MAX_VALUE, minY = Number.MAX_VALUE, maxX = -Number.MAX_VALUE, maxY = -Number.MAX_VALUE;
		for (let i = offset, n = offset + (vertexCount << 1); i < n; i += 2) {
			const x = vertices[i], y = vertices[i + 1];
			if (x < minX) minX = x;
			if (y < minY) minY = y;
			if (x > maxX) maxX = x;
			if (y > maxY) maxY = y;
		}
		if (maxX <= this.minX || minX >= this.maxX || maxY <= this.minY || minY >= this.maxY)
			return this._inverse ? Visibility.Visible : Visibility.Hidden;
		if (this.clippingPolygons.length === 1 && minX >= this.minX && maxX <= this.maxX && minY >= this.minY && maxY <= this.maxY) {
			const polygon = this.clippingPolygons[0];
			if (SkeletonClipper.inside(polygon, minX, minY) && SkeletonClipper.inside(polygon, maxX, minY)
				&& SkeletonClipper.inside(polygon, maxX, maxY) && SkeletonClipper.inside(polygon, minX, maxY))
				return this._inverse ? Visibility.Hidden : Visibility.Visible;
		}
		return Visibility.Partial;
	}

	/** Conservative maximum vertices the clipTriangles methods can output per source triangle for the active clip. Requires
	 * {@link isClipping}. */
	maxClippedVertices (): number {
		this.prepareClip();
		return this._maxClippedVertices;
	}

	/** Clips x,y positions into {@link clippedVertices} and {@link clippedTriangles}. */
	clipTriangles (vertices: NumberArrayLike, triangles: NumberArrayLike, trianglesLength: number): boolean;

	/** Clips x,y positions and UVs, interpolated for vertices the clip introduces, appending to the arrays. Triangles index from
	 * the first vertex this call appends: a {@link ShortArray} holds them as uint16, so output over 65,536 vertices
	 * ({@link maxClippedVertices} per triangle) wraps them, an {@link IntArray} doesn't. Unclipped triangles are copied.
	 * @return False when no triangle crossed the clip, to draw the source unchanged. */
	clipTriangles (positions: NumberArrayLike, positionOffset: number, triangles: ArrayLike<number>, trianglesOffset: number,
		trianglesLength: number, uvs: NumberArrayLike, uvsOffset: number, clippedVertices: FloatArray, clippedUvs: FloatArray,
		clippedTriangles: ShortArray | IntArray): boolean;

	clipTriangles (positions: NumberArrayLike, positionOffsetOrTriangles: number | NumberArrayLike,
		trianglesOrLength: ArrayLike<number> | number, trianglesOffset?: number, trianglesLength?: number, uvs?: NumberArrayLike,
		uvsOffset?: number, clippedVertices?: FloatArray, clippedUvs?: FloatArray, clippedTriangles?: ShortArray | IntArray)
		: boolean {
		if (typeof positionOffsetOrTriangles !== "number")
			return this.clipTrianglesPositions(positions, positionOffsetOrTriangles, trianglesOrLength as number);
		// biome-ignore-start lint/style/noNonNullAssertion: all arguments are passed for this overload
		return this.clipTrianglesUvs(positions, positionOffsetOrTriangles, trianglesOrLength as ArrayLike<number>, trianglesOffset!,
			trianglesLength!, uvs!, uvsOffset!, clippedVertices!, clippedUvs!, clippedTriangles!);
		// biome-ignore-end lint/style/noNonNullAssertion: all arguments are passed for this overload
	}

	private clipTrianglesPositions (vertices: NumberArrayLike, triangles: NumberArrayLike, trianglesLength: number): boolean {
		this.prepareClip();
		const clippedVertices = this.clippedVertices;
		clippedVertices.length = 0;
		const clippedTriangles = this.clippedTriangles;
		clippedTriangles.length = 0;
		let index = 0;

		if (this._inverse) {
			const polygon = this.clippingPolygons[0];
			const inverseVertices = this.inverseVertices;
			for (let i = 0; i < trianglesLength; i += 3) {
				let t = triangles[i] << 1;
				const x1 = vertices[t], y1 = vertices[t + 1];
				t = triangles[i + 1] << 1;
				const x2 = vertices[t], y2 = vertices[t + 1];
				t = triangles[i + 2] << 1;
				const x3 = vertices[t], y3 = vertices[t + 1];
				this.clipInverse(x1, y1, x2, y2, x3, y3, polygon);

				const iv = inverseVertices;
				for (let offset = 0, nn = inverseVertices.length; offset < nn;) {
					const polygonSize = iv[offset++];
					const vertexCount = polygonSize >> 1;
					let s = clippedVertices.length;

					const cv = clippedVertices;
					cv.length = s + polygonSize;
					Utils.arrayCopy(iv, offset, cv, s, polygonSize);

					s = clippedTriangles.length;
					const ct = clippedTriangles;
					ct.length = s + 3 * (vertexCount - 2);
					for (let ii = 1; ii < vertexCount - 1; ii++, s += 3) {
						ct[s] = index;
						ct[s + 1] = index + ii;
						ct[s + 2] = index + ii + 1;
					}
					index += vertexCount;
					offset += polygonSize;
				}
			}
			return true;
		}

		const clipOutput = this.clipOutput;
		const polygons = this.clippingPolygons;
		const polygonsCount = polygons.length;
		let clipOutputItems: number[] | null = null;
		let hidden = false;
		for (let i = 0; i < trianglesLength; i += 3) {
			let t = triangles[i] << 1;
			const x1 = vertices[t], y1 = vertices[t + 1];
			t = triangles[i + 1] << 1;
			const x2 = vertices[t], y2 = vertices[t + 1];
			t = triangles[i + 2] << 1;
			const x3 = vertices[t], y3 = vertices[t + 1];
			const visibility = this.triangleVisibility(x1, y1, x2, y2, x3, y3);
			if (visibility === Visibility.Hidden) {
				hidden = true;
				continue;
			}
			for (let p = 0; p < polygonsCount; p++) {
				let s = clippedVertices.length;
				if (visibility === Visibility.Partial && this.clip(x1, y1, x2, y2, x3, y3, polygons[p])) {
					clipOutputItems = clipOutput;
					const clipOutputLength = clipOutput.length;
					if (clipOutputLength === 0) continue;
					const clipOutputCount = clipOutputLength >> 1;

					const cv = clippedVertices;
					cv.length = s + clipOutputLength;
					Utils.arrayCopy(clipOutputItems, 0, cv, s, clipOutputLength);

					s = clippedTriangles.length;
					const ct = clippedTriangles;
					ct.length = s + 3 * (clipOutputCount - 2);
					for (let ii = 1, nn = clipOutputCount - 1; ii < nn; ii++, s += 3) {
						ct[s] = index;
						ct[s + 1] = index + ii;
						ct[s + 2] = index + ii + 1;
					}
					index += clipOutputCount;
				} else {
					const cv = clippedVertices;
					cv.length = s + 3 * 2;
					cv[s] = x1;
					cv[s + 1] = y1;
					cv[s + 2] = x2;
					cv[s + 3] = y2;
					cv[s + 4] = x3;
					cv[s + 5] = y3;

					s = clippedTriangles.length;
					const ct = clippedTriangles;
					ct.length = s + 3;
					ct[s] = index;
					ct[s + 1] = index + 1;
					ct[s + 2] = index + 2;
					index += 3;
					break;
				}
			}
		}
		return clipOutputItems != null || hidden;
	}

	private clipTrianglesUvs (positions: NumberArrayLike, positionOffset: number, triangles: ArrayLike<number>,
		trianglesOffset: number, trianglesLength: number, uvs: NumberArrayLike, uvsOffset: number, clippedVertices: FloatArray,
		clippedUvs: FloatArray, clippedTriangles: ShortArray | IntArray): boolean {
		this.prepareClip();
		let index = 0;
		const trianglesEnd = trianglesOffset + trianglesLength;

		if (this._inverse) {
			const polygon = this.clippingPolygons[0];
			const inverseVertices = this.inverseVertices;
			for (let i = trianglesOffset; i < trianglesEnd; i += 3) {
				const t1 = triangles[i], t2 = triangles[i + 1], t3 = triangles[i + 2];
				let p = positionOffset + (t1 << 1);
				const x1 = positions[p], y1 = positions[p + 1];
				p = positionOffset + (t2 << 1);
				const x2 = positions[p], y2 = positions[p + 1];
				p = positionOffset + (t3 << 1);
				const x3 = positions[p], y3 = positions[p + 1];
				this.clipInverse(x1, y1, x2, y2, x3, y3, polygon);
				const nn = inverseVertices.length;
				if (nn === 0) continue;

				let uv = uvsOffset + (t1 << 1);
				const u1 = uvs[uv], v1 = uvs[uv + 1];
				uv = uvsOffset + (t2 << 1);
				const u2 = uvs[uv], v2 = uvs[uv + 1];
				uv = uvsOffset + (t3 << 1);
				const u3 = uvs[uv], v3 = uvs[uv + 1];
				const d0 = y2 - y3, d1 = x3 - x2, d2 = x1 - x3, d4 = y3 - y1, d = 1 / (d0 * d2 + d1 * (y1 - y3));
				const iv = inverseVertices;
				for (let offset = 0; offset < nn;) {
					const polygonSize = iv[offset++];
					const vertexCount = polygonSize >> 1;
					let s = clippedVertices.size;
					const cv = clippedVertices.setSize(s + polygonSize), cu = clippedUvs.setSize(s + polygonSize);
					for (let ii = 0; ii < polygonSize; ii += 2, s += 2) {
						const x = iv[offset + ii], y = iv[offset + ii + 1];
						cv[s] = x;
						cv[s + 1] = y;
						const c0 = x - x3, c1 = y - y3, a = (d0 * c0 + d1 * c1) * d, b = (d4 * c0 + d2 * c1) * d, c = 1 - a - b;
						cu[s] = u1 * a + u2 * b + u3 * c;
						cu[s + 1] = v1 * a + v2 * b + v3 * c;
					}

					SkeletonClipper.fan(clippedTriangles, index, vertexCount);
					index += vertexCount;
					offset += polygonSize;
				}
			}
			return true;
		}

		const clipOutput = this.clipOutput;
		const polygons = this.clippingPolygons;
		const polygonsCount = polygons.length;
		let clipOutputItems: number[] | null = null;
		let hidden = false;
		for (let i = trianglesOffset; i < trianglesEnd; i += 3) {
			const t1 = triangles[i], t2 = triangles[i + 1], t3 = triangles[i + 2];
			let p = positionOffset + (t1 << 1);
			const x1 = positions[p], y1 = positions[p + 1];
			p = positionOffset + (t2 << 1);
			const x2 = positions[p], y2 = positions[p + 1];
			p = positionOffset + (t3 << 1);
			const x3 = positions[p], y3 = positions[p + 1];
			const visibility = this.triangleVisibility(x1, y1, x2, y2, x3, y3);
			if (visibility === Visibility.Hidden) {
				hidden = true;
				continue;
			}
			let uv = uvsOffset + (t1 << 1);
			const u1 = uvs[uv], v1 = uvs[uv + 1];
			uv = uvsOffset + (t2 << 1);
			const u2 = uvs[uv], v2 = uvs[uv + 1];
			uv = uvsOffset + (t3 << 1);
			const u3 = uvs[uv], v3 = uvs[uv + 1];
			let d0 = 0, d1 = 0, d2 = 0, d4 = 0, d = 0;
			for (let pi = 0; pi < polygonsCount; pi++) {
				let s = clippedVertices.size;
				if (visibility === Visibility.Partial && this.clip(x1, y1, x2, y2, x3, y3, polygons[pi])) {
					clipOutputItems = clipOutput;
					const clipOutputLength = clipOutput.length;
					if (clipOutputLength === 0) continue;
					const clipOutputCount = clipOutputLength >> 1;
					if (d === 0) {
						d0 = y2 - y3;
						d1 = x3 - x2;
						d2 = x1 - x3;
						d4 = y3 - y1;
						d = 1 / (d0 * d2 - d1 * d4);
					}

					const cv = clippedVertices.setSize(s + clipOutputLength), cu = clippedUvs.setSize(s + clipOutputLength);
					for (let ii = 0; ii < clipOutputLength; ii += 2, s += 2) {
						const x = clipOutputItems[ii], y = clipOutputItems[ii + 1];
						cv[s] = x;
						cv[s + 1] = y;
						const c0 = x - x3, c1 = y - y3, a = (d0 * c0 + d1 * c1) * d, b = (d4 * c0 + d2 * c1) * d, c = 1 - a - b;
						cu[s] = u1 * a + u2 * b + u3 * c;
						cu[s + 1] = v1 * a + v2 * b + v3 * c;
					}

					SkeletonClipper.fan(clippedTriangles, index, clipOutputCount);
					index += clipOutputCount;
				} else {
					const cv = clippedVertices.setSize(s + 6), cu = clippedUvs.setSize(s + 6);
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

					SkeletonClipper.fan(clippedTriangles, index, 3);
					index += 3;
					break;
				}
			}
		}
		return clipOutputItems != null || hidden;
	}

	/** Appends a polygon's fan triangles. A {@link ShortArray} wraps indices past 65,535. */
	private static fan (triangles: ShortArray | IntArray, index: number, vertexCount: number) {
		let s = triangles.size;
		const t = triangles.setSize(s + 3 * (vertexCount - 2));
		for (let i = 1, n = vertexCount - 1; i < n; i++, s += 3) {
			t[s] = index;
			t[s + 1] = index + i;
			t[s + 2] = index + i + 1;
		}
	}

	/** For non-inverse clips. {@link Visibility.Visible} uses {@link clip}'s edge test, so skipping it is exact. */
	private triangleVisibility (x1: number, y1: number, x2: number, y2: number, x3: number, y3: number): Visibility {
		const minX = Math.min(x1, Math.min(x2, x3)), maxX = Math.max(x1, Math.max(x2, x3));
		const minY = Math.min(y1, Math.min(y2, y3)), maxY = Math.max(y1, Math.max(y2, y3));
		if (maxX <= this.minX || minX >= this.maxX || maxY <= this.minY || minY >= this.maxY) return Visibility.Hidden;
		if (this.clippingPolygons.length !== 1 || minX < this.minX || maxX > this.maxX || minY < this.minY || maxY > this.maxY)
			return Visibility.Partial;
		const polygon = this.clippingPolygons[0];
		const v = polygon;
		for (let i = 0, last = polygon.length - 4; i <= last; i += 2) {
			const edgeX = v[i], edgeY = v[i + 1], ex = edgeX - v[i + 2], ey = edgeY - v[i + 3];
			if (ey * (edgeX - x1) - ex * (edgeY - y1) <= 0 || ey * (edgeX - x2) - ex * (edgeY - y2) <= 0
				|| ey * (edgeX - x3) - ex * (edgeY - y3) <= 0) return Visibility.Partial;
		}
		return Visibility.Visible;
	}

	private clip (x1: number, y1: number, x2: number, y2: number, x3: number, y3: number, polygon: number[]): boolean {
		const originalOutput = this.clipOutput;
		let clipped = false;

		let input: number[], output: number[]; // Avoid copy at the end.
		if (polygon.length % 4 >= 2) {
			input = this.clipOutput;
			output = this.scratch;
		} else {
			input = this.scratch;
			output = this.clipOutput;
		}

		const v = polygon;
		let iv = input;
		iv.length = 8;
		iv[0] = x1;
		iv[1] = y1;
		iv[2] = x2;
		iv[3] = y2;
		iv[4] = x3;
		iv[5] = y3;
		iv[6] = x1;
		iv[7] = y1;

		for (let i = 0, last = polygon.length - 4; i <= last; i += 2) {
			const edgeX = v[i], edgeY = v[i + 1], ex = edgeX - v[i + 2], ey = edgeY - v[i + 3];
			const n = input.length;
			let o = 0;
			iv = input;
			const ov = output; // At most 2 vertices per edge.
			x1 = iv[0];
			y1 = iv[1];
			let s1 = ey * (edgeX - x1) - ex * (edgeY - y1);
			for (let ii = 2; ii < n; ii += 2) {
				x2 = iv[ii];
				y2 = iv[ii + 1];
				const s2 = ey * (edgeX - x2) - ex * (edgeY - y2);
				if (s1 > 0 && s2 > 0) { // v1 in, v2 in
					ov[o] = x2;
					ov[o + 1] = y2;
					o += 2;
				} else if (s1 > 0 || s2 > 0) { // Crossing.
					const t = s1 / (s1 - s2); // From the classifying distances, so 0 <= t <= 1.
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
			if (o === 0) { // All outside.
				originalOutput.length = 0;
				return true;
			}
			ov[o] = ov[0];
			ov[o + 1] = ov[1];
			output.length = o + 2;

			const temp = output;
			output = input;
			input = temp;
		}

		if (originalOutput !== input) {
			const n = input.length - 2;
			originalOutput.length = n;
			Utils.arrayCopy(input, 0, originalOutput, 0, n);
		} else
			originalOutput.length = originalOutput.length - 2;

		return clipped;
	}

	private clipInverse (x1: number, y1: number, x2: number, y2: number, x3: number, y3: number, polygon: number[]) {
		const inverseVertices = this.inverseVertices;
		inverseVertices.length = 0;

		let input: number[], output: number[]; // Avoid copy at the end.
		if (polygon.length % 4 >= 2) {
			input = this.clipOutput;
			output = this.scratch;
		} else {
			input = this.scratch;
			output = this.clipOutput;
		}

		const v = polygon;
		let iv = input;
		iv.length = 8;
		iv[0] = x1;
		iv[1] = y1;
		iv[2] = x2;
		iv[3] = y2;
		iv[4] = x3;
		iv[5] = y3;
		iv[6] = x1;
		iv[7] = y1;

		for (let i = 0, last = polygon.length - 4; i <= last; i += 2) {
			const edgeX = v[i], edgeY = v[i + 1], ex = edgeX - v[i + 2], ey = edgeY - v[i + 3];
			const n = input.length, fragmentStart = inverseVertices.length;
			let o = 0, f = fragmentStart + 1;
			iv = input;
			const ov = output, fv = inverseVertices; // At most 2 vertices per edge.
			x1 = iv[0];
			y1 = iv[1];
			let s1 = ey * (edgeX - x1) - ex * (edgeY - y1);
			for (let ii = 2; ii < n; ii += 2) {
				x2 = iv[ii];
				y2 = iv[ii + 1];
				const s2 = ey * (edgeX - x2) - ex * (edgeY - y2);
				if (s1 > 0 && s2 > 0) { // v1 in, v2 in
					ov[o] = x2;
					ov[o + 1] = y2;
					o += 2;
				} else if (s1 > 0 || s2 > 0) { // Crossing.
					const t = s1 / (s1 - s2), cx = x1 + (x2 - x1) * t, cy = y1 + (y2 - y1) * t;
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

			const fragmentSize = f - fragmentStart - 1;
			if (fragmentSize >= 6) {
				fv[fragmentStart] = fragmentSize;
				inverseVertices.length = f;
			} else
				inverseVertices.length = fragmentStart; // Discards the values written past the size.

			if (o === 0) break; // All outside.
			ov[o] = ov[0];
			ov[o + 1] = ov[1];
			output.length = o + 2;

			const temp = output;
			output = input;
			input = temp;
		}
	}

	private makeClockwise (polygon: number[]): boolean {
		const v = polygon;
		const n = polygon.length;
		let flips = 0;
		let noCW = true, noCCW = true;
		let x = v[n - 2], y = v[n - 1], dx = x - v[n - 4], dy = y - v[n - 3], dir = dx !== 0 ? dx : dy, area = 0;
		for (let i = 0; i < n; i += 2) {
			const nx = v[i], ny = v[i + 1], ndx = nx - x, ndy = ny - y, ndir = ndx !== 0 ? ndx : ndy;
			area += x * ny - nx * y;
			const cross = dx * ndy - dy * ndx;
			noCCW = noCCW && cross <= 0;
			noCW = noCW && cross >= 0;
			if (dir * ndir <= 0) flips++;
			x = nx;
			y = ny;
			dx = ndx;
			dy = ndy;
			dir = ndir;
		}
		if (area >= 0) {
			for (let i = 0, lastX = n - 2, half = n >> 1; i < half; i += 2) {
				const tx = v[i], ty = v[i + 1];
				const other = lastX - i;
				v[i] = v[other];
				v[i + 1] = v[other + 1];
				v[other] = tx;
				v[other + 1] = ty;
			}
			return noCW && flips <= 2;
		}
		return noCCW && flips <= 2;
	}

	private makeConvex (polygon: number[]) {
		const n = polygon.length;
		const v = polygon, sorted = this.clipOutput;
		sorted.length = n;
		sorted[0] = v[0];
		sorted[1] = v[1];
		for (let i = 2; i < n; i += 2) {
			const x = v[i], y = v[i + 1];
			let p = i - 2;
			for (; p >= 0 && (sorted[p] > x || (sorted[p] === x && sorted[p + 1] > y)); p -= 2) {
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
		let s = 4;
		for (let i = 4; i < n; i += 2, s += 2) {
			const x = sorted[i], y = sorted[i + 1];
			while ((v[s - 2] - v[s - 4]) * (y - v[s - 3]) - (v[s - 1] - v[s - 3]) * (x - v[s - 4]) >= 0) {
				s -= 2;
				if (s === 2) break;
			}
			v[s] = x;
			v[s + 1] = y;
		}
		v[s] = sorted[n - 4];
		v[s + 1] = sorted[n - 3];
		const t = s;
		s += 2;
		for (let i = n - 6; i >= 0; i -= 2, s += 2) {
			const x = sorted[i], y = sorted[i + 1];
			while ((v[s - 2] - v[s - 4]) * (y - v[s - 3]) - (v[s - 1] - v[s - 3]) * (x - v[s - 4]) >= 0) {
				s -= 2;
				if (s === t) break;
			}
			v[s] = x;
			v[s + 1] = y;
		}
		polygon.length = s - 2;
	}

	private static inside (polygon: number[], x: number, y: number): boolean {
		const v = polygon;
		for (let i = 0, last = polygon.length - 4; i <= last; i += 2) {
			const edgeX = v[i], edgeY = v[i + 1], ex = edgeX - v[i + 2], ey = edgeY - v[i + 3];
			if (ey * (edgeX - x) - ex * (edgeY - y) <= 0) return false;
		}
		return true;
	}
}
