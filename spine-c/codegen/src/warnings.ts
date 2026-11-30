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

import { Type, Member } from './types';

export interface Warning {
    reason: string;
    locations: string[];
}

/**
 * Manages warnings during code generation, grouping them by type
 */
export class WarningsCollector {
    private warnings = new Map<string, Warning>();

    /**
     * Add a warning for a specific type pattern (e.g., "Array<String>")
     */
    addWarning(pattern: string, reason: string, sources: {type: Type, member: Member}[]) {
        if (!this.warnings.has(pattern)) {
            this.warnings.set(pattern, { reason, locations: [] });
        }
        const warning = this.warnings.get(pattern)!;
        for (const source of sources) {
            warning.locations.push(`${source.type.name}::${source.member.name}`);
        }
    }

    /**
     * Add a single warning with location string
     */
    addSingleWarning(pattern: string, reason: string, location: string) {
        if (!this.warnings.has(pattern)) {
            this.warnings.set(pattern, { reason, locations: [] });
        }
        this.warnings.get(pattern)!.locations.push(location);
    }

    /**
     * Check if there are any warnings
     */
    hasWarnings(): boolean {
        return this.warnings.size > 0;
    }

    /**
     * Get all warnings
     */
    getWarnings(): Map<string, Warning> {
        return this.warnings;
    }

    /**
     * Print warnings to console in a formatted way
     */
    printWarnings(title: string = 'Warnings:') {
        if (this.warnings.size > 0) {
            console.log(`\n${title}`);
            for (const [pattern, info] of this.warnings) {
                console.log(`  ${pattern}: ${info.reason}`);
                console.log('    Found in:');
                for (const location of info.locations) {
                    console.log(`      - ${location}`);
                }
            }
            console.log('');
        }
    }
}