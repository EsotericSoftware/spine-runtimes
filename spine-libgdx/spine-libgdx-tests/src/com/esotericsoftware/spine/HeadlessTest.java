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

package com.esotericsoftware.spine;

import com.badlogic.gdx.ApplicationListener;
import com.badlogic.gdx.Gdx;
import com.badlogic.gdx.backends.headless.HeadlessApplication;
import com.badlogic.gdx.backends.headless.HeadlessApplicationConfiguration;
import com.badlogic.gdx.files.FileHandle;
import com.badlogic.gdx.graphics.Texture;
import com.badlogic.gdx.graphics.g2d.TextureAtlas;
import com.badlogic.gdx.math.Vector2;
import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.FloatArray;
import com.badlogic.gdx.utils.ShortArray;

import com.esotericsoftware.spine.attachments.Attachment;
import com.esotericsoftware.spine.attachments.ClippingAttachment;
import com.esotericsoftware.spine.attachments.MeshAttachment;
import com.esotericsoftware.spine.attachments.AttachmentLoader;
import com.esotericsoftware.spine.attachments.AttachmentLoader.AttachmentLoaderBase;
import com.esotericsoftware.spine.attachments.AttachmentLoaderAtlas;
import com.esotericsoftware.spine.attachments.PointAttachment;
import com.esotericsoftware.spine.attachments.RegionAttachment;
import com.esotericsoftware.spine.attachments.ScissorAttachment;
import com.esotericsoftware.spine.attachments.VertexAttachment;
import com.esotericsoftware.spine.utils.JsonWriter;
import com.esotericsoftware.spine.utils.SkeletonClipper;
import com.esotericsoftware.spine.utils.SkeletonSerializer;
import com.esotericsoftware.spine.vector.ShapeAttachment;

public class HeadlessTest implements ApplicationListener {
	private String skeletonPath;

	private static String quote (String value) {
		return value == null ? "null" : "\"" + value.replace("\\", "\\\\").replace("\"", "\\\"") + "\"";
	}

	private static void appendBonePoseJson (StringBuilder sb, BonePose pose) {
		sb.append('{');
		sb.append("\"x\":").append(pose.x).append(',');
		sb.append("\"y\":").append(pose.y).append(',');
		sb.append("\"rotation\":").append(pose.rotation).append(',');
		sb.append("\"scaleX\":").append(pose.scaleX).append(',');
		sb.append("\"scaleY\":").append(pose.scaleY).append(',');
		sb.append("\"shearX\":").append(pose.shearX).append(',');
		sb.append("\"shearY\":").append(pose.shearY).append(',');
		sb.append("\"a\":").append(pose.a).append(',');
		sb.append("\"b\":").append(pose.b).append(',');
		sb.append("\"c\":").append(pose.c).append(',');
		sb.append("\"d\":").append(pose.d).append(',');
		sb.append("\"worldX\":").append(pose.worldX).append(',');
		sb.append("\"worldY\":").append(pose.worldY).append(',');
		sb.append("\"worldRotationX\":").append(pose.getWorldRotationX()).append(',');
		sb.append("\"worldRotationY\":").append(pose.getWorldRotationY()).append(',');
		sb.append("\"worldScaleX\":").append(pose.getWorldScaleX()).append(',');
		sb.append("\"worldScaleY\":").append(pose.getWorldScaleY());
		sb.append('}');
	}

	private static void appendSlotPoseJson (StringBuilder sb, SlotPose pose) {
		sb.append('{');
		sb.append("\"attachment\":").append(quote(pose.attachment == null ? null : pose.attachment.getName())).append(',');
		sb.append("\"sequenceIndex\":").append(pose.sequenceIndex).append(',');
		sb.append("\"color\":{");
		sb.append("\"r\":").append(pose.color.r).append(',');
		sb.append("\"g\":").append(pose.color.g).append(',');
		sb.append("\"b\":").append(pose.color.b).append(',');
		sb.append("\"a\":").append(pose.color.a).append("}");
		sb.append('}');
	}

