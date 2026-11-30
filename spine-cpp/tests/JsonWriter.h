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

		void writeValue(float value) {
			writeCommaIfNeeded();

			// Format float with 6 decimal places
			char temp[32];
			snprintf(temp, sizeof(temp), "%.6f", value);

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