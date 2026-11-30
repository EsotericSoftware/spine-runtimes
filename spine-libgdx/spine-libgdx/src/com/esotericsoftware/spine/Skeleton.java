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

import static com.esotericsoftware.spine.utils.SpineUtils.*;

import com.badlogic.gdx.graphics.Color;
import com.badlogic.gdx.math.Vector2;
import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.FloatArray;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.attachments.Attachment;
import com.esotericsoftware.spine.attachments.ClippingAttachment;
import com.esotericsoftware.spine.attachments.MeshAttachment;
import com.esotericsoftware.spine.attachments.RegionAttachment;
import com.esotericsoftware.spine.utils.SkeletonClipper;
import com.esotericsoftware.spine.vector.ShapeAttachment;

/** Stores bones and slots to be posed by animations and application code. Multiple skeleton instances can share the same
 * {@link SkeletonData}, including animations, attachments, and skins.
 * <p>
 * After posing, call {@link #updateWorldTransform(Physics)} to apply constraints and compute world transforms for rendering.
 * <p>
 * See <a href="https://esotericsoftware.com/spine-runtime-architecture#Instance-objects">Instance objects</a> in the Spine
 * Runtimes Guide. */
public class Skeleton {
	final SkeletonData data;
	final Array<Bone> bones;
	final Array<Group> groups;
	final Array<Slot> slots;
	final DrawOrder drawOrder;
	final Array<Constraint> constraints;
	final Array<PhysicsConstraint> physics;
	final Array<Bone> activeBones = new Array(true, 16, Bone[]::new);
	final Array<Constraint> activeConstraints = new Array(true, 8, Constraint[]::new);
	final Array<Posed> constrained = new Array(Posed[]::new);
	@Null Skin skin;
	final Color color;
	float x, y, scaleX = 1, scaleY = 1, time, windX = 1, windY = 0, gravityX = 0, gravityY = 1;
	private final float[] shapeBounds = new float[4]; // getBounds scratch, temp skins shapes.
	int update = 1; // Never 0, which BonePose stamps use for a stale world and valid local transform.
	boolean applying, activeChanged, skinChanged;
	@Null Skin newSkin;

	public Skeleton (SkeletonData data) {
		if (data == null) throw new IllegalArgumentException("data cannot be null.");
		this.data = data;

		bones = new Array(true, data.bones.size, Bone[]::new);
		Bone[] bones = this.bones.items;
		BoneData[] dataBones = data.bones.items;
		for (int i = 0, n = data.bones.size; i < n; i++) {
			BoneData boneData = dataBones[i];
			Bone bone;
			if (boneData.parent == null)
				bone = new Bone(boneData, null);
			else {
				Bone parent = bones[boneData.parent.index];
				bone = new Bone(boneData, parent);
				parent.children.add(bone);
			}
			this.bones.add(bone);
		}

		groups = new Array(true, data.groups.size, Group[]::new);
		GroupData[] dataGroups = data.groups.items;
		for (int i = 0, n = data.groups.size; i < n; i++)
			groups.add(new Group(dataGroups[i]));

		slots = new Array(true, data.slots.size, Slot[]::new);
		SlotData[] dataSlots = data.slots.items;
		for (int i = 0, n = data.slots.size; i < n; i++)
			slots.add(new Slot(dataSlots[i], this));
		drawOrder = new DrawOrder(slots);

		physics = new Array(true, 8, PhysicsConstraint[]::new);
		constraints = new Array(true, data.constraints.size, Constraint[]::new);
		ConstraintData[] dataConstraints = data.constraints.items;
		for (int i = 0, n = data.constraints.size; i < n; i++) {
			Constraint constraint = dataConstraints[i].create(this);
			if (constraint instanceof PhysicsConstraint physicsConstraint) physics.add(physicsConstraint);
			constraints.add(constraint);
		}
		physics.shrink();

		color = new Color(1, 1, 1, 1);

		updateActive();
	}