	private static String serializeSkeletonFrame (Skeleton skeleton, int frame) {
		StringBuilder sb = new StringBuilder();
		sb.append('{');
		sb.append("\"frame\":").append(frame).append(',');
		sb.append("\"time\":").append(skeleton.time).append(',');
		sb.append("\"bones\":[");
		for (int i = 0; i < skeleton.bones.size; i++) {
			if (i > 0) sb.append(',');
			Bone bone = skeleton.bones.get(i);
			sb.append('{');
			sb.append("\"name\":").append(quote(bone.data.name)).append(',');
			sb.append("\"pose\":");
			appendBonePoseJson(sb, bone.pose);
			sb.append(',');
			sb.append("\"appliedPose\":");
			appendBonePoseJson(sb, bone.appliedPose);
			sb.append('}');
		}
		sb.append("],\"slots\":[");
		for (int i = 0; i < skeleton.slots.size; i++) {
			if (i > 0) sb.append(',');
			Slot slot = skeleton.slots.get(i);
			sb.append('{');
			sb.append("\"name\":").append(quote(slot.data.name)).append(',');
			sb.append("\"pose\":");
			appendSlotPoseJson(sb, slot.pose);
			sb.append(',');
			sb.append("\"appliedPose\":");
			appendSlotPoseJson(sb, slot.appliedPose);
			sb.append('}');
		}
		sb.append("]}");
		return sb.toString();
	}

	private String atlasPath;
	private String animationName;
	private String animationName2;
	private boolean loadCheck;
	private boolean compare;
	private String compareVariant;

	public HeadlessTest (String skeletonPath, String atlasPath, String animationName, String animationName2) {
		this(skeletonPath, atlasPath, animationName, animationName2, false);
	}

	public HeadlessTest (String skeletonPath, String atlasPath, String animationName, String animationName2, boolean loadCheck) {
		this(skeletonPath, atlasPath, animationName, animationName2, loadCheck, false);
	}

	public HeadlessTest (String skeletonPath, String atlasPath, String animationName, String animationName2, boolean loadCheck,
		boolean compare) {
		this.skeletonPath = skeletonPath;
		this.atlasPath = atlasPath;
		this.animationName = animationName;
		this.animationName2 = animationName2;
		this.loadCheck = loadCheck;
		this.compare = compare;
	}

	public HeadlessTest (String skeletonPath, String atlasPath, boolean compare, String compareVariant) {
		this(skeletonPath, atlasPath, null, null, false, compare);
		this.compareVariant = compareVariant;
	}

	static class MockTexture extends Texture {
		private int width, height;

		public MockTexture (int width, int height) {
			super();
			this.width = width;
			this.height = height;
		}

		@Override
		public int getWidth () {
			return width;
		}

		@Override
		public int getHeight () {
			return height;
		}

		@Override
		public void bind () {
		}

		@Override
		public void bind (int unit) {
		}

		@Override
		public void dispose () {
		}
	}

	static class HeadlessTextureAtlas extends TextureAtlas {
		public HeadlessTextureAtlas (FileHandle packFile) {
			TextureAtlasData data = new TextureAtlasData(packFile, packFile.parent(), false);

			for (TextureAtlasData.Page page : data.getPages()) {
				page.texture = new MockTexture(1024, 1024);
			}

			for (TextureAtlasData.Region region : data.getRegions()) {
				AtlasRegion atlasRegion = new AtlasRegion(region.page.texture, region.left, region.top,
					region.rotate ? region.height : region.width, region.rotate ? region.width : region.height);
				atlasRegion.index = region.index;
				atlasRegion.name = region.name;
				atlasRegion.offsetX = region.offsetX;
				atlasRegion.offsetY = region.offsetY;
				atlasRegion.originalHeight = region.originalHeight;
				atlasRegion.originalWidth = region.originalWidth;
				atlasRegion.rotate = region.rotate;
				atlasRegion.degrees = region.degrees;
				atlasRegion.names = region.names;
				atlasRegion.values = region.values;
				if (region.flip) atlasRegion.flip(false, true);
				getRegions().add(atlasRegion);
			}
		}
	}

