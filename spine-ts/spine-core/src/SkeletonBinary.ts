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

import { Animation, AttachmentTimeline, type BlendTimeline, type CurveTimeline, DeformTimeline, DrawOrderFolderTimeline, DrawOrderTimeline, EventTimeline, GroupAlphaTimeline, GroupBlendTimeline, GroupClipTimeline, GroupRGB2Timeline, GroupRGBA2Timeline, GroupRGBATimeline, GroupRGBTimeline, IkConstraintTimeline, InheritTimeline, PathConstraintMixTimeline, PathConstraintPositionTimeline, PathConstraintSpacingTimeline, PhysicsConstraintDampingTimeline, PhysicsConstraintGravityTimeline, PhysicsConstraintInertiaTimeline, PhysicsConstraintMassTimeline, PhysicsConstraintMixTimeline, PhysicsConstraintResetTimeline, PhysicsConstraintStrengthTimeline, PhysicsConstraintWindTimeline, RangeConstraintMixTimeline, RangeConstraintTimeline, RotateTimeline, ScaleTimeline, ScaleXTimeline, ScaleYTimeline, ScissorTimeline, SequenceTimeline, ShearTimeline, ShearXTimeline, ShearYTimeline, SliderMixTimeline, SliderTimeline, SlotAlphaTimeline, SlotBlendTimeline, SlotRGB2Timeline, SlotRGBA2Timeline, SlotRGBATimeline, SlotRGBTimeline, StyleArrayTimeline, StyleBoolTimeline, StyleColorTimeline, StyleSequenceTimeline, StyleTimeline1, type Timeline, TransformConstraintTimeline, TranslateTimeline, TranslateXTimeline, TranslateYTimeline } from "./Animation.js";
import type { Attachment } from "./attachments/Attachment.js";
import type { AttachmentLoader } from "./attachments/AttachmentLoader.js";
import { AttachmentType } from "./attachments/AttachmentType.js";
import type { MeshAttachment } from "./attachments/MeshAttachment.js";
import type { ScissorAttachment } from "./attachments/ScissorAttachment.js";
import { Sequence, SequenceModeValues } from "./attachments/Sequence.js";
import { VertexAttachment } from "./attachments/VertexAttachment.js";
import { BlendMode } from "./BlendMode.js";
import type { BlendPose } from "./BlendPose.js";
import { BoneData } from "./BoneData.js";
import { ScaleYMode } from "./ConstraintData.js";
import { Event } from "./Event.js";
import { EventData } from "./EventData.js";
import { GroupData } from "./GroupData.js";
import { IkConstraintData } from "./IkConstraintData.js";
import { PathConstraintData, PositionMode, SpacingMode } from "./PathConstraintData.js";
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
import { Paint, PaintType } from "./vector/Paint.js";
import type { ShapeAttachment } from "./vector/ShapeAttachment.js";
import { Dash, Stroke, Taper } from "./vector/Stroke.js";
import { Trim } from "./vector/Trim.js";
import type { Style } from "./vector/Style.js";

/** Loads skeleton data in the Spine binary format.
 *
 * See [Spine binary format](https://esotericsoftware.com/spine-binary-format) and
 * [JSON and binary data](https://esotericsoftware.com/spine-loading-skeleton-data#JSON-and-binary-data) in the Spine
 * Runtimes Guide. */
export class SkeletonBinary extends SkeletonLoader {
	private readonly linkedMeshes = [] as LinkedMesh[];
	private readonly linkedShapes = [] as LinkedShape[];

	constructor (attachmentLoader: AttachmentLoader) {
		super(attachmentLoader);
	}