	/** Copy constructor. */
	public Skeleton (Skeleton skeleton) {
		if (skeleton == null) throw new IllegalArgumentException("skeleton cannot be null.");
		data = skeleton.data;

		bones = new Array(true, skeleton.bones.size, Bone[]::new);
		Bone[] copyBones = skeleton.bones.items;
		for (int i = 0, n = skeleton.bones.size; i < n; i++) {
			Bone bone = copyBones[i];
			Bone newBone;
			if (bone.parent == null)
				newBone = new Bone(bone, null);
			else {
				Bone parent = bones.items[bone.parent.data.index];
				newBone = new Bone(bone, parent);
				parent.children.add(newBone);
			}
			bones.add(newBone);
		}

		groups = new Array(true, skeleton.groups.size, Group[]::new);
		Group[] copyGroups = skeleton.groups.items;
		for (int i = 0, n = skeleton.groups.size; i < n; i++)
			groups.add(new Group(copyGroups[i]));

		slots = new Array(true, skeleton.slots.size, Slot[]::new);
		Slot[] copySlots = skeleton.slots.items;
		for (int i = 0, n = skeleton.slots.size; i < n; i++) {
			Slot slot = copySlots[i];
			slots.add(new Slot(slot, bones.items[slot.bone.data.index], this));
		}

		drawOrder = new DrawOrder(slots);
		drawOrder.pose.clear();
		Slot[] order = skeleton.drawOrder.pose.items;
		for (int i = 0, n = skeleton.drawOrder.pose.size; i < n; i++)
			drawOrder.pose.add(slots.items[order[i].data.index]);

		physics = new Array(true, skeleton.physics.size, PhysicsConstraint[]::new);
		constraints = new Array(true, skeleton.constraints.size, Constraint[]::new);
		Constraint[] copyConstraints = skeleton.constraints.items;
		for (int i = 0, n = skeleton.constraints.size; i < n; i++) {
			Constraint constraint = copyConstraints[i].copy(this);
			if (constraint instanceof PhysicsConstraint physicsConstraint) physics.add(physicsConstraint);
			constraints.add(constraint);
		}

		skin = skeleton.skin;
		skinChanged = skeleton.skinChanged;
		newSkin = skeleton.newSkin;
		color = new Color(skeleton.color);
		x = skeleton.x;
		y = skeleton.y;
		scaleX = skeleton.scaleX;
		scaleY = skeleton.scaleY;
		time = skeleton.time;
		windX = skeleton.windX;
		windY = skeleton.windY;
		gravityX = skeleton.gravityX;
		gravityY = skeleton.gravityY;

		updateActive();
	}

	/** Determines which bones and constraints are active. Must be called if the {@link #skin} is modified or if bones or
	 * constraints are added or removed. When called while constraints are applied, eg by a constraint, it takes effect at the
	 * start of the next {@link #updateWorldTransform(Physics)}. */
	public void updateActive () {
		if (applying) {
			activeChanged = true;
			return;
		}
		activeChanged = false;

		Bone[] bones = this.bones.items;
		int boneCount = this.bones.size;
		for (int i = 0; i < boneCount; i++) {
			Bone bone = bones[i];
			bone.active = !bone.data.skinRequired;
		}
		if (skin != null) {
			BoneData[] skinBones = skin.bones.items;
			for (int i = 0, n = skin.bones.size; i < n; i++) {
				var bone = bones[skinBones[i].index];
				do {
					bone.active = true;
					bone = bone.parent;
				} while (bone != null);
			}
		}
		activeBones.clear();
		for (int i = 0; i < boneCount; i++)
			if (bones[i].active) activeBones.add(bones[i]);

		activeConstraints.clear();
		Constraint[] constraints = this.constraints.items;
		for (int i = 0, n = this.constraints.size; i < n; i++) {
			Constraint<?, ?, ?> constraint = constraints[i];
			constraint.active = constraint.isSourceActive()
				&& (!constraint.data.skinRequired || (skin != null && skin.constraints.contains(constraint.data, true)));
			if (constraint.active) activeConstraints.add(constraint);
		}
	}

	/** Updates the world transform for each bone and applies all constraints.
	 * <p>
	 * See <a href="https://esotericsoftware.com/spine-runtime-skeletons#World-transforms">World transforms</a> in the Spine
	 * Runtimes Guide. */
	public void updateWorldTransform (Physics physics) {
		int update = ++this.update;
		if (update == 0) this.update = update = 1;

		if (skinChanged) setSkin(newSkin); // Requested while constraints were applied.
		if (activeChanged) updateActive();

		Posed[] constrained = this.constrained.items;
		for (int i = 0, n = this.constrained.size; i < n; i++)
			constrained[i].unconstrained();
		this.constrained.clear();
		drawOrder.unconstrained();

		applying = true;
		try {
			Constraint[] constraints = activeConstraints.items;
			for (int i = 0, n = activeConstraints.size; i < n; i++)
				constraints[i].apply(this, physics);
		} finally {
			applying = false;
		}

		Bone[] bones = activeBones.items;
		for (int i = 0, n = activeBones.size; i < n; i++) {
			BonePose pose = bones[i].appliedPose;
			if (pose.world != update) pose.updateWorldTransform(this);
		}
	}

