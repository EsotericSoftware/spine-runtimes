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

import java.io.EOFException;
import java.io.IOException;
import java.io.InputStream;
import java.util.Arrays;

import com.badlogic.gdx.files.FileHandle;
import com.badlogic.gdx.graphics.Color;
import com.badlogic.gdx.graphics.g2d.TextureAtlas;
import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.DataInput;
import com.badlogic.gdx.utils.Null;
import com.badlogic.gdx.utils.SerializationException;

import com.esotericsoftware.spine.Animation.AttachmentTimeline;
import com.esotericsoftware.spine.Animation.BlendTimeline;
import com.esotericsoftware.spine.Animation.CurveTimeline;
import com.esotericsoftware.spine.Animation.DeformTimeline;
import com.esotericsoftware.spine.Animation.DrawOrderFolderTimeline;
import com.esotericsoftware.spine.Animation.DrawOrderTimeline;
import com.esotericsoftware.spine.Animation.EventTimeline;
import com.esotericsoftware.spine.Animation.GroupAlphaTimeline;
import com.esotericsoftware.spine.Animation.GroupBlendTimeline;
import com.esotericsoftware.spine.Animation.GroupClipTimeline;
import com.esotericsoftware.spine.Animation.GroupRGB2Timeline;
import com.esotericsoftware.spine.Animation.GroupRGBA2Timeline;
import com.esotericsoftware.spine.Animation.GroupRGBATimeline;
import com.esotericsoftware.spine.Animation.GroupRGBTimeline;
import com.esotericsoftware.spine.Animation.IkConstraintTimeline;
import com.esotericsoftware.spine.Animation.InheritTimeline;
import com.esotericsoftware.spine.Animation.PathConstraintMixTimeline;
import com.esotericsoftware.spine.Animation.PathConstraintPositionTimeline;
import com.esotericsoftware.spine.Animation.PathConstraintSpacingTimeline;
import com.esotericsoftware.spine.Animation.PhysicsConstraintDampingTimeline;
import com.esotericsoftware.spine.Animation.PhysicsConstraintGravityTimeline;
import com.esotericsoftware.spine.Animation.PhysicsConstraintInertiaTimeline;
import com.esotericsoftware.spine.Animation.PhysicsConstraintMassTimeline;
import com.esotericsoftware.spine.Animation.PhysicsConstraintMixTimeline;
import com.esotericsoftware.spine.Animation.PhysicsConstraintResetTimeline;
import com.esotericsoftware.spine.Animation.PhysicsConstraintStrengthTimeline;
import com.esotericsoftware.spine.Animation.PhysicsConstraintWindTimeline;
import com.esotericsoftware.spine.Animation.RangeConstraintMixTimeline;
import com.esotericsoftware.spine.Animation.RangeConstraintTimeline;
import com.esotericsoftware.spine.Animation.RotateTimeline;
import com.esotericsoftware.spine.Animation.ScaleTimeline;
import com.esotericsoftware.spine.Animation.ScaleXTimeline;
import com.esotericsoftware.spine.Animation.ScaleYTimeline;
import com.esotericsoftware.spine.Animation.ScissorTimeline;
import com.esotericsoftware.spine.Animation.SequenceTimeline;
import com.esotericsoftware.spine.Animation.ShearTimeline;
import com.esotericsoftware.spine.Animation.ShearXTimeline;
import com.esotericsoftware.spine.Animation.ShearYTimeline;
import com.esotericsoftware.spine.Animation.SliderMixTimeline;
import com.esotericsoftware.spine.Animation.SliderTimeline;
import com.esotericsoftware.spine.Animation.SlotAlphaTimeline;
import com.esotericsoftware.spine.Animation.SlotBlendTimeline;
import com.esotericsoftware.spine.Animation.SlotRGB2Timeline;
import com.esotericsoftware.spine.Animation.SlotRGBA2Timeline;
import com.esotericsoftware.spine.Animation.SlotRGBATimeline;
import com.esotericsoftware.spine.Animation.SlotRGBTimeline;
import com.esotericsoftware.spine.Animation.StyleArrayTimeline;
import com.esotericsoftware.spine.Animation.StyleBoolTimeline;
import com.esotericsoftware.spine.Animation.StyleColorTimeline;
import com.esotericsoftware.spine.Animation.StyleSequenceTimeline;
import com.esotericsoftware.spine.Animation.StyleTimeline1;
import com.esotericsoftware.spine.Animation.Timeline;
import com.esotericsoftware.spine.Animation.TransformConstraintTimeline;
import com.esotericsoftware.spine.Animation.TranslateTimeline;
import com.esotericsoftware.spine.Animation.TranslateXTimeline;
import com.esotericsoftware.spine.Animation.TranslateYTimeline;
import com.esotericsoftware.spine.BoneData.Inherit;
import com.esotericsoftware.spine.ConstraintData.ScaleYMode;
import com.esotericsoftware.spine.PathConstraintData.PositionMode;
import com.esotericsoftware.spine.PathConstraintData.RotateMode;
import com.esotericsoftware.spine.PathConstraintData.SpacingMode;
import com.esotericsoftware.spine.RangeConstraintData.RangeProperty;
import com.esotericsoftware.spine.TransformConstraintData.FromDirection;
import com.esotericsoftware.spine.TransformConstraintData.FromDistance;
import com.esotericsoftware.spine.TransformConstraintData.FromProperty;
import com.esotericsoftware.spine.TransformConstraintData.FromRotate;
import com.esotericsoftware.spine.TransformConstraintData.FromScaleX;
import com.esotericsoftware.spine.TransformConstraintData.FromScaleY;
import com.esotericsoftware.spine.TransformConstraintData.FromShearY;
import com.esotericsoftware.spine.TransformConstraintData.FromX;
import com.esotericsoftware.spine.TransformConstraintData.FromY;
import com.esotericsoftware.spine.TransformConstraintData.ToDirection;
import com.esotericsoftware.spine.TransformConstraintData.ToDistance;
import com.esotericsoftware.spine.TransformConstraintData.ToProperty;
import com.esotericsoftware.spine.TransformConstraintData.ToRotate;
import com.esotericsoftware.spine.TransformConstraintData.ToScaleX;
import com.esotericsoftware.spine.TransformConstraintData.ToScaleY;
import com.esotericsoftware.spine.TransformConstraintData.ToShearY;
import com.esotericsoftware.spine.TransformConstraintData.ToX;
import com.esotericsoftware.spine.TransformConstraintData.ToY;
import com.esotericsoftware.spine.attachments.Attachment;
import com.esotericsoftware.spine.attachments.AttachmentLoader;
import com.esotericsoftware.spine.attachments.AttachmentType;
import com.esotericsoftware.spine.attachments.BoundingBoxAttachment;
import com.esotericsoftware.spine.attachments.ClippingAttachment;
import com.esotericsoftware.spine.attachments.MeshAttachment;
import com.esotericsoftware.spine.attachments.PathAttachment;
import com.esotericsoftware.spine.attachments.PointAttachment;
import com.esotericsoftware.spine.attachments.RegionAttachment;
import com.esotericsoftware.spine.attachments.ScissorAttachment;
import com.esotericsoftware.spine.attachments.Sequence;
import com.esotericsoftware.spine.attachments.Sequence.SequenceMode;
import com.esotericsoftware.spine.attachments.VertexAttachment;
import com.esotericsoftware.spine.vector.Feather;
import com.esotericsoftware.spine.vector.Fill;
import com.esotericsoftware.spine.vector.Paint;
import com.esotericsoftware.spine.vector.Paint.PaintType;
import com.esotericsoftware.spine.vector.Paint.Tile;
import com.esotericsoftware.spine.vector.ShapeAttachment;
import com.esotericsoftware.spine.vector.Stroke;
import com.esotericsoftware.spine.vector.Stroke.Align;
import com.esotericsoftware.spine.vector.Stroke.Cap;
import com.esotericsoftware.spine.vector.Stroke.Join;
import com.esotericsoftware.spine.vector.Style;
import com.esotericsoftware.spine.vector.Trim;

/** Loads skeleton data in the Spine binary format.
 * <p>
 * See <a href="https://esotericsoftware.com/spine-binary-format">Spine binary format</a> and
 * <a href="https://esotericsoftware.com/spine-loading-skeleton-data#JSON-and-binary-data">JSON and binary data</a> in the Spine
 * Runtimes Guide. */
public class SkeletonBinary extends SkeletonLoader {
	static public final int BONE_ROTATE = 0;
	static public final int BONE_TRANSLATE = 1;
	static public final int BONE_TRANSLATEX = 2;
	static public final int BONE_TRANSLATEY = 3;
	static public final int BONE_SCALE = 4;
	static public final int BONE_SCALEX = 5;
	static public final int BONE_SCALEY = 6;
	static public final int BONE_SHEAR = 7;
	static public final int BONE_SHEARX = 8;
	static public final int BONE_SHEARY = 9;
	static public final int BONE_INHERIT = 10;

	static public final int SLOT_ATTACHMENT = 0;
	static public final int SLOT_RGBA = 1;
	static public final int SLOT_RGB = 2;
	static public final int SLOT_RGBA2 = 3;
	static public final int SLOT_RGB2 = 4;
	static public final int SLOT_ALPHA = 5;
	static public final int SLOT_BLEND = 6;

	static public final int GROUP_RGBA = 0;
	static public final int GROUP_RGB = 1;
	static public final int GROUP_RGBA2 = 2;
	static public final int GROUP_RGB2 = 3;
	static public final int GROUP_ALPHA = 4;
	static public final int GROUP_CLIP = 5;
	static public final int GROUP_BLEND = 6;

	static public final int CONSTRAINT_IK = 0;
	static public final int CONSTRAINT_PATH = 1;
	static public final int CONSTRAINT_TRANSFORM = 2;
	static public final int CONSTRAINT_PHYSICS = 3;
	static public final int CONSTRAINT_SLIDER = 4;
	static public final int CONSTRAINT_RANGE = 5;

	static public final int ATTACHMENT_DEFORM = 0;
	static public final int ATTACHMENT_SEQUENCE = 1;
	static public final int ATTACHMENT_STYLE = 2;
	static public final int ATTACHMENT_SCISSOR = 3;