	readSkeletonData (binary: Uint8Array | ArrayBuffer): SkeletonData {
		const scale = this.scale;

		const input = new BinaryInput(binary);
		const skeletonData = new SkeletonData();

		skeletonData.hash = readHash(input);
		skeletonData.version = input.readString();
		if (skeletonData.version === "") skeletonData.version = null;
		this.checkVersion(skeletonData.version);
		skeletonData.x = input.readFloat();
		skeletonData.y = input.readFloat();
		skeletonData.width = input.readFloat();
		skeletonData.height = input.readFloat();
		skeletonData.referenceScale = input.readFloat() * scale;

		const nonessential = input.readBoolean();
		if (nonessential) {
			skeletonData.fps = input.readFloat();
			skeletonData.imagesPath = input.readString();
			skeletonData.audioPath = input.readString();
			input.readBoolean(); // Images enabled, not used by the runtime.
			input.readBoolean(); // Audio enabled, not used by the runtime.
		}

		let n = 0;

		// Strings.
		n = input.readInt(true);
		for (let i = 0; i < n; i++) {
			// biome-ignore lint/style/noNonNullAssertion: reference runtime
			input.strings.push(input.readString()!);
		}

		// Bones.
		const bones = skeletonData.bones;
		n = input.readInt(true);
		for (let i = 0; i < n; i++) {
			const name = input.readString();
			if (name == null) throw new Error("Bone name must not be null.");
			const parent = i === 0 ? null : bones[input.readInt(true)];
			const data = new BoneData(i, name, parent);
			const setup = data.setupPose;
			setup.rotation = input.readFloat();
			setup.x = input.readFloat() * scale;
			setup.y = input.readFloat() * scale;
			setup.scaleX = input.readFloat();
			setup.scaleY = input.readFloat();
			setup.shearX = input.readFloat();
			setup.shearY = input.readFloat();
			setup.inherit = input.readByte();
			data.length = input.readFloat() * scale;
			data.skinRequired = input.readBoolean();
			if (nonessential) {
				Color.rgba8888ToColor(data.color, input.readInt32());
				data.icon = input.readString() ?? undefined;
				data.iconSize = input.readFloat();
				data.iconRotation = input.readFloat();
				data.visible = input.readBoolean();
			}
			bones.push(data);
		}

		// Groups.
		const groups = skeletonData.groups;
		n = input.readInt(true);
		for (let i = 0; i < n; i++) {
			const name = input.readString();
			if (name == null) throw new Error("Group name must not be null.");
			const data = new GroupData(i, name);
			const flags = input.readByte();
			data.combine = (flags & 1) !== 0;
			if ((flags & 2) !== 0) Color.rgba8888ToColor(data.setupPose.color, input.readInt32());
			if ((flags & 4) !== 0) Color.rgb888ToColor(data.setupPose.darkColor = new Color(), input.readInt32());
			data.clipInverse = (flags & 8) !== 0;
			data.visible = (flags & 16) === 0;
			data.clipLuminance = (flags & 32) !== 0;
			if ((flags & 64) !== 0) {
				data.setupPose.clipThreshold = input.readFloat();
				data.setupPose.clipSoftness = input.readFloat();
			}
			if ((flags & 128) !== 0) readBlend(input, data.setupPose, input.readByte());
			groups.push(data);
		}

		// Slots.
		const slots = skeletonData.slots;
		n = input.readInt(true);
		for (let i = 0; i < n; i++) {
			const slotName = input.readString();
			if (slotName == null) throw new Error("Slot name must not be null.");
			const boneData = bones[input.readInt(true)];
			const data = new SlotData(i, slotName, boneData);
			Color.rgba8888ToColor(data.setupPose.color, input.readInt32());

			const darkColor = input.readInt32();
			if (darkColor !== -1) Color.rgb888ToColor(data.setupPose.darkColor = new Color(), darkColor);

			data.attachmentName = input.readStringRef();
			const flags = input.readByte();
			data.visible = (flags & 32) === 0;
			readBlend(input, data.setupPose, flags);

			for (let ii = 0, nn = input.readInt(true); ii < nn; ii++)
				data.groups.push(groups[input.readInt(true)]);

			slots.push(data);
		}

		// Group clip sources.
		for (let i = 0, nn = groups.length; i < nn; i++) {
			const source = input.readInt(true);
			if (source === 0) continue;
			if ((source & 1) !== 0)
				groups[i].setClipSlot(slots[source >> 1]);
			else
				groups[i].setClipGroup(groups[(source >> 1) - 1]);
		}

		// Constraints.
		const constraints = skeletonData.constraints;
		const constraintCount = input.readInt(true);
		for (let i = 0; i < constraintCount; i++) {
			const name = input.readString();
			if (name == null) throw new Error("Constraint data name must not be null.");
			switch (input.readByte()) {
				case CONSTRAINT_IK: {
					const data = new IkConstraintData(name);
					for (let ii = 0, nn = input.readInt(true); ii < nn; ii++)
						data.bones.push(bones[input.readInt(true)]);
					data.target = bones[input.readInt(true)];
					const flags = input.readByte();
					data.skinRequired = (flags & 1) !== 0;
					if ((flags & 2) !== 0) data.scaleYMode = input.readUnsignedByte();
					const setup = data.setupPose;
					setup.bendDirection = (flags & 4) !== 0 ? -1 : 1;
					setup.compress = (flags & 8) !== 0;
					setup.stretch = (flags & 16) !== 0;
					if ((flags & 32) !== 0) setup.mix = (flags & 64) !== 0 ? input.readFloat() : 1;
					if ((flags & 128) !== 0) setup.softness = input.readFloat() * scale;
					constraints.push(data);
					break;
				}
				case CONSTRAINT_TRANSFORM: {
					const data = new TransformConstraintData(name);
					for (let ii = 0, nn = input.readInt(true); ii < nn; ii++)
						data.bones.push(bones[input.readInt(true)]);
					data.source = readOptionalBone(input, bones); // Null for a vertex source, which is read after skins.
					data.relativeSource = readOptionalBone(input, bones);
					data.relativeTarget = readOptionalBone(input, bones);
					let flags = input.readByte();
					data.skinRequired = (flags & 1) !== 0;
					data.localSource = (flags & 2) !== 0;
					data.localTarget = (flags & 4) !== 0;
					data.additive = (flags & 8) !== 0;
					data.clamp = (flags & 16) !== 0;
					if ((flags & 32) !== 0) data.softness = input.readFloat();
					for (let ii = 0, nn = input.readInt(true); ii < nn; ii++) {
						let fromScale = 1;
						let from: FromProperty;
						switch (input.readByte()) {
							case 0: from = new FromRotate(); break;
							case 1: {
								fromScale = scale;
								from = new FromX();
								break;
							}
							case 2: {
								fromScale = scale;
								from = new FromY();
								break;
							}
							case 3: from = new FromScaleX(); break;
							case 4: from = new FromScaleY(); break;
							case 5: from = new FromShearY(); break;
							case 6: {
								fromScale = scale;
								from = new FromDistance();
								break;
							}
							case 7: from = new FromDirection(); break;
							default: throw new Error("Invalid transform constraint from property.");
						}
						from.offset = input.readFloat() * fromScale;
						for (let t = 0, tn = input.readByte(); t < tn; t++) {
							let toScale = 1;
							let to: ToProperty;
							switch (input.readByte()) {
								case 0: to = new ToRotate(); break;
								case 1: {
									toScale = scale;
									to = new ToX();
									break;
								}
								case 2: {
									toScale = scale;
									to = new ToY();
									break;
								}
								case 3: to = new ToScaleX(); break;
								case 4: to = new ToScaleY(); break;
								case 5: to = new ToShearY(); break;
								case 6: {
									toScale = scale;
									to = new ToDistance();
									break;
								}
								case 7: to = new ToDirection(); break;
								default: throw new Error("Invalid transform constraint to property.");
							}
							to.offset = input.readFloat() * toScale;
							to.max = input.readFloat() * toScale;
							to.scale = input.readFloat() * toScale / fromScale;
							from.to.push(to);
						}
						data.properties.push(from);
					}
					flags = input.readByte();
					if ((flags & 1) !== 0) data.offsets[TransformConstraintData.ROTATION] = input.readFloat();
					if ((flags & 2) !== 0) data.offsets[TransformConstraintData.X] = input.readFloat() * scale;
					if ((flags & 4) !== 0) data.offsets[TransformConstraintData.Y] = input.readFloat() * scale;
					if ((flags & 8) !== 0) data.offsets[TransformConstraintData.SCALEX] = input.readFloat();
					if ((flags & 16) !== 0) data.offsets[TransformConstraintData.SCALEY] = input.readFloat();
					if ((flags & 32) !== 0) data.offsets[TransformConstraintData.SHEARY] = input.readFloat();
					flags = input.readByte();
					const setup = data.setupPose;
					if ((flags & 1) !== 0) setup.mixRotate = input.readFloat();
					if ((flags & 2) !== 0) setup.mixX = input.readFloat();
					if ((flags & 4) !== 0) setup.mixY = input.readFloat();
					if ((flags & 8) !== 0) setup.mixScaleX = input.readFloat();
					if ((flags & 16) !== 0) setup.mixScaleY = input.readFloat();
					if ((flags & 32) !== 0) setup.mixShearY = input.readFloat();
					if ((flags & 64) !== 0) setup.mixDistance = input.readFloat();
					if ((flags & 128) !== 0) setup.mixDirection = input.readFloat();
					constraints.push(data);
					break;
				}
				case CONSTRAINT_PATH: {
					const data = new PathConstraintData(name);
					for (let ii = 0, nn = input.readInt(true); ii < nn; ii++)
						data.bones.push(bones[input.readInt(true)]);
					data.slot = slots[input.readInt(true)];
					const flags = input.readByte();
					data.skinRequired = (flags & 1) !== 0;
					data.positionMode = (flags >> 1) & 0b1;
					data.spacingMode = (flags >> 2) & 0b11;
					data.rotateMode = (flags >> 4) & 0b11;
					if ((flags & 128) !== 0) data.offsetRotation = input.readFloat();
					const setup = data.setupPose;
					setup.position = input.readFloat();
					if (data.positionMode === PositionMode.Fixed) setup.position *= scale;
					setup.spacing = input.readFloat();
					if (data.spacingMode === SpacingMode.Length || data.spacingMode === SpacingMode.Fixed) setup.spacing *= scale;
					setup.mixRotate = input.readFloat();
					setup.mixX = input.readFloat();
					setup.mixY = input.readFloat();
					constraints.push(data);
					break;
				}
				case CONSTRAINT_PHYSICS: {
					const data = new PhysicsConstraintData(name);
					data.bone = bones[input.readInt(true)];
					let flags = input.readByte();
					data.skinRequired = (flags & 1) !== 0;
					if ((flags & 2) !== 0) data.x = input.readFloat();
					if ((flags & 4) !== 0) data.y = input.readFloat();
					if ((flags & 8) !== 0) data.rotate = input.readFloat();
					if ((flags & 16) !== 0) {
						let scaleX = input.readFloat();
						if (scaleX < -2) {
							data.scaleYMode = ScaleYMode.Volume;
							scaleX = -2 - scaleX;
						} else if (scaleX < 0) {
							data.scaleYMode = ScaleYMode.Uniform;
							scaleX = -1 - scaleX;
						}
						data.scaleX = scaleX;
					}
					if ((flags & 32) !== 0) data.shearX = input.readFloat();
					data.limit = ((flags & 64) !== 0 ? input.readFloat() : 5000) * scale;
					data.step = 1 / input.readUnsignedByte();
					const setup = data.setupPose;
					setup.inertia = input.readFloat();
					setup.strength = input.readFloat();
					setup.damping = input.readFloat();
					setup.massInverse = (flags & 128) !== 0 ? input.readFloat() : 1;
					setup.wind = input.readFloat();
					setup.gravity = input.readFloat();
					flags = input.readByte();
					if ((flags & 1) !== 0) data.inertiaGlobal = true;
					if ((flags & 2) !== 0) data.strengthGlobal = true;
					if ((flags & 4) !== 0) data.dampingGlobal = true;
					if ((flags & 8) !== 0) data.massGlobal = true;
					if ((flags & 16) !== 0) data.windGlobal = true;
					if ((flags & 32) !== 0) data.gravityGlobal = true;
					if ((flags & 64) !== 0) data.mixGlobal = true;
					setup.mix = (flags & 128) !== 0 ? input.readFloat() : 1;
					constraints.push(data);
					break;
				}
				case CONSTRAINT_SLIDER: {
					const data = new SliderData(name);
					const flags = input.readByte();
					data.skinRequired = (flags & 1) !== 0;
					data.loop = (flags & 2) !== 0;
					data.additive = (flags & 4) !== 0;
					if ((flags & 8) !== 0) data.setupPose.time = input.readFloat();
					if ((flags & 16) !== 0) data.setupPose.mix = (flags & 32) !== 0 ? input.readFloat() : 1;
					if ((flags & 64) !== 0) {
						data.local = (flags & 128) !== 0;
						data.bone = readOptionalBone(input, bones); // Null for a vertex source, which is read after skins.
						data.relative = readOptionalBone(input, bones);
						const offset = input.readFloat();
						let propertyScale = 1;
						let property: FromProperty;
						switch (input.readByte()) {
							case 0: property = new FromRotate(); break;
							case 1: {
								propertyScale = scale;
								property = new FromX();
								break;
							}
							case 2: {
								propertyScale = scale;
								property = new FromY();
								break;
							}
							case 3: property = new FromScaleX(); break;
							case 4: property = new FromScaleY(); break;
							case 5: property = new FromShearY(); break;
							case 6: {
								propertyScale = scale;
								property = new FromDistance();
								break;
							}
							case 7: property = new FromDirection(); break;
							default: throw new Error("Invalid slider property.");
						}
						data.property = property;
						property.offset = offset * propertyScale;
						data.offset = input.readFloat();
						data.scale = input.readFloat() / propertyScale;
						data.max = input.readFloat();
						data.softness = input.readFloat();
					}
					constraints.push(data);
					break;
				}
				case CONSTRAINT_RANGE: {
					const data = new RangeConstraintData(name);
					for (let ii = 0, nn = input.readInt(true); ii < nn; ii++)
						data.bones.push(bones[input.readInt(true)]);
					data.relative = readOptionalBone(input, bones);
					const flags = input.readByte();
					data.skinRequired = (flags & 1) !== 0;
					data.local = (flags & 2) !== 0;
					const setup = data.setupPose;
					setup.mix = (flags & 4) !== 0 ? input.readFloat() : 1;
					if ((flags & 8) !== 0) setup.softness = input.readFloat();
					const nn = input.readInt(true);
					const limits = new Array<number>(nn << 1);
					for (let ii = 0, l = 0; ii < nn; ii++, l += 2) {
						const property = RangeProperty.values[input.readByte()];
						data.properties.push(property);
						const propertyScale = this.rangeScale(property);
						limits[l] = input.readFloat() * propertyScale;
						limits[l + 1] = input.readFloat() * propertyScale;
					}
					setup.limits = limits;
					constraints.push(data);
					break;
				}
			}
		}

		// Default skin.
		const defaultSkin = this.readSkin(input, skeletonData, true, nonessential);
		if (defaultSkin != null) {
			skeletonData.defaultSkin = defaultSkin;
			skeletonData.skins.push(defaultSkin);
		}

		// Skins.
		n = input.readInt(true);
		for (let i = 0; i < n; i++) {
			const skin = this.readSkin(input, skeletonData, false, nonessential);
			if (skin == null) throw new Error("readSkin() should not have returned null.");
			skeletonData.skins.push(skin);
		}

		// Linked meshes.
		for (let i = 0, nn = this.linkedMeshes.length; i < nn; i++) {
			const linked = this.linkedMeshes[i];
			const skin = skeletonData.skins[linked.skinIndex];
			// biome-ignore lint/style/noNonNullAssertion: reference runtime
			const source = skin.getAttachment(linked.sourceIndex, linked.source!);
			if (source == null) throw new Error(`Source mesh not found: ${linked.source}`);
			linked.mesh.timelineAttachment = linked.inheritTimelines ? source : linked.mesh;
			linked.mesh.setSourceMesh(source as MeshAttachment);
			linked.mesh.updateSequence();
		}
		this.linkedMeshes.length = 0;

		// Linked shapes.
		for (let i = 0, nn = this.linkedShapes.length; i < nn; i++) {
			const linked = this.linkedShapes[i];
			const skin = skeletonData.skins[linked.skinIndex];
			// biome-ignore lint/style/noNonNullAssertion: reference runtime
			const sourceAttachment = skin.getAttachment(linked.sourceIndex, linked.source!);
			if (sourceAttachment == null) throw new Error(`Source shape not found: ${linked.source}`);
			const source = sourceAttachment as ShapeAttachment;
			const shape = linked.shape;
			shape.setSourceShape(source);
			shape.modified();
			shape.timelineAttachment = linked.inheritTimelines ? source : shape;
		}
		this.linkedShapes.length = 0;

		// Vertex sources.
		for (let i = 0; i < constraintCount; i++) {
			const data = constraints[i];
			if (data instanceof TransformConstraintData) {
				if (data.source == null) data.vertexSource = this.readVertexSource(input, skeletonData);
			} else if (data instanceof SliderData && data.property != null && data.bone == null)
				data.vertexSource = this.readVertexSource(input, skeletonData);
		}

		// Events.
		n = input.readInt(true);
		for (let i = 0; i < n; i++) {
			const eventName = input.readString();
			if (eventName == null) throw new Error("Event data name must not be null.");
			const data = new EventData(eventName);
			const setup = data.setupPose;
			setup.intValue = input.readInt(false);
			setup.floatValue = input.readFloat();
			setup.stringValue = input.readString();
			data._audioPath = input.readString();
			if (data.audioPath != null) {
				setup.volume = input.readFloat();
				setup.balance = input.readFloat();
			}
			skeletonData.events.push(data);
		}

		// Animations.
		const animations = skeletonData.animations;
		n = input.readInt(true);
		for (let i = 0; i < n; i++) {
			const animationName = input.readString();
			if (animationName == null) throw new Error("Animation name must not be null.");
			animations.push(this.readAnimation(input, animationName, skeletonData, nonessential));
		}

		for (let i = 0; i < constraintCount; i++) {
			const constraint = constraints[i];
			if (constraint instanceof SliderData) constraint.animation = animations[input.readInt(true)];
		}

		return skeletonData;
	}

