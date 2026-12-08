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

import { Animation, AttachmentTimeline, type BlendTimeline, type CurveTimeline, type CurveTimeline1, DeformTimeline, DrawOrderFolderTimeline, DrawOrderTimeline, EventTimeline, GroupAlphaTimeline, GroupBlendTimeline, GroupClipTimeline, GroupRGB2Timeline, GroupRGBA2Timeline, GroupRGBATimeline, GroupRGBTimeline, IkConstraintTimeline, InheritTimeline, PathConstraintMixTimeline, PathConstraintPositionTimeline, PathConstraintSpacingTimeline, PhysicsConstraintDampingTimeline, PhysicsConstraintGravityTimeline, PhysicsConstraintInertiaTimeline, PhysicsConstraintMassTimeline, PhysicsConstraintMixTimeline, PhysicsConstraintResetTimeline, PhysicsConstraintStrengthTimeline, PhysicsConstraintWindTimeline, RangeConstraintMixTimeline, RangeConstraintTimeline, RotateTimeline, ScaleTimeline, ScaleXTimeline, ScaleYTimeline, ScissorTimeline, SequenceTimeline, ShearTimeline, ShearXTimeline, ShearYTimeline, SliderMixTimeline, SliderTimeline, SlotAlphaTimeline, SlotBlendTimeline, SlotRGB2Timeline, SlotRGBA2Timeline, SlotRGBATimeline, SlotRGBTimeline, StyleArrayTimeline, StyleBoolTimeline, StyleColorTimeline, StyleSequenceTimeline, StyleTimeline1, type Timeline, TransformConstraintTimeline, TranslateTimeline, TranslateXTimeline, TranslateYTimeline } from "./Animation.js";
import type { Attachment } from "./attachments/Attachment.js";
import type { AttachmentLoader } from "./attachments/AttachmentLoader.js";
import type { MeshAttachment } from "./attachments/MeshAttachment.js";
import type { ScissorAttachment } from "./attachments/ScissorAttachment.js";
import { Sequence, SequenceMode } from "./attachments/Sequence.js";
import { VertexAttachment } from "./attachments/VertexAttachment.js";
import { BlendMode } from "./BlendMode.js";
import type { BlendPose } from "./BlendPose.js";
import { BoneData, Inherit } from "./BoneData.js";
import { ScaleYMode } from "./ConstraintData.js";
import { Event } from "./Event.js";
import { EventData } from "./EventData.js";
import { GroupData } from "./GroupData.js";
import { IkConstraintData } from "./IkConstraintData.js";
import { PathConstraintData, PositionMode, RotateMode, SpacingMode } from "./PathConstraintData.js";
import { PhysicsConstraintData } from "./PhysicsConstraintData.js";
import { RangeConstraintData, RangeProperty } from "./RangeConstraintData.js";
import { SkeletonData } from "./SkeletonData.js";
import { SkeletonLoader } from "./SkeletonLoader.js";
import { Skin } from "./Skin.js";
import { SliderData } from "./SliderData.js";
import { SlotData } from "./SlotData.js";
import { FromDirection, FromDistance, type FromProperty, FromRotate, FromScaleX, FromScaleY, FromShearY, FromX, FromY, ToDirection, ToDistance, type ToProperty, ToRotate, ToScaleX, ToScaleY, ToShearY, ToX, ToY, TransformConstraintData } from "./TransformConstraintData.js";
import { Color, type NumberArrayLike, Utils } from "./Utils.js";
import { VertexSource } from "./VertexSource.js";
import { Feather } from "./vector/Feather.js";
import { Fill } from "./vector/Fill.js";
import { Paint, PaintType, Tile } from "./vector/Paint.js";
import type { ShapeAttachment } from "./vector/ShapeAttachment.js";
import { Align, Cap, Dash, Join, Stroke, Taper } from "./vector/Stroke.js";
import { Trim } from "./vector/Trim.js";
import { Style } from "./vector/Style.js";

/** Loads skeleton data in the Spine JSON format.
 *
 * See [Spine JSON format](http://esotericsoftware.com/spine-json-format) and
 * [JSON and binary data](http://esotericsoftware.com/spine-loading-skeleton-data#JSON-and-binary-data) in the Spine
 * Runtimes Guide. */
export class SkeletonJson extends SkeletonLoader {
	private readonly linkedMeshes = [] as LinkedMesh[];
	private readonly linkedShapes = [] as LinkedShape[];

	constructor (attachmentLoader: AttachmentLoader) {
		super(attachmentLoader);
	}

