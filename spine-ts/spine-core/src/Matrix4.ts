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

import { Vector3 } from "./Vector3.js";

/** A 4x4 matrix stored in column-major order, as projections are passed to the render compiler. Index the values with the
 * `M` constants, where the first digit is the row and the second the column. */
export class Matrix4 {
	private static xAxis: Vector3 | undefined; // Created at first use: Vector3 imports Matrix4.
	private static yAxis: Vector3;
	private static zAxis: Vector3;
	private static tmpMatrix: Matrix4;

	static readonly M00 = 0;
	static readonly M01 = 4;
	static readonly M02 = 8;
	static readonly M03 = 12;
	static readonly M10 = 1;
	static readonly M11 = 5;
	static readonly M12 = 9;
	static readonly M13 = 13;
	static readonly M20 = 2;
	static readonly M21 = 6;
	static readonly M22 = 10;
	static readonly M23 = 14;
	static readonly M30 = 3;
	static readonly M31 = 7;
	static readonly M32 = 11;
	static readonly M33 = 15;

	/** The 16 matrix values, initially the identity. */
	readonly values = new Float32Array(16);
	private readonly temp = new Float32Array(16);

	constructor () {
		const values = this.values;
		values[Matrix4.M00] = 1;
		values[Matrix4.M11] = 1;
		values[Matrix4.M22] = 1;
		values[Matrix4.M33] = 1;
	}

	/** Copies the values of the specified matrix. */
	set (matrix: Matrix4): this {
		this.values.set(matrix.values);
		return this;
	}

	/** Copies 16 values in column-major order. */
	setValues (values: ArrayLike<number>): Matrix4 {
		this.values.set(values);
		return this;
	}

	transpose (): Matrix4 {
		const t = this.temp;
		const v = this.values;
		t[Matrix4.M00] = v[Matrix4.M00];
		t[Matrix4.M01] = v[Matrix4.M10];
		t[Matrix4.M02] = v[Matrix4.M20];
		t[Matrix4.M03] = v[Matrix4.M30];
		t[Matrix4.M10] = v[Matrix4.M01];
		t[Matrix4.M11] = v[Matrix4.M11];
		t[Matrix4.M12] = v[Matrix4.M21];
		t[Matrix4.M13] = v[Matrix4.M31];
		t[Matrix4.M20] = v[Matrix4.M02];
		t[Matrix4.M21] = v[Matrix4.M12];
		t[Matrix4.M22] = v[Matrix4.M22];
		t[Matrix4.M23] = v[Matrix4.M32];
		t[Matrix4.M30] = v[Matrix4.M03];
		t[Matrix4.M31] = v[Matrix4.M13];
		t[Matrix4.M32] = v[Matrix4.M23];
		t[Matrix4.M33] = v[Matrix4.M33];
		return this.setValues(t);
	}

	identity (): Matrix4 {
		const v = this.values;
		v[Matrix4.M00] = 1;
		v[Matrix4.M01] = 0;
		v[Matrix4.M02] = 0;
		v[Matrix4.M03] = 0;
		v[Matrix4.M10] = 0;
		v[Matrix4.M11] = 1;
		v[Matrix4.M12] = 0;
		v[Matrix4.M13] = 0;
		v[Matrix4.M20] = 0;
		v[Matrix4.M21] = 0;
		v[Matrix4.M22] = 1;
		v[Matrix4.M23] = 0;
		v[Matrix4.M30] = 0;
		v[Matrix4.M31] = 0;
		v[Matrix4.M32] = 0;
		v[Matrix4.M33] = 1;
		return this;
	}