	private readSkin (input: BinaryInput, skeletonData: SkeletonData, defaultSkin: boolean, nonessential: boolean): Skin | null {
		let skin: Skin;
		let slotCount = 0;
		if (defaultSkin) {
			slotCount = input.readInt(true);
			if (slotCount === 0) return null;
			skin = new Skin("default");
		} else {
			const skinName = input.readString();
			if (skinName == null) throw new Error("Skin name must not be null.");
			skin = new Skin(skinName);

			if (nonessential) Color.rgba8888ToColor(skin.color, input.readInt32());

			for (let i = 0, n = input.readInt(true); i < n; i++)
				skin.bones.push(skeletonData.bones[input.readInt(true)]);

			for (let i = 0, n = input.readInt(true); i < n; i++)
				skin.constraints.push(skeletonData.constraints[input.readInt(true)]);

			slotCount = input.readInt(true);
		}

		for (let i = 0; i < slotCount; i++) {
			const slotIndex = input.readInt(true);
			for (let ii = 0, nn = input.readInt(true); ii < nn; ii++) {
				const placeholder = input.readStringRef();
				if (placeholder == null) throw new Error("Attachment name must not be null.");
				const attachment = this.readAttachment(input, skeletonData, skin, slotIndex, placeholder, nonessential);
				if (attachment != null) skin.setAttachment(slotIndex, placeholder, attachment);
			}
		}
		return skin;
	}

