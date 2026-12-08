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

/** biome-ignore-all lint/complexity/noStaticOnlyClass: too much things to update */

import { Matrix4 } from "./Matrix4.js";
import type { Skeleton } from "./Skeleton.js";

export interface StringMap<T> {
	[key: string]: T;
}

export class IntSet {
	array = [] as (number | undefined)[];

	add (value: number): boolean {
		const contains = this.contains(value);
		this.array[value | 0] = value | 0;
		return !contains;
	}

	contains (value: number) {
		return this.array[value | 0] !== undefined;
	}

	remove (value: number) {
		this.array[value | 0] = undefined;
	}

	clear () {
		this.array.length = 0;
	}
}

export class StringSet {
	entries: StringMap<boolean> = {};
	size = 0;

	add (value: string): boolean {
		const contains = this.entries[value];
		this.entries[value] = true;
		if (!contains) {
			this.size++;
			return true;
		}
		return false;
	}

	addAll (values: string[]): boolean {
		const oldSize = this.size;
		for (let i = 0, n = values.length; i < n; i++)
			this.add(values[i]);
		return oldSize !== this.size;
	}

	contains (value: string) {
		return this.entries[value];
	}

	clear () {
		this.entries = {};
		this.size = 0;
	}
}

export type NumberArrayLike = Array<number> | Float32Array;
export type IntArrayLike = Array<number> | Int16Array;

/** The typed arrays the render and vector code uses. */
export type TypedArray = Float32Array | Int32Array | Uint16Array | Float64Array;

export interface Disposable {
	dispose (): void;
}

export interface Restorable {
	restore (): void;
}

export class Color {
	public static WHITE = new Color(1, 1, 1, 1);
	public static RED = new Color(1, 0, 0, 1);
	public static GREEN = new Color(0, 1, 0, 1);
	public static BLUE = new Color(0, 0, 1, 1);
	public static MAGENTA = new Color(1, 0, 1, 1);

	constructor (public r: number = 0, public g: number = 0, public b: number = 0, public a: number = 0) {
	}

	set (r: number, g: number, b: number, a: number) {
		this.r = r;
		this.g = g;
		this.b = b;
		this.a = a;
		return this.clamp();
	}

	setFromColor (c: Color) {
		this.r = c.r;
		this.g = c.g;
		this.b = c.b;
		this.a = c.a;
		return this;
	}

	setFromString (hex: string) {
		hex = hex.charAt(0) === '#' ? hex.substr(1) : hex;
		this.r = parseInt(hex.substr(0, 2), 16) / 255;
		this.g = parseInt(hex.substr(2, 2), 16) / 255;
		this.b = parseInt(hex.substr(4, 2), 16) / 255;
		this.a = hex.length !== 8 ? 1 : parseInt(hex.substr(6, 2), 16) / 255;
		return this;
	}

	add (r: number, g: number, b: number, a: number) {
		this.r += r;
		this.g += g;
		this.b += b;
		this.a += a;
		return this.clamp();
	}

	clamp () {
		if (this.r < 0) this.r = 0;
		else if (this.r > 1) this.r = 1;

		if (this.g < 0) this.g = 0;
		else if (this.g > 1) this.g = 1;

		if (this.b < 0) this.b = 0;
		else if (this.b > 1) this.b = 1;

		if (this.a < 0) this.a = 0;
		else if (this.a > 1) this.a = 1;
		return this;
	}

	static rgba8888ToColor (color: Color, value: number) {
		color.r = ((value & 0xff000000) >>> 24) / 255;
		color.g = ((value & 0x00ff0000) >>> 16) / 255;
		color.b = ((value & 0x0000ff00) >>> 8) / 255;
		color.a = ((value & 0x000000ff)) / 255;
	}

	static rgb888ToColor (color: Color, value: number) {
		color.r = ((value & 0x00ff0000) >>> 16) / 255;
		color.g = ((value & 0x0000ff00) >>> 8) / 255;
		color.b = ((value & 0x000000ff)) / 255;
	}

	toRgb888 () {
		const hex = (x: number) => (`0${(x * 255).toString(16)}`).slice(-2);
		return Number(`0x${hex(this.r)}${hex(this.g)}${hex(this.b)}`);
	}