	readSkeletonData (json: string | JsonMap): SkeletonData {
		const scale = this.scale;
		const skeletonData = new SkeletonData();
		const root = typeof (json) === "string" ? JSON.parse(json) : json;

		// Skeleton
		const skeletonMap = root.skeleton;
		if (skeletonMap) {
			skeletonData.hash = getValue(skeletonMap, "hash", null);
			skeletonData.version = skeletonMap.spine ?? null;
			this.checkVersion(skeletonData.version);
			skeletonData.x = getValue(skeletonMap, "x", 0);
			skeletonData.y = getValue(skeletonMap, "y", 0);
			skeletonData.width = getValue(skeletonMap, "width", 0);
			skeletonData.height = getValue(skeletonMap, "height", 0);
			skeletonData.referenceScale = getValue(skeletonMap, "referenceScale", 100) * scale;
			skeletonData.fps = getValue(skeletonMap, "fps", 30);
			skeletonData.imagesPath = skeletonMap.images ?? null;
			skeletonData.audioPath = skeletonMap.audio ?? null;
		}

		// Bones
		if (root.bones) {
			for (let i = 0; i < root.bones.length; i++) {
				const boneMap = root.bones[i];

				let parent: BoneData | null = null;
				const parentName: string | null = getValue(boneMap, "parent", null);
				if (parentName != null) {
					parent = skeletonData.findBone(parentName);
					if (parent == null) throw new Error(`Parent bone not found: ${parentName}`);
				}
				const data = new BoneData(skeletonData.bones.length, boneMap.name, parent);
				data.length = getValue(boneMap, "length", 0) * scale;
				const setup = data.setupPose;
				setup.x = getValue(boneMap, "x", 0) * scale;
				setup.y = getValue(boneMap, "y", 0) * scale;
				setup.rotation = getValue(boneMap, "rotation", 0);
				setup.scaleX = getValue(boneMap, "scaleX", 1);
				setup.scaleY = getValue(boneMap, "scaleY", 1);
				setup.shearX = getValue(boneMap, "shearX", 0);
				setup.shearY = getValue(boneMap, "shearY", 0);
				setup.inherit = Utils.enumValue(Inherit, getValue(boneMap, "inherit", "Normal"));
				data.skinRequired = getValue(boneMap, "skin", false);

				const color = getValue(boneMap, "color", null);
				if (color) data.color.setFromString(color);
				data.icon = getValue(boneMap, "icon", undefined);
				data.iconSize = getValue(boneMap, "iconSize", 1);
				data.iconRotation = getValue(boneMap, "iconRotation", 0);
				data.visible = getValue(boneMap, "visible", true);

				skeletonData.bones.push(data);
			}
		}

		// Groups.
		const clipSlots: (string | null)[] = [];
		const clipGroups: (string | null)[] = [];
		if (root.groups) {
			for (let i = 0; i < root.groups.length; i++) {
				const groupMap = root.groups[i];
				const data = new GroupData(skeletonData.groups.length, getValue(groupMap, "name", null));
				data.combine = getValue(groupMap, "combine", false);
				readBlend(groupMap, data.setupPose);
				data.clipInverse = getValue(groupMap, "clipInverse", false);
				data.clipLuminance = getValue(groupMap, "clipLuminance", false);
				data.setupPose.clipThreshold = getValue(groupMap, "clipThreshold", 0.5);
				data.setupPose.clipSoftness = getValue(groupMap, "clipSoftness", 1);
				data.visible = getValue(groupMap, "visible", true);

				const color: string | null = getValue(groupMap, "color", null);
				if (color != null) data.setupPose.color.setFromString(color);

				const dark: string | null = getValue(groupMap, "dark", null);
				if (dark != null) data.setupPose.darkColor = Color.fromString(dark);

				skeletonData.groups.push(data);
				clipSlots.push(getValue(groupMap, "clipSlot", null));
				clipGroups.push(getValue(groupMap, "clipGroup", null));
			}
		}

		// Slots.
		if (root.slots) {
			for (let i = 0; i < root.slots.length; i++) {
				const slotMap = root.slots[i];
				const slotName = slotMap.name;

				const boneData = skeletonData.findBone(slotMap.bone);
				if (!boneData) throw new Error(`Couldn't find bone ${slotMap.bone} for slot ${slotName}`);
				const data = new SlotData(skeletonData.slots.length, slotName, boneData);

				const color: string = getValue(slotMap, "color", null);
				if (color) data.setupPose.color.setFromString(color);

				const dark: string = getValue(slotMap, "dark", null);
				if (dark) data.setupPose.darkColor = Color.fromString(dark);

				data.attachmentName = getValue(slotMap, "attachment", null);
				readBlend(slotMap, data.setupPose);
				data.visible = getValue(slotMap, "visible", true);

				if (slotMap.groups) {
					for (let ii = 0; ii < slotMap.groups.length; ii++) {
						const entry: string = slotMap.groups[ii];
						const group = skeletonData.findGroup(entry);
						if (group == null) throw new Error(`Slot group not found: ${entry}, slot: ${slotName}`);
						data.groups.push(group);
					}
				}

				skeletonData.slots.push(data);
			}
		}

		// Group clip sources.
		for (let i = 0, n = skeletonData.groups.length; i < n; i++) {
			let name = clipSlots[i];
			if (name != null) {
				const clipSlot = skeletonData.findSlot(name);
				if (clipSlot == null) throw new Error(`Group clip slot not found: ${name}`);
				skeletonData.groups[i].setClipSlot(clipSlot);
			}
			name = clipGroups[i];
			if (name != null) {
				const clipGroup = skeletonData.findGroup(name);
				if (clipGroup == null) throw new Error(`Group clip group not found: ${name}`);
				skeletonData.groups[i].setClipGroup(clipGroup);
			}
		}

		// Constraints.
		if (root.constraints) {
			for (const constraintMap of root.constraints) {
				const name = constraintMap.name;
				const skinRequired = getValue(constraintMap, "skin", false);
				switch (getValue(constraintMap, "type", false)) {
					case "ik": {
						const data = new IkConstraintData(name);
						data.skinRequired = skinRequired;

						for (let ii = 0; ii < constraintMap.bones.length; ii++) {
							const bone = skeletonData.findBone(constraintMap.bones[ii]);
							if (!bone) throw new Error(`Couldn't find bone ${constraintMap.bones[ii]} for IK constraint ${name}.`);
							data.bones.push(bone);
						}

						const targetName = constraintMap.target;
						const target = skeletonData.findBone(targetName);
						if (!target) throw new Error(`Couldn't find target bone ${targetName} for IK constraint ${name}.`);
						data.target = target;

						const scaleY = getValue(constraintMap, "scaleY", null);
						if (scaleY != null) data.scaleYMode = Utils.enumValue(ScaleYMode, scaleY);

						const setup = data.setupPose;
						setup.mix = getValue(constraintMap, "mix", 1);
						setup.softness = getValue(constraintMap, "softness", 0) * scale;
						setup.bendDirection = getValue(constraintMap, "bendPositive", true) ? 1 : -1;
						setup.compress = getValue(constraintMap, "compress", false);
						setup.stretch = getValue(constraintMap, "stretch", false);

						skeletonData.constraints.push(data);
						break;
					}
					case "transform": {
						const data = new TransformConstraintData(name);
						data.skinRequired = skinRequired;

						for (let ii = 0; ii < constraintMap.bones.length; ii++) {
							const boneName = constraintMap.bones[ii];
							const bone = skeletonData.findBone(boneName);
							if (!bone) throw new Error(`Couldn't find bone ${boneName} for transform constraint ${constraintMap.name}.`);
							data.bones.push(bone);
						}

						if (constraintMap.vertices === undefined) { // Else read after skins.
							const sourceName: string = constraintMap.source;
							data.source = skeletonData.findBone(sourceName);
							if (data.source == null) throw new Error(`Transform constraint source bone not found: ${sourceName}`);
						}
						data.relativeSource = this.bone(skeletonData, constraintMap, "relativeSource");
						data.relativeTarget = this.bone(skeletonData, constraintMap, "relativeTarget");

						data.localSource = getValue(constraintMap, "localSource", false);
						data.localTarget = getValue(constraintMap, "localTarget", false);
						data.additive = getValue(constraintMap, "additive", false);
						data.clamp = getValue(constraintMap, "clamp", false);
						data.softness = getValue(constraintMap, "softness", 0);

						let rotate = false, x = false, y = false, scaleX = false, scaleY = false, shearY = false, distance = false,
							direction = false;
						const fromEntries = Object.entries(getValue(constraintMap, "properties", {})) as [string, object][];
						for (const [name, fromEntry] of fromEntries) {
							const from = this.fromProperty(name);
							const fromScale = this.propertyScale(name, scale);
							from.offset = getValue(fromEntry, "offset", 0) * fromScale;
							const toEntries = Object.entries(getValue(fromEntry, "to", {})) as [string, object][];
							for (const [name, toEntry] of toEntries) {
								let toScale = 1;
								let to: ToProperty;
								switch (name) {
									case "rotate": {
										rotate = true;
										to = new ToRotate();
										break;
									}
									case "x": {
										x = true;
										to = new ToX();
										toScale = scale;
										break;
									}
									case "y": {
										y = true;
										to = new ToY();
										toScale = scale;
										break;
									}
									case "scaleX": {
										scaleX = true;
										to = new ToScaleX();
										break;
									}
									case "scaleY": {
										scaleY = true;
										to = new ToScaleY();
										break;
									}
									case "shearY": {
										shearY = true;
										to = new ToShearY();
										break;
									}
									case "distance": {
										distance = true;
										to = new ToDistance();
										toScale = scale;
										break;
									}
									case "direction": {
										direction = true;
										to = new ToDirection();
										break;
									}
									default: throw new Error(`Invalid transform constraint to property: ${name}`);
								}
								to.offset = getValue(toEntry, "offset", 0) * toScale;
								to.max = getValue(toEntry, "max", 1) * toScale;
								to.scale = getValue(toEntry, "scale", 1) * toScale / fromScale;
								from.to.push(to);
							}
							if (from.to.length > 0) data.properties.push(from);
						}

						data.offsets[TransformConstraintData.ROTATION] = getValue(constraintMap, "rotation", 0);
						data.offsets[TransformConstraintData.X] = getValue(constraintMap, "x", 0) * scale;
						data.offsets[TransformConstraintData.Y] = getValue(constraintMap, "y", 0) * scale;
						data.offsets[TransformConstraintData.SCALEX] = getValue(constraintMap, "scaleX", 0);
						data.offsets[TransformConstraintData.SCALEY] = getValue(constraintMap, "scaleY", 0);
						data.offsets[TransformConstraintData.SHEARY] = getValue(constraintMap, "shearY", 0);

						const setup = data.setupPose;
						if (rotate) setup.mixRotate = getValue(constraintMap, "mixRotate", 1);
						if (x) setup.mixX = getValue(constraintMap, "mixX", 1);
						if (y) setup.mixY = getValue(constraintMap, "mixY", x ? setup.mixX : 1);
						if (scaleX) setup.mixScaleX = getValue(constraintMap, "mixScaleX", 1);
						if (scaleY) setup.mixScaleY = getValue(constraintMap, "mixScaleY", scaleX ? setup.mixScaleX : 1);
						if (shearY) setup.mixShearY = getValue(constraintMap, "mixShearY", 1);
						if (distance) setup.mixDistance = getValue(constraintMap, "mixDistance", 1);
						if (direction) setup.mixDirection = getValue(constraintMap, "mixDirection", 1);

						skeletonData.constraints.push(data);
						break;
					}
					case "path": {
						const data = new PathConstraintData(name);
						data.skinRequired = skinRequired;

						for (let ii = 0; ii < constraintMap.bones.length; ii++) {
							const boneName = constraintMap.bones[ii];
							const bone = skeletonData.findBone(boneName);
							if (!bone) throw new Error(`Couldn't find bone ${boneName} for path constraint ${constraintMap.name}.`);
							data.bones.push(bone);
						}

						const slotName: string = constraintMap.slot;
						const slot = skeletonData.findSlot(slotName);
						if (!slot) throw new Error(`Couldn't find slot ${slotName} for path constraint ${constraintMap.name}.`);
						data.slot = slot;

						data.positionMode = Utils.enumValue(PositionMode, getValue(constraintMap, "positionMode", "Percent"));
						data.spacingMode = Utils.enumValue(SpacingMode, getValue(constraintMap, "spacingMode", "Length"));
						data.rotateMode = Utils.enumValue(RotateMode, getValue(constraintMap, "rotateMode", "Tangent"));
						data.offsetRotation = getValue(constraintMap, "rotation", 0);
						const setup = data.setupPose;
						setup.position = getValue(constraintMap, "position", 0);
						if (data.positionMode === PositionMode.Fixed) setup.position *= scale;
						setup.spacing = getValue(constraintMap, "spacing", 0);
						if (data.spacingMode === SpacingMode.Length || data.spacingMode === SpacingMode.Fixed) setup.spacing *= scale;
						setup.mixRotate = getValue(constraintMap, "mixRotate", 1);
						setup.mixX = getValue(constraintMap, "mixX", 1);
						setup.mixY = getValue(constraintMap, "mixY", setup.mixX);

						skeletonData.constraints.push(data);
						break;
					}
					case "physics": {
						const data = new PhysicsConstraintData(name);
						data.skinRequired = skinRequired;

						const boneName: string = constraintMap.bone;
						const bone = skeletonData.findBone(boneName);
						if (bone == null) throw new Error(`Physics bone not found: ${boneName}`);
						data.bone = bone;

						data.x = getValue(constraintMap, "x", 0);
						data.y = getValue(constraintMap, "y", 0);
						data.rotate = getValue(constraintMap, "rotate", 0);
						data.scaleX = getValue(constraintMap, "scaleX", 0);

						const scaleY = getValue(constraintMap, "scaleY", null);
						if (scaleY != null) data.scaleYMode = Utils.enumValue(ScaleYMode, scaleY);

						data.shearX = getValue(constraintMap, "shearX", 0);
						data.limit = getValue(constraintMap, "limit", 5000) * scale;
						data.step = 1 / getValue(constraintMap, "fps", 60);
						const setup = data.setupPose;
						setup.inertia = getValue(constraintMap, "inertia", 0.5);
						setup.strength = getValue(constraintMap, "strength", 100);
						setup.damping = getValue(constraintMap, "damping", 0.85);
						setup.massInverse = 1 / getValue(constraintMap, "mass", 1);
						setup.wind = getValue(constraintMap, "wind", 0);
						setup.gravity = getValue(constraintMap, "gravity", 0);
						setup.mix = getValue(constraintMap, "mix", 1);
						data.inertiaGlobal = getValue(constraintMap, "inertiaGlobal", false);
						data.strengthGlobal = getValue(constraintMap, "strengthGlobal", false);
						data.dampingGlobal = getValue(constraintMap, "dampingGlobal", false);
						data.massGlobal = getValue(constraintMap, "massGlobal", false);
						data.windGlobal = getValue(constraintMap, "windGlobal", false);
						data.gravityGlobal = getValue(constraintMap, "gravityGlobal", false);
						data.mixGlobal = getValue(constraintMap, "mixGlobal", false);

						skeletonData.constraints.push(data);
						break;
					}
					case "slider": {
						const data = new SliderData(name);
						data.skinRequired = skinRequired;

						data.additive = getValue(constraintMap, "additive", false);
						data.loop = getValue(constraintMap, "loop", false);
						data.setupPose.mix = getValue(constraintMap, "mix", 1);

						const boneName: string = constraintMap.bone;
						if (boneName || constraintMap.vertices !== undefined) { // Vertices are read after skins.
							if (boneName) {
								data.bone = skeletonData.findBone(boneName);
								if (data.bone == null) throw new Error(`Slider bone not found: ${boneName}`);
							}
							data.relative = this.bone(skeletonData, constraintMap, "relative");
							const property = constraintMap.property;
							data.property = this.fromProperty(property);
							const propertyScale = this.propertyScale(property, scale);
							data.property.offset = getValue(constraintMap, "from", 0) * propertyScale;
							data.offset = getValue(constraintMap, "to", 0);
							data.scale = getValue(constraintMap, "scale", 1) / propertyScale;
							data.max = getValue(constraintMap, "max", 0);
							data.softness = getValue(constraintMap, "softness", 0);
							data.local = getValue(constraintMap, "local", false);
						} else
							data.setupPose.time = getValue(constraintMap, "time", 0);

						skeletonData.constraints.push(data);
						break;
					}
					case "range": {
						const data = new RangeConstraintData(name);
						data.skinRequired = skinRequired;

						for (let ii = 0; ii < constraintMap.bones.length; ii++) {
							const boneName = constraintMap.bones[ii];
							const bone = skeletonData.findBone(boneName);
							if (!bone) throw new Error(`Range constraint bone not found: ${boneName}`);
							data.bones.push(bone);
						}

						data.relative = this.bone(skeletonData, constraintMap, "relative");
						data.local = getValue(constraintMap, "local", false);

						const setup = data.setupPose;
						setup.mix = getValue(constraintMap, "mix", 1);
						setup.softness = getValue(constraintMap, "softness", 0);
						const limits: number[] = [];
						const propertyEntries = Object.entries(getValue(constraintMap, "properties", {})) as [string, object][];
						for (const [propertyName, entry] of propertyEntries) {
							data.properties.push(this.rangeProperty(propertyName));
							const propertyScale = this.propertyScale(propertyName, scale);
							limits.push(getValue(entry, "min", 0) * propertyScale, getValue(entry, "max", 0) * propertyScale);
						}
						setup.limits = limits;

						skeletonData.constraints.push(data);
						break;
					}
				}
			}
		}

		// Skins.
		if (root.skins) {
			for (let i = 0; i < root.skins.length; i++) {
				const skinMap = root.skins[i]
				const skin = new Skin(skinMap.name);

				if (skinMap.bones) {
					for (let ii = 0; ii < skinMap.bones.length; ii++) {
						const boneName = skinMap.bones[ii];
						const bone = skeletonData.findBone(boneName);
						if (!bone) throw new Error(`Skin bone not found: ${boneName}`);
						skin.bones.push(bone);
					}
				}

				if (skinMap.ik) {
					for (let ii = 0; ii < skinMap.ik.length; ii++) {
						const constraintName = skinMap.ik[ii];
						const constraint = skeletonData.findConstraint(constraintName, IkConstraintData);
						if (!constraint) throw new Error(`Skin IK constraint not found: ${constraintName}`);
						skin.constraints.push(constraint);
					}
				}

				if (skinMap.transform) {
					for (let ii = 0; ii < skinMap.transform.length; ii++) {
						const constraintName = skinMap.transform[ii];
						const constraint = skeletonData.findConstraint(constraintName, TransformConstraintData);
						if (!constraint) throw new Error(`Skin transform constraint not found: ${constraintName}`);
						skin.constraints.push(constraint);
					}
				}

				if (skinMap.path) {
					for (let ii = 0; ii < skinMap.path.length; ii++) {
						const constraintName = skinMap.path[ii];
						const constraint = skeletonData.findConstraint(constraintName, PathConstraintData);
						if (!constraint) throw new Error(`Skin path constraint not found: ${constraintName}`);
						skin.constraints.push(constraint);
					}
				}

				if (skinMap.physics) {
					for (let ii = 0; ii < skinMap.physics.length; ii++) {
						const constraintName = skinMap.physics[ii];
						const constraint = skeletonData.findConstraint(constraintName, PhysicsConstraintData);
						if (!constraint) throw new Error(`Skin physics constraint not found: ${constraintName}`);
						skin.constraints.push(constraint);
					}
				}

				if (skinMap.slider) {
					for (let ii = 0; ii < skinMap.slider.length; ii++) {
						const constraintName = skinMap.slider[ii];
						const constraint = skeletonData.findConstraint(constraintName, SliderData);
						if (!constraint) throw new Error(`Skin slider not found: ${constraintName}`);
						skin.constraints.push(constraint);
					}
				}

				if (skinMap.range) {
					for (let ii = 0; ii < skinMap.range.length; ii++) {
						const constraintName = skinMap.range[ii];
						const constraint = skeletonData.findConstraint(constraintName, RangeConstraintData);
						if (!constraint) throw new Error(`Skin range constraint not found: ${constraintName}`);
						skin.constraints.push(constraint);
					}
				}

				for (const slotName in skinMap.attachments) {
					const slot = skeletonData.findSlot(slotName);
					if (!slot) throw new Error(`Skin slot not found: ${slotName}`);
					const slotMap = skinMap.attachments[slotName];
					for (const entryName in slotMap) {
						const attachment = this.readAttachment(slotMap[entryName], skin, slot.index, entryName, skeletonData);
						if (attachment) skin.setAttachment(slot.index, entryName, attachment);
					}
				}

				const color: string | null = getValue(skinMap, "color", null);
				if (color != null) skin.color.setFromString(color);

				skeletonData.skins.push(skin);
				if (skin.name === "default") skeletonData.defaultSkin = skin;
			}
		}

		// Linked meshes.
		for (let i = 0, n = this.linkedMeshes.length; i < n; i++) {
			const linked = this.linkedMeshes[i];
			const skin = !linked.skin ? skeletonData.defaultSkin : skeletonData.findSkin(linked.skin);
			if (!skin) throw new Error(`Skin not found: ${linked.skin}`);
			const source = skin.getAttachment(linked.sourceIndex, linked.source);
			if (!source) throw new Error(`Source mesh not found: ${linked.source}`);
			linked.mesh.timelineAttachment = linked.inheritTimelines ? source : linked.mesh;
			linked.mesh.setSourceMesh(source as MeshAttachment);
			linked.mesh.updateSequence();
			if (linked.inheritTimelines && linked.slotIndex !== linked.sourceIndex) addTimelineSlot(source, linked.slotIndex);
		}
		this.linkedMeshes.length = 0;

		// Linked shapes.
		for (let i = 0, n = this.linkedShapes.length; i < n; i++) {
			const linked = this.linkedShapes[i];
			const skin = linked.skin == null ? skeletonData.defaultSkin : skeletonData.findSkin(linked.skin);
			if (skin == null) throw new Error(`Skin not found: ${linked.skin}`);
			const sourceAttachment = skin.getAttachment(linked.sourceIndex, linked.source);
			if (sourceAttachment == null) throw new Error(`Source shape not found: ${linked.source}`);
			const source = sourceAttachment as ShapeAttachment;
			const shape = linked.shape;
			shape.setSourceShape(source);
			validateShape(shape, skeletonData);
			shape.modified();
			shape.timelineAttachment = linked.inheritTimelines ? source : shape;
			if (linked.inheritTimelines && linked.slotIndex !== linked.sourceIndex) addTimelineSlot(source, linked.slotIndex);
		}
		this.linkedShapes.length = 0;

		// Vertex sources.
		if (root.constraints) {
			for (const constraintMap of root.constraints) {
				const map = getValue(constraintMap, "vertices", null);
				if (map == null) continue;
				const name = getValue(constraintMap, "name", null);
				switch (getValue(constraintMap, "type", null)) {
					case "transform": {
						// biome-ignore lint/style/noNonNullAssertion: reference runtime
						skeletonData.findConstraint(name, TransformConstraintData)!.vertexSource = this.readVertexSource(
							map, skeletonData);
						break;
					}
					case "slider": {
						// biome-ignore lint/style/noNonNullAssertion: reference runtime
						skeletonData.findConstraint(name, SliderData)!.vertexSource = this.readVertexSource(map,
							skeletonData);
						break;
					}
				}
			}
		}

		// Events.
		if (root.events) {
			for (const eventName in root.events) {
				const eventMap = root.events[eventName];
				const data = new EventData(eventName);
				const setup = data.setupPose;
				setup.intValue = getValue(eventMap, "int", 0);
				setup.floatValue = getValue(eventMap, "float", 0);
				setup.stringValue = getValue(eventMap, "string", "");
				data._audioPath = getValue(eventMap, "audio", null);
				if (data.audioPath) {
					setup.volume = getValue(eventMap, "volume", 1);
					setup.balance = getValue(eventMap, "balance", 0);
				}
				skeletonData.events.push(data);
			}
		}

		// Animations.
		if (root.animations) {
			for (const animationName in root.animations) {
				const animationMap = root.animations[animationName];
				this.readAnimation(animationMap, animationName, skeletonData);
			}
		}

		// Slider animations.
		if (root.constraints) {
			for (const constraintMap of root.constraints) {
				if (constraintMap.type === "slider") {
					const data = skeletonData.findConstraint(constraintMap.name, SliderData);
					const animationName: string = constraintMap.animation;
					const animation = skeletonData.findAnimation(animationName);
					if (!animation) throw new Error(`Slider animation not found: ${animationName}`);
					// biome-ignore lint/style/noNonNullAssertion: reference runtime
					data!.animation = animation;
				}
			}
		}

		return skeletonData;
	}