	private readAttachment (input: BinaryInput, skeletonData: SkeletonData, skin: Skin, slotIndex: number, placeholder: string,
		nonessential: boolean): Attachment | null {
		const scale = this.scale;

		const flags = input.readByte();
		const name = (flags & 8) !== 0 ? input.readStringRef() : placeholder;
		if (name == null) throw new Error("Attachment name must not be null.");
		// When the attachment loader declines an attachment, the rest of its data has been read, and its groups are read below.
		let attachment: Attachment | null = null;
		switch ((flags & 0b111) as AttachmentType) {
			case AttachmentType.Region: {
				let path = (flags & 16) !== 0 ? input.readStringRef() : null;
				const color = (flags & 32) !== 0 ? input.readInt32() : 0xffffffff;
				const sequence = this.readSequence(input, (flags & 64) !== 0);
				const rotation = (flags & 128) !== 0 ? input.readFloat() : 0;
				const x = input.readFloat();
				const y = input.readFloat();
				const scaleX = input.readFloat();
				const scaleY = input.readFloat();
				const width = input.readFloat();
				const height = input.readFloat();

				if (path == null) path = name;
				const region = this.attachmentLoader.newRegionAttachment(skin, placeholder, name, path, sequence);
				if (region == null) break;
				region.path = path;
				region.x = x * scale;
				region.y = y * scale;
				region.scaleX = scaleX;
				region.scaleY = scaleY;
				region.rotation = rotation;
				region.width = width * scale;
				region.height = height * scale;
				Color.rgba8888ToColor(region.color, color);
				region.updateSequence();
				attachment = region;
				break;
			}
			case AttachmentType.BoundingBox: {
				const vertices = this.readVertices(input, (flags & 16) !== 0);
				const color = nonessential ? input.readInt32() : 0;

				const box = this.attachmentLoader.newBoundingBoxAttachment(skin, placeholder, name);
				if (box == null) break;
				box.worldVerticesLength = vertices.length;
				box.vertices = vertices.vertices;
				box.setBones(vertices.bones);
				box.weightedVertexCount = vertices.weighted;
				if (nonessential) Color.rgba8888ToColor(box.color, color);
				attachment = box;
				break;
			}
			case AttachmentType.Mesh: {
				const path = (flags & 16) !== 0 ? input.readStringRef() : name;
				const color = (flags & 32) !== 0 ? input.readInt32() : 0xffffffff;
				const sequence = this.readSequence(input, (flags & 64) !== 0);
				const hullLength = input.readInt(true);
				const vertices = this.readVertices(input, (flags & 128) !== 0);
				const uvs = this.readFloatArray(input, vertices.length, 1);
				const triangles = this.readShortArray(input, (vertices.length - hullLength - 2) * 3);

				const slotCount = input.readInt(true);
				let timelineSlots: number[] | null = null;
				if (slotCount > 0) {
					timelineSlots = new Array<number>(slotCount);
					for (let i = 0; i < slotCount; i++)
						timelineSlots[i] = input.readInt(true);
				}

				let edges: number[] | null = null;
				let width = 0, height = 0;
				if (nonessential) {
					edges = this.readShortArray(input, input.readInt(true));
					width = input.readFloat();
					height = input.readFloat();
				}

				// biome-ignore lint/style/noNonNullAssertion: reference runtime
				const mesh = this.attachmentLoader.newMeshAttachment(skin, placeholder, name, path!, sequence);
				if (mesh == null) break;
				// biome-ignore lint/style/noNonNullAssertion: reference runtime
				mesh.path = path!;
				Color.rgba8888ToColor(mesh.color, color);
				mesh.hullLength = hullLength << 1;
				mesh.setBones(vertices.bones);
				mesh.vertices = vertices.vertices;
				mesh.worldVerticesLength = vertices.length;
				mesh.weightedVertexCount = vertices.weighted;
				mesh.regionUVs = uvs;
				mesh.triangles = triangles;
				if (timelineSlots != null) mesh.timelineSlots = timelineSlots;
				if (nonessential) {
					mesh.edges = edges;
					mesh.width = width * scale;
					mesh.height = height * scale;
				}
				mesh.updateSequence();
				attachment = mesh;
				break;
			}
			case AttachmentType.LinkedMesh: {
				const path = (flags & 16) !== 0 ? input.readStringRef() : name;
				const color = (flags & 32) !== 0 ? input.readInt32() : 0xffffffff;
				const sequence = this.readSequence(input, (flags & 64) !== 0);
				const inheritTimelines = (flags & 128) !== 0;
				const sourceIndex = input.readInt(true);
				const skinIndex = input.readInt(true);
				const source = input.readStringRef();

				let width = 0, height = 0;
				if (nonessential) {
					width = input.readFloat();
					height = input.readFloat();
				}

				// biome-ignore lint/style/noNonNullAssertion: reference runtime
				const mesh = this.attachmentLoader.newMeshAttachment(skin, placeholder, name, path!, sequence);
				if (mesh == null) break;
				// biome-ignore lint/style/noNonNullAssertion: reference runtime
				mesh.path = path!;
				Color.rgba8888ToColor(mesh.color, color);
				if (nonessential) {
					mesh.width = width * scale;
					mesh.height = height * scale;
				}
				this.linkedMeshes.push(new LinkedMesh(mesh, skinIndex, sourceIndex, source, inheritTimelines));
				attachment = mesh;
				break;
			}
			case AttachmentType.Path: {
				const closed = (flags & 16) !== 0;
				const constantSpeed = (flags & 32) !== 0;
				const vertices = this.readVertices(input, (flags & 64) !== 0);
				const lengths = this.readFloatArray(input, vertices.length / 6, scale);
				const color = nonessential ? input.readInt32() : 0;

				const path = this.attachmentLoader.newPathAttachment(skin, placeholder, name);
				if (path == null) break;
				path.closed = closed;
				path.constantSpeed = constantSpeed;
				path.worldVerticesLength = vertices.length;
				path.vertices = vertices.vertices;
				path.setBones(vertices.bones);
				path.weightedVertexCount = vertices.weighted;
				path.lengths = lengths;
				if (nonessential) Color.rgba8888ToColor(path.color, color);
				attachment = path;
				break;
			}
			case AttachmentType.Point: {
				if ((flags & 16) !== 0) { // Scissor, out of type bits.
					const endSlotIndex = input.readInt(true);
					const x = input.readFloat();
					const y = input.readFloat();
					const width = input.readFloat();
					const height = input.readFloat();
					const color = nonessential ? input.readInt32() : 0;

					const scissor = this.attachmentLoader.newScissorAttachment(skin, placeholder, name);
					if (scissor == null) break;
					scissor.endSlot = skeletonData.slots[endSlotIndex];
					scissor.x = x * scale;
					scissor.y = y * scale;
					scissor.setWidth(width * scale);
					scissor.setHeight(height * scale);
					if (nonessential) Color.rgba8888ToColor(scissor.color, color);
					attachment = scissor;
					break;
				}
				const rotation = input.readFloat();
				const x = input.readFloat();
				const y = input.readFloat();
				const color = nonessential ? input.readInt32() : 0;

				const point = this.attachmentLoader.newPointAttachment(skin, placeholder, name);
				if (point == null) break;
				point.x = x * scale;
				point.y = y * scale;
				point.rotation = rotation;
				if (nonessential) Color.rgba8888ToColor(point.color, color);
				attachment = point;
				break;
			}
			case AttachmentType.Shape: {
				const color = (flags & 16) !== 0 ? input.readInt32() : 0xffffffff;
				if ((flags & 128) !== 0) { // Linked.
					const inheritTimelines = (flags & 64) !== 0;
					const sourceIndex = input.readInt(true);
					const skinIndex = input.readInt(true);
					const source = input.readStringRef();
					const styleCount = input.readInt(true);
					const styles: Style[] = [];
					for (let i = 0; i < styleCount; i++)
						styles.push(this.readStyle(input));
					const rigidContours = this.readContours(input);

					const shape = this.attachmentLoader.newShapeAttachment(skin, placeholder, name, styles);
					if (shape == null) break;
					Color.rgba8888ToColor(shape.color, color);
					shape.rigidContours = rigidContours;
					this.linkedShapes.push(new LinkedShape(shape, skinIndex, sourceIndex, source, inheritTimelines));
					shape.updateStyleBlock();
					attachment = shape;
					break;
				}

				const contours = new Array<number>(input.readInt(true));
				for (let i = 0, n = contours.length; i < n; i++)
					contours[i] = input.readInt(true);
				const controlLength = input.readInt(true);
				const vertices = this.readVertices(input, (flags & 64) !== 0);

				const slotCount = input.readInt(true);
				let timelineSlots: number[] | null = null;
				if (slotCount > 0) {
					timelineSlots = new Array<number>(slotCount);
					for (let i = 0; i < slotCount; i++)
						timelineSlots[i] = input.readInt(true);
				}

				const styleCount = input.readInt(true);
				const styles: Style[] = [];
				for (let i = 0; i < styleCount; i++)
					styles.push(this.readStyle(input));
				const rigidContours = this.readContours(input), splitContours = this.readContours(input);

				let cubicContours: number[] | null = null;
				let splits: number[] | null = null;
				let cubics: Vertices | null = null;
				if (nonessential) {
					cubicContours = new Array<number>(input.readInt(true));
					for (let i = 0, n = cubicContours.length; i < n; i++)
						cubicContours[i] = input.readInt(true);
					splits = this.readFloatArray(input, input.readInt(true), 1);
					cubics = this.readVertices(input, (flags & 64) !== 0);
				}

				const shape = this.attachmentLoader.newShapeAttachment(skin, placeholder, name, styles);
				if (shape == null) break;
				Color.rgba8888ToColor(shape.color, color);
				shape.setContours(contours);
				shape.rigidContours = rigidContours;
				shape.splitContours = splitContours;
				shape.controlLength = controlLength;
				shape.setBones(vertices.bones);
				shape.vertices = vertices.vertices;
				shape.worldVerticesLength = vertices.length;
				shape.weightedVertexCount = vertices.weighted;
				if (timelineSlots != null) shape.timelineSlots = timelineSlots;
				if (cubics != null && splits != null) {
					shape.cubicContours = cubicContours;
					shape.splits = Utils.toFloatArray(splits);
					shape.cubicBones = cubics.bones;
					shape.cubicVertices = cubics.vertices;
					shape.cubicWeightedVertexCount = cubics.weighted;
				}
				shape.updateStyleBlock();
				shape.modified();
				attachment = shape;
				break;
			}
			case AttachmentType.Clipping: {
				const endSlotIndex = input.readInt(true);
				const vertices = this.readVertices(input, (flags & 16) !== 0);
				const color = nonessential ? input.readInt32() : 0;

				const clip = this.attachmentLoader.newClippingAttachment(skin, placeholder, name);
				if (clip == null) break;
				clip.endSlot = skeletonData.slots[endSlotIndex];
				clip.convex = (flags & 32) !== 0;
				clip.inverse = (flags & 64) !== 0;
				clip.worldVerticesLength = vertices.length;
				clip.vertices = vertices.vertices;
				clip.setBones(vertices.bones);
				clip.weightedVertexCount = vertices.weighted;
				if (nonessential) Color.rgba8888ToColor(clip.color, color);
				attachment = clip;
				break;
			}
		}

		let n = input.readInt(true);
		if (n !== 0) {
			n--;
			if (attachment != null) {
				const groups = new Array<GroupData>(n);
				for (let i = 0; i < n; i++)
					groups[i] = skeletonData.groups[input.readInt(true)];
				attachment.groups = groups;
			} else {
				for (let i = 0; i < n; i++)
					input.readInt(true);
			}
		}
		return attachment;
	}

	private readStyle (input: BinaryInput): Style {
		const scale = this.scale;
		const flags = input.readInt(true);
		const style: Style = (flags & 1) !== 0 ? new Stroke() : new Fill();
		// biome-ignore lint/style/noNonNullAssertion: reference runtime, the setter rejects null
		style.name = input.readStringRef()!;
		style.setVisible((flags & 2) !== 0);
		style.local = (flags & 1 << 9) === 0;
		if ((flags & 4) !== 0) Color.rgba8888ToColor(style.color, input.readInt32());
		if ((flags & 8) !== 0) {
			const paint = new Paint();
			const paintFlags = input.readByte();
			paint.type = paintFlags & 0b111;
			paint.tile = (paintFlags >> 3) & 0b11;
			if ((paintFlags & 32) !== 0) paint.offset = input.readFloat();
			paint.stops = this.readFloatArray(input, input.readInt(true) * 5, 1);
			paint.anchor = input.readInt(true);
			style.gradient = paint;
		}
		if ((flags & 16) !== 0) {
			const paint = new Paint();
			paint.type = PaintType.Texture;
			const paintFlags = input.readByte();
			paint.tileX = paintFlags & 0b11;
			paint.tileY = (paintFlags >> 2) & 0b11;
			if ((paintFlags & 32) !== 0) paint.offsetX = input.readFloat();
			if ((paintFlags & 64) !== 0) paint.offsetY = input.readFloat();
			paint.anchor = input.readInt(true);
			paint.path = input.readStringRef();
			paint.sequence = this.readSequence(input, (paintFlags & 16) !== 0);
			style.texture = paint;
		}
		if ((flags & 1 << 12) !== 0) {
			const trim = new Trim();
			if ((flags & 1 << 19) !== 0) trim.start = input.readFloat();
			if ((flags & 1 << 20) !== 0) trim.end = input.readFloat();
			if ((flags & 1 << 21) !== 0) trim.offset = input.readFloat();
			trim.sequential = (flags & 1 << 17) !== 0;
			style.trim = trim;
		}
		if ((flags & 32) !== 0) {
			const feather = new Feather();
			feather.strength = input.readFloat() * scale;
			feather.inner = (flags & 1 << 11) !== 0;
			feather.anchor = input.readInt(true);
			style.feather = feather;
		}
		if (style instanceof Stroke) {
			style.setWidth(input.readFloat() * scale);
			if ((flags & 1 << 18) !== 0) style.setMiterLimit(input.readFloat());
			const strokeFlags = input.readByte();
			style.join = strokeFlags & 0b111;
			style.cap = (strokeFlags >> 3) & 0b111;
			style.align = (strokeFlags >> 6) & 0b11;
			if ((flags & 1 << 13) !== 0) {
				const dash = new Dash();
				dash.pattern = this.readFloatArray(input, input.readInt(true), scale);
				if ((flags & 1 << 22) !== 0) dash.phase = input.readFloat() * scale;
				dash.fit = (flags & 1 << 16) !== 0;
				style.dash = dash;
			}
			if ((flags & 1 << 14) !== 0) {
				const taper = new Taper();
				const relative = (flags & 1 << 15) !== 0;
				const lengthScale = relative ? 1 : scale;
				taper.relative = relative;
				taper.startLength = input.readFloat() * lengthScale;
				taper.endLength = input.readFloat() * lengthScale;
				taper.startWidth = input.readFloat();
				taper.endWidth = input.readFloat();
				taper.startEase = input.readFloat();
				taper.endEase = input.readFloat();
				style.taper = taper;
			}
		}
		style.rotated = (flags & 128) !== 0;
		if ((flags & 64) !== 0) {
			const contours = new Array<number>(input.readInt(true));
			for (let i = 0, n = contours.length; i < n; i++)
				contours[i] = input.readInt(true);
			style.setContours(contours);
		}
		if ((flags & 1 << 8) !== 0) style.setBone(input.readInt(true));
		if ((flags & 1 << 10) !== 0) style.setBlend(input.readInt(true));
		return style;
	}