	static fromString (hex: string, color = new Color()): Color {
		return color.setFromString(hex);
	}
}

export class MathUtils {
	/** The largest finite 32-bit float. */
	static readonly floatMax = 3.4028234663852886e38;

	static epsilon = 0.00001;
	static epsilon2 = MathUtils.epsilon * MathUtils.epsilon;
	// biome-ignore lint/suspicious/noApproximativeNumericConstant: reference runtime
	static PI = 3.1415927;
	static PI2 = MathUtils.PI * 2;
	static invPI2 = 1 / MathUtils.PI2;
	static radiansToDegrees = 180 / MathUtils.PI;
	static radDeg = MathUtils.radiansToDegrees;
	static degreesToRadians = MathUtils.PI / 180;
	static degRad = MathUtils.degreesToRadians;

	static clamp (value: number, min: number, max: number) {
		if (value < min) return min;
		if (value > max) return max;
		return value;
	}

	/** Clamps the value between the limits, in either order. Within the softness of a limit the value slows quadratically and
	 * reaches the limit when it is the softness past it.
	 * @param softness Reduced to half the range. 0 is a hard clamp. */
	static softClamp (value: number, min: number, max: number, softness: number): number {
		if (min > max) {
			const temp = min;
			min = max;
			max = temp;
		}
		softness = Math.min(softness, (max - min) * 0.5);
		if (softness <= 0) return value < min ? min : value > max ? max : value;
		let d = value - max + softness;
		if (d > 0) return d >= softness * 2 ? max : value - d * d / (softness * 4);
		d = min + softness - value;
		if (d > 0) return d >= softness * 2 ? min : value + d * d / (softness * 4);
		return value;
	}

	private static readonly floatBits = new Float32Array(1);
	private static readonly intBits = new Int32Array(MathUtils.floatBits.buffer);

	/** Returns the bits of the value as a 32-bit float, as a signed int. */
	static floatToRawIntBits (value: number): number {
		MathUtils.floatBits[0] = value;
		return MathUtils.intBits[0];
	}

	/** Packs 0-255 color components, truncated, as an RGBA8888 int. */
	static rgba (r: number, g: number, b: number, a: number): number {
		return (r | 0) << 24 | (g | 0) << 16 | (b | 0) << 8 | (a | 0);
	}

	/** Returns a linear 0-1 value as sRGB. */
	static linearToSrgb (value: number): number {
		return value <= 0.0031308 ? value * 12.92 : 1.055 * value ** (1 / 2.4) - 0.055;
	}

	/** Returns 0-1 as 0-255, truncated and clamped. */
	static pack255 (value: number): number {
		return Math.min(255, Math.max(0, Math.trunc(value * 255)));
	}

	/** Computes the axis aligned bounding box of x,y points: `minX, minY, maxX, maxY`. */
	static aabb (points: NumberArrayLike, count: number, output: NumberArrayLike): void;

	/** Computes the axis aligned bounding box of `count` values of x,y points starting at `offset`: `minX, minY, maxX, maxY`. */
	static aabb (points: NumberArrayLike, offset: number, count: number, output: NumberArrayLike): void;

	static aabb (points: NumberArrayLike, offsetOrCount: number, countOrOutput: number | NumberArrayLike, output?: NumberArrayLike) {
		let offset = 0, count = offsetOrCount;
		if (typeof countOrOutput === "number") {
			offset = offsetOrCount;
			count = countOrOutput;
		} else
			output = countOrOutput;
		if (output === undefined) throw new Error("output cannot be null.");
		let minX = MathUtils.floatMax, minY = MathUtils.floatMax, maxX = -MathUtils.floatMax, maxY = -MathUtils.floatMax;
		for (let i = offset, n = offset + count; i < n; i += 2) {
			const x = points[i], y = points[i + 1];
			if (x < minX) minX = x;
			if (x > maxX) maxX = x;
			if (y < minY) minY = y;
			if (y > maxY) maxY = y;
		}
		output[0] = minX; // minX > maxX when count is 0.
		output[1] = minY;
		output[2] = maxX;
		output[3] = maxY;
	}