	private static int applyAnimationForLoadCheck (SkeletonData skeletonData, Animation animation, boolean loop) {
		final float delta = 1 / 30f;
		Skeleton skeleton = new Skeleton(skeletonData);
		AnimationState state = new AnimationState(new AnimationStateData(skeletonData));
		state.setAnimation(0, animation, loop);
		state.apply(skeleton);
		skeleton.updateWorldTransform(Physics.update);

		// One fixed step past the duration exercises completion for non-looping and wraparound for looping.
		int updates = (int)Math.ceil(animation.getDuration() / delta) + 1;
		for (int i = 0; i < updates; i++) {
			state.update(delta);
			state.apply(skeleton);
			skeleton.updateWorldTransform(Physics.update);
		}
		return updates + 1; // Includes the initial apply at time zero.
	}

	private static void printCompareSnapshot (StringBuilder out, Skeleton skeleton, AnimationState state, String label) {
		SkeletonSerializer serializer = new SkeletonSerializer();
		out.append("\n=== ").append(label).append(" SKELETON ===\n");
		out.append(serializer.serializeSkeleton(skeleton)).append('\n');
		if (state != null) {
			out.append("\n=== ").append(label).append(" ANIMATION STATE ===\n");
			out.append(serializer.serializeAnimationState(state)).append('\n');
		}
		out.append("\n=== ").append(label).append(" DERIVED ===\n");
		out.append(serializeDerived(skeleton)).append('\n');
		System.out.print(out);
		out.setLength(0);
	}

	private static void writeFloats (JsonWriter json, float[] values, int count) {
		json.writeArrayStart();
		for (int i = 0; i < count; i++)
			json.writeValue(values[i]);
		json.writeArrayEnd();
	}

	/** Values computed from the pose that the serializer doesn't see because they come from methods with parameters: world
	 * vertices of every slot's applied attachment, shape world bounds, scissor rectangles, point transforms, and the skeleton
	 * bounds with and without clipping. */
	private static String serializeDerived (Skeleton skeleton) {
		JsonWriter json = new JsonWriter();
		json.writeObjectStart();
		json.writeName("slots");
		json.writeArrayStart();
		FloatArray scratch = new FloatArray();
		float[] bounds = new float[4];
		for (Slot slot : skeleton.getSlots()) {
			Attachment attachment = slot.getAppliedPose().getAttachment();
			json.writeObjectStart();
			json.writeName("slot");
			json.writeValue(slot.getData().getName());
			json.writeName("attachment");
			json.writeValue(attachment == null ? null : attachment.getName());
			writeBlendMode(json, slot.getAppliedPose().getBlendMode());
			if (attachment instanceof VertexAttachment vertexAttachment) {
				int length = vertexAttachment.getWorldVerticesLength();
				float[] vertices = new float[length];
				vertexAttachment.computeWorldVertices(skeleton, slot, 0, length, vertices, 0);
				json.writeName("vertices");
				writeFloats(json, vertices, length);
				if (attachment instanceof ShapeAttachment shape) {
					json.writeName("worldBounds");
					if (shape.getWorldBounds(skeleton, slot, bounds, scratch))
						writeFloats(json, bounds, 4);
					else
						json.writeNull();
				}
			} else if (attachment instanceof RegionAttachment region) {
				float[] vertices = new float[8];
				region.computeWorldVertices(slot, region.getOffsets(slot.getAppliedPose()), vertices, 0);
				json.writeName("vertices");
				writeFloats(json, vertices, 8);
			} else if (attachment instanceof ScissorAttachment scissor) {
				scissor.computeWorldRectangle(skeleton, slot, bounds, 0);
				json.writeName("rectangle");
				writeFloats(json, bounds, 4);
			} else if (attachment instanceof PointAttachment point) {
				BonePose bone = slot.getBone().getAppliedPose();
				Vector2 position = point.computeWorldPosition(bone, new Vector2());
				json.writeName("point");
				writeFloats(json, new float[] {position.x, position.y, point.computeWorldRotation(bone)}, 3);
			}
			json.writeObjectEnd();
		}
		json.writeArrayEnd();
		json.writeName("groups");
		json.writeArrayStart();
		for (Group group : skeleton.getGroups()) {
			json.writeObjectStart();
			json.writeName("group");
			json.writeValue(group.getData().getName());
			writeBlendMode(json, group.getAppliedPose().getBlendMode());
			json.writeObjectEnd();
		}
		json.writeArrayEnd();
		Vector2 offset = new Vector2(), size = new Vector2();
		skeleton.getBounds(offset, size, scratch);
		json.writeName("bounds");
		writeFloats(json, new float[] {offset.x, offset.y, size.x, size.y}, 4);
		skeleton.getBounds(offset, size, scratch, new SkeletonClipper());
		json.writeName("clippedBounds");
		writeFloats(json, new float[] {offset.x, offset.y, size.x, size.y}, 4);
		writeClipping(json, skeleton);
		json.writeObjectEnd();
		json.close();
		return json.getString();
	}

