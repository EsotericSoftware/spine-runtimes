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

import java.io.InputStream;
import java.util.Arrays;

import com.badlogic.gdx.files.FileHandle;
import com.badlogic.gdx.graphics.Color;
import com.badlogic.gdx.graphics.g2d.TextureAtlas;
import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.FloatArray;
import com.badlogic.gdx.utils.IntArray;
import com.badlogic.gdx.utils.JsonMatcher;
import com.badlogic.gdx.utils.JsonValue;
import com.badlogic.gdx.utils.Null;
import com.badlogic.gdx.utils.SerializationException;

import com.esotericsoftware.spine.Animation.AttachmentTimeline;
import com.esotericsoftware.spine.Animation.BlendTimeline;
import com.esotericsoftware.spine.Animation.CurveTimeline;
import com.esotericsoftware.spine.Animation.CurveTimeline1;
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

/** Loads skeleton data in the Spine JSON format.
 * <p>
 * JSON is human readable but the binary format is much smaller on disk and faster to load. See {@link SkeletonBinary}.
 * <p>
 * See <a href="https://esotericsoftware.com/spine-json-format">Spine JSON format</a> and
 * <a href="https://esotericsoftware.com/spine-loading-skeleton-data#JSON-and-binary-data">JSON and binary data</a> in the Spine
 * Runtimes Guide. */
public class SkeletonJson extends SkeletonLoader {
	private final Array<LinkedMesh> linkedMeshes = new Array(true, 8, LinkedMesh[]::new);
	private final Array<LinkedShape> linkedShapes = new Array(true, 8, LinkedShape[]::new);

	private final JsonMatcher parser = new JsonMatcher();

	public SkeletonJson (AttachmentLoader attachmentLoader) {
		super(attachmentLoader);
	}

	public SkeletonJson (TextureAtlas atlas) {
		super(atlas);
	}

	public SkeletonData readSkeletonData (FileHandle file) {
		if (file == null) throw new IllegalArgumentException("file cannot be null.");
		try {
			SkeletonData skeletonData = readSkeletonData(parser.parseValue(file));
			skeletonData.name = file.nameWithoutExtension();
			return skeletonData;
		} catch (Throwable ex) {
			throw new SerializationException("Error reading JSON skeleton file: " + file, ex);
		}
	}

	public SkeletonData readSkeletonData (InputStream input) {
		if (input == null) throw new IllegalArgumentException("dataInput cannot be null.");
		try {
			return readSkeletonData(parser.parseValue(input));
		} catch (Throwable ex) {
			throw new SerializationException("Error reading JSON skeleton data.", ex);
		}
	}

