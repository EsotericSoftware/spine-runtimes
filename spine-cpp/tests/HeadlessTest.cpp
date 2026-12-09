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

#include <spine/spine.h>
#include <spine/InheritTimeline.h>
#include "SkeletonSerializer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <locale.h>
#include <math.h>

static void printBonePoseJson(spine::BonePose &pose) {
	printf("{");
	printf("\"x\":%.6f,\"y\":%.6f,\"rotation\":%.6f,\"scaleX\":%.6f,\"scaleY\":%.6f,\"shearX\":%.6f,\"shearY\":%.6f,", pose.getX(), pose.getY(),
		   pose.getRotation(), pose.getScaleX(), pose.getScaleY(), pose.getShearX(), pose.getShearY());
	printf("\"a\":%.6f,\"b\":%.6f,\"c\":%.6f,\"d\":%.6f,", pose.getA(), pose.getB(), pose.getC(), pose.getD());
	printf("\"worldX\":%.6f,\"worldY\":%.6f,\"worldRotationX\":%.6f,\"worldRotationY\":%.6f,\"worldScaleX\":%.6f,\"worldScaleY\":%.6f",
		   pose.getWorldX(), pose.getWorldY(), pose.getWorldRotationX(), pose.getWorldRotationY(), pose.getWorldScaleX(), pose.getWorldScaleY());
	printf("}");
}

static void printSlotPoseJson(spine::SlotPose &pose) {
	printf("{");
	printf("\"attachment\":");
	spine::Attachment *attachment = pose.getAttachment();
	if (attachment)
		printf("\"%s\"", attachment->getName().buffer());
	else
		printf("null");
	printf(",\"sequenceIndex\":%d,", pose.getSequenceIndex());
	spine::Color &color = pose.getColor();
	printf("\"color\":{\"r\":%.6f,\"g\":%.6f,\"b\":%.6f,\"a\":%.6f}", color.r, color.g, color.b, color.a);
	printf("}");
}

static void printSkeletonFrameJson(spine::Skeleton &skeleton, int frame) {
	printf("\n=== ANIMATION FRAME %d ===\n", frame);
	printf("{");
	printf("\"frame\":%d,", frame);
	printf("\"time\":%.6f,", skeleton.getTime());
	printf("\"bones\":[");
	spine::Array<spine::Bone *> &bones = skeleton.getBones();
	for (size_t i = 0; i < bones.size(); i++) {
		if (i) printf(",");
		spine::Bone *bone = bones[i];
		printf("{");
		printf("\"name\":\"%s\",", bone->getData().getName().buffer());
		printf("\"pose\":");
		printBonePoseJson(bone->getPose());
		printf(",\"appliedPose\":");
		printBonePoseJson(bone->getAppliedPose());
		printf("}");
	}
	printf("],\"slots\":[");
	spine::Array<spine::Slot *> &slots = skeleton.getSlots();
	for (size_t i = 0; i < slots.size(); i++) {
		if (i) printf(",");
		spine::Slot *slot = slots[i];
		printf("{");
		printf("\"name\":\"%s\",", slot->getData().getName().buffer());
		printf("\"pose\":");
		printSlotPoseJson(slot->getPose());
		printf(",\"appliedPose\":");
		printSlotPoseJson(slot->getAppliedPose());
		printf("}");
	}
	printf("]}");
}

using namespace spine;

// Provide the default extension implementation
namespace spine {
	SpineExtension *getDefaultExtension() {
		return new DefaultSpineExtension();
	}
}// namespace spine

// Mock texture that doesn't require OpenGL
class MockTexture {
public:
	int width = 1024;
	int height = 1024;
};

// Custom texture loader that doesn't load actual textures
class HeadlessTextureLoader : public TextureLoader {
public:
	virtual void load(AtlasPage &page, const String &path) override {
		// Don't load actual texture, just set dimensions
		page.texture = new MockTexture();
		page.width = 1024;
		page.height = 1024;
	}

	virtual void unload(void *texture) override {
		delete static_cast<MockTexture *>(texture);
	}
};