	/** Sets bones, groups, constraints, slots, and draw order to their setup pose values. */
	public void setupPose () {
		setupPoseBones();
		setupPoseGroups();
		setupPoseSlots();
	}

	/** Sets the bones and constraints to their setup pose values. */
	public void setupPoseBones () {
		Bone[] bones = this.bones.items;
		for (int i = 0, n = this.bones.size; i < n; i++)
			bones[i].setupPose();

		Constraint[] constraints = this.constraints.items;
		for (int i = 0, n = this.constraints.size; i < n; i++)
			constraints[i].setupPose();
	}

	/** Sets the groups to their setup pose values. */
	public void setupPoseGroups () {
		Group[] groups = this.groups.items;
		for (int i = 0, n = this.groups.size; i < n; i++)
			groups[i].setupPose();
	}

	/** Sets the slots and draw order to their setup pose values. */
	public void setupPoseSlots () {
		drawOrder.setupPose();
		Slot[] slots = this.slots.items;
		for (int i = 0, n = this.slots.size; i < n; i++)
			slots[i].setupPose();
	}

	/** The skeleton's setup pose data. */
	public SkeletonData getData () {
		return data;
	}

	/** The skeleton's bones, sorted parent first. The root bone is always the first bone. */
	public Array<Bone> getBones () {
		return bones;
	}

	/** Returns the root bone, or null if the skeleton has no bones. */
	public Bone getRootBone () {
		return bones.size == 0 ? null : bones.first();
	}

	/** Finds a bone by comparing each bone's name. It is more efficient to cache the results of this method than to call it
	 * repeatedly. */
	public @Null Bone findBone (String boneName) {
		if (boneName == null) throw new IllegalArgumentException("boneName cannot be null.");
		Bone[] bones = this.bones.items;
		for (int i = 0, n = this.bones.size; i < n; i++)
			if (bones[i].data.name.equals(boneName)) return bones[i];
		return null;
	}

	/** The skeleton's groups. */
	public Array<Group> getGroups () {
		return groups;
	}

	/** Finds a group by comparing each group's name. It is more efficient to cache the results of this method than to call it
	 * repeatedly. */
	public @Null Group findGroup (String groupName) {
		if (groupName == null) throw new IllegalArgumentException("groupName cannot be null.");
		Group[] groups = this.groups.items;
		for (int i = 0, n = this.groups.size; i < n; i++)
			if (groups[i].data.name.equals(groupName)) return groups[i];
		return null;
	}

	/** The skeleton's slots in setup pose order. To change the order use {@link DrawOrder#getPose()}. For rendering use
	 * {@link DrawOrder#getAppliedPose()}. */
	public Array<Slot> getSlots () {
		return slots;
	}

	/** Finds a slot by comparing each slot's name. It is more efficient to cache the results of this method than to call it
	 * repeatedly. */
	public @Null Slot findSlot (String slotName) {
		if (slotName == null) throw new IllegalArgumentException("slotName cannot be null.");
		Slot[] slots = this.slots.items;
		for (int i = 0, n = this.slots.size; i < n; i++)
			if (slots[i].data.name.equals(slotName)) return slots[i];
		return null;
	}

	/** The skeleton's draw order. Use {@link DrawOrder#appliedPose} for rendering and {@link DrawOrder#pose} for changing the draw
	 * order. */
	public DrawOrder getDrawOrder () {
		return drawOrder;
	}

	/** The skeleton's current skin. */
	public @Null Skin getSkin () {
		return skin;
	}

	/** Sets a skin by name.
	 * <p>
	 * See {@link #setSkin(Skin)}. */
	public void setSkin (String skinName) {
		Skin skin = data.findSkin(skinName);
		if (skin == null) throw new IllegalArgumentException("Skin not found: " + skinName);
		setSkin(skin);
	}