	public SkeletonData readSkeletonData (JsonValue root) {
		if (root == null) throw new IllegalArgumentException("root cannot be null.");

		var skeletonData = new SkeletonData();
		try {
			float scale = this.scale;

			// Skeleton.
			JsonValue skeletonMap = root.get("skeleton");
			if (skeletonMap != null) {
				skeletonData.hash = skeletonMap.getString("hash", null);
				skeletonData.version = skeletonMap.getString("spine", null);
				checkVersion(skeletonData.version);
				skeletonData.x = skeletonMap.getFloat("x", 0);
				skeletonData.y = skeletonMap.getFloat("y", 0);
				skeletonData.width = skeletonMap.getFloat("width", 0);
				skeletonData.height = skeletonMap.getFloat("height", 0);
				skeletonData.referenceScale = skeletonMap.getFloat("referenceScale", 100) * scale;
				skeletonData.fps = skeletonMap.getFloat("fps", 30);
				skeletonData.imagesPath = skeletonMap.getString("images", null);
				skeletonData.audioPath = skeletonMap.getString("audio", null);
				if (skeletonMap.has("imagesEnabled")) skeletonData.images = skeletonMap.getBoolean("imagesEnabled"); // Do not port.
				if (skeletonMap.has("audioEnabled")) skeletonData.audio = skeletonMap.getBoolean("audioEnabled");
			}

			// Bones.
			for (JsonValue boneMap = root.getChild("bones"); boneMap != null; boneMap = boneMap.next) {
				BoneData parent = null;
				String parentName = boneMap.getString("parent", null);
				if (parentName != null) {
					parent = skeletonData.findBone(parentName);
					if (parent == null) throw new SerializationException("Parent bone not found: " + parentName);
				}
				var data = new BoneData(skeletonData.bones.size, boneMap.getString("name"), parent);
				data.length = boneMap.getFloat("length", 0) * scale;
				BonePose setup = data.setupPose;
				setup.x = boneMap.getFloat("x", 0) * scale;
				setup.y = boneMap.getFloat("y", 0) * scale;
				setup.rotation = boneMap.getFloat("rotation", 0);
				setup.scaleX = boneMap.getFloat("scaleX", 1);
				setup.scaleY = boneMap.getFloat("scaleY", 1);
				setup.shearX = boneMap.getFloat("shearX", 0);
				setup.shearY = boneMap.getFloat("shearY", 0);
				setup.inherit = Inherit.valueOf(boneMap.getString("inherit", Inherit.normal.name()));
				data.skinRequired = boneMap.getBoolean("skin", false);

				String color = boneMap.getString("color", null);
				if (color != null) Color.valueOf(color, data.getColor());

				data.icon = boneMap.getString("icon", null);
				data.iconSize = boneMap.getFloat("iconSize", 1);
				data.iconRotation = boneMap.getFloat("iconRotation", 0);
				data.visible = boneMap.getBoolean("visible", true);

				skeletonData.bones.add(data);
			}

			// Groups.
			JsonValue groupsMap = root.get("groups");
			int groupCount = groupsMap == null ? 0 : groupsMap.size;
			var clipSlots = new Array<String>(groupCount);
			var clipGroups = new Array<String>(groupCount);
			for (JsonValue groupMap = root.getChild("groups"); groupMap != null; groupMap = groupMap.next) {
				var data = new GroupData(skeletonData.groups.size, groupMap.getString("name"));
				data.combine = groupMap.getBoolean("combine", false);
				readBlend(groupMap, data.setupPose);
				data.clipInverse = groupMap.getBoolean("clipInverse", false);
				data.clipLuminance = groupMap.getBoolean("clipLuminance", false);
				data.setupPose.clipThreshold = groupMap.getFloat("clipThreshold", 0.5f);
				data.setupPose.clipSoftness = groupMap.getFloat("clipSoftness", 1);
				data.visible = groupMap.getBoolean("visible", true);

				String color = groupMap.getString("color", null);
				if (color != null) Color.valueOf(color, data.setupPose.color);

				String dark = groupMap.getString("dark", null);
				if (dark != null) Color.valueOf(dark, data.setupPose.darkColor = new Color());

				skeletonData.groups.add(data);
				clipSlots.add(groupMap.getString("clipSlot", null));
				clipGroups.add(groupMap.getString("clipGroup", null));
			}

			// Slots.
			for (JsonValue slotMap = root.getChild("slots"); slotMap != null; slotMap = slotMap.next) {
				String slotName = slotMap.getString("name");
				String boneName = slotMap.getString("bone");
				BoneData boneData = skeletonData.findBone(boneName);
				if (boneData == null) throw new SerializationException("Slot bone not found: " + boneName);

				var data = new SlotData(skeletonData.slots.size, slotName, boneData);

				String color = slotMap.getString("color", null);
				if (color != null) Color.valueOf(color, data.setupPose.getColor());

				String dark = slotMap.getString("dark", null);
				if (dark != null) data.setupPose.darkColor = Color.valueOf(dark);

				data.attachmentName = slotMap.getString("attachment", null);
				readBlend(slotMap, data.setupPose);
				data.visible = slotMap.getBoolean("visible", true);

				for (JsonValue entry = slotMap.getChild("groups"); entry != null; entry = entry.next) {
					GroupData group = skeletonData.findGroup(entry.asString());
					if (group == null) throw new SerializationException("Slot group not found: " + entry + ", slot: " + slotName);
					data.groups.add(group);
				}

				skeletonData.slots.add(data);
			}

			// Group clip sources.
			for (int i = 0, n = skeletonData.groups.size; i < n; i++) {
				String name = clipSlots.get(i);
				if (name != null) {
					GroupData group = skeletonData.groups.get(i);
					group.clipSlot = skeletonData.findSlot(name);
					if (group.clipSlot == null) throw new SerializationException("Group clip slot not found: " + name);
				}
				name = clipGroups.get(i);
				if (name != null) {
					GroupData group = skeletonData.groups.get(i);
					group.clipGroup = skeletonData.findGroup(name);
					if (group.clipGroup == null) throw new SerializationException("Group clip group not found: " + name);
				}
			}

			// Constraints.
			for (JsonValue constraintMap = root.getChild("constraints"); constraintMap != null; constraintMap = constraintMap.next) {
				String name = constraintMap.getString("name");
				boolean skinRequired = constraintMap.getBoolean("skin", false);
				switch (constraintMap.getString("type")) {
				case "ik" -> {
					var data = new IkConstraintData(name);
					data.skinRequired = skinRequired;

					for (JsonValue entry = constraintMap.getChild("bones"); entry != null; entry = entry.next) {
						BoneData bone = skeletonData.findBone(entry.asString());
						if (bone == null) throw new SerializationException("IK bone not found: " + entry);
						data.bones.add(bone);
					}

					String targetName = constraintMap.getString("target");
					data.target = skeletonData.findBone(targetName);
					if (data.target == null) throw new SerializationException("IK target bone not found: " + targetName);

					String scaleY = constraintMap.getString("scaleY", null);
					if (scaleY != null) data.scaleYMode = ScaleYMode.valueOf(scaleY);

					IkConstraintPose setup = data.setupPose;
					setup.mix = constraintMap.getFloat("mix", 1);
					setup.softness = constraintMap.getFloat("softness", 0) * scale;
					setup.bendDirection = constraintMap.getBoolean("bendPositive", true) ? 1 : -1;
					setup.compress = constraintMap.getBoolean("compress", false);
					setup.stretch = constraintMap.getBoolean("stretch", false);

					skeletonData.constraints.add(data);
				}
				case "transform" -> {
					var data = new TransformConstraintData(name);
					data.skinRequired = skinRequired;

					for (JsonValue entry = constraintMap.getChild("bones"); entry != null; entry = entry.next) {
						BoneData bone = skeletonData.findBone(entry.asString());
						if (bone == null) throw new SerializationException("Transform constraint bone not found: " + entry);
						data.bones.add(bone);
					}

					if (!constraintMap.has("vertices")) { // Else read after skins.
						String sourceName = constraintMap.getString("source");
						data.source = skeletonData.findBone(sourceName);
						if (data.source == null)
							throw new SerializationException("Transform constraint source bone not found: " + sourceName);
					}
					data.relativeSource = bone(skeletonData, constraintMap, "relativeSource");
					data.relativeTarget = bone(skeletonData, constraintMap, "relativeTarget");

					data.localSource = constraintMap.getBoolean("localSource", false);
					data.localTarget = constraintMap.getBoolean("localTarget", false);
					data.additive = constraintMap.getBoolean("additive", false);
					data.clamp = constraintMap.getBoolean("clamp", false);
					data.softness = constraintMap.getFloat("softness", 0);

					boolean rotate = false, x = false, y = false, scaleX = false, scaleY = false, shearY = false, distance = false,
						direction = false;
					for (JsonValue fromEntry = constraintMap.getChild("properties"); fromEntry != null; fromEntry = fromEntry.next) {
						FromProperty from = fromProperty(fromEntry.name);
						float fromScale = propertyScale(fromEntry.name, scale);
						from.offset = fromEntry.getFloat("offset", 0) * fromScale;
						for (JsonValue toEntry = fromEntry.getChild("to"); toEntry != null; toEntry = toEntry.next) {
							float toScale = 1;
							ToProperty to;
							switch (toEntry.name) {
							case "rotate" -> {
								rotate = true;
								to = new ToRotate();
							}
							case "x" -> {
								x = true;
								to = new ToX();
								toScale = scale;
							}
							case "y" -> {
								y = true;
								to = new ToY();
								toScale = scale;
							}
							case "scaleX" -> {
								scaleX = true;
								to = new ToScaleX();
							}
							case "scaleY" -> {
								scaleY = true;
								to = new ToScaleY();
							}
							case "shearY" -> {
								shearY = true;
								to = new ToShearY();
							}
							case "distance" -> {
								distance = true;
								to = new ToDistance();
								toScale = scale;
							}
							case "direction" -> {
								direction = true;
								to = new ToDirection();
							}
							default -> throw new SerializationException("Invalid transform constraint to property: " + toEntry.name);
							}
							to.offset = toEntry.getFloat("offset", 0) * toScale;
							to.max = toEntry.getFloat("max", 1) * toScale;
							to.scale = toEntry.getFloat("scale", 1) * toScale / fromScale;
							from.to.add(to);
						}
						if (from.to.notEmpty()) data.properties.add(from);
					}

					data.offsets[TransformConstraintData.ROTATION] = constraintMap.getFloat("rotation", 0);
					data.offsets[TransformConstraintData.X] = constraintMap.getFloat("x", 0) * scale;
					data.offsets[TransformConstraintData.Y] = constraintMap.getFloat("y", 0) * scale;
					data.offsets[TransformConstraintData.SCALEX] = constraintMap.getFloat("scaleX", 0);
					data.offsets[TransformConstraintData.SCALEY] = constraintMap.getFloat("scaleY", 0);
					data.offsets[TransformConstraintData.SHEARY] = constraintMap.getFloat("shearY", 0);

					TransformConstraintPose setup = data.setupPose;
					if (rotate) setup.mixRotate = constraintMap.getFloat("mixRotate", 1);
					if (x) setup.mixX = constraintMap.getFloat("mixX", 1);
					if (y) setup.mixY = constraintMap.getFloat("mixY", x ? setup.mixX : 1);
					if (scaleX) setup.mixScaleX = constraintMap.getFloat("mixScaleX", 1);
					if (scaleY) setup.mixScaleY = constraintMap.getFloat("mixScaleY", scaleX ? setup.mixScaleX : 1);
					if (shearY) setup.mixShearY = constraintMap.getFloat("mixShearY", 1);
					if (distance) setup.mixDistance = constraintMap.getFloat("mixDistance", 1);
					if (direction) setup.mixDirection = constraintMap.getFloat("mixDirection", 1);

					skeletonData.constraints.add(data);
				}
				case "path" -> {
					var data = new PathConstraintData(name);
					data.skinRequired = skinRequired;

					for (JsonValue entry = constraintMap.getChild("bones"); entry != null; entry = entry.next) {
						BoneData bone = skeletonData.findBone(entry.asString());
						if (bone == null) throw new SerializationException("Path bone not found: " + entry);
						data.bones.add(bone);
					}

					String slotName = constraintMap.getString("slot");
					data.slot = skeletonData.findSlot(slotName);
					if (data.slot == null) throw new SerializationException("Path slot not found: " + slotName);

					data.positionMode = PositionMode.valueOf(constraintMap.getString("positionMode", "percent"));
					data.spacingMode = SpacingMode.valueOf(constraintMap.getString("spacingMode", "length"));
					data.rotateMode = RotateMode.valueOf(constraintMap.getString("rotateMode", "tangent"));
					data.offsetRotation = constraintMap.getFloat("rotation", 0);
					PathConstraintPose setup = data.setupPose;
					setup.position = constraintMap.getFloat("position", 0);
					if (data.positionMode == PositionMode.fixed) setup.position *= scale;
					setup.spacing = constraintMap.getFloat("spacing", 0);
					if (data.spacingMode == SpacingMode.length || data.spacingMode == SpacingMode.fixed) setup.spacing *= scale;
					setup.mixRotate = constraintMap.getFloat("mixRotate", 1);
					setup.mixX = constraintMap.getFloat("mixX", 1);
					setup.mixY = constraintMap.getFloat("mixY", setup.mixX);

					skeletonData.constraints.add(data);
				}
				case "physics" -> {
					var data = new PhysicsConstraintData(name);
					data.skinRequired = skinRequired;

					String boneName = constraintMap.getString("bone");
					data.bone = skeletonData.findBone(boneName);
					if (data.bone == null) throw new SerializationException("Physics bone not found: " + boneName);

					data.x = constraintMap.getFloat("x", 0);
					data.y = constraintMap.getFloat("y", 0);
					data.rotate = constraintMap.getFloat("rotate", 0);
					data.scaleX = constraintMap.getFloat("scaleX", 0);

					String scaleY = constraintMap.getString("scaleY", null);
					if (scaleY != null) data.scaleYMode = ScaleYMode.valueOf(scaleY);

					data.shearX = constraintMap.getFloat("shearX", 0);
					data.limit = constraintMap.getFloat("limit", 5000) * scale;
					data.step = 1f / constraintMap.getInt("fps", 60);
					PhysicsConstraintPose setup = data.setupPose;
					setup.inertia = constraintMap.getFloat("inertia", 0.5f);
					setup.strength = constraintMap.getFloat("strength", 100);
					setup.damping = constraintMap.getFloat("damping", 0.85f);
					setup.massInverse = 1 / constraintMap.getFloat("mass", 1);
					setup.wind = constraintMap.getFloat("wind", 0);
					setup.gravity = constraintMap.getFloat("gravity", 0);
					setup.mix = constraintMap.getFloat("mix", 1);
					data.inertiaGlobal = constraintMap.getBoolean("inertiaGlobal", false);
					data.strengthGlobal = constraintMap.getBoolean("strengthGlobal", false);
					data.dampingGlobal = constraintMap.getBoolean("dampingGlobal", false);
					data.massGlobal = constraintMap.getBoolean("massGlobal", false);
					data.windGlobal = constraintMap.getBoolean("windGlobal", false);
					data.gravityGlobal = constraintMap.getBoolean("gravityGlobal", false);
					data.mixGlobal = constraintMap.getBoolean("mixGlobal", false);

					skeletonData.constraints.add(data);
				}
				case "slider" -> {
					var data = new SliderData(name);
					data.skinRequired = skinRequired;
					data.additive = constraintMap.getBoolean("additive", false);
					data.loop = constraintMap.getBoolean("loop", false);
					data.setupPose.mix = constraintMap.getFloat("mix", 1);

					String boneName = constraintMap.getString("bone", null);
					if (boneName != null || constraintMap.has("vertices")) { // Vertices are read after skins.
						if (boneName != null) {
							data.bone = skeletonData.findBone(boneName);
							if (data.bone == null) throw new SerializationException("Slider bone not found: " + boneName);
						}
						data.relative = bone(skeletonData, constraintMap, "relative");
						String property = constraintMap.getString("property");
						data.property = fromProperty(property);
						float propertyScale = propertyScale(property, scale);
						data.property.offset = constraintMap.getFloat("from", 0) * propertyScale;
						data.offset = constraintMap.getFloat("to", 0);
						data.scale = constraintMap.getFloat("scale", 1) / propertyScale;
						data.max = constraintMap.getFloat("max", 0);
						data.softness = constraintMap.getFloat("softness", 0);
						data.local = constraintMap.getBoolean("local", false);
					} else
						data.setupPose.time = constraintMap.getFloat("time", 0);

					skeletonData.constraints.add(data);
				}
				case "range" -> {
					var data = new RangeConstraintData(name);
					data.skinRequired = skinRequired;

					for (JsonValue entry = constraintMap.getChild("bones"); entry != null; entry = entry.next) {
						BoneData bone = skeletonData.findBone(entry.asString());
						if (bone == null) throw new SerializationException("Range constraint bone not found: " + entry);
						data.bones.add(bone);
					}

					data.relative = bone(skeletonData, constraintMap, "relative");
					data.local = constraintMap.getBoolean("local", false);

					RangeConstraintPose setup = data.setupPose;
					setup.mix = constraintMap.getFloat("mix", 1);
					setup.softness = constraintMap.getFloat("softness", 0);
					JsonValue properties = constraintMap.get("properties");
					setup.limits = new float[properties == null ? 0 : properties.size << 1];
					int l = 0;
					for (JsonValue entry = properties == null ? null : properties.child; entry != null; entry = entry.next, l += 2) {
						data.properties.add(rangeProperty(entry.name));
						float propertyScale = propertyScale(entry.name, scale);
						setup.limits[l] = entry.getFloat("min", 0) * propertyScale;
						setup.limits[l + 1] = entry.getFloat("max", 0) * propertyScale;
					}

					skeletonData.constraints.add(data);
				}
				}
			}

			// Skins.
			for (JsonValue skinMap = root.getChild("skins"); skinMap != null; skinMap = skinMap.next) {
				var skin = new Skin(skinMap.getString("name"));
				for (JsonValue entry = skinMap.getChild("bones"); entry != null; entry = entry.next) {
					BoneData bone = skeletonData.findBone(entry.asString());
					if (bone == null) throw new SerializationException("Skin bone not found: " + entry);
					skin.bones.add(bone);
				}
				skin.bones.shrink();
				for (JsonValue entry = skinMap.getChild("ik"); entry != null; entry = entry.next) {
					IkConstraintData constraint = skeletonData.findConstraint(entry.asString(), IkConstraintData.class);
					if (constraint == null) throw new SerializationException("Skin IK constraint not found: " + entry);
					skin.constraints.add(constraint);
				}
				for (JsonValue entry = skinMap.getChild("transform"); entry != null; entry = entry.next) {
					TransformConstraintData constraint = skeletonData.findConstraint(entry.asString(), TransformConstraintData.class);
					if (constraint == null) throw new SerializationException("Skin transform constraint not found: " + entry);
					skin.constraints.add(constraint);
				}
				for (JsonValue entry = skinMap.getChild("path"); entry != null; entry = entry.next) {
					PathConstraintData constraint = skeletonData.findConstraint(entry.asString(), PathConstraintData.class);
					if (constraint == null) throw new SerializationException("Skin path constraint not found: " + entry);
					skin.constraints.add(constraint);
				}
				for (JsonValue entry = skinMap.getChild("physics"); entry != null; entry = entry.next) {
					PhysicsConstraintData constraint = skeletonData.findConstraint(entry.asString(), PhysicsConstraintData.class);
					if (constraint == null) throw new SerializationException("Skin physics constraint not found: " + entry);
					skin.constraints.add(constraint);
				}
				for (JsonValue entry = skinMap.getChild("slider"); entry != null; entry = entry.next) {
					SliderData constraint = skeletonData.findConstraint(entry.asString(), SliderData.class);
					if (constraint == null) throw new SerializationException("Skin slider not found: " + entry);
					skin.constraints.add(constraint);
				}
				for (JsonValue entry = skinMap.getChild("range"); entry != null; entry = entry.next) {
					RangeConstraintData constraint = skeletonData.findConstraint(entry.asString(), RangeConstraintData.class);
					if (constraint == null) throw new SerializationException("Skin range constraint not found: " + entry);
					skin.constraints.add(constraint);
				}
				skin.constraints.shrink();
				for (JsonValue slotEntry = skinMap.getChild("attachments"); slotEntry != null; slotEntry = slotEntry.next) {
					SlotData slot = skeletonData.findSlot(slotEntry.name);
					if (slot == null) throw new SerializationException("Skin slot not found: " + slotEntry.name);
					for (JsonValue entry = slotEntry.child; entry != null; entry = entry.next) {
						try {
							Attachment attachment = readAttachment(entry, skin, slot.index, entry.name, skeletonData);
							if (attachment != null) skin.setAttachment(slot.index, entry.name, attachment);
						} catch (Throwable ex) {
							throw new SerializationException("Error reading attachment: " + entry.name + ", skin: " + skin, ex);
						}
					}
				}

				String color = skinMap.getString("color", null);
				if (color != null) Color.valueOf(color, skin.getColor());

				skeletonData.skins.add(skin);
				if (skin.name.equals("default")) skeletonData.defaultSkin = skin;
			}

			// Linked meshes.
			LinkedMesh[] items = linkedMeshes.items;
			for (int i = 0, n = linkedMeshes.size; i < n; i++) {
				LinkedMesh linked = items[i];
				Skin skin = linked.skin == null ? skeletonData.defaultSkin : skeletonData.findSkin(linked.skin);
				if (skin == null) throw new SerializationException("Skin not found: " + linked.skin);
				Attachment source = skin.getAttachment(linked.sourceIndex, linked.source);
				if (source == null) throw new SerializationException("Source mesh not found: " + linked.source);
				linked.mesh.setTimelineAttachment(linked.inheritTimelines ? (VertexAttachment)source : linked.mesh);
				linked.mesh.setSourceMesh((MeshAttachment)source);
				linked.mesh.updateSequence();
				if (linked.inheritTimelines && linked.slotIndex != linked.sourceIndex) addTimelineSlot(source, linked.slotIndex);
			}
			linkedMeshes.clear();

			// Linked shapes.
			LinkedShape[] shapeItems = linkedShapes.items;
			for (int i = 0, n = linkedShapes.size; i < n; i++) {
				LinkedShape linked = shapeItems[i];
				Skin skin = linked.skin == null ? skeletonData.defaultSkin : skeletonData.findSkin(linked.skin);
				if (skin == null) throw new SerializationException("Skin not found: " + linked.skin);
				Attachment sourceAttachment = skin.getAttachment(linked.sourceIndex, linked.source);
				if (sourceAttachment == null) throw new SerializationException("Source shape not found: " + linked.source);
				var source = (ShapeAttachment)sourceAttachment;
				ShapeAttachment shape = linked.shape;
				shape.setSourceShape(source);
				validateShape(shape, skeletonData);
				shape.modified();
				shape.setTimelineAttachment(linked.inheritTimelines ? source : shape);
				if (linked.inheritTimelines && linked.slotIndex != linked.sourceIndex) addTimelineSlot(source, linked.slotIndex);
			}
			linkedShapes.clear();

			// Vertex sources.
			for (JsonValue constraintMap = root.getChild("constraints"); constraintMap != null; constraintMap = constraintMap.next) {
				JsonValue map = constraintMap.get("vertices");
				if (map == null) continue;
				String name = constraintMap.getString("name");
				switch (constraintMap.getString("type")) {
				case "transform" ->
					skeletonData.findConstraint(name, TransformConstraintData.class).vertexSource = readVertexSource(map,
						skeletonData);
				case "slider" ->
					skeletonData.findConstraint(name, SliderData.class).vertexSource = readVertexSource(map, skeletonData);
				}
			}

			// Events.
			for (JsonValue eventMap = root.getChild("events"); eventMap != null; eventMap = eventMap.next) {
				var data = new EventData(eventMap.name);
				Event setup = data.setupPose;
				setup.intValue = eventMap.getInt("int", 0);
				setup.floatValue = eventMap.getFloat("float", 0f);
				setup.stringValue = eventMap.getString("string", "");
				data.audioPath = eventMap.getString("audio", null);
				if (data.audioPath != null) {
					setup.volume = eventMap.getFloat("volume", 1);
					setup.balance = eventMap.getFloat("balance", 0);
				}
				skeletonData.events.add(data);
			}

			// Animations.
			for (JsonValue animationMap = root.getChild("animations"); animationMap != null; animationMap = animationMap.next) {
				try {
					readAnimation(animationMap, animationMap.name, skeletonData);
				} catch (Throwable ex) {
					throw new SerializationException("Error reading animation: " + animationMap.name, ex);
				}
			}

			// Slider animations.
			for (JsonValue constraintMap = root.getChild("constraints"); constraintMap != null; constraintMap = constraintMap.next) {
				if (constraintMap.getString("type").equals("slider")) {
					SliderData data = skeletonData.findConstraint(constraintMap.getString("name"), SliderData.class);
					String animationName = constraintMap.getString("animation");
					data.animation = skeletonData.findAnimation(animationName);
					if (data.animation == null) throw new SerializationException("Slider animation not found: " + animationName);
				}
			}

			skeletonData.bones.shrink();
			skeletonData.slots.shrink();
			skeletonData.skins.shrink();
			skeletonData.events.shrink();
			skeletonData.animations.shrink();
			skeletonData.constraints.shrink();
			return skeletonData;
		} catch (Throwable ex) {
			if (skeletonData.version != null)
				throw new SerializationException("Error reading JSON skeleton data, version: " + skeletonData.version, ex);
			throw new SerializationException("Error reading JSON skeleton data.", ex);
		}
	}

