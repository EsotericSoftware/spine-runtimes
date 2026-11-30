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

package spine.utils;

enum JsonContext {
	Object;
	Array;
}

class JsonWriter {
	private var buffer:StringBuf = new StringBuf();
	private var needsComma:Bool = false;
	private var contexts:Array<JsonContext> = [];

	public function new() {
		buffer = new StringBuf();
		needsComma = false;
		contexts = [];
	}

	public function writeObjectStart():Void {
		writeCommaIfNeeded();
		buffer.add("{");
		contexts.push(Object);
		needsComma = false;
	}

	public function writeObjectEnd():Void {
		buffer.add("}");
		contexts.pop();
		needsComma = true;
	}

	public function writeArrayStart():Void {
		writeCommaIfNeeded();
		buffer.add("[");
		contexts.push(Array);
		needsComma = false;
	}

	public function writeArrayEnd():Void {
		buffer.add("]");
		contexts.pop();
		needsComma = true;
	}

	public function writeName(name:String):Void {
		writeCommaIfNeeded();
		buffer.add('"${escapeString(name)}":');
		needsComma = false;
	}

	public function writeValue(value:Dynamic):Void {
		writeCommaIfNeeded();

		if (value == null) {
			buffer.add("null");
		} else if (Std.isOfType(value, String)) {
			buffer.add('"${escapeString(cast(value, String))}"');
		} else if (Std.isOfType(value, Bool)) {
			buffer.add(value ? "true" : "false");
		} else if (Std.isOfType(value, Float) || Std.isOfType(value, Int)) {
			// Ensure consistent float formatting (C locale style)
			buffer.add(Std.string(value));
		} else {
			buffer.add(Std.string(value));
		}

		needsComma = true;
	}

	public function writeNull():Void {
		writeCommaIfNeeded();
		buffer.add("null");
		needsComma = true;
	}

	public function getString():String {
		return buffer.toString();
	}

	private function writeCommaIfNeeded():Void {
		if (needsComma) {
			buffer.add(",");
		}
	}

	private function escapeString(str:String):String {
		// Escape special characters for JSON
		str = StringTools.replace(str, "\\", "\\\\");
		str = StringTools.replace(str, '"', '\\"');
		str = StringTools.replace(str, "\n", "\\n");
		str = StringTools.replace(str, "\r", "\\r");
		str = StringTools.replace(str, "\t", "\\t");
		return str;
	}
}