	/** Reads a list of contour indices, null when empty. */
	private readContours (input: BinaryInput): number[] | null {
		const n = input.readInt(true);
		if (n === 0) return null;
		const contours = new Array<number>(n);
		for (let i = 0; i < n; i++)
			contours[i] = input.readInt(true);
		return contours;
	}

	private readSequence (input: BinaryInput, hasPathSuffix: boolean) {
		if (!hasPathSuffix) return new Sequence(1, false);
		const sequence = new Sequence(input.readInt(true), true);
		sequence.start = input.readInt(true);
		sequence.digits = input.readInt(true);
		sequence.setupIndex = input.readInt(true);
		return sequence;
	}

	private readVertices (input: BinaryInput, hasWeights: boolean): Vertices {
		const scale = this.scale;
		const vertexCount = input.readInt(true);
		const vertices = new Vertices();
		vertices.length = vertexCount << 1;
		if (!hasWeights) {
			vertices.vertices = Utils.toFloatArray(this.readFloatArray(input, vertices.length, scale));
			return vertices;
		}
		const weighted = vertexCount - input.readInt(true);
		vertices.weighted = weighted << 1;
		const unweighted = (vertexCount - weighted) << 1, n = input.readInt(true);
		const bones = new Array<number>(n);
		const weights = Utils.newFloatArray(unweighted + (n - weighted) * 3);
		for (let i = 0; i < unweighted; i++)
			weights[i] = input.readFloat() * scale;
		for (let b = 0, w = unweighted; b < n;) {
			const boneCount = input.readInt(true);
			bones[b++] = boneCount;
			for (let ii = 0; ii < boneCount; ii++, w += 3) {
				bones[b++] = input.readInt(true);
				weights[w] = input.readFloat() * scale;
				weights[w + 1] = input.readFloat() * scale;
				weights[w + 2] = input.readFloat();
			}
		}
		vertices.vertices = weights;
		vertices.bones = bones;
		return vertices;
	}

	private readFloatArray (input: BinaryInput, n: number, scale: number): number[] {
		const array = new Array<number>(n);
		if (scale === 1) {
			for (let i = 0; i < n; i++)
				array[i] = input.readFloat();
		} else {
			for (let i = 0; i < n; i++)
				array[i] = input.readFloat() * scale;
		}
		return array;
	}

	private readShortArray (input: BinaryInput, n: number): number[] {
		const array = new Array<number>(n);
		for (let i = 0; i < n; i++)
			array[i] = input.readInt(true);
		return array;
	}