	private FromProperty fromProperty (String type) {
		return switch (type) {
		case "rotate" -> new FromRotate();
		case "x" -> new FromX();
		case "y" -> new FromY();
		case "scaleX" -> new FromScaleX();
		case "scaleY" -> new FromScaleY();
		case "shearY" -> new FromShearY();
		case "distance" -> new FromDistance();
		case "direction" -> new FromDirection();
		default -> throw new SerializationException("Invalid from property: " + type);
		};
	}

	private RangeProperty rangeProperty (String type) {
		try {
			return RangeProperty.valueOf(type);
		} catch (IllegalArgumentException ex) {
			throw new SerializationException("Invalid range property: " + type);
		}
	}

	private float propertyScale (String type, float scale) {
		return switch (type) {
		case "x", "y", "distance" -> scale;
		default -> 1;
		};
	}

	private VertexSource readVertexSource (JsonValue map, SkeletonData skeletonData) {
		String slotName = map.getString("slot");
		SlotData slot = skeletonData.findSlot(slotName);
		if (slot == null) throw new SerializationException("Vertex source slot not found: " + slotName);
		String skinName = map.getString("skin", null);
		Skin skin = skinName == null ? skeletonData.defaultSkin : skeletonData.findSkin(skinName);
		if (skin == null) throw new SerializationException("Vertex source skin not found: " + skinName);
		String attachmentName = map.getString("attachment");
		if (!(skin.getAttachment(slot.index, attachmentName) instanceof VertexAttachment attachment))
			throw new SerializationException("Vertex source attachment not found: " + attachmentName);
		var source = new VertexSource(slot, attachment);
		int[] vertices = map.require("indices").asIntArray();
		if (vertices.length != 3) throw new SerializationException("Vertex source requires 3 vertices: " + attachmentName);
		System.arraycopy(vertices, 0, source.vertices, 0, 3);
		float[] weights = map.require("weights").asFloatArray(), reference = map.require("reference").asFloatArray();
		source.setWeights(weights[0], weights[1]);
		source.setReference(reference[0] * scale, reference[1] * scale, reference[2] * scale, reference[3] * scale);
		source.update();
		return source;
	}

	private @Null BoneData bone (SkeletonData skeletonData, JsonValue constraintMap, String key) {
		String name = constraintMap.getString(key, null);
		if (name == null) return null;
		BoneData bone = skeletonData.findBone(name);
		if (bone == null) throw new SerializationException("Constraint " + key + " bone not found: " + name);
		return bone;
	}

