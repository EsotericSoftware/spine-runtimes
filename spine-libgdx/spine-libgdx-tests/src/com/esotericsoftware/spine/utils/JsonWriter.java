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

import java.util.Locale;

public class JsonWriter {
	/** When true, floats are written as their IEEE 754 bits (Float.floatToIntBits) so comparisons are exact. */
	static public boolean rawFloats;

	private final StringBuilder buffer = new StringBuilder();
	private int depth = 0;
	private boolean needsComma = false;

	public void writeObjectStart () {
		writeCommaIfNeeded();
		buffer.append("{");
		depth++;
		needsComma = false;
	}

	public void writeObjectEnd () {
		depth--;
		if (needsComma) {
			buffer.append("\n");
			writeIndent();
		}
		buffer.append("}");
		needsComma = true;
	}

	public void writeArrayStart () {
		writeCommaIfNeeded();
		buffer.append("[");
		depth++;
		needsComma = false;
	}

	public void writeArrayEnd () {
		depth--;
		if (needsComma) {
			buffer.append("\n");
			writeIndent();
		}
		buffer.append("]");
		needsComma = true;
	}

	public void writeName (String name) {
		writeCommaIfNeeded();
		buffer.append("\n");
		writeIndent();
		buffer.append("\"").append(name).append("\": ");
		needsComma = false;
	}

	public void writeValue (String value) {
		writeCommaIfNeeded();
		if (value == null) {
			buffer.append("null");
		} else {
			buffer.append("\"").append(escapeString(value)).append("\"");
		}
		needsComma = true;
	}

	public void writeValue (float value) {
		writeCommaIfNeeded();
		if (rawFloats) {
			buffer.append(Float.floatToIntBits(value));
			needsComma = true;
			return;
		}
		buffer.append(String.format(Locale.US, "%.6f", value).replaceAll("0+$", "").replaceAll("\\.$", ""));
		needsComma = true;
	}

	public void writeValue (int value) {
		writeCommaIfNeeded();
		buffer.append(String.valueOf(value));
		needsComma = true;
	}

	public void writeValue (long value) {
		writeCommaIfNeeded();
		buffer.append(String.valueOf(value));
		needsComma = true;
	}

	public void writeValue (boolean value) {
		writeCommaIfNeeded();
		buffer.append(String.valueOf(value));
		needsComma = true;
	}

	public void writeNull () {
		writeCommaIfNeeded();
		buffer.append("null");
		needsComma = true;
	}

	public void close () {
		buffer.append("\n");
	}

	public String getString () {
		return buffer.toString();
	}

	private void writeCommaIfNeeded () {
		if (needsComma) {
			buffer.append(",");
		}
	}

	private void writeIndent () {
		for (int i = 0; i < depth; i++) {
			buffer.append("  ");
		}
	}

	private String escapeString (String str) {
		return str.replace("\\", "\\\\").replace("\"", "\\\"").replace("\b", "\\b").replace("\f", "\\f").replace("\n", "\\n")
			.replace("\r", "\\r").replace("\t", "\\t");
	}
}
