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

import { Supertype } from '@mariozechner/lsp-cli';

// Shared types for the Spine serializer generator
export interface ClassInfo {
	className: string;
	superTypes: string[]; // Just the names for backward compatibility
	superTypeDetails?: Supertype[]; // Full details with type arguments
	getters: GetterInfo[];
	fields: FieldInfo[];
	file: string;
	isAbstract: boolean;
	isInterface: boolean;
	isEnum: boolean;
	typeParameters?: string[]; // The class's own type parameters
	enumValues?: string[]; // For enums
	concreteImplementations?: string[]; // For abstract classes/interfaces - only leaf concrete types
	allImplementations?: string[]; // For abstract classes/interfaces - includes intermediate abstract types
}

export interface GetterInfo {
	methodName: string;
	returnType: string;
}

export interface FieldInfo {
	fieldName: string;
	fieldType: string;
	isFinal: boolean;
}

export interface PropertyInfo {
	name: string;
	type: string;
	isGetter: boolean;
	inheritedFrom?: string; // Which class this property was inherited from
	excluded: boolean; // Whether this property should be excluded from serialization
}

export interface AnalysisResult {
	classMap: Map<string, ClassInfo>;
	accessibleTypes: Set<string>;
	abstractTypes: Map<string, string[]>; // abstract type -> concrete implementations
	allTypesToGenerate: Set<string>; // all types that need write methods
	typeProperties: Map<string, PropertyInfo[]>; // type -> all properties (including inherited)
}