	private readAnimation (input: BinaryInput, name: string, skeletonData: SkeletonData, nonessential: boolean): Animation {
		input.readInt(true); // Number of timelines.
		const timelines: Timeline[] = [];
		const scale = this.scale;

		// Slot timelines.
		for (let i = 0, n = input.readInt(true); i < n; i++) {
			const slotIndex = input.readInt(true);
			for (let ii = 0, nn = input.readInt(true); ii < nn; ii++) {
				const timelineType = input.readByte(), frameCount = input.readInt(true);
				switch (timelineType) {
					case SLOT_ATTACHMENT: {
						const timeline = new AttachmentTimeline(frameCount, slotIndex);
						for (let frame = 0; frame < frameCount; frame++)
							timeline.setFrame(frame, input.readFloat(), input.readStringRef());
						timelines.push(timeline);
						break;
					}
					case SLOT_RGBA:
						readColorTimeline(input, timelines, new SlotRGBATimeline(frameCount, input.readInt(true), slotIndex), 4);
						break;
					case SLOT_RGB:
						readColorTimeline(input, timelines, new SlotRGBTimeline(frameCount, input.readInt(true), slotIndex), 3);
						break;
					case SLOT_RGBA2:
						readColorTimeline(input, timelines, new SlotRGBA2Timeline(frameCount, input.readInt(true), slotIndex), 7);
						break;
					case SLOT_RGB2:
						readColorTimeline(input, timelines, new SlotRGB2Timeline(frameCount, input.readInt(true), slotIndex), 6);
						break;
					case SLOT_ALPHA:
						readColorTimeline(input, timelines, new SlotAlphaTimeline(frameCount, input.readInt(true), slotIndex), 1);
						break;
					case SLOT_BLEND:
						readBlendTimeline(input, timelines, new SlotBlendTimeline(frameCount, input.readInt(true), slotIndex));
						break;
				}
			}
		}

		// Group timelines.
		for (let i = 0, n = input.readInt(true); i < n; i++) {
			const groupIndex = input.readInt(true);
			for (let ii = 0, nn = input.readInt(true); ii < nn; ii++) {
				const timelineType = input.readByte(), frameCount = input.readInt(true);
				switch (timelineType) {
					case GROUP_RGBA:
						readColorTimeline(input, timelines, new GroupRGBATimeline(frameCount, input.readInt(true), groupIndex), 4);
						break;
					case GROUP_RGB:
						readColorTimeline(input, timelines, new GroupRGBTimeline(frameCount, input.readInt(true), groupIndex), 3);
						break;
					case GROUP_RGBA2:
						readColorTimeline(input, timelines, new GroupRGBA2Timeline(frameCount, input.readInt(true), groupIndex), 7);
						break;
					case GROUP_RGB2:
						readColorTimeline(input, timelines, new GroupRGB2Timeline(frameCount, input.readInt(true), groupIndex), 6);
						break;
					case GROUP_ALPHA:
						readColorTimeline(input, timelines, new GroupAlphaTimeline(frameCount, input.readInt(true), groupIndex), 1);
						break;
					case GROUP_CLIP:
						readTimeline(input, timelines, new GroupClipTimeline(frameCount, input.readInt(true), groupIndex), 2, 1);
						break;
					case GROUP_BLEND:
						readBlendTimeline(input, timelines, new GroupBlendTimeline(frameCount, input.readInt(true), groupIndex));
						break;
				}
			}
		}

		// Bone timelines.
		for (let i = 0, boneCount = input.readInt(true); i < boneCount; i++) {
			const boneIndex = input.readInt(true);
			for (let ii = 0, nn = input.readInt(true); ii < nn; ii++) {
				const type = input.readByte(), frameCount = input.readInt(true);
				if (type === BONE_INHERIT) {
					const timeline = new InheritTimeline(frameCount, boneIndex);
					for (let frame = 0; frame < frameCount; frame++)
						timeline.setFrame(frame, input.readFloat(), input.readByte());
					timelines.push(timeline);
					continue;
				}
				const bezierCount = input.readInt(true);
				switch (type) {
					case BONE_ROTATE: readTimeline(input, timelines, new RotateTimeline(frameCount, bezierCount, boneIndex), 1, 1); break;
					case BONE_TRANSLATE:
						readTimeline(input, timelines, new TranslateTimeline(frameCount, bezierCount, boneIndex), 2, scale);
						break;
					case BONE_TRANSLATEX:
						readTimeline(input, timelines, new TranslateXTimeline(frameCount, bezierCount, boneIndex), 1, scale);
						break;
					case BONE_TRANSLATEY:
						readTimeline(input, timelines, new TranslateYTimeline(frameCount, bezierCount, boneIndex), 1, scale);
						break;
					case BONE_SCALE: readTimeline(input, timelines, new ScaleTimeline(frameCount, bezierCount, boneIndex), 2, 1); break;
					case BONE_SCALEX: readTimeline(input, timelines, new ScaleXTimeline(frameCount, bezierCount, boneIndex), 1, 1); break;
					case BONE_SCALEY: readTimeline(input, timelines, new ScaleYTimeline(frameCount, bezierCount, boneIndex), 1, 1); break;
					case BONE_SHEAR: readTimeline(input, timelines, new ShearTimeline(frameCount, bezierCount, boneIndex), 2, 1); break;
					case BONE_SHEARX: readTimeline(input, timelines, new ShearXTimeline(frameCount, bezierCount, boneIndex), 1, 1); break;
					case BONE_SHEARY: readTimeline(input, timelines, new ShearYTimeline(frameCount, bezierCount, boneIndex), 1, 1); break;
				}
			}
		}

		// IK constraint timelines.
		for (let i = 0, n = input.readInt(true); i < n; i++) {
			const index = input.readInt(true), frameCount = input.readInt(true), frameLast = frameCount - 1;
			const timeline = new IkConstraintTimeline(frameCount, input.readInt(true), index);
			let flags = input.readByte();
			let time = input.readFloat(), mix = (flags & 1) !== 0 ? ((flags & 2) !== 0 ? input.readFloat() : 1) : 0;
			let softness = (flags & 4) !== 0 ? input.readFloat() * scale : 0;
			for (let frame = 0, bezier = 0; ; frame++) {
				timeline.setFrame(frame, time, mix, softness, (flags & 8) !== 0 ? 1 : -1, (flags & 16) !== 0, (flags & 32) !== 0);
				if (frame === frameLast) break;
				flags = input.readByte();
				const time2 = input.readFloat(), mix2 = (flags & 1) !== 0 ? ((flags & 2) !== 0 ? input.readFloat() : 1) : 0;
				const softness2 = (flags & 4) !== 0 ? input.readFloat() * scale : 0;
				if ((flags & 64) !== 0)
					timeline.setStepped(frame);
				else if ((flags & 128) !== 0) {
					setBezier(input, timeline, bezier++, frame, 0, time, time2, mix, mix2, 1);
					setBezier(input, timeline, bezier++, frame, 1, time, time2, softness, softness2, scale);
				}
				time = time2;
				mix = mix2;
				softness = softness2;
			}
			timelines.push(timeline);
		}

		// Transform constraint timelines.
		for (let i = 0, n = input.readInt(true); i < n; i++) {
			const index = input.readInt(true), frameCount = input.readInt(true);
			readTimeline(input, timelines, new TransformConstraintTimeline(frameCount, input.readInt(true), index), 8, 1,
				(skeletonData.constraints[index] as TransformConstraintData).mapped());
		}

		// Path constraint timelines.
		for (let i = 0, n = input.readInt(true); i < n; i++) {
			const index = input.readInt(true);
			const data = skeletonData.constraints[index] as PathConstraintData;
			for (let ii = 0, nn = input.readInt(true); ii < nn; ii++) {
				const type = input.readByte(), frameCount = input.readInt(true), bezierCount = input.readInt(true);
				switch (type) {
					case PATH_POSITION:
						readTimeline(input, timelines, new PathConstraintPositionTimeline(frameCount, bezierCount, index), 1,
							data.positionMode === PositionMode.Fixed ? scale : 1);
						break;
					case PATH_SPACING:
						readTimeline(input, timelines, new PathConstraintSpacingTimeline(frameCount, bezierCount, index), 1,
							data.spacingMode === SpacingMode.Length || data.spacingMode === SpacingMode.Fixed ? scale : 1);
						break;
					case PATH_MIX:
						readTimeline(input, timelines, new PathConstraintMixTimeline(frameCount, bezierCount, index), 3, 1);
						break;
				}
			}
		}

		// Physics timelines.
		for (let i = 0, n = input.readInt(true); i < n; i++) {
			const index = input.readInt(true) - 1;
			for (let ii = 0, nn = input.readInt(true); ii < nn; ii++) {
				const type = input.readByte(), frameCount = input.readInt(true);
				if (type === PHYSICS_RESET) {
					const timeline = new PhysicsConstraintResetTimeline(frameCount, index);
					for (let frame = 0; frame < frameCount; frame++)
						timeline.setFrame(frame, input.readFloat());
					timelines.push(timeline);
					continue;
				}
				const bezierCount = input.readInt(true);
				let timeline: CurveTimeline;
				switch (type) {
					case PHYSICS_INERTIA: timeline = new PhysicsConstraintInertiaTimeline(frameCount, bezierCount, index); break;
					case PHYSICS_STRENGTH: timeline = new PhysicsConstraintStrengthTimeline(frameCount, bezierCount, index); break;
					case PHYSICS_DAMPING: timeline = new PhysicsConstraintDampingTimeline(frameCount, bezierCount, index); break;
					case PHYSICS_MASS: timeline = new PhysicsConstraintMassTimeline(frameCount, bezierCount, index); break;
					case PHYSICS_WIND: timeline = new PhysicsConstraintWindTimeline(frameCount, bezierCount, index); break;
					case PHYSICS_GRAVITY: timeline = new PhysicsConstraintGravityTimeline(frameCount, bezierCount, index); break;
					case PHYSICS_MIX: timeline = new PhysicsConstraintMixTimeline(frameCount, bezierCount, index); break;
					default: throw new Error(`Invalid physics constraint timeline type: ${type}`);
				}
				readTimeline(input, timelines, timeline, 1, 1);
			}
		}

		// Slider timelines.
		for (let i = 0, n = input.readInt(true); i < n; i++) {
			const index = input.readInt(true);
			for (let ii = 0, nn = input.readInt(true); ii < nn; ii++) {
				const type = input.readByte(), frameCount = input.readInt(true), bezierCount = input.readInt(true);
				let timeline: CurveTimeline;
				switch (type) {
					case SLIDER_TIME: timeline = new SliderTimeline(frameCount, bezierCount, index); break;
					case SLIDER_MIX: timeline = new SliderMixTimeline(frameCount, bezierCount, index); break;
					default: throw new Error(`Invalid slider timeline type: ${type}`);
				}
				readTimeline(input, timelines, timeline, 1, 1);
			}
		}

		// Range constraint timelines.
		for (let i = 0, n = input.readInt(true); i < n; i++) {
			const index = input.readInt(true);
			const data = skeletonData.constraints[index] as RangeConstraintData;
			for (let ii = 0, nn = input.readInt(true); ii < nn; ii++) {
				const type = input.readByte(), frameCount = input.readInt(true), bezierCount = input.readInt(true);
				switch (type) {
					case RANGE_MIX:
						readTimeline(input, timelines, new RangeConstraintMixTimeline(frameCount, bezierCount, index), 1, 1);
						break;
					case RANGE_LIMITS: {
						const propertyCount = data.properties.length;
						const scales = new Array<number>(1 + (propertyCount << 1));
						scales[0] = 1;
						const properties = data.properties;
						for (let iii = 0, v = 1; iii < propertyCount; iii++, v += 2)
							scales[v] = scales[v + 1] = this.rangeScale(properties[iii]);
						readTimelineScales(input, timelines, new RangeConstraintTimeline(frameCount, bezierCount, index, propertyCount),
							scales);
						break;
					}
					default: throw new Error(`Invalid range constraint timeline type: ${type}`);
				}
			}
		}

		// Attachment timelines.
		for (let i = 0, n = input.readInt(true); i < n; i++) {
			const skin = skeletonData.skins[input.readInt(true)];
			for (let ii = 0, nn = input.readInt(true); ii < nn; ii++) {
				const slotIndex = input.readInt(true);
				for (let iii = 0, nnn = input.readInt(true); iii < nnn; iii++) {
					const attachmentName = input.readStringRef();
					// biome-ignore lint/style/noNonNullAssertion: reference runtime
					const attachment = skin.getAttachment(slotIndex, attachmentName!);
					const timelineType = input.readByte(), frameCount = input.readInt(true), frameLast = frameCount - 1;
					if (attachment == null) { // Declined by the attachment loader.
						skipAttachmentTimeline(input, timelineType, frameCount);
						continue;
					}
					switch (timelineType) {
						case ATTACHMENT_DEFORM: {
							const vertexAttachment = attachment as VertexAttachment;
							const vertices = vertexAttachment.vertices;
							const deformLength = vertexAttachment.deformLength;
							const split = vertexAttachment.unweightedVertexCount;
							const unweighted = split === deformLength;

							const timeline = new DeformTimeline(frameCount, input.readInt(true), slotIndex, vertexAttachment);

							let time = input.readFloat();
							for (let frame = 0, bezier = 0; ; frame++) {
								let deform: NumberArrayLike;
								let end = input.readInt(true);
								if (end === 0) {
									if (unweighted)
										deform = vertices;
									else {
										deform = Utils.newFloatArray(deformLength);
										Utils.arrayCopy(vertices, 0, deform, 0, split);
									}
								} else {
									deform = Utils.newFloatArray(deformLength);
									const start = input.readInt(true);
									end += start;
									if (scale === 1) {
										for (let v = start; v < end; v++)
											deform[v] = input.readFloat();
									} else {
										for (let v = start; v < end; v++)
											deform[v] = input.readFloat() * scale;
									}
									for (let v = 0; v < split; v++)
										deform[v] += vertices[v];
								}
								timeline.setFrame(frame, time, deform);
								if (frame === frameLast) break;
								const time2 = input.readFloat();
								switch (input.readByte()) {
									case CURVE_STEPPED: timeline.setStepped(frame); break;
									case CURVE_BEZIER: setBezier(input, timeline, bezier++, frame, 0, time, time2, 0, 1, 1); break;
								}
								time = time2;
							}
							timelines.push(timeline);
							break;
						}
						case ATTACHMENT_SCISSOR:
							readTimeline(input, timelines,
								new ScissorTimeline(frameCount, input.readInt(true), slotIndex, attachment as ScissorAttachment), 2, scale);
							break;
						case ATTACHMENT_SEQUENCE: {
							const timeline = new SequenceTimeline(frameCount, slotIndex, attachment);
							for (let frame = 0; frame < frameCount; frame++) {
								const time = input.readFloat();
								const modeAndIndex = input.readInt32();
								timeline.setFrame(frame, time, SequenceModeValues[modeAndIndex & 0xf], modeAndIndex >> 4,
									input.readFloat());
							}
							timelines.push(timeline);
							break;
						}
						case ATTACHMENT_STYLE: {
							const shape = attachment as ShapeAttachment;
							const styleFlags = input.readByte();
							const blockIndex = input.readInt(true);
							const valueScale = (styleFlags & STYLE_SCALED) !== 0 ? scale : 1;
							switch (styleFlags & 7) {
								case STYLE_VALUE:
									readTimeline(input, timelines,
										new StyleTimeline1(frameCount, input.readInt(true), slotIndex, shape, blockIndex), 1, valueScale);
									break;
								case STYLE_COLOR:
									readColorTimeline(input, timelines,
										new StyleColorTimeline(frameCount, input.readInt(true), slotIndex, shape, blockIndex), 4);
									break;
								case STYLE_BOOL: {
									const timeline = new StyleBoolTimeline(frameCount, slotIndex, shape, blockIndex);
									for (let frame = 0; frame < frameCount; frame++)
										timeline.setFrame(frame, input.readFloat(), input.readBoolean());
									timelines.push(timeline);
									break;
								}
								case STYLE_ARRAY: {
									const count = input.readInt(true), scaled = (styleFlags & STYLE_SCALED) !== 0 ? input.readInt(true) : 0;
									const timeline = new StyleArrayTimeline(frameCount, input.readInt(true), slotIndex, shape, blockIndex, count);
									let time = input.readFloat();
									for (let frame = 0, bezier = 0; ; frame++) {
										const values = Utils.toFloatArray(this.readFloatArray(input, count, 1));
										for (let v = 0; v < scaled; v++)
											values[v] *= scale;
										timeline.setFrame(frame, time, values);
										if (frame === frameLast) break;
										const time2 = input.readFloat();
										switch (input.readByte()) {
											case CURVE_STEPPED: timeline.setStepped(frame); break;
											case CURVE_BEZIER: setBezier(input, timeline, bezier++, frame, 0, time, time2, 0, 1, 1); break;
										}
										time = time2;
									}
									timelines.push(timeline);
									break;
								}
								case STYLE_SEQUENCE: {
									const timeline = new StyleSequenceTimeline(frameCount, slotIndex, shape, blockIndex);
									for (let frame = 0; frame < frameCount; frame++) {
										const time = input.readFloat();
										const modeAndIndex = input.readInt32();
										timeline.setFrame(frame, time, SequenceModeValues[modeAndIndex & 0xf], modeAndIndex >> 4,
											input.readFloat());
									}
									timelines.push(timeline);
									break;
								}
							}
							break;
						}
					}
				}
			}
		}

		// Draw order timeline.
		const slotCount = skeletonData.slots.length;
		const drawOrderCount = input.readInt(true);
		if (drawOrderCount > 0) {
			const timeline = new DrawOrderTimeline(drawOrderCount);
			for (let i = 0; i < drawOrderCount; i++)
				timeline.setFrame(i, input.readFloat(), readDrawOrder(input, slotCount));
			timelines.push(timeline);
		}

		// Draw order folder timelines.
		const folderCount = input.readInt(true);
		for (let i = 0; i < folderCount; i++) {
			const folderSlotCount = input.readInt(true);
			const folderSlots = new Array<number>(folderSlotCount);
			for (let ii = 0; ii < folderSlotCount; ii++)
				folderSlots[ii] = input.readInt(true);
			const keyCount = input.readInt(true);
			const timeline = new DrawOrderFolderTimeline(keyCount, folderSlots, slotCount);
			for (let ii = 0; ii < keyCount; ii++)
				timeline.setFrame(ii, input.readFloat(), readDrawOrder(input, folderSlotCount));
			timelines.push(timeline);
		}

		// Event timeline.
		const eventCount = input.readInt(true);
		if (eventCount > 0) {
			const timeline = new EventTimeline(eventCount);
			for (let i = 0; i < eventCount; i++) {
				const time = input.readFloat();
				const eventData = skeletonData.events[input.readInt(true)];
				const event = new Event(time, eventData);
				event.intValue = input.readInt(false);
				event.floatValue = input.readFloat();
				event.stringValue = input.readString();
				if (event.stringValue == null) event.stringValue = eventData.setupPose.stringValue;
				if (event.data.audioPath != null) {
					event.volume = input.readFloat();
					event.balance = input.readFloat();
				}
				timeline.setFrame(i, event);
			}
			timelines.push(timeline);
		}

		let duration = 0;
		for (let i = 0, n = timelines.length; i < n; i++)
			duration = Math.max(duration, timelines[i].getDuration());

		const animation = new Animation(name, timelines, duration);
		if (nonessential) Color.rgba8888ToColor(animation.color, input.readInt32());
		return animation;
	}