static int applyAnimationForLoadCheck(SkeletonData &skeletonData, Animation &animation, bool loop) {
	const float delta = 1 / 30.0f;
	Skeleton skeleton(skeletonData);
	AnimationStateData stateData(skeletonData);
	AnimationState state(stateData);
	state.setAnimation(0, animation, loop);
	state.apply(skeleton);
	skeleton.updateWorldTransform(Physics_Update);

	// One fixed step past the duration exercises completion for non-looping and wraparound for looping.
	int updates = (int) ceil(animation.getDuration() / delta) + 1;
	for (int i = 0; i < updates; i++) {
		state.update(delta);
		state.apply(skeleton);
		skeleton.updateWorldTransform(Physics_Update);
	}
	return updates + 1;// Includes the initial apply at time zero.
}

static bool printSnapshots = true;

static void writeFloats(JsonWriter &json, const float *values, int count) {
	json.writeArrayStart();
	for (int i = 0; i < count; i++) json.writeValue(values[i]);
	json.writeArrayEnd();
}

static void writeShorts(JsonWriter &json, const unsigned short *values, int count) {
	json.writeArrayStart();
	for (int i = 0; i < count; i++) json.writeValue((int) values[i]);
	json.writeArrayEnd();
}

static const char *visibilityName(ClippingVisibility visibility) {
	switch (visibility) {
		case ClippingVisibility_Visible:
			return "visible";
		case ClippingVisibility_Hidden:
			return "hidden";
		default:
			return "partial";
	}
}

/// Must match HeadlessTest.java's writeBlendMode: the applied blend mode's classification, which the serializer can't see.
static void writeBlendMode(JsonWriter &json, BlendMode mode) {
	json.writeName("blendMode");
	json.writeArrayStart();
	json.writeValue(BlendMode_isSpecial(mode));
	json.writeValue(BlendMode_hasAmount(mode));
	json.writeValue(BlendMode_isSimple(mode));
	json.writeArrayEnd();
}

/// Must match HeadlessTest.java's writeClipping: clips every region and mesh like a renderer does, in draw order.
static void writeClipping(JsonWriter &json, Skeleton &skeleton) {
	static float quadUVs[] = {1, 1, 0, 1, 0, 0, 1, 0};
	static unsigned short quadTriangles[] = {0, 1, 2, 2, 3, 0};
	SkeletonClipping clipper;
	Array<float> vertices;
	json.writeName("clipping");
	json.writeArrayStart();
	Array<Slot *> &drawOrder = skeleton.getDrawOrder().getAppliedPose();
	for (size_t i = 0; i < drawOrder.size(); i++) {
		Slot &slot = *drawOrder[i];
		Attachment *attachment = slot.getAppliedPose().getAttachment();
		if (!slot.getBone().isActive() || !attachment) {
			clipper.clipEnd(slot);
			continue;
		}
		if (attachment->getRTTI().instanceOf(ClippingAttachment::rtti)) {
			clipper.clipStart(skeleton, slot, static_cast<ClippingAttachment *>(attachment));
			continue;
		}
		float *uvs;
		unsigned short *triangles;
		int trianglesLength;
		if (attachment->getRTTI().instanceOf(RegionAttachment::rtti)) {
			RegionAttachment *region = static_cast<RegionAttachment *>(attachment);
			vertices.setSize(8, 0);
			region->computeWorldVertices(slot, region->getOffsets(slot.getAppliedPose()).buffer(), vertices.buffer(), 0);
			uvs = quadUVs;
			triangles = quadTriangles;
			trianglesLength = 6;
		} else if (attachment->getRTTI().instanceOf(MeshAttachment::rtti)) {
			MeshAttachment *mesh = static_cast<MeshAttachment *>(attachment);
			int length = (int) mesh->getWorldVerticesLength();
			vertices.setSize(length, 0);
			mesh->computeWorldVertices(skeleton, slot, 0, length, vertices.buffer(), 0);
			uvs = mesh->getRegionUVs().buffer();
			triangles = mesh->getTriangles().buffer();
			trianglesLength = (int) mesh->getTriangles().size();
		} else {
			clipper.clipEnd(slot);
			continue;
		}
		if (clipper.isClipping()) {
			json.writeObjectStart();
			json.writeName("slot");
			json.writeValue(slot.getData().getName());
			json.writeName("visibility");
			json.writeValue(visibilityName(clipper.visibility(vertices.buffer(), 0, (int) vertices.size() >> 1)));
			json.writeName("maxClippedVertices");
			json.writeValue(clipper.maxClippedVertices());
			json.writeName("clipped");
			json.writeValue(clipper.clipTriangles(vertices.buffer(), triangles, trianglesLength));
			json.writeName("vertices");
			writeFloats(json, clipper.getClippedVertices().buffer(), (int) clipper.getClippedVertices().size());
			json.writeName("triangles");
			writeShorts(json, clipper.getClippedTriangles().buffer(), (int) clipper.getClippedTriangles().size());
			json.writeName("clippedUVs");
			json.writeValue(clipper.clipTriangles(vertices.buffer(), triangles, trianglesLength, uvs, 2));
			json.writeName("uvVertices");
			writeFloats(json, clipper.getClippedVertices().buffer(), (int) clipper.getClippedVertices().size());
			json.writeName("uvs");
			writeFloats(json, clipper.getClippedUVs().buffer(), (int) clipper.getClippedUVs().size());
			json.writeName("uvTriangles");
			writeShorts(json, clipper.getClippedTriangles().buffer(), (int) clipper.getClippedTriangles().size());
			json.writeObjectEnd();
		}
		clipper.clipEnd(slot);
	}
	clipper.clipEnd();
	json.writeArrayEnd();
}

