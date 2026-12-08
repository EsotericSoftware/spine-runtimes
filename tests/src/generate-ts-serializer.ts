#!/usr/bin/env tsx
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

// Generates spine-ts/spine-core/tests/SkeletonSerializer.ts from the serializer IR (tests/output/serializer-ir.json), mirroring
// the generated Java serializer: same property names, order, reference strings, and value formatting, so outputs can be diffed.
//
// spine-ts exposes most Java getters as fields, so property access is resolved at runtime (see the generated `get`): a TS field
// named like the Java property wins, unless it's a function (eg Posed.setupPose() vs PosedData.setupPose); then the Java getter
// as a method; then known renames (TS_RENAMES). Values that resolve to undefined are reported once per type and property on
// stderr and written as null, so the serializer runs when a type or member is missing.

import * as fs from 'fs';
import * as path from 'path';
import { fileURLToPath } from 'url';
import { licenseHeader } from '../../spine-c/codegen/src/license-header.js';
import type { Property, SerializerIR, WriteMethod } from './generate-serializer-ir';

const __dirname = path.dirname(fileURLToPath(import.meta.url));

/** Java getter -> TS member names to try after the default name, for members spine-ts names differently. */
const TS_RENAMES: Record<string, string[]> = {
	'getInt()': ['intValue'],
	'getFloat()': ['floatValue'],
	'getString()': ['stringValue'],
	'getPhysicsConstraints()': ['physics'],
};

/** `Type.getter` pairs in the IR that upstream's committed Java serializer doesn't write, so they are skipped here too:
 * - Slot.isHidden(): added to spine-libgdx with the blend poses, the Java and C++ serializers weren't regenerated with it. */
const TS_SKIP = new Set<string>(['Slot.isHidden()']);

/** JSON for a map of string arrays, spaced as spine-ts's formatter (tsfmt) writes object and array literals, so the generated
 * file is already formatted. */
function spacedJson (map: Record<string, string[]>): string {
	const entries = Object.entries(map).map(([key, values]) => `${JSON.stringify(key)}: [${values.map(value => JSON.stringify(value)).join(', ')}]`);
	return entries.length === 0 ? '{}' : `{ ${entries.join(', ')} }`;
}

/** Converts a Java getter expression to the TS property name tried first: getFooBar() -> fooBar, isFoo() -> foo. */
function tsName (getter: string): string {
	const name = getter.replace(/\(\)$/, '');
	if (/^get[A-Z]/.test(name)) return name.charAt(3).toLowerCase() + name.slice(4);
	if (/^is[A-Z]/.test(name)) return name.charAt(2).toLowerCase() + name.slice(3);
	return name;
}

/** The TS expression reading a property of `obj`. Simple getters and fields go through the runtime resolver. Getters with
 * arguments (synthetic IR properties, eg getSequence().getUVs(obj.getSequence().getSetupIndex())) are translated segment by
 * segment, each segment resolved at runtime too. */
function accessExpression (property: Property, typeName: string): string {
	const getter = property.getter;
	if (/^\w+(\(\))?$/.test(getter)) return `this.get(obj, ${JSON.stringify(getter)}, ${JSON.stringify(typeName)})`;
	return translateChain('obj', getter, typeName);
}

/** Translates a chain like `getSequence().getUVs(obj.getSequence().getSetupIndex())`: each `name(args)` becomes a resolved read
 * (no args) or a call of the TS method or of the resolved property name (with args). */
function translateChain (receiver: string, chain: string, typeName: string): string {
	let expr = receiver;
	let i = 0;
	while (i < chain.length) {
		if (chain[i] === '.') { i++; continue; }
		const match = /^(\w+)/.exec(chain.slice(i));
		if (!match) throw new Error(`Can't translate getter: ${chain}`);
		const name = match[1];
		i += name.length;
		let args = '';
		if (chain[i] === '(') {
			let depth = 0, start = i + 1;
			for (; i < chain.length; i++) {
				if (chain[i] === '(') depth++;
				else if (chain[i] === ')' && --depth === 0) break;
			}
			args = chain.slice(start, i);
			i++;
		}
		if (args === '') expr = `this.get(${expr}, ${JSON.stringify(name + '()')}, ${JSON.stringify(typeName)})`;
		else {
			const arg = args.startsWith('obj.') ? translateChain('obj', args.slice(4), typeName) : args;
			expr = `this.call(${expr}, ${JSON.stringify(name)}, ${arg})`;
		}
	}
	return expr;
}