	invert (): Matrix4 {
		const v = this.values;
		const t = this.temp;
		const l_det = v[Matrix4.M30] * v[Matrix4.M21] * v[Matrix4.M12] * v[Matrix4.M03] - v[Matrix4.M20] * v[Matrix4.M31] * v[Matrix4.M12] * v[Matrix4.M03] - v[Matrix4.M30] * v[Matrix4.M11] * v[Matrix4.M22] * v[Matrix4.M03]
			+ v[Matrix4.M10] * v[Matrix4.M31] * v[Matrix4.M22] * v[Matrix4.M03] + v[Matrix4.M20] * v[Matrix4.M11] * v[Matrix4.M32] * v[Matrix4.M03] - v[Matrix4.M10] * v[Matrix4.M21] * v[Matrix4.M32] * v[Matrix4.M03]
			- v[Matrix4.M30] * v[Matrix4.M21] * v[Matrix4.M02] * v[Matrix4.M13] + v[Matrix4.M20] * v[Matrix4.M31] * v[Matrix4.M02] * v[Matrix4.M13] + v[Matrix4.M30] * v[Matrix4.M01] * v[Matrix4.M22] * v[Matrix4.M13]
			- v[Matrix4.M00] * v[Matrix4.M31] * v[Matrix4.M22] * v[Matrix4.M13] - v[Matrix4.M20] * v[Matrix4.M01] * v[Matrix4.M32] * v[Matrix4.M13] + v[Matrix4.M00] * v[Matrix4.M21] * v[Matrix4.M32] * v[Matrix4.M13]
			+ v[Matrix4.M30] * v[Matrix4.M11] * v[Matrix4.M02] * v[Matrix4.M23] - v[Matrix4.M10] * v[Matrix4.M31] * v[Matrix4.M02] * v[Matrix4.M23] - v[Matrix4.M30] * v[Matrix4.M01] * v[Matrix4.M12] * v[Matrix4.M23]
			+ v[Matrix4.M00] * v[Matrix4.M31] * v[Matrix4.M12] * v[Matrix4.M23] + v[Matrix4.M10] * v[Matrix4.M01] * v[Matrix4.M32] * v[Matrix4.M23] - v[Matrix4.M00] * v[Matrix4.M11] * v[Matrix4.M32] * v[Matrix4.M23]
			- v[Matrix4.M20] * v[Matrix4.M11] * v[Matrix4.M02] * v[Matrix4.M33] + v[Matrix4.M10] * v[Matrix4.M21] * v[Matrix4.M02] * v[Matrix4.M33] + v[Matrix4.M20] * v[Matrix4.M01] * v[Matrix4.M12] * v[Matrix4.M33]
			- v[Matrix4.M00] * v[Matrix4.M21] * v[Matrix4.M12] * v[Matrix4.M33] - v[Matrix4.M10] * v[Matrix4.M01] * v[Matrix4.M22] * v[Matrix4.M33] + v[Matrix4.M00] * v[Matrix4.M11] * v[Matrix4.M22] * v[Matrix4.M33];
		if (l_det === 0) throw new Error("non-invertible matrix");
		const inv_det = 1.0 / l_det;
		t[Matrix4.M00] = v[Matrix4.M12] * v[Matrix4.M23] * v[Matrix4.M31] - v[Matrix4.M13] * v[Matrix4.M22] * v[Matrix4.M31] + v[Matrix4.M13] * v[Matrix4.M21] * v[Matrix4.M32]
			- v[Matrix4.M11] * v[Matrix4.M23] * v[Matrix4.M32] - v[Matrix4.M12] * v[Matrix4.M21] * v[Matrix4.M33] + v[Matrix4.M11] * v[Matrix4.M22] * v[Matrix4.M33];
		t[Matrix4.M01] = v[Matrix4.M03] * v[Matrix4.M22] * v[Matrix4.M31] - v[Matrix4.M02] * v[Matrix4.M23] * v[Matrix4.M31] - v[Matrix4.M03] * v[Matrix4.M21] * v[Matrix4.M32]
			+ v[Matrix4.M01] * v[Matrix4.M23] * v[Matrix4.M32] + v[Matrix4.M02] * v[Matrix4.M21] * v[Matrix4.M33] - v[Matrix4.M01] * v[Matrix4.M22] * v[Matrix4.M33];
		t[Matrix4.M02] = v[Matrix4.M02] * v[Matrix4.M13] * v[Matrix4.M31] - v[Matrix4.M03] * v[Matrix4.M12] * v[Matrix4.M31] + v[Matrix4.M03] * v[Matrix4.M11] * v[Matrix4.M32]
			- v[Matrix4.M01] * v[Matrix4.M13] * v[Matrix4.M32] - v[Matrix4.M02] * v[Matrix4.M11] * v[Matrix4.M33] + v[Matrix4.M01] * v[Matrix4.M12] * v[Matrix4.M33];
		t[Matrix4.M03] = v[Matrix4.M03] * v[Matrix4.M12] * v[Matrix4.M21] - v[Matrix4.M02] * v[Matrix4.M13] * v[Matrix4.M21] - v[Matrix4.M03] * v[Matrix4.M11] * v[Matrix4.M22]
			+ v[Matrix4.M01] * v[Matrix4.M13] * v[Matrix4.M22] + v[Matrix4.M02] * v[Matrix4.M11] * v[Matrix4.M23] - v[Matrix4.M01] * v[Matrix4.M12] * v[Matrix4.M23];
		t[Matrix4.M10] = v[Matrix4.M13] * v[Matrix4.M22] * v[Matrix4.M30] - v[Matrix4.M12] * v[Matrix4.M23] * v[Matrix4.M30] - v[Matrix4.M13] * v[Matrix4.M20] * v[Matrix4.M32]
			+ v[Matrix4.M10] * v[Matrix4.M23] * v[Matrix4.M32] + v[Matrix4.M12] * v[Matrix4.M20] * v[Matrix4.M33] - v[Matrix4.M10] * v[Matrix4.M22] * v[Matrix4.M33];
		t[Matrix4.M11] = v[Matrix4.M02] * v[Matrix4.M23] * v[Matrix4.M30] - v[Matrix4.M03] * v[Matrix4.M22] * v[Matrix4.M30] + v[Matrix4.M03] * v[Matrix4.M20] * v[Matrix4.M32]
			- v[Matrix4.M00] * v[Matrix4.M23] * v[Matrix4.M32] - v[Matrix4.M02] * v[Matrix4.M20] * v[Matrix4.M33] + v[Matrix4.M00] * v[Matrix4.M22] * v[Matrix4.M33];
		t[Matrix4.M12] = v[Matrix4.M03] * v[Matrix4.M12] * v[Matrix4.M30] - v[Matrix4.M02] * v[Matrix4.M13] * v[Matrix4.M30] - v[Matrix4.M03] * v[Matrix4.M10] * v[Matrix4.M32]
			+ v[Matrix4.M00] * v[Matrix4.M13] * v[Matrix4.M32] + v[Matrix4.M02] * v[Matrix4.M10] * v[Matrix4.M33] - v[Matrix4.M00] * v[Matrix4.M12] * v[Matrix4.M33];
		t[Matrix4.M13] = v[Matrix4.M02] * v[Matrix4.M13] * v[Matrix4.M20] - v[Matrix4.M03] * v[Matrix4.M12] * v[Matrix4.M20] + v[Matrix4.M03] * v[Matrix4.M10] * v[Matrix4.M22]
			- v[Matrix4.M00] * v[Matrix4.M13] * v[Matrix4.M22] - v[Matrix4.M02] * v[Matrix4.M10] * v[Matrix4.M23] + v[Matrix4.M00] * v[Matrix4.M12] * v[Matrix4.M23];
		t[Matrix4.M20] = v[Matrix4.M11] * v[Matrix4.M23] * v[Matrix4.M30] - v[Matrix4.M13] * v[Matrix4.M21] * v[Matrix4.M30] + v[Matrix4.M13] * v[Matrix4.M20] * v[Matrix4.M31]
			- v[Matrix4.M10] * v[Matrix4.M23] * v[Matrix4.M31] - v[Matrix4.M11] * v[Matrix4.M20] * v[Matrix4.M33] + v[Matrix4.M10] * v[Matrix4.M21] * v[Matrix4.M33];
		t[Matrix4.M21] = v[Matrix4.M03] * v[Matrix4.M21] * v[Matrix4.M30] - v[Matrix4.M01] * v[Matrix4.M23] * v[Matrix4.M30] - v[Matrix4.M03] * v[Matrix4.M20] * v[Matrix4.M31]
			+ v[Matrix4.M00] * v[Matrix4.M23] * v[Matrix4.M31] + v[Matrix4.M01] * v[Matrix4.M20] * v[Matrix4.M33] - v[Matrix4.M00] * v[Matrix4.M21] * v[Matrix4.M33];
		t[Matrix4.M22] = v[Matrix4.M01] * v[Matrix4.M13] * v[Matrix4.M30] - v[Matrix4.M03] * v[Matrix4.M11] * v[Matrix4.M30] + v[Matrix4.M03] * v[Matrix4.M10] * v[Matrix4.M31]
			- v[Matrix4.M00] * v[Matrix4.M13] * v[Matrix4.M31] - v[Matrix4.M01] * v[Matrix4.M10] * v[Matrix4.M33] + v[Matrix4.M00] * v[Matrix4.M11] * v[Matrix4.M33];
		t[Matrix4.M23] = v[Matrix4.M03] * v[Matrix4.M11] * v[Matrix4.M20] - v[Matrix4.M01] * v[Matrix4.M13] * v[Matrix4.M20] - v[Matrix4.M03] * v[Matrix4.M10] * v[Matrix4.M21]
			+ v[Matrix4.M00] * v[Matrix4.M13] * v[Matrix4.M21] + v[Matrix4.M01] * v[Matrix4.M10] * v[Matrix4.M23] - v[Matrix4.M00] * v[Matrix4.M11] * v[Matrix4.M23];
		t[Matrix4.M30] = v[Matrix4.M12] * v[Matrix4.M21] * v[Matrix4.M30] - v[Matrix4.M11] * v[Matrix4.M22] * v[Matrix4.M30] - v[Matrix4.M12] * v[Matrix4.M20] * v[Matrix4.M31]
			+ v[Matrix4.M10] * v[Matrix4.M22] * v[Matrix4.M31] + v[Matrix4.M11] * v[Matrix4.M20] * v[Matrix4.M32] - v[Matrix4.M10] * v[Matrix4.M21] * v[Matrix4.M32];
		t[Matrix4.M31] = v[Matrix4.M01] * v[Matrix4.M22] * v[Matrix4.M30] - v[Matrix4.M02] * v[Matrix4.M21] * v[Matrix4.M30] + v[Matrix4.M02] * v[Matrix4.M20] * v[Matrix4.M31]
			- v[Matrix4.M00] * v[Matrix4.M22] * v[Matrix4.M31] - v[Matrix4.M01] * v[Matrix4.M20] * v[Matrix4.M32] + v[Matrix4.M00] * v[Matrix4.M21] * v[Matrix4.M32];
		t[Matrix4.M32] = v[Matrix4.M02] * v[Matrix4.M11] * v[Matrix4.M30] - v[Matrix4.M01] * v[Matrix4.M12] * v[Matrix4.M30] - v[Matrix4.M02] * v[Matrix4.M10] * v[Matrix4.M31]
			+ v[Matrix4.M00] * v[Matrix4.M12] * v[Matrix4.M31] + v[Matrix4.M01] * v[Matrix4.M10] * v[Matrix4.M32] - v[Matrix4.M00] * v[Matrix4.M11] * v[Matrix4.M32];
		t[Matrix4.M33] = v[Matrix4.M01] * v[Matrix4.M12] * v[Matrix4.M20] - v[Matrix4.M02] * v[Matrix4.M11] * v[Matrix4.M20] + v[Matrix4.M02] * v[Matrix4.M10] * v[Matrix4.M21]
			- v[Matrix4.M00] * v[Matrix4.M12] * v[Matrix4.M21] - v[Matrix4.M01] * v[Matrix4.M10] * v[Matrix4.M22] + v[Matrix4.M00] * v[Matrix4.M11] * v[Matrix4.M22];
		v[Matrix4.M00] = t[Matrix4.M00] * inv_det;
		v[Matrix4.M01] = t[Matrix4.M01] * inv_det;
		v[Matrix4.M02] = t[Matrix4.M02] * inv_det;
		v[Matrix4.M03] = t[Matrix4.M03] * inv_det;
		v[Matrix4.M10] = t[Matrix4.M10] * inv_det;
		v[Matrix4.M11] = t[Matrix4.M11] * inv_det;
		v[Matrix4.M12] = t[Matrix4.M12] * inv_det;
		v[Matrix4.M13] = t[Matrix4.M13] * inv_det;
		v[Matrix4.M20] = t[Matrix4.M20] * inv_det;
		v[Matrix4.M21] = t[Matrix4.M21] * inv_det;
		v[Matrix4.M22] = t[Matrix4.M22] * inv_det;
		v[Matrix4.M23] = t[Matrix4.M23] * inv_det;
		v[Matrix4.M30] = t[Matrix4.M30] * inv_det;
		v[Matrix4.M31] = t[Matrix4.M31] * inv_det;
		v[Matrix4.M32] = t[Matrix4.M32] * inv_det;
		v[Matrix4.M33] = t[Matrix4.M33] * inv_det;
		return this;
	}