	static public final int STYLE_VALUE = 0;
	static public final int STYLE_COLOR = 1;
	static public final int STYLE_BOOL = 2;
	static public final int STYLE_ARRAY = 3;
	static public final int STYLE_SEQUENCE = 4;
	static public final int STYLE_SCALED = 8;

	static public final int PATH_POSITION = 0;
	static public final int PATH_SPACING = 1;
	static public final int PATH_MIX = 2;

	static public final int PHYSICS_INERTIA = 0;
	static public final int PHYSICS_STRENGTH = 1;
	static public final int PHYSICS_DAMPING = 2;
	static public final int PHYSICS_MASS = 4;
	static public final int PHYSICS_WIND = 5;
	static public final int PHYSICS_GRAVITY = 6;
	static public final int PHYSICS_MIX = 7;
	static public final int PHYSICS_RESET = 8;

	static public final int SLIDER_TIME = 0;
	static public final int SLIDER_MIX = 1;

	static public final int RANGE_MIX = 0;
	static public final int RANGE_LIMITS = 1;

	static public final int CURVE_LINEAR = 0;
	static public final int CURVE_STEPPED = 1;
	static public final int CURVE_BEZIER = 2;

	private final Array<LinkedMesh> linkedMeshes = new Array(true, 8, LinkedMesh[]::new);
	private final Array<LinkedShape> linkedShapes = new Array(true, 8, LinkedShape[]::new);

	public SkeletonBinary (AttachmentLoader attachmentLoader) {
		super(attachmentLoader);
	}

	public SkeletonBinary (TextureAtlas atlas) {
		super(atlas);
	}

	public SkeletonData readSkeletonData (FileHandle file) {
		if (file == null) throw new IllegalArgumentException("file cannot be null.");
		try {
			SkeletonData skeletonData = readSkeletonData(file.read(10 * 1024));
			skeletonData.name = file.nameWithoutExtension();
			return skeletonData;
		} catch (Throwable ex) {
			throw new SerializationException("Error reading binary skeleton file: " + file, ex);
		}
	}

