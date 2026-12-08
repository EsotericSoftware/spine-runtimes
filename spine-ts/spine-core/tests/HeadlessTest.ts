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

// Snapshot test, port of spine-libgdx-tests HeadlessTest.java: same arguments, sections, frame stepping, and output, so the
// tests/ runner diffs it against Java. Usage: HeadlessTest <skeleton-path> <atlas-path|-> [animation-name] [animation-name2]
// or HeadlessTest --compare <skeleton-path> <atlas-path|-> [default|scaled]

import { readFileSync, writeSync } from "node:fs";
import * as path from "node:path";
import * as spine from "../src/index.js";
import { JsonWriter, javaFloat } from "./JsonWriter.js";
import { SkeletonSerializer } from "./SkeletonSerializer.js";

// biome-ignore lint/suspicious/noExplicitAny: the test reads members that may be missing
type Any = any;

function quote (value: string | null | undefined): string {
	return value == null ? "null" : `"${value.replace(/\\/g, "\\\\").replace(/"/g, '\\"')}"`;
}

function bonePoseJson (pose: Any): string {
	return `{${[
		`"x":${javaFloat(pose.x)}`, `"y":${javaFloat(pose.y)}`, `"rotation":${javaFloat(pose.rotation)}`,
		`"scaleX":${javaFloat(pose.scaleX)}`, `"scaleY":${javaFloat(pose.scaleY)}`,
		`"shearX":${javaFloat(pose.shearX)}`, `"shearY":${javaFloat(pose.shearY)}`,
		`"a":${javaFloat(pose.a)}`, `"b":${javaFloat(pose.b)}`, `"c":${javaFloat(pose.c)}`, `"d":${javaFloat(pose.d)}`,
		`"worldX":${javaFloat(pose.worldX)}`, `"worldY":${javaFloat(pose.worldY)}`,
		`"worldRotationX":${javaFloat(pose.getWorldRotationX())}`, `"worldRotationY":${javaFloat(pose.getWorldRotationY())}`,
		`"worldScaleX":${javaFloat(pose.getWorldScaleX())}`, `"worldScaleY":${javaFloat(pose.getWorldScaleY())}`,
	].join(",")}}`;
}

function slotPoseJson (pose: Any): string {
	const c = pose.color;
	return "{" + `"attachment":${quote(pose.attachment ? pose.attachment.name : null)},` +
		`"sequenceIndex":${pose.sequenceIndex | 0},` +
		`"color":{"r":${javaFloat(c.r)},"g":${javaFloat(c.g)},"b":${javaFloat(c.b)},"a":${javaFloat(c.a)}}` + "}";
}

function serializeSkeletonFrame (skeleton: Any, frame: number): string {
	const bones = skeleton.bones.map((bone: Any) =>
		`{"name":${quote(bone.data.name)},"pose":${bonePoseJson(bone.pose)},"appliedPose":${bonePoseJson(bone.appliedPose)}}`);
	const slots = skeleton.slots.map((slot: Any) =>
		`{"name":${quote(slot.data.name)},"pose":${slotPoseJson(slot.pose)},"appliedPose":${slotPoseJson(slot.appliedPose)}}`);
	return `{"frame":${frame},"time":${javaFloat(skeleton.time)},"bones":[${bones.join(",")}],"slots":[${slots.join(",")}]}`;
}

/** Loads the atlas without textures. Pages are 1024x1024 like the Java, C++, and Haxe tests' mock textures, so UVs match:
 * the regions' UVs are recomputed from that size, as libGDX computes them from the texture. */
function loadAtlas (atlasPath: string): spine.TextureAtlas {
	const atlas = new spine.TextureAtlas(readFileSync(atlasPath, "utf8"));
	for (const page of atlas.pages) {
		page.width = 1024;
		page.height = 1024;
		page.setTexture(new spine.FakeTexture({} as HTMLImageElement));
	}
	for (const region of atlas.regions) {
		const page = region.page;
		region.u = region.x / page.width;
		region.v = region.y / page.height;
		if (region.degrees === 90) {
			region.u2 = (region.x + region.height) / page.width;
			region.v2 = (region.y + region.width) / page.height;
		} else {
			region.u2 = (region.x + region.width) / page.width;
			region.v2 = (region.y + region.height) / page.height;
		}
	}
	return atlas;
}