	private Attachment readAttachment (JsonValue map, Skin skin, int slotIndex, String placeholder, SkeletonData skeletonData) {
		float scale = this.scale;
		String name = map.getString("name", placeholder);

		Attachment attachment = switch (AttachmentType.valueOf(map.getString("type", AttachmentType.region.name()))) {
		case region -> {
			String path = map.getString("path", name);
			Sequence sequence = readSequence(map.get("sequence"));
			RegionAttachment region = attachmentLoader.newRegionAttachment(skin, placeholder, name, path, sequence);
			if (region == null) yield null;
			region.setPath(path);
			region.setX(map.getFloat("x", 0) * scale);
			region.setY(map.getFloat("y", 0) * scale);
			region.setScaleX(map.getFloat("scaleX", 1));
			region.setScaleY(map.getFloat("scaleY", 1));
			region.setRotation(map.getFloat("rotation", 0));
			region.setWidth(map.getFloat("width") * scale);
			region.setHeight(map.getFloat("height") * scale);

			String color = map.getString("color", null);
			if (color != null) Color.valueOf(color, region.getColor());

			region.updateSequence();
			yield region;
		}
		case boundingbox -> {
			BoundingBoxAttachment box = attachmentLoader.newBoundingBoxAttachment(skin, placeholder, name);
			if (box == null) yield null;
			readVertices(map, box, map.getInt("vertexCount") << 1);

			String color = map.getString("color", null);
			if (color != null) Color.valueOf(color, box.getColor());
			yield box;
		}
		case mesh, linkedmesh -> {
			String path = map.getString("path", name);
			Sequence sequence = readSequence(map.get("sequence"));
			MeshAttachment mesh = attachmentLoader.newMeshAttachment(skin, placeholder, name, path, sequence);
			if (mesh == null) yield null;
			mesh.setPath(path);

			String color = map.getString("color", null);
			if (color != null) Color.valueOf(color, mesh.getColor());

			mesh.setWidth(map.getFloat("width", 0) * scale);
			mesh.setHeight(map.getFloat("height", 0) * scale);

			String source = map.getString("source", null);
			if (source != null) {
				int sourceIndex = slotIndex;
				String slot = map.getString("slot", null);
				if (slot != null) {
					SlotData sourceSlot = skeletonData.findSlot(slot);
					if (sourceSlot == null) throw new SerializationException("Source mesh slot not found: " + slot);
					sourceIndex = sourceSlot.index;
				}
				linkedMeshes.add(new LinkedMesh(mesh, map.getString("skin", null), slotIndex, sourceIndex, source,
					map.getBoolean("timelines", true)));
				yield mesh;
			}

			float[] uvs = map.require("uvs").asFloatArray();
			readVertices(map, mesh, uvs.length);
			mesh.setTriangles(map.require("triangles").asShortArray());
			mesh.setRegionUVs(uvs);

			if (map.has("hull")) mesh.setHullLength(map.require("hull").asInt() << 1);
			if (map.has("edges")) mesh.setEdges(map.require("edges").asShortArray());

			mesh.updateSequence();
			yield mesh;
		}
		case path -> {
			PathAttachment path = attachmentLoader.newPathAttachment(skin, placeholder, name);
			if (path == null) yield null;
			path.setClosed(map.getBoolean("closed", false));
			path.setConstantSpeed(map.getBoolean("constantSpeed", true));

			int vertexCount = map.getInt("vertexCount");
			readVertices(map, path, vertexCount << 1);

			var lengths = new float[vertexCount / 3];
			int i = 0;
			for (JsonValue curves = map.require("lengths").child; curves != null; curves = curves.next)
				lengths[i++] = curves.asFloat() * scale;
			path.setLengths(lengths);

			String color = map.getString("color", null);
			if (color != null) Color.valueOf(color, path.getColor());
			yield path;
		}
		case point -> {
			PointAttachment point = attachmentLoader.newPointAttachment(skin, placeholder, name);
			if (point == null) yield null;
			point.setX(map.getFloat("x", 0) * scale);
			point.setY(map.getFloat("y", 0) * scale);
			point.setRotation(map.getFloat("rotation", 0));

			String color = map.getString("color", null);
			if (color != null) Color.valueOf(color, point.getColor());
			yield point;
		}
		case shape -> {
			JsonValue stylesMap = map.get("styles");
			var styles = new Array<Style>(true, stylesMap == null ? 0 : stylesMap.size, Style[]::new);
			for (JsonValue styleMap = map.getChild("styles"); styleMap != null; styleMap = styleMap.next)
				styles.add(readStyle(styleMap, skeletonData));
			ShapeAttachment shape = attachmentLoader.newShapeAttachment(skin, placeholder, name, styles);
			if (shape == null) yield null;

			String color = map.getString("color", null);
			if (color != null) Color.valueOf(color, shape.getColor());
			JsonValue rigid = map.get("rigid");
			if (rigid != null) shape.setRigidContours(rigid.asIntArray());

			String source = map.getString("source", null);
			if (source != null) {
				int sourceIndex = slotIndex;
				String slot = map.getString("slot", null);
				if (slot != null) {
					SlotData sourceSlot = skeletonData.findSlot(slot);
					if (sourceSlot == null) throw new SerializationException("Source shape slot not found: " + slot);
					sourceIndex = sourceSlot.index;
				}
				linkedShapes.add(new LinkedShape(shape, map.getString("skin", null), slotIndex, sourceIndex, source,
					map.getBoolean("timelines", true)));
				shape.updateStyleBlock();
				yield shape;
			}

			shape.setContours(map.require("contours").asIntArray());
			JsonValue split = map.get("split");
			if (split != null && split.size > 0) shape.setSplitContours(split.asIntArray()); // Binary has no empty form.
			shape.setControlLength(map.getInt("controls"));
			readVertices(map, shape, map.getInt("vertexCount") << 1);

			JsonValue cubics = map.get("cubics");
			if (cubics != null) {
				shape.setCubicContours(cubics.require("contours").asIntArray());
				shape.setSplits(cubics.require("splits").asFloatArray());
				int vertexCount = cubics.getInt("vertexCount");
				float[] vertices = cubics.require("vertices").asFloatArray();
				int weighted = cubics.getInt("weighted", 0);
				if (weighted < 0 || weighted > vertexCount)
					throw new SerializationException("Invalid weighted vertex count: " + weighted + ", vertex count: " + vertexCount);
				if (weighted == 0) {
					if (vertices.length != vertexCount << 1)
						throw new SerializationException("Invalid vertices length: " + vertices.length + " != " + (vertexCount << 1));
					if (scale != 1) {
						for (int i = 0, n = vertices.length; i < n; i++)
							vertices[i] *= scale;
					}
					shape.setCubicVertices(vertices);
				} else {
					shape.setCubicWeightedVertexCount(weighted << 1);
					int unweighted = (vertexCount - weighted) << 1;
					var weights = new FloatArray(vertexCount * 3 * 3);
					var bones = new IntArray(vertexCount * 3);
					for (int i = 0; i < unweighted; i++)
						weights.add(vertices[i] * scale);
					for (int i = unweighted, n = vertices.length; i < n;) {
						int boneCount = (int)vertices[i++];
						bones.add(boneCount);
						for (int nn = i + (boneCount << 2); i < nn; i += 4) {
							bones.add((int)vertices[i]);
							weights.add(vertices[i + 1] * scale, vertices[i + 2] * scale, vertices[i + 3]);
						}
					}
					shape.setCubicBones(bones.toArray());
					shape.setCubicVertices(weights.toArray());
				}
			}

			shape.updateStyleBlock();
			validateShape(shape, skeletonData);
			shape.modified();
			yield shape;
		}
		case clipping -> {
			ClippingAttachment clip = attachmentLoader.newClippingAttachment(skin, placeholder, name);
			if (clip == null) yield null;

			String end = map.getString("end", null);
			if (end != null) {
				SlotData slot = skeletonData.findSlot(end);
				if (slot == null) throw new SerializationException("Clipping end slot not found: " + end);
				clip.setEndSlot(slot);
			}

			clip.setConvex(map.getBoolean("convex", false));
			clip.setInverse(map.getBoolean("inverse", false));

			readVertices(map, clip, map.getInt("vertexCount") << 1);

			String color = map.getString("color", null);
			if (color != null) Color.valueOf(color, clip.getColor());
			yield clip;
		}
		case scissor -> {
			ScissorAttachment scissor = attachmentLoader.newScissorAttachment(skin, placeholder, name);
			if (scissor == null) yield null;

			String end = map.getString("end", null);
			if (end != null) {
				SlotData slot = skeletonData.findSlot(end);
				if (slot == null) throw new SerializationException("Scissor end slot not found: " + end);
				scissor.setEndSlot(slot);
			}

			scissor.setX(map.getFloat("x", 0) * scale);
			scissor.setY(map.getFloat("y", 0) * scale);
			scissor.setWidth(map.getFloat("width") * scale);
			scissor.setHeight(map.getFloat("height") * scale);

			String color = map.getString("color", null);
			if (color != null) Color.valueOf(color, scissor.getColor());
			yield scissor;
		}
		default -> null;
		};

		if (attachment != null) {
			JsonValue groupsMap = map.get("groups");
			if (groupsMap != null) { // Empty means no groups, absent inherits the slot's.
				var groups = new Array<GroupData>(true, groupsMap.size, GroupData[]::new);
				for (JsonValue entry = groupsMap.child; entry != null; entry = entry.next) {
					GroupData group = skeletonData.findGroup(entry.asString());
					if (group == null)
						throw new SerializationException("Attachment group not found: " + entry + ", attachment: " + name);
					groups.add(group);
				}
				attachment.setGroups(groups);
			}
		}
		return attachment;
	}

	private Style readStyle (JsonValue map, SkeletonData skeletonData) {
		float scale = this.scale;
		Style style;
		if (map.getString("type", "fill").equals("stroke")) {
			var stroke = new Stroke();
			stroke.setWidth(map.getFloat("width", 1) * scale);
			stroke.setJoin(Join.valueOf(map.getString("join", Join.miter.name())));
			stroke.setCap(Cap.valueOf(map.getString("cap", Cap.butt.name())));
			stroke.setAlign(Align.valueOf(map.getString("align", Align.center.name())));
			stroke.setMiterLimit(map.getFloat("miterLimit", 4));
			JsonValue dashMap = map.get("dash");
			if (dashMap != null) {
				var dash = new Stroke.Dash();
				float[] pattern = dashMap.require("pattern").asFloatArray();
				if (scale != 1) {
					for (int i = 0, n = pattern.length; i < n; i++)
						pattern[i] *= scale;
				}
				dash.setPattern(pattern);
				dash.setPhase(dashMap.getFloat("phase", 0) * scale);
				dash.setFit(dashMap.getBoolean("fit", false));
				stroke.setDash(dash);
			}
			JsonValue taperMap = map.get("taper");
			if (taperMap != null) {
				var taper = new Stroke.Taper();
				boolean relative = taperMap.getBoolean("relative", true);
				float lengthScale = relative ? 1 : scale;
				taper.setRelative(relative);
				taper.setStartLength(taperMap.getFloat("startLength", 0.25f) * lengthScale);
				taper.setEndLength(taperMap.getFloat("endLength", 0.25f) * lengthScale);
				taper.setStartWidth(taperMap.getFloat("startWidth", 0));
				taper.setEndWidth(taperMap.getFloat("endWidth", 0));
				taper.setStartEase(taperMap.getFloat("startEase", 1));
				taper.setEndEase(taperMap.getFloat("endEase", 1));
				stroke.setTaper(taper);
			}
			style = stroke;
		} else
			style = new Fill();
		style.setName(map.getString("name", ""));
		style.setVisible(map.getBoolean("visible", true));
		style.setLocal(map.getBoolean("local", true));
		String color = map.getString("color", null);
		if (color != null) Color.valueOf(color, style.getColor());

		JsonValue trimMap = map.get("trim");
		if (trimMap != null) {
			var trim = new Trim();
			trim.setStart(trimMap.getFloat("start", 0));
			trim.setEnd(trimMap.getFloat("end", 1));
			trim.setOffset(trimMap.getFloat("offset", 0));
			trim.setSequential(trimMap.getBoolean("sequential", false));
			style.setTrim(trim);
		}

		String blend = map.getString("blend", null);
		if (blend != null) style.setBlend(BlendMode.valueOf(blend));

		JsonValue paintMap = map.get("gradient");
		if (paintMap != null) {
			var paint = new Paint();
			paint.setType(PaintType.valueOf(paintMap.getString("type", PaintType.linear.name())));
			paint.setTile(Tile.valueOf(paintMap.getString("tile", Tile.clamp.name())));
			paint.setOffset(paintMap.getFloat("offset", 0));
			paint.setStops(paintMap.require("stops").asFloatArray());
			paint.setAnchor(paintMap.getInt("anchor"));
			style.setGradient(paint);
		}
		paintMap = map.get("texture");
		if (paintMap != null) {
			var paint = new Paint();
			paint.setType(PaintType.texture);
			paint.setTileX(Tile.valueOf(paintMap.getString("tileX", Tile.clamp.name())));
			paint.setTileY(Tile.valueOf(paintMap.getString("tileY", Tile.clamp.name())));
			paint.setOffsetX(paintMap.getFloat("offsetX", 0));
			paint.setOffsetY(paintMap.getFloat("offsetY", 0));
			paint.setAnchor(paintMap.getInt("anchor"));
			paint.setPath(paintMap.getString("path"));
			paint.setSequence(readSequence(paintMap.get("sequence")));
			style.setTexture(paint);
		}
		JsonValue featherMap = map.get("feather");
		if (featherMap != null) {
			var feather = new Feather();
			feather.setStrength(featherMap.getFloat("strength", 10) * scale);
			feather.setInner(featherMap.getBoolean("inner", false));
			feather.setAnchor(featherMap.getInt("anchor"));
			style.setFeather(feather);
		}
		JsonValue contours = map.get("contours");
		if (contours != null) style.setContours(contours.asIntArray());
		style.setRotated(map.getBoolean("rotated", false));
		String bone = map.getString("bone", null);
		if (bone != null) {
			BoneData boneData = skeletonData.findBone(bone);
			if (boneData == null) throw new SerializationException("Style bone not found: " + bone);
			style.setBone(boneData.getIndex());
		}
		return style;
	}