/// Must match HeadlessTest.java's serializeDerived: values computed from the pose by methods with parameters.
static String serializeDerived(Skeleton &skeleton) {
	JsonWriter json;
	json.writeObjectStart();
	json.writeName("slots");
	json.writeArrayStart();
	Array<float> scratch, vertices;
	float bounds[4];
	Array<Slot *> &slots = skeleton.getSlots();
	for (size_t i = 0; i < slots.size(); i++) {
		Slot &slot = *slots[i];
		Attachment *attachment = slot.getAppliedPose().getAttachment();
		json.writeObjectStart();
		json.writeName("slot");
		json.writeValue(slot.getData().getName());
		json.writeName("attachment");
		if (attachment)
			json.writeValue(attachment->getName());
		else
			json.writeNull();
		writeBlendMode(json, slot.getAppliedPose().getBlendMode());
		if (attachment && attachment->getRTTI().instanceOf(VertexAttachment::rtti)) {
			VertexAttachment *vertexAttachment = static_cast<VertexAttachment *>(attachment);
			int length = (int) vertexAttachment->getWorldVerticesLength();
			vertices.setSize(length, 0);
			vertexAttachment->computeWorldVertices(skeleton, slot, 0, length, vertices.buffer(), 0);
			json.writeName("vertices");
			writeFloats(json, vertices.buffer(), length);
			if (attachment->getRTTI().instanceOf(ShapeAttachment::rtti)) {
				json.writeName("worldBounds");
				if (static_cast<ShapeAttachment *>(attachment)->getWorldBounds(skeleton, slot, bounds, scratch))
					writeFloats(json, bounds, 4);
				else
					json.writeNull();
			}
		} else if (attachment && attachment->getRTTI().instanceOf(RegionAttachment::rtti)) {
			RegionAttachment *region = static_cast<RegionAttachment *>(attachment);
			float world[8];
			region->computeWorldVertices(slot, region->getOffsets(slot.getAppliedPose()).buffer(), world, 0);
			json.writeName("vertices");
			writeFloats(json, world, 8);
		} else if (attachment && attachment->getRTTI().instanceOf(ScissorAttachment::rtti)) {
			static_cast<ScissorAttachment *>(attachment)->computeWorldRectangle(skeleton, slot, bounds, 0);
			json.writeName("rectangle");
			writeFloats(json, bounds, 4);
		} else if (attachment && attachment->getRTTI().instanceOf(PointAttachment::rtti)) {
			PointAttachment *point = static_cast<PointAttachment *>(attachment);
			BonePose &bone = slot.getBone().getAppliedPose();
			float values[3];
			point->computeWorldPosition(bone, values[0], values[1]);
			values[2] = point->computeWorldRotation(bone);
			json.writeName("point");
			writeFloats(json, values, 3);
		}
		json.writeObjectEnd();
	}
	json.writeArrayEnd();
	json.writeName("groups");
	json.writeArrayStart();
	Array<Group *> &groups = skeleton.getGroups();
	for (size_t i = 0; i < groups.size(); i++) {
		json.writeObjectStart();
		json.writeName("group");
		json.writeValue(groups[i]->getData().getName());
		writeBlendMode(json, groups[i]->getAppliedPose().getBlendMode());
		json.writeObjectEnd();
	}
	json.writeArrayEnd();
	float values[4];
	skeleton.getBounds(values[0], values[1], values[2], values[3], scratch, NULL);
	json.writeName("bounds");
	writeFloats(json, values, 4);
	SkeletonClipping clipper;
	skeleton.getBounds(values[0], values[1], values[2], values[3], scratch, &clipper);
	json.writeName("clippedBounds");
	writeFloats(json, values, 4);
	writeClipping(json, skeleton);
	json.writeObjectEnd();
	json.close();
	return json.getString();
}

