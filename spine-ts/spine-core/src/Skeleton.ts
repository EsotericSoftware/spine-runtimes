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

import type { AnimationState } from "./AnimationState.js";
import type { Attachment } from "./attachments/Attachment.js";
import { ClippingAttachment } from "./attachments/ClippingAttachment.js";
import { MeshAttachment } from "./attachments/MeshAttachment.js";
import { RegionAttachment } from "./attachments/RegionAttachment.js";
import { Bone } from "./Bone.js";
import type { Constraint } from "./Constraint.js";
import { DrawOrder } from "./DrawOrder.js";
import { Group } from "./Group.js";
import type { Physics } from "./Physics.js";
import { PhysicsConstraint } from "./PhysicsConstraint.js";
import type { PhysicsConstraintPose } from "./PhysicsConstraintPose.js";
import type { Posed } from "./Posed.js";
import type { SkeletonClipper } from "./SkeletonClipper.js";
import type { SkeletonData } from "./SkeletonData.js";
import type { Skin } from "./Skin.js";
import { Slot } from "./Slot.js";
import type { SlotPose } from "./SlotPose.js";
import { Color, type NumberArrayLike, Utils, Vector2 } from "./Utils.js";
import { ShapeAttachment } from "./vector/ShapeAttachment.js";

/** Stores bones and slots to be posed by animations and application code. Multiple skeleton instances can share the same
 * {@link SkeletonData}, including animations, attachments, and skins.
 *
 * After posing, call {@link updateWorldTransform} to apply constraints and compute world transforms for rendering.
 *
 * See [Instance objects](https://esotericsoftware.com/spine-runtime-architecture#Instance-objects) in the Spine Runtimes Guide. */
export class Skeleton {
	static yDown = false;
	static get yDir (): number {
		return Skeleton.yDown ? -1 : 1;
	}

	/** The skeleton's setup pose data. */
	readonly data: SkeletonData;

	/** The skeleton's bones, sorted parent first. The root bone is always the first bone. */
	readonly bones: Array<Bone>;

	/** The skeleton's groups. */
	readonly groups: Array<Group>;

	/** The skeleton's slots in setup pose order. To change the order use {@link DrawOrder.pose}. For rendering use
	 * {@link DrawOrder.appliedPose}. */
	readonly slots: Array<Slot>;

	/** The skeleton's draw order. Use {@link DrawOrder.appliedPose} for rendering and {@link DrawOrder.pose} for changing the draw
	 * order. */
	readonly drawOrder: DrawOrder;

	/** The skeleton's constraints. */
	// biome-ignore lint/suspicious/noExplicitAny: reference runtime does not restrict to specific types
	readonly constraints: Array<Constraint<any, any, any>>;

	/** The skeleton's physics constraints. */
	readonly physics: Array<PhysicsConstraint>;

	/** The active bones, see {@link updateActive}.
	 * @internal */
	readonly activeBones = [] as Bone[];

	/** The active constraints, see {@link updateActive}.
	 * @internal */
	// biome-ignore lint/suspicious/noExplicitAny: reference runtime does not restrict to specific types
	readonly activeConstraints = [] as Constraint<any, any, any>[];

	/** The objects whose applied pose is their constrained pose, see {@link Posed.constrain}.
	 * @internal */
	// biome-ignore lint/suspicious/noExplicitAny: reference runtime does not restrict to specific types
	readonly constrained: Array<Posed<any, any>> = [];

	/** The skeleton's current skin. May be null. */
	skin: Skin | null = null;

	/** The color to tint all the skeleton's attachments. */
	readonly color: Color;

	/** Scales the entire skeleton on the X axis.
	 *
	 * Bones that do not inherit scale are still affected by this property. */
	scaleX = 1;

	private _scaleY = 1;

	/** Scales the entire skeleton on the Y axis.
	 *
	 * Bones that do not inherit scale are still affected by this property. */
	public get scaleY () {
		return this._scaleY * Skeleton.yDir;
	}

	public set scaleY (scaleY: number) {
		this._scaleY = scaleY;
	}

	/** Sets the skeleton X position, which is added to the root bone worldX position.
	 *
	 * Bones that do not inherit translation are still affected by this property. */
	x = 0;