	public SkeletonData readSkeletonData (InputStream dataInput) {
		if (dataInput == null) throw new IllegalArgumentException("dataInput cannot be null.");

		float scale = this.scale;

		var input = new SkeletonInput(dataInput);
		var skeletonData = new SkeletonData();
		String version = null;
		try {
			long hash = input.readLong();
			skeletonData.hash = hash == 0 ? null : Long.toString(hash);
			skeletonData.version = input.readString();
			if (skeletonData.version.isEmpty()) skeletonData.version = null;
			version = skeletonData.version;
			checkVersion(version);
			skeletonData.x = input.readFloat();
			skeletonData.y = input.readFloat();
			skeletonData.width = input.readFloat();
			skeletonData.height = input.readFloat();
			skeletonData.referenceScale = input.readFloat() * scale;

			boolean nonessential = input.readBoolean();
			if (nonessential) {
				skeletonData.fps = input.readFloat();
				skeletonData.imagesPath = input.readString();
				skeletonData.audioPath = input.readString();
				skeletonData.images = input.readBoolean(); // Do not port (skip 2 bytes).
				skeletonData.audio = input.readBoolean();
			}

			int n;
			Object[] o;

			// Strings.
			o = input.strings = new String[n = input.readInt(true)];
			for (int i = 0; i < n; i++)
				o[i] = input.readString();

			// Bones.
			BoneData[] bones = skeletonData.bones.setSize(n = input.readInt(true));
			for (int i = 0; i < n; i++) {
				String name = input.readString();
				BoneData parent = i == 0 ? null : bones[input.readInt(true)];
				var data = new BoneData(i, name, parent);
				BonePose setup = data.setupPose;
				setup.rotation = input.readFloat();
				setup.x = input.readFloat() * scale;
				setup.y = input.readFloat() * scale;
				setup.scaleX = input.readFloat();
				setup.scaleY = input.readFloat();
				setup.shearX = input.readFloat();
				setup.shearY = input.readFloat();
				setup.inherit = Inherit.values[input.readByte()];
				data.length = input.readFloat() * scale;
				data.skinRequired = input.readBoolean();
				if (nonessential) {
					Color.rgba8888ToColor(data.color, input.readInt());
					data.icon = input.readString();
					data.iconSize = input.readFloat();
					data.iconRotation = input.readFloat();
					data.visible = input.readBoolean();
				}
				bones[i] = data;
			}

			// Groups.
			GroupData[] groups = skeletonData.groups.setSize(n = input.readInt(true));
			for (int i = 0; i < n; i++) {
				var data = new GroupData(i, input.readString());
				int flags = input.readByte();
				data.combine = (flags & 1) != 0;
				if ((flags & 2) != 0) Color.rgba8888ToColor(data.setupPose.color, input.readInt());
				if ((flags & 4) != 0) Color.rgb888ToColor(data.setupPose.darkColor = new Color(), input.readInt());
				data.clipInverse = (flags & 8) != 0;
				data.visible = (flags & 16) == 0;
				data.clipLuminance = (flags & 32) != 0;
				if ((flags & 64) != 0) {
					data.setupPose.clipThreshold = input.readFloat();
					data.setupPose.clipSoftness = input.readFloat();
				}
				if ((flags & 128) != 0) readBlend(input, data.setupPose, input.readByte());
				groups[i] = data;
			}

			// Slots.
			SlotData[] slots = skeletonData.slots.setSize(n = input.readInt(true));
			for (int i = 0; i < n; i++) {
				String slotName = input.readString();
				var boneData = bones[input.readInt(true)];
				var data = new SlotData(i, slotName, boneData);
				Color.rgba8888ToColor(data.setupPose.color, input.readInt());

				int darkColor = input.readInt();
				if (darkColor != -1) Color.rgb888ToColor(data.setupPose.darkColor = new Color(), darkColor);

				data.attachmentName = input.readStringRef();
				int flags = input.readByte();
				data.visible = (flags & 32) == 0;
				readBlend(input, data.setupPose, flags);

				int nn = input.readInt(true);
				GroupData[] slotGroups = data.groups.setSize(nn);
				for (int ii = 0; ii < nn; ii++)
					slotGroups[ii] = groups[input.readInt(true)];

				slots[i] = data;
			}

			// Group clip sources.
			for (int i = 0, nn = skeletonData.groups.size; i < nn; i++) {
				int source = input.readInt(true);
				if (source == 0) continue;
				if ((source & 1) != 0)
					groups[i].clipSlot = slots[source >> 1];
				else
					groups[i].clipGroup = groups[(source >> 1) - 1];
			}

			// Constraints.
			int constraintCount = input.readInt(true);
			ConstraintData[] constraints = skeletonData.constraints.setSize(constraintCount);
			for (int i = 0; i < constraintCount; i++) {
				String name = input.readString();
				int nn;
				switch (input.readByte()) {
				case CONSTRAINT_IK -> {
					var data = new IkConstraintData(name);
					BoneData[] constraintBones = data.bones.setSize(nn = input.readInt(true));
					for (int ii = 0; ii < nn; ii++)
						constraintBones[ii] = bones[input.readInt(true)];
					data.target = bones[input.readInt(true)];
					int flags = input.read();
					data.skinRequired = (flags & 1) != 0;
					if ((flags & 2) != 0) data.scaleYMode = ScaleYMode.values[input.read()];
					IkConstraintPose setup = data.setupPose;
					setup.bendDirection = (flags & 4) != 0 ? -1 : 1;
					setup.compress = (flags & 8) != 0;
					setup.stretch = (flags & 16) != 0;
					if ((flags & 32) != 0) setup.mix = (flags & 64) != 0 ? input.readFloat() : 1;
					if ((flags & 128) != 0) setup.softness = input.readFloat() * scale;
					constraints[i] = data;
				}
				case CONSTRAINT_TRANSFORM -> {
					var data = new TransformConstraintData(name);
					BoneData[] constraintBones = data.bones.setSize(nn = input.readInt(true));
					for (int ii = 0; ii < nn; ii++)
						constraintBones[ii] = bones[input.readInt(true)];
					data.source = readOptionalBone(input, bones); // Null for a vertex source, which is read after skins.
					data.relativeSource = readOptionalBone(input, bones);
					data.relativeTarget = readOptionalBone(input, bones);
					int flags = input.read();
					data.skinRequired = (flags & 1) != 0;
					data.localSource = (flags & 2) != 0;
					data.localTarget = (flags & 4) != 0;
					data.additive = (flags & 8) != 0;
					data.clamp = (flags & 16) != 0;
					if ((flags & 32) != 0) data.softness = input.readFloat();
					FromProperty[] froms = data.properties.setSize(nn = input.readInt(true));
					for (int ii = 0, tn; ii < nn; ii++) {
						float fromScale = 1;
						FromProperty from = switch (input.readByte()) {
						case 0 -> new FromRotate();
						case 1 -> {
							fromScale = scale;
							yield new FromX();
						}
						case 2 -> {
							fromScale = scale;
							yield new FromY();
						}
						case 3 -> new FromScaleX();
						case 4 -> new FromScaleY();
						case 5 -> new FromShearY();
						case 6 -> {
							fromScale = scale;
							yield new FromDistance();
						}
						case 7 -> new FromDirection();
						default -> null;
						};
						from.offset = input.readFloat() * fromScale;
						ToProperty[] tos = from.to.setSize(tn = input.readByte());
						for (int t = 0; t < tn; t++) {
							float toScale = 1;
							ToProperty to = switch (input.readByte()) {
							case 0 -> new ToRotate();
							case 1 -> {
								toScale = scale;
								yield new ToX();
							}
							case 2 -> {
								toScale = scale;
								yield new ToY();
							}
							case 3 -> new ToScaleX();
							case 4 -> new ToScaleY();
							case 5 -> new ToShearY();
							case 6 -> {
								toScale = scale;
								yield new ToDistance();
							}
							case 7 -> new ToDirection();
							default -> null;
							};
							to.offset = input.readFloat() * toScale;
							to.max = input.readFloat() * toScale;
							to.scale = input.readFloat() * toScale / fromScale;
							tos[t] = to;
						}
						froms[ii] = from;
					}
					flags = input.read();
					if ((flags & 1) != 0) data.offsets[TransformConstraintData.ROTATION] = input.readFloat();
					if ((flags & 2) != 0) data.offsets[TransformConstraintData.X] = input.readFloat() * scale;
					if ((flags & 4) != 0) data.offsets[TransformConstraintData.Y] = input.readFloat() * scale;
					if ((flags & 8) != 0) data.offsets[TransformConstraintData.SCALEX] = input.readFloat();
					if ((flags & 16) != 0) data.offsets[TransformConstraintData.SCALEY] = input.readFloat();
					if ((flags & 32) != 0) data.offsets[TransformConstraintData.SHEARY] = input.readFloat();
					flags = input.read();
					TransformConstraintPose setup = data.setupPose;
					if ((flags & 1) != 0) setup.mixRotate = input.readFloat();
					if ((flags & 2) != 0) setup.mixX = input.readFloat();
					if ((flags & 4) != 0) setup.mixY = input.readFloat();
					if ((flags & 8) != 0) setup.mixScaleX = input.readFloat();
					if ((flags & 16) != 0) setup.mixScaleY = input.readFloat();
					if ((flags & 32) != 0) setup.mixShearY = input.readFloat();
					if ((flags & 64) != 0) setup.mixDistance = input.readFloat();
					if ((flags & 128) != 0) setup.mixDirection = input.readFloat();
					constraints[i] = data;
				}
				case CONSTRAINT_PATH -> {
					var data = new PathConstraintData(name);
					BoneData[] constraintBones = data.bones.setSize(nn = input.readInt(true));
					for (int ii = 0; ii < nn; ii++)
						constraintBones[ii] = bones[input.readInt(true)];
					data.slot = slots[input.readInt(true)];
					int flags = input.read();
					data.skinRequired = (flags & 1) != 0;
					data.positionMode = PositionMode.values[(flags >> 1) & 0b1];
					data.spacingMode = SpacingMode.values[(flags >> 2) & 0b11];
					data.rotateMode = RotateMode.values[(flags >> 4) & 0b11];
					if ((flags & 128) != 0) data.offsetRotation = input.readFloat();
					PathConstraintPose setup = data.setupPose;
					setup.position = input.readFloat();
					if (data.positionMode == PositionMode.fixed) setup.position *= scale;
					setup.spacing = input.readFloat();
					if (data.spacingMode == SpacingMode.length || data.spacingMode == SpacingMode.fixed) setup.spacing *= scale;
					setup.mixRotate = input.readFloat();
					setup.mixX = input.readFloat();
					setup.mixY = input.readFloat();
					constraints[i] = data;
				}
				case CONSTRAINT_PHYSICS -> {
					var data = new PhysicsConstraintData(name);
					data.bone = bones[input.readInt(true)];
					int flags = input.read();
					data.skinRequired = (flags & 1) != 0;
					if ((flags & 2) != 0) data.x = input.readFloat();
					if ((flags & 4) != 0) data.y = input.readFloat();
					if ((flags & 8) != 0) data.rotate = input.readFloat();
					if ((flags & 16) != 0) {
						float scaleX = input.readFloat();
						if (scaleX < -2) {
							data.scaleYMode = ScaleYMode.volume;
							scaleX = -2 - scaleX;
						} else if (scaleX < 0) {
							data.scaleYMode = ScaleYMode.uniform;
							scaleX = -1 - scaleX;
						}
						data.scaleX = scaleX;
					}
					if ((flags & 32) != 0) data.shearX = input.readFloat();
					data.limit = ((flags & 64) != 0 ? input.readFloat() : 5000) * scale;
					data.step = 1f / input.readUnsignedByte();
					PhysicsConstraintPose setup = data.setupPose;
					setup.inertia = input.readFloat();
					setup.strength = input.readFloat();
					setup.damping = input.readFloat();
					setup.massInverse = (flags & 128) != 0 ? input.readFloat() : 1;
					setup.wind = input.readFloat();
					setup.gravity = input.readFloat();
					flags = input.read();
					if ((flags & 1) != 0) data.inertiaGlobal = true;
					if ((flags & 2) != 0) data.strengthGlobal = true;
					if ((flags & 4) != 0) data.dampingGlobal = true;
					if ((flags & 8) != 0) data.massGlobal = true;
					if ((flags & 16) != 0) data.windGlobal = true;
					if ((flags & 32) != 0) data.gravityGlobal = true;
					if ((flags & 64) != 0) data.mixGlobal = true;
					setup.mix = (flags & 128) != 0 ? input.readFloat() : 1;
					constraints[i] = data;
				}
				case CONSTRAINT_SLIDER -> {
					var data = new SliderData(name);
					int flags = input.read();
					data.skinRequired = (flags & 1) != 0;
					data.loop = (flags & 2) != 0;
					data.additive = (flags & 4) != 0;
					if ((flags & 8) != 0) data.setupPose.time = input.readFloat();
					if ((flags & 16) != 0) data.setupPose.mix = (flags & 32) != 0 ? input.readFloat() : 1;
					if ((flags & 64) != 0) {
						data.local = (flags & 128) != 0;
						data.bone = readOptionalBone(input, bones); // Null for a vertex source, which is read after skins.
						data.relative = readOptionalBone(input, bones);
						float offset = input.readFloat();
						float propertyScale = 1;
						data.property = switch (input.readByte()) {
						case 0 -> new FromRotate();
						case 1 -> {
							propertyScale = scale;
							yield new FromX();
						}
						case 2 -> {
							propertyScale = scale;
							yield new FromY();
						}
						case 3 -> new FromScaleX();
						case 4 -> new FromScaleY();
						case 5 -> new FromShearY();
						case 6 -> {
							propertyScale = scale;
							yield new FromDistance();
						}
						case 7 -> new FromDirection();
						default -> null;
						};
						data.property.offset = offset * propertyScale;
						data.offset = input.readFloat();
						data.scale = input.readFloat() / propertyScale;
						data.max = input.readFloat();
						data.softness = input.readFloat();
					}
					constraints[i] = data;
				}
				case CONSTRAINT_RANGE -> {
					var data = new RangeConstraintData(name);
					BoneData[] constraintBones = data.bones.setSize(nn = input.readInt(true));
					for (int ii = 0; ii < nn; ii++)
						constraintBones[ii] = bones[input.readInt(true)];
					data.relative = readOptionalBone(input, bones);
					int flags = input.read();
					data.skinRequired = (flags & 1) != 0;
					data.local = (flags & 2) != 0;
					RangeConstraintPose setup = data.setupPose;
					setup.mix = (flags & 4) != 0 ? input.readFloat() : 1;
					if ((flags & 8) != 0) setup.softness = input.readFloat();
					RangeProperty[] properties = data.properties.setSize(nn = input.readInt(true));
					float[] limits = setup.limits = new float[nn << 1];
					for (int ii = 0, l = 0; ii < nn; ii++, l += 2) {
						RangeProperty property = properties[ii] = RangeProperty.values[input.readByte()];
						float propertyScale = rangeScale(property);
						limits[l] = input.readFloat() * propertyScale;
						limits[l + 1] = input.readFloat() * propertyScale;
					}
					constraints[i] = data;
				}
				}
			}

			// Default skin.
			Skin defaultSkin = readSkin(input, skeletonData, true, nonessential);
			if (defaultSkin != null) {
				skeletonData.defaultSkin = defaultSkin;
				skeletonData.skins.add(defaultSkin);
			}

			// Skins.
			{
				int i = skeletonData.skins.size;
				o = skeletonData.skins.setSize(n = i + input.readInt(true));
				for (; i < n; i++)
					o[i] = readSkin(input, skeletonData, false, nonessential);
			}

			// Linked meshes.
			n = linkedMeshes.size;
			LinkedMesh[] items = linkedMeshes.items;
			for (int i = 0; i < n; i++) {
				LinkedMesh linked = items[i];
				Skin skin = skeletonData.skins.items[linked.skinIndex];
				Attachment source = skin.getAttachment(linked.sourceIndex, linked.source);
				if (source == null) throw new SerializationException("Source mesh not found: " + linked.source);
				linked.mesh.setTimelineAttachment(linked.inheritTimelines ? source : linked.mesh);
				linked.mesh.setSourceMesh((MeshAttachment)source);
				linked.mesh.updateSequence();
			}
			linkedMeshes.clear();

			// Linked shapes.
			n = linkedShapes.size;
			LinkedShape[] shapeItems = linkedShapes.items;
			for (int i = 0; i < n; i++) {
				LinkedShape linked = shapeItems[i];
				Skin skin = skeletonData.skins.items[linked.skinIndex];
				Attachment sourceAttachment = skin.getAttachment(linked.sourceIndex, linked.source);
				if (sourceAttachment == null) throw new SerializationException("Source shape not found: " + linked.source);
				var source = (ShapeAttachment)sourceAttachment;
				ShapeAttachment shape = linked.shape;
				shape.setSourceShape(source);
				shape.modified();
				shape.setTimelineAttachment(linked.inheritTimelines ? source : shape);
			}
			linkedShapes.clear();

			// Vertex sources.
			for (int i = 0; i < constraintCount; i++) {
				if (constraints[i] instanceof TransformConstraintData data) {
					if (data.source == null) data.vertexSource = readVertexSource(input, skeletonData);
				} else if (constraints[i] instanceof SliderData data && data.property != null && data.bone == null)
					data.vertexSource = readVertexSource(input, skeletonData);
			}

			// Events.
			o = skeletonData.events.setSize(n = input.readInt(true));
			for (int i = 0; i < n; i++) {
				var data = new EventData(input.readString());
				Event setup = data.setupPose;
				setup.intValue = input.readInt(false);
				setup.floatValue = input.readFloat();
				setup.stringValue = input.readString();
				data.audioPath = input.readString();
				if (data.audioPath != null) {
					setup.volume = input.readFloat();
					setup.balance = input.readFloat();
				}
				o[i] = data;
			}

			// Animations.
			Animation[] animations = skeletonData.animations.setSize(n = input.readInt(true));
			for (int i = 0; i < n; i++)
				animations[i] = readAnimation(input, input.readString(), skeletonData, nonessential);

			for (int i = 0; i < constraintCount; i++)
				if (constraints[i] instanceof SliderData data) data.animation = animations[input.readInt(true)];
		} catch (Throwable ex) {
			if (version != null) throw new SerializationException("Error reading binary skeleton data, version: " + version, ex);
			throw new SerializationException("Error reading binary skeleton data.", ex);
		} finally {
			try {
				input.close();
			} catch (IOException ignored) {
			}
		}
		return skeletonData;
	}