function generatePropertyCode (property: Property, method: WriteMethod, indent: string): string[] {
	const lines: string[] = [];
	const typeName = method.paramType.split('.').pop()!;
	const value = accessExpression(property, typeName);

	switch (property.kind) {
		case "primitive":
			lines.push(`${indent}this.writePrimitive(${value}, ${JSON.stringify(property.valueType)});`);
			break;
		case "object":
			lines.push(`${indent}{`);
			lines.push(`${indent}	const value = ${value};`);
			lines.push(`${indent}	if (value == null) this.json.writeNull();`);
			lines.push(`${indent}	else this.${property.writeMethodCall}(value);`);
			lines.push(`${indent}}`);
			break;
		case "enum":
			lines.push(`${indent}this.writeEnum(${value}, ${JSON.stringify(property.enumName)});`);
			break;
		case "array": {
			const isSkinAttachments = method.paramType === 'Skin' && property.name === 'attachments' && property.elementType === 'SkinEntry';
			lines.push(`${indent}{`);
			lines.push(`${indent}	let items = this.items(${value});`);
			if (isSkinAttachments)
				// By slot index, then placeholder, like the Java serializer. JS compares strings by UTF-16 code unit, as String.compareTo.
				lines.push(`${indent}	if (items) items = [...items].sort((a, b) => a.slotIndex - b.slotIndex || (a.placeholder < b.placeholder ? -1 : a.placeholder > b.placeholder ? 1 : 0));`);
			lines.push(`${indent}	if (items == null) this.json.writeNull();`);
			lines.push(`${indent}	else {`);
			lines.push(`${indent}		this.json.writeArrayStart();`);
			if (property.elementKind === "primitive")
				lines.push(`${indent}		for (const item of items) this.writePrimitive(item, ${JSON.stringify(property.elementType)});`);
			else if (property.elementKind === "enum")
				lines.push(`${indent}		for (const item of items) this.writeEnum(item, ${JSON.stringify(property.elementType.split('.').pop())});`);
			else
				lines.push(`${indent}		for (const item of items) this.${property.writeMethodCall}(item);`);
			lines.push(`${indent}		this.json.writeArrayEnd();`);
			lines.push(`${indent}	}`);
			lines.push(`${indent}}`);
			break;
		}
		case "nestedArray":
			lines.push(`${indent}{`);
			lines.push(`${indent}	const items = this.items(${value});`);
			lines.push(`${indent}	if (items == null) this.json.writeNull();`);
			lines.push(`${indent}	else {`);
			lines.push(`${indent}		this.json.writeArrayStart();`);
			lines.push(`${indent}		for (const nested of items) {`);
			lines.push(`${indent}			const elements = this.items(nested);`);
			lines.push(`${indent}			if (elements == null) this.json.writeNull();`);
			lines.push(`${indent}			else {`);
			lines.push(`${indent}				this.json.writeArrayStart();`);
			lines.push(`${indent}				for (const elem of elements) this.writePrimitive(elem, ${JSON.stringify(property.elementType)});`);
			lines.push(`${indent}				this.json.writeArrayEnd();`);
			lines.push(`${indent}			}`);
			lines.push(`${indent}		}`);
			lines.push(`${indent}		this.json.writeArrayEnd();`);
			lines.push(`${indent}	}`);
			lines.push(`${indent}}`);
			break;
	}
	return lines;
}

/** The TS class name checked with instanceof: the Java simple name (Animation.RotateTimeline -> RotateTimeline). */
function tsClassName (javaType: string): string {
	return javaType.split('.').pop()!;
}

