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

import com.esotericsoftware.spine.utils.SkeletonSerializer;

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

	public HeadlessTest (String skeletonPath, String atlasPath, String animationName, String animationName2) {
		this.skeletonPath = skeletonPath;
		this.atlasPath = atlasPath;
		this.animationName = animationName;
		this.animationName2 = animationName2;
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

	@Override
	public void create () {
		try {
			// Load atlas without textures
			FileHandle atlasFile = Gdx.files.absolute(atlasPath);
			TextureAtlas atlas = new HeadlessTextureAtlas(atlasFile);

			// Load skeleton data
			FileHandle skeletonFile = Gdx.files.absolute(skeletonPath);
			SkeletonData skeletonData;

			if (skeletonPath.endsWith(".json")) {
				SkeletonJson json = new SkeletonJson(atlas);
				skeletonData = json.readSkeletonData(skeletonFile);
			} else {
				SkeletonBinary binary = new SkeletonBinary(atlas);
				skeletonData = binary.readSkeletonData(skeletonFile);
			}

			// Create serializer
			SkeletonSerializer serializer = new SkeletonSerializer();

			// Print skeleton data as JSON
			System.out.println("=== SKELETON DATA ===");
			System.out.println(serializer.serializeSkeletonData(skeletonData));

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
		if (args.length < 2) {
			System.err.println("Usage: HeadlessTest <skeleton-path> <atlas-path> [animation-name]");
			System.exit(1);
		}

		HeadlessApplicationConfiguration config = new HeadlessApplicationConfiguration();
		config.updatesPerSecond = 60;
		String animationName = args.length >= 3 ? args[2] : null;
		String animationName2 = args.length >= 4 ? args[3] : null;
		new HeadlessApplication(new HeadlessTest(args[0], args[1], animationName, animationName2), config);
	}
}