	private @Null Skin readSkin (SkeletonInput input, SkeletonData skeletonData, boolean defaultSkin, boolean nonessential)
		throws IOException {

		Skin skin;
		int slotCount;
		if (defaultSkin) {
			slotCount = input.readInt(true);
			if (slotCount == 0) return null;
			skin = new Skin("default");
		} else {
			skin = new Skin(input.readString());

			if (nonessential) Color.rgba8888ToColor(skin.color, input.readInt());

			int n;
			Object[] from = skeletonData.bones.items, to = skin.bones.setSize(n = input.readInt(true));
			for (int i = 0; i < n; i++)
				to[i] = from[input.readInt(true)];

			from = skeletonData.constraints.items;
			to = skin.constraints.setSize(n = input.readInt(true));
			for (int i = 0; i < n; i++)
				to[i] = from[input.readInt(true)];

			slotCount = input.readInt(true);
		}

		for (int i = 0; i < slotCount; i++) {
			int slotIndex = input.readInt(true);
			for (int ii = 0, nn = input.readInt(true); ii < nn; ii++) {
				String placeholder = input.readStringRef();
				Attachment attachment = readAttachment(input, skeletonData, skin, slotIndex, placeholder, nonessential);
				if (attachment != null) skin.setAttachment(slotIndex, placeholder, attachment);
			}
		}
		return skin;
	}

	private Attachment readAttachment (SkeletonInput input, SkeletonData skeletonData, Skin skin, int slotIndex,
		String placeholder, boolean nonessential) throws IOException {
		float scale = this.scale;

		int flags = input.readByte();
		String name = (flags & 8) != 0 ? input.readStringRef() : placeholder;
		Attachment attachment = switch (AttachmentType.values[flags & 0b111]) {
		case region -> {
			String path = (flags & 16) != 0 ? input.readStringRef() : null;
			int color = (flags & 32) != 0 ? input.readInt() : 0xffffffff;
			Sequence sequence = readSequence(input, (flags & 64) != 0);
			float rotation = (flags & 128) != 0 ? input.readFloat() : 0;
			float x = input.readFloat();
			float y = input.readFloat();
			float scaleX = input.readFloat();
			float scaleY = input.readFloat();
			float width = input.readFloat();
			float height = input.readFloat();

			if (path == null) path = name;
			RegionAttachment region = attachmentLoader.newRegionAttachment(skin, placeholder, name, path, sequence);
			if (region == null) yield null;
			region.setPath(path);
			region.setX(x * scale);
			region.setY(y * scale);
			region.setScaleX(scaleX);
			region.setScaleY(scaleY);
			region.setRotation(rotation);
			region.setWidth(width * scale);
			region.setHeight(height * scale);
			Color.rgba8888ToColor(region.getColor(), color);
			region.updateSequence();
			yield region;
		}
		case boundingbox -> {
			Vertices vertices = readVertices(input, (flags & 16) != 0);
			int color = nonessential ? input.readInt() : 0;

			BoundingBoxAttachment box = attachmentLoader.newBoundingBoxAttachment(skin, placeholder, name);
			if (box == null) yield null;
			box.setWorldVerticesLength(vertices.length);
			box.setVertices(vertices.vertices);
			box.setBones(vertices.bones);
			box.setWeightedVertexCount(vertices.weighted);
			if (nonessential) Color.rgba8888ToColor(box.getColor(), color);
			yield box;
		}
		case mesh -> {
			String path = (flags & 16) != 0 ? input.readStringRef() : name;
			int color = (flags & 32) != 0 ? input.readInt() : 0xffffffff;
			Sequence sequence = readSequence(input, (flags & 64) != 0);
			int hullLength = input.readInt(true);
			Vertices vertices = readVertices(input, (flags & 128) != 0);
			float[] uvs = readFloatArray(input, vertices.length, 1);
			short[] triangles = readShortArray(input, (vertices.length - hullLength - 2) * 3);

			int slotCount = input.readInt(true);
			int[] timelineSlots = null;
			if (slotCount > 0) {
				timelineSlots = new int[slotCount];
				for (int i = 0; i < slotCount; i++)
					timelineSlots[i] = input.readInt(true);
			}

			short[] edges = null;
			float width = 0, height = 0;
			if (nonessential) {
				edges = readShortArray(input, input.readInt(true));
				width = input.readFloat();
				height = input.readFloat();
			}

			MeshAttachment mesh = attachmentLoader.newMeshAttachment(skin, placeholder, name, path, sequence);
			if (mesh == null) yield null;
			mesh.setPath(path);
			Color.rgba8888ToColor(mesh.getColor(), color);
			mesh.setHullLength(hullLength << 1);
			mesh.setBones(vertices.bones);
			mesh.setVertices(vertices.vertices);
			mesh.setWorldVerticesLength(vertices.length);
			mesh.setWeightedVertexCount(vertices.weighted);
			mesh.setRegionUVs(uvs);
			mesh.setTriangles(triangles);
			if (timelineSlots != null) mesh.setTimelineSlots(timelineSlots);
			if (nonessential) {
				mesh.setEdges(edges);
				mesh.setWidth(width * scale);
				mesh.setHeight(height * scale);
			}
			mesh.updateSequence();
			yield mesh;
		}
		case linkedmesh -> {
			String path = (flags & 16) != 0 ? input.readStringRef() : name;
			int color = (flags & 32) != 0 ? input.readInt() : 0xffffffff;
			Sequence sequence = readSequence(input, (flags & 64) != 0);
			boolean inheritTimelines = (flags & 128) != 0;
			int sourceIndex = input.readInt(true);
			int skinIndex = input.readInt(true);
			String source = input.readStringRef();

			float width = 0, height = 0;
			if (nonessential) {
				width = input.readFloat();
				height = input.readFloat();
			}

			MeshAttachment mesh = attachmentLoader.newMeshAttachment(skin, placeholder, name, path, sequence);
			if (mesh == null) yield null;
			mesh.setPath(path);
			Color.rgba8888ToColor(mesh.getColor(), color);
			if (nonessential) {
				mesh.setWidth(width * scale);
				mesh.setHeight(height * scale);
			}
			linkedMeshes.add(new LinkedMesh(mesh, skinIndex, sourceIndex, source, inheritTimelines));
			yield mesh;
		}
		case path -> {
			boolean closed = (flags & 16) != 0;
			boolean constantSpeed = (flags & 32) != 0;
			Vertices vertices = readVertices(input, (flags & 64) != 0);
			float[] lengths = readFloatArray(input, vertices.length / 6, scale);
			int color = nonessential ? input.readInt() : 0;

			PathAttachment path = attachmentLoader.newPathAttachment(skin, placeholder, name);
			if (path == null) yield null;
			path.setClosed(closed);
			path.setConstantSpeed(constantSpeed);
			path.setWorldVerticesLength(vertices.length);
			path.setVertices(vertices.vertices);
			path.setBones(vertices.bones);
			path.setWeightedVertexCount(vertices.weighted);
			path.setLengths(lengths);
			if (nonessential) Color.rgba8888ToColor(path.getColor(), color);
			yield path;
		}
		case point -> {
			if ((flags & 16) != 0) { // Scissor, out of type bits.
				int endSlotIndex = input.readInt(true);
				float x = input.readFloat();
				float y = input.readFloat();
				float width = input.readFloat();
				float height = input.readFloat();
				int color = nonessential ? input.readInt() : 0;

				ScissorAttachment scissor = attachmentLoader.newScissorAttachment(skin, placeholder, name);
				if (scissor == null) yield null;
				scissor.setEndSlot(skeletonData.slots.items[endSlotIndex]);
				scissor.setX(x * scale);
				scissor.setY(y * scale);
				scissor.setWidth(width * scale);
				scissor.setHeight(height * scale);
				if (nonessential) Color.rgba8888ToColor(scissor.getColor(), color);
				yield scissor;
			}
			float rotation = input.readFloat();
			float x = input.readFloat();
			float y = input.readFloat();
			int color = nonessential ? input.readInt() : 0;

			PointAttachment point = attachmentLoader.newPointAttachment(skin, placeholder, name);
			if (point == null) yield null;
			point.setX(x * scale);
			point.setY(y * scale);
			point.setRotation(rotation);
			if (nonessential) Color.rgba8888ToColor(point.getColor(), color);
			yield point;
		}
		case shape -> {
			int color = (flags & 16) != 0 ? input.readInt() : 0xffffffff;
			if ((flags & 128) != 0) { // Linked.
				boolean inheritTimelines = (flags & 64) != 0;
				int sourceIndex = input.readInt(true);
				int skinIndex = input.readInt(true);
				String source = input.readStringRef();
				int styleCount = input.readInt(true);
				var styles = new Array<Style>(true, styleCount, Style[]::new);
				for (int i = 0; i < styleCount; i++)
					styles.add(readStyle(input));
				int[] rigidContours = readContours(input);

				ShapeAttachment shape = attachmentLoader.newShapeAttachment(skin, placeholder, name, styles);
				if (shape == null) yield null;
				Color.rgba8888ToColor(shape.getColor(), color);
				shape.setRigidContours(rigidContours);
				linkedShapes.add(new LinkedShape(shape, skinIndex, sourceIndex, source, inheritTimelines));
				shape.updateStyleBlock();
				yield shape;
			}

			var contours = new int[input.readInt(true)];
			for (int i = 0, n = contours.length; i < n; i++)
				contours[i] = input.readInt(true);
			int controlLength = input.readInt(true);
			Vertices vertices = readVertices(input, (flags & 64) != 0);

			int slotCount = input.readInt(true);
			int[] timelineSlots = null;
			if (slotCount > 0) {
				timelineSlots = new int[slotCount];
				for (int i = 0; i < slotCount; i++)
					timelineSlots[i] = input.readInt(true);
			}

			int styleCount = input.readInt(true);
			var styles = new Array<Style>(true, styleCount, Style[]::new);
			for (int i = 0; i < styleCount; i++)
				styles.add(readStyle(input));
			int[] rigidContours = readContours(input), splitContours = readContours(input);

			int[] cubicContours = null;
			float[] splits = null;
			Vertices cubics = null;
			if (nonessential) {
				cubicContours = new int[input.readInt(true)];
				for (int i = 0, n = cubicContours.length; i < n; i++)
					cubicContours[i] = input.readInt(true);
				splits = readFloatArray(input, input.readInt(true), 1);
				cubics = readVertices(input, (flags & 64) != 0);
			}

			ShapeAttachment shape = attachmentLoader.newShapeAttachment(skin, placeholder, name, styles);
			if (shape == null) yield null;
			Color.rgba8888ToColor(shape.getColor(), color);
			shape.setContours(contours);
			shape.setRigidContours(rigidContours);
			shape.setSplitContours(splitContours);
			shape.setControlLength(controlLength);
			shape.setBones(vertices.bones);
			shape.setVertices(vertices.vertices);
			shape.setWorldVerticesLength(vertices.length);
			shape.setWeightedVertexCount(vertices.weighted);
			if (timelineSlots != null) shape.setTimelineSlots(timelineSlots);
			if (nonessential) {
				shape.setCubicContours(cubicContours);
				shape.setSplits(splits);
				shape.setCubicBones(cubics.bones);
				shape.setCubicVertices(cubics.vertices);
				shape.setCubicWeightedVertexCount(cubics.weighted);
			}
			shape.updateStyleBlock();
			shape.modified();
			yield shape;
		}
		case clipping -> {
			int endSlotIndex = input.readInt(true);
			Vertices vertices = readVertices(input, (flags & 16) != 0);
			int color = nonessential ? input.readInt() : 0;

			ClippingAttachment clip = attachmentLoader.newClippingAttachment(skin, placeholder, name);
			if (clip == null) yield null;
			clip.setEndSlot(skeletonData.slots.items[endSlotIndex]);
			clip.setConvex((flags & 32) != 0);
			clip.setInverse((flags & 64) != 0);
			clip.setWorldVerticesLength(vertices.length);
			clip.setVertices(vertices.vertices);
			clip.setBones(vertices.bones);
			clip.setWeightedVertexCount(vertices.weighted);
			if (nonessential) Color.rgba8888ToColor(clip.getColor(), color);
			yield clip;
		}
		default -> null;
		};

		int n = input.readInt(true);
		if (n != 0) {
			n--;
			if (attachment != null) {
				var groups = new GroupData[n];
				for (int i = 0; i < n; i++)
					groups[i] = skeletonData.groups.items[input.readInt(true)];
				attachment.setGroups(new Array(groups));
			} else {
				for (int i = 0; i < n; i++)
					input.readInt(true);
			}
		}
		return attachment;
	}