	determinant (): number {
		const v = this.values;
		return v[Matrix4.M30] * v[Matrix4.M21] * v[Matrix4.M12] * v[Matrix4.M03] - v[Matrix4.M20] * v[Matrix4.M31] * v[Matrix4.M12] * v[Matrix4.M03] - v[Matrix4.M30] * v[Matrix4.M11] * v[Matrix4.M22] * v[Matrix4.M03]
			+ v[Matrix4.M10] * v[Matrix4.M31] * v[Matrix4.M22] * v[Matrix4.M03] + v[Matrix4.M20] * v[Matrix4.M11] * v[Matrix4.M32] * v[Matrix4.M03] - v[Matrix4.M10] * v[Matrix4.M21] * v[Matrix4.M32] * v[Matrix4.M03]
			- v[Matrix4.M30] * v[Matrix4.M21] * v[Matrix4.M02] * v[Matrix4.M13] + v[Matrix4.M20] * v[Matrix4.M31] * v[Matrix4.M02] * v[Matrix4.M13] + v[Matrix4.M30] * v[Matrix4.M01] * v[Matrix4.M22] * v[Matrix4.M13]
			- v[Matrix4.M00] * v[Matrix4.M31] * v[Matrix4.M22] * v[Matrix4.M13] - v[Matrix4.M20] * v[Matrix4.M01] * v[Matrix4.M32] * v[Matrix4.M13] + v[Matrix4.M00] * v[Matrix4.M21] * v[Matrix4.M32] * v[Matrix4.M13]
			+ v[Matrix4.M30] * v[Matrix4.M11] * v[Matrix4.M02] * v[Matrix4.M23] - v[Matrix4.M10] * v[Matrix4.M31] * v[Matrix4.M02] * v[Matrix4.M23] - v[Matrix4.M30] * v[Matrix4.M01] * v[Matrix4.M12] * v[Matrix4.M23]
			+ v[Matrix4.M00] * v[Matrix4.M31] * v[Matrix4.M12] * v[Matrix4.M23] + v[Matrix4.M10] * v[Matrix4.M01] * v[Matrix4.M32] * v[Matrix4.M23] - v[Matrix4.M00] * v[Matrix4.M11] * v[Matrix4.M32] * v[Matrix4.M23]
			- v[Matrix4.M20] * v[Matrix4.M11] * v[Matrix4.M02] * v[Matrix4.M33] + v[Matrix4.M10] * v[Matrix4.M21] * v[Matrix4.M02] * v[Matrix4.M33] + v[Matrix4.M20] * v[Matrix4.M01] * v[Matrix4.M12] * v[Matrix4.M33]
			- v[Matrix4.M00] * v[Matrix4.M21] * v[Matrix4.M12] * v[Matrix4.M33] - v[Matrix4.M10] * v[Matrix4.M01] * v[Matrix4.M22] * v[Matrix4.M33] + v[Matrix4.M00] * v[Matrix4.M11] * v[Matrix4.M22] * v[Matrix4.M33];
	}