	/** Sets the skeleton Y position, which is added to the root bone worldY position.
	 *
	 * Bones that do not inherit translation are still affected by this property. */
	y = 0;

	/** Returns the skeleton's time, is used for time-based manipulations, such as {@link PhysicsConstraint}.
	 *
	 * See {@link update}. */
	time = 0;

	/** The x component of a vector that defines the direction {@link PhysicsConstraintPose.wind} is applied. */
	windX = 1;

	/** The y component of a vector that defines the direction {@link PhysicsConstraintPose.wind} is applied. */
	windY = 0;

	/** The x component of a vector that defines the direction {@link PhysicsConstraintPose.gravity} is applied. */
	gravityX = 0;

	/** The y component of a vector that defines the direction {@link PhysicsConstraintPose.gravity} is applied. */
	gravityY = 1;

	/** Scratch for {@link getBounds}. */
	private readonly shapeBounds = [0, 0, 0, 0];

	/** Incremented by {@link updateWorldTransform}. Never 0, which {@link BonePose} stamps use for a stale world and valid local
	 * transform.
	 * @internal */
	_update = 1;

	/** True while constraints are applied.
	 * @internal */
	applying = false;

	/** @internal */
	activeChanged = false;

	/** @internal */
	skinChanged = false;

	/** @internal */
	newSkin: Skin | null = null;

	constructor (data: SkeletonData);

	/** Copy constructor. See {@link copy}.
	 * @internal */
	constructor (skeleton: Skeleton);

	constructor (dataOrSkeleton: SkeletonData | Skeleton) {
		if (!dataOrSkeleton) throw new Error("data cannot be null.");
		this.bones = [] as Bone[];
		this.groups = [] as Group[];
		this.slots = [] as Slot[];
		this.physics = [] as PhysicsConstraint[];
		// biome-ignore lint/suspicious/noExplicitAny: reference runtime does not restrict to specific types
		this.constraints = [] as Constraint<any, any, any>[];

		if (dataOrSkeleton instanceof Skeleton) {
			const skeleton = dataOrSkeleton;
			this.data = skeleton.data;

			const copyBones = skeleton.bones;
			for (let i = 0, n = copyBones.length; i < n; i++) {
				const bone = copyBones[i];
				let newBone: Bone;
				if (bone.parent == null)
					newBone = bone.copy(null);
				else {
					const parent = this.bones[bone.parent.data.index];
					newBone = bone.copy(parent);
					parent.children.push(newBone);
				}
				this.bones.push(newBone);
			}

			const copyGroups = skeleton.groups;
			for (let i = 0, n = copyGroups.length; i < n; i++)
				this.groups.push(copyGroups[i].copy());

			const copySlots = skeleton.slots;
			for (let i = 0, n = copySlots.length; i < n; i++) {
				const slot = copySlots[i];
				this.slots.push(slot.copy(this.bones[slot.bone.data.index], this));
			}

			this.drawOrder = new DrawOrder(this.slots);
			this.drawOrder.pose.length = 0;
			const order = skeleton.drawOrder.pose;
			for (let i = 0, n = order.length; i < n; i++)
				this.drawOrder.pose.push(this.slots[order[i].data.index]);

			const copyConstraints = skeleton.constraints;
			for (let i = 0, n = copyConstraints.length; i < n; i++) {
				const constraint = copyConstraints[i].copy(this);
				if (constraint instanceof PhysicsConstraint) this.physics.push(constraint);
				this.constraints.push(constraint);
			}

			this.skin = skeleton.skin;
			this.skinChanged = skeleton.skinChanged;
			this.newSkin = skeleton.newSkin;
			this.color = new Color().setFromColor(skeleton.color);
			this.x = skeleton.x;
			this.y = skeleton.y;
			this.scaleX = skeleton.scaleX;
			this._scaleY = skeleton._scaleY;
			this.time = skeleton.time;
			this.windX = skeleton.windX;
			this.windY = skeleton.windY;
			this.gravityX = skeleton.gravityX;
			this.gravityY = skeleton.gravityY;
		} else {
			const data = dataOrSkeleton;
			this.data = data;

			const dataBones = data.bones;
			for (let i = 0, n = dataBones.length; i < n; i++) {
				const boneData = dataBones[i];
				let bone: Bone;
				if (boneData.parent == null)
					bone = new Bone(boneData, null);
				else {
					const parent = this.bones[boneData.parent.index];
					bone = new Bone(boneData, parent);
					parent.children.push(bone);
				}
				this.bones.push(bone);
			}

			const dataGroups = data.groups;
			for (let i = 0, n = dataGroups.length; i < n; i++)
				this.groups.push(new Group(dataGroups[i]));

			const dataSlots = data.slots;
			for (let i = 0, n = dataSlots.length; i < n; i++)
				this.slots.push(new Slot(dataSlots[i], this));
			this.drawOrder = new DrawOrder(this.slots);

			const dataConstraints = data.constraints;
			for (let i = 0, n = dataConstraints.length; i < n; i++) {
				const constraint = dataConstraints[i].create(this);
				if (constraint instanceof PhysicsConstraint) this.physics.push(constraint);
				this.constraints.push(constraint);
			}

			this.color = new Color(1, 1, 1, 1);
		}

		this.updateActive();
	}