	/** Sets the skin used to look up attachments before looking in {@link SkeletonData#defaultSkin}. If the skin is changed,
	 * {@link #updateActive()} is called.
	 * <p>
	 * Attachments from the new skin are attached if the corresponding attachment from the old skin was attached. If there was no
	 * old skin, each slot's setup mode attachment is attached from the new skin.
	 * <p>
	 * After changing the skin, the visible attachments can be reset to those attached in the setup pose by calling
	 * {@link #setupPoseSlots()}. Also, often {@link AnimationState#apply(Skeleton)} is called before the next time the skeleton is
	 * rendered to allow any attachment keys in the current animation(s) to hide or show attachments from the new skin.
	 * <p>
	 * When called while constraints are applied, eg by a constraint, the skin is changed at the start of the next
	 * {@link #updateWorldTransform(Physics)}, before constraints are applied. The current update and its rendering then use the
	 * old skin's attachments and active bones consistently, including for slots constraints modified. */
	public void setSkin (@Null Skin newSkin) {
		if (applying) {
			this.newSkin = newSkin;
			skinChanged = true;
			return;
		}
		skinChanged = false; // A newer skin overrides one requested by a constraint.
		this.newSkin = null;
		if (newSkin == skin) return;
		if (newSkin != null) {
			if (skin != null)
				newSkin.attachAll(this, skin);
			else {
				Slot[] slots = this.slots.items;
				for (int i = 0, n = this.slots.size; i < n; i++) {
					Slot slot = slots[i];
					String name = slot.data.attachmentName;
					if (name != null) {
						Attachment attachment = newSkin.getAttachment(i, name);
						if (attachment != null) slot.pose.setAttachment(attachment);
					}
				}
			}
		}
		skin = newSkin;
		updateActive();
	}

	/** Finds an attachment by looking in the {@link #skin} and {@link SkeletonData#defaultSkin} using the slot name and attachment
	 * name.
	 * <p>
	 * See {@link #getAttachment(int, String)}. */
	public @Null Attachment getAttachment (String slotName, String placeholder) {
		SlotData slot = data.findSlot(slotName);
		if (slot == null) throw new IllegalArgumentException("Slot not found: " + slotName);
		return getAttachment(slot.getIndex(), placeholder);
	}

	/** Finds an attachment by looking in the {@link #skin} and {@link SkeletonData#defaultSkin} using the slot index and skin
	 * placeholder name. First the skin is checked and if the attachment was not found, the default skin is checked.
	 * <p>
	 * See <a href="https://esotericsoftware.com/spine-runtime-skins">Runtime skins</a> in the Spine Runtimes Guide. */
	public @Null Attachment getAttachment (int slotIndex, String placeholder) {
		if (placeholder == null) throw new IllegalArgumentException("placeholder cannot be null.");
		if (skin != null) {
			Attachment attachment = skin.getAttachment(slotIndex, placeholder);
			if (attachment != null) return attachment;
		}
		if (data.defaultSkin != null) return data.defaultSkin.getAttachment(slotIndex, placeholder);
		return null;
	}

	/** A convenience method to set an attachment by finding the slot with {@link #findSlot(String)}, finding the attachment with
	 * {@link #getAttachment(int, String)}, then setting the slot's {@link SlotPose#attachment}.
	 * @param placeholder May be null to clear the slot's attachment. */
	public void setAttachment (String slotName, @Null String placeholder) {
		if (slotName == null) throw new IllegalArgumentException("slotName cannot be null.");
		Slot slot = findSlot(slotName);
		if (slot == null) throw new IllegalArgumentException("Slot not found: " + slotName);
		Attachment attachment = null;
		if (placeholder != null) {
			attachment = getAttachment(slot.data.index, placeholder);
			if (attachment == null)
				throw new IllegalArgumentException("Attachment not found: " + placeholder + ", for slot: " + slotName);
		}
		slot.pose.setAttachment(attachment);
	}

	/** The skeleton's constraints. */
	public Array<Constraint> getConstraints () {
		return constraints;
	}

	/** The skeleton's physics constraints. */
	public Array<PhysicsConstraint> getPhysicsConstraints () {
		return physics;
	}