	translate (x: number, y: number, z: number): Matrix4 {
		const v = this.values;
		v[Matrix4.M03] += x;
		v[Matrix4.M13] += y;
		v[Matrix4.M23] += z;
		return this;
	}

	copy (): Matrix4 {
		return new Matrix4().setValues(this.values);
	}

	projection (near: number, far: number, fovy: number, aspectRatio: number): Matrix4 {
		this.identity();
		const l_fd = (1.0 / Math.tan((fovy * (Math.PI / 180)) / 2.0));
		const l_a1 = (far + near) / (near - far);
		const l_a2 = (2 * far * near) / (near - far);
		const v = this.values;
		v[Matrix4.M00] = l_fd / aspectRatio;
		v[Matrix4.M10] = 0;
		v[Matrix4.M20] = 0;
		v[Matrix4.M30] = 0;
		v[Matrix4.M01] = 0;
		v[Matrix4.M11] = l_fd;
		v[Matrix4.M21] = 0;
		v[Matrix4.M31] = 0;
		v[Matrix4.M02] = 0;
		v[Matrix4.M12] = 0;
		v[Matrix4.M22] = l_a1;
		v[Matrix4.M32] = -1;
		v[Matrix4.M03] = 0;
		v[Matrix4.M13] = 0;
		v[Matrix4.M23] = l_a2;
		v[Matrix4.M33] = 0;
		return this;
	}