	private fromProperty (type: string): FromProperty {
		let from: FromProperty;
		switch (type) {
			case "rotate": from = new FromRotate(); break;
			case "x": from = new FromX(); break;
			case "y": from = new FromY(); break;
			case "scaleX": from = new FromScaleX(); break;
			case "scaleY": from = new FromScaleY(); break;
			case "shearY": from = new FromShearY(); break;
			case "distance": from = new FromDistance(); break;
			case "direction": from = new FromDirection(); break;
			default: throw new Error(`Invalid from property: ${type}`);
		}
		return from;
	}

	private rangeProperty (type: string): RangeProperty {
		const values = RangeProperty.values;
		for (let i = 0, n = values.length; i < n; i++)
			if (values[i].name === type) return values[i];
		throw new Error(`Invalid range property: ${type}`);
	}

	private propertyScale (type: string, scale: number) {
		switch (type) {
			case "x":
			case "y":
			case "distance": return scale;
			default: return 1;
		}
	}

	private readVertexSource (map: { slot: string, skin?: string, attachment: string, indices: number[], weights: number[], reference: number[] },
		skeletonData: SkeletonData): VertexSource {
		const slotName = map.slot;
		const slot = skeletonData.findSlot(slotName);
		if (slot == null) throw new Error(`Vertex source slot not found: ${slotName}`);
		const skinName: string | null = getValue(map, "skin", null);
		const skin = skinName == null ? skeletonData.defaultSkin : skeletonData.findSkin(skinName);
		if (skin == null) throw new Error(`Vertex source skin not found: ${skinName}`);
		const attachmentName = map.attachment;
		const attachment = skin.getAttachment(slot.index, attachmentName);
		if (!(attachment instanceof VertexAttachment))
			throw new Error(`Vertex source attachment not found: ${attachmentName}`);
		const source = new VertexSource(slot, attachment);
		const vertices = map.indices;
		if (vertices.length !== 3) throw new Error(`Vertex source requires 3 vertices: ${attachmentName}`);
		Utils.arrayCopy(vertices, 0, source.vertices, 0, 3);
		const weights = map.weights, reference = map.reference;
		source.setWeights(weights[0], weights[1]);
		const scale = this.scale;
		source.setReference(reference[0] * scale, reference[1] * scale, reference[2] * scale, reference[3] * scale);
		source.update();
		return source;
	}

	private bone (skeletonData: SkeletonData, constraintMap: JsonMap, key: string): BoneData | null {
		const name: string | null = getValue(constraintMap, key, null);
		if (name == null) return null;
		const bone = skeletonData.findBone(name);
		if (bone == null) throw new Error(`Constraint ${key} bone not found: ${name}`);
		return bone;
	}

