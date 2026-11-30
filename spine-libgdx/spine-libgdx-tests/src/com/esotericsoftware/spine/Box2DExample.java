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

import com.badlogic.gdx.ApplicationAdapter;
import com.badlogic.gdx.Gdx;
import com.badlogic.gdx.backends.lwjgl3.Lwjgl3Application;
import com.badlogic.gdx.backends.lwjgl3.Lwjgl3ApplicationConfiguration;
import com.badlogic.gdx.graphics.OrthographicCamera;
import com.badlogic.gdx.graphics.g2d.TextureAtlas;
import com.badlogic.gdx.graphics.glutils.ShapeRenderer;
import com.badlogic.gdx.math.MathUtils;
import com.badlogic.gdx.math.Matrix4;
import com.badlogic.gdx.math.Vector2;
import com.badlogic.gdx.physics.box2d.Body;
import com.badlogic.gdx.physics.box2d.BodyDef;
import com.badlogic.gdx.physics.box2d.BodyDef.BodyType;
import com.badlogic.gdx.physics.box2d.Box2DDebugRenderer;
import com.badlogic.gdx.physics.box2d.FixtureDef;
import com.badlogic.gdx.physics.box2d.PolygonShape;
import com.badlogic.gdx.physics.box2d.World;
import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.ScreenUtils;

import com.esotericsoftware.spine.Animation.MixFrom;
import com.esotericsoftware.spine.attachments.AttachmentLoaderAtlas;
import com.esotericsoftware.spine.attachments.RegionAttachment;
import com.esotericsoftware.spine.attachments.Sequence;
import com.esotericsoftware.spine.gdx.SkeletonRenderer;
import com.esotericsoftware.spine.gdx.SpineBatch;

/** Demonstrates positioning physics bodies for a skeleton. */
public class Box2DExample extends ApplicationAdapter {
	SpineBatch batch;
	ShapeRenderer renderer;
	SkeletonRenderer skeletonRenderer;

	TextureAtlas atlas;
	Skeleton skeleton;
	Animation animation;
	float time;
	Array<Event> events = new Array();

	OrthographicCamera camera;
	Box2DDebugRenderer box2dRenderer;
	World world;
	Body groundBody;
	Matrix4 transform = new Matrix4();
	Vector2 vector = new Vector2();

	public void create () {
		batch = new SpineBatch();
		renderer = new ShapeRenderer();
		skeletonRenderer = new SkeletonRenderer();

		atlas = new TextureAtlas(Gdx.files.internal("spineboy/spineboy-pma.atlas"));

		// This loader creates Box2dAttachments instead of RegionAttachments for an easy way to keep track of the Box2D body for
		// each attachment.
		AttachmentLoaderAtlas atlasLoader = new AttachmentLoaderAtlas(atlas) {
			public RegionAttachment newRegionAttachment (Skin skin, String placeholder, String name, String path,
				Sequence sequence) {
				findSequenceRegions(name, path, sequence);
				return new Box2dAttachment(name, sequence);
			}
		};
		SkeletonJson json = new SkeletonJson(atlasLoader);
		json.setScale(0.6f * 0.05f);
		SkeletonData skeletonData = json.readSkeletonData(Gdx.files.internal("spineboy/spineboy-ess.json"));
		animation = skeletonData.findAnimation("walk");

		skeleton = new Skeleton(skeletonData);
		skeleton.x = -32;
		skeleton.y = 1;
		skeleton.updateWorldTransform(Physics.update);

		// See Box2DTest in libgdx for more detailed information about Box2D setup.
		camera = new OrthographicCamera(48, 32);
		camera.position.set(0, 16, 0);
		box2dRenderer = new Box2DDebugRenderer();
		createWorld();

		// Create a body for each attachment. Note it is probably better to create just a few bodies rather than one for each
		// region attachment, but this is just an example.
		for (Slot slot : skeleton.getSlots()) {
			if (!(slot.getPose().getAttachment() instanceof Box2dAttachment)) continue;
			Box2dAttachment attachment = (Box2dAttachment)slot.getPose().getAttachment();

			PolygonShape boxPoly = new PolygonShape();
			boxPoly.setAsBox(attachment.getWidth() / 2 * attachment.getScaleX(), attachment.getHeight() / 2 * attachment.getScaleY(),
				vector.set(attachment.getX(), attachment.getY()), attachment.getRotation() * MathUtils.degRad);

			BodyDef boxBodyDef = new BodyDef();
			boxBodyDef.type = BodyType.StaticBody;
			attachment.body = world.createBody(boxBodyDef);
			attachment.body.createFixture(boxPoly, 1);

			boxPoly.dispose();
		}
	}