	ortho2d (x: number, y: number, width: number, height: number): Matrix4 {
		return this.ortho(x, x + width, y, y + height, 0, 1);
	}

	ortho (left: number, right: number, bottom: number, top: number, near: number, far: number): Matrix4 {
		this.identity();
		const x_orth = 2 / (right - left);
		const y_orth = 2 / (top - bottom);
		const z_orth = -2 / (far - near);

		const tx = -(right + left) / (right - left);
		const ty = -(top + bottom) / (top - bottom);
		const tz = -(far + near) / (far - near);

		const v = this.values;
		v[Matrix4.M00] = x_orth;
		v[Matrix4.M10] = 0;
		v[Matrix4.M20] = 0;
		v[Matrix4.M30] = 0;
		v[Matrix4.M01] = 0;
		v[Matrix4.M11] = y_orth;
		v[Matrix4.M21] = 0;
		v[Matrix4.M31] = 0;
		v[Matrix4.M02] = 0;
		v[Matrix4.M12] = 0;
		v[Matrix4.M22] = z_orth;
		v[Matrix4.M32] = 0;
		v[Matrix4.M03] = tx;
		v[Matrix4.M13] = ty;
		v[Matrix4.M23] = tz;
		v[Matrix4.M33] = 1;
		return this;
	}