/** @param atlas Null for a regionless attachment loader, the "-" atlas path, as the Java test. */
function loadSkeletonData (skeletonPath: string, atlas: spine.TextureAtlas | null, scale = 1): spine.SkeletonData {
	const attachmentLoader = atlas == null ? new spine.AttachmentLoaderBase() : new spine.AttachmentLoaderAtlas(atlas);
	let skeletonData: spine.SkeletonData;
	if (skeletonPath.endsWith(".json")) {
		const json = new spine.SkeletonJson(attachmentLoader);
		json.scale = scale;
		skeletonData = json.readSkeletonData(readFileSync(skeletonPath, "utf8"));
	} else {
		const binary = new spine.SkeletonBinary(attachmentLoader);
		binary.scale = scale;
		skeletonData = binary.readSkeletonData(new Uint8Array(readFileSync(skeletonPath)));
	}
	// libGDX names the data after the file when the export has no name.
	if (!skeletonData.name) {
		const base = path.basename(skeletonPath);
		skeletonData.name = base.substring(0, base.lastIndexOf(".")) || base;
	}
	return skeletonData;
}

/** Writes all of the text to stdout synchronously. A single writeSync to a pipe writes only what fits in the pipe buffer. */
function writeFully (text: string): void {
	const buffer = Buffer.from(text, "utf8");
	for (let offset = 0; offset < buffer.length;) {
		try {
			offset += writeSync(1, buffer, offset, buffer.length - offset);
		} catch (e) {
			if ((e as NodeJS.ErrnoException).code !== "EAGAIN") throw e; // The pipe is full, retry until the reader drains it.
		}
	}
}

function printCompareSnapshot (skeleton: Any, state: Any, label: string): void {
	const serializer = new SkeletonSerializer();
	let out = `\n=== ${label} SKELETON ===\n${serializer.serializeSkeleton(skeleton)}\n`;
	if (state != null) out += `\n=== ${label} ANIMATION STATE ===\n${serializer.serializeAnimationState(state)}\n`;
	out += `\n=== ${label} DERIVED ===\n${serializeDerived(skeleton)}\n`;
	writeFully(out);
}

function writeFloats (json: JsonWriter, values: ArrayLike<number>, count: number): void {
	json.writeArrayStart();
	for (let i = 0; i < count; i++)
		json.writeFloat(values[i]);
	json.writeArrayEnd();
}

function writeInts (json: JsonWriter, values: ArrayLike<number>, count: number): void {
	json.writeArrayStart();
	for (let i = 0; i < count; i++)
		json.writeInt(values[i]);
	json.writeArrayEnd();
}

/** Skeleton.getBounds output as Java writes it. With nothing to measure Java's bounds start from Integer.MAX_VALUE and
 * MIN_VALUE as floats, spine-ts from infinities: written as Java's values. */
function writeBounds (json: JsonWriter, offset: spine.Vector2, size: spine.Vector2): void {
	if (Number.isFinite(offset.x))
		writeFloats(json, [offset.x, offset.y, size.x, size.y], 4);
	else
		writeFloats(json, [2147483648, 2147483648, -4294967296, -4294967296], 4);
}

/** Values computed from the pose that the serializer doesn't see because they come from methods with parameters: world
 * vertices of every slot's applied attachment, shape world bounds, scissor rectangles, point transforms, and the skeleton
 * bounds with and without clipping. */
function serializeDerived (skeleton: Any): string {
	const json = new JsonWriter();
	json.writeObjectStart();
	json.writeName("slots");
	json.writeArrayStart();
	const scratch: number[] = [];
	const bounds = [0, 0, 0, 0];
	for (const slot of skeleton.slots) {
		const attachment = slot.appliedPose.attachment;
		json.writeObjectStart();
		json.writeName("slot");
		json.writeValue(slot.data.name);
		json.writeName("attachment");
		json.writeValue(attachment == null ? null : attachment.name);
		if (attachment instanceof spine.VertexAttachment) {
			const length = attachment.worldVerticesLength;
			const vertices = new Array<number>(length).fill(0);
			attachment.computeWorldVertices(skeleton, slot, 0, length, vertices, 0);
			json.writeName("vertices");
			writeFloats(json, vertices, length);
			if (attachment instanceof spine.ShapeAttachment) {
				json.writeName("worldBounds");
				if (attachment.getWorldBounds(skeleton, slot, bounds, scratch))
					writeFloats(json, bounds, 4);
				else
					json.writeNull();
			}
		} else if (attachment instanceof spine.RegionAttachment) {
			const vertices = [0, 0, 0, 0, 0, 0, 0, 0];
			attachment.computeWorldVertices(slot, attachment.getOffsets(slot.appliedPose), vertices, 0);
			json.writeName("vertices");
			writeFloats(json, vertices, 8);
		} else if (attachment instanceof spine.ScissorAttachment) {
			attachment.computeWorldRectangle(skeleton, slot, bounds, 0);
			json.writeName("rectangle");
			writeFloats(json, bounds, 4);
		} else if (attachment instanceof spine.PointAttachment) {
			const bone = slot.bone.appliedPose;
			const position = attachment.computeWorldPosition(bone, new spine.Vector2());
			json.writeName("point");
			writeFloats(json, [position.x, position.y, attachment.computeWorldRotation(bone)], 3);
		}
		json.writeObjectEnd();
	}
	json.writeArrayEnd();
	const offset = new spine.Vector2(), size = new spine.Vector2();
	skeleton.getBounds(offset, size, scratch);
	json.writeName("bounds");
	writeBounds(json, offset, size);
	skeleton.getBounds(offset, size, scratch, new spine.SkeletonClipper());
	json.writeName("clippedBounds");
	writeBounds(json, offset, size);
	writeClipping(json, skeleton);
	json.writeObjectEnd();
	json.close();
	return json.getString();
}