	/** Restricts a combined matrix to the Spine XY plane (world [x,y,1] to clip [x,y,w]) and writes the true inverse plane
	 * homography: rows x,y then the denominator row, where w' > 0 is the visible side of the plane.
	 * @param m The 16 {@link Matrix4.values}.
	 * @param inv Length 9, unchanged when degenerate.
	 * @return False when degenerate. */
	static planeInverse (m: NumberArrayLike, inv: NumberArrayLike): boolean {
		const xx = m[Matrix4.M00], xy = m[Matrix4.M01], xw = m[Matrix4.M03];
		const yx = m[Matrix4.M10], yy = m[Matrix4.M11], yw = m[Matrix4.M13];
		const wx = m[Matrix4.M30], wy = m[Matrix4.M31], ww = m[Matrix4.M33];
		const c00 = yy * ww - yw * wy, c10 = yw * wx - yx * ww, c20 = yx * wy - yy * wx;
		const det = xx * c00 + xy * c10 + xw * c20;
		const id = 1 / det;
		if (!Number.isFinite(id) || !Number.isFinite(det)) return false;
		inv[0] = c00 * id;
		inv[1] = (xw * wy - xy * ww) * id;
		inv[2] = (xy * yw - xw * yy) * id;
		inv[3] = c10 * id;
		inv[4] = (xx * ww - xw * wx) * id;
		inv[5] = (xw * yx - xx * yw) * id;
		inv[6] = c20 * id;
		inv[7] = (xy * wx - xx * wy) * id;
		inv[8] = (xx * yy - xy * yx) * id;
		return true;
	}

	/** True when a combined matrix mirrors the Spine XY plane: world clockwise is counterclockwise on screen, on the visible side
	 * of the plane.
	 * @param m The 16 {@link Matrix4.values}. */
	static planeFlips (m: NumberArrayLike): boolean {
		const xx = m[Matrix4.M00], xy = m[Matrix4.M01], xw = m[Matrix4.M03];
		const yx = m[Matrix4.M10], yy = m[Matrix4.M11], yw = m[Matrix4.M13];
		const wx = m[Matrix4.M30], wy = m[Matrix4.M31], ww = m[Matrix4.M33];
		return xx * (yy * ww - yw * wy) + xy * (yw * wx - yx * ww) + xw * (yx * wy - yy * wx) < 0;
	}

	/** Unprojection denominator of an NDC position: positive on the visible side of the plane, zero at the horizon. */
	static planeW (inv: NumberArrayLike, x: number, y: number): number {
		return inv[6] * x + inv[7] * y + inv[8];
	}

	/** Clips an NDC rect at the visible horizon, inset 2 window pixels.
	 * @param polygon At least 10 floats: a clockwise convex polygon of up to 5 NDC vertices.
	 * @return The polygon float count, less than 6 when nothing is visible. */
	static planeClipHorizon (inv: NumberArrayLike, x0: number, y0: number, x1: number, y1: number, viewportWidth: number,
		viewportHeight: number, polygon: NumberArrayLike): number {
		const w6 = inv[6], w7 = inv[7], w8 = inv[8];
		const eps = 2 * (Math.abs(w6) * 2 / viewportWidth + Math.abs(w7) * 2 / viewportHeight);
		const f0 = w6 * x0 + w7 * y0 + w8 - eps, f1 = w6 * x0 + w7 * y1 + w8 - eps;
		const f2 = w6 * x1 + w7 * y1 + w8 - eps, f3 = w6 * x1 + w7 * y0 + w8 - eps;
		let n = 0;
		if (f0 >= 0) {
			polygon[0] = x0;
			polygon[1] = y0;
			n = 2;
		}
		if ((f0 >= 0) !== (f1 >= 0)) {
			polygon[n] = x0;
			polygon[n + 1] = y0 + (y1 - y0) * (f0 / (f0 - f1));
			n += 2;
		}
		if (f1 >= 0) {
			polygon[n] = x0;
			polygon[n + 1] = y1;
			n += 2;
		}
		if ((f1 >= 0) !== (f2 >= 0)) {
			polygon[n] = x0 + (x1 - x0) * (f1 / (f1 - f2));
			polygon[n + 1] = y1;
			n += 2;
		}
		if (f2 >= 0) {
			polygon[n] = x1;
			polygon[n + 1] = y1;
			n += 2;
		}
		if ((f2 >= 0) !== (f3 >= 0)) {
			polygon[n] = x1;
			polygon[n + 1] = y1 + (y0 - y1) * (f2 / (f2 - f3));
			n += 2;
		}
		if (f3 >= 0) {
			polygon[n] = x1;
			polygon[n + 1] = y0;
			n += 2;
		}
		if ((f3 >= 0) !== (f0 >= 0)) {
			polygon[n] = x1 + (x0 - x1) * (f3 / (f3 - f0));
			polygon[n + 1] = y0;
			n += 2;
		}
		return n;
	}