	private Style readStyle (SkeletonInput input) throws IOException {
		float scale = this.scale;
		int flags = input.readInt(true);
		Style style = (flags & 1) != 0 ? new Stroke() : new Fill();
		style.setName(input.readStringRef());
		style.setVisible((flags & 2) != 0);
		style.setLocal((flags & 1 << 9) == 0);
		if ((flags & 4) != 0) Color.rgba8888ToColor(style.getColor(), input.readInt());
		if ((flags & 8) != 0) {
			var paint = new Paint();
			int paintFlags = input.readByte();
			paint.setType(PaintType.values[paintFlags & 0b111]);
			paint.setTile(Tile.values[(paintFlags >> 3) & 0b11]);
			if ((paintFlags & 32) != 0) paint.setOffset(input.readFloat());
			paint.setStops(readFloatArray(input, input.readInt(true) * 5, 1));
			paint.setAnchor(input.readInt(true));
			style.setGradient(paint);
		}
		if ((flags & 16) != 0) {
			var paint = new Paint();
			paint.setType(PaintType.texture);
			int paintFlags = input.readByte();
			paint.setTileX(Tile.values[paintFlags & 0b11]);
			paint.setTileY(Tile.values[(paintFlags >> 2) & 0b11]);
			if ((paintFlags & 32) != 0) paint.setOffsetX(input.readFloat());
			if ((paintFlags & 64) != 0) paint.setOffsetY(input.readFloat());
			paint.setAnchor(input.readInt(true));
			paint.setPath(input.readStringRef());
			paint.setSequence(readSequence(input, (paintFlags & 16) != 0));
			style.setTexture(paint);
		}
		if ((flags & 1 << 12) != 0) {
			var trim = new Trim();
			if ((flags & 1 << 19) != 0) trim.setStart(input.readFloat());
			if ((flags & 1 << 20) != 0) trim.setEnd(input.readFloat());
			if ((flags & 1 << 21) != 0) trim.setOffset(input.readFloat());
			trim.setSequential((flags & 1 << 17) != 0);
			style.setTrim(trim);
		}
		if ((flags & 32) != 0) {
			var feather = new Feather();
			feather.setStrength(input.readFloat() * scale);
			feather.setInner((flags & 1 << 11) != 0);
			feather.setAnchor(input.readInt(true));
			style.setFeather(feather);
		}
		if (style instanceof Stroke stroke) {
			stroke.setWidth(input.readFloat() * scale);
			if ((flags & 1 << 18) != 0) stroke.setMiterLimit(input.readFloat());
			int strokeFlags = input.readByte();
			stroke.setJoin(Join.values[strokeFlags & 0b111]);
			stroke.setCap(Cap.values[(strokeFlags >> 3) & 0b111]);
			stroke.setAlign(Align.values[(strokeFlags >> 6) & 0b11]);
			if ((flags & 1 << 13) != 0) {
				var dash = new Stroke.Dash();
				dash.setPattern(readFloatArray(input, input.readInt(true), scale));
				if ((flags & 1 << 22) != 0) dash.setPhase(input.readFloat() * scale);
				dash.setFit((flags & 1 << 16) != 0);
				stroke.setDash(dash);
			}
			if ((flags & 1 << 14) != 0) {
				var taper = new Stroke.Taper();
				boolean relative = (flags & 1 << 15) != 0;
				float lengthScale = relative ? 1 : scale;
				taper.setRelative(relative);
				taper.setStartLength(input.readFloat() * lengthScale);
				taper.setEndLength(input.readFloat() * lengthScale);
				taper.setStartWidth(input.readFloat());
				taper.setEndWidth(input.readFloat());
				taper.setStartEase(input.readFloat());
				taper.setEndEase(input.readFloat());
				stroke.setTaper(taper);
			}
		}
		style.setRotated((flags & 128) != 0);
		if ((flags & 64) != 0) {
			var contours = new int[input.readInt(true)];
			for (int i = 0, n = contours.length; i < n; i++)
				contours[i] = input.readInt(true);
			style.setContours(contours);
		}
		if ((flags & 1 << 8) != 0) style.setBone(input.readInt(true));
		if ((flags & 1 << 10) != 0) style.setBlend(BlendMode.values[input.readInt(true)]);
		return style;
	}

	/** Reads a list of contour indices, null when empty. */
	private @Null int[] readContours (SkeletonInput input) throws IOException {
		int n = input.readInt(true);
		if (n == 0) return null;
		var contours = new int[n];
		for (int i = 0; i < n; i++)
			contours[i] = input.readInt(true);
		return contours;
	}

	private Sequence readSequence (SkeletonInput input, boolean hasPathSuffix) throws IOException {
		if (!hasPathSuffix) return new Sequence(1, false);
		var sequence = new Sequence(input.readInt(true), true);
		sequence.setStart(input.readInt(true));
		sequence.setDigits(input.readInt(true));
		sequence.setSetupIndex(input.readInt(true));
		return sequence;
	}