	private rangeScale (property: RangeProperty): number {
		return property === RangeProperty.x || property === RangeProperty.y || property === RangeProperty.distance ? this.scale : 1;
	}

	private readVertexSource (input: BinaryInput, skeletonData: SkeletonData): VertexSource {
		const slot = skeletonData.slots[input.readInt(true)];
		const skin = skeletonData.skins[input.readInt(true)];
		const name = input.readStringRef();
		// biome-ignore lint/style/noNonNullAssertion: reference runtime
		const attachment = skin.getAttachment(slot.index, name!);
		if (!(attachment instanceof VertexAttachment)) throw new Error(`Vertex source attachment not found: ${name}`);
		const source = new VertexSource(slot, attachment);
		const vertices = source.vertices;
		vertices[0] = input.readInt(true);
		vertices[1] = input.readInt(true);
		vertices[2] = input.readInt(true);
		const weight1 = input.readFloat(), weight2 = input.readFloat();
		source.setWeights(weight1, weight2);
		const scale = this.scale;
		const x1 = input.readFloat() * scale, y1 = input.readFloat() * scale;
		const x2 = input.readFloat() * scale, y2 = input.readFloat() * scale;
		source.setReference(x1, y1, x2, y2);
		source.update();
		return source;
	}
}

export class BinaryInput {
	constructor (data: Uint8Array | ArrayBuffer, public strings = [] as string[], private index: number = 0, private buffer: DataView = new DataView(data instanceof ArrayBuffer ? data : data.buffer)) {
	}

	readByte (): number {
		return this.buffer.getInt8(this.index++);
	}

	readUnsignedByte (): number {
		return this.buffer.getUint8(this.index++);
	}

	readShort (): number {
		const value = this.buffer.getInt16(this.index);
		this.index += 2;
		return value;
	}

	readInt32 (): number {
		const value = this.buffer.getInt32(this.index)
		this.index += 4;
		return value;
	}

	readInt (optimizePositive: boolean) {
		let b = this.readByte();
		let result = b & 0x7F;
		if ((b & 0x80) !== 0) {
			b = this.readByte();
			result |= (b & 0x7F) << 7;
			if ((b & 0x80) !== 0) {
				b = this.readByte();
				result |= (b & 0x7F) << 14;
				if ((b & 0x80) !== 0) {
					b = this.readByte();
					result |= (b & 0x7F) << 21;
					if ((b & 0x80) !== 0) {
						b = this.readByte();
						result |= (b & 0x7F) << 28;
					}
				}
			}
		}
		return optimizePositive ? result : ((result >>> 1) ^ -(result & 1));
	}

	readStringRef (): string | null {
		const index = this.readInt(true);
		return index === 0 ? null : this.strings[index - 1];
	}

	readString (): string | null {
		let byteCount = this.readInt(true);
		switch (byteCount) {
			case 0:
				return null;
			case 1:
				return "";
		}
		byteCount--;
		let chars = "";
		for (let i = 0; i < byteCount;) {
			const b = this.readUnsignedByte();
			switch (b >> 4) {
				case 12:
				case 13:
					chars += String.fromCharCode(((b & 0x1F) << 6 | this.readByte() & 0x3F));
					i += 2;
					break;
				case 14:
					chars += String.fromCharCode(((b & 0x0F) << 12 | (this.readByte() & 0x3F) << 6 | this.readByte() & 0x3F));
					i += 3;
					break;
				default:
					chars += String.fromCharCode(b);
					i++;
			}
		}
		return chars;
	}

	readFloat (): number {
		const value = this.buffer.getFloat32(this.index);
		this.index += 4;
		return value;
	}

	readBoolean (): boolean {
		return this.readByte() !== 0;
	}
}

class LinkedShape {
	source: string | null;
	skinIndex: number; sourceIndex: number;
	shape: ShapeAttachment;
	inheritTimelines: boolean;

	constructor (shape: ShapeAttachment, skinIndex: number, sourceIndex: number, source: string | null, inheritTimelines: boolean) {
		this.shape = shape;
		this.skinIndex = skinIndex;
		this.sourceIndex = sourceIndex;
		this.source = source;
		this.inheritTimelines = inheritTimelines;
	}
}

class LinkedMesh {
	source: string | null;
	skinIndex: number; sourceIndex: number;
	mesh: MeshAttachment;
	inheritTimelines: boolean;

	constructor (mesh: MeshAttachment, skinIndex: number, sourceIndex: number, source: string | null, inheritTimelines: boolean) {
		this.mesh = mesh;
		this.skinIndex = skinIndex;
		this.sourceIndex = sourceIndex;
		this.source = source;
		this.inheritTimelines = inheritTimelines;
	}
}

class Vertices {
	length = 0;
	weighted = 0;
	bones: number[] | null = null;
	vertices: NumberArrayLike = [];
}

/** Reads the skeleton data hash, a 64-bit integer, as its signed decimal string. Null when 0. */
function readHash (input: BinaryInput): string | null {
	let high = input.readInt32(), low = input.readInt32() >>> 0;
	if (high === 0 && low === 0) return null;
	const negative = high < 0;
	if (negative) { // Two's complement.
		low = (~low + 1) >>> 0;
		high = (~high + (low === 0 ? 1 : 0)) >>> 0;
	}
	let digits = "";
	while (high !== 0 || low !== 0) {
		const value = (high % 10) * 4294967296 + low;
		high = Math.floor(high / 10);
		low = Math.floor(value / 10);
		digits = (value % 10) + digits;
	}
	return negative ? `-${digits}` : digits;
}

function readOptionalBone (input: BinaryInput, bones: BoneData[]): BoneData | null {
	const index = input.readInt(true);
	return index === 0 ? null : bones[index - 1];
}

function skipAttachmentTimeline (input: BinaryInput, timelineType: number, frameCount: number) {
	switch (timelineType) {
		case ATTACHMENT_DEFORM: {
			input.readInt(true);
			input.readFloat();
			for (let frame = 0; ; frame++) {
				const end = input.readInt(true);
				if (end !== 0) {
					input.readInt(true);
					skip(input, end << 2);
				}
				if (frame === frameCount - 1) break;
				input.readFloat();
				if (input.readByte() === CURVE_BEZIER) skip(input, 16);
			}
			break;
		}
		case ATTACHMENT_SEQUENCE: skip(input, frameCount * 12); break;
		case ATTACHMENT_SCISSOR: skipCurves(input, frameCount, 8, 32); break;
		case ATTACHMENT_STYLE: {
			const styleFlags = input.readByte();
			input.readInt(true);
			switch (styleFlags & 7) {
				case STYLE_VALUE: skipCurves(input, frameCount, 4, 16); break;
				case STYLE_COLOR: skipCurves(input, frameCount, 4, 64); break;
				case STYLE_BOOL: skip(input, frameCount * 5); break;
				case STYLE_ARRAY: {
					const count = input.readInt(true);
					if ((styleFlags & STYLE_SCALED) !== 0) input.readInt(true);
					input.readInt(true);
					input.readFloat();
					for (let frame = 0; ; frame++) {
						skip(input, count << 2);
						if (frame === frameCount - 1) break;
						input.readFloat();
						if (input.readByte() === CURVE_BEZIER) skip(input, 16);
					}
					break;
				}
				case STYLE_SEQUENCE: skip(input, frameCount * 12); break;
			}
			break;
		}
	}
}