const quadUVs = [1, 1, 0, 1, 0, 0, 1, 0];
const visibilityNames = ["visible", "hidden", "partial"];

/** Clips every region and mesh like a renderer does, in draw order: visibility, maxClippedVertices, the positions only
 * clipTriangles and the UV overload renderers use. Regions use fixed UVs, meshes their region UVs. */
function writeClipping (json: JsonWriter, skeleton: Any): void {
	const clipper = new spine.SkeletonClipper();
	const clippedVertices = new spine.FloatArray(), clippedUvs = new spine.FloatArray(), clippedTriangles = new spine.ShortArray();
	json.writeName("clipping");
	json.writeArrayStart();
	for (const slot of skeleton.drawOrder.appliedPose) {
		const attachment = slot.appliedPose.attachment;
		if (!slot.bone.active || attachment == null) {
			clipper.clipEnd(slot);
			continue;
		}
		if (attachment instanceof spine.ClippingAttachment) {
			clipper.clipStart(skeleton, slot, attachment);
			continue;
		}
		let vertices: number[], uvs: spine.NumberArrayLike, triangles: spine.NumberArrayLike;
		if (attachment instanceof spine.RegionAttachment) {
			vertices = [0, 0, 0, 0, 0, 0, 0, 0];
			attachment.computeWorldVertices(slot, attachment.getOffsets(slot.appliedPose), vertices, 0);
			uvs = quadUVs;
			triangles = spine.RegionAttachment.QUAD_TRIANGLES;
		} else if (attachment instanceof spine.MeshAttachment) {
			vertices = new Array<number>(attachment.worldVerticesLength).fill(0);
			attachment.computeWorldVertices(skeleton, slot, 0, vertices.length, vertices, 0);
			uvs = attachment.regionUVs;
			triangles = attachment.triangles;
		} else {
			clipper.clipEnd(slot);
			continue;
		}
		if (clipper.isClipping()) {
			json.writeObjectStart();
			json.writeName("slot");
			json.writeValue(slot.data.name);
			json.writeName("visibility");
			json.writeValue(visibilityNames[clipper.visibility(vertices, 0, vertices.length >> 1)]);
			json.writeName("maxClippedVertices");
			json.writeInt(clipper.maxClippedVertices());
			json.writeName("clipped");
			json.writeBoolean(clipper.clipTriangles(vertices, triangles, triangles.length));
			json.writeName("vertices");
			writeFloats(json, clipper.clippedVertices, clipper.clippedVertices.length);
			json.writeName("triangles");
			writeInts(json, clipper.clippedTriangles, clipper.clippedTriangles.length);
			clippedVertices.clear();
			clippedUvs.clear();
			clippedTriangles.clear();
			json.writeName("clippedUVs");
			json.writeBoolean(clipper.clipTriangles(vertices, 0, triangles, 0, triangles.length, uvs, 0, clippedVertices, clippedUvs,
				clippedTriangles));
			json.writeName("uvVertices");
			writeFloats(json, clippedVertices.items, clippedVertices.size);
			json.writeName("uvs");
			writeFloats(json, clippedUvs.items, clippedUvs.size);
			json.writeName("uvTriangles");
			writeInts(json, clippedTriangles.items, clippedTriangles.size);
			json.writeObjectEnd();
		}
		clipper.clipEnd(slot);
	}
	clipper.clipEnd();
	json.writeArrayEnd();
}