static void printCompareSnapshot(Skeleton &skeleton, AnimationState *state, const String &label) {
	if (!printSnapshots) {
		serializeDerived(skeleton);// Still exercised by the sanitizer runs (--apply-only).
		return;
	}
	SkeletonSerializer serializer;
	printf("\n=== %s SKELETON ===\n", label.buffer());
	String json = serializer.serializeSkeleton(&skeleton);
	fwrite(json.buffer(), 1, json.length(), stdout);
	printf("\n");
	if (state) {
		printf("\n=== %s ANIMATION STATE ===\n", label.buffer());
		json = serializer.serializeAnimationState(state);
		fwrite(json.buffer(), 1, json.length(), stdout);
		printf("\n");
	}
	printf("\n=== %s DERIVED ===\n", label.buffer());
	String derived = serializeDerived(skeleton);
	fwrite(derived.buffer(), 1, derived.length(), stdout);
	printf("\n");
}

/// Snapshots for the Java vs. C++ comparison (tests/compare-all.sh). Must match HeadlessTest.java's compareSnapshots exactly.
/// With --apply-only the same steps run without printing snapshots (fast crash/UB check for sanitizer builds).
static void compareSnapshots(SkeletonData &skeletonData) {
	const float delta = 1 / 30.0f;
	{
		Skeleton skeleton(skeletonData);
		skeleton.updateWorldTransform(Physics_Update);
		printCompareSnapshot(skeleton, nullptr, "SETUP");
	}

	Array<Animation *> &animations = skeletonData.getAnimations();
	for (size_t i = 0, n = animations.size(); i < n; i++) {
		Animation *animation = animations[i];
		Skeleton skeleton(skeletonData);
		AnimationStateData stateData(skeletonData);
		stateData.setDefaultMix(0.2f);
		AnimationState state(stateData);
		state.setAnimation(0, *animation, false);
		state.apply(skeleton);
		skeleton.updateWorldTransform(Physics_Update);
		String prefix = String("ANIMATION ").append((int) i);
		printCompareSnapshot(skeleton, &state, String(prefix).append(" START"));

		int steps = (int) ceil(animation->getDuration() / delta) + 1, middle = steps / 2 > 1 ? steps / 2 : 1;
		for (int step = 1; step <= steps; step++) {
			state.update(delta);
			skeleton.update(delta);
			state.apply(skeleton);
			skeleton.updateWorldTransform(Physics_Update);
			if (step == middle) printCompareSnapshot(skeleton, &state, String(prefix).append(" MIDDLE"));
		}
		printCompareSnapshot(skeleton, &state, String(prefix).append(" END"));

		state.setAnimation(0, *animations[(i + 1) % n], true);
		state.setAnimation(1, *animations[(i + 2) % n], true).setAlpha(0.5f);
		for (int step = 0; step < 3; step++) {
			state.update(delta);
			skeleton.update(delta);
			state.apply(skeleton);
			skeleton.updateWorldTransform(Physics_Update);
		}
		printCompareSnapshot(skeleton, &state, String(prefix).append(" MIX"));
	}
	fflush(stdout);
}