	private Vertices readVertices (SkeletonInput input, boolean hasWeights) throws IOException {
		float scale = this.scale;
		int vertexCount = input.readInt(true);
		var vertices = new Vertices();
		vertices.length = vertexCount << 1;
		if (!hasWeights) {
			vertices.vertices = readFloatArray(input, vertices.length, scale);
			return vertices;
		}
		int weighted = vertexCount - input.readInt(true);
		vertices.weighted = weighted << 1;
		int unweighted = (vertexCount - weighted) << 1, n = input.readInt(true);
		var bones = new int[n];
		var weights = new float[unweighted + (n - weighted) * 3];
		for (int i = 0; i < unweighted; i++)
			weights[i] = input.readFloat() * scale;
		for (int b = 0, w = unweighted; b < n;) {
			int boneCount = input.readInt(true);
			bones[b++] = boneCount;
			for (int ii = 0; ii < boneCount; ii++, w += 3) {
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

	private float[] readFloatArray (SkeletonInput input, int n, float scale) throws IOException {
		var array = new float[n];
		if (scale == 1) {
			for (int i = 0; i < n; i++)
				array[i] = input.readFloat();
		} else {
			for (int i = 0; i < n; i++)
				array[i] = input.readFloat() * scale;
		}
		return array;
	}

	private short[] readShortArray (SkeletonInput input, int n) throws IOException {
		var array = new short[n];
		for (int i = 0; i < n; i++)
			array[i] = (short)input.readInt(true);
		return array;
	}

	private Animation readAnimation (SkeletonInput input, String name, SkeletonData skeletonData, boolean nonessential)
		throws IOException {
		var timelines = new Array<Timeline>(true, input.readInt(true), Timeline[]::new);
		float scale = this.scale;

		// Slot timelines.
		for (int i = 0, n = input.readInt(true); i < n; i++) {
			int slotIndex = input.readInt(true);
			for (int ii = 0, nn = input.readInt(true); ii < nn; ii++) {
				int timelineType = input.readByte(), frameCount = input.readInt(true);
				switch (timelineType) {
				case SLOT_ATTACHMENT -> {
					var timeline = new AttachmentTimeline(frameCount, slotIndex);
					for (int frame = 0; frame < frameCount; frame++)
						timeline.setFrame(frame, input.readFloat(), input.readStringRef());
					timelines.add(timeline);
				}
				case SLOT_RGBA -> //
					readColorTimeline(input, timelines, new SlotRGBATimeline(frameCount, input.readInt(true), slotIndex), 4);
				case SLOT_RGB -> //
					readColorTimeline(input, timelines, new SlotRGBTimeline(frameCount, input.readInt(true), slotIndex), 3);
				case SLOT_RGBA2 -> //
					readColorTimeline(input, timelines, new SlotRGBA2Timeline(frameCount, input.readInt(true), slotIndex), 7);
				case SLOT_RGB2 -> //
					readColorTimeline(input, timelines, new SlotRGB2Timeline(frameCount, input.readInt(true), slotIndex), 6);
				case SLOT_ALPHA -> //
					readColorTimeline(input, timelines, new SlotAlphaTimeline(frameCount, input.readInt(true), slotIndex), 1);
				case SLOT_BLEND -> //
					readBlendTimeline(input, timelines, new SlotBlendTimeline(frameCount, input.readInt(true), slotIndex));
				}
			}
		}

		// Group timelines.
		for (int i = 0, n = input.readInt(true); i < n; i++) {
			int groupIndex = input.readInt(true);
			for (int ii = 0, nn = input.readInt(true); ii < nn; ii++) {
				int timelineType = input.readByte(), frameCount = input.readInt(true);
				switch (timelineType) {
				case GROUP_RGBA -> //
					readColorTimeline(input, timelines, new GroupRGBATimeline(frameCount, input.readInt(true), groupIndex), 4);
				case GROUP_RGB -> //
					readColorTimeline(input, timelines, new GroupRGBTimeline(frameCount, input.readInt(true), groupIndex), 3);
				case GROUP_RGBA2 -> //
					readColorTimeline(input, timelines, new GroupRGBA2Timeline(frameCount, input.readInt(true), groupIndex), 7);
				case GROUP_RGB2 -> //
					readColorTimeline(input, timelines, new GroupRGB2Timeline(frameCount, input.readInt(true), groupIndex), 6);
				case GROUP_ALPHA -> //
					readColorTimeline(input, timelines, new GroupAlphaTimeline(frameCount, input.readInt(true), groupIndex), 1);
				case GROUP_CLIP -> //
					readTimeline(input, timelines, new GroupClipTimeline(frameCount, input.readInt(true), groupIndex), 2, 1);
				case GROUP_BLEND -> //
					readBlendTimeline(input, timelines, new GroupBlendTimeline(frameCount, input.readInt(true), groupIndex));
				}
			}
		}

		// Bone timelines.
		for (int i = 0, boneCount = input.readInt(true); i < boneCount; i++) {
			int boneIndex = input.readInt(true);
			for (int ii = 0, nn = input.readInt(true); ii < nn; ii++) {
				int type = input.readByte(), frameCount = input.readInt(true);
				if (type == BONE_INHERIT) {
					var timeline = new InheritTimeline(frameCount, boneIndex);
					for (int frame = 0; frame < frameCount; frame++)
						timeline.setFrame(frame, input.readFloat(), Inherit.values[input.readByte()]);
					timelines.add(timeline);
					continue;
				}
				int bezierCount = input.readInt(true);
				switch (type) {
				case BONE_ROTATE -> readTimeline(input, timelines, new RotateTimeline(frameCount, bezierCount, boneIndex), 1, 1);
				case BONE_TRANSLATE -> //
					readTimeline(input, timelines, new TranslateTimeline(frameCount, bezierCount, boneIndex), 2, scale);
				case BONE_TRANSLATEX -> //
					readTimeline(input, timelines, new TranslateXTimeline(frameCount, bezierCount, boneIndex), 1, scale);
				case BONE_TRANSLATEY -> //
					readTimeline(input, timelines, new TranslateYTimeline(frameCount, bezierCount, boneIndex), 1, scale);
				case BONE_SCALE -> readTimeline(input, timelines, new ScaleTimeline(frameCount, bezierCount, boneIndex), 2, 1);
				case BONE_SCALEX -> readTimeline(input, timelines, new ScaleXTimeline(frameCount, bezierCount, boneIndex), 1, 1);
				case BONE_SCALEY -> readTimeline(input, timelines, new ScaleYTimeline(frameCount, bezierCount, boneIndex), 1, 1);
				case BONE_SHEAR -> readTimeline(input, timelines, new ShearTimeline(frameCount, bezierCount, boneIndex), 2, 1);
				case BONE_SHEARX -> readTimeline(input, timelines, new ShearXTimeline(frameCount, bezierCount, boneIndex), 1, 1);
				case BONE_SHEARY -> readTimeline(input, timelines, new ShearYTimeline(frameCount, bezierCount, boneIndex), 1, 1);
				}
			}
		}

		// IK constraint timelines.
		for (int i = 0, n = input.readInt(true); i < n; i++) {
			int index = input.readInt(true), frameCount = input.readInt(true), frameLast = frameCount - 1;
			var timeline = new IkConstraintTimeline(frameCount, input.readInt(true), index);
			int flags = input.read();
			float time = input.readFloat(), mix = (flags & 1) != 0 ? ((flags & 2) != 0 ? input.readFloat() : 1) : 0;
			float softness = (flags & 4) != 0 ? input.readFloat() * scale : 0;
			for (int frame = 0, bezier = 0;; frame++) {
				timeline.setFrame(frame, time, mix, softness, (flags & 8) != 0 ? 1 : -1, (flags & 16) != 0, (flags & 32) != 0);
				if (frame == frameLast) break;
				flags = input.read();
				float time2 = input.readFloat(), mix2 = (flags & 1) != 0 ? ((flags & 2) != 0 ? input.readFloat() : 1) : 0;
				float softness2 = (flags & 4) != 0 ? input.readFloat() * scale : 0;
				if ((flags & 64) != 0)
					timeline.setStepped(frame);
				else if ((flags & 128) != 0) {
					setBezier(input, timeline, bezier++, frame, 0, time, time2, mix, mix2, 1);
					setBezier(input, timeline, bezier++, frame, 1, time, time2, softness, softness2, scale);
				}
				time = time2;
				mix = mix2;
				softness = softness2;
			}
			timelines.add(timeline);
		}

		// Transform constraint timelines.
		for (int i = 0, n = input.readInt(true); i < n; i++) {
			int index = input.readInt(true), frameCount = input.readInt(true);
			readTimeline(input, timelines, new TransformConstraintTimeline(frameCount, input.readInt(true), index), 8, 1,
				((TransformConstraintData)skeletonData.constraints.items[index]).mapped());
		}

		// Path constraint timelines.
		for (int i = 0, n = input.readInt(true); i < n; i++) {
			int index = input.readInt(true);
			var data = (PathConstraintData)skeletonData.constraints.items[index];
			for (int ii = 0, nn = input.readInt(true); ii < nn; ii++) {
				int type = input.readByte(), frameCount = input.readInt(true), bezierCount = input.readInt(true);
				switch (type) {
				case PATH_POSITION -> {
					readTimeline(input, timelines, new PathConstraintPositionTimeline(frameCount, bezierCount, index), 1,
						data.positionMode == PositionMode.fixed ? scale : 1);
				}
				case PATH_SPACING -> {
					readTimeline(input, timelines, new PathConstraintSpacingTimeline(frameCount, bezierCount, index), 1,
						data.spacingMode == SpacingMode.length || data.spacingMode == SpacingMode.fixed ? scale : 1);
				}
				case PATH_MIX -> readTimeline(input, timelines, new PathConstraintMixTimeline(frameCount, bezierCount, index), 3, 1);
				}
			}
		}

		// Physics timelines.
		for (int i = 0, n = input.readInt(true); i < n; i++) {
			int index = input.readInt(true) - 1;
			for (int ii = 0, nn = input.readInt(true); ii < nn; ii++) {
				int type = input.readByte(), frameCount = input.readInt(true);
				if (type == PHYSICS_RESET) {
					var timeline = new PhysicsConstraintResetTimeline(frameCount, index);
					for (int frame = 0; frame < frameCount; frame++)
						timeline.setFrame(frame, input.readFloat());
					timelines.add(timeline);
					continue;
				}
				int bezierCount = input.readInt(true);
				readTimeline(input, timelines, switch (type) {
				case PHYSICS_INERTIA -> new PhysicsConstraintInertiaTimeline(frameCount, bezierCount, index);
				case PHYSICS_STRENGTH -> new PhysicsConstraintStrengthTimeline(frameCount, bezierCount, index);
				case PHYSICS_DAMPING -> new PhysicsConstraintDampingTimeline(frameCount, bezierCount, index);
				case PHYSICS_MASS -> new PhysicsConstraintMassTimeline(frameCount, bezierCount, index);
				case PHYSICS_WIND -> new PhysicsConstraintWindTimeline(frameCount, bezierCount, index);
				case PHYSICS_GRAVITY -> new PhysicsConstraintGravityTimeline(frameCount, bezierCount, index);
				case PHYSICS_MIX -> new PhysicsConstraintMixTimeline(frameCount, bezierCount, index);
				default -> throw new SerializationException();
				}, 1, 1);
			}
		}

		// Slider timelines.
		for (int i = 0, n = input.readInt(true); i < n; i++) {
			int index = input.readInt(true);
			for (int ii = 0, nn = input.readInt(true); ii < nn; ii++) {
				int type = input.readByte(), frameCount = input.readInt(true), bezierCount = input.readInt(true);
				readTimeline(input, timelines, switch (type) {
				case SLIDER_TIME -> new SliderTimeline(frameCount, bezierCount, index);
				case SLIDER_MIX -> new SliderMixTimeline(frameCount, bezierCount, index);
				default -> throw new SerializationException();
				}, 1, 1);
			}
		}

		// Range constraint timelines.
		for (int i = 0, n = input.readInt(true); i < n; i++) {
			int index = input.readInt(true);
			var data = (RangeConstraintData)skeletonData.constraints.items[index];
			for (int ii = 0, nn = input.readInt(true); ii < nn; ii++) {
				int type = input.readByte(), frameCount = input.readInt(true), bezierCount = input.readInt(true);
				switch (type) {
				case RANGE_MIX -> //
					readTimeline(input, timelines, new RangeConstraintMixTimeline(frameCount, bezierCount, index), 1, 1);
				case RANGE_LIMITS -> {
					int propertyCount = data.properties.size;
					var scales = new float[1 + (propertyCount << 1)];
					scales[0] = 1;
					RangeProperty[] properties = data.properties.items;
					for (int iii = 0, v = 1; iii < propertyCount; iii++, v += 2)
						scales[v] = scales[v + 1] = rangeScale(properties[iii]);
					readTimeline(input, timelines, new RangeConstraintTimeline(frameCount, bezierCount, index, propertyCount), scales);
				}
				default -> throw new SerializationException();
				}
			}
		}

		// Attachment timelines.
		for (int i = 0, n = input.readInt(true); i < n; i++) {
			Skin skin = skeletonData.skins.items[input.readInt(true)];
			for (int ii = 0, nn = input.readInt(true); ii < nn; ii++) {
				int slotIndex = input.readInt(true);
				for (int iii = 0, nnn = input.readInt(true); iii < nnn; iii++) {
					String attachmentName = input.readStringRef();
					Attachment attachment = skin.getAttachment(slotIndex, attachmentName);
					int timelineType = input.readByte(), frameCount = input.readInt(true), frameLast = frameCount - 1;
					if (attachment == null) { // Declined by the attachment loader.
						skipAttachmentTimeline(input, timelineType, frameCount);
						continue;
					}
					switch (timelineType) {
					case ATTACHMENT_DEFORM -> {
						var vertexAttachment = (VertexAttachment)attachment;
						float[] vertices = vertexAttachment.getVertices();
						int deformLength = vertexAttachment.getDeformLength();
						int split = vertexAttachment.getUnweightedVertexCount();
						boolean unweighted = split == deformLength;

						var timeline = new DeformTimeline(frameCount, input.readInt(true), slotIndex, vertexAttachment);

						float time = input.readFloat();
						for (int frame = 0, bezier = 0;; frame++) {
							float[] deform;
							int end = input.readInt(true);
							if (end == 0) {
								if (unweighted)
									deform = vertices;
								else {
									deform = new float[deformLength];
									System.arraycopy(vertices, 0, deform, 0, split);
								}
							} else {
								deform = new float[deformLength];
								int start = input.readInt(true);
								end += start;
								if (scale == 1) {
									for (int v = start; v < end; v++)
										deform[v] = input.readFloat();
								} else {
									for (int v = start; v < end; v++)
										deform[v] = input.readFloat() * scale;
								}
								for (int v = 0; v < split; v++)
									deform[v] += vertices[v];
							}
							timeline.setFrame(frame, time, deform);
							if (frame == frameLast) break;
							float time2 = input.readFloat();
							switch (input.readByte()) {
							case CURVE_STEPPED -> timeline.setStepped(frame);
							case CURVE_BEZIER -> setBezier(input, timeline, bezier++, frame, 0, time, time2, 0, 1, 1);
							}
							time = time2;
						}
						timelines.add(timeline);
					}
					case ATTACHMENT_SCISSOR -> readTimeline(input, timelines,
						new ScissorTimeline(frameCount, input.readInt(true), slotIndex, (ScissorAttachment)attachment), 2, scale);
					case ATTACHMENT_SEQUENCE -> {
						var timeline = new SequenceTimeline(frameCount, slotIndex, attachment);
						for (int frame = 0; frame < frameCount; frame++) {
							float time = input.readFloat();
							int modeAndIndex = input.readInt();
							timeline.setFrame(frame, time, SequenceMode.values[modeAndIndex & 0xf], modeAndIndex >> 4,
								input.readFloat());
						}
						timelines.add(timeline);
					}
					case ATTACHMENT_STYLE -> {
						var shape = (ShapeAttachment)attachment;
						int styleFlags = input.readByte();
						int blockIndex = input.readInt(true);
						float valueScale = (styleFlags & STYLE_SCALED) != 0 ? scale : 1;
						switch (styleFlags & 7) {
						case STYLE_VALUE -> readTimeline(input, timelines,
							new StyleTimeline1(frameCount, input.readInt(true), slotIndex, shape, blockIndex), 1, valueScale);
						case STYLE_COLOR -> readColorTimeline(input, timelines,
							new StyleColorTimeline(frameCount, input.readInt(true), slotIndex, shape, blockIndex), 4);
						case STYLE_BOOL -> {
							var timeline = new StyleBoolTimeline(frameCount, slotIndex, shape, blockIndex);
							for (int frame = 0; frame < frameCount; frame++)
								timeline.setFrame(frame, input.readFloat(), input.readBoolean());
							timelines.add(timeline);
						}
						case STYLE_ARRAY -> {
							int count = input.readInt(true), scaled = (styleFlags & STYLE_SCALED) != 0 ? input.readInt(true) : 0;
							var timeline = new StyleArrayTimeline(frameCount, input.readInt(true), slotIndex, shape, blockIndex, count);
							float time = input.readFloat();
							for (int frame = 0, bezier = 0;; frame++) {
								float[] values = readFloatArray(input, count, 1);
								for (int v = 0; v < scaled; v++)
									values[v] *= scale;
								timeline.setFrame(frame, time, values);
								if (frame == frameLast) break;
								float time2 = input.readFloat();
								switch (input.readByte()) {
								case CURVE_STEPPED -> timeline.setStepped(frame);
								case CURVE_BEZIER -> setBezier(input, timeline, bezier++, frame, 0, time, time2, 0, 1, 1);
								}
								time = time2;
							}
							timelines.add(timeline);
						}
						case STYLE_SEQUENCE -> {
							var timeline = new StyleSequenceTimeline(frameCount, slotIndex, shape, blockIndex);
							for (int frame = 0; frame < frameCount; frame++) {
								float time = input.readFloat();
								int modeAndIndex = input.readInt();
								timeline.setFrame(frame, time, SequenceMode.values[modeAndIndex & 0xf], modeAndIndex >> 4,
									input.readFloat());
							}
							timelines.add(timeline);
						}
						}
					}
					}
				}
			}
		}

		// Draw order timeline.
		int slotCount = skeletonData.slots.size;
		int drawOrderCount = input.readInt(true);
		if (drawOrderCount > 0) {
			var timeline = new DrawOrderTimeline(drawOrderCount);
			for (int i = 0; i < drawOrderCount; i++)
				timeline.setFrame(i, input.readFloat(), readDrawOrder(input, slotCount));
			timelines.add(timeline);
		}

		// Draw order folder timelines.
		int folderCount = input.readInt(true);
		for (int i = 0; i < folderCount; i++) {
			int folderSlotCount = input.readInt(true);
			var folderSlots = new int[folderSlotCount];
			for (int ii = 0; ii < folderSlotCount; ii++)
				folderSlots[ii] = input.readInt(true);
			int keyCount = input.readInt(true);
			var timeline = new DrawOrderFolderTimeline(keyCount, folderSlots, slotCount);
			for (int ii = 0; ii < keyCount; ii++)
				timeline.setFrame(ii, input.readFloat(), readDrawOrder(input, folderSlotCount));
			timelines.add(timeline);
		}

		// Event timeline.
		int eventCount = input.readInt(true);
		if (eventCount > 0) {
			var timeline = new EventTimeline(eventCount);
			for (int i = 0; i < eventCount; i++) {
				float time = input.readFloat();
				EventData eventData = skeletonData.events.items[input.readInt(true)];
				var event = new Event(time, eventData);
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
			timelines.add(timeline);
		}

		float duration = 0;
		Timeline[] items = timelines.items;
		for (int i = 0, n = timelines.size; i < n; i++)
			duration = Math.max(duration, items[i].getDuration());

		Animation animation = new Animation(name);
		animation.setTimelines(timelines);
		animation.setDuration(duration);
		if (nonessential) Color.rgba8888ToColor(animation.color, input.readInt());
		return animation;
	}

	private void skipAttachmentTimeline (SkeletonInput input, int timelineType, int frameCount) throws IOException {
		switch (timelineType) {
		case ATTACHMENT_DEFORM -> {
			input.readInt(true);
			input.readFloat();
			for (int frame = 0;; frame++) {
				int end = input.readInt(true);
				if (end != 0) {
					input.readInt(true);
					skip(input, end << 2);
				}
				if (frame == frameCount - 1) break;
				input.readFloat();
				if (input.readByte() == CURVE_BEZIER) skip(input, 16);
			}
		}
		case ATTACHMENT_SEQUENCE -> skip(input, frameCount * 12);
		case ATTACHMENT_SCISSOR -> skipCurves(input, frameCount, 8, 32);
		case ATTACHMENT_STYLE -> {
			int styleFlags = input.readByte();
			input.readInt(true);
			switch (styleFlags & 7) {
			case STYLE_VALUE -> skipCurves(input, frameCount, 4, 16);
			case STYLE_COLOR -> skipCurves(input, frameCount, 4, 64);
			case STYLE_BOOL -> skip(input, frameCount * 5);
			case STYLE_ARRAY -> {
				int count = input.readInt(true);
				if ((styleFlags & STYLE_SCALED) != 0) input.readInt(true);
				input.readInt(true);
				input.readFloat();
				for (int frame = 0;; frame++) {
					skip(input, count << 2);
					if (frame == frameCount - 1) break;
					input.readFloat();
					if (input.readByte() == CURVE_BEZIER) skip(input, 16);
				}
			}
			case STYLE_SEQUENCE -> skip(input, frameCount * 12);
			}
		}
		}
	}

	/** Skips what {@link #readTimeline} and {@link #readColorTimeline} read, after a bezier count. */
	private void skipCurves (SkeletonInput input, int frameCount, int valueBytes, int bezierBytes) throws IOException {
		input.readInt(true);
		skip(input, 4 + valueBytes);
		for (int frame = 1; frame < frameCount; frame++) {
			skip(input, 4 + valueBytes);
			if (input.readByte() == CURVE_BEZIER) skip(input, bezierBytes);
		}
	}

	static private void skip (SkeletonInput input, int bytes) throws IOException {
		for (; bytes > 0; bytes--)
			input.read();
	}

	private void readColorTimeline (SkeletonInput input, Array<Timeline> timelines, CurveTimeline timeline, int n)
		throws IOException {
		float[] frames = timeline.frames;
		int entries = n + 1;
		frames[0] = input.readFloat();
		for (int i = 1; i <= n; i++)
			frames[i] = input.read() / 255f;
		for (int frame = 0, f = 0, bezier = 0, frameLast = timeline.getFrameCount() - 1; frame < frameLast; frame++, f += entries) {
			int nf = f + entries;
			frames[nf] = input.readFloat();
			for (int i = 1; i <= n; i++)
				frames[nf + i] = input.read() / 255f;
			switch (input.readByte()) {
			case CURVE_STEPPED -> timeline.setStepped(frame);
			case CURVE_BEZIER -> {
				float time = frames[f], time2 = frames[nf];
				for (int i = 1; i <= n; i++)
					setBezier(input, timeline, bezier++, frame, i - 1, time, time2, frames[f + i], frames[nf + i], 1);
			}
			}
		}
		timelines.add(timeline);
	}

	private void readBlend (SkeletonInput input, BlendPose pose, int blend) throws IOException {
		pose.blendMode = BlendMode.values[blend & 31];
		pose.blendSpill = (blend & 64) != 0;
		if ((blend & 128) != 0) pose.setBlendFallback(BlendMode.values[input.readByte()]);
		if (pose.blendMode.hasAmount()) pose.blendAmount = input.readFloat();
	}

	private void readBlendTimeline (SkeletonInput input, Array<Timeline> timelines, BlendTimeline timeline) throws IOException {
		float time = input.readFloat(), amount = input.readFloat();
		for (int frame = 0, bezier = 0, frameLast = timeline.getFrameCount() - 1;; frame++) {
			int blend = input.readByte();
			BlendMode fallback = (blend & 128) != 0 ? BlendMode.values[input.readByte()] : BlendMode.normal;
			timeline.setFrame(frame, time, BlendMode.values[blend & 31], fallback, (blend & 64) != 0, amount);
			if (frame == frameLast) break;
			float time2 = input.readFloat(), amount2 = input.readFloat();
			switch (input.readByte()) {
			case CURVE_STEPPED -> timeline.setStepped(frame);
			case CURVE_BEZIER -> setBezier(input, timeline, bezier++, frame, 0, time, time2, amount, amount2, 1);
			}
			time = time2;
			amount = amount2;
		}
		timelines.add(timeline);
	}

	private void readTimeline (SkeletonInput input, Array<Timeline> timelines, CurveTimeline timeline, int n, float scale)
		throws IOException {
		readTimeline(input, timelines, timeline, n, scale, -1);
	}

	/** @param mapped A bit for each value that is read. Other values are 0 and have no curve. */
	private void readTimeline (SkeletonInput input, Array<Timeline> timelines, CurveTimeline timeline, int n, float scale,
		int mapped) throws IOException {
		float[] frames = timeline.frames;
		int entries = n + 1;
		frames[0] = input.readFloat();
		for (int i = 1; i <= n; i++)
			if ((mapped & 1 << i - 1) != 0) frames[i] = input.readFloat() * scale;
		for (int frame = 0, f = 0, bezier = 0, frameLast = timeline.getFrameCount() - 1; frame < frameLast; frame++, f += entries) {
			int nf = f + entries;
			frames[nf] = input.readFloat();
			for (int i = 1; i <= n; i++)
				if ((mapped & 1 << i - 1) != 0) frames[nf + i] = input.readFloat() * scale;
			switch (input.readByte()) {
			case CURVE_STEPPED -> timeline.setStepped(frame);
			case CURVE_BEZIER -> {
				float time = frames[f], time2 = frames[nf];
				for (int i = 1; i <= n; i++) {
					if ((mapped & 1 << i - 1) != 0)
						setBezier(input, timeline, bezier++, frame, i - 1, time, time2, frames[f + i], frames[nf + i], scale);
					else
						timeline.setBezier(bezier++, frame, i - 1, time, 0, time, 0, time2, 0, time2, 0);
				}
			}
			}
		}
		timelines.add(timeline);
	}

	/** Reads a timeline with a scale for each value. */
	private void readTimeline (SkeletonInput input, Array<Timeline> timelines, CurveTimeline timeline, float[] scales)
		throws IOException {
		float[] frames = timeline.frames;
		int n = scales.length, entries = n + 1;
		frames[0] = input.readFloat();
		for (int i = 1; i <= n; i++)
			frames[i] = input.readFloat() * scales[i - 1];
		for (int frame = 0, f = 0, bezier = 0, frameLast = timeline.getFrameCount() - 1; frame < frameLast; frame++, f += entries) {
			int nf = f + entries;
			frames[nf] = input.readFloat();
			for (int i = 1; i <= n; i++)
				frames[nf + i] = input.readFloat() * scales[i - 1];
			switch (input.readByte()) {
			case CURVE_STEPPED -> timeline.setStepped(frame);
			case CURVE_BEZIER -> {
				float time = frames[f], time2 = frames[nf];
				for (int i = 1; i <= n; i++)
					setBezier(input, timeline, bezier++, frame, i - 1, time, time2, frames[f + i], frames[nf + i], scales[i - 1]);
			}
			}
		}
		timelines.add(timeline);
	}

	private float rangeScale (RangeProperty property) {
		return switch (property) {
		case x, y, distance -> scale;
		default -> 1;
		};
	}

	private VertexSource readVertexSource (SkeletonInput input, SkeletonData skeletonData) throws IOException {
		SlotData slot = skeletonData.slots.items[input.readInt(true)];
		Skin skin = skeletonData.skins.items[input.readInt(true)];
		String name = input.readStringRef();
		if (!(skin.getAttachment(slot.index, name) instanceof VertexAttachment attachment))
			throw new SerializationException("Vertex source attachment not found: " + name);
		var source = new VertexSource(slot, attachment);
		int[] vertices = source.vertices;
		vertices[0] = input.readInt(true);
		vertices[1] = input.readInt(true);
		vertices[2] = input.readInt(true);
		source.setWeights(input.readFloat(), input.readFloat());
		float scale = this.scale;
		source.setReference(input.readFloat() * scale, input.readFloat() * scale, input.readFloat() * scale,
			input.readFloat() * scale);
		source.update();
		return source;
	}

	private @Null BoneData readOptionalBone (SkeletonInput input, BoneData[] bones) throws IOException {
		int index = input.readInt(true);
		return index == 0 ? null : bones[index - 1];
	}

	private @Null int[] readDrawOrder (SkeletonInput input, int slotCount) throws IOException {
		int changeCount = input.readInt(true);
		if (changeCount == 0) return null;
		var drawOrder = new int[slotCount];
		Arrays.fill(drawOrder, -1);
		var unchanged = new int[slotCount - changeCount];
		int originalIndex = 0, unchangedIndex = 0;
		for (int i = 0; i < changeCount; i++) {
			int slotIndex = input.readInt(true);
			// Collect unchanged items.
			while (originalIndex != slotIndex)
				unchanged[unchangedIndex++] = originalIndex++;
			// Set changed items.
			drawOrder[originalIndex + input.readInt(true)] = originalIndex++;
		}
		// Collect remaining unchanged items.
		while (originalIndex < slotCount)
			unchanged[unchangedIndex++] = originalIndex++;
		// Fill in unchanged items.
		for (int i = slotCount - 1; i >= 0; i--)
			if (drawOrder[i] == -1) drawOrder[i] = unchanged[--unchangedIndex];
		return drawOrder;
	}

	void setBezier (SkeletonInput input, CurveTimeline timeline, int bezier, int frame, int value, float time1, float time2,
		float value1, float value2, float scale) throws IOException {
		timeline.setBezier(bezier, frame, value, time1, value1, input.readFloat(), input.readFloat() * scale, input.readFloat(),
			input.readFloat() * scale, time2, value2);
	}

	static class Vertices {
		int length, weighted;
		int[] bones;
		float[] vertices;
	}

	static class SkeletonInput extends DataInput {
		private char[] chars = new char[32];
		String[] strings;

		public SkeletonInput (InputStream input) {
			super(input);
		}

		public SkeletonInput (FileHandle file) {
			super(file.read(512));
		}

		public @Null String readStringRef () throws IOException {
			int index = readInt(true);
			return index == 0 ? null : strings[index - 1];
		}

		public @Null String readString () throws IOException {
			int byteCount = readInt(true);
			switch (byteCount) {
			case 0:
				return null;
			case 1:
				return "";
			}
			byteCount--;
			if (chars.length < byteCount) chars = new char[byteCount];
			char[] chars = this.chars;
			int charCount = 0;
			for (int i = 0; i < byteCount;) {
				int b = read();
				switch (b >> 4) {
				case -1 -> throw new EOFException();
				case 12, 13 -> {
					chars[charCount++] = (char)((b & 0x1F) << 6 | read() & 0x3F);
					i += 2;
				}
				case 14 -> {
					chars[charCount++] = (char)((b & 0x0F) << 12 | (read() & 0x3F) << 6 | read() & 0x3F);
					i += 3;
				}
				default -> {
					chars[charCount++] = (char)b;
					i++;
				}
				}
			}
			return new String(chars, 0, charCount);
		}
	}

	static class LinkedShape {
		String source;
		int skinIndex, sourceIndex;
		ShapeAttachment shape;
		boolean inheritTimelines;

		public LinkedShape (ShapeAttachment shape, int skinIndex, int sourceIndex, String source, boolean inheritTimelines) {
			this.shape = shape;
			this.skinIndex = skinIndex;
			this.sourceIndex = sourceIndex;
			this.source = source;
			this.inheritTimelines = inheritTimelines;
		}
	}

	static class LinkedMesh {
		String source;
		int skinIndex, sourceIndex;
		MeshAttachment mesh;
		boolean inheritTimelines;

		public LinkedMesh (MeshAttachment mesh, int skinIndex, int sourceIndex, String source, boolean inheritTimelines) {
			this.mesh = mesh;
			this.skinIndex = skinIndex;
			this.sourceIndex = sourceIndex;
			this.source = source;
			this.inheritTimelines = inheritTimelines;
		}
	}
}
