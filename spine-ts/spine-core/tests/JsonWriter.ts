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

/** Port of spine-libgdx-tests JsonWriter.java with the same output format, so snapshots diff against Java. Java overloads
 * writeValue by type, TS has one number type, so ints, floats, and longs have their own methods. */
export class JsonWriter {
	/** When true, floats are written as their IEEE 754 bits (Java's Float.floatToIntBits) so comparisons are exact. */
	static rawFloats = false;

	private static readonly bits = new DataView(new ArrayBuffer(4));

	private buffer: string[] = [];
	private depth = 0;
	private needsComma = false;

	writeObjectStart (): void {
		this.writeCommaIfNeeded();
		this.buffer.push("{");
		this.depth++;
		this.needsComma = false;
	}

	writeObjectEnd (): void {
		this.depth--;
		if (this.needsComma) {
			this.buffer.push("\n");
			this.writeIndent();
		}
		this.buffer.push("}");
		this.needsComma = true;
	}

	writeArrayStart (): void {
		this.writeCommaIfNeeded();
		this.buffer.push("[");
		this.depth++;
		this.needsComma = false;
	}

	writeArrayEnd (): void {
		this.depth--;
		if (this.needsComma) {
			this.buffer.push("\n");
			this.writeIndent();
		}
		this.buffer.push("]");
		this.needsComma = true;
	}

	writeName (name: string): void {
		this.writeCommaIfNeeded();
		this.buffer.push("\n");
		this.writeIndent();
		this.buffer.push(`"${name}": `);
		this.needsComma = false;
	}

	/** Java writeValue(String). */
	writeValue (value: string | null): void {
		this.writeCommaIfNeeded();
		if (value == null) this.buffer.push("null");
		else this.buffer.push(`"${JsonWriter.escapeString(value)}"`);
		this.needsComma = true;
	}

	/** Java writeValue(float): Java's String.format("%.6f") of the float, then trailing zeros and point removed. */
	writeFloat (value: number): void {
		this.writeCommaIfNeeded();
		if (JsonWriter.rawFloats) {
			JsonWriter.bits.setFloat32(0, JsonWriter.toFloat(value));
			this.buffer.push(String(JsonWriter.bits.getInt32(0)));
			this.needsComma = true;
			return;
		}
		this.buffer.push(JsonWriter.formatFloat(value));
		this.needsComma = true;
	}

	/** Java writeValue(int). */
	writeInt (value: number): void {
		this.writeCommaIfNeeded();
		this.buffer.push(String(value | 0));
		this.needsComma = true;
	}

	/** Java writeValue(long): a quoted string. Accepts a bigint, a number, or a string (spine-ts property IDs are strings). */
	writeLong (value: bigint | number | string): void {
		this.writeCommaIfNeeded();
		this.buffer.push(`"${JsonWriter.escapeString(String(value))}"`);
		this.needsComma = true;
	}

	/** Java writeValue(boolean). */
	writeBoolean (value: boolean): void {
		this.writeCommaIfNeeded();
		this.buffer.push(value ? "true" : "false");
		this.needsComma = true;
	}

	writeNull (): void {
		this.writeCommaIfNeeded();
		this.buffer.push("null");
		this.needsComma = true;
	}

	close (): void {
		this.buffer.push("\n");
	}

	getString (): string {
		return this.buffer.join("");
	}

	private writeCommaIfNeeded (): void {
		if (this.needsComma) this.buffer.push(",");
	}

	private writeIndent (): void {
		for (let i = 0; i < this.depth; i++) this.buffer.push("  ");
	}

	/** Java's String.format(Locale.US, "%.6f", float) with trailing zeros and a trailing point removed. Java formats the float
	 * widened to double, rounding half up. The value is rounded to float first, as Java's argument is a float. */
	static formatFloat (value: number): string {
		const f = JsonWriter.toFloat(value);
		if (Number.isNaN(f)) return "NaN";
		if (f === Infinity) return "Infinity";
		if (f === -Infinity) return "-Infinity";
		let s = JsonWriter.toFixed6HalfUp(f);
		s = s.replace(/0+$/, "").replace(/\.$/, "");
		return s;
	}

	/** Rounds to float. A finite double beyond the float range is the largest float, eg Number.MAX_VALUE where Java has
	 * Float.MAX_VALUE. */
	private static toFloat (value: number): number {
		const f = Math.fround(value);
		if (Number.isFinite(value) && !Number.isFinite(f)) return value < 0 ? -3.4028234663852886e38 : 3.4028234663852886e38;
		return f;
	}