function generate (ir: SerializerIR): string {
	const out: string[] = [];
	const enumNames = Object.keys(ir.enumMappings);

	out.push(`${licenseHeader()}

// AUTO-GENERATED by tests/src/generate-ts-serializer.ts from tests/output/serializer-ir.json. Do not edit.
// Mirrors spine-libgdx-tests SkeletonSerializer.java: same names, order, and formatting, for snapshot diffs.

// biome-ignore-all lint: generated code

import * as spine from "../src/index.js";
import { JsonWriter } from "./JsonWriter.js";

type Any = any;

/** spine-core classes by name. Missing classes are undefined: instanceof checks against them are skipped. */
const types: Record<string, Any> = spine as Any;

/** Java enum constant names by enum, in ordinal order, for TS numeric enums. */
const ENUM_NAMES: Record<string, string[]> = ${spacedJson(Object.fromEntries(enumNames.map(e => [e, Object.keys(ir.enumMappings[e])])))};

/** Java getter -> TS member names to try after the default name. */
const RENAMES: Record<string, string[]> = ${spacedJson(TS_RENAMES)};

export class SkeletonSerializer {
	private visitedObjects = new Map<Any, string>();
	private nextId = 1;
	private json = new JsonWriter();
	/** Type.property pairs that resolved to undefined, reported once on stderr. */
	private static missing = new Set<string>();
`);

	for (const method of ir.publicMethods) {
		out.push(`	${method.name} (${method.paramName}: Any): string {`);
		out.push(`		this.visitedObjects.clear();`);
		out.push(`		this.nextId = 1;`);
		out.push(`		this.json = new JsonWriter();`);
		out.push(`		this.${method.writeMethodCall}(${method.paramName});`);
		out.push(`		this.json.close();`);
		out.push(`		return this.json.getString();`);
		out.push(`	}`);
		out.push('');
	}

	for (const method of ir.writeMethods) {
		const shortName = method.paramType.split('.').pop()!;
		out.push(`	private ${method.name} (obj: Any): void {`);
		if (method.isAbstractType) {
			if (method.subtypeChecks && method.subtypeChecks.length > 0) {
				for (const subtype of method.subtypeChecks) {
					const cls = tsClassName(subtype.typeName);
					out.push(`		if (types.${cls} && obj instanceof types.${cls}) return this.${subtype.writeMethodCall}(obj);`);
				}
				out.push(`		this.unknownType("${shortName}", obj);`);
			} else
				out.push(`		this.json.writeNull();`);
		} else {
			out.push(`		const visited = this.visitedObjects.get(obj);`);
			out.push(`		if (visited !== undefined) {`);
			out.push(`			this.json.writeValue(visited);`);
			out.push(`			return;`);
			out.push(`		}`);
			const nameGetter = method.properties.find(p =>
				(p.kind === 'object' || p.kind === 'primitive') && p.getter === 'getName()' && (p as Any).valueType === 'String');
			if (nameGetter) {
				out.push(`		const name = this.get(obj, "getName()", ${JSON.stringify(shortName)});`);
				out.push(`		const refString = name != null ? "<${shortName}-" + name + ">" : "<${shortName}-" + this.nextId++ + ">";`);
			} else
				out.push(`		const refString = "<${shortName}-" + this.nextId++ + ">";`);
			out.push(`		this.visitedObjects.set(obj, refString);`);
			out.push('');
			out.push(`		this.json.writeObjectStart();`);
			out.push(`		this.json.writeName("refString");`);
			out.push(`		this.json.writeValue(refString);`);
			out.push(`		this.json.writeName("type");`);
			out.push(`		this.json.writeValue("${shortName}");`);
			for (const property of method.properties) {
				if (TS_SKIP.has(`${method.paramType}.${property.getter}`)) continue;
				out.push('');
				out.push(`		this.json.writeName("${property.name}");`);
				out.push(...generatePropertyCode(property, method, '\t\t'));
			}
			out.push('');
			out.push(`		this.json.writeObjectEnd();`);
		}
		out.push(`	}`);
		out.push('');
	}

	out.push(`	private writeColor (obj: Any): void {
		if (obj == null) {
			this.json.writeNull();
			return;
		}
		this.json.writeObjectStart();
		this.json.writeName("r");
		this.json.writeFloat(obj.r);
		this.json.writeName("g");
		this.json.writeFloat(obj.g);
		this.json.writeName("b");
		this.json.writeFloat(obj.b);
		this.json.writeName("a");
		this.json.writeFloat(obj.a);
		this.json.writeObjectEnd();
	}

	/** Region size in texels, like libGDX's getRegionWidth/Height: the atlas region's packed (unrotated) size. */
	private writeTextureRegion (obj: Any): void {
		if (obj == null) {
			this.json.writeNull();
			return;
		}
		this.json.writeObjectStart();
		this.json.writeName("u");
		this.json.writeFloat(obj.u);
		this.json.writeName("v");
		this.json.writeFloat(obj.v);
		this.json.writeName("u2");
		this.json.writeFloat(obj.u2);
		this.json.writeName("v2");
		this.json.writeFloat(obj.v2);
		this.json.writeName("width");
		this.json.writeInt(obj.degrees === 90 ? obj.height : obj.width);
		this.json.writeName("height");
		this.json.writeInt(obj.degrees === 90 ? obj.width : obj.height);
		this.json.writeObjectEnd();
	}

	private writeIntArray (obj: Any): void {
		const items = this.items(obj);
		if (items == null) {
			this.json.writeNull();
			return;
		}
		this.json.writeArrayStart();
		for (const item of items) this.json.writeInt(item);
		this.json.writeArrayEnd();
	}

	private writeFloatArray (obj: Any): void {
		const items = this.items(obj);
		if (items == null) {
			this.json.writeNull();
			return;
		}
		this.json.writeArrayStart();
		for (const item of items) this.json.writeFloat(item);
		this.json.writeArrayEnd();
	}

	/** An object of an abstract type matching no known subtype, eg a 4.3 class renamed in 5.0 (RGBATimeline ->
	 * SlotRGBATimeline): reported once on stderr and written as a placeholder, so the rest of the output can still be diffed. */
	private unknownType (abstractType: string, obj: Any): void {
		const name = obj?.constructor?.name ?? typeof obj;
		const key = abstractType + ":" + name;
		if (!SkeletonSerializer.missing.has(key)) {
			SkeletonSerializer.missing.add(key);
			console.error("SkeletonSerializer: unknown " + abstractType + " type " + name);
		}
		this.json.writeValue("<unknown " + abstractType + " " + name + ">");
	}

	/** Writes a Java primitive by its Java type: ints as integers, floats with 6 decimals, longs as quoted strings. */
	private writePrimitive (value: Any, javaType: string): void {
		if (value == null) {
			this.json.writeNull();
			return;
		}
		switch (javaType) {
			case "String":
				this.json.writeValue(String(value));
				break;
			case "boolean":
				this.json.writeBoolean(!!value);
				break;
			case "float":
			case "double":
				this.json.writeFloat(value);
				break;
			case "long":
				this.json.writeLong(value);
				break;
			default:
				this.json.writeInt(value);
		}
	}

	/** Writes an enum by its Java constant name. TS numeric enums map by ordinal, string values are written as is. */
	private writeEnum (value: Any, enumName: string): void {
		if (value == null) {
			this.json.writeNull();
			return;
		}
		if (typeof value === "number") {
			const name = ENUM_NAMES[enumName]?.[value];
			this.json.writeValue(name ?? String(value));
		} else if (typeof value === "string")
			this.json.writeValue(value);
		else
			this.json.writeValue(value.name ?? String(value));
	}

	/** Array-likes (arrays, typed arrays, objects with items and size) as an array, null for null. */
	private items (value: Any): Any[] | null {
		if (value == null) return null;
		if (Array.isArray(value) || ArrayBuffer.isView(value)) return value as Any;
		if (value.items != null && typeof value.size === "number") return Array.prototype.slice.call(value.items, 0, value.size);
		return value;
	}

	/** Reads a Java property from a TS object: the Java getter as a TS method if TS has one, else a non-function member named like
	 * the property or a known rename, else such a member as a method. Undefined is reported once per type and property and
	 * returned as null. */
	private get (obj: Any, javaGetter: string, typeName: string): Any {
		if (obj == null) return null;
		const name = tsName(javaGetter);
		// A TS method named like the Java getter wins: TS keeps getters that differ from a same named field.
		const method = javaGetter.replace(/\\(\\)$/, "");
		if (method !== name && typeof obj[method] === "function") return obj[method]();
		const candidates = [name, ...(RENAMES[javaGetter] ?? [])];
		for (const candidate of candidates) {
			const value = obj[candidate];
			if (value !== undefined && typeof value !== "function") return value;
		}
		// Declared but unset optional members (eg BoneData.icon?) are undefined: present on the class when the property is known.
		for (const candidate of candidates)
			if (candidate in obj && typeof obj[candidate] !== "function") return null;
		for (const candidate of candidates)
			if (typeof obj[candidate] === "function") return obj[candidate]();
		const key = typeName + "." + name;
		if (!SkeletonSerializer.missing.has(key)) {
			SkeletonSerializer.missing.add(key);
			console.error("SkeletonSerializer: missing " + key);
		}
		return null;
	}

	/** Calls a Java getter with an argument: the Java method name, else the TS property as a function or an indexed array. */
	private call (obj: Any, javaMethod: string, arg: Any): Any {
		if (obj == null) return null;
		if (typeof obj[javaMethod] === "function") return obj[javaMethod](arg);
		const name = tsName(javaMethod + "()");
		const value = obj[name];
		if (typeof value === "function") return value.call(obj, arg);
		if (value != null) return value[arg] ?? null;
		return null;
	}
}

function tsName (getter: string): string {
	const name = getter.replace(/\\(\\)$/, "");
	if (/^get[A-Z]/.test(name)) return name.charAt(3).toLowerCase() + name.slice(4);
	if (/^is[A-Z]/.test(name)) return name.charAt(2).toLowerCase() + name.slice(3);
	return name;
}
`);
	return out.join('\n');
}

function main () {
	const irFile = path.resolve(__dirname, '../output/serializer-ir.json');
	if (!fs.existsSync(irFile)) {
		console.error('Serializer IR not found. Run generate-serializer-ir.ts first.');
		process.exit(1);
	}
	const ir: SerializerIR = JSON.parse(fs.readFileSync(irFile, 'utf8'));
	const outFile = path.resolve(__dirname, '../../spine-ts/spine-core/tests/SkeletonSerializer.ts');
	fs.writeFileSync(outFile, generate(ir));
	console.log(`Generated TypeScript serializer from IR: ${outFile}`);
	console.log(`- ${ir.publicMethods.length} public methods`);
	console.log(`- ${ir.writeMethods.length} write methods`);
}

if (import.meta.url === `file://${process.argv[1]}`) main();