	/** Returns a copy of this skeleton: a new skeleton with the same data, poses, skin, color, position, scale, time, wind, and
	 * gravity. */
	copy (): Skeleton {
		return new Skeleton(this);
	}

	/** Determines which bones and constraints are active. Must be called if the {@link skin} is modified or if bones or
	 * constraints are added or removed. When called while constraints are applied, eg by a constraint, it takes effect at the
	 * start of the next {@link updateWorldTransform}. */
	updateActive () {
		if (this.applying) {
			this.activeChanged = true;
			return;
		}
		this.activeChanged = false;

		const bones = this.bones;
		const boneCount = bones.length;
		for (let i = 0; i < boneCount; i++) {
			const bone = bones[i];
			bone.active = !bone.data.skinRequired;
		}
		const skin = this.skin;
		if (skin != null) {
			const skinBones = skin.bones;
			for (let i = 0, n = skinBones.length; i < n; i++) {
				let bone: Bone | null = bones[skinBones[i].index];
				do {
					bone.active = true;
					bone = bone.parent;
				} while (bone != null);
			}
		}
		const activeBones = this.activeBones;
		activeBones.length = 0;
		for (let i = 0; i < boneCount; i++)
			if (bones[i].active) activeBones.push(bones[i]);

		const activeConstraints = this.activeConstraints;
		activeConstraints.length = 0;
		const constraints = this.constraints;
		for (let i = 0, n = constraints.length; i < n; i++) {
			const constraint = constraints[i];
			constraint.active = constraint.isSourceActive()
				// biome-ignore lint/complexity/useOptionalChain: changing to this might return undefined
				&& (!constraint.data.skinRequired || (skin != null && skin.constraints.includes(constraint.data)));
			if (constraint.active) activeConstraints.push(constraint);
		}
	}

	/** Updates the world transform for each bone and applies all constraints.
	 *
	 * See [World transforms](https://esotericsoftware.com/spine-runtime-skeletons#World-transforms) in the Spine Runtimes
	 * Guide. */
	updateWorldTransform (physics: Physics): void {
		const update = ++this._update;

		if (this.skinChanged) this.setSkin(this.newSkin); // Requested while constraints were applied.
		if (this.activeChanged) this.updateActive();

		const constrained = this.constrained;
		for (let i = 0, n = constrained.length; i < n; i++)
			constrained[i].unconstrained();
		constrained.length = 0;
		this.drawOrder.unconstrained();

		this.applying = true;
		try {
			const constraints = this.activeConstraints;
			for (let i = 0, n = constraints.length; i < n; i++)
				constraints[i].apply(this, physics);
		} finally {
			this.applying = false;
		}

		const bones = this.activeBones;
		for (let i = 0, n = bones.length; i < n; i++) {
			const pose = bones[i].appliedPose;
			if (pose.world !== update) pose.updateWorldTransform(this);
		}
	}

	/** Sets bones, groups, constraints, slots, and draw order to their setup pose values. */
	setupPose () {
		this.setupPoseBones();
		this.setupPoseGroups();
		this.setupPoseSlots();
	}