	readAttachment (map: JsonMap, skin: Skin, slotIndex: number, placeholder: string, skeletonData: SkeletonData): Attachment | null {
		const scale = this.scale;
		const name: string = getValue(map, "name", placeholder);

		let attachment: Attachment | null = null;
		switch (getValue(map, "type", "region")) {
			case "region": {
				const path = getValue(map, "path", name);
				const sequence = this.readSequence(getValue(map, "sequence", null));
				const region = this.attachmentLoader.newRegionAttachment(skin, placeholder, name, path, sequence);
				if (!region) return null;
				region.path = path;
				region.x = getValue(map, "x", 0) * scale;
				region.y = getValue(map, "y", 0) * scale;
				region.scaleX = getValue(map, "scaleX", 1);
				region.scaleY = getValue(map, "scaleY", 1);
				region.rotation = getValue(map, "rotation", 0);
				region.width = map.width * scale;
				region.height = map.height * scale;

				const color: string = getValue(map, "color", null);
				if (color) region.color.setFromString(color);

				region.updateSequence();
				attachment = region;
				break;
			}
			case "boundingbox": {
				const box = this.attachmentLoader.newBoundingBoxAttachment(skin, placeholder, name);
				if (!box) return null;
				this.readVertices(map, box, map.vertexCount << 1);

				const color: string = getValue(map, "color", null);
				if (color) box.color.setFromString(color);
				attachment = box;
				break;
			}
			case "mesh":
			case "linkedmesh": {
				const path = getValue(map, "path", name);
				const sequence = this.readSequence(getValue(map, "sequence", null));
				const mesh = this.attachmentLoader.newMeshAttachment(skin, placeholder, name, path, sequence);
				if (!mesh) return null;
				mesh.path = path;

				const color = getValue(map, "color", null);
				if (color) mesh.color.setFromString(color);

				mesh.width = getValue(map, "width", 0) * scale;
				mesh.height = getValue(map, "height", 0) * scale;

				const source: string = getValue(map, "source", null);
				if (source) {
					let sourceIndex = slotIndex;
					const slot = getValue(map, "slot", null);
					if (slot) {
						const sourceSlot = skeletonData.findSlot(slot);
						if (!sourceSlot) throw new Error(`Source mesh slot not found: ${slot}`);
						sourceIndex = sourceSlot.index;
					}
					this.linkedMeshes.push(new LinkedMesh(mesh, getValue(map, "skin", null), slotIndex, sourceIndex, source,
						getValue(map, "timelines", true)));
					attachment = mesh;
					break;
				}

				const uvs: Array<number> = map.uvs;
				this.readVertices(map, mesh, uvs.length);
				mesh.triangles = map.triangles;
				mesh.regionUVs = uvs;

				mesh.edges = getValue(map, "edges", null);
				mesh.hullLength = getValue(map, "hull", 0) * 2;

				mesh.updateSequence();
				attachment = mesh;
				break;
			}
			case "path": {
				const path = this.attachmentLoader.newPathAttachment(skin, placeholder, name);
				if (!path) return null;
				path.closed = getValue(map, "closed", false);
				path.constantSpeed = getValue(map, "constantSpeed", true);

				const vertexCount = map.vertexCount;
				this.readVertices(map, path, vertexCount << 1);

				const lengths: Array<number> = Utils.newArray(vertexCount / 3, 0);
				for (let i = 0; i < map.lengths.length; i++)
					lengths[i] = map.lengths[i] * scale;
				path.lengths = lengths;

				const color: string = getValue(map, "color", null);
				if (color) path.color.setFromString(color);
				attachment = path;
				break;
			}
			case "point": {
				const point = this.attachmentLoader.newPointAttachment(skin, placeholder, name);
				if (!point) return null;
				point.x = getValue(map, "x", 0) * scale;
				point.y = getValue(map, "y", 0) * scale;
				point.rotation = getValue(map, "rotation", 0);

				const color = getValue(map, "color", null);
				if (color) point.color.setFromString(color);
				attachment = point;
				break;
			}
			case "shape": {
				const styles: Style[] = [];
				if (map.styles) {
					for (const styleMap of map.styles)
						styles.push(this.readStyle(styleMap, skeletonData));
				}
				const shape = this.attachmentLoader.newShapeAttachment(skin, placeholder, name, styles);
				if (!shape) return null;

				const color: string | null = getValue(map, "color", null);
				if (color != null) shape.color.setFromString(color);
				const rigid: number[] | null = getValue(map, "rigid", null);
				if (rigid != null) shape.rigidContours = rigid;

				const source: string | null = getValue(map, "source", null);
				if (source != null) {
					let sourceIndex = slotIndex;
					const slot: string | null = getValue(map, "slot", null);
					if (slot != null) {
						const sourceSlot = skeletonData.findSlot(slot);
						if (sourceSlot == null) throw new Error(`Source shape slot not found: ${slot}`);
						sourceIndex = sourceSlot.index;
					}
					this.linkedShapes.push(new LinkedShape(shape, getValue(map, "skin", null), slotIndex, sourceIndex, source,
						getValue(map, "timelines", true)));
					shape.updateStyleBlock();
					attachment = shape;
					break;
				}

				shape.setContours(map.contours);
				const split: number[] | null = getValue(map, "split", null);
				if (split != null && split.length > 0) shape.splitContours = split; // Binary has no empty form.
				shape.controlLength = map.controls;
				this.readVertices(map, shape, map.vertexCount << 1);

				const cubics = getValue(map, "cubics", null);
				if (cubics != null) {
					shape.cubicContours = cubics.contours;
					shape.splits = Utils.toFloatArray(cubics.splits);
					const vertexCount: number = cubics.vertexCount;
					const vertices: number[] = cubics.vertices;
					const weighted: number = getValue(cubics, "weighted", 0);
					if (weighted < 0 || weighted > vertexCount)
						throw new Error(`Invalid weighted vertex count: ${weighted}, vertex count: ${vertexCount}`);
					if (weighted === 0) {
						if (vertices.length !== vertexCount << 1)
							throw new Error(`Invalid vertices length: ${vertices.length} != ${vertexCount << 1}`);
						const scaledVertices = Utils.toFloatArray(vertices);
						if (scale !== 1) {
							for (let i = 0, n = vertices.length; i < n; i++)
								scaledVertices[i] *= scale;
						}
						shape.cubicVertices = scaledVertices;
					} else {
						shape.cubicWeightedVertexCount = weighted << 1;
						const unweighted = (vertexCount - weighted) << 1;
						const weights: number[] = [];
						const bones: number[] = [];
						for (let i = 0; i < unweighted; i++)
							weights.push(vertices[i] * scale);
						for (let i = unweighted, n = vertices.length; i < n;) {
							const boneCount = vertices[i++];
							bones.push(boneCount);
							for (let nn = i + (boneCount << 2); i < nn; i += 4) {
								bones.push(vertices[i]);
								weights.push(vertices[i + 1] * scale);
								weights.push(vertices[i + 2] * scale);
								weights.push(vertices[i + 3]);
							}
						}
						shape.cubicBones = bones;
						shape.cubicVertices = Utils.toFloatArray(weights);
					}
				}

				shape.updateStyleBlock();
				validateShape(shape, skeletonData);
				shape.modified();
				attachment = shape;
				break;
			}
			case "clipping": {
				const clip = this.attachmentLoader.newClippingAttachment(skin, placeholder, name);
				if (!clip) return null;

				const end: string | null = getValue(map, "end", null);
				if (end != null) {
					const slot = skeletonData.findSlot(end);
					if (slot == null) throw new Error(`Clipping end slot not found: ${end}`);
					clip.endSlot = slot;
				}

				clip.convex = getValue(map, "convex", false);
				clip.inverse = getValue(map, "inverse", false);

				this.readVertices(map, clip, map.vertexCount << 1);

				const color: string = getValue(map, "color", null);
				if (color) clip.color.setFromString(color);
				attachment = clip;
				break;
			}
			case "scissor": {
				const scissor = this.attachmentLoader.newScissorAttachment(skin, placeholder, name);
				if (!scissor) return null;

				const end: string | null = getValue(map, "end", null);
				if (end != null) {
					const slot = skeletonData.findSlot(end);
					if (slot == null) throw new Error(`Scissor end slot not found: ${end}`);
					scissor.endSlot = slot;
				}

				scissor.x = getValue(map, "x", 0) * scale;
				scissor.y = getValue(map, "y", 0) * scale;
				scissor.setWidth(map.width * scale);
				scissor.setHeight(map.height * scale);

				const color: string | null = getValue(map, "color", null);
				if (color != null) scissor.color.setFromString(color);
				attachment = scissor;
				break;
			}
		}

		if (attachment != null) {
			const groupsMap: string[] | null = getValue(map, "groups", null);
			if (groupsMap != null) { // Empty means no groups, absent inherits the slot's.
				const groups: GroupData[] = [];
				for (const entry of groupsMap) {
					const group = skeletonData.findGroup(entry);
					if (group == null) throw new Error(`Attachment group not found: ${entry}, attachment: ${name}`);
					groups.push(group);
				}
				attachment.groups = groups;
			}
		}
		return attachment;
	}

	private readStyle (map: JsonMap, skeletonData: SkeletonData): Style {
		const scale = this.scale;
		let style: Style;
		if (getValue(map, "type", "fill") === "stroke") {
			const stroke = new Stroke();
			stroke.setWidth(getValue(map, "width", 1) * scale);
			stroke.join = Utils.enumValue(Join, getValue(map, "join", "miter"));
			stroke.cap = Utils.enumValue(Cap, getValue(map, "cap", "butt"));
			stroke.align = Utils.enumValue(Align, getValue(map, "align", "center"));
			stroke.setMiterLimit(getValue(map, "miterLimit", 4));
			const dashMap = getValue(map, "dash", null);
			if (dashMap != null) {
				const dash = new Dash();
				const pattern: number[] = [...dashMap.pattern]; // A copy, so scaling doesn't change the JSON.
				if (scale !== 1) {
					for (let i = 0, n = pattern.length; i < n; i++)
						pattern[i] *= scale;
				}
				dash.pattern = pattern;
				dash.phase = getValue(dashMap, "phase", 0) * scale;
				dash.fit = getValue(dashMap, "fit", false);
				stroke.dash = dash;
			}
			const taperMap = getValue(map, "taper", null);
			if (taperMap != null) {
				const taper = new Taper();
				const relative: boolean = getValue(taperMap, "relative", true);
				const lengthScale = relative ? 1 : scale;
				taper.relative = relative;
				taper.startLength = getValue(taperMap, "startLength", 0.25) * lengthScale;
				taper.endLength = getValue(taperMap, "endLength", 0.25) * lengthScale;
				taper.startWidth = getValue(taperMap, "startWidth", 0);
				taper.endWidth = getValue(taperMap, "endWidth", 0);
				taper.startEase = getValue(taperMap, "startEase", 1);
				taper.endEase = getValue(taperMap, "endEase", 1);
				stroke.taper = taper;
			}
			style = stroke;
		} else
			style = new Fill();
		style.name = getValue(map, "name", "");
		style.setVisible(getValue(map, "visible", true));
		style.local = getValue(map, "local", true);
		const color: string | null = getValue(map, "color", null);
		if (color != null) style.color.setFromString(color);

		const trimMap = getValue(map, "trim", null);
		if (trimMap != null) {
			const trim = new Trim();
			trim.start = getValue(trimMap, "start", 0);
			trim.end = getValue(trimMap, "end", 1);
			trim.offset = getValue(trimMap, "offset", 0);
			trim.sequential = getValue(trimMap, "sequential", false);
			style.trim = trim;
		}

		const blend: string | null = getValue(map, "blend", null);
		if (blend != null) style.setBlend(Utils.enumValue(BlendMode, blend));

		let paintMap = getValue(map, "gradient", null);
		if (paintMap != null) {
			const paint = new Paint();
			paint.type = Utils.enumValue(PaintType, getValue(paintMap, "type", "linear"));
			paint.tile = Utils.enumValue(Tile, getValue(paintMap, "tile", "clamp"));
			paint.offset = getValue(paintMap, "offset", 0);
			paint.stops = paintMap.stops;
			paint.anchor = paintMap.anchor;
			style.gradient = paint;
		}
		paintMap = getValue(map, "texture", null);
		if (paintMap != null) {
			const paint = new Paint();
			paint.type = PaintType.Texture;
			paint.tileX = Utils.enumValue(Tile, getValue(paintMap, "tileX", "clamp"));
			paint.tileY = Utils.enumValue(Tile, getValue(paintMap, "tileY", "clamp"));
			paint.offsetX = getValue(paintMap, "offsetX", 0);
			paint.offsetY = getValue(paintMap, "offsetY", 0);
			paint.anchor = paintMap.anchor;
			paint.path = paintMap.path;
			paint.sequence = this.readSequence(getValue(paintMap, "sequence", null));
			style.texture = paint;
		}
		const featherMap = getValue(map, "feather", null);
		if (featherMap != null) {
			const feather = new Feather();
			feather.strength = getValue(featherMap, "strength", 10) * scale;
			feather.inner = getValue(featherMap, "inner", false);
			feather.anchor = featherMap.anchor;
			style.feather = feather;
		}
		const contours: number[] | null = getValue(map, "contours", null);
		if (contours != null) style.setContours(contours);
		style.rotated = getValue(map, "rotated", false);
		const bone: string | null = getValue(map, "bone", null);
		if (bone != null) {
			const boneData = skeletonData.findBone(bone);
			if (boneData == null) throw new Error(`Style bone not found: ${bone}`);
			style.setBone(boneData.index);
		}
		return style;
	}

