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

import type { ClassOrStruct, DocumentationComment, Enum } from './types';

export interface CParameter {
    name: string;          // Parameter name in C
    cType: string;         // C type (e.g., "float*", "spine_bone")
    cppType: string;       // Original C++ type (e.g., "float&", "Bone*")
    isOutput: boolean;     // true for non-const references that become output params
    isNullable: boolean;   // true for pointer types (can be null), false for references/values
}

export interface CMethod {
    name: string;          // Full C function name (e.g., "spine_bone_get_x")
    returnType: string;    // C return type
    parameters: CParameter[];
    body: string;          // The actual implementation code (e.g., "return ((Bone*)self)->getX();")
    returnTypeNullable: boolean;  // true if return type can be null (pointer types)
    documentation?: DocumentationComment;  // Documentation from C++ source
}

export interface CClassOrStruct {
    name: string;          // C type name (e.g., "spine_bone")
    cppType: ClassOrStruct;  // Original C++ type info
    constructors: CMethod[];  // All constructors (including default)
    destructor: CMethod | null;      // Present unless excluded (calls delete)
    methods: CMethod[];       // All methods
}

export interface CEnumValue {
    name: string;          // C enum value name (e.g., "SPINE_BLEND_MODE_NORMAL")
    value?: string;        // Optional explicit value
}

export interface CEnum {
    name: string;          // C type name (e.g., "spine_blend_mode")
    cppType: Enum;         // Original C++ enum info
    values: CEnumValue[];  // Converted enum values
}