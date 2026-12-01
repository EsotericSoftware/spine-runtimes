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

#ifndef Spine_JsonWriter_h
#define Spine_JsonWriter_h

#include <spine/SpineString.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

namespace spine {

	class JsonWriter {
	private:
		String buffer;
		int depth;
		bool needsComma;

	public:
		JsonWriter() : depth(0), needsComma(false) {
		}

		void writeObjectStart() {
			writeCommaIfNeeded();
			buffer.append("{");
			depth++;
			needsComma = false;
		}

		void writeObjectEnd() {
			depth--;
			if (needsComma) {
				buffer.append("\n");
				writeIndent();
			}
			buffer.append("}");
			needsComma = true;
		}

		void writeArrayStart() {
			writeCommaIfNeeded();
			buffer.append("[");
			depth++;
			needsComma = false;
		}

		void writeArrayEnd() {
			depth--;
			if (needsComma) {
				buffer.append("\n");
				writeIndent();
			}
			buffer.append("]");
			needsComma = true;
		}

		void writeName(const char *name) {
			writeCommaIfNeeded();
			buffer.append("\n");
			writeIndent();
			buffer.append("\"");
			buffer.append(name);
			buffer.append("\": ");
			needsComma = false;
		}

		void writeValue(const String &value) {
			writeCommaIfNeeded();
			if (value.buffer() == nullptr) {
				buffer.append("null");
			} else {
				buffer.append("\"");
				buffer.append(escapeString(value));
				buffer.append("\"");
			}
			needsComma = true;
		}

		void writeValue(const char *value) {
			writeCommaIfNeeded();
			if (value == nullptr) {
				buffer.append("null");
			} else {
				buffer.append("\"");
				buffer.append(escapeString(String(value)));
				buffer.append("\"");
			}
			needsComma = true;
		}

		/// When true, floats are written as their IEEE 754 bits like Java's Float.floatToIntBits (NaN canonical), so comparisons are
		/// exact.
		static bool &rawFloats() {
			static bool value = false;
			return value;
		}

		void writeValue(float value) {
			writeCommaIfNeeded();
			if (rawFloats()) {
				int bits;
				if (value != value)
					bits = 0x7fc00000;
				else
					memcpy(&bits, &value, 4);
				char temp[16];
				snprintf(temp, sizeof(temp), "%d", bits);
				buffer.append(temp);
				needsComma = true;
				return;
			}
			char temp[512];
			formatJavaFloat(value, temp);

			// Remove trailing zeros
			char *end = temp + strlen(temp) - 1;
			while (end > temp && *end == '0') {
				end--;
			}
			if (*end == '.') {
				end--;
			}
			*(end + 1) = '\0';

			buffer.append(temp);
			needsComma = true;
		}

		/// Formats like Java's String.format(Locale.US, "%.6f", value): the float is widened to double, the double's shortest
		/// round-trip decimal digits are rounded half-up to 6 fraction digits. C's printf rounds the exact binary value
		/// half-to-even instead, e.g. 0.0078125 is 0.007812 with printf but 0.007813 in Java.
		static void formatJavaFloat(float value, char *out) {
			double d = value;
			if (d != d) {
				strcpy(out, "NaN");
				return;
			}
			if (d == HUGE_VAL || d == -HUGE_VAL) {
				strcpy(out, d < 0 ? "-Infinity" : "Infinity");
				return;
			}
			char *o = out;
			if (signbit(d)) {
				*o++ = '-';
				d = -d;
			}
			if (d == 0) {
				strcpy(o, "0.000000");
				return;
			}
			// Shortest digits that round-trip the double.
			char sci[64];
			for (int precision = 1; precision <= 17; precision++) {
				snprintf(sci, sizeof(sci), "%.*e", precision - 1, d);
				if (strtod(sci, NULL) == d) break;
			}
			// sci is d.ddddde[+-]xx: collect the digits and the decimal exponent.
			char digits[32];
			int digitCount = 0;
			const char *c = sci;
			for (; *c && *c != 'e'; c++)
				if (*c >= '0' && *c <= '9') digits[digitCount++] = *c;
			int exponent = atoi(c + 1);
			// Fixed notation digits: integer part has exponent + 1 digits (may be <= 0), keep 7 fraction digits for rounding.
			int pointPosition = exponent + 1;// Number of digits before the decimal point.
			const int fractionDigits = 6;
			int total = (pointPosition > 0 ? pointPosition : 0) + fractionDigits + 1;
			char fixed[512];
			int start = pointPosition > 0 ? 0 : pointPosition;// Index into digits of fixed[0].
			for (int i = 0; i < total; i++) {
				int index = start + i;
				fixed[i] = index >= 0 && index < digitCount ? digits[index] : '0';
			}
			// Half-up rounding on the last (7th fraction) digit, carrying into the preceding digits.
			bool roundUp = fixed[total - 1] >= '5';
			total--;
			int carryOut = 0;
			if (roundUp) {
				int i = total - 1;
				for (; i >= 0; i--) {
					if (fixed[i] == '9')
						fixed[i] = '0';
					else {
						fixed[i]++;
						break;
					}
				}
				if (i < 0) carryOut = 1;
			}
			int integerDigits = pointPosition > 0 ? pointPosition : 0;
			if (carryOut) *o++ = '1';
			if (integerDigits == 0) {
				if (!carryOut) *o++ = '0';
			} else {
				memcpy(o, fixed, integerDigits);
				o += integerDigits;
			}
			*o++ = '.';
			memcpy(o, fixed + integerDigits, fractionDigits);
			o += fractionDigits;
			*o = '\0';
		}

		void writeValue(int value) {
			writeCommaIfNeeded();
			char temp[32];
			snprintf(temp, sizeof(temp), "%d", value);
			buffer.append(temp);
			needsComma = true;
		}

		void writeValue(bool value) {
			writeCommaIfNeeded();
			buffer.append(value ? "true" : "false");
			needsComma = true;
		}

		void writeValue(size_t value) {
			writeCommaIfNeeded();
			char temp[32];
			snprintf(temp, sizeof(temp), "%zu", value);
			buffer.append(temp);
			needsComma = true;
		}

		void writeValue(PropertyId value) {
			writeCommaIfNeeded();
			char temp[32];
			snprintf(temp, sizeof(temp), "%lld", (long long) value);
			buffer.append(temp);
			needsComma = true;
		}

		void writeNull() {
			writeCommaIfNeeded();
			buffer.append("null");
			needsComma = true;
		}

		void close() {
			buffer.append("\n");
		}

		String getString() const {
			return buffer;
		}

	private:
		void writeCommaIfNeeded() {
			if (needsComma) {
				buffer.append(",");
			}
		}

		void writeIndent() {
			for (int i = 0; i < depth; i++) {
				buffer.append("  ");
			}
		}

		String escapeString(const String &str) {
			String result("");
			const char *chars = str.buffer();
			if (chars) {
				for (size_t i = 0; i < str.length(); i++) {
					char c = chars[i];
					switch (c) {
						case '"':
							result.append("\\\"");
							break;
						case '\\':
							result.append("\\\\");
							break;
						case '\b':
							result.append("\\b");
							break;
						case '\f':
							result.append("\\f");
							break;
						case '\n':
							result.append("\\n");
							break;
						case '\r':
							result.append("\\r");
							break;
						case '\t':
							result.append("\\t");
							break;
						default:
							result.append(c);
							break;
					}
				}
			}
			return result;
		}
	};

}// namespace spine

#endif