function step (skeleton: Any, state: Any, delta: number): void {
	state.update(delta);
	skeleton.update(delta);
	state.apply(skeleton);
	skeleton.updateWorldTransform(spine.Physics.update);
}

/** The "scaled" compare variant: loader scale 0.5 (see main), skeleton scale -1.5, 0.75, every skin, looping playback, a
 * reversed mix and a delayed alpha 0.6 animation on track 1, and copies made with the Skeleton copy constructor. */
function compareScaledSnapshots (skeletonData: Any): void {
	const delta = Math.fround(1 / 30);

	let skeleton: Any = new spine.Skeleton(skeletonData);
	skeleton.setScale(-1.5, 0.75);
	skeleton.updateWorldTransform(spine.Physics.update);
	printCompareSnapshot(skeleton, null, "SETUP");
	const skins = skeletonData.skins;
	for (let i = 0, n = skins.length; i < n; i++) {
		skeleton.setSkin(skins[i]);
		skeleton.setupPose();
		skeleton.updateWorldTransform(spine.Physics.update);
		printCompareSnapshot(skeleton, null, `SKIN ${i}`);
		printCompareSnapshot(skeleton.copy(), null, `SKIN ${i} COPY`);
	}

	const animations = skeletonData.animations;
	for (let i = 0, n = animations.length; i < n; i++) {
		const animation = animations[i];
		skeleton = new spine.Skeleton(skeletonData);
		skeleton.setScale(-1.5, 0.75);
		const stateData = new spine.AnimationStateData(skeletonData);
		stateData.defaultMix = Math.fround(0.25);
		const state: Any = new spine.AnimationState(stateData);
		state.setAnimation(0, animation, true);
		state.apply(skeleton);
		skeleton.updateWorldTransform(spine.Physics.update);
		printCompareSnapshot(skeleton, state, `ANIMATION ${i} START`);

		const steps = Math.ceil(Math.fround(Math.fround(animation.duration * 1.5) / delta)) + 1, middle = Math.max(1, steps >> 1);
		for (let s = 1; s <= steps; s++) {
			step(skeleton, state, delta);
			if (s === middle) printCompareSnapshot(skeleton, state, `ANIMATION ${i} MIDDLE`);
		}
		printCompareSnapshot(skeleton, state, `ANIMATION ${i} END`);
		printCompareSnapshot(skeleton.copy(), null, `ANIMATION ${i} COPY`);

		state.setAnimation(0, animations[(i + 1) % n], false).reverse = true;
		state.addAnimation(1, animations[(i + 2) % n], true, Math.fround(0.1)).alpha = Math.fround(0.6);
		for (let s = 0; s < 6; s++)
			step(skeleton, state, delta);
		printCompareSnapshot(skeleton, state, `ANIMATION ${i} MIX`);
	}
}

/** Snapshots for the Java vs. other runtime comparison. Must match HeadlessTest.java exactly: for every animation, a fresh
 * skeleton and state play the animation non-looping at 30 FPS (skeleton time advanced for physics). Snapshots are taken at the
 * start, middle and one step past the end. Then the next animation is set on track 0 (0.2s default mix) and the one after
 * looping on track 1 with alpha 0.5; after 3 more steps a mix snapshot is taken. */
function compareSnapshots (skeletonData: Any): void {
	const delta = Math.fround(1 / 30);

	let skeleton: Any = new spine.Skeleton(skeletonData);
	skeleton.updateWorldTransform(spine.Physics.update);
	printCompareSnapshot(skeleton, null, "SETUP");

	const animations = skeletonData.animations;
	for (let i = 0, n = animations.length; i < n; i++) {
		const animation = animations[i];
		skeleton = new spine.Skeleton(skeletonData);
		const stateData = new spine.AnimationStateData(skeletonData);
		stateData.defaultMix = Math.fround(0.2);
		const state: Any = new spine.AnimationState(stateData);
		state.setAnimation(0, animation, false);
		state.apply(skeleton);
		skeleton.updateWorldTransform(spine.Physics.update);
		printCompareSnapshot(skeleton, state, `ANIMATION ${i} START`);

		const steps = Math.ceil(Math.fround(animation.duration / delta)) + 1, middle = Math.max(1, steps >> 1);
		for (let s = 1; s <= steps; s++) {
			step(skeleton, state, delta);
			if (s === middle) printCompareSnapshot(skeleton, state, `ANIMATION ${i} MIDDLE`);
		}
		printCompareSnapshot(skeleton, state, `ANIMATION ${i} END`);

		state.setAnimation(0, animations[(i + 1) % n], true);
		state.setAnimation(1, animations[(i + 2) % n], true).alpha = 0.5;
		for (let s = 0; s < 3; s++)
			step(skeleton, state, delta);
		printCompareSnapshot(skeleton, state, `ANIMATION ${i} MIX`);
	}
}