	multiply (matrix: Matrix4): Matrix4 {
		const t = this.temp;
		const v = this.values;
		const m = matrix.values;
		t[Matrix4.M00] = v[Matrix4.M00] * m[Matrix4.M00] + v[Matrix4.M01] * m[Matrix4.M10] + v[Matrix4.M02] * m[Matrix4.M20] + v[Matrix4.M03] * m[Matrix4.M30];
		t[Matrix4.M01] = v[Matrix4.M00] * m[Matrix4.M01] + v[Matrix4.M01] * m[Matrix4.M11] + v[Matrix4.M02] * m[Matrix4.M21] + v[Matrix4.M03] * m[Matrix4.M31];
		t[Matrix4.M02] = v[Matrix4.M00] * m[Matrix4.M02] + v[Matrix4.M01] * m[Matrix4.M12] + v[Matrix4.M02] * m[Matrix4.M22] + v[Matrix4.M03] * m[Matrix4.M32];
		t[Matrix4.M03] = v[Matrix4.M00] * m[Matrix4.M03] + v[Matrix4.M01] * m[Matrix4.M13] + v[Matrix4.M02] * m[Matrix4.M23] + v[Matrix4.M03] * m[Matrix4.M33];
		t[Matrix4.M10] = v[Matrix4.M10] * m[Matrix4.M00] + v[Matrix4.M11] * m[Matrix4.M10] + v[Matrix4.M12] * m[Matrix4.M20] + v[Matrix4.M13] * m[Matrix4.M30];
		t[Matrix4.M11] = v[Matrix4.M10] * m[Matrix4.M01] + v[Matrix4.M11] * m[Matrix4.M11] + v[Matrix4.M12] * m[Matrix4.M21] + v[Matrix4.M13] * m[Matrix4.M31];
		t[Matrix4.M12] = v[Matrix4.M10] * m[Matrix4.M02] + v[Matrix4.M11] * m[Matrix4.M12] + v[Matrix4.M12] * m[Matrix4.M22] + v[Matrix4.M13] * m[Matrix4.M32];
		t[Matrix4.M13] = v[Matrix4.M10] * m[Matrix4.M03] + v[Matrix4.M11] * m[Matrix4.M13] + v[Matrix4.M12] * m[Matrix4.M23] + v[Matrix4.M13] * m[Matrix4.M33];
		t[Matrix4.M20] = v[Matrix4.M20] * m[Matrix4.M00] + v[Matrix4.M21] * m[Matrix4.M10] + v[Matrix4.M22] * m[Matrix4.M20] + v[Matrix4.M23] * m[Matrix4.M30];
		t[Matrix4.M21] = v[Matrix4.M20] * m[Matrix4.M01] + v[Matrix4.M21] * m[Matrix4.M11] + v[Matrix4.M22] * m[Matrix4.M21] + v[Matrix4.M23] * m[Matrix4.M31];
		t[Matrix4.M22] = v[Matrix4.M20] * m[Matrix4.M02] + v[Matrix4.M21] * m[Matrix4.M12] + v[Matrix4.M22] * m[Matrix4.M22] + v[Matrix4.M23] * m[Matrix4.M32];
		t[Matrix4.M23] = v[Matrix4.M20] * m[Matrix4.M03] + v[Matrix4.M21] * m[Matrix4.M13] + v[Matrix4.M22] * m[Matrix4.M23] + v[Matrix4.M23] * m[Matrix4.M33];
		t[Matrix4.M30] = v[Matrix4.M30] * m[Matrix4.M00] + v[Matrix4.M31] * m[Matrix4.M10] + v[Matrix4.M32] * m[Matrix4.M20] + v[Matrix4.M33] * m[Matrix4.M30];
		t[Matrix4.M31] = v[Matrix4.M30] * m[Matrix4.M01] + v[Matrix4.M31] * m[Matrix4.M11] + v[Matrix4.M32] * m[Matrix4.M21] + v[Matrix4.M33] * m[Matrix4.M31];
		t[Matrix4.M32] = v[Matrix4.M30] * m[Matrix4.M02] + v[Matrix4.M31] * m[Matrix4.M12] + v[Matrix4.M32] * m[Matrix4.M22] + v[Matrix4.M33] * m[Matrix4.M32];
		t[Matrix4.M33] = v[Matrix4.M30] * m[Matrix4.M03] + v[Matrix4.M31] * m[Matrix4.M13] + v[Matrix4.M32] * m[Matrix4.M23] + v[Matrix4.M33] * m[Matrix4.M33];
		return this.setValues(this.temp);
	}