	private Sequence readSequence (@Null JsonValue map) {
		if (map == null) return new Sequence(1, false);
		var sequence = new Sequence(map.getInt("count"), true);
		sequence.setStart(map.getInt("start", 1));
		sequence.setDigits(map.getInt("digits", 0));
		sequence.setSetupIndex(map.getInt("setup", 0));
		return sequence;
	}

	private void readVertices (JsonValue map, VertexAttachment attachment, int verticesLength) {
		attachment.setWorldVerticesLength(verticesLength);
		float[] vertices = map.require("vertices").asFloatArray();
		int weighted = map.getInt("weighted", 0);
		if (weighted == 0) {
			if (verticesLength != vertices.length)
				throw new SerializationException("Invalid vertices length: " + vertices.length + " != " + verticesLength);
			if (scale != 1) {
				for (int i = 0, n = vertices.length; i < n; i++)
					vertices[i] *= scale;
			}
			attachment.setVertices(vertices);
			return;
		}
		if (weighted < 0 || weighted > verticesLength >> 1) throw new SerializationException(
			"Invalid weighted vertex count: " + weighted + ", vertex count: " + (verticesLength >> 1));
		attachment.setWeightedVertexCount(weighted << 1);
		int unweighted = verticesLength - (weighted << 1);
		var weights = new FloatArray(verticesLength * 3 * 3);
		var bones = new IntArray(verticesLength * 3);
		for (int i = 0; i < unweighted; i++)
			weights.add(vertices[i] * scale);
		int i = unweighted;
		for (int ii = 0; ii < weighted; ii++) {
			int boneCount = (int)vertices[i++];
			bones.add(boneCount);
			boolean influence = false;
			for (int nn = i + (boneCount << 2); i < nn; i += 4) {
				bones.add((int)vertices[i]);
				weights.add(vertices[i + 1] * scale, vertices[i + 2] * scale, vertices[i + 3]);
				if (vertices[i + 3] != 0) influence = true;
			}
			if (!influence) throw new SerializationException("Weighted vertex has no influence.");
		}
		if (i != vertices.length) throw new SerializationException("Invalid weighted vertices: " + i + " != " + vertices.length);
		attachment.setBones(bones.toArray());
		attachment.setVertices(weights.toArray());
	}