	static private final float[] quadUVs = {1, 1, 0, 1, 0, 0, 1, 0};

	/** The applied blend mode's classification, which the serializer can't see. */
	private static void writeBlendMode (JsonWriter json, BlendMode mode) {
		json.writeName("blendMode");
		json.writeArrayStart();
		json.writeValue(mode.isSpecial());
		json.writeValue(mode.hasAmount());
		json.writeValue(mode.isSimple());
		json.writeArrayEnd();
	}

	private static void writeShorts (JsonWriter json, short[] values, int count) {
		json.writeArrayStart();
		for (int i = 0; i < count; i++)
			json.writeValue(values[i] & 0xffff);
		json.writeArrayEnd();
	}

	/** Clips every region and mesh like a renderer does, in draw order: visibility, maxClippedVertices, the positions only
	 * clipTriangles and the UV overload renderers use. Regions use fixed UVs, meshes their region UVs. */
	private static void writeClipping (JsonWriter json, Skeleton skeleton) {
		SkeletonClipper clipper = new SkeletonClipper();
		FloatArray clippedVertices = new FloatArray(), clippedUvs = new FloatArray();
		ShortArray clippedTriangles = new ShortArray();
		json.writeName("clipping");
		json.writeArrayStart();
		for (Slot slot : skeleton.getDrawOrder().getAppliedPose()) {
			Attachment attachment = slot.getAppliedPose().getAttachment();
			if (!slot.getBone().isActive() || attachment == null) {
				clipper.clipEnd(slot);
				continue;
			}
			if (attachment instanceof ClippingAttachment clip) {
				clipper.clipStart(skeleton, slot, clip);
				continue;
			}
			float[] vertices, uvs;
			short[] triangles;
			if (attachment instanceof RegionAttachment region) {
				vertices = new float[8];
				region.computeWorldVertices(slot, region.getOffsets(slot.getAppliedPose()), vertices, 0);
				uvs = quadUVs;
				triangles = RegionAttachment.QUAD_TRIANGLES;
			} else if (attachment instanceof MeshAttachment mesh) {
				vertices = new float[mesh.getWorldVerticesLength()];
				mesh.computeWorldVertices(skeleton, slot, 0, vertices.length, vertices, 0);
				uvs = mesh.getRegionUVs();
				triangles = mesh.getTriangles();
			} else {
				clipper.clipEnd(slot);
				continue;
			}
			if (clipper.isClipping()) {
				json.writeObjectStart();
				json.writeName("slot");
				json.writeValue(slot.getData().getName());
				json.writeName("visibility");
				json.writeValue(clipper.visibility(vertices, 0, vertices.length >> 1).name());
				json.writeName("maxClippedVertices");
				json.writeValue(clipper.maxClippedVertices());
				json.writeName("clipped");
				json.writeValue(clipper.clipTriangles(vertices, triangles, triangles.length));
				json.writeName("vertices");
				writeFloats(json, clipper.getClippedVertices().items, clipper.getClippedVertices().size);
				json.writeName("triangles");
				writeShorts(json, clipper.getClippedTriangles().items, clipper.getClippedTriangles().size);
				clippedVertices.clear();
				clippedUvs.clear();
				clippedTriangles.clear();
				json.writeName("clippedUVs");
				json.writeValue(clipper.clipTriangles(vertices, 0, triangles, 0, triangles.length, uvs, 0, clippedVertices,
					clippedUvs, clippedTriangles));
				json.writeName("uvVertices");
				writeFloats(json, clippedVertices.items, clippedVertices.size);
				json.writeName("uvs");
				writeFloats(json, clippedUvs.items, clippedUvs.size);
				json.writeName("uvTriangles");
				writeShorts(json, clippedTriangles.items, clippedTriangles.size);
				json.writeObjectEnd();
			}
			clipper.clipEnd(slot);
		}
		clipper.clipEnd();
		json.writeArrayEnd();
	}