	/** Sets the bones and constraints to their setup pose values. */
	setupPoseBones () {
		const bones = this.bones;
		for (let i = 0, n = bones.length; i < n; i++)
			bones[i].setupPose();

		const constraints = this.constraints;
		for (let i = 0, n = constraints.length; i < n; i++)
			constraints[i].setupPose();
	}

	/** Sets the groups to their setup pose values. */
	setupPoseGroups () {
		const groups = this.groups;
		for (let i = 0, n = groups.length; i < n; i++)
			groups[i].setupPose();
	}

	/** Sets the slots and draw order to their setup pose values. */
	setupPoseSlots () {
		this.drawOrder.setupPose();
		const slots = this.slots;
		for (let i = 0, n = slots.length; i < n; i++)
			slots[i].setupPose();
	}

	/** Returns the root bone, or null if the skeleton has no bones. */
	getRootBone () {
		if (this.bones.length === 0) return null;
		return this.bones[0];
	}

	/** Finds a bone by comparing each bone's name. It is more efficient to cache the results of this method than to call it
	 * repeatedly. */
	findBone (boneName: string) {
		if (!boneName) throw new Error("boneName cannot be null.");
		const bones = this.bones;
		for (let i = 0, n = bones.length; i < n; i++)
			if (bones[i].data.name === boneName) return bones[i];
		return null;
	}

	/** Finds a group by comparing each group's name. It is more efficient to cache the results of this method than to call it
	 * repeatedly. */
	findGroup (groupName: string) {
		if (!groupName) throw new Error("groupName cannot be null.");
		const groups = this.groups;
		for (let i = 0, n = groups.length; i < n; i++)
			if (groups[i].data.name === groupName) return groups[i];
		return null;
	}

	/** Finds a slot by comparing each slot's name. It is more efficient to cache the results of this method than to call it
	 * repeatedly. */
	findSlot (slotName: string) {
		if (!slotName) throw new Error("slotName cannot be null.");
		const slots = this.slots;
		for (let i = 0, n = slots.length; i < n; i++)
			if (slots[i].data.name === slotName) return slots[i];
		return null;
	}

	/** Sets a skin by name.
	 *
	 * See {@link setSkin}. */
	setSkin (skinName: string): void;

	/** Sets the skin used to look up attachments before looking in {@link SkeletonData.defaultSkin}. If the skin is changed,
	 * {@link updateActive} is called.
	 *
	 * Attachments from the new skin are attached if the corresponding attachment from the old skin was attached. If there was no
	 * old skin, each slot's setup mode attachment is attached from the new skin.
	 *
	 * After changing the skin, the visible attachments can be reset to those attached in the setup pose by calling
	 * {@link setupPoseSlots}. Also, often {@link AnimationState.apply} is called before the next time the skeleton is
	 * rendered to allow any attachment keys in the current animation(s) to hide or show attachments from the new skin.
	 *
	 * When called while constraints are applied, eg by a constraint, the skin is changed at the start of the next
	 * {@link updateWorldTransform}, before constraints are applied. The current update and its rendering then use the old skin's
	 * attachments and active bones consistently, including for slots constraints modified. */
	setSkin (newSkin: Skin | null): void;

	setSkin (newSkin: Skin | null | string): void {
		if (typeof newSkin === "string")
			this.setSkinByName(newSkin);
		else
			this.setSkinBySkin(newSkin);
	};

	private setSkinByName (skinName: string) {
		const skin = this.data.findSkin(skinName);
		if (!skin) throw new Error(`Skin not found: ${skinName}`);
		this.setSkin(skin);
	}

	private setSkinBySkin (newSkin: Skin | null) {
		if (this.applying) {
			this.newSkin = newSkin;
			this.skinChanged = true;
			return;
		}
		this.skinChanged = false; // A newer skin overrides one requested by a constraint.
		this.newSkin = null;
		if (newSkin === this.skin) return;
		if (newSkin) {
			if (this.skin)
				newSkin.attachAll(this, this.skin);
			else {
				const slots = this.slots;
				for (let i = 0, n = slots.length; i < n; i++) {
					const slot = slots[i];
					const name = slot.data.attachmentName;
					if (name) {
						const attachment = newSkin.getAttachment(i, name);
						if (attachment) slot.pose.setAttachment(attachment);
					}
				}
			}
		}
		this.skin = newSkin;
		this.updateActive();
	}