	private void readAnimation (JsonValue map, String name, SkeletonData skeletonData) {
		float scale = this.scale;
		var timelines = new Array<Timeline>(Timeline[]::new);

		// Slot timelines.
		for (JsonValue slotMap = map.getChild("slots"); slotMap != null; slotMap = slotMap.next) {
			SlotData slot = skeletonData.findSlot(slotMap.name);
			if (slot == null) throw new SerializationException("Slot not found: " + slotMap.name);
			for (JsonValue timelineMap = slotMap.child; timelineMap != null; timelineMap = timelineMap.next) {
				JsonValue keyMap = timelineMap.child;
				if (keyMap == null) continue;

				int frames = timelineMap.size;
				switch (timelineMap.name) {
				case "attachment" -> {
					var timeline = new AttachmentTimeline(frames, slot.index);
					for (int frame = 0; keyMap != null; keyMap = keyMap.next, frame++)
						timeline.setFrame(frame, keyMap.getFloat("time", 0), keyMap.getString("name", null));
					timelines.add(timeline);
				}
				case "rgba" -> readColorTimeline(timelines, keyMap, new SlotRGBATimeline(frames, frames << 2, slot.index), 4);
				case "rgb" -> readColorTimeline(timelines, keyMap, new SlotRGBTimeline(frames, frames * 3, slot.index), 3);
				case "alpha" -> readTimeline(timelines, keyMap, new SlotAlphaTimeline(frames, frames, slot.index), 0, 1);
				case "blend" -> readBlendTimeline(timelines, keyMap, new SlotBlendTimeline(frames, frames, slot.index));
				case "rgba2" -> readColorTimeline(timelines, keyMap, new SlotRGBA2Timeline(frames, frames * 7, slot.index), 7);
				case "rgb2" -> readColorTimeline(timelines, keyMap, new SlotRGB2Timeline(frames, frames * 6, slot.index), 6);
				}
			}
		}

		// Group timelines.
		for (JsonValue groupMap = map.getChild("groups"); groupMap != null; groupMap = groupMap.next) {
			GroupData group = skeletonData.findGroup(groupMap.name);
			if (group == null) throw new SerializationException("Group not found: " + groupMap.name);
			for (JsonValue timelineMap = groupMap.child; timelineMap != null; timelineMap = timelineMap.next) {
				JsonValue keyMap = timelineMap.child;
				if (keyMap == null) continue;

				int frames = timelineMap.size;
				switch (timelineMap.name) {
				case "rgba" -> readColorTimeline(timelines, keyMap, new GroupRGBATimeline(frames, frames << 2, group.index), 4);
				case "rgb" -> readColorTimeline(timelines, keyMap, new GroupRGBTimeline(frames, frames * 3, group.index), 3);
				case "alpha" -> readTimeline(timelines, keyMap, new GroupAlphaTimeline(frames, frames, group.index), 0, 1);
				case "blend" -> readBlendTimeline(timelines, keyMap, new GroupBlendTimeline(frames, frames, group.index));
				case "rgba2" -> readColorTimeline(timelines, keyMap, new GroupRGBA2Timeline(frames, frames * 7, group.index), 7);
				case "rgb2" -> readColorTimeline(timelines, keyMap, new GroupRGB2Timeline(frames, frames * 6, group.index), 6);
				case "clip" -> readTimeline(timelines, keyMap, new GroupClipTimeline(frames, frames << 1, group.index),
					new float[] {0.5f, 1}, 1, -1, "threshold", "softness");
				}
			}
		}

		// Bone timelines.
		for (JsonValue boneMap = map.getChild("bones"); boneMap != null; boneMap = boneMap.next) {
			BoneData bone = skeletonData.findBone(boneMap.name);
			if (bone == null) throw new SerializationException("Bone not found: " + boneMap.name);
			for (JsonValue timelineMap = boneMap.child; timelineMap != null; timelineMap = timelineMap.next) {
				JsonValue keyMap = timelineMap.child;
				if (keyMap == null) continue;

				int frames = timelineMap.size;
				switch (timelineMap.name) {
				case "rotate" -> readTimeline(timelines, keyMap, new RotateTimeline(frames, frames, bone.index), 0, 1);
				case "translate" -> readTimeline(timelines, keyMap, //
					new TranslateTimeline(frames, frames << 1, bone.index), new float[] {0, 0}, scale, -1, "x", "y");
				case "translatex" -> readTimeline(timelines, keyMap, new TranslateXTimeline(frames, frames, bone.index), 0, scale);
				case "translatey" -> readTimeline(timelines, keyMap, new TranslateYTimeline(frames, frames, bone.index), 0, scale);
				case "scale" -> readTimeline(timelines, keyMap, //
					new ScaleTimeline(frames, frames << 1, bone.index), new float[] {1, 1}, 1, -1, "x", "y");
				case "scalex" -> readTimeline(timelines, keyMap, new ScaleXTimeline(frames, frames, bone.index), 1, 1);
				case "scaley" -> readTimeline(timelines, keyMap, new ScaleYTimeline(frames, frames, bone.index), 1, 1);
				case "shear" -> readTimeline(timelines, keyMap, //
					new ShearTimeline(frames, frames << 1, bone.index), new float[] {0, 0}, 1, -1, "x", "y");
				case "shearx" -> readTimeline(timelines, keyMap, new ShearXTimeline(frames, frames, bone.index), 0, 1);
				case "sheary" -> readTimeline(timelines, keyMap, new ShearYTimeline(frames, frames, bone.index), 0, 1);
				case "inherit" -> {
					var timeline = new InheritTimeline(frames, bone.index);
					for (int frame = 0; keyMap != null; keyMap = keyMap.next, frame++) {
						timeline.setFrame(frame, keyMap.getFloat("time", 0),
							Inherit.valueOf(keyMap.getString("inherit", Inherit.normal.name())));
					}
					timelines.add(timeline);
				}
				}
			}
		}

		// IK constraint timelines.
		for (JsonValue timelineMap = map.getChild("ik"); timelineMap != null; timelineMap = timelineMap.next) {
			JsonValue keyMap = timelineMap.child;
			if (keyMap == null) continue;
			IkConstraintData constraint = skeletonData.findConstraint(timelineMap.name, IkConstraintData.class);
			if (constraint == null) throw new SerializationException("IK constraint not found: " + timelineMap.name);
			var timeline = new IkConstraintTimeline(timelineMap.size, timelineMap.size << 1,
				skeletonData.constraints.indexOf(constraint, true));
			float time = keyMap.getFloat("time", 0);
			float mix = keyMap.getFloat("mix", 1), softness = keyMap.getFloat("softness", 0) * scale;
			for (int frame = 0, bezier = 0;; frame++) {
				timeline.setFrame(frame, time, mix, softness, keyMap.getBoolean("bendPositive", true) ? 1 : -1,
					keyMap.getBoolean("compress", false), keyMap.getBoolean("stretch", false));
				JsonValue nextMap = keyMap.next;
				if (nextMap == null) {
					timeline.shrink(bezier);
					break;
				}
				float time2 = nextMap.getFloat("time", 0);
				float mix2 = nextMap.getFloat("mix", 1), softness2 = nextMap.getFloat("softness", 0) * scale;
				JsonValue curve = keyMap.get("curve");
				if (curve != null) {
					bezier = readCurve(curve, timeline, bezier, frame, 0, time, time2, mix, mix2, 1);
					bezier = readCurve(curve, timeline, bezier, frame, 1, time, time2, softness, softness2, scale);
				}
				time = time2;
				mix = mix2;
				softness = softness2;
				keyMap = nextMap;
			}
			timelines.add(timeline);
		}

		// Transform constraint timelines.
		for (JsonValue timelineMap = map.getChild("transform"); timelineMap != null; timelineMap = timelineMap.next) {
			JsonValue keyMap = timelineMap.child;
			if (keyMap == null) continue;
			TransformConstraintData constraint = skeletonData.findConstraint(timelineMap.name, TransformConstraintData.class);
			if (constraint == null) throw new SerializationException("Transform constraint not found: " + timelineMap.name);
			readTimeline(timelines, keyMap,
				new TransformConstraintTimeline(timelineMap.size, timelineMap.size * 8,
					skeletonData.constraints.indexOf(constraint, true)),
				new float[] {1, 1, Float.NaN, 1, Float.NaN, 1, 1, 1}, 1, constraint.mapped(), "mixRotate", "mixX", "mixY",
				"mixScaleX", "mixScaleY", "mixShearY", "mixDistance", "mixDirection");
		}

		// Path constraint timelines.
		for (JsonValue constraintMap = map.getChild("path"); constraintMap != null; constraintMap = constraintMap.next) {
			PathConstraintData constraint = skeletonData.findConstraint(constraintMap.name, PathConstraintData.class);
			if (constraint == null) throw new SerializationException("Path constraint not found: " + constraintMap.name);
			int index = skeletonData.constraints.indexOf(constraint, true);
			for (JsonValue timelineMap = constraintMap.child; timelineMap != null; timelineMap = timelineMap.next) {
				JsonValue keyMap = timelineMap.child;
				if (keyMap == null) continue;

				int frames = timelineMap.size;
				switch (timelineMap.name) {
				case "position" -> {
					var timeline = new PathConstraintPositionTimeline(frames, frames, index);
					readTimeline(timelines, keyMap, timeline, 0, constraint.positionMode == PositionMode.fixed ? scale : 1);
				}
				case "spacing" -> {
					var timeline = new PathConstraintSpacingTimeline(frames, frames, index);
					readTimeline(timelines, keyMap, timeline, 0,
						constraint.spacingMode == SpacingMode.length || constraint.spacingMode == SpacingMode.fixed ? scale : 1);
				}
				case "mix" -> readTimeline(timelines, keyMap, new PathConstraintMixTimeline(frames, frames * 3, index),
					new float[] {1, 1, Float.NaN}, 1, -1, "mixRotate", "mixX", "mixY");
				}
			}
		}

		// Physics constraint timelines.
		for (JsonValue constraintMap = map.getChild("physics"); constraintMap != null; constraintMap = constraintMap.next) {
			int index = -1;
			if (!constraintMap.name.isEmpty()) {
				PhysicsConstraintData constraint = skeletonData.findConstraint(constraintMap.name, PhysicsConstraintData.class);
				if (constraint == null) throw new SerializationException("Physics constraint not found: " + constraintMap.name);
				index = skeletonData.constraints.indexOf(constraint, true);
			}
			for (JsonValue timelineMap = constraintMap.child; timelineMap != null; timelineMap = timelineMap.next) {
				JsonValue keyMap = timelineMap.child;
				if (keyMap == null) continue;

				int frames = timelineMap.size;
				CurveTimeline1 timeline;
				float defaultValue = 0;
				switch (timelineMap.name) {
				case "reset" -> {
					var resetTimeline = new PhysicsConstraintResetTimeline(frames, index);
					for (int frame = 0; keyMap != null; keyMap = keyMap.next, frame++)
						resetTimeline.setFrame(frame, keyMap.getFloat("time", 0));
					timelines.add(resetTimeline);
					continue;
				}
				case "inertia" -> timeline = new PhysicsConstraintInertiaTimeline(frames, frames, index);
				case "strength" -> timeline = new PhysicsConstraintStrengthTimeline(frames, frames, index);
				case "damping" -> timeline = new PhysicsConstraintDampingTimeline(frames, frames, index);
				case "mass" -> timeline = new PhysicsConstraintMassTimeline(frames, frames, index);
				case "wind" -> timeline = new PhysicsConstraintWindTimeline(frames, frames, index);
				case "gravity" -> timeline = new PhysicsConstraintGravityTimeline(frames, frames, index);
				case "mix" -> {
					defaultValue = 1;
					timeline = new PhysicsConstraintMixTimeline(frames, frames, index);
				}
				default -> {
					continue;
				}
				}
				readTimeline(timelines, keyMap, timeline, defaultValue, 1);
			}
		}

		// Slider timelines.
		for (JsonValue constraintMap = map.getChild("slider"); constraintMap != null; constraintMap = constraintMap.next) {
			SliderData constraint = skeletonData.findConstraint(constraintMap.name, SliderData.class);
			if (constraint == null) throw new SerializationException("Slider not found: " + constraintMap.name);
			int index = skeletonData.constraints.indexOf(constraint, true);
			for (JsonValue timelineMap = constraintMap.child; timelineMap != null; timelineMap = timelineMap.next) {
				JsonValue keyMap = timelineMap.child;
				if (keyMap == null) continue;

				int frames = timelineMap.size;
				switch (timelineMap.name) {
				case "time" -> readTimeline(timelines, keyMap, new SliderTimeline(frames, frames, index), 1, 1);
				case "mix" -> readTimeline(timelines, keyMap, new SliderMixTimeline(frames, frames, index), 1, 1);
				}
			}
		}

		// Range constraint timelines.
		for (JsonValue constraintMap = map.getChild("range"); constraintMap != null; constraintMap = constraintMap.next) {
			RangeConstraintData constraint = skeletonData.findConstraint(constraintMap.name, RangeConstraintData.class);
			if (constraint == null) throw new SerializationException("Range constraint not found: " + constraintMap.name);
			int index = skeletonData.constraints.indexOf(constraint, true);
			for (JsonValue timelineMap = constraintMap.child; timelineMap != null; timelineMap = timelineMap.next) {
				JsonValue keyMap = timelineMap.child;
				if (keyMap == null) continue;

				int frames = timelineMap.size;
				switch (timelineMap.name) {
				case "mix" -> readTimeline(timelines, keyMap, new RangeConstraintMixTimeline(frames, frames, index), 1, 1);
				case "limits" -> {
					int propertyCount = constraint.properties.size, values = 1 + (propertyCount << 1);
					var timeline = new RangeConstraintTimeline(frames, frames * values, index, propertyCount);
					var names = new String[values];
					var scales = new float[values];
					names[0] = "softness";
					scales[0] = 1;
					RangeProperty[] properties = constraint.properties.items;
					for (int i = 0, v = 1; i < propertyCount; i++, v += 2) {
						String propertyName = properties[i].name();
						names[v] = propertyName + "Min";
						names[v + 1] = propertyName + "Max";
						scales[v] = scales[v + 1] = propertyScale(propertyName, scale);
					}
					readTimeline(timelines, keyMap, timeline, names, scales);
				}
				}
			}
		}

		// Attachment timelines.
		for (JsonValue attachmentsMap = map.getChild("attachments"); attachmentsMap != null; attachmentsMap = attachmentsMap.next) {
			Skin skin = skeletonData.findSkin(attachmentsMap.name);
			if (skin == null) throw new SerializationException("Skin not found: " + attachmentsMap.name);
			for (JsonValue slotMap = attachmentsMap.child; slotMap != null; slotMap = slotMap.next) {
				SlotData slot = skeletonData.findSlot(slotMap.name);
				if (slot == null) throw new SerializationException("Attachment slot not found: " + slotMap.name);
				for (JsonValue attachmentMap = slotMap.child; attachmentMap != null; attachmentMap = attachmentMap.next) {
					Attachment attachment = skin.getAttachment(slot.index, attachmentMap.name);
					if (attachment == null) continue; // Declined by the attachment loader.
					for (JsonValue timelineMap = attachmentMap.child; timelineMap != null; timelineMap = timelineMap.next) {
						JsonValue keyMap = timelineMap.child;
						int frames = timelineMap.size;
						switch (timelineMap.name) {
						case "deform" -> {
							var vertexAttachment = (VertexAttachment)attachment;
							float[] vertices = vertexAttachment.getVertices();
							int deformLength = vertexAttachment.getDeformLength();
							int split = vertexAttachment.getUnweightedVertexCount();
							boolean unweighted = split == deformLength;

							var timeline = new DeformTimeline(frames, frames, slot.index, vertexAttachment);
							float time = keyMap.getFloat("time", 0);
							for (int frame = 0, bezier = 0;; frame++) {
								float[] deform;
								JsonValue verticesValue = keyMap.get("vertices");
								if (verticesValue == null) {
									if (unweighted)
										deform = vertices;
									else {
										deform = new float[deformLength];
										System.arraycopy(vertices, 0, deform, 0, split);
									}
								} else {
									deform = new float[deformLength];
									int start = keyMap.getInt("offset", 0);
									System.arraycopy(verticesValue.asFloatArray(), 0, deform, start, verticesValue.size);
									if (scale != 1) {
										for (int i = start, n = i + verticesValue.size; i < n; i++)
											deform[i] *= scale;
									}
									for (int i = 0; i < split; i++)
										deform[i] += vertices[i];
								}

								timeline.setFrame(frame, time, deform);
								JsonValue nextMap = keyMap.next;
								if (nextMap == null) {
									timeline.shrink(bezier);
									break;
								}
								float time2 = nextMap.getFloat("time", 0);
								JsonValue curve = keyMap.get("curve");
								if (curve != null) bezier = readCurve(curve, timeline, bezier, frame, 0, time, time2, 0, 1, 1);
								time = time2;
								keyMap = nextMap;
							}
							timelines.add(timeline);
						}
						case "scissor" -> readTimeline(timelines, keyMap,
							new ScissorTimeline(frames, frames << 1, slot.index, (ScissorAttachment)attachment), new float[] {0, 0},
							scale, -1, "width", "height");
						case "sequence" -> {
							var timeline = new SequenceTimeline(frames, slot.index, attachment);
							float lastDelay = 0;
							for (int frame = 0; keyMap != null; keyMap = keyMap.next, frame++) {
								float delay = keyMap.getFloat("delay", lastDelay);
								timeline.setFrame(frame, keyMap.getFloat("time", 0),
									SequenceMode.valueOf(keyMap.getString("mode", "hold")), keyMap.getInt("index", 0), delay);
								lastDelay = delay;
							}
							timelines.add(timeline);
						}
						case "styles" -> {
							var shape = (ShapeAttachment)attachment;
							for (JsonValue styleMap = timelineMap.child; styleMap != null; styleMap = styleMap.next) {
								Style style = shape.findStyle(styleMap.name);
								if (style == null) throw new SerializationException("Style not found: " + styleMap.name);
								for (JsonValue propMap = styleMap.child; propMap != null; propMap = propMap.next) {
									keyMap = propMap.child;
									if (keyMap == null) continue;
									int frameCount = propMap.size;
									switch (propMap.name) {
									case "visible" -> {
										var timeline = new StyleBoolTimeline(frameCount, slot.index, shape,
											styleBlockIndex(shape, style.getBlockIndex() + Style.VISIBLE, 1));
										for (int frame = 0; keyMap != null; keyMap = keyMap.next, frame++)
											timeline.setFrame(frame, keyMap.getFloat("time", 0), keyMap.getBoolean("value", true));
										timelines.add(timeline);
									}
									case "color" -> readColorTimeline(timelines, keyMap, new StyleColorTimeline(frameCount,
										frameCount << 2, slot.index, shape, styleBlockIndex(shape, style.getBlockIndex() + Style.R, 4)), 4);
									case "gradient" -> {
										int blockIndex = group(style, style.getBlockGradient(), "gradient") + Style.GRADIENT_STOPS;
										int count = style.getGradient().getStops().length;
										blockIndex = styleBlockIndex(shape, blockIndex, count);
										readStyleArrayTimeline(timelines, keyMap,
											new StyleArrayTimeline(frameCount, frameCount, slot.index, shape, blockIndex, count), 0);
									}
									case "dashPattern" -> {
										Stroke stroke = stroke(style);
										if (stroke.getDash() == null)
											throw new SerializationException("Stroke has no dash: " + style.getName());
										int count = stroke.getDash().getPattern().length;
										int blockIndex = styleBlockIndex(shape, stroke.getBlockDash() + Stroke.DASH_PATTERN, count);
										var timeline = new StyleArrayTimeline(frameCount, frameCount, slot.index, shape, blockIndex, count);
										readStyleArrayTimeline(timelines, keyMap, timeline, count);
									}
									case "taper" -> {
										Stroke stroke = stroke(style);
										if (stroke.getTaper() == null)
											throw new SerializationException("Stroke has no taper: " + style.getName());
										int count = Stroke.TAPER_END_EASE + 1;
										int blockIndex = styleBlockIndex(shape, stroke.getBlockTaper(), count);
										var timeline = new StyleArrayTimeline(frameCount, frameCount, slot.index, shape, blockIndex, count);
										readStyleArrayTimeline(timelines, keyMap, timeline,
											stroke.getTaper().getRelative() ? 0 : Stroke.TAPER_END_LENGTH + 1);
									}
									case "sequenceIndex" -> {
										int blockIndex = group(style, style.getBlockTexture(), "texture") + Style.TEXTURE_SEQUENCE;
										var timeline = new StyleSequenceTimeline(frameCount, slot.index, shape,
											styleBlockIndex(shape, blockIndex, 1));
										float lastDelay = 0;
										for (int frame = 0; keyMap != null; keyMap = keyMap.next, frame++) {
											float delay = keyMap.getFloat("delay", lastDelay);
											timeline.setFrame(frame, keyMap.getFloat("time", 0),
												SequenceMode.valueOf(keyMap.getString("mode", "hold")), keyMap.getInt("index", 0), delay);
											lastDelay = delay;
										}
										timelines.add(timeline);
									}
									default -> {
										int blockIndex;
										float valueScale = 1, defaultValue = 0;
										switch (propMap.name) {
										case "width" -> {
											blockIndex = stroke(style).getBlockIndex() + Stroke.WIDTH;
											valueScale = scale;
										}
										case "miterLimit" -> blockIndex = stroke(style).getBlockIndex() + Stroke.MITER_LIMIT;
										case "dashPhase" -> {
											blockIndex = group(style, stroke(style).getBlockDash(), "dash") + Stroke.DASH_PHASE;
											valueScale = scale;
										}
										case "trimStart" -> blockIndex = group(style, style.getBlockTrim(), "trim") + Style.TRIM_START;
										case "trimEnd" -> {
											blockIndex = group(style, style.getBlockTrim(), "trim") + Style.TRIM_END;
											defaultValue = 1;
										}
										case "trimOffset" -> blockIndex = group(style, style.getBlockTrim(), "trim") + Style.TRIM_OFFSET;
										case "featherStrength" -> {
											blockIndex = group(style, style.getBlockFeather(), "feather");
											valueScale = scale;
										}
										case "gradientOffset" ->
											blockIndex = group(style, style.getBlockGradient(), "gradient") + Style.GRADIENT_OFFSET;
										case "textureOffsetX" ->
											blockIndex = group(style, style.getBlockTexture(), "texture") + Style.TEXTURE_OFFSET_X;
										case "textureOffsetY" ->
											blockIndex = group(style, style.getBlockTexture(), "texture") + Style.TEXTURE_OFFSET_Y;
										default -> throw new SerializationException("Invalid style property: " + propMap.name);
										}
										blockIndex = styleBlockIndex(shape, blockIndex, 1);
										var timeline = new StyleTimeline1(frameCount, frameCount, slot.index, shape, blockIndex);
										readTimeline(timelines, keyMap, timeline, defaultValue, valueScale);
									}
									}
								}
							}
						}
						}
					}
				}
			}
		}

		// Draw order timeline.
		JsonValue drawOrderMap = map.get("drawOrder");
		if (drawOrderMap != null) {
			var timeline = new DrawOrderTimeline(drawOrderMap.size);
			int slotCount = skeletonData.slots.size, frame = 0;
			for (JsonValue keyMap = drawOrderMap.child; keyMap != null; keyMap = keyMap.next, frame++)
				timeline.setFrame(frame, keyMap.getFloat("time", 0), readDrawOrder(skeletonData, keyMap, slotCount, null));
			timelines.add(timeline);
		}

		// Draw order folder timelines.
		JsonValue drawOrderFoldersMap = map.get("drawOrderFolder");
		if (drawOrderFoldersMap != null) {
			for (JsonValue timelineMap = drawOrderFoldersMap.child; timelineMap != null; timelineMap = timelineMap.next) {
				JsonValue slotEntry = timelineMap.get("slots");
				var folderSlots = new int[slotEntry.size];
				int ii = 0;
				for (slotEntry = slotEntry.child; slotEntry != null; slotEntry = slotEntry.next, ii++) {
					SlotData slot = skeletonData.findSlot(slotEntry.asString());
					if (slot == null) throw new SerializationException("Draw order folder slot not found: " + slotEntry.asString());
					folderSlots[ii] = slot.index;
				}

				JsonValue keyMap = timelineMap.get("keys");
				var timeline = new DrawOrderFolderTimeline(keyMap.size, folderSlots, skeletonData.slots.size);
				int frame = 0;
				for (keyMap = keyMap.child; keyMap != null; keyMap = keyMap.next, frame++)
					timeline.setFrame(frame, keyMap.getFloat("time", 0),
						readDrawOrder(skeletonData, keyMap, folderSlots.length, folderSlots));
				timelines.add(timeline);
			}
		}

		// Event timeline.
		JsonValue eventsMap = map.get("events");
		if (eventsMap != null) {
			var timeline = new EventTimeline(eventsMap.size);
			int frame = 0;
			for (JsonValue keyMap = eventsMap.child; keyMap != null; keyMap = keyMap.next, frame++) {
				EventData data = skeletonData.findEvent(keyMap.getString("name"));
				if (data == null) throw new SerializationException("Event not found: " + keyMap.getString("name"));
				Event setup = data.setupPose;
				var event = new Event(keyMap.getFloat("time", 0), data);
				event.intValue = keyMap.getInt("int", setup.intValue);
				event.floatValue = keyMap.getFloat("float", setup.floatValue);
				event.stringValue = keyMap.getString("string", setup.stringValue);
				if (event.data.audioPath != null) {
					event.volume = keyMap.getFloat("volume", setup.volume);
					event.balance = keyMap.getFloat("balance", setup.balance);
				}
				timeline.setFrame(frame, event);
			}
			timelines.add(timeline);
		}

		timelines.shrink();
		float duration = 0;
		Timeline[] items = timelines.items;
		for (int i = 0, n = timelines.size; i < n; i++)
			duration = Math.max(duration, items[i].getDuration());

		Animation animation = new Animation(name);
		animation.setTimelines(timelines);
		animation.setDuration(duration);

		String color = map.getString("color", null);
		if (color != null) Color.valueOf(color, animation.color);

		skeletonData.animations.add(animation);
	}