	/** The "scaled" compare variant: loader scale 0.5 (see create()), skeleton scale -1.5, 0.75, every skin, looping playback, a
	 * reversed mix and a delayed alpha 0.6 animation on track 1, and copies made with the Skeleton copy constructor. */
	private static void compareScaledSnapshots (SkeletonData skeletonData) {
		final float delta = 1 / 30f;
		StringBuilder out = new StringBuilder();

		Skeleton skeleton = new Skeleton(skeletonData);
		skeleton.setScale(-1.5f, 0.75f);
		skeleton.updateWorldTransform(Physics.update);
		printCompareSnapshot(out, skeleton, null, "SETUP");
		Array<Skin> skins = skeletonData.getSkins();
		for (int i = 0, n = skins.size; i < n; i++) {
			skeleton.setSkin(skins.get(i));
			skeleton.setupPose();
			skeleton.updateWorldTransform(Physics.update);
			printCompareSnapshot(out, skeleton, null, "SKIN " + i);
			printCompareSnapshot(out, new Skeleton(skeleton), null, "SKIN " + i + " COPY");
		}

		Array<Animation> animations = skeletonData.getAnimations();
		for (int i = 0, n = animations.size; i < n; i++) {
			Animation animation = animations.get(i);
			skeleton = new Skeleton(skeletonData);
			skeleton.setScale(-1.5f, 0.75f);
			AnimationStateData stateData = new AnimationStateData(skeletonData);
			stateData.setDefaultMix(0.25f);
			AnimationState state = new AnimationState(stateData);
			state.setAnimation(0, animation, true);
			state.apply(skeleton);
			skeleton.updateWorldTransform(Physics.update);
			printCompareSnapshot(out, skeleton, state, "ANIMATION " + i + " START");

			int steps = (int)Math.ceil(animation.getDuration() * 1.5f / delta) + 1, middle = Math.max(1, steps / 2);
			for (int step = 1; step <= steps; step++) {
				state.update(delta);
				skeleton.update(delta);
				state.apply(skeleton);
				skeleton.updateWorldTransform(Physics.update);
				if (step == middle) printCompareSnapshot(out, skeleton, state, "ANIMATION " + i + " MIDDLE");
			}
			printCompareSnapshot(out, skeleton, state, "ANIMATION " + i + " END");
			printCompareSnapshot(out, new Skeleton(skeleton), null, "ANIMATION " + i + " COPY");

			state.setAnimation(0, animations.get((i + 1) % n), false).setReverse(true);
			state.addAnimation(1, animations.get((i + 2) % n), true, 0.1f).setAlpha(0.6f);
			for (int step = 0; step < 6; step++) {
				state.update(delta);
				skeleton.update(delta);
				state.apply(skeleton);
				skeleton.updateWorldTransform(Physics.update);
			}
			printCompareSnapshot(out, skeleton, state, "ANIMATION " + i + " MIX");
		}
		System.out.flush();
	}