	multiplyLeft (matrix: Matrix4): Matrix4 {
		const t = this.temp;
		const v = this.values;
		const m = matrix.values;
		t[Matrix4.M00] = m[Matrix4.M00] * v[Matrix4.M00] + m[Matrix4.M01] * v[Matrix4.M10] + m[Matrix4.M02] * v[Matrix4.M20] + m[Matrix4.M03] * v[Matrix4.M30];
		t[Matrix4.M01] = m[Matrix4.M00] * v[Matrix4.M01] + m[Matrix4.M01] * v[Matrix4.M11] + m[Matrix4.M02] * v[Matrix4.M21] + m[Matrix4.M03] * v[Matrix4.M31];
		t[Matrix4.M02] = m[Matrix4.M00] * v[Matrix4.M02] + m[Matrix4.M01] * v[Matrix4.M12] + m[Matrix4.M02] * v[Matrix4.M22] + m[Matrix4.M03] * v[Matrix4.M32];
		t[Matrix4.M03] = m[Matrix4.M00] * v[Matrix4.M03] + m[Matrix4.M01] * v[Matrix4.M13] + m[Matrix4.M02] * v[Matrix4.M23] + m[Matrix4.M03] * v[Matrix4.M33];
		t[Matrix4.M10] = m[Matrix4.M10] * v[Matrix4.M00] + m[Matrix4.M11] * v[Matrix4.M10] + m[Matrix4.M12] * v[Matrix4.M20] + m[Matrix4.M13] * v[Matrix4.M30];
		t[Matrix4.M11] = m[Matrix4.M10] * v[Matrix4.M01] + m[Matrix4.M11] * v[Matrix4.M11] + m[Matrix4.M12] * v[Matrix4.M21] + m[Matrix4.M13] * v[Matrix4.M31];
		t[Matrix4.M12] = m[Matrix4.M10] * v[Matrix4.M02] + m[Matrix4.M11] * v[Matrix4.M12] + m[Matrix4.M12] * v[Matrix4.M22] + m[Matrix4.M13] * v[Matrix4.M32];
		t[Matrix4.M13] = m[Matrix4.M10] * v[Matrix4.M03] + m[Matrix4.M11] * v[Matrix4.M13] + m[Matrix4.M12] * v[Matrix4.M23] + m[Matrix4.M13] * v[Matrix4.M33];
		t[Matrix4.M20] = m[Matrix4.M20] * v[Matrix4.M00] + m[Matrix4.M21] * v[Matrix4.M10] + m[Matrix4.M22] * v[Matrix4.M20] + m[Matrix4.M23] * v[Matrix4.M30];
		t[Matrix4.M21] = m[Matrix4.M20] * v[Matrix4.M01] + m[Matrix4.M21] * v[Matrix4.M11] + m[Matrix4.M22] * v[Matrix4.M21] + m[Matrix4.M23] * v[Matrix4.M31];
		t[Matrix4.M22] = m[Matrix4.M20] * v[Matrix4.M02] + m[Matrix4.M21] * v[Matrix4.M12] + m[Matrix4.M22] * v[Matrix4.M22] + m[Matrix4.M23] * v[Matrix4.M32];
		t[Matrix4.M23] = m[Matrix4.M20] * v[Matrix4.M03] + m[Matrix4.M21] * v[Matrix4.M13] + m[Matrix4.M22] * v[Matrix4.M23] + m[Matrix4.M23] * v[Matrix4.M33];
		t[Matrix4.M30] = m[Matrix4.M30] * v[Matrix4.M00] + m[Matrix4.M31] * v[Matrix4.M10] + m[Matrix4.M32] * v[Matrix4.M20] + m[Matrix4.M33] * v[Matrix4.M30];
		t[Matrix4.M31] = m[Matrix4.M30] * v[Matrix4.M01] + m[Matrix4.M31] * v[Matrix4.M11] + m[Matrix4.M32] * v[Matrix4.M21] + m[Matrix4.M33] * v[Matrix4.M31];
		t[Matrix4.M32] = m[Matrix4.M30] * v[Matrix4.M02] + m[Matrix4.M31] * v[Matrix4.M12] + m[Matrix4.M32] * v[Matrix4.M22] + m[Matrix4.M33] * v[Matrix4.M32];
		t[Matrix4.M33] = m[Matrix4.M30] * v[Matrix4.M03] + m[Matrix4.M31] * v[Matrix4.M13] + m[Matrix4.M32] * v[Matrix4.M23] + m[Matrix4.M33] * v[Matrix4.M33];
		return this.setValues(this.temp);
	}