	/** Finds a constraint of the specified type by comparing each constraints's name. It is more efficient to cache the results of
	 * this method than to call it multiple times. */
	public @Null <T extends Constraint> T findConstraint (String constraintName, Class<T> type) {
		if (constraintName == null) throw new IllegalArgumentException("constraintName cannot be null.");
		if (type == null) throw new IllegalArgumentException("type cannot be null.");
		Constraint[] constraints = this.constraints.items;
		for (int i = 0, n = this.constraints.size; i < n; i++) {
			Constraint constraint = constraints[i];
			if (isInstance(type, constraint) && constraint.data.name.equals(constraintName)) return (T)constraint;
		}
		return null;
	}

	/** Returns the axis aligned bounding box (AABB) of the region, mesh, and shape attachments for the applied pose.
	 * @param offset An output value, the distance from the skeleton origin to the bottom left corner of the AABB.
	 * @param size An output value, the width and height of the AABB.
	 * @param temp Working memory to temporarily store attachments' computed world vertices. */
	public void getBounds (Vector2 offset, Vector2 size, FloatArray temp) {
		getBounds(offset, size, temp, null);
	}

	/** Returns the axis aligned bounding box (AABB) of the region, mesh, and shape attachments for the applied pose, except those
	 * of slots with the {@link BlendMode#hidden} blend mode. Optionally applies clipping.
	 * @param offset An output value, the distance from the skeleton origin to the bottom left corner of the AABB.
	 * @param size An output value, the width and height of the AABB.
	 * @param temp Working memory to temporarily store attachments' computed world vertices.
	 * @param clipper {@link SkeletonClipper} to use. If <code>null</code>, no clipping is applied. */
	public void getBounds (Vector2 offset, Vector2 size, FloatArray temp, SkeletonClipper clipper) {
		if (offset == null) throw new IllegalArgumentException("offset cannot be null.");
		if (size == null) throw new IllegalArgumentException("size cannot be null.");
		if (temp == null) throw new IllegalArgumentException("temp cannot be null.");
		Array<Slot> drawOrder = this.drawOrder.appliedPose;
		Slot[] slots = drawOrder.items;
		float minX = Integer.MAX_VALUE, minY = Integer.MAX_VALUE, maxX = Integer.MIN_VALUE, maxY = Integer.MIN_VALUE;
		for (int i = 0, n = drawOrder.size; i < n; i++) {
			Slot slot = slots[i];
			Attachment attachment = slot.appliedPose.attachment;
			if (!slot.bone.active || (slot.data.blendMode == BlendMode.hidden && !(attachment instanceof ClippingAttachment))) {
				if (clipper != null) clipper.clipEnd(slot);
				continue;
			}
			int verticesLength = 0;
			float[] vertices = null;
			short[] triangles = null;
			if (attachment != null) {
				if (attachment instanceof RegionAttachment region) {
					verticesLength = 8;
					vertices = temp.setSize(8);
					region.computeWorldVertices(slot, region.getOffsets(slot.appliedPose), vertices, 0);
					triangles = RegionAttachment.QUAD_TRIANGLES;
				} else if (attachment instanceof MeshAttachment mesh) {
					verticesLength = mesh.getWorldVerticesLength();
					vertices = temp.setSize(verticesLength);
					mesh.computeWorldVertices(this, slot, vertices, 0);
					triangles = mesh.getTriangles();
				} else if (attachment instanceof ShapeAttachment shape) {
					float[] bounds = shapeBounds;
					if (shape.getWorldBounds(this, slot, bounds, temp)) {
						minX = Math.min(minX, bounds[0]);
						minY = Math.min(minY, bounds[1]);
						maxX = Math.max(maxX, bounds[2]);
						maxY = Math.max(maxY, bounds[3]);
					}
				} else if (attachment instanceof ClippingAttachment clip && clipper != null) {
					clipper.clipEnd(slot);
					clipper.clipStart(this, slot, clip);
					continue;
				}
				if (vertices != null) {
					if (clipper != null && clipper.isClipping() && clipper.clipTriangles(vertices, triangles, triangles.length)) {
						vertices = clipper.getClippedVertices().items;
						verticesLength = clipper.getClippedVertices().size;
					}
					for (int ii = 0; ii < verticesLength; ii += 2) {
						float x = vertices[ii], y = vertices[ii + 1];
						minX = Math.min(minX, x);
						minY = Math.min(minY, y);
						maxX = Math.max(maxX, x);
						maxY = Math.max(maxY, y);
					}
				}
			}
			if (clipper != null) clipper.clipEnd(slot);
		}
		if (clipper != null) clipper.clipEnd();
		offset.set(minX, minY);
		size.set(maxX - minX, maxY - minY);
	}