	/** Snapshots for the Java vs. other runtime comparison (tests/compare-all.sh). Must match the other runtimes' HeadlessTest
	 * exactly: for every animation, a fresh skeleton and state play the animation non-looping at 30 FPS (skeleton time advanced
	 * for physics). Snapshots are taken at the start, middle and one step past the end. Then the next animation is set on track 0
	 * (0.2s default mix) and the one after looping on track 1 with alpha 0.5; after 3 more steps a mix snapshot is taken. */
	private static void compareSnapshots (SkeletonData skeletonData) {
		final float delta = 1 / 30f;
		StringBuilder out = new StringBuilder();

		Skeleton skeleton = new Skeleton(skeletonData);
		skeleton.updateWorldTransform(Physics.update);
		printCompareSnapshot(out, skeleton, null, "SETUP");

		Array<Animation> animations = skeletonData.getAnimations();
		for (int i = 0, n = animations.size; i < n; i++) {
			Animation animation = animations.get(i);
			skeleton = new Skeleton(skeletonData);
			AnimationStateData stateData = new AnimationStateData(skeletonData);
			stateData.setDefaultMix(0.2f);
			AnimationState state = new AnimationState(stateData);
			state.setAnimation(0, animation, false);
			state.apply(skeleton);
			skeleton.updateWorldTransform(Physics.update);
			printCompareSnapshot(out, skeleton, state, "ANIMATION " + i + " START");

			int steps = (int)Math.ceil(animation.getDuration() / delta) + 1, middle = Math.max(1, steps / 2);
			for (int step = 1; step <= steps; step++) {
				state.update(delta);
				skeleton.update(delta);
				state.apply(skeleton);
				skeleton.updateWorldTransform(Physics.update);
				if (step == middle) printCompareSnapshot(out, skeleton, state, "ANIMATION " + i + " MIDDLE");
			}
			printCompareSnapshot(out, skeleton, state, "ANIMATION " + i + " END");

			state.setAnimation(0, animations.get((i + 1) % n), true);
			state.setAnimation(1, animations.get((i + 2) % n), true).setAlpha(0.5f);
			for (int step = 0; step < 3; step++) {
				state.update(delta);
				skeleton.update(delta);
				state.apply(skeleton);
				skeleton.updateWorldTransform(Physics.update);
			}
			printCompareSnapshot(out, skeleton, state, "ANIMATION " + i + " MIX");
		}
		System.out.flush();
	}

	@Override
	public void create () {
		try {
			AttachmentLoader attachmentLoader;
			if (atlasPath.equals("-")) {
				// Some examples intentionally export loose images and no atlas. Attachments are still needed for animation testing.
				attachmentLoader = new AttachmentLoaderBase();
			} else {
				// Load atlas without textures.
				FileHandle atlasFile = Gdx.files.absolute(atlasPath);
				attachmentLoader = new AttachmentLoaderAtlas(new HeadlessTextureAtlas(atlasFile));
			}

			// Load skeleton data.
			FileHandle skeletonFile = Gdx.files.absolute(skeletonPath);
			SkeletonData skeletonData;

			boolean scaled = "scaled".equals(compareVariant);
			if (compare) JsonWriter.rawFloats = true;
			if (skeletonPath.endsWith(".json")) {
				SkeletonJson json = new SkeletonJson(attachmentLoader);
				if (scaled) json.setScale(0.5f);
				skeletonData = json.readSkeletonData(skeletonFile);
			} else {
				SkeletonBinary binary = new SkeletonBinary(attachmentLoader);
				if (scaled) binary.setScale(0.5f);
				skeletonData = binary.readSkeletonData(skeletonFile);
			}

			// Create serializer
			SkeletonSerializer serializer = new SkeletonSerializer();

			// Print skeleton data as JSON
			System.out.println("=== SKELETON DATA ===");
			System.out.println(serializer.serializeSkeletonData(skeletonData));

			if (compare) {
				if (scaled)
					compareScaledSnapshots(skeletonData);
				else
					compareSnapshots(skeletonData);
				Gdx.app.exit();
				return;
			}

			if (loadCheck) {
				int animationsApplied = 0, animationSteps = 0;
				for (Animation animation : skeletonData.getAnimations()) {
					animationSteps += applyAnimationForLoadCheck(skeletonData, animation, false);
					animationSteps += applyAnimationForLoadCheck(skeletonData, animation, true);
					animationsApplied++;
				}
				System.out.println("\n=== LOAD CHECK ===");
				System.out.println("{\"animationsApplied\":" + animationsApplied + ",\"animationSteps\":" + animationSteps + "}");
				Gdx.app.exit();
				return;
			}

			// Create skeleton instance
			Skeleton skeleton = new Skeleton(skeletonData);

			// Set animation if provided
			AnimationState state = null;
			if (animationName != null) {
				// Create animation state only when needed
				AnimationStateData stateData = new AnimationStateData(skeletonData);
				state = new AnimationState(stateData);

				// Find and set animation
				Animation animation = skeletonData.findAnimation(animationName);
				if (animation == null) {
					System.err.println("Animation not found: " + animationName);
					System.exit(1);
				}
				state.setAnimation(0, animation, true);
				// Update and apply
				state.update(0.016f);
				state.apply(skeleton);
			}

			skeleton.updateWorldTransform(Physics.update);

			// Print skeleton state as JSON
			System.out.println("\n=== SKELETON STATE ===");
			System.out.println(serializer.serializeSkeleton(skeleton));

			// Print animation state as JSON only if animation was loaded
			if (state != null) {
				System.out.println("\n=== ANIMATION STATE ===");
				System.out.println(serializer.serializeAnimationState(state));
			}

			// Full animation sampling: if a single animation is provided, sample skeleton state for every
			// frame across the full non-looping animation duration at 60 FPS.
			if (state != null && animationName2 == null) {
				Animation animation = skeletonData.findAnimation(animationName);
				if (animation == null) {
					System.err.println("Animation not found: " + animationName);
					System.exit(1);
				}

				skeleton.setupPose();
				state.clearTracks();
				state.setAnimation(0, animation, false);
				state.apply(skeleton);
				skeleton.updateWorldTransform(Physics.update);

				int frameCount = (int)Math.ceil(animation.getDuration() * 60f);
				for (int i = 0; i <= frameCount; i++) {
					if (i > 0) {
						state.update(1 / 60f);
						state.apply(skeleton);
						skeleton.updateWorldTransform(Physics.update);
					}
					System.out.println("\n=== ANIMATION FRAME " + i + " ===");
					System.out.println(serializeSkeletonFrame(skeleton, i));
				}
			}

			// Transition test: if a second animation is provided, play A for 10 frames, transition to B,
			// then sample skeleton state at frames 5, 10, 15, 20 during the mix.
			if (state != null && animationName2 != null) {
				Animation animation2 = skeletonData.findAnimation(animationName2);
				if (animation2 == null) {
					System.err.println("Animation not found: " + animationName2);
					System.exit(1);
				}

				// Reset skeleton and state
				skeleton.setupPose();
				state.clearTracks();
				state.setAnimation(0, skeletonData.findAnimation(animationName), true);

				// Run 10 frames of animation A
				for (int i = 0; i < 10; i++) {
					state.update(1 / 60f);
					state.apply(skeleton);
					skeleton.updateWorldTransform(Physics.update);
				}

				// Transition to animation B
				state.setAnimation(0, animation2, true);

				// Run 20 frames through the mix, serializing at frames 5, 10, 15, 20
				for (int i = 1; i <= 20; i++) {
					state.update(1 / 60f);
					state.apply(skeleton);
					skeleton.updateWorldTransform(Physics.update);
					if (i == 5 || i == 10 || i == 15 || i == 20) {
						serializer = new SkeletonSerializer();
						System.out.println("\n=== TRANSITION FRAME " + i + " ===");
						System.out.println(serializer.serializeSkeleton(skeleton));
					}
				}
			}

		} catch (Exception e) {
			e.printStackTrace();
			System.exit(1);
		}

		// Exit after processing
		Gdx.app.exit();
	}

