#!/usr/bin/env npx -y tsx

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

import assert from "node:assert/strict";
import { type Skeleton, SkeletonPhysicsMovement } from "../src/index.js";

const translations: Array<[number, number]> = [];
const rotations: number[] = [];
const skeleton = {
	physicsTranslate: (x: number, y: number) => translations.push([x, y]),
	physicsRotate: (_x: number, _y: number, degrees: number) => rotations.push(degrees),
} as unknown as Skeleton;

const host = { x: 0, y: 0, z: 0, rotation: 0 };
const rotationReads: boolean[] = [];
const movement = new SkeletonPhysicsMovement(skeleton, {
	readTransform: (out, readRotation) => {
		rotationReads.push(readRotation);
		out.x = host.x;
		out.y = host.y;
		out.z = host.z;
		if (readRotation) out.rotation = host.rotation;
	},
	// Simulates a skeleton plane rotated 90 degrees around world Y:
	// world Z maps to skeleton-local X, while world Y remains local Y.
	worldToSkeleton: point => {
		point.x = point.z;
	},
}, {
	positionInheritanceX: 1,
	positionInheritanceY: 1,
	rotationInheritance: 1,
});

movement.applyTransformMovement();
assert.deepEqual(translations, []);
assert.deepEqual(rotations, []);
assert.deepEqual(rotationReads, [true]);

host.z = 6;
host.rotation = 190;
movement.applyTransformMovement();
assert.deepEqual(translations, [[6, 0]]);
assert.deepEqual(rotations, [-170]);

movement.rotationInheritance = 0;
host.z = 10;
host.rotation = 200;
movement.applyTransformMovement();
assert.deepEqual(translations.at(-1), [4, 0]);
assert.equal(rotationReads.at(-1), false);
assert.deepEqual(rotations, [-170]);

const readsBeforeReset = rotationReads.length;
movement.resetTransform();
assert.equal(rotationReads.length, readsBeforeReset + 1);
assert.equal(rotationReads.at(-1), true);

function testPositionResetEstablishesRotationBaseline (resetPosition: (movement: SkeletonPhysicsMovement) => void) {
	const inheritedRotations: number[] = [];
	const resetSkeleton = {
		physicsTranslate: () => { },
		physicsRotate: (_x: number, _y: number, degrees: number) => inheritedRotations.push(degrees),
	} as unknown as Skeleton;
	const resetHost = { x: 0, y: 0, z: 0, rotation: 45 };
	const resetMovement = new SkeletonPhysicsMovement(resetSkeleton, {
		readTransform: (out, readRotation) => {
			out.x = resetHost.x;
			out.y = resetHost.y;
			out.z = resetHost.z;
			if (readRotation) out.rotation = resetHost.rotation;
		},
		worldToSkeleton: () => { },
	}, { rotationInheritance: 1 });

	resetPosition(resetMovement);
	resetHost.rotation = 50;
	resetMovement.applyTransformMovement();
	assert.deepEqual(inheritedRotations, [5]);
}

testPositionResetEstablishesRotationBaseline(movement => movement.resetPosition());
testPositionResetEstablishesRotationBaseline(movement => movement.setPositionInheritance(1, 1));

console.log("SkeletonPhysicsMovement tests passed");