	/** Finds an attachment by looking in the {@link skin} and {@link SkeletonData.defaultSkin} using the slot name and attachment
	 * name.
	 *
	 * See {@link getAttachment}. */
	getAttachment (slotName: string, placeholder: string): Attachment | null;

	/** Finds an attachment by looking in the {@link skin} and {@link SkeletonData.defaultSkin} using the slot index and
	 * attachment name. First the skin is checked and if the attachment was not found, the default skin is checked.
	 *
	 * See <a href="https://esotericsoftware.com/spine-runtime-skins">Runtime skins</a> in the Spine Runtimes Guide. */
	getAttachment (slotIndex: number, placeholder: string): Attachment | null;

	getAttachment (slotNameOrIndex: string | number, placeholder: string): Attachment | null {
		if (typeof slotNameOrIndex === 'string')
			return this.getAttachmentByName(slotNameOrIndex, placeholder);
		return this.getAttachmentByIndex(slotNameOrIndex, placeholder);
	}

	/** Finds an attachment by looking in the {@link skin} and {@link SkeletonData.defaultSkin} using the slot name and attachment
	 * name.
	 *
	 * See {@link getAttachment}.
	 * @returns May be null. */
	private getAttachmentByName (slotName: string, placeholder: string): Attachment | null {
		const slot = this.data.findSlot(slotName);
		if (!slot) throw new Error(`Can't find slot with name ${slotName}`);
		return this.getAttachment(slot.index, placeholder);
	}

	/** Finds an attachment by looking in the {@link skin} and {@link SkeletonData.defaultSkin} using the slot index and
	 * attachment name. First the skin is checked and if the attachment was not found, the default skin is checked.
	 *
	 * See [Runtime skins](http://esotericsoftware.com/spine-runtime-skins) in the Spine Runtimes Guide.
	 * @returns May be null. */
	private getAttachmentByIndex (slotIndex: number, placeholder: string): Attachment | null {
		if (!placeholder) throw new Error("placeholder cannot be null.");
		if (this.skin) {
			const attachment = this.skin.getAttachment(slotIndex, placeholder);
			if (attachment) return attachment;
		}
		if (this.data.defaultSkin) return this.data.defaultSkin.getAttachment(slotIndex, placeholder);
		return null;
	}

	/** A convenience method to set an attachment by finding the slot with {@link findSlot}, finding the attachment with
	 * {@link getAttachment}, then setting the slot's {@link SlotPose.attachment}.
	 * @param placeholder May be null to clear the slot's attachment. */
	setAttachment (slotName: string, placeholder: string | null) {
		if (!slotName) throw new Error("slotName cannot be null.");
		const slot = this.findSlot(slotName);
		if (!slot) throw new Error(`Slot not found: ${slotName}`);
		let attachment: Attachment | null = null;
		if (placeholder) {
			attachment = this.getAttachment(slot.data.index, placeholder);
			if (!attachment)
				throw new Error(`Attachment not found: ${placeholder}, for slot: ${slotName}`);
		}
		slot.pose.setAttachment(attachment);
	}

	/** Finds a constraint of the specified type by comparing each constraints's name. It is more efficient to cache the results of
	 * this method than to call it multiple times. */
	// biome-ignore lint/suspicious/noExplicitAny: reference runtime does not restrict to specific types
	findConstraint<T extends Constraint<any, any, any>> (constraintName: string, type: abstract new (...args: any[]) => T): T | null {
		if (constraintName == null) throw new Error("constraintName cannot be null.");
		if (type == null) throw new Error("type cannot be null.");
		const constraints = this.constraints;
		for (let i = 0, n = constraints.length; i < n; i++) {
			const constraint = constraints[i];
			if (constraint instanceof type && constraint.data.name === constraintName) return constraint as T;
		}
		return null;
	}

	/** Returns the axis aligned bounding box (AABB) of the region, mesh, and shape attachments for the applied pose, see
	 * {@link getBounds}. */
	getBoundsRect (clipper?: SkeletonClipper) {
		const offset = new Vector2();
		const size = new Vector2();
		this.getBounds(offset, size, undefined, clipper);
		return { x: offset.x, y: offset.y, width: size.x, height: size.y };
	}