	@Override
	public void resize (int width, int height) {
	}

	@Override
	public void render () {
	}

	@Override
	public void pause () {
	}

	@Override
	public void resume () {
	}

	@Override
	public void dispose () {
	}

	public static void main (String[] args) {
		boolean loadCheck = args.length > 0 && args[0].equals("--load-check");
		boolean compare = args.length > 0 && args[0].equals("--compare");
		int offset = loadCheck || compare ? 1 : 0;
		if (args.length < offset + 2) {
			System.err.println(
				"Usage: HeadlessTest [--load-check|--compare] <skeleton-path> <atlas-path|-> [animation-name] [animation-name-2|default|scaled]");
			System.exit(1);
		}

		HeadlessApplicationConfiguration config = new HeadlessApplicationConfiguration();
		config.updatesPerSecond = 60;
		if (compare) {
			// --compare <skeleton> <atlas> [default|scaled]
			new HeadlessApplication(new HeadlessTest(args[1], args[2], true, args.length > 3 ? args[3] : "default"), config);
			return;
		}
		String animationName = offset == 0 && args.length >= offset + 3 ? args[offset + 2] : null;
		String animationName2 = offset == 0 && args.length >= offset + 4 ? args[offset + 3] : null;
		new HeadlessApplication(new HeadlessTest(args[offset], args[offset + 1], animationName, animationName2, loadCheck, compare),
			config);
	}
}