	public void render () {
		float delta = Gdx.graphics.getDeltaTime();
		float remaining = delta;
		while (remaining > 0) {
			float d = Math.min(0.016f, remaining);
			world.step(d, 8, 3);
			time += d;
			remaining -= d;
		}

		camera.update();

		ScreenUtils.clear(0, 0, 0, 0);
		batch.setProjectionMatrix(camera.projection);
		batch.setTransformMatrix(camera.view);
		batch.begin();

		animation.apply(skeleton, time, time, true, events, 1, MixFrom.setup, false, false, false);
		skeleton.x += 8 * delta;
		skeleton.update(delta);
		skeleton.updateWorldTransform(Physics.update);
		skeletonRenderer.record(skeleton);
		skeletonRenderer.draw(batch);

		batch.end();

		// Position the physics body for each attachment.
		for (Slot slot : skeleton.getSlots()) {
			if (!(slot.getAppliedPose().getAttachment() instanceof Box2dAttachment)) continue;
			Box2dAttachment attachment = (Box2dAttachment)slot.getAppliedPose().getAttachment();
			if (attachment.body == null) continue;
			BonePose bone = slot.getBone().getAppliedPose();
			float x = bone.getWorldX();
			float y = bone.getWorldY();
			float rotation = bone.getWorldRotationX();
			attachment.body.setTransform(x, y, rotation * MathUtils.degRad);
		}

		box2dRenderer.render(world, camera.combined);
	}

	public void resize (int width, int height) {
		batch.setProjectionMatrix(camera.projection);
		renderer.setProjectionMatrix(camera.projection);
	}

	private void createWorld () {
		world = new World(new Vector2(0, -10), true);

		float[] vertices = {-0.07421887f, -0.16276085f, -0.12109375f, -0.22786504f, -0.157552f, -0.7122401f, 0.04296875f,
			-0.7122401f, 0.110677004f, -0.6419276f, 0.13151026f, -0.49869835f, 0.08984375f, -0.3190109f};

		PolygonShape shape = new PolygonShape();
		shape.set(vertices);

		// Next we create a static ground platform. This platform is not moveable and will not react to any outside influences. It
		// will however influence other bodies. First we create a PolygonShape that holds the form of the platform. It will be
		// 100 meters wide and 2 meters high, centered around the origin.
		PolygonShape groundPoly = new PolygonShape();
		groundPoly.setAsBox(50, 1);

		// Next we create the body for the ground platform. It's simply a static body.
		BodyDef groundBodyDef = new BodyDef();
		groundBodyDef.type = BodyType.StaticBody;
		groundBody = world.createBody(groundBodyDef);

		// Finally we add a fixture to the body using the polygon defined above. Note that we have to dispose PolygonShapes and
		// CircleShapes once they are no longer used. This is the only time you have to care explicitely for memomry managment.
		FixtureDef fixtureDef = new FixtureDef();
		fixtureDef.shape = groundPoly;
		fixtureDef.filter.groupIndex = 0;
		groundBody.createFixture(fixtureDef);
		groundPoly.dispose();

		PolygonShape boxPoly = new PolygonShape();
		boxPoly.setAsBox(1, 1);

		// Next we create the 50 box bodies using the PolygonShape we just defined. This process is similar to the one we used for
		// the ground body. Note that we reuse the polygon for each body fixture.
		for (int i = 0; i < 45; i++) {
			// Create the BodyDef, set a random position above the ground and create a new body.
			BodyDef boxBodyDef = new BodyDef();
			boxBodyDef.type = BodyType.DynamicBody;
			boxBodyDef.position.x = -24 + (float)(Math.random() * 48);
			boxBodyDef.position.y = 10 + (float)(Math.random() * 100);
			Body boxBody = world.createBody(boxBodyDef);

			boxBody.createFixture(boxPoly, 1);
		}

		// We are done, all that's left is disposing the boxPoly.
		boxPoly.dispose();
	}

	public void dispose () {
		atlas.dispose();
		skeletonRenderer.dispose();
		batch.dispose();
	}

	static class Box2dAttachment extends RegionAttachment {
		Body body;

		public Box2dAttachment (String name, Sequence sequence) {
			super(name, sequence);
		}
	}

	static public void main (String[] args) throws Exception {
		Lwjgl3ApplicationConfiguration config = new Lwjgl3ApplicationConfiguration();
		config.setTitle("Box2D - Spine");
		config.setWindowedMode(800, 600);
		new Lwjgl3Application(new Box2DExample(), config);
	}
}