/// Exercises loaded data like an application would: every skin, every animation at a few times, derived values.
static void exerciseSkeletonData(SkeletonData &skeletonData) {
	Skeleton skeleton(skeletonData);
	skeleton.setupPose();
	skeleton.updateWorldTransform(Physics_Update);
	serializeDerived(skeleton);
	Array<Skin *> &skins = skeletonData.getSkins();
	for (size_t i = 0; i < skins.size(); i++) {
		skeleton.setSkin(skins[i]);
		skeleton.setupPose();
		skeleton.updateWorldTransform(Physics_Update);
		serializeDerived(skeleton);
	}
	{
		// Sources the data doesn't support (a slot without a vertex source, no source at all) must be ignored, not crash.
		Skeleton broken(skeletonData);
		Slot *slot = broken.getSlots().size() > 0 ? broken.getSlots()[0] : NULL;
		Array<Constraint *> &constraints = broken.getConstraints();
		for (size_t i = 0; i < constraints.size(); i++) {
			if (constraints[i]->getRTTI().instanceOf(TransformConstraint::rtti)) {
				TransformConstraint *constraint = static_cast<TransformConstraint *>(constraints[i]);
				constraint->setSource(i % 2 == 0 ? NULL : constraint->getSource());
				constraint->setSourceSlot(slot);
			} else if (constraints[i]->getRTTI().instanceOf(Slider::rtti))
				static_cast<Slider *>(constraints[i])->setSlot(slot);
		}
		broken.updateWorldTransform(Physics_Update);
		float x, y, width, height;
		Array<float> scratch;
		broken.getBounds(x, y, width, height, scratch, NULL);
	}

	AnimationStateData stateData(skeletonData);
	stateData.setDefaultMix(0.1f);
	AnimationState state(stateData);
	Array<Animation *> &animations = skeletonData.getAnimations();
	for (size_t i = 0; i < animations.size(); i++) {
		// Fixed small steps: corrupt durations can be huge, and physics steps through the whole delta.
		TrackEntry &entry = state.setAnimation(0, *animations[i], false);
		for (int step = 0; step < 3; step++) {
			float duration = animations[i]->getDuration();
			if (step > 0 && duration > 0 && duration < 1e6f) entry.setTrackTime(duration * step / 2 + 0.01f);
			state.update(1 / 30.0f);
			skeleton.update(1 / 30.0f);
			state.apply(skeleton);
			skeleton.updateWorldTransform(Physics_Update);
			serializeDerived(skeleton);
		}
	}
}

/// Loads truncated and byte-flipped variants of the file from memory. Each must load with an error, or load and be usable: a
/// crash or sanitizer error fails the check. Deterministic: the variants depend only on the file contents.
static int malformedCheck(const char *skeletonPath, AttachmentLoader &attachmentLoader) {
	FILE *file = fopen(skeletonPath, "rb");
	if (!file) {
		fprintf(stderr, "Unable to open: %s\n", skeletonPath);
		return 1;
	}
	fseek(file, 0, SEEK_END);
	long size = ftell(file);
	fseek(file, 0, SEEK_SET);
	unsigned char *original = (unsigned char *) malloc(size + 1);
	unsigned char *data = (unsigned char *) malloc(size + 1);
	if (fread(original, 1, size, file) != (size_t) size) {
		fclose(file);
		fprintf(stderr, "Unable to read: %s\n", skeletonPath);
		return 1;
	}
	fclose(file);
	bool json = strstr(skeletonPath, ".json") != nullptr;

	// JSON also gets more flips and targeted escape mutations in strings: \u with 0-3 hex digits, a lone surrogate, and a
	// backslash at the end of the input.
	const int truncations = 48, flips = json ? 320 : 160, escapes = json ? 128 : 0;
	static const char *escapeMutations[] = {"\\u", "\\u1", "\\u12", "\\u12x", "\\ud800\\u", "\\ud800\\u12", "\\", "\\\""};
	Array<long> quotes;
	for (long i = 0; json && i < size; i++)
		if (original[i] == '"') quotes.add(i);
	int loaded = 0, failed = 0;
	unsigned int seed = 2166136261u;
	for (long i = 0; i < size; i++) seed = (seed ^ original[i]) * 16777619u;
	for (int variant = 0; variant < truncations + flips + escapes; variant++) {
		long length = size;
		memcpy(data, original, size);
		if (variant < truncations)
			length = variant == truncations - 1 ? size - 1 : size * variant / (truncations - 1);
		else if (variant >= truncations + flips) {
			if (quotes.size() == 0) continue;
			seed = seed * 1664525u + 1013904223u;
			long position = quotes[(seed >> 8) % quotes.size()] + 1;
			int mutation = (variant - truncations - flips) % (int) (sizeof(escapeMutations) / sizeof(escapeMutations[0]));
			const char *escape = escapeMutations[mutation];
			long escapeLength = (long) strlen(escape);
			if (position + escapeLength > size) continue;
			memcpy(data + position, escape, escapeLength);
			if (mutation == 6) length = position + 1;// Backslash at the end of the input.
		} else {
			// Flip 1 to 3 bytes, favoring the start of the file where the structure is read.
			int count = 1 + variant % 3;
			for (int c = 0; c < count; c++) {
				seed = seed * 1664525u + 1013904223u;
				long position = (long) ((seed >> 8) % (unsigned int) size);
				if (variant % 2 == 0) position = position % (size < 4096 ? size : 4096);
				seed = seed * 1664525u + 1013904223u;
				data[position] ^= (unsigned char) (1 + (seed >> 24) % 255);
			}
		}
		SkeletonData *skeletonData;
		if (json) {
			data[length] = 0;
			SkeletonJson loader(attachmentLoader, false);
			skeletonData = loader.readSkeletonData((const char *) data);
			if (!skeletonData && loader.getError().isEmpty()) {
				fprintf(stderr, "Variant %d: failed without an error\n", variant);
				return 1;
			}
		} else {
			SkeletonBinary loader(attachmentLoader, false);
			skeletonData = loader.readSkeletonData(data, (int) length);
			if (!skeletonData && loader.getError().isEmpty()) {
				fprintf(stderr, "Variant %d: failed without an error\n", variant);
				return 1;
			}
		}
		if (skeletonData) {
			loaded++;
			exerciseSkeletonData(*skeletonData);
			delete skeletonData;
		} else
			failed++;
	}
	free(original);
	free(data);
	printf("{\"variants\":%d,\"loaded\":%d,\"errors\":%d}\n", truncations + flips + escapes, loaded, failed);
	return 0;
}