function main (args: string[]): void {
	const compare = args.length > 0 && args[0] === "--compare";
	if (compare) args = args.slice(1);
	if (args.length < 2) {
		console.error("Usage: HeadlessTest [--compare] <skeleton-path> <atlas-path|-> [animation-name] [animation-name-2|default|scaled]");
		process.exit(1);
	}
	const [skeletonPath, atlasPath] = args;
	// Each section is written when complete, so the sections before a failure are still compared.
	const println = (s: string) => writeFully(`${s}\n`);

	const atlas = atlasPath === "-" ? null : loadAtlas(atlasPath);
	let serializer = new SkeletonSerializer();

	if (compare) {
		// --compare <skeleton> <atlas> [default|scaled]
		const scaled = args.length > 2 && args[2] === "scaled";
		JsonWriter.rawFloats = true;
		const skeletonData = loadSkeletonData(skeletonPath, atlas, scaled ? 0.5 : 1);
		println("=== SKELETON DATA ===");
		println(serializer.serializeSkeletonData(skeletonData));
		if (scaled)
			compareScaledSnapshots(skeletonData);
		else
			compareSnapshots(skeletonData);
		return;
	}

	const animationName = args.length >= 3 ? args[2] : "";
	const animationName2 = args.length >= 4 ? args[3] : null;
	const skeletonData = loadSkeletonData(skeletonPath, atlas);

	println("=== SKELETON DATA ===");
	println(serializer.serializeSkeletonData(skeletonData));

	const skeleton: Any = new spine.Skeleton(skeletonData);

	let state: Any = null;
	if (animationName) {
		state = new spine.AnimationState(new spine.AnimationStateData(skeletonData));
		const animation = skeletonData.findAnimation(animationName);
		if (animation == null) {
			console.error(`Animation not found: ${animationName}`);
			process.exit(1);
		}
		state.setAnimation(0, animation, true);
		state.update(Math.fround(0.016));
		state.apply(skeleton);
	}

	skeleton.updateWorldTransform(spine.Physics.update);

	println("\n=== SKELETON STATE ===");
	println(serializer.serializeSkeleton(skeleton));

	if (state != null) {
		println("\n=== ANIMATION STATE ===");
		println(serializer.serializeAnimationState(state));
	}

	const frameDelta = Math.fround(1 / 60);

	// Full animation sampling at 60 FPS over the non-looping animation.
	if (state != null && animationName2 == null) {
		const animation: Any = skeletonData.findAnimation(animationName);
		skeleton.setupPose();
		state.clearTracks();
		state.setAnimation(0, animation, false);
		state.apply(skeleton);
		skeleton.updateWorldTransform(spine.Physics.update);

		const frameCount = Math.ceil(Math.fround(animation.duration * 60));
		for (let i = 0; i <= frameCount; i++) {
			if (i > 0) {
				state.update(frameDelta);
				state.apply(skeleton);
				skeleton.updateWorldTransform(spine.Physics.update);
			}
			println(`\n=== ANIMATION FRAME ${i} ===`);
			println(serializeSkeletonFrame(skeleton, i));
		}
	}

	// Transition: 10 frames of A, then B, sampled at frames 5, 10, 15, 20 of the mix.
	if (state != null && animationName2 != null) {
		const animation2 = skeletonData.findAnimation(animationName2);
		if (animation2 == null) {
			console.error(`Animation not found: ${animationName2}`);
			process.exit(1);
		}
		skeleton.setupPose();
		state.clearTracks();
		state.setAnimation(0, skeletonData.findAnimation(animationName), true);
		for (let i = 0; i < 10; i++) {
			state.update(frameDelta);
			state.apply(skeleton);
			skeleton.updateWorldTransform(spine.Physics.update);
		}
		state.setAnimation(0, animation2, true);
		for (let i = 1; i <= 20; i++) {
			state.update(frameDelta);
			state.apply(skeleton);
			skeleton.updateWorldTransform(spine.Physics.update);
			if (i === 5 || i === 10 || i === 15 || i === 20) {
				serializer = new SkeletonSerializer();
				println(`\n=== TRANSITION FRAME ${i} ===`);
				println(serializer.serializeSkeleton(skeleton));
			}
		}
	}
}

try {
	main(process.argv.slice(2));
} catch (e) {
	console.error(e);
	process.exit(1);
}