	/** Returns the axis aligned bounding box (AABB) of the region, mesh, and shape attachments for the applied pose, except those
	 * that are {@link Slot.isHidden | hidden}. Optionally applies clipping.
	 * @param offset An output value, the distance from the skeleton origin to the bottom left corner of the AABB.
	 * @param size An output value, the width and height of the AABB.
	 * @param temp Working memory to temporarily store attachments' computed world vertices.
	 * @param clipper {@link SkeletonClipper} to use. If `null`, no clipping is applied. */
	getBounds (offset: Vector2, size: Vector2, temp: Array<number> = new Array<number>(2), clipper: SkeletonClipper | null = null) {
		if (!offset) throw new Error("offset cannot be null.");
		if (!size) throw new Error("size cannot be null.");
		if (!temp) throw new Error("temp cannot be null.");
		const drawOrder = this.drawOrder.appliedPose;
		const slots = drawOrder;
		// The int range as floats: without bounded attachments the bounds are finite.
		let minX = 2147483648, minY = 2147483648, maxX = -2147483648, maxY = -2147483648;
		for (let i = 0, n = drawOrder.length; i < n; i++) {
			const slot = slots[i];
			const attachment = slot.appliedPose.attachment;
			if (!slot.bone.active || (slot.isHidden() && !(attachment instanceof ClippingAttachment))) {
				if (clipper != null) clipper.clipEnd(slot);
				continue;
			}
			let verticesLength = 0;
			let vertices: NumberArrayLike | null = null;
			let triangles: NumberArrayLike | null = null;
			if (attachment != null) {
				if (attachment instanceof RegionAttachment) {
					verticesLength = 8;
					vertices = Utils.setArraySize(temp, 8, 0);
					attachment.computeWorldVertices(slot, attachment.getOffsets(slot.appliedPose), vertices, 0);
					triangles = RegionAttachment.QUAD_TRIANGLES;
				} else if (attachment instanceof MeshAttachment) {
					verticesLength = attachment.worldVerticesLength;
					vertices = Utils.setArraySize(temp, verticesLength, 0);
					attachment.computeWorldVertices(this, slot, vertices, 0);
					triangles = attachment.triangles;
				} else if (attachment instanceof ShapeAttachment) {
					const bounds = this.shapeBounds;
					if (attachment.getWorldBounds(this, slot, bounds, temp)) {
						minX = Math.min(minX, bounds[0]);
						minY = Math.min(minY, bounds[1]);
						maxX = Math.max(maxX, bounds[2]);
						maxY = Math.max(maxY, bounds[3]);
					}
				} else if (attachment instanceof ClippingAttachment && clipper != null) {
					clipper.clipEnd(slot);
					clipper.clipStart(this, slot, attachment);
					continue;
				}
				if (vertices != null && triangles != null) {
					if (clipper?.isClipping() && clipper.clipTriangles(vertices, triangles, triangles.length)) {
						vertices = clipper.clippedVertices;
						verticesLength = clipper.clippedVertices.length;
					}
					for (let ii = 0; ii < verticesLength; ii += 2) {
						const x = vertices[ii], y = vertices[ii + 1];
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

	/** Scales the entire skeleton on the X and Y axes.
	 *
	 * Bones that do not inherit scale are still affected by this property. */
	public setScale (scaleX: number, scaleY: number) {
		this.scaleX = scaleX;
		this.scaleY = scaleY;
	}

	/** Sets the skeleton X and Y position, which is added to the root bone worldX and worldY position.
	 *
	 * Bones that do not inherit translation are still affected by this property. */
	public setPosition (x: number, y: number) {
		this.x = x;
		this.y = y;
	}

	/** Increments the skeleton's {@link time}. */
	update (delta: number) {
		this.time += delta;
	}

	/** Calls {@link PhysicsConstraint.translate} for each physics constraint. */
	physicsTranslate (x: number, y: number) {
		const constraints = this.physics;
		for (let i = 0, n = constraints.length; i < n; i++)
			constraints[i].translate(x, y);
	}

	/** Calls {@link PhysicsConstraint.rotate} for each physics constraint. */
	physicsRotate (x: number, y: number, degrees: number) {
		const constraints = this.physics;
		for (let i = 0, n = constraints.length; i < n; i++)
			constraints[i].rotate(x, y, degrees);
	}
}