	/** Unprojects NDC positions onto the plane in place. */
	static planeUnproject (inv: NumberArrayLike, polygon: NumberArrayLike, n: number) {
		const m0 = inv[0], m1 = inv[1], m2 = inv[2];
		const m3 = inv[3], m4 = inv[4], m5 = inv[5];
		const m6 = inv[6], m7 = inv[7], m8 = inv[8];
		for (let i = 0; i < n; i += 2) {
			const x = polygon[i], y = polygon[i + 1], w = 1 / (m6 * x + m7 * y + m8);
			polygon[i] = (m0 * x + m1 * y + m2) * w;
			polygon[i + 1] = (m3 * x + m4 * y + m5) * w;
		}
	}

	static cosDeg (degrees: number) {
		return Math.cos(degrees * MathUtils.degRad);
	}

	static sinDeg (degrees: number) {
		return Math.sin(degrees * MathUtils.degRad);
	}

	static atan2Deg (y: number, x: number) {
		return Math.atan2(y, x) * MathUtils.radDeg;
	}

	static signum (value: number): number {
		return value > 0 ? 1 : value < 0 ? -1 : 0;
	}

	static toInt (x: number) {
		return x > 0 ? Math.floor(x) : Math.ceil(x);
	}

	static cbrt (x: number) {
		const y = Math.pow(Math.abs(x), 1 / 3);
		return x < 0 ? -y : y;
	}

	static randomTriangular (min: number, max: number): number {
		return MathUtils.randomTriangularWith(min, max, (min + max) * 0.5);
	}

	static randomTriangularWith (min: number, max: number, mode: number): number {
		const u = Math.random();
		const d = max - min;
		if (u <= (mode - min) / d) return min + Math.sqrt(u * d * (mode - min));
		return max - Math.sqrt((1 - u) * d * (max - mode));
	}

	static isPowerOfTwo (value: number) {
		return value && (value & (value - 1)) === 0;
	}
}

export abstract class Interpolation {
	static readonly linear: Interpolation = new class extends Interpolation {
		protected applyInternal (a: number): number {
			return a;
		}
	}();

	/** Aka "smoothstep". */
	static readonly smooth: Interpolation = new class extends Interpolation {
		protected applyInternal (a: number): number {
			return a * a * (3 - 2 * a);
		}
	}();

	/** Slow, then fast. */
	static readonly slowFast: Interpolation = new class extends Interpolation {
		protected applyInternal (a: number): number {
			return a * a;
		}
	}();

	/** Fast, then slow. */
	static readonly fastSlow: Interpolation = new class extends Interpolation {
		protected applyInternal (a: number): number {
			return (a - 1) * (a - 1) * -1 + 1;
		}
	}();

	static readonly circle: Interpolation = new class extends Interpolation {
		protected applyInternal (a: number): number {
			if (a <= 0.5) {
				a *= 2;
				return (1 - Math.sqrt(1 - a * a)) / 2;
			}
			a--;
			a *= 2;
			return (Math.sqrt(1 - a * a) + 1) / 2;
		}
	}();

	protected abstract applyInternal (a: number): number;

	apply (a: number): number;
	apply (start: number, end: number, a: number): number;
	apply (start: number, end?: number, a?: number): number {
		if (end === undefined || a === undefined) return this.applyInternal(start);
		return start + (end - start) * this.applyInternal(a);
	}
}

export class Pow extends Interpolation {
	protected power = 2;