	/** The color to tint all the skeleton's attachments. */
	public Color getColor () {
		return color;
	}

	/** A convenience method for setting the skeleton color. The color can also be set by modifying {@link #color}. */
	public void setColor (Color color) {
		if (color == null) throw new IllegalArgumentException("color cannot be null.");
		this.color.set(color);
	}

	/** A convenience method for setting the skeleton color. The color can also be set by modifying {@link #color}. */
	public void setColor (float r, float g, float b, float a) {
		color.set(r, g, b, a);
	}

	/** Scales the entire skeleton on the X axis.
	 * <p>
	 * Bones that do not inherit scale are still affected by this property. */
	public float getScaleX () {
		return scaleX;
	}

	public void setScaleX (float scaleX) {
		this.scaleX = scaleX;
	}

	/** Scales the entire skeleton on the Y axis.
	 * <p>
	 * Bones that do not inherit scale are still affected by this property. */
	public float getScaleY () {
		return scaleY;
	}

	public void setScaleY (float scaleY) {
		this.scaleY = scaleY;
	}

	/** Scales the entire skeleton on the X and Y axes.
	 * <p>
	 * Bones that do not inherit scale are still affected by this property. */
	public void setScale (float scaleX, float scaleY) {
		this.scaleX = scaleX;
		this.scaleY = scaleY;
	}

	/** Sets the skeleton X position, which is added to the root bone worldX position.
	 * <p>
	 * Bones that do not inherit translation are still affected by this property. */
	public float getX () {
		return x;
	}

	public void setX (float x) {
		this.x = x;
	}

	/** Sets the skeleton Y position, which is added to the root bone worldY position.
	 * <p>
	 * Bones that do not inherit translation are still affected by this property. */
	public float getY () {
		return y;
	}

	public void setY (float y) {
		this.y = y;
	}

	/** Sets the skeleton X and Y position, which is added to the root bone worldX and worldY position.
	 * <p>
	 * Bones that do not inherit translation are still affected by this property. */
	public void setPosition (float x, float y) {
		this.x = x;
		this.y = y;
	}

	/** The x component of a vector that defines the direction {@link PhysicsConstraintPose#wind} is applied. */
	public float getWindX () {
		return windX;
	}

	public void setWindX (float windX) {
		this.windX = windX;
	}

	/** The y component of a vector that defines the direction {@link PhysicsConstraintPose#wind} is applied. */
	public float getWindY () {
		return windY;
	}

	public void setWindY (float windY) {
		this.windY = windY;
	}

	/** The x component of a vector that defines the direction {@link PhysicsConstraintPose#gravity} is applied. */
	public float getGravityX () {
		return gravityX;
	}

	public void setGravityX (float gravityX) {
		this.gravityX = gravityX;
	}

	/** The y component of a vector that defines the direction {@link PhysicsConstraintPose#gravity} is applied. */
	public float getGravityY () {
		return gravityY;
	}

	public void setGravityY (float gravityY) {
		this.gravityY = gravityY;
	}

	/** Calls {@link PhysicsConstraint#translate(float, float)} for each physics constraint. */
	public void physicsTranslate (float x, float y) {
		PhysicsConstraint[] constraints = this.physics.items;
		for (int i = 0, n = this.physics.size; i < n; i++)
			constraints[i].translate(x, y);
	}

	/** Calls {@link PhysicsConstraint#rotate(float, float, float)} for each physics constraint. */
	public void physicsRotate (float x, float y, float degrees) {
		PhysicsConstraint[] constraints = this.physics.items;
		for (int i = 0, n = this.physics.size; i < n; i++)
			constraints[i].rotate(x, y, degrees);
	}

	/** Returns the skeleton's time, used for time-based manipulations, such as {@link PhysicsConstraint}.
	 * <p>
	 * See {@link #update(float)}. */
	public float getTime () {
		return time;
	}

	public void setTime (float time) {
		this.time = time;
	}

	/** Increments the skeleton's {@link #time}. */
	public void update (float delta) {
		time += delta;
	}

	public String toString () {
		return data.name != null ? data.name : super.toString();
	}
}