	readSequence (map: object | null) {
		if (map == null) return new Sequence(1, false);
		const sequence = new Sequence(getValue(map, "count", 0), true);
		sequence.start = getValue(map, "start", 1);
		sequence.digits = getValue(map, "digits", 0);
		sequence.setupIndex = getValue(map, "setup", 0);
		return sequence;
	}

	readVertices (map: JsonMap, attachment: VertexAttachment, verticesLength: number) {
		const scale = this.scale;
		attachment.worldVerticesLength = verticesLength;
		const vertices: Array<number> = map.vertices;
		const weighted: number = getValue(map, "weighted", 0);
		if (weighted === 0) {
			if (verticesLength !== vertices.length)
				throw new Error(`Invalid vertices length: ${vertices.length} != ${verticesLength}`);
			const scaledVertices = Utils.toFloatArray(vertices);
			if (scale !== 1) {
				for (let i = 0, n = vertices.length; i < n; i++)
					scaledVertices[i] *= scale;
			}
			attachment.vertices = scaledVertices;
			return;
		}
		if (weighted < 0 || weighted > verticesLength >> 1)
			throw new Error(`Invalid weighted vertex count: ${weighted}, vertex count: ${verticesLength >> 1}`);
		attachment.weightedVertexCount = weighted << 1;
		const unweighted = verticesLength - (weighted << 1);
		const weights: number[] = [];
		const bones: number[] = [];
		for (let i = 0; i < unweighted; i++)
			weights.push(vertices[i] * scale);
		let i = unweighted;
		for (let ii = 0; ii < weighted; ii++) {
			const boneCount = vertices[i++];
			bones.push(boneCount);
			let influence = false;
			for (let nn = i + (boneCount << 2); i < nn; i += 4) {
				bones.push(vertices[i]);
				weights.push(vertices[i + 1] * scale);
				weights.push(vertices[i + 2] * scale);
				weights.push(vertices[i + 3]);
				if (vertices[i + 3] !== 0) influence = true;
			}
			if (!influence) throw new Error("Weighted vertex has no influence.");
		}
		if (i !== vertices.length) throw new Error(`Invalid weighted vertices: ${i} != ${vertices.length}`);
		attachment.setBones(bones);
		attachment.vertices = Utils.toFloatArray(weights);
	}