	/** @param scaled The number of leading values that are lengths, scaled by the skeleton scale. */
	private void readStyleArrayTimeline (Array<Timeline> timelines, JsonValue keyMap, StyleArrayTimeline timeline, int scaled) {
		float scale = this.scale, time = keyMap.getFloat("time", 0);
		for (int frame = 0, bezier = 0;; frame++) {
			float[] values = keyMap.require("values").asFloatArray();
			if (scale != 1) {
				for (int i = 0; i < scaled; i++)
					values[i] *= scale;
			}
			timeline.setFrame(frame, time, values);
			JsonValue nextMap = keyMap.next;
			if (nextMap == null) {
				timeline.shrink(bezier);
				break;
			}
			float time2 = nextMap.getFloat("time", 0);
			JsonValue curve = keyMap.get("curve");
			if (curve != null) bezier = readCurve(curve, timeline, bezier, frame, 0, time, time2, 0, 1, 1);
			time = time2;
			keyMap = nextMap;
		}
		timelines.add(timeline);
	}

	private void readColorTimeline (Array<Timeline> timelines, JsonValue keyMap, CurveTimeline timeline, int n) {
		float[] frames = timeline.frames;
		int entries = n + 1;
		frames[0] = keyMap.getFloat("time", 0);
		color(keyMap, frames, 1, n);
		for (int frame = 0, f = 0, bezier = 0;; frame++, f += entries) {
			JsonValue nextMap = keyMap.next;
			if (nextMap == null) {
				timeline.shrink(bezier);
				break;
			}
			int nf = f + entries;
			frames[nf] = nextMap.getFloat("time", 0);
			color(nextMap, frames, nf + 1, n);
			JsonValue curve = keyMap.get("curve");
			if (curve != null) {
				float time = frames[f], time2 = frames[nf];
				for (int i = 1; i <= n; i++)
					bezier = readCurve(curve, timeline, bezier, frame, i - 1, time, time2, frames[f + i], frames[nf + i], 1);
			}
			keyMap = nextMap;
		}
		timelines.add(timeline);
	}

	private void readBlend (JsonValue map, BlendPose pose) {
		pose.setBlendMode(BlendMode.valueOf(map.getString("blend", BlendMode.normal.name())));
		pose.setBlendFallback(BlendMode.valueOf(map.getString("blendFallback", BlendMode.normal.name())));
		pose.blendSpill = map.getBoolean("blendSpill", false);
		pose.blendAmount = map.getFloat("blendAmount", 1);
	}

	private void readBlendTimeline (Array<Timeline> timelines, JsonValue keyMap, BlendTimeline timeline) {
		float time = keyMap.getFloat("time", 0), amount = keyMap.getFloat("amount", 1);
		for (int frame = 0, bezier = 0;; frame++) {
			timeline.setFrame(frame, time, BlendMode.valueOf(keyMap.getString("mode", BlendMode.normal.name())),
				BlendMode.valueOf(keyMap.getString("fallback", BlendMode.normal.name())), keyMap.getBoolean("spill", false), amount);
			JsonValue nextMap = keyMap.next;
			if (nextMap == null) {
				timeline.shrink(bezier);
				break;
			}
			float time2 = nextMap.getFloat("time", 0), amount2 = nextMap.getFloat("amount", 1);
			JsonValue curve = keyMap.get("curve");
			if (curve != null) bezier = readCurve(curve, timeline, bezier, frame, 0, time, time2, amount, amount2, 1);
			time = time2;
			amount = amount2;
			keyMap = nextMap;
		}
		timelines.add(timeline);
	}

	private void readTimeline (Array<Timeline> timelines, JsonValue keyMap, CurveTimeline1 timeline, float defaultValue,
		float scale) {
		readTimeline(timelines, keyMap, timeline, new float[] {defaultValue}, scale, -1, "value");
	}

