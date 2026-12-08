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

/** A 64 bit FNV-1a hash. JavaScript numbers are exact only to 53 bits and BigInt is too slow for per frame use, so the value
 * is two 32 bit halves, updated in place without allocating.
 * @internal */
export class Hash64 {
	/** The FNV-1a 64 bit offset basis, 0xcbf29ce484222325. */
	static readonly BASIS_HI = 0xcbf29ce4 | 0;
	static readonly BASIS_LO = 0x84222325 | 0;

	private static readonly floats = new Float32Array(1);
	private static readonly ints = new Int32Array(Hash64.floats.buffer);

	/** The most significant 32 bits, as a signed int. */
	hi = 0;

	/** The least significant 32 bits, as a signed int. */
	lo = 0;

	/** Sets the hash to the specified halves. */
	set (hi: number, lo: number): this {
		this.hi = hi | 0;
		this.lo = lo | 0;
		return this;
	}

	/** Sets the hash to the specified hash. */
	setFrom (other: Hash64): this {
		this.hi = other.hi;
		this.lo = other.lo;
		return this;
	}

	/** Sets the hash to the FNV-1a offset basis. */
	basis (): this {
		this.hi = Hash64.BASIS_HI;
		this.lo = Hash64.BASIS_LO;
		return this;
	}

	/** Sets the hash to an int sign extended to 64 bits. */
	setInt (value: number): this {
		this.lo = value | 0;
		this.hi = this.lo >> 31;
		return this;
	}

	/** `(h ^ value) * 1099511628211` for an int value, sign extended to 64 bits. */
	hashInt (value: number): this {
		value |= 0;
		return this.multiply(this.hi ^ (value >> 31), this.lo ^ value);
	}

	/** `(h ^ bits) * 1099511628211` with the 32-bit float's bits zero extended. */
	hash (value: number): this {
		Hash64.floats[0] = value;
		return this.multiply(this.hi, this.lo ^ Hash64.ints[0]);
	}

	/** `(h ^ value) * 1099511628211` for a 64-bit value. */
	hashLong (value: Hash64): this {
		return this.multiply(this.hi ^ value.hi, this.lo ^ value.lo);
	}

	equals (other: Hash64): boolean {
		return this.hi === other.hi && this.lo === other.lo;
	}

	isZero (): boolean {
		return this.hi === 0 && this.lo === 0;
	}

	/** Sets the hash to (hi, lo) * 1099511628211 modulo 2^64. The prime is 2^40 + 0x1b3, so the product is the value times 0x1b3
	 * plus the value shifted left 40 bits. 16 bit lanes keep every intermediate an exact small integer. */
	private multiply (hi: number, lo: number): this {
		const v0 = lo & 0xffff, v1 = lo >>> 16, v2 = hi & 0xffff, v3 = hi >>> 16;
		const t0 = v0 * 0x1b3;
		const t1 = v1 * 0x1b3 + (t0 >>> 16);
		const t2 = v2 * 0x1b3 + ((v0 << 8) & 0xffff00) + (t1 >>> 16);
		const t3 = v3 * 0x1b3 + ((v1 << 8) & 0xffff00) + (t2 >>> 16);
		this.lo = ((t1 & 0xffff) << 16) | (t0 & 0xffff);
		this.hi = ((t3 & 0xffff) << 16) | (t2 & 0xffff);
		return this;
	}

	/** The value as a signed decimal string, for tests and debugging. Not for per frame use. */
	toString (): string {
		// Decimal from the unsigned halves, without BigInt: hi * 2^32 + lo in base 10^7 limbs.
		let hi = this.hi >>> 0, lo = this.lo >>> 0;
		const negative = (this.hi | 0) < 0;
		if (negative) { // Two's complement negate.
			lo = (~lo + 1) >>> 0;
			hi = (~hi + (lo === 0 ? 1 : 0)) >>> 0;
		}
		let digits = "";
		while (hi !== 0 || lo !== 0) {
			// Divide the 64 bit value by 10, 16 bits at a time.
			let r = 0, q: number;
			const parts = [hi >>> 16, hi & 0xffff, lo >>> 16, lo & 0xffff];
			for (let i = 0; i < 4; i++) {
				const n = r * 65536 + parts[i];
				q = Math.floor(n / 10);
				r = n - q * 10;
				parts[i] = q;
			}
			hi = ((parts[0] << 16) | parts[1]) >>> 0;
			lo = ((parts[2] << 16) | parts[3]) >>> 0;
			digits = r + digits;
		}
		if (digits === "") return "0";
		return negative ? `-${digits}` : digits;
	}
}