	lookAt (position: Vector3, direction: Vector3, up: Vector3) {
		if (!Matrix4.xAxis) {
			Matrix4.xAxis = new Vector3();
			Matrix4.yAxis = new Vector3();
			Matrix4.zAxis = new Vector3();
			Matrix4.tmpMatrix = new Matrix4();
		}
		const xAxis = Matrix4.xAxis, yAxis = Matrix4.yAxis, zAxis = Matrix4.zAxis;
		zAxis.setFrom(direction).normalize();
		xAxis.setFrom(direction).normalize();
		xAxis.cross(up).normalize();
		yAxis.setFrom(xAxis).cross(zAxis).normalize();
		this.identity();
		const val = this.values;
		val[Matrix4.M00] = xAxis.x;
		val[Matrix4.M01] = xAxis.y;
		val[Matrix4.M02] = xAxis.z;
		val[Matrix4.M10] = yAxis.x;
		val[Matrix4.M11] = yAxis.y;
		val[Matrix4.M12] = yAxis.z;
		val[Matrix4.M20] = -zAxis.x;
		val[Matrix4.M21] = -zAxis.y;
		val[Matrix4.M22] = -zAxis.z;

		Matrix4.tmpMatrix.identity();
		Matrix4.tmpMatrix.values[Matrix4.M03] = -position.x;
		Matrix4.tmpMatrix.values[Matrix4.M13] = -position.y;
		Matrix4.tmpMatrix.values[Matrix4.M23] = -position.z;
		this.multiply(Matrix4.tmpMatrix);
		return this;
	}
}