	constructor (power: number) {
		super();
		this.power = power;
	}

	applyInternal (a: number): number {
		if (a <= 0.5) return Math.pow(a * 2, this.power) / 2;
		return Math.pow((a - 1) * 2, this.power) / (this.power % 2 === 0 ? -2 : 2) + 1;
	}
}

export class PowOut extends Pow {
	constructor (power: number) {
		super(power);
	}

	applyInternal (a: number): number {
		return Math.pow(a - 1, this.power) * (this.power % 2 === 0 ? -1 : 1) + 1;
	}
}

export class Utils {
	static SUPPORTS_TYPED_ARRAYS = typeof (Float32Array) !== "undefined";

	static arrayCopy<T> (source: ArrayLike<T>, sourceStart: number, dest: ArrayLike<T>, destStart: number, numElements: number) {
		for (let i = sourceStart, j = destStart; i < sourceStart + numElements; i++, j++) {
			dest[j] = source[i];
		}
	}

	static arrayFill<T> (array: ArrayLike<T>, fromIndex: number, toIndex: number, value: T) {
		for (let i = fromIndex; i < toIndex; i++)
			array[i] = value;
	}

	// biome-ignore lint/suspicious/noExplicitAny: ok any in this case
	static setArraySize<T> (array: Array<T>, size: number, value: any = 0): Array<T> {
		const oldSize = array.length;
		if (oldSize === size) return array;
		array.length = size;
		if (oldSize < size) {
			for (let i = oldSize; i < size; i++) array[i] = value;
		}
		return array;
	}

	// biome-ignore lint/suspicious/noExplicitAny: ok any in this case
	static ensureArrayCapacity<T> (array: Array<T>, size: number, value: any = 0): Array<T> {
		if (array.length >= size) return array;
		return Utils.setArraySize(array, size, value);
	}

	static newArray<T> (size: number, defaultValue: T): Array<T> {
		const array: T[] = [];
		for (let i = 0; i < size; i++) array[i] = defaultValue;
		return array;
	}

	/** Shared empty arrays, the initial value of arrays that grow with {@link grow} or {@link size}. Never written to. */
	static readonly emptyi = new Int32Array(0);
	static readonly emptyf = new Float32Array(0);
	static readonly emptys = new Uint16Array(0);
	static readonly emptyb: boolean[] = [];

	/** Returns the array if it holds at least the needed values, else a new zeroed array of the needed length. The old values are
	 * not copied. */
	static size<T extends TypedArray> (array: T, needed: number): T {
		return array.length < needed ? new (array.constructor as new (length: number) => T)(needed) : array;
	}

	/** {@link size} for a boolean array. */
	static sizeBooleans (array: boolean[], needed: number): boolean[] {
		return array.length < needed ? new Array<boolean>(needed).fill(false) : array;
	}

	/** Returns the array if it holds `size + additional` values, else a longer copy: at least 50% longer, 8 values or more. */
	static grow<T extends TypedArray> (array: T, size: number, additional: number): T {
		const needed = size + additional;
		if (array.length >= needed) return array;
		const copy = new (array.constructor as new (length: number) => T)(Math.max(needed, Math.max(8, array.length + (array.length >> 1))));
		copy.set(array);
		return copy;
	}

	/** {@link grow} for a boolean array. */
	static growBooleans (array: boolean[], size: number, additional: number): boolean[] {
		const needed = size + additional;
		if (array.length >= needed) return array;
		const copy = new Array<boolean>(Math.max(needed, Math.max(8, array.length + (array.length >> 1)))).fill(false);
		for (let i = 0, n = array.length; i < n; i++)
			copy[i] = array[i];
		return copy;
	}

	static newFloatArray (size: number): NumberArrayLike {
		if (Utils.SUPPORTS_TYPED_ARRAYS)
			return new Float32Array(size)
		else {
			const array: number[] = [];
			for (let i = 0; i < array.length; i++) array[i] = 0;
			return array;
		}
	}

	static newShortArray (size: number): IntArrayLike {
		if (Utils.SUPPORTS_TYPED_ARRAYS)
			return new Int16Array(size)
		else {
			const array: number[] = [];
			for (let i = 0; i < array.length; i++) array[i] = 0;
			return array;
		}
	}

