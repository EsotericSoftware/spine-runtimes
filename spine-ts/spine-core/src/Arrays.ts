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

/** A growable array over a typed array, for the render and vector code. {@link items} is replaced when the array grows: read it again after any call that can add values. */
abstract class GrowableArray<T extends Float32Array | Int32Array | Uint16Array | Float64Array> {
	/** The backing array. Only the first {@link size} values are in use. */
	items: T;

	/** The number of values in use. */
	size = 0;

	/** @param capacity The initial length of {@link items}. */
	constructor (capacity = 16) {
		this.items = this.newItems(capacity);
	}

	protected abstract newItems (length: number): T;

	/** Appends 1 to 4 values. */
	add (value1: number, value2?: number, value3?: number, value4?: number) {
		const count = value2 === undefined ? 1 : value3 === undefined ? 2 : value4 === undefined ? 3 : 4;
		let items = this.items;
		const size = this.size;
		if (size + count - 1 >= items.length) items = this.resize(Math.max(count === 4 ? 9 : 8, (size * 1.75) | 0));
		items[size] = value1;
		if (value2 !== undefined) items[size + 1] = value2;
		if (value3 !== undefined) items[size + 2] = value3;
		if (value4 !== undefined) items[size + 3] = value4;
		this.size = size + count;
	}

	/** Appends all values of the specified array. */
	addAll (array: GrowableArray<T>): void;

	/** Appends `length` values starting at `offset`. */
	addAll (array: ArrayLike<number>, offset: number, length: number): void;

	addAll (array: GrowableArray<T> | ArrayLike<number>, offset = 0, length?: number) {
		let source: ArrayLike<number>;
		if (array instanceof GrowableArray) {
			source = array.items;
			length = array.size;
		} else {
			source = array;
			if (length === undefined) length = source.length - offset;
		}
		let items = this.items;
		const size = this.size, sizeNeeded = size + length;
		if (sizeNeeded > items.length) items = this.resize(Math.max(Math.max(8, sizeNeeded), (size * 1.75) | 0));
		if (ArrayBuffer.isView(source))
			items.set((source as unknown as T).subarray(offset, offset + length), size); // A view, the values are copied once.
		else {
			for (let i = 0; i < length; i++)
				items[size + i] = source[offset + i];
		}
		this.size = sizeNeeded;
	}

	/** Removes and returns the last value. */
	pop (): number {
		return this.items[--this.size];
	}

	/** Removes and returns the value at the index, keeping the order of the other values. */
	removeIndex (index: number): number {
		if (index >= this.size) throw new Error(`index can't be >= size: ${index} >= ${this.size}`);
		const items = this.items;
		const value = items[index];
		this.size--;
		items.copyWithin(index, index + 1, this.size + 1);
		return value;
	}

	contains (value: number): boolean {
		const items = this.items;
		for (let i = this.size - 1; i >= 0; i--)
			if (items[i] === value) return true;
		return false;
	}

	first (): number {
		if (this.size === 0) throw new Error("Array is empty.");
		return this.items[0];
	}

	clear () {
		this.size = 0;
	}

	/** Ensures {@link items} can hold the specified number of additional values.
	 * @return {@link items} */
	ensureCapacity (additionalCapacity: number): T {
		if (additionalCapacity < 0) throw new Error(`additionalCapacity must be >= 0: ${additionalCapacity}`);
		const sizeNeeded = this.size + additionalCapacity;
		if (sizeNeeded > this.items.length) this.resize(Math.max(Math.max(8, sizeNeeded), (this.size * 1.75) | 0));
		return this.items;
	}

	/** Sets {@link size}, growing {@link items} if needed. Values added by growing are zero, values kept when not growing are
	 * unchanged.
	 * @return {@link items} */
	setSize (newSize: number): T {
		if (newSize < 0) throw new Error(`newSize must be >= 0: ${newSize}`);
		if (newSize > this.items.length) this.resize(Math.max(8, newSize));
		this.size = newSize;
		return this.items;
	}

	private resize (newSize: number): T {
		const items = this.items, newItems = this.newItems(newSize);
		const count = Math.min(this.size, newSize);
		newItems.set(count === items.length ? items : items.subarray(0, count));
		this.items = newItems;
		return newItems;
	}
}

/** A growable array of 32-bit floats. */
export class FloatArray extends GrowableArray<Float32Array> {
	protected newItems (length: number): Float32Array {
		return new Float32Array(length);
	}
}

/** A growable array of 32-bit signed integers. */
export class IntArray extends GrowableArray<Int32Array> {
	protected newItems (length: number): Int32Array {
		return new Int32Array(length);
	}
}

/** A growable array of unsigned 16-bit integers. */
export class ShortArray extends GrowableArray<Uint16Array> {
	protected newItems (length: number): Uint16Array {
		return new Uint16Array(length);
	}
}

/** A growable array of 64-bit integers (times in milliseconds), stored as doubles: exact for integers up to 2^53. */
export class LongArray extends GrowableArray<Float64Array> {
	protected newItems (length: number): Float64Array {
		return new Float64Array(length);
	}
}