	readAnimation (map: JsonMap, name: string, skeletonData: SkeletonData) {
		const scale = this.scale;
		const timelines: Timeline[] = [];

		// Slot timelines.
		if (map.slots) {
			for (const slotName in map.slots) {
				const slotMap = map.slots[slotName];
				const slot = skeletonData.findSlot(slotName);
				if (!slot) throw new Error(`Slot not found: ${slotName}`);
				for (const timelineName in slotMap) {
					const timelineMap = slotMap[timelineName];
					if (!timelineMap?.[0]) continue;

					const frames = timelineMap.length;
					switch (timelineName) {
						case "attachment": {
							const timeline = new AttachmentTimeline(frames, slot.index);
							for (let frame = 0; frame < frames; frame++) {
								const keyMap = timelineMap[frame];
								timeline.setFrame(frame, getValue(keyMap, "time", 0), getValue(keyMap, "name", null));
							}
							timelines.push(timeline);
							break;
						}
						case "rgba": readColorTimeline(timelines, timelineMap, new SlotRGBATimeline(frames, frames << 2, slot.index), 4); break;
						case "rgb": readColorTimeline(timelines, timelineMap, new SlotRGBTimeline(frames, frames * 3, slot.index), 3); break;
						case "alpha": readTimeline1(timelines, timelineMap, new SlotAlphaTimeline(frames, frames, slot.index), 0, 1); break;
						case "blend": readBlendTimeline(timelines, timelineMap, new SlotBlendTimeline(frames, frames, slot.index)); break;
						case "rgba2": readColorTimeline(timelines, timelineMap, new SlotRGBA2Timeline(frames, frames * 7, slot.index), 7); break;
						case "rgb2": readColorTimeline(timelines, timelineMap, new SlotRGB2Timeline(frames, frames * 6, slot.index), 6); break;
					}
				}
			}
		}

		// Group timelines.
		if (map.groups) {
			for (const groupName in map.groups) {
				const groupMap = map.groups[groupName];
				const group = skeletonData.findGroup(groupName);
				if (!group) throw new Error(`Group not found: ${groupName}`);
				for (const timelineName in groupMap) {
					const timelineMap = groupMap[timelineName];
					if (!timelineMap?.[0]) continue;

					const frames = timelineMap.length;
					switch (timelineName) {
						case "rgba": readColorTimeline(timelines, timelineMap, new GroupRGBATimeline(frames, frames << 2, group.index), 4); break;
						case "rgb": readColorTimeline(timelines, timelineMap, new GroupRGBTimeline(frames, frames * 3, group.index), 3); break;
						case "alpha": readTimeline1(timelines, timelineMap, new GroupAlphaTimeline(frames, frames, group.index), 0, 1); break;
						case "blend": readBlendTimeline(timelines, timelineMap, new GroupBlendTimeline(frames, frames, group.index)); break;
						case "rgba2": readColorTimeline(timelines, timelineMap, new GroupRGBA2Timeline(frames, frames * 7, group.index), 7); break;
						case "rgb2": readColorTimeline(timelines, timelineMap, new GroupRGB2Timeline(frames, frames * 6, group.index), 6); break;
						case "clip": readTimeline(timelines, timelineMap, new GroupClipTimeline(frames, frames << 1, group.index),
							[0.5, 1], 1, -1, "threshold", "softness");
							break;
					}
				}
			}
		}

		// Bone timelines.
		if (map.bones) {
			for (const boneName in map.bones) {
				const boneMap = map.bones[boneName];
				const bone = skeletonData.findBone(boneName);
				if (!bone) throw new Error(`Bone not found: ${boneName}`);
				for (const timelineName in boneMap) {
					const timelineMap = boneMap[timelineName];
					if (!timelineMap?.[0]) continue;

					const frames = timelineMap.length;
					switch (timelineName) {
						case "rotate": readTimeline1(timelines, timelineMap, new RotateTimeline(frames, frames, bone.index), 0, 1); break;
						case "translate": readTimeline(timelines, timelineMap,
							new TranslateTimeline(frames, frames << 1, bone.index), [0, 0], scale, -1, "x", "y");
							break;
						case "translatex": readTimeline1(timelines, timelineMap, new TranslateXTimeline(frames, frames, bone.index), 0, scale); break;
						case "translatey": readTimeline1(timelines, timelineMap, new TranslateYTimeline(frames, frames, bone.index), 0, scale); break;
						case "scale": readTimeline(timelines, timelineMap,
							new ScaleTimeline(frames, frames << 1, bone.index), [1, 1], 1, -1, "x", "y");
							break;
						case "scalex": readTimeline1(timelines, timelineMap, new ScaleXTimeline(frames, frames, bone.index), 1, 1); break;
						case "scaley": readTimeline1(timelines, timelineMap, new ScaleYTimeline(frames, frames, bone.index), 1, 1); break;
						case "shear": readTimeline(timelines, timelineMap,
							new ShearTimeline(frames, frames << 1, bone.index), [0, 0], 1, -1, "x", "y");
							break;
						case "shearx": readTimeline1(timelines, timelineMap, new ShearXTimeline(frames, frames, bone.index), 0, 1); break;
						case "sheary": readTimeline1(timelines, timelineMap, new ShearYTimeline(frames, frames, bone.index), 0, 1); break;
						case "inherit": {
							const timeline = new InheritTimeline(frames, bone.index);
							for (let frame = 0; frame < frames; frame++) {
								const keyMap = timelineMap[frame];
								timeline.setFrame(frame, getValue(keyMap, "time", 0),
									Utils.enumValue(Inherit, getValue(keyMap, "inherit", "normal")));
							}
							timelines.push(timeline);
							break;
						}
					}
				}
			}
		}

		// IK constraint timelines.
		if (map.ik) {
			for (const constraintName in map.ik) {
				const timelineMap = map.ik[constraintName];
				let keyMap = timelineMap[0];
				if (!keyMap) continue;
				const constraint = skeletonData.findConstraint(constraintName, IkConstraintData);
				if (!constraint) throw new Error(`IK constraint not found: ${constraintName}`);
				const timeline = new IkConstraintTimeline(timelineMap.length, timelineMap.length << 1,
					skeletonData.constraints.indexOf(constraint));
				let time = getValue(keyMap, "time", 0);
				let mix = getValue(keyMap, "mix", 1), softness = getValue(keyMap, "softness", 0) * scale;
				for (let frame = 0, bezier = 0; ; frame++) {
					timeline.setFrame(frame, time, mix, softness, getValue(keyMap, "bendPositive", true) ? 1 : -1,
						getValue(keyMap, "compress", false), getValue(keyMap, "stretch", false));
					const nextMap = timelineMap[frame + 1];
					if (!nextMap) {
						timeline.shrink(bezier);
						break;
					}
					const time2 = getValue(nextMap, "time", 0);
					const mix2 = getValue(nextMap, "mix", 1), softness2 = getValue(nextMap, "softness", 0) * scale;
					const curve = keyMap.curve;
					if (curve) {
						bezier = readCurve(curve, timeline, bezier, frame, 0, 0, time, time2, mix, mix2, 1);
						bezier = readCurve(curve, timeline, bezier, frame, 1, 1, time, time2, softness, softness2, scale);
					}
					time = time2;
					mix = mix2;
					softness = softness2;
					keyMap = nextMap;
				}
				timelines.push(timeline);
			}
		}

		// Transform constraint timelines.
		if (map.transform) {
			for (const constraintName in map.transform) {
				const timelineMap = map.transform[constraintName];
				if (!timelineMap[0]) continue;
				const constraint = skeletonData.findConstraint(constraintName, TransformConstraintData);
				if (!constraint) throw new Error(`Transform constraint not found: ${constraintName}`);
				readTimeline(timelines, timelineMap,
					new TransformConstraintTimeline(timelineMap.length, timelineMap.length * 8,
						skeletonData.constraints.indexOf(constraint)),
					[1, 1, NaN, 1, NaN, 1, 1, 1], 1, constraint.mapped(), "mixRotate", "mixX", "mixY",
					"mixScaleX", "mixScaleY", "mixShearY", "mixDistance", "mixDirection");
			}
		}

		// Path constraint timelines.
		if (map.path) {
			for (const constraintName in map.path) {
				const constraintMap = map.path[constraintName];
				const constraint = skeletonData.findConstraint(constraintName, PathConstraintData);
				if (!constraint) throw new Error(`Path constraint not found: ${constraintName}`);
				const index = skeletonData.constraints.indexOf(constraint);
				for (const timelineName in constraintMap) {
					const timelineMap = constraintMap[timelineName];
					if (!timelineMap[0]) continue;

					const frames = timelineMap.length;
					switch (timelineName) {
						case "position": {
							const timeline = new PathConstraintPositionTimeline(frames, frames, index);
							readTimeline1(timelines, timelineMap, timeline, 0, constraint.positionMode === PositionMode.Fixed ? scale : 1);
							break;
						}
						case "spacing": {
							const timeline = new PathConstraintSpacingTimeline(frames, frames, index);
							readTimeline1(timelines, timelineMap, timeline, 0,
								constraint.spacingMode === SpacingMode.Length || constraint.spacingMode === SpacingMode.Fixed ? scale : 1);
							break;
						}
						case "mix": readTimeline(timelines, timelineMap, new PathConstraintMixTimeline(frames, frames * 3, index),
							[1, 1, NaN], 1, -1, "mixRotate", "mixX", "mixY");
							break;
					}
				}
			}
		}

		// Physics constraint timelines.
		if (map.physics) {
			for (const constraintName in map.physics) {
				const constraintMap = map.physics[constraintName];
				let index = -1;
				if (constraintName.length > 0) {
					const constraint = skeletonData.findConstraint(constraintName, PhysicsConstraintData);
					if (!constraint) throw new Error(`Physics constraint not found: ${constraintName}`);
					index = skeletonData.constraints.indexOf(constraint);
				}
				for (const timelineName in constraintMap) {
					const timelineMap = constraintMap[timelineName];
					if (!timelineMap[0]) continue;

					const frames = timelineMap.length;
					let timeline: CurveTimeline1;
					let defaultValue = 0;
					switch (timelineName) {
						case "reset": {
							const resetTimeline = new PhysicsConstraintResetTimeline(frames, index);
							for (let frame = 0; frame < frames; frame++)
								resetTimeline.setFrame(frame, getValue(timelineMap[frame], "time", 0));
							timelines.push(resetTimeline);
							continue;
						}
						case "inertia": timeline = new PhysicsConstraintInertiaTimeline(frames, frames, index); break;
						case "strength": timeline = new PhysicsConstraintStrengthTimeline(frames, frames, index); break;
						case "damping": timeline = new PhysicsConstraintDampingTimeline(frames, frames, index); break;
						case "mass": timeline = new PhysicsConstraintMassTimeline(frames, frames, index); break;
						case "wind": timeline = new PhysicsConstraintWindTimeline(frames, frames, index); break;
						case "gravity": timeline = new PhysicsConstraintGravityTimeline(frames, frames, index); break;
						case "mix": {
							defaultValue = 1;
							timeline = new PhysicsConstraintMixTimeline(frames, frames, index);
							break;
						}
						default: continue;
					}
					readTimeline1(timelines, timelineMap, timeline, defaultValue, 1);
				}
			}
		}

		// Slider timelines.
		if (map.slider) {
			for (const constraintName in map.slider) {
				const constraintMap = map.slider[constraintName];
				const constraint = skeletonData.findConstraint(constraintName, SliderData);
				if (!constraint) throw new Error(`Slider not found: ${constraintName}`);
				const index = skeletonData.constraints.indexOf(constraint);
				for (const timelineName in constraintMap) {
					const timelineMap = constraintMap[timelineName];
					if (!timelineMap[0]) continue;

					const frames = timelineMap.length;
					switch (timelineName) {
						case "time": readTimeline1(timelines, timelineMap, new SliderTimeline(frames, frames, index), 1, 1); break;
						case "mix": readTimeline1(timelines, timelineMap, new SliderMixTimeline(frames, frames, index), 1, 1); break;
					}
				}
			}
		}

		// Range constraint timelines.
		if (map.range) {
			for (const constraintName in map.range) {
				const constraintMap = map.range[constraintName];
				const constraint = skeletonData.findConstraint(constraintName, RangeConstraintData);
				if (!constraint) throw new Error(`Range constraint not found: ${constraintName}`);
				const index = skeletonData.constraints.indexOf(constraint);
				for (const timelineName in constraintMap) {
					const timelineMap = constraintMap[timelineName];
					if (!timelineMap[0]) continue;

					const frames = timelineMap.length;
					switch (timelineName) {
						case "mix": readTimeline1(timelines, timelineMap, new RangeConstraintMixTimeline(frames, frames, index), 1, 1); break;
						case "limits": {
							const propertyCount = constraint.properties.length, values = 1 + (propertyCount << 1);
							const timeline = new RangeConstraintTimeline(frames, frames * values, index, propertyCount);
							const names = new Array<string>(values);
							const scales = new Array<number>(values);
							names[0] = "softness";
							scales[0] = 1;
							const properties = constraint.properties;
							for (let i = 0, v = 1; i < propertyCount; i++, v += 2) {
								const propertyName = properties[i].name;
								names[v] = `${propertyName}Min`;
								names[v + 1] = `${propertyName}Max`;
								scales[v] = scales[v + 1] = this.propertyScale(propertyName, scale);
							}
							readTimelineScales(timelines, timelineMap, timeline, names, scales);
							break;
						}
					}
				}
			}
		}

		// Attachment timelines.
		if (map.attachments) {
			for (const skinName in map.attachments) {
				const attachmentsMap = map.attachments[skinName];
				const skin = skeletonData.findSkin(skinName);
				if (!skin) throw new Error(`Skin not found: ${skinName}`);
				for (const slotName in attachmentsMap) {
					const slotMap = attachmentsMap[slotName];
					const slot = skeletonData.findSlot(slotName);
					if (!slot) throw new Error(`Attachment slot not found: ${slotName}`);
					for (const attachmentName in slotMap) {
						const attachmentMap = slotMap[attachmentName];
						const attachment = skin.getAttachment(slot.index, attachmentName);
						if (attachment == null) continue; // Declined by the attachment loader.
						for (const timelineName in attachmentMap) {
							const timelineMap = attachmentMap[timelineName];
							switch (timelineName) {
								case "deform": {
									let keyMap = timelineMap[0];
									if (!keyMap) continue;
									const frames = timelineMap.length;
									const vertexAttachment = attachment as VertexAttachment;
									const vertices = vertexAttachment.vertices;
									const deformLength = vertexAttachment.deformLength;
									const split = vertexAttachment.unweightedVertexCount;
									const unweighted = split === deformLength;

									const timeline = new DeformTimeline(frames, frames, slot.index, vertexAttachment);
									let time = getValue(keyMap, "time", 0);
									for (let frame = 0, bezier = 0; ; frame++) {
										let deform: NumberArrayLike;
										const verticesValue: Array<number> | null = getValue(keyMap, "vertices", null);
										if (verticesValue == null) {
											if (unweighted)
												deform = vertices;
											else {
												deform = Utils.newFloatArray(deformLength);
												Utils.arrayCopy(vertices, 0, deform, 0, split);
											}
										} else {
											deform = Utils.newFloatArray(deformLength);
											const start: number = getValue(keyMap, "offset", 0);
											Utils.arrayCopy(verticesValue, 0, deform, start, verticesValue.length);
											if (scale !== 1) {
												for (let i = start, n = i + verticesValue.length; i < n; i++)
													deform[i] *= scale;
											}
											for (let i = 0; i < split; i++)
												deform[i] += vertices[i];
										}

										timeline.setFrame(frame, time, deform);
										const nextMap = timelineMap[frame + 1];
										if (!nextMap) {
											timeline.shrink(bezier);
											break;
										}
										const time2 = getValue(nextMap, "time", 0);
										const curve = keyMap.curve;
										if (curve) bezier = readCurve(curve, timeline, bezier, frame, 0, 0, time, time2, 0, 1, 1);
										time = time2;
										keyMap = nextMap;
									}
									timelines.push(timeline);
									break;
								}
								case "scissor": {
									if (!timelineMap[0]) continue;
									const frames = timelineMap.length;
									readTimeline(timelines, timelineMap,
										new ScissorTimeline(frames, frames << 1, slot.index, attachment as ScissorAttachment), [0, 0],
										scale, -1, "width", "height");
									break;
								}
								case "sequence": {
									const frames = timelineMap.length;
									const timeline = new SequenceTimeline(frames, slot.index, attachment);
									let lastDelay = 0;
									for (let frame = 0; frame < frames; frame++) {
										const keyMap = timelineMap[frame];
										const delay = getValue(keyMap, "delay", lastDelay);
										timeline.setFrame(frame, getValue(keyMap, "time", 0),
											SequenceMode[getValue(keyMap, "mode", "hold")] as unknown as number, getValue(keyMap, "index", 0), delay);
										lastDelay = delay;
									}
									timelines.push(timeline);
									break;
								}
								case "styles": {
									const shape = attachment as ShapeAttachment;
									for (const styleName in timelineMap) {
										const styleMap = timelineMap[styleName];
										const style = shape.findStyle(styleName);
										if (style == null) throw new Error(`Style not found: ${styleName}`);
										for (const propertyName in styleMap) {
											const propMap = styleMap[propertyName];
											if (!propMap[0]) continue;
											const frameCount = propMap.length;
											switch (propertyName) {
												case "visible": {
													const timeline = new StyleBoolTimeline(frameCount, slot.index, shape,
														styleBlockIndex(shape, style.blockIndex + Style.VISIBLE, 1));
													for (let frame = 0; frame < frameCount; frame++) {
														const keyMap = propMap[frame];
														timeline.setFrame(frame, getValue(keyMap, "time", 0), getValue(keyMap, "value", true));
													}
													timelines.push(timeline);
													break;
												}
												case "color": readColorTimeline(timelines, propMap, new StyleColorTimeline(frameCount,
													frameCount << 2, slot.index, shape, styleBlockIndex(shape, style.blockIndex + Style.R, 4)), 4);
													break;
												case "gradient": {
													let blockIndex = group(style, style.blockGradient, "gradient") + Style.GRADIENT_STOPS;
													// biome-ignore lint/style/noNonNullAssertion: group checks the style has a gradient
													const count = style.gradient!.stops.length;
													blockIndex = styleBlockIndex(shape, blockIndex, count);
													readStyleArrayTimeline(timelines, propMap,
														new StyleArrayTimeline(frameCount, frameCount, slot.index, shape, blockIndex, count), 0, scale);
													break;
												}
												case "dashPattern": {
													const stroke = strokeStyle(style);
													if (stroke.dash == null) throw new Error(`Stroke has no dash: ${style.name}`);
													const count = stroke.dash.pattern.length;
													const blockIndex = styleBlockIndex(shape, stroke.blockDash + Stroke.DASH_PATTERN, count);
													const timeline = new StyleArrayTimeline(frameCount, frameCount, slot.index, shape, blockIndex, count);
													readStyleArrayTimeline(timelines, propMap, timeline, count, scale);
													break;
												}
												case "taper": {
													const stroke = strokeStyle(style);
													if (stroke.taper == null) throw new Error(`Stroke has no taper: ${style.name}`);
													const count = Stroke.TAPER_END_EASE + 1;
													const blockIndex = styleBlockIndex(shape, stroke.blockTaper, count);
													const timeline = new StyleArrayTimeline(frameCount, frameCount, slot.index, shape, blockIndex, count);
													readStyleArrayTimeline(timelines, propMap, timeline,
														stroke.taper.relative ? 0 : Stroke.TAPER_END_LENGTH + 1, scale);
													break;
												}
												case "sequenceIndex": {
													const blockIndex = group(style, style.blockTexture, "texture") + Style.TEXTURE_SEQUENCE;
													const timeline = new StyleSequenceTimeline(frameCount, slot.index, shape,
														styleBlockIndex(shape, blockIndex, 1));
													let lastDelay = 0;
													for (let frame = 0; frame < frameCount; frame++) {
														const keyMap = propMap[frame];
														const delay = getValue(keyMap, "delay", lastDelay);
														timeline.setFrame(frame, getValue(keyMap, "time", 0),
															SequenceMode[getValue(keyMap, "mode", "hold")] as unknown as number, getValue(keyMap, "index", 0), delay);
														lastDelay = delay;
													}
													timelines.push(timeline);
													break;
												}
												default: {
													let blockIndex = 0;
													let valueScale = 1, defaultValue = 0;
													switch (propertyName) {
														case "width":
															blockIndex = strokeStyle(style).blockIndex + Stroke.WIDTH;
															valueScale = scale;
															break;
														case "miterLimit": blockIndex = strokeStyle(style).blockIndex + Stroke.MITER_LIMIT; break;
														case "dashPhase":
															blockIndex = group(style, strokeStyle(style).blockDash, "dash") + Stroke.DASH_PHASE;
															valueScale = scale;
															break;
														case "trimStart": blockIndex = group(style, style.blockTrim, "trim") + Style.TRIM_START; break;
														case "trimEnd":
															blockIndex = group(style, style.blockTrim, "trim") + Style.TRIM_END;
															defaultValue = 1;
															break;
														case "trimOffset": blockIndex = group(style, style.blockTrim, "trim") + Style.TRIM_OFFSET; break;
														case "featherStrength":
															blockIndex = group(style, style.blockFeather, "feather");
															valueScale = scale;
															break;
														case "gradientOffset":
															blockIndex = group(style, style.blockGradient, "gradient") + Style.GRADIENT_OFFSET;
															break;
														case "textureOffsetX":
															blockIndex = group(style, style.blockTexture, "texture") + Style.TEXTURE_OFFSET_X;
															break;
														case "textureOffsetY":
															blockIndex = group(style, style.blockTexture, "texture") + Style.TEXTURE_OFFSET_Y;
															break;
														default: throw new Error(`Invalid style property: ${propertyName}`);
													}
													blockIndex = styleBlockIndex(shape, blockIndex, 1);
													const timeline = new StyleTimeline1(frameCount, frameCount, slot.index, shape, blockIndex);
													readTimeline1(timelines, propMap, timeline, defaultValue, valueScale);
												}
											}
										}
									}
									break;
								}
							}
						}
					}
				}
			}
		}

		// Draw order timeline.
		if (map.drawOrder) {
			const timeline = new DrawOrderTimeline(map.drawOrder.length);
			const slotCount = skeletonData.slots.length;
			let frame = 0;
			for (const keyMap of (map.drawOrder as DrawOrderKeysType[]))
				timeline.setFrame(frame++, getValue(keyMap, "time", 0), readDrawOrder(skeletonData, keyMap, slotCount, null));
			timelines.push(timeline);
		}

		// Draw order folder timelines.
		if (map.drawOrderFolder) {
			for (const timelineMap of map.drawOrderFolder) {
				const slotEntries = getValue(timelineMap, "slots", []) as string[];
				const folderSlots = new Array<number>(slotEntries.length);
				let ii = 0;
				for (const slotEntry of slotEntries) {
					const slot = skeletonData.findSlot(slotEntry);
					if (!slot) throw new Error(`Draw order folder slot not found: ${slotEntry}`);
					folderSlots[ii++] = slot.index;
				}

				const keys = getValue(timelineMap, "keys", []) as DrawOrderKeysType[];
				const timeline = new DrawOrderFolderTimeline(keys.length, folderSlots, skeletonData.slots.length);
				let frame = 0;
				for (const keyMap of keys)
					timeline.setFrame(frame++, getValue(keyMap, "time", 0),
						readDrawOrder(skeletonData, keyMap, folderSlots.length, folderSlots));
				timelines.push(timeline);
			}
		}

		// Event timeline.
		if (map.events) {
			const timeline = new EventTimeline(map.events.length);
			let frame = 0;
			for (let i = 0; i < map.events.length; i++, frame++) {
				const keyMap = map.events[i];
				const data = skeletonData.findEvent(keyMap.name);
				if (!data) throw new Error(`Event not found: ${keyMap.name}`);
				const setup = data.setupPose;
				const event = new Event(Utils.toSinglePrecision(getValue(keyMap, "time", 0)), data);
				event.intValue = getValue(keyMap, "int", setup.intValue);
				event.floatValue = getValue(keyMap, "float", setup.floatValue);
				event.stringValue = getValue(keyMap, "string", setup.stringValue);
				if (event.data.audioPath) {
					event.volume = getValue(keyMap, "volume", setup.volume);
					event.balance = getValue(keyMap, "balance", setup.balance);
				}
				timeline.setFrame(frame, event);
			}
			timelines.push(timeline);
		}

		let duration = 0;
		for (let i = 0, n = timelines.length; i < n; i++)
			duration = Math.max(duration, timelines[i].getDuration());

		const animation = new Animation(name, timelines, duration);

		const color: string | null = getValue(map, "color", null);
		if (color != null) animation.color.setFromString(color);

		skeletonData.animations.push(animation);
	}
}