	static toFloatArray (array: Array<number>): number[] | Float32Array {
		return Utils.SUPPORTS_TYPED_ARRAYS ? new Float32Array(array) : array;
	}

	static toSinglePrecision (value: number) {
		return Utils.SUPPORTS_TYPED_ARRAYS ? Math.fround(value) : value;
	}

	// This function is used to fix WebKit 602 specific issue described at https://esotericsoftware.com/forum/d/10109-ios-10-disappearing-graphics
	static webkit602BugfixHelper (alpha: number) {
	}

	static contains<T> (array: Array<T>, element: T, identity = true) {
		for (let i = 0; i < array.length; i++)
			if (array[i] === element) return true;
		return false;
	}

	// biome-ignore lint/suspicious/noExplicitAny: ok any in this case
	static enumValue (type: any, name: string) {
		return type[name[0].toUpperCase() + name.slice(1)];
	}
}

export class DebugUtils {
	static logBones (skeleton: Skeleton) {
		for (let i = 0; i < skeleton.bones.length; i++) {
			const bone = skeleton.bones[i].appliedPose;
			console.log(`${bone.bone.data.name}, ${bone.a}, ${bone.b}, ${bone.c}, ${bone.d}, ${bone.worldX}, ${bone.worldY}`);
		}
	}
}

export class Pool<T> {
	private items = [] as T[];
	private instantiator: () => T;

	constructor (instantiator: () => T) {
		this.instantiator = instantiator;
	}

	obtain () {
		// biome-ignore lint/style/noNonNullAssertion: length check
		return this.items.length > 0 ? this.items.pop()! : this.instantiator();
	}

	free (item: T) {
		// biome-ignore lint/suspicious/noExplicitAny: T can be anything
		(item as any).reset?.();
		this.items.push(item);
	}

	freeAll (items: ArrayLike<T>) {
		for (let i = 0; i < items.length; i++)
			this.free(items[i]);
	}

	clear () {
		this.items.length = 0;
	}
}

export class Vector2 {
	constructor (public x = 0, public y = 0) {
	}

	set (x: number, y: number): Vector2 {
		this.x = x;
		this.y = y;
		return this;
	}

	length () {
		const x = this.x;
		const y = this.y;
		return Math.sqrt(x * x + y * y);
	}

	normalize () {
		const len = this.length();
		if (len !== 0) {
			this.x /= len;
			this.y /= len;
		}
		return this;
	}
}

export class TimeKeeper {
	maxDelta = 0.064;
	framesPerSecond = 0;
	delta = 0;
	totalTime = 0;

	private lastTime = Date.now() / 1000;
	private frameCount = 0;
	private frameTime = 0;

	update () {
		const now = Date.now() / 1000;
		this.delta = now - this.lastTime;
		this.frameTime += this.delta;
		this.totalTime += this.delta;
		if (this.delta > this.maxDelta) this.delta = this.maxDelta;
		this.lastTime = now;

		this.frameCount++;
		if (this.frameTime > 1) {
			this.framesPerSecond = this.frameCount / this.frameTime;
			this.frameTime = 0;
			this.frameCount = 0;
		}
	}
}

export interface ArrayLike<T> {
	length: number;
	[n: number]: T;
}

export class WindowedMean {
	values: Array<number>;
	addedValues = 0;
	lastValue = 0;
	mean = 0;
	dirty = true;

	constructor (windowSize: number = 32) {
		this.values = new Array<number>(windowSize);
	}

	hasEnoughData () {
		return this.addedValues >= this.values.length;
	}

	addValue (value: number) {
		if (this.addedValues < this.values.length) this.addedValues++;
		this.values[this.lastValue++] = value;
		if (this.lastValue > this.values.length - 1) this.lastValue = 0;
		this.dirty = true;
	}

	getMean () {
		if (this.hasEnoughData()) {
			if (this.dirty) {
				let mean = 0;
				for (let i = 0; i < this.values.length; i++)
					mean += this.values[i];
				this.mean = mean / this.values.length;
				this.dirty = false;
			}
			return this.mean;
		}
		return 0;
	}
}