	/** Formats with 6 decimals like java.util.Formatter for a double: it takes the shortest decimal digits that round trip
	 * (Double.toString's digits, which JS's toExponential() also gives), then rounds them half up. Rounding the exact binary
	 * value instead differs, eg for values just below a tie. */
	private static toFixed6HalfUp (value: number): string {
		const negative = value < 0 || Object.is(value, -0);
		const [mantissa, exp] = Math.abs(value).toExponential().split("e");
		const digits = mantissa.replace(".", "");
		const pointAt = Number(exp) + 1; // Digits before the decimal point.
		// Integer digits and fraction digits of the shortest representation.
		let intPart: string, frac: string;
		if (pointAt <= 0) {
			intPart = "0";
			frac = "0".repeat(-pointAt) + digits;
		} else if (pointAt >= digits.length) {
			intPart = digits + "0".repeat(pointAt - digits.length);
			frac = "";
		} else {
			intPart = digits.slice(0, pointAt);
			frac = digits.slice(pointAt);
		}
		frac = frac.padEnd(7, "0");
		let kept = intPart + frac.slice(0, 6);
		if (frac.charCodeAt(6) >= 53) { // Next digit '5' or more: round half up.
			const chars = kept.split("");
			let i = chars.length - 1;
			for (; i >= 0; i--) {
				if (chars[i] !== "9") {
					chars[i] = String.fromCharCode(chars[i].charCodeAt(0) + 1);
					break;
				}
				chars[i] = "0";
			}
			kept = (i < 0 ? "1" : "") + chars.join("");
		}
		const result = `${kept.slice(0, kept.length - 6) || "0"}.${kept.slice(kept.length - 6)}`;
		return negative ? `-${result}` : result;
	}

	private static escapeString (str: string): string {
		return str.replace(/\\/g, "\\\\").replace(/"/g, '\\"').replaceAll("\b", "\\b").replace(/\f/g, "\\f").replace(/\n/g, "\\n").replace(/\r/g, "\\r").replace(/\t/g, "\\t");
	}
}

/** Java's Float.toString (JDK 19+), as StringBuilder.append(float) writes floats in HeadlessTest.java's frame dumps: of the
 * decimals that round to the float, the shortest (length 1 or 2 when 1 is possible), closest to the exact value, ties to an
 * even last digit. Then plain notation for 1e-3 <= |f| < 1e7, else d.dddEn. */
export function javaFloat (value: number): string {
	const f = Math.fround(value);
	if (Number.isNaN(f)) return "NaN";
	if (f === Infinity) return "Infinity";
	if (f === -Infinity) return "-Infinity";
	if (f === 0) return Object.is(f, -0) ? "-0.0" : "0.0";
	const abs = Math.abs(f);
	const [num, den] = exactRational(abs);
	// Candidates: decimals D * 10^k with D of p digits, around the value, that round trip as a float.
	let best: { d: bigint, k: number, distNum: bigint, distDen: bigint } | null = null;
	let minLength = 0;
	for (let p = 1; p <= 9; p++) {
		if (minLength && p > Math.max(minLength, 2)) break;
		const k = Math.floor(Math.log10(abs)) - (p - 1);
		for (let kk = k - 1; kk <= k + 1; kk++) {
			const center = BigInt(Math.round(abs / 10 ** kk));
			for (let d = center - 1n; d <= center + 1n; d++) {
				if (d <= 0n || d.toString().length !== p) continue;
				if (Math.fround(Number(`${d.toString()}e${kk}`)) !== abs) continue;
				// |d * 10^kk - num / den| as an exact fraction.
				const [cn, cd] = kk >= 0 ? [d * 10n ** BigInt(kk), 1n] : [d, 10n ** BigInt(-kk)];
				let distNum = cn * den - num * cd;
				if (distNum < 0n) distNum = -distNum;
				const distDen = cd * den;
				if (best === null) best = { d, k: kk, distNum, distDen };
				else {
					const cmp = distNum * best.distDen - best.distNum * distDen;
					if (cmp < 0n || (cmp === 0n && d % 2n === 0n && best.d % 2n !== 0n)) best = { d, k: kk, distNum, distDen };
				}
				if (!minLength) minLength = p;
			}
		}
	}
	if (best === null) return String(f);
	let digits = best.d.toString();
	const exp = best.k + digits.length - 1; // Decimal exponent of the first digit.
	digits = digits.replace(/0+$/, "") || "0";
	const sign = f < 0 ? "-" : "";
	if (abs >= 1e-3 && abs < 1e7) {
		if (exp >= 0) {
			const intPart = digits.slice(0, exp + 1).padEnd(exp + 1, "0");
			return `${sign + intPart}.${digits.slice(exp + 1) || "0"}`;
		}
		return `${sign}0.${"0".repeat(-exp - 1)}${digits}`;
	}
	return `${sign + digits[0]}.${digits.slice(1) || "0"}E${exp}`;
}

/** A finite positive double as an exact fraction num / den. */
function exactRational (value: number): [bigint, bigint] {
	const view = new DataView(new ArrayBuffer(8));
	view.setFloat64(0, value);
	const hi = view.getUint32(0), lo = view.getUint32(4);
	const biased = (hi >>> 20) & 0x7ff;
	let mantissa = (BigInt(hi & 0xfffff) << 32n) | BigInt(lo);
	let exponent: number;
	if (biased === 0) exponent = -1074;
	else {
		mantissa |= 1n << 52n;
		exponent = biased - 1075;
	}
	return exponent >= 0 ? [mantissa << BigInt(exponent), 1n] : [mantissa, 1n << BigInt(-exponent)];
}