/** Skips what {@link readTimeline} and {@link readColorTimeline} read, after a bezier count. */
function skipCurves (input: BinaryInput, frameCount: number, valueBytes: number, bezierBytes: number) {
	input.readInt(true);
	skip(input, 4 + valueBytes);
	for (let frame = 1; frame < frameCount; frame++) {
		skip(input, 4 + valueBytes);
		if (input.readByte() === CURVE_BEZIER) skip(input, bezierBytes);
	}
}

function skip (input: BinaryInput, bytes: number) {
	for (; bytes > 0; bytes--)
		input.readByte();
}

function readColorTimeline (input: BinaryInput, timelines: Array<Timeline>, timeline: CurveTimeline, n: number) {
	const frames = timeline.frames;
	const entries = n + 1;
	frames[0] = input.readFloat();
	for (let i = 1; i <= n; i++)
		frames[i] = input.readUnsignedByte() / 255;
	for (let frame = 0, f = 0, bezier = 0, frameLast = timeline.getFrameCount() - 1; frame < frameLast; frame++, f += entries) {
		const nf = f + entries;
		frames[nf] = input.readFloat();
		for (let i = 1; i <= n; i++)
			frames[nf + i] = input.readUnsignedByte() / 255;
		switch (input.readByte()) {
			case CURVE_STEPPED: timeline.setStepped(frame); break;
			case CURVE_BEZIER: {
				const time = frames[f], time2 = frames[nf];
				for (let i = 1; i <= n; i++)
					setBezier(input, timeline, bezier++, frame, i - 1, time, time2, frames[f + i], frames[nf + i], 1);
			}
		}
	}
	timelines.push(timeline);
}

function readBlend (input: BinaryInput, pose: BlendPose, blend: number) {
	pose._blendMode = blend & 31;
	pose.blendSpill = (blend & 64) !== 0;
	if ((blend & 128) !== 0) pose.blendFallback = input.readByte();
	if (BlendMode.hasAmount(pose._blendMode)) pose.blendAmount = input.readFloat();
}

function readBlendTimeline (input: BinaryInput, timelines: Array<Timeline>, timeline: BlendTimeline) {
	let time = input.readFloat(), amount = input.readFloat();
	for (let frame = 0, bezier = 0, frameLast = timeline.getFrameCount() - 1; ; frame++) {
		const blend = input.readByte();
		const fallback: BlendMode = (blend & 128) !== 0 ? input.readByte() : BlendMode.Normal;
		timeline.setFrame(frame, time, blend & 31, fallback, (blend & 64) !== 0, amount);
		if (frame === frameLast) break;
		const time2 = input.readFloat(), amount2 = input.readFloat();
		switch (input.readByte()) {
			case CURVE_STEPPED: timeline.setStepped(frame); break;
			case CURVE_BEZIER: setBezier(input, timeline, bezier++, frame, 0, time, time2, amount, amount2, 1); break;
		}
		time = time2;
		amount = amount2;
	}
	timelines.push(timeline);
}

/** @param mapped A bit for each value that is read. Other values are 0 and have no curve. */
function readTimeline (input: BinaryInput, timelines: Array<Timeline>, timeline: CurveTimeline, n: number, scale: number,
	mapped = -1) {
	const frames = timeline.frames;
	const entries = n + 1;
	frames[0] = input.readFloat();
	for (let i = 1; i <= n; i++)
		if ((mapped & (1 << (i - 1))) !== 0) frames[i] = input.readFloat() * scale;
	for (let frame = 0, f = 0, bezier = 0, frameLast = timeline.getFrameCount() - 1; frame < frameLast; frame++, f += entries) {
		const nf = f + entries;
		frames[nf] = input.readFloat();
		for (let i = 1; i <= n; i++)
			if ((mapped & (1 << (i - 1))) !== 0) frames[nf + i] = input.readFloat() * scale;
		switch (input.readByte()) {
			case CURVE_STEPPED: timeline.setStepped(frame); break;
			case CURVE_BEZIER: {
				const time = frames[f], time2 = frames[nf];
				for (let i = 1; i <= n; i++) {
					if ((mapped & (1 << (i - 1))) !== 0)
						setBezier(input, timeline, bezier++, frame, i - 1, time, time2, frames[f + i], frames[nf + i], scale);
					else
						timeline.setBezier(bezier++, frame, i - 1, time, 0, time, 0, time2, 0, time2, 0);
				}
			}
		}
	}
	timelines.push(timeline);
}

/** Reads a timeline with a scale for each value. */
function readTimelineScales (input: BinaryInput, timelines: Array<Timeline>, timeline: CurveTimeline, scales: number[]) {
	const frames = timeline.frames;
	const n = scales.length, entries = n + 1;
	frames[0] = input.readFloat();
	for (let i = 1; i <= n; i++)
		frames[i] = input.readFloat() * scales[i - 1];
	for (let frame = 0, f = 0, bezier = 0, frameLast = timeline.getFrameCount() - 1; frame < frameLast; frame++, f += entries) {
		const nf = f + entries;
		frames[nf] = input.readFloat();
		for (let i = 1; i <= n; i++)
			frames[nf + i] = input.readFloat() * scales[i - 1];
		switch (input.readByte()) {
			case CURVE_STEPPED: timeline.setStepped(frame); break;
			case CURVE_BEZIER: {
				const time = frames[f], time2 = frames[nf];
				for (let i = 1; i <= n; i++)
					setBezier(input, timeline, bezier++, frame, i - 1, time, time2, frames[f + i], frames[nf + i], scales[i - 1]);
			}
		}
	}
	timelines.push(timeline);
}

function readDrawOrder (input: BinaryInput, slotCount: number): number[] | null {
	const changeCount = input.readInt(true);
	if (changeCount === 0) return null;
	const drawOrder = new Array<number>(slotCount).fill(-1);
	const unchanged = new Array<number>(slotCount - changeCount);
	let originalIndex = 0, unchangedIndex = 0;
	for (let i = 0; i < changeCount; i++) {
		const slotIndex = input.readInt(true);
		// Collect unchanged items.
		while (originalIndex !== slotIndex)
			unchanged[unchangedIndex++] = originalIndex++;
		// Set changed items.
		drawOrder[originalIndex + input.readInt(true)] = originalIndex++;
	}
	// Collect remaining unchanged items.
	while (originalIndex < slotCount)
		unchanged[unchangedIndex++] = originalIndex++;
	// Fill in unchanged items.
	for (let i = slotCount - 1; i >= 0; i--)
		if (drawOrder[i] === -1) drawOrder[i] = unchanged[--unchangedIndex];
	return drawOrder;
}

function setBezier (input: BinaryInput, timeline: CurveTimeline, bezier: number, frame: number, value: number,
	time1: number, time2: number, value1: number, value2: number, scale: number) {
	timeline.setBezier(bezier, frame, value, time1, value1, input.readFloat(), input.readFloat() * scale, input.readFloat(), input.readFloat() * scale, time2, value2);
}

const BONE_ROTATE = 0;
const BONE_TRANSLATE = 1;
const BONE_TRANSLATEX = 2;
const BONE_TRANSLATEY = 3;
const BONE_SCALE = 4;
const BONE_SCALEX = 5;
const BONE_SCALEY = 6;
const BONE_SHEAR = 7;
const BONE_SHEARX = 8;
const BONE_SHEARY = 9;
const BONE_INHERIT = 10;

const SLOT_ATTACHMENT = 0;
const SLOT_RGBA = 1;
const SLOT_RGB = 2;
const SLOT_RGBA2 = 3;
const SLOT_RGB2 = 4;
const SLOT_ALPHA = 5;
const SLOT_BLEND = 6;

const GROUP_RGBA = 0;
const GROUP_RGB = 1;
const GROUP_RGBA2 = 2;
const GROUP_RGB2 = 3;
const GROUP_ALPHA = 4;
const GROUP_CLIP = 5;
const GROUP_BLEND = 6;

const CONSTRAINT_IK = 0;
const CONSTRAINT_PATH = 1;
const CONSTRAINT_TRANSFORM = 2;
const CONSTRAINT_PHYSICS = 3;
const CONSTRAINT_SLIDER = 4;
const CONSTRAINT_RANGE = 5;

const ATTACHMENT_DEFORM = 0;
const ATTACHMENT_SEQUENCE = 1;
const ATTACHMENT_STYLE = 2;
const ATTACHMENT_SCISSOR = 3;

const STYLE_VALUE = 0;
const STYLE_COLOR = 1;
const STYLE_BOOL = 2;
const STYLE_ARRAY = 3;
const STYLE_SEQUENCE = 4;
const STYLE_SCALED = 8;

const PATH_POSITION = 0;
const PATH_SPACING = 1;
const PATH_MIX = 2;

const PHYSICS_INERTIA = 0;
const PHYSICS_STRENGTH = 1;
const PHYSICS_DAMPING = 2;
const PHYSICS_MASS = 4;
const PHYSICS_WIND = 5;
const PHYSICS_GRAVITY = 6;
const PHYSICS_MIX = 7;
const PHYSICS_RESET = 8;

const SLIDER_TIME = 0;
const SLIDER_MIX = 1;

const RANGE_MIX = 0;
const RANGE_LIMITS = 1;

// biome-ignore lint/correctness/noUnusedVariables: intentional
const CURVE_LINEAR = 0;
const CURVE_STEPPED = 1;
const CURVE_BEZIER = 2;