class LinkedMesh {
	source: string; skin: string | null;
	slotIndex: number; sourceIndex: number;
	mesh: MeshAttachment;
	inheritTimelines: boolean;

	constructor (mesh: MeshAttachment, skin: string | null, slotIndex: number, sourceIndex: number, source: string,
		inheritTimelines: boolean) {
		this.mesh = mesh;
		this.skin = skin;
		this.slotIndex = slotIndex;
		this.sourceIndex = sourceIndex;
		this.source = source;
		this.inheritTimelines = inheritTimelines;
	}
}

class LinkedShape {
	source: string; skin: string | null;
	slotIndex: number; sourceIndex: number;
	shape: ShapeAttachment;
	inheritTimelines: boolean;

	constructor (shape: ShapeAttachment, skin: string | null, slotIndex: number, sourceIndex: number, source: string,
		inheritTimelines: boolean) {
		this.shape = shape;
		this.skin = skin;
		this.slotIndex = slotIndex;
		this.sourceIndex = sourceIndex;
		this.source = source;
		this.inheritTimelines = inheritTimelines;
	}
}

// biome-ignore lint/suspicious/noExplicitAny: it is any until we define a schema
type JsonMap = any;
type CurveType = number[] | string;
type DrawOrderKeysType = { time?: number, offsets?: { slot: string, offset: number }[] };

/** @param scaled The number of leading values that are lengths, scaled by the skeleton scale. */
function readStyleArrayTimeline (timelines: Array<Timeline>, keys: JsonMap[], timeline: StyleArrayTimeline, scaled: number,
	scale: number) {
	let keyMap = keys[0];
	let time: number = getValue(keyMap, "time", 0);
	for (let frame = 0, bezier = 0; ; frame++) {
		const values = Utils.toFloatArray(keyMap.values);
		if (scale !== 1) {
			for (let i = 0; i < scaled; i++)
				values[i] *= scale;
		}
		timeline.setFrame(frame, time, values);
		const nextMap = keys[frame + 1];
		if (!nextMap) {
			timeline.shrink(bezier);
			break;
		}
		const time2: number = getValue(nextMap, "time", 0);
		const curve: CurveType | undefined = keyMap.curve;
		if (curve) bezier = readCurve(curve, timeline, bezier, frame, 0, 0, time, time2, 0, 1, 1);
		time = time2;
		keyMap = nextMap;
	}
	timelines.push(timeline);
}

function readColorTimeline (timelines: Array<Timeline>, keys: JsonMap[], timeline: CurveTimeline, n: number) {
	const frames = timeline.frames;
	const entries = n + 1;
	let keyMap = keys[0];
	frames[0] = getValue(keyMap, "time", 0);
	color(keyMap, frames, 1, n);
	for (let frame = 0, f = 0, bezier = 0; ; frame++, f += entries) {
		const nextMap = keys[frame + 1];
		if (!nextMap) {
			timeline.shrink(bezier);
			break;
		}
		const nf = f + entries;
		frames[nf] = getValue(nextMap, "time", 0);
		color(nextMap, frames, nf + 1, n);
		const curve: CurveType | undefined = keyMap.curve;
		if (curve) {
			const time = frames[f], time2 = frames[nf];
			for (let i = 1; i <= n; i++)
				bezier = readCurve(curve, timeline, bezier, frame, i - 1, i - 1, time, time2, frames[f + i], frames[nf + i], 1);
		}
		keyMap = nextMap;
	}
	timelines.push(timeline);
}

function readBlend (map: JsonMap, pose: BlendPose) {
	pose.blendMode = Utils.enumValue(BlendMode, getValue(map, "blend", "normal"));
	pose.blendFallback = Utils.enumValue(BlendMode, getValue(map, "blendFallback", "normal"));
	pose.blendSpill = getValue(map, "blendSpill", false);
	pose.blendAmount = getValue(map, "blendAmount", 1);
}

function readBlendTimeline (timelines: Array<Timeline>, keys: JsonMap[], timeline: BlendTimeline) {
	let keyMap = keys[0];
	let time: number = getValue(keyMap, "time", 0), amount: number = getValue(keyMap, "amount", 1);
	for (let frame = 0, bezier = 0; ; frame++) {
		timeline.setFrame(frame, time, Utils.enumValue(BlendMode, getValue(keyMap, "mode", "normal")),
			Utils.enumValue(BlendMode, getValue(keyMap, "fallback", "normal")), getValue(keyMap, "spill", false), amount);
		const nextMap = keys[frame + 1];
		if (!nextMap) {
			timeline.shrink(bezier);
			break;
		}
		const time2: number = getValue(nextMap, "time", 0), amount2: number = getValue(nextMap, "amount", 1);
		const curve: CurveType | undefined = keyMap.curve;
		if (curve) bezier = readCurve(curve, timeline, bezier, frame, 0, 0, time, time2, amount, amount2, 1);
		time = time2;
		amount = amount2;
		keyMap = nextMap;
	}
	timelines.push(timeline);
}