	private void readTimeline (Array<Timeline> timelines, JsonValue keyMap, CurveTimeline timeline, float[] defaults, float scale,
		int mapped, String... names) {
		float[] frames = timeline.frames;
		int n = names.length, entries = n + 1;
		frames[0] = keyMap.getFloat("time", 0);
		values(keyMap, frames, 1, names, defaults, scale, mapped);
		for (int frame = 0, f = 0, bezier = 0;; frame++, f += entries) {
			JsonValue nextMap = keyMap.next;
			if (nextMap == null) {
				timeline.shrink(bezier);
				break;
			}
			int nf = f + entries;
			frames[nf] = nextMap.getFloat("time", 0);
			values(nextMap, frames, nf + 1, names, defaults, scale, mapped);
			JsonValue curve = keyMap.get("curve");
			if (curve != null) {
				float time = frames[f], time2 = frames[nf];
				for (int i = 1, index = 0; i <= n; i++) {
					if ((mapped & 1 << i - 1) != 0) {
						bezier = readCurve(curve, timeline, bezier, frame, i - 1, index++, time, time2, frames[f + i], frames[nf + i],
							scale);
					} else if (!curve.isString()) //
						timeline.setBezier(bezier++, frame, i - 1, time, 0, time, 0, time2, 0, time2, 0);
				}
			}
			keyMap = nextMap;
		}
		timelines.add(timeline);
	}

	/** Reads a timeline with a scale for each value. Missing values are 0. */
	private void readTimeline (Array<Timeline> timelines, JsonValue keyMap, CurveTimeline timeline, String[] names,
		float[] scales) {
		float[] frames = timeline.frames;
		int n = names.length, entries = n + 1;
		int f = 0;
		for (JsonValue entry = keyMap; entry != null; entry = entry.next, f += entries) {
			frames[f] = entry.getFloat("time", 0);
			for (int i = 0; i < n; i++)
				frames[f + 1 + i] = entry.getFloat(names[i], 0) * scales[i];
		}
		int bezier = 0;
		f = 0;
		for (int frame = 0; keyMap.next != null; keyMap = keyMap.next, frame++, f += entries) {
			JsonValue curve = keyMap.get("curve");
			if (curve == null) continue;
			float time = frames[f], time2 = frames[f + entries];
			for (int i = 1; i <= n; i++) {
				bezier = readCurve(curve, timeline, bezier, frame, i - 1, time, time2, frames[f + i], frames[f + entries + i],
					scales[i - 1]);
			}
		}
		timeline.shrink(bezier);
		timelines.add(timeline);
	}

	private @Null int[] readDrawOrder (SkeletonData skeletonData, JsonValue keyMap, int slotCount, @Null int[] folderSlots) {
		JsonValue changes = keyMap.get("offsets");
		if (changes == null) return null; // Setup draw order.
		var drawOrder = new int[slotCount];
		Arrays.fill(drawOrder, -1);
		var unchanged = new int[slotCount - changes.size];
		int originalIndex = 0, unchangedIndex = 0;
		for (JsonValue offsetMap = changes.child; offsetMap != null; offsetMap = offsetMap.next) {
			SlotData slot = skeletonData.findSlot(offsetMap.getString("slot"));
			if (slot == null) throw new SerializationException("Draw order slot not found: " + offsetMap.getString("slot"));
			int index;
			if (folderSlots == null)
				index = slot.index;
			else {
				index = -1;
				for (int i = 0; i < slotCount; i++) {
					if (folderSlots[i] == slot.index) {
						index = i;
						break;
					}
				}
				if (index == -1) throw new SerializationException("Slot not in folder: " + offsetMap.getString("slot"));
			}
			// Collect unchanged items.
			while (originalIndex != index)
				unchanged[unchangedIndex++] = originalIndex++;
			// Set changed items.
			drawOrder[originalIndex + offsetMap.getInt("offset")] = originalIndex++;
		}
		// Collect remaining unchanged items.
		while (originalIndex < slotCount)
			unchanged[unchangedIndex++] = originalIndex++;
		// Fill in unchanged items.
		for (int i = slotCount - 1; i >= 0; i--)
			if (drawOrder[i] == -1) drawOrder[i] = unchanged[--unchangedIndex];
		return drawOrder;
	}

	int readCurve (JsonValue curve, CurveTimeline timeline, int bezier, int frame, int value, float time1, float time2,
		float value1, float value2, float scale) {
		return readCurve(curve, timeline, bezier, frame, value, value, time1, time2, value1, value2, scale);
	}

	/** @param index The curve's index in the curve array. */
	int readCurve (JsonValue curve, CurveTimeline timeline, int bezier, int frame, int value, int index, float time1, float time2,
		float value1, float value2, float scale) {
		if (curve.isString()) {
			if (curve.asString().equals("stepped")) timeline.setStepped(frame);
			return bezier;
		}
		curve = curve.get(index << 2);
		float cx1 = curve.asFloat();
		curve = curve.next;
		float cy1 = curve.asFloat() * scale;
		curve = curve.next;
		float cx2 = curve.asFloat();
		curve = curve.next;
		float cy2 = curve.asFloat() * scale;
		timeline.setBezier(bezier, frame, value, time1, value1, cx1, cy1, cx2, cy2, time2, value2);
		return bezier + 1;
	}

	static void addTimelineSlot (Attachment source, int slotIndex) {
		int[] slots = source.getTimelineSlots();
		for (int existing : slots)
			if (existing == slotIndex) return;
		int[] newSlots = Arrays.copyOf(slots, slots.length + 1);
		newSlots[slots.length] = slotIndex;
		source.setTimelineSlots(newSlots);
	}

	/** Throws when shape data is out of range: contours, control length, contour lists, style bones, anchors, or a style block
	 * over the timeline block index limit. Rendering doesn't check them. */
	static private void validateShape (ShapeAttachment shape, SkeletonData skeletonData) {
		String name = shape.getName();
		int[] shapeContours = shape.getContours();
		int count = shapeContours.length, controlLength = shape.getControlLength(), length = shape.getWorldVerticesLength();
		if (controlLength < 0 || (controlLength & 1) != 0 || controlLength > length)
			throw new SerializationException("Invalid control length: " + controlLength + ", shape: " + name);
		for (int i = 0, previous = -1; i < count; i++) {
			int start = shapeContours[i] >> 1;
			if (start <= previous || (start & 1) != 0 || start >= controlLength)
				throw new SerializationException("Invalid contour: " + shapeContours[i] + ", shape: " + name);
			previous = start;
		}
		Array<Style> styles = shape.getStyles();
		for (int i = 0, n = styles.size; i < n; i++) {
			Style style = styles.get(i);
			int[] contours = style.getContours();
			if (contours != null) {
				int invalid = invalidContour(contours, count);
				if (invalid != -1) throw new SerializationException(
					"Invalid style contour: " + contours[invalid] + ", style: " + style.getName() + ", shape: " + name);
			}
			int bone = style.getBone();
			if (bone < -1 || bone >= skeletonData.bones.size)
				throw new SerializationException("Invalid style bone: " + bone + ", style: " + style.getName() + ", shape: " + name);
			Paint gradient = style.getGradient();
			if (gradient != null)
				validateAnchor(gradient.getAnchor(), gradient.getType() == PaintType.focalRadial ? 6 : 4, length, style, name);
			Paint texture = style.getTexture();
			if (texture != null) validateAnchor(texture.getAnchor(), 6, length, style, name);
			Feather feather = style.getFeather();
			if (feather != null) validateAnchor(feather.getAnchor(), 4, length, style, name);
		}
		if (shape.getSetupBlock().length > 32768) // Timeline property IDs keep 15 bits of block indices.
			throw new SerializationException("Style block too large: " + shape.getSetupBlock().length + ", shape: " + name);
		int[] rigid = shape.getRigidContours();
		if (rigid != null) {
			int invalid = invalidContour(rigid, count);
			if (invalid != -1)
				throw new SerializationException("Invalid rigid contour: " + rigid[invalid] + ", shape: " + shape.getName());
		}
		int[] split = shape.getSplitContours();
		if (split != null) {
			int invalid = invalidContour(split, count);
			if (invalid != -1)
				throw new SerializationException("Invalid split contour: " + split[invalid] + ", shape: " + shape.getName());
		}
	}

	static private void validateAnchor (int anchor, int floats, int length, Style style, String name) {
		if (anchor < 0 || (anchor & 1) != 0 || anchor + floats > length)
			throw new SerializationException("Invalid anchor: " + anchor + ", style: " + style.getName() + ", shape: " + name);
	}

	static private int styleBlockIndex (ShapeAttachment shape, int blockIndex, int count) {
		if (blockIndex < 0 || blockIndex + count > shape.getSetupBlock().length)
			throw new SerializationException("Invalid style timeline block index: " + blockIndex + ", shape: " + shape.getName());
		return blockIndex;
	}

	/** Returns the index of the first entry that isn't ascending, unique, and below the count, else -1. */
	static private int invalidContour (int[] contours, int count) {
		for (int i = 0, previous = -1; i < contours.length; i++) {
			int c = contours[i];
			if (c <= previous || c >= count) return i;
			previous = c;
		}
		return -1;
	}

	static private int group (Style style, int blockIndex, String name) {
		if (blockIndex == -1) throw new SerializationException("Style has no " + name + ": " + style.getName());
		return blockIndex;
	}

	static private Stroke stroke (Style style) {
		if (!(style instanceof Stroke stroke)) throw new SerializationException("Style is not a stroke: " + style.getName());
		return stroke;
	}

	static private void color (JsonValue keyMap, float[] frames, int f, int n) {
		if (n > 4) {
			hex(keyMap.getString("light"), frames, f, n - 3);
			hex(keyMap.getString("dark"), frames, f + n - 3, 3);
		} else
			hex(keyMap.getString("color"), frames, f, n);
	}

	static private void hex (String color, float[] frames, int f, int n) {
		for (int i = 0, c = 0; i < n; i++, c += 2)
			frames[f + i] = Integer.parseInt(color.substring(c, c + 2), 16) / 255f;
	}

	static private void values (JsonValue keyMap, float[] frames, int f, String[] names, float[] defaults, float scale,
		int mapped) {
		for (int i = 0, n = names.length; i < n; i++) {
			if ((mapped & 1 << i) == 0) continue;
			float defaultValue = defaults[i];
			if (Float.isNaN(defaultValue)) // Previous value, eg mixY defaults to mixX, or 1 when the previous isn't mapped.
				defaultValue = (mapped & 1 << i - 1) != 0 ? frames[f + i - 1] : 1;
			frames[f + i] = keyMap.getFloat(names[i], defaultValue) * scale;
		}
	}

	static class LinkedMesh {
		String source, skin;
		int slotIndex, sourceIndex;
		MeshAttachment mesh;
		boolean inheritTimelines;

		public LinkedMesh (MeshAttachment mesh, String skin, int slotIndex, int sourceIndex, String source,
			boolean inheritTimelines) {
			this.mesh = mesh;
			this.skin = skin;
			this.slotIndex = slotIndex;
			this.sourceIndex = sourceIndex;
			this.source = source;
			this.inheritTimelines = inheritTimelines;
		}
	}

	static class LinkedShape {
		String source, skin;
		int slotIndex, sourceIndex;
		ShapeAttachment shape;
		boolean inheritTimelines;

		public LinkedShape (ShapeAttachment shape, String skin, int slotIndex, int sourceIndex, String source,
			boolean inheritTimelines) {
			this.shape = shape;
			this.skin = skin;
			this.slotIndex = slotIndex;
			this.sourceIndex = sourceIndex;
			this.source = source;
			this.inheritTimelines = inheritTimelines;
		}
	}
}