/// Must match HeadlessTest.java's compareScaledSnapshots. The loader scale is 0.5 (see main).
static void compareScaledSnapshots(SkeletonData &skeletonData) {
	const float delta = 1 / 30.0f;
	{
		Skeleton skeleton(skeletonData);
		skeleton.setScaleX(-1.5f);
		skeleton.setScaleY(0.75f);
		skeleton.updateWorldTransform(Physics_Update);
		printCompareSnapshot(skeleton, nullptr, "SETUP");
		Array<Skin *> &skins = skeletonData.getSkins();
		for (size_t i = 0; i < skins.size(); i++) {
			skeleton.setSkin(skins[i]);
			skeleton.setupPose();
			skeleton.updateWorldTransform(Physics_Update);
			String label = String("SKIN ").append((int) i);
			printCompareSnapshot(skeleton, nullptr, label);
			Skeleton copy(skeleton);
			printCompareSnapshot(copy, nullptr, String(label).append(" COPY"));
		}
	}

	Array<Animation *> &animations = skeletonData.getAnimations();
	for (size_t i = 0, n = animations.size(); i < n; i++) {
		Animation *animation = animations[i];
		Skeleton skeleton(skeletonData);
		skeleton.setScaleX(-1.5f);
		skeleton.setScaleY(0.75f);
		AnimationStateData stateData(skeletonData);
		stateData.setDefaultMix(0.25f);
		AnimationState state(stateData);
		state.setAnimation(0, *animation, true);
		state.apply(skeleton);
		skeleton.updateWorldTransform(Physics_Update);
		String prefix = String("ANIMATION ").append((int) i);
		printCompareSnapshot(skeleton, &state, String(prefix).append(" START"));

		int steps = (int) ceil(animation->getDuration() * 1.5f / delta) + 1, middle = steps / 2 > 1 ? steps / 2 : 1;
		for (int step = 1; step <= steps; step++) {
			state.update(delta);
			skeleton.update(delta);
			state.apply(skeleton);
			skeleton.updateWorldTransform(Physics_Update);
			if (step == middle) printCompareSnapshot(skeleton, &state, String(prefix).append(" MIDDLE"));
		}
		printCompareSnapshot(skeleton, &state, String(prefix).append(" END"));
		{
			Skeleton copy(skeleton);
			printCompareSnapshot(copy, nullptr, String(prefix).append(" COPY"));
		}

		state.setAnimation(0, *animations[(i + 1) % n], false).setReverse(true);
		state.addAnimation(1, *animations[(i + 2) % n], true, 0.1f).setAlpha(0.6f);
		for (int step = 0; step < 6; step++) {
			state.update(delta);
			skeleton.update(delta);
			state.apply(skeleton);
			skeleton.updateWorldTransform(Physics_Update);
		}
		printCompareSnapshot(skeleton, &state, String(prefix).append(" MIX"));
	}
	fflush(stdout);
}