function readTimeline1 (timelines: Array<Timeline>, keys: JsonMap[], timeline: CurveTimeline1, defaultValue: number, scale: number) {
	readTimeline(timelines, keys, timeline, [defaultValue], scale, -1, "value");
}

/** @param defaults The value for each name when a key doesn't have it. NaN uses the previous value, eg `mixY` defaults to
 *           `mixX`.
 * @param mapped A bit for each name whose value is read. The others are left 0. */
function readTimeline (timelines: Array<Timeline>, keys: JsonMap[], timeline: CurveTimeline, defaults: number[], scale: number,
	mapped: number, ...names: string[]) {
	const frames = timeline.frames;
	const n = names.length, entries = n + 1;
	let keyMap = keys[0];
	frames[0] = getValue(keyMap, "time", 0);
	values(keyMap, frames, 1, names, defaults, scale, mapped);
	for (let frame = 0, f = 0, bezier = 0; ; frame++, f += entries) {
		const nextMap = keys[frame + 1];
		if (!nextMap) {
			timeline.shrink(bezier);
			break;
		}
		const nf = f + entries;
		frames[nf] = getValue(nextMap, "time", 0);
		values(nextMap, frames, nf + 1, names, defaults, scale, mapped);
		const curve: CurveType | undefined = keyMap.curve;
		if (curve) {
			const time = frames[f], time2 = frames[nf];
			for (let i = 1, index = 0; i <= n; i++) {
				if ((mapped & (1 << (i - 1))) !== 0) {
					bezier = readCurve(curve, timeline, bezier, frame, i - 1, index++, time, time2, frames[f + i], frames[nf + i],
						scale);
				} else if (typeof curve !== "string")
					timeline.setBezier(bezier++, frame, i - 1, time, 0, time, 0, time2, 0, time2, 0);
			}
		}
		keyMap = nextMap;
	}
	timelines.push(timeline);
}

/** Reads a timeline with a scale for each value. Missing values are 0. */
function readTimelineScales (timelines: Array<Timeline>, keys: JsonMap[], timeline: CurveTimeline, names: string[],
	scales: number[]) {
	const frames = timeline.frames;
	const n = names.length, entries = n + 1;
	for (let k = 0, f = 0; k < keys.length; k++, f += entries) {
		const entry = keys[k];
		frames[f] = getValue(entry, "time", 0);
		for (let i = 0; i < n; i++)
			frames[f + 1 + i] = getValue(entry, names[i], 0) * scales[i];
	}
	let bezier = 0;
	for (let frame = 0, f = 0; frame < keys.length - 1; frame++, f += entries) {
		const curve: CurveType | undefined = keys[frame].curve;
		if (!curve) continue;
		const time = frames[f], time2 = frames[f + entries];
		for (let i = 1; i <= n; i++) {
			bezier = readCurve(curve, timeline, bezier, frame, i - 1, i - 1, time, time2, frames[f + i], frames[f + entries + i],
				scales[i - 1]);
		}
	}
	timeline.shrink(bezier);
	timelines.push(timeline);
}

/** @param folderSlots Slot names are resolved to positions within this array. If null, slot indices are used as positions. */
function readDrawOrder (skeletonData: SkeletonData, keys: DrawOrderKeysType, slotCount: number, folderSlots: number[] | null): number[] | null {
	const changes = keys.offsets;
	if (!changes) return null; // Setup draw order.
	const drawOrder = new Array<number>(slotCount).fill(-1);
	const unchanged = new Array<number>(slotCount - changes.length);
	let originalIndex = 0, unchangedIndex = 0;
	for (const offsetMap of changes) {
		const slot = skeletonData.findSlot(offsetMap.slot);
		if (slot == null) throw new Error(`Draw order slot not found: ${offsetMap.slot}`);
		let index = 0;
		if (!folderSlots)
			index = slot.index;
		else {
			index = -1;
			for (let i = 0; i < slotCount; i++) {
				if (folderSlots[i] === slot.index) {
					index = i;
					break;
				}
			}
			if (index === -1) throw new Error(`Slot not in folder: ${offsetMap.slot}`);
		}
		// Collect unchanged items.
		while (originalIndex !== index)
			unchanged[unchangedIndex++] = originalIndex++;
		// Set changed items.
		drawOrder[originalIndex + offsetMap.offset] = originalIndex++;
	}
	// Collect remaining unchanged items.
	while (originalIndex < slotCount)
		unchanged[unchangedIndex++] = originalIndex++;
	// Fill in unchanged items.
	for (let i = slotCount - 1; i >= 0; i--)
		if (drawOrder[i] === -1) drawOrder[i] = unchanged[--unchangedIndex];
	return drawOrder;
}

/** @param index The curve's index in the curve array. */
function readCurve (curve: CurveType, timeline: CurveTimeline, bezier: number, frame: number, value: number, index: number,
	time1: number, time2: number, value1: number, value2: number, scale: number) {
	if (typeof curve === "string") {
		if (curve === "stepped") timeline.setStepped(frame);
		return bezier;
	}
	const i = index << 2;
	const cx1 = curve[i];
	const cy1 = curve[i + 1] * scale;
	const cx2 = curve[i + 2];
	const cy2 = curve[i + 3] * scale;
	timeline.setBezier(bezier, frame, value, time1, value1, cx1, cy1, cx2, cy2, time2, value2);
	return bezier + 1;
}

function styleBlockIndex (shape: ShapeAttachment, blockIndex: number, count: number): number {
	if (blockIndex < 0 || blockIndex + count > shape.getSetupBlock().length)
		throw new Error(`Invalid style timeline block index: ${blockIndex}, shape: ${shape.name}`);
	return blockIndex;
}

function group (style: Style, blockIndex: number, name: string): number {
	if (blockIndex === -1) throw new Error(`Style has no ${name}: ${style.name}`);
	return blockIndex;
}

function strokeStyle (style: Style): Stroke {
	if (!(style instanceof Stroke)) throw new Error(`Style is not a stroke: ${style.name}`);
	return style;
}

function color (keyMap: JsonMap, frames: NumberArrayLike, f: number, n: number) {
	if (n > 4) {
		hex(keyMap.light, frames, f, n - 3);
		hex(keyMap.dark, frames, f + n - 3, 3);
	} else
		hex(keyMap.color, frames, f, n);
}

function hex (color: string, frames: NumberArrayLike, f: number, n: number) {
	for (let i = 0, c = 0; i < n; i++, c += 2)
		frames[f + i] = parseInt(color.substring(c, c + 2), 16) / 255;
}

function values (keyMap: JsonMap, frames: NumberArrayLike, f: number, names: string[], defaults: number[], scale: number,
	mapped: number) {
	for (let i = 0, n = names.length; i < n; i++) {
		if ((mapped & (1 << i)) === 0) continue;
		let defaultValue = defaults[i];
		if (Number.isNaN(defaultValue)) // Previous value, eg mixY defaults to mixX, or 1 when the previous isn't mapped.
			defaultValue = (mapped & (1 << (i - 1))) !== 0 ? frames[f + i - 1] : 1;
		frames[f + i] = getValue(keyMap, names[i], defaultValue) * scale;
	}
}

function addTimelineSlot (source: Attachment, slotIndex: number) {
	const slots = source.timelineSlots;
	for (const existing of slots)
		if (existing === slotIndex) return;
	source.timelineSlots = [...slots, slotIndex];
}

/** Throws when shape data is out of range: contours, control length, contour lists, style bones, anchors, or a style block
 * over the timeline block index limit. Rendering doesn't check them. */
function validateShape (shape: ShapeAttachment, skeletonData: SkeletonData) {
	const name = shape.name;
	const shapeContours = shape.getContours();
	const count = shapeContours.length, controlLength = shape.controlLength, length = shape.worldVerticesLength;
	if (controlLength < 0 || (controlLength & 1) !== 0 || controlLength > length)
		throw new Error(`Invalid control length: ${controlLength}, shape: ${name}`);
	for (let i = 0, previous = -1; i < count; i++) {
		const start = shapeContours[i] >> 1;
		if (start <= previous || (start & 1) !== 0 || start >= controlLength)
			throw new Error(`Invalid contour: ${shapeContours[i]}, shape: ${name}`);
		previous = start;
	}
	const styles = shape.styles;
	for (let i = 0, n = styles.length; i < n; i++) {
		const style = styles[i];
		const contours = style.getContours();
		if (contours) {
			const invalid = invalidContour(contours, count);
			if (invalid !== -1) throw new Error(
				`Invalid style contour: ${contours[invalid]}, style: ${style.name}, shape: ${name}`);
		}
		const bone = style.getBone();
		if (bone < -1 || bone >= skeletonData.bones.length)
			throw new Error(`Invalid style bone: ${bone}, style: ${style.name}, shape: ${name}`);
		const gradient = style.gradient;
		if (gradient)
			validateAnchor(gradient.anchor, gradient.type === PaintType.FocalRadial ? 6 : 4, length, style, name);
		const texture = style.texture;
		if (texture) validateAnchor(texture.anchor, 6, length, style, name);
		const feather = style.feather;
		if (feather) validateAnchor(feather.anchor, 4, length, style, name);
	}
	if (shape.getSetupBlock().length > 32768) // Timeline property IDs keep 15 bits of block indices.
		throw new Error(`Style block too large: ${shape.getSetupBlock().length}, shape: ${name}`);
	const rigid = shape.rigidContours;
	if (rigid) {
		const invalid = invalidContour(rigid, count);
		if (invalid !== -1)
			throw new Error(`Invalid rigid contour: ${rigid[invalid]}, shape: ${name}`);
	}
	const split = shape.splitContours;
	if (split) {
		const invalid = invalidContour(split, count);
		if (invalid !== -1)
			throw new Error(`Invalid split contour: ${split[invalid]}, shape: ${name}`);
	}
}

function validateAnchor (anchor: number, floats: number, length: number, style: Style, name: string) {
	if (anchor < 0 || (anchor & 1) !== 0 || anchor + floats > length)
		throw new Error(`Invalid anchor: ${anchor}, style: ${style.name}, shape: ${name}`);
}

/** Returns the index of the first entry that isn't ascending, unique, and below the count, else -1. */
function invalidContour (contours: number[], count: number): number {
	for (let i = 0, previous = -1; i < contours.length; i++) {
		const c = contours[i];
		if (c <= previous || c >= count) return i;
		previous = c;
	}
	return -1;
}

// biome-ignore lint/suspicious/noExplicitAny: it is any until we define a schema
function getValue (map: any, property: string, defaultValue: any) {
	return map[property] !== undefined ? map[property] : defaultValue;
}
