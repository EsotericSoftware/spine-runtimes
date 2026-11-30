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

import assert from 'node:assert/strict';
import { copyFileSync, mkdirSync, mkdtempSync, readFileSync, readdirSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import * as path from 'node:path';
import { test } from 'node:test';
import { fileURLToPath, pathToFileURL } from 'node:url';

const root = fileURLToPath(new URL('../../', import.meta.url));
const canonicalLicense = readFileSync(path.join(root, 'LICENSE'), 'utf8').replace(/\r\n?/g, '\n').trimEnd();
const sources = [
    'spine-c/codegen/src/license-header.ts',
    'spine-c/codegen/src/c-writer.ts',
    'spine-c/codegen/src/types.ts',
    'spine-flutter/codegen/src/dart-writer.ts',
    'spine-flutter/codegen/src/ffigen-config.ts',
    'spine-ios/codegen/src/swift-writer.ts',
    'tests/src/generate-cpp-serializer.ts',
    'tests/src/generate-haxe-serializer.ts',
    'tests/src/generate-java-serializer.ts'
];

function assertHeader(content: string, style: 'block' | 'line', license: string, file: string) {
    const lines = content.split('\n');
    let actual: string;
    if (style === 'block') {
        assert.equal(lines[0], '/******************************************************************************', file);
        const end = lines.indexOf(' *****************************************************************************/');
        assert.ok(end > 0, file);
        actual = lines.slice(1, end).map(line => {
            assert.match(line, /^ \*( |$)/, file);
            return line === ' *' ? '' : line.slice(3);
        }).join('\n');
        assert.equal(lines[end + 1], '', file);
        assert.ok(lines.slice(end + 2).join('\n').trim(), file);
    } else {
        assert.equal(lines[0], '//', file);
        const end = lines.findIndex(line => !line.startsWith('//'));
        assert.ok(end > 2, file);
        assert.equal(lines[end - 1], '//', file);
        actual = lines.slice(1, end - 1).map(line => {
            assert.match(line, /^\/\/( |$)/, file);
            return line === '//' ? '' : line.slice(3);
        }).join('\n');
        assert.equal(lines[end], '', file);
        assert.ok(lines.slice(end + 1).join('\n').trim(), file);
    }
    assert.equal(actual, license, file);
    assert.equal(content.split('Spine Runtimes License Agreement').length - 1, 1, file);
}

function filesIn(dir: string): string[] {
    return readdirSync(dir, { withFileTypes: true }).flatMap(entry => {
        const file = path.join(dir, entry.name);
        return entry.isDirectory() ? filesIn(file) : [file];
    });
}

for (const [name, licenseText] of [
    ['current license', canonicalLicense + '\n'],
    ['longer CRLF license', canonicalLicense.replace('Copyright', 'Additional license paragraph.\n\nCopyright')
        + '\n\n' + Array.from({ length: 40 }, (_, i) => `Additional license line ${i}.`).join('\n') + '\n'],
    ['shorter license without final newline', 'Spine Runtimes License Agreement\n\nShort license fixture.']
]) {
    test(name, async t => {
        const sandbox = mkdtempSync(path.join(tmpdir(), 'spine-license-'));
        t.after(() => rmSync(sandbox, { recursive: true, force: true }));
        const copy = (source: string, destination = source) => {
            const target = path.join(sandbox, destination);
            mkdirSync(path.dirname(target), { recursive: true });
            copyFileSync(path.join(root, source), target);
        };
        for (const source of sources) copy(source);
        // Keep tsx from resolving the checked-in JS to its TS sibling.
        copy('spine-ios/codegen/src/swift-writer.js', 'spine-ios/codegen/src/checked-in-swift-writer.js');
        writeFileSync(path.join(sandbox, 'package.json'), '{"type":"module"}');
        const license = licenseText.trimEnd();
        writeFileSync(path.join(sandbox, 'LICENSE'), name.includes('CRLF') ? licenseText.replace(/\n/g, '\r\n') : licenseText);
        const load = (file: string) => import(pathToFileURL(path.join(sandbox, file)).href);
        const output = path.join(sandbox, 'output');

        const cType = {
            name: 'spine_license_fixture',
            cppType: { name: 'LicenseFixture', kind: 'class', loc: { line: 1, col: 1 }, members: [] },
            constructors: [], destructor: null, methods: []
        };
        const cEnum = {
            name: 'spine_license_mode',
            cppType: { name: 'LicenseMode', kind: 'enum', loc: { line: 1, col: 1 }, values: [] },
            values: [{ name: 'SPINE_LICENSE_MODE_NORMAL', value: '0' }]
        };
        const { CWriter } = await load('spine-c/codegen/src/c-writer.ts');
        const cWriter = new CWriter(path.join(output, 'c/src/generated'));
        assertHeader(cWriter.writeClassHeader(cType), 'block', license, 'C class header');
        assertHeader(cWriter.writeClassSource(cType), 'block', license, 'C class source');
        assertHeader(cWriter.writeEnumHeader(cEnum), 'block', license, 'C enum header');
        await cWriter.writeAll([cType], [cEnum], [], {}, {});

        const { DartWriter } = await load('spine-flutter/codegen/src/dart-writer.ts');
        await new DartWriter(path.join(output, 'dart/lib/generated')).writeAll([cType], [cEnum], []);
        for (const [file, dir] of [['swift-writer.ts', 'swift-ts'], ['checked-in-swift-writer.js', 'swift-js']]) {
            const { SwiftWriter } = await load('spine-ios/codegen/src/' + file);
            await new SwiftWriter(path.join(output, dir)).writeAll([cType], [cEnum], []);
        }

        const ir = { publicMethods: [], writeMethods: [], enumMappings: {} };
        const { generateCppFromIR } = await load('tests/src/generate-cpp-serializer.ts');
        const { generateReflectionBasedHaxe } = await load('tests/src/generate-haxe-serializer.ts');
        const { generateJavaFromIR } = await load('tests/src/generate-java-serializer.ts');
        writeFileSync(path.join(output, 'SkeletonSerializer.h'), generateCppFromIR(ir));
        writeFileSync(path.join(output, 'SkeletonSerializer.hx'), generateReflectionBasedHaxe(ir));
        writeFileSync(path.join(output, 'SkeletonSerializer.java'), generateJavaFromIR(ir));

        const generated = filesIn(output);
        assert.equal(generated.length, 23);
        for (const file of generated) {
            const style = /\.(dart|swift)$/.test(file) ? 'line' : 'block';
            assertHeader(readFileSync(file, 'utf8'), style, license, path.relative(output, file));
        }

        const { createFFigenConfig } = await load('spine-flutter/codegen/src/ffigen-config.ts');
        const yamlFile = path.join(output, 'ffigen.yaml');
        writeFileSync(yamlFile, createFFigenConfig());
        const yaml = readFileSync(yamlFile, 'utf8');
        const preamble = yaml.match(/^preamble: \|\n([\s\S]*?)^comments:/m)![1]
            .split('\n').map(line => line.startsWith('  ') ? line.slice(2) : line).join('\n');
        assertHeader(preamble, 'line', license, 'ffigen preamble');
        assert.match(preamble, /\/\/ ignore_for_file: camel_case_types/);
    });
}
