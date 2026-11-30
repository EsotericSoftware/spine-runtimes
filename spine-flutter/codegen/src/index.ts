#!/usr/bin/env node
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

import { execSync } from 'node:child_process';
import * as fs from 'node:fs';
import * as path from 'node:path';
import { fileURLToPath } from 'node:url';
import { generate } from '../../../spine-c/codegen/src/index.js';
import { DartWriter } from './dart-writer.js';
import { createFFigenConfig } from './ffigen-config.js';

const __dirname = path.dirname(fileURLToPath(import.meta.url));

async function generateFFIBindings(spineCDir: string): Promise<void> {
    const ffigenPath = await generateFFigenYaml(spineCDir);

    // Run ffigen to generate bindings
    console.log('Running ffigen...');
    try {
        execSync('dart run ffigen --config ffigen.yaml', {
            cwd: path.join(__dirname, '../..'),
            stdio: 'inherit'
        });
    } catch (error) {
        console.error('Failed to run ffigen:', error);
        throw error;
    }

    // Check if bindings were generated successfully
    const bindingsPath = path.join(__dirname, '../../lib/generated/spine_dart_bindings_generated.dart');
    if (!fs.existsSync(bindingsPath)) {
        throw new Error('Failed to generate bindings');
    }

    // Replace dart:ffi import with universal_ffi
    console.log('Replacing dart:ffi import with universal_ffi...');
    let content = fs.readFileSync(bindingsPath, 'utf8');
    content = content.replace("import 'dart:ffi' as ffi;", "import 'package:universal_ffi/ffi.dart' as ffi;");

    // For web_ffi compatibility, we need to convert wrapper structs to Opaque
    console.log('Converting wrapper structs to Opaque for web_ffi compatibility...');
    const wrapperMatches = content.match(/final class \w+_wrapper extends ffi\.Struct \{[^}]+\}/g) || [];
    console.log(`Found ${wrapperMatches.length} wrapper structs to convert`);
    content = content.replace(/final class (\w+_wrapper) extends ffi\.Struct \{[^}]+\}/g,
        'final class $1 extends ffi.Opaque {}');

    // Also remove __mbstate_t and other system types
    console.log('Removing system types like __mbstate_t...');
    content = content.replace(/final class __mbstate_t extends ffi\.Union \{[^}]*\}/gs, '');
    content = content.replace(/final class __\w+ extends ffi\.\w+ \{[^}]*\}/gs, '');

    // Remove structs with external fields (spine_rect and spine_vector2)
    console.log('Removing structs with external fields...');
    content = content.replace(/final class (spine_rect|spine_vector2) extends ffi\.Struct \{[\s\S]*?\n\}/gm, '');

    fs.writeFileSync(bindingsPath, content);

    // Clean up ffigen.yaml
    console.log('Cleaning up ffigen.yaml...');
    fs.unlinkSync(ffigenPath);

    console.log('✅ FFI bindings generated successfully!');
}

async function generateFFigenYaml(spineCDir: string): Promise<string> {
    console.log('Finding all header files...');
    const generatedDir = path.join(spineCDir, 'src/generated');
    const headerFiles = fs.readdirSync(generatedDir)
        .filter(f => f.endsWith('.h'))
        .map(f => path.join('src/spine-c/src/generated', f))
        .sort();

    console.log(`Found ${headerFiles.length} header files`);

    // Generate ffigen.yaml configuration
    console.log('Generating ffigen.yaml configuration...');
    const ffigenConfig = createFFigenConfig();
    const ffigenPath = path.join(__dirname, '../../ffigen.yaml');
    fs.writeFileSync(ffigenPath, ffigenConfig);
    console.log(`FFigen config written to: ${ffigenPath}`);
    return ffigenPath;
}

async function main() {
    const args = process.argv.slice(2);
    const justGenerateYaml = args.includes('--yaml-only');

    if (justGenerateYaml) {
        console.log('Generating ffigen.yaml only...\n');

        // Generate FFI bindings YAML config only
        const spineCDir = path.join(__dirname, '../../src/spine-c');
        await generateFFigenYaml(spineCDir);
        console.log('✅ ffigen.yaml generated successfully!');
        return;
    }

    console.log('Generating Spine Flutter bindings and wrappers...\n');

    console.log('🔧 Using Dart writer implementation\n');

    try {
        // Step 1: Generate C intermediate representation using spine-c codegen
        console.log('Step 1: Generating C intermediate representation...');
        const { cTypes, cEnums, cArrayTypes, inheritance, supertypes, subtypes, isInterface } = await generate();
        console.log(`Generated ${cTypes.length} C types, ${cEnums.length} enums, and ${cArrayTypes.length} array types\n`);

        // Step 2: Write Dart wrapper classes
        console.log('Step 2: Writing Dart wrapper classes...');
        const outputDir = path.join(__dirname, '../../lib/generated');
        const dartWriter = new DartWriter(outputDir);
        await dartWriter.writeAll(cTypes, cEnums, cArrayTypes, inheritance, isInterface, supertypes);
        console.log();

        // Step 3: Generate FFI bindings using ffigen
        console.log('Step 3: Generating FFI bindings...');
        const spineCDir = path.join(__dirname, '../../src/spine-c');
        await generateFFIBindings(spineCDir);

        // Step 4: Format and fix generated Dart code
        console.log('Step 4: Formatting and fixing generated Dart code...');
        try {
            const projectRoot = path.join(__dirname, '../..');

            // Run dart fix to remove unused imports and apply other fixes
            console.log('Running dart fix --apply...');
            execSync('dart fix --apply lib/generated/', {
                cwd: projectRoot,
                stdio: 'inherit'
            });

            // Run custom dart format script
            console.log('Running dart format...');
            execSync(path.join(__dirname, '../../../formatters/format-dart.sh lib/generated/'), {
                cwd: projectRoot,
                stdio: 'inherit'
            });

            console.log('✅ Dart code formatting and fixes applied successfully!');
        } catch (error) {
            console.warn('⚠️ Warning: Could not format/fix Dart code:', error);
            console.warn('You may want to run "dart fix --apply lib/generated/" and "dart format lib/generated/" manually');
        }

        console.log('\n✅ All code generation completed successfully!');
    } catch (error) {
        console.error('\n❌ Error:', error);
        process.exit(1);
    }
}

main();