static bool testInheritTimelineBoneIndex() {
	InheritTimeline timeline(1, 123);
	if (timeline.getBoneIndex() != 123) {
		fprintf(stderr, "InheritTimeline bone index was not initialized correctly\n");
		return false;
	}
	return true;
}

int main(int argc, char *argv[]) {
	// Set locale to ensure consistent number formatting
	setlocale(LC_ALL, "C");

	if (!testInheritTimelineBoneIndex()) return 1;

	bool loadCheck = argc > 1 && strcmp(argv[1], "--load-check") == 0;
	bool malformed = argc > 1 && strcmp(argv[1], "--malformed") == 0;
	bool applyOnly = argc > 1 && strcmp(argv[1], "--apply-only") == 0;
	bool compare = applyOnly || (argc > 1 && strcmp(argv[1], "--compare") == 0);
	printSnapshots = !applyOnly;
	int offset = loadCheck || compare || malformed ? 1 : 0;
	if (argc < offset + 3) {
		fprintf(stderr,
				"Usage: HeadlessTest [--load-check|--compare|--apply-only|--malformed] <skeleton-path> <atlas-path|-> [animation-name] "
				"[animation-name-2]\n");
		return 1;
	}

	Bone::setYDown(false);

	const char *skeletonPath = argv[offset + 1];
	const char *atlasPath = argv[offset + 2];
	// --compare/--apply-only <skeleton> <atlas> [default|scaled]
	bool scaled = compare && argc > 4 && strcmp(argv[4], "scaled") == 0;
	if (compare) JsonWriter::rawFloats() = true;
	const char *animationName = offset == 0 && argc >= 4 ? argv[3] : nullptr;
	const char *animationName2 = offset == 0 && argc >= 5 ? argv[4] : nullptr;

	// Some examples intentionally export loose images and no atlas. Attachments are still needed for animation testing, so
	// "-" uses an attachment loader that creates attachments without regions.
	HeadlessTextureLoader textureLoader;
	Atlas *atlas = nullptr;
	AttachmentLoader *attachmentLoader;
	if (strcmp(atlasPath, "-") == 0)
		attachmentLoader = new AttachmentLoaderBase();
	else {
		// Load atlas with headless texture loader
		atlas = new Atlas(atlasPath, &textureLoader);
		attachmentLoader = new AttachmentLoaderAtlas(*atlas);
	}

	if (malformed) {
		int result = malformedCheck(skeletonPath, *attachmentLoader);
		delete attachmentLoader;
		delete atlas;
		return result;
	}

	// Load skeleton data
	SkeletonData *skeletonData = nullptr;
	String error;
	if (strstr(skeletonPath, ".json") != nullptr) {
		SkeletonJson json(*attachmentLoader, true);
		if (scaled) json.setScale(0.5f);
		skeletonData = json.readSkeletonDataFile(skeletonPath);
		error = json.getError();
	} else {
		SkeletonBinary binary(*attachmentLoader, true);
		if (scaled) binary.setScale(0.5f);
		skeletonData = binary.readSkeletonDataFile(skeletonPath);
		error = binary.getError();
	}

	if (!skeletonData) {
		fprintf(stderr, "Failed to load skeleton data: %s\n", error.buffer());
		delete atlas;
		return 1;
	}

	if (loadCheck || compare) {
		SkeletonSerializer serializer;
		printf("=== SKELETON DATA ===\n");
		String json = serializer.serializeSkeletonData(skeletonData);
		fwrite(json.buffer(), 1, json.length(), stdout);
		printf("\n");
		if (compare && scaled)
			compareScaledSnapshots(*skeletonData);
		else if (compare)
			compareSnapshots(*skeletonData);
		else {
			int animationsApplied = 0, animationSteps = 0;
			Array<Animation *> &animations = skeletonData->getAnimations();
			for (size_t i = 0; i < animations.size(); i++) {
				animationSteps += applyAnimationForLoadCheck(*skeletonData, *animations[i], false);
				animationSteps += applyAnimationForLoadCheck(*skeletonData, *animations[i], true);
				animationsApplied++;
			}
			printf("\n=== LOAD CHECK ===\n");
			printf("{\"animationsApplied\":%d,\"animationSteps\":%d}\n", animationsApplied, animationSteps);
		}
		delete skeletonData;
		delete atlas;
		return 0;
	}

	// Create skeleton instance
	Skeleton skeleton(*skeletonData);

	// Set animation if provided
	AnimationState *state = nullptr;
	AnimationStateData *stateData = nullptr;
	if (animationName != nullptr) {
		// Create animation state only when needed
		stateData = new AnimationStateData(*skeletonData);
		state = new AnimationState(*stateData);

		// Find and set animation
		Animation *animation = skeletonData->findAnimation(animationName);
		if (!animation) {
			fprintf(stderr, "Animation not found: %s\n", animationName);
			delete skeletonData;
			delete atlas;
			return 1;
		}
		state->setAnimation(0, *animation, true);
		// Update and apply
		state->update(0.016f);
		state->apply(skeleton);
	}

	skeleton.updateWorldTransform(Physics_Update);

	// Use SkeletonSerializer for JSON output
	SkeletonSerializer serializer;

	// Print skeleton data
	printf("=== SKELETON DATA ===\n");
	printf("%s", serializer.serializeSkeletonData(skeletonData).buffer());

	// Print skeleton state
	printf("\n=== SKELETON STATE ===\n");
	printf("%s", serializer.serializeSkeleton(&skeleton).buffer());

	// Print animation state only if animation was loaded
	if (state != nullptr) {
		printf("\n=== ANIMATION STATE ===\n");
		printf("%s", serializer.serializeAnimationState(state).buffer());
	}

	// Full animation sampling: if a single animation is provided, sample skeleton state for every
	// frame across the full non-looping animation duration at 60 FPS.
	if (state != nullptr && animationName2 == nullptr) {
		Animation *animation = skeletonData->findAnimation(animationName);
		if (!animation) {
			fprintf(stderr, "Animation not found: %s\n", animationName);
			delete state;
			delete stateData;
			delete skeletonData;
			delete atlas;
			return 1;
		}

		skeleton.setupPose();
		state->clearTracks();
		state->setAnimation(0, *animation, false);
		state->apply(skeleton);
		skeleton.updateWorldTransform(Physics_Update);

		int frameCount = (int) ceilf(animation->getDuration() * 60.0f);
		for (int i = 0; i <= frameCount; i++) {
			if (i > 0) {
				state->update(1 / 60.0f);
				state->apply(skeleton);
				skeleton.updateWorldTransform(Physics_Update);
			}
			printSkeletonFrameJson(skeleton, i);
		}
	}

	// Transition test: if a second animation is provided, play A for 10 frames, transition to B,
	// then sample skeleton state at frames 5, 10, 15, 20 during the mix.
	if (state != nullptr && animationName2 != nullptr) {
		Animation *animation2 = skeletonData->findAnimation(animationName2);
		if (!animation2) {
			fprintf(stderr, "Animation not found: %s\n", animationName2);
			delete state;
			delete stateData;
			delete skeletonData;
			delete atlas;
			return 1;
		}

		// Reset skeleton and state
		skeleton.setupPose();
		state->clearTracks();
		state->setAnimation(0, *skeletonData->findAnimation(animationName), true);

		// Run 10 frames of animation A
		for (int i = 0; i < 10; i++) {
			state->update(1 / 60.0f);
			state->apply(skeleton);
			skeleton.updateWorldTransform(Physics_Update);
		}

		// Transition to animation B
		state->setAnimation(0, *animation2, true);

		// Run 20 frames through the mix, serializing at frames 5, 10, 15, 20
		for (int i = 1; i <= 20; i++) {
			state->update(1 / 60.0f);
			state->apply(skeleton);
			skeleton.updateWorldTransform(Physics_Update);
			if (i == 5 || i == 10 || i == 15 || i == 20) {
				SkeletonSerializer transSerializer;
				printf("\n=== TRANSITION FRAME %d ===\n", i);
				printf("%s", transSerializer.serializeSkeleton(&skeleton).buffer());
			}
		}
	}

	// Cleanup
	if (state != nullptr) {
		delete state;
	}
	if (stateData != nullptr) {
		delete stateData;
	}
	delete skeletonData;
	delete atlas;

	return 0;
}