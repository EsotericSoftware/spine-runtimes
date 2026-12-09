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

#include <spine/SkeletonBinary.h>

#include <spine/Animation.h>
#include <spine/ArrayUtils.h>
#include <spine/Atlas.h>
#include <spine/Attachment.h>
#include <spine/AttachmentLoader.h>
#include <spine/AttachmentTimeline.h>
#include <spine/AttachmentType.h>
#include <spine/BlendTimeline.h>
#include <spine/BoneData.h>
#include <spine/BonePose.h>
#include <spine/BoundingBoxAttachment.h>
#include <spine/ClippingAttachment.h>
#include <spine/ColorTimeline.h>
#include <spine/CurveTimeline.h>
#include <spine/DeformTimeline.h>
#include <spine/DrawOrderFolderTimeline.h>
#include <spine/DrawOrderTimeline.h>
#include <spine/Event.h>
#include <spine/EventData.h>
#include <spine/EventTimeline.h>
#include <spine/Feather.h>
#include <spine/Fill.h>
#include <spine/GroupClipTimeline.h>
#include <spine/GroupData.h>
#include <spine/GroupPose.h>
#include <spine/IkConstraintData.h>
#include <spine/IkConstraintTimeline.h>
#include <spine/InheritTimeline.h>
#include <spine/LinkedMesh.h>
#include <spine/MeshAttachment.h>
#include <spine/Paint.h>
#include <spine/PathAttachment.h>
#include <spine/PathConstraintData.h>
#include <spine/PathConstraintMixTimeline.h>
#include <spine/PathConstraintPose.h>
#include <spine/PathConstraintPositionTimeline.h>
#include <spine/PathConstraintSpacingTimeline.h>
#include <spine/PhysicsConstraintData.h>
#include <spine/PhysicsConstraintTimeline.h>
#include <spine/PointAttachment.h>
#include <spine/RangeConstraintData.h>
#include <spine/RangeConstraintPose.h>
#include <spine/RangeConstraintTimeline.h>
#include <spine/RegionAttachment.h>
#include <spine/RotateTimeline.h>
#include <spine/ScaleTimeline.h>
#include <spine/ScissorAttachment.h>
#include <spine/ScissorTimeline.h>
#include <spine/SequenceTimeline.h>
#include <spine/ShapeAttachment.h>
#include <spine/ShearTimeline.h>
#include <spine/SkeletonData.h>
#include <spine/Skin.h>
#include <spine/SliderData.h>
#include <spine/SliderMixTimeline.h>
#include <spine/SliderPose.h>
#include <spine/SliderTimeline.h>
#include <spine/SlotData.h>
#include <spine/Stroke.h>
#include <spine/Style.h>
#include <spine/StyleTimeline.h>
#include <spine/TransformConstraintData.h>
#include <spine/TransformConstraintTimeline.h>
#include <spine/TranslateTimeline.h>
#include <spine/Trim.h>
#include <spine/VertexAttachment.h>
#include <spine/VertexSource.h>

#include <stdio.h>

using namespace spine;

/// Returns the enum value, or 0 and sets the overflow flag if it is out of range: the reference runtime throws.
template<typename Input>
static int readEnum(Input &input, int value, int max) {
	if (value >= 0 && value <= max) return value;
	input.overflow = true;
	input.cursor = input.end;
	return 0;
}

/// Reads an index into the array. An invalid index sets the overflow flag and gives NULL: the reference runtime throws.
template<typename Input, typename T>
static T *readIndexed(Input &input, Array<T *> &array) {
	int index = input.readInt(true);
	if (index < 0 || index >= (int) array.size()) {
		input.overflow = true;
		input.cursor = input.end;
		return NULL;
	}
	return array[index];
}

/// Reads a frame or bezier count. Counts larger than the remaining bytes can't be valid: they set the overflow flag and give 0.
int SkeletonBinary::readCount(DataInput &input) {
	int count = input.readInt(true);
	if (count < 0 || (size_t) count > (size_t) (input.end - input.cursor)) {
		input.overflow = true;
		input.cursor = input.end;
		return 0;
	}
	return count;
}

#define BINARY_ERROR(message, value)                                                                                                                 \
	do {                                                                                                                                             \
		setError(message, value);                                                                                                                    \
		return 0;                                                                                                                                    \
	} while (0)

/// Mirrors libgdx Color.rgb888ToColor, which leaves alpha unchanged, on a new Color (alpha 0).
static void darkColor(Color &color, int value) {
	color.a = 0;
	unsigned int rgb = (unsigned int) value;
	color.r = ((rgb & 0xff0000) >> 16) / 255.0f;
	color.g = ((rgb & 0x00ff00) >> 8) / 255.0f;
	color.b = (rgb & 0x0000ff) / 255.0f;
}

static FromProperty *fromProperty(int type, float scale, float &propertyScale) {
	propertyScale = 1;
	switch (type) {
		case 0:
			return new (__FILE__, __LINE__) FromRotate();
		case 1:
			propertyScale = scale;
			return new (__FILE__, __LINE__) FromX();
		case 2:
			propertyScale = scale;
			return new (__FILE__, __LINE__) FromY();
		case 3:
			return new (__FILE__, __LINE__) FromScaleX();
		case 4:
			return new (__FILE__, __LINE__) FromScaleY();
		case 5:
			return new (__FILE__, __LINE__) FromShearY();
		case 6:
			propertyScale = scale;
			return new (__FILE__, __LINE__) FromDistance();
		case 7:
			return new (__FILE__, __LINE__) FromDirection();
		default:
			return NULL;
	}
}

static ToProperty *toProperty(int type, float scale, float &propertyScale) {
	propertyScale = 1;
	switch (type) {
		case 0:
			return new (__FILE__, __LINE__) ToRotate();
		case 1:
			propertyScale = scale;
			return new (__FILE__, __LINE__) ToX();
		case 2:
			propertyScale = scale;
			return new (__FILE__, __LINE__) ToY();
		case 3:
			return new (__FILE__, __LINE__) ToScaleX();
		case 4:
			return new (__FILE__, __LINE__) ToScaleY();
		case 5:
			return new (__FILE__, __LINE__) ToShearY();
		case 6:
			propertyScale = scale;
			return new (__FILE__, __LINE__) ToDistance();
		case 7:
			return new (__FILE__, __LINE__) ToDirection();
		default:
			return NULL;
	}
}

SkeletonBinary::SkeletonBinary(Atlas &atlas) : SkeletonLoader(atlas), _error() {
}

SkeletonBinary::SkeletonBinary(AttachmentLoader &attachmentLoader, bool ownsLoader) : SkeletonLoader(attachmentLoader, ownsLoader), _error() {
}

SkeletonBinary::~SkeletonBinary() {
	ArrayUtils::deleteElements(_linkedMeshes);
	ArrayUtils::deleteElements(_linkedShapes);
}

void SkeletonBinary::setError(const String &message, const String &value) {
	if (failed()) return;// Keep the first error.
	_error = String(message).append(value);
	if (_error.length() == 0) _error = "Error reading binary skeleton data.";
}

SkeletonData *SkeletonBinary::readSkeletonDataFile(const String &path) {
	_error = "";
	int length;
	const char *binary = SpineExtension::readFile(path.buffer(), &length);
	if (length == 0 || !binary) {
		setError("Unable to read skeleton file: ", path);
		return NULL;
	}

	SkeletonData *skeletonData = readSkeletonData((unsigned char *) binary, length);
	SpineExtension::free(binary, __FILE__, __LINE__);

	if (skeletonData) {
		// Name without extension.
		int lastSlash = path.lastIndexOf('/');
		int lastBackslash = path.lastIndexOf('\\');
		int start = 0;
		if (lastSlash != -1) start = lastSlash + 1;
		if (lastBackslash != -1 && lastBackslash > start) start = lastBackslash + 1;
		int lastDot = path.lastIndexOf('.');
		if (lastDot != -1 && lastDot > start)
			skeletonData->_name = path.substring(start, lastDot - start);
		else
			skeletonData->_name = path.substring(start);
	}
	return skeletonData;
}

SkeletonData *SkeletonBinary::readSkeletonData(const unsigned char *binary, const int length) {
	_error = "";
	_attachmentLoader->clearError();
	if (binary == NULL || length <= 0) {
		setError("Unable to read skeleton data.", "");
		return NULL;
	}

	ArrayUtils::deleteElements(_linkedMeshes);
	ArrayUtils::deleteElements(_linkedShapes);

	SkeletonData *skeletonData = new (__FILE__, __LINE__) SkeletonData();
	DataInput input(skeletonData, binary, length);
	bool success = readSkeletonData(input, skeletonData);
	ArrayUtils::deleteElements(_linkedMeshes);
	ArrayUtils::deleteElements(_linkedShapes);
	if (input.overflow && !failed()) setError("Unexpected end of binary skeleton data.", "");
	if (!success || failed()) {
		if (!failed()) setError("Error reading binary skeleton data.", "");
		if (skeletonData->_version.length() > 0) _error = String(_error).append(", version: ").append(skeletonData->_version);
		delete skeletonData;
		return NULL;
	}
	return skeletonData;
}

bool SkeletonBinary::readSkeletonData(DataInput &input, SkeletonData *skeletonData) {
	float scale = _scale;

	long long hash = input.readLong();
	if (hash == 0)
		skeletonData->_hash = "";
	else {
		char buffer[32];
		snprintf(buffer, 32, "%lld", hash);
		skeletonData->_hash = buffer;
	}
	skeletonData->_version.own(input.readString());
	if (!checkVersion(skeletonData->_version)) {
		String version = skeletonData->_version;
		skeletonData->_version = "";
		BINARY_ERROR(String("Skeleton data exported by Spine ").append(version),
					 " is incompatible with this runtime, which requires Spine 5.0 exports.");
	}
	skeletonData->_x = input.readFloat();
	skeletonData->_y = input.readFloat();
	skeletonData->_width = input.readFloat();
	skeletonData->_height = input.readFloat();
	skeletonData->_referenceScale = input.readFloat() * scale;

	bool nonessential = input.readBoolean();
	if (nonessential) {
		skeletonData->_fps = input.readFloat();
		skeletonData->_imagesPath.own(input.readString());
		skeletonData->_audioPath.own(input.readString());
		input.skip(2);// Editor only: images and audio enabled.
	}

	int n;

	// Strings.
	Array<char *> &strings = skeletonData->_strings.setSize(n = readCount(input), NULL);
	for (int i = 0; i < n && !input.overflow; i++) strings[i] = input.readString();
	if (input.overflow) return false;

	// Bones.
	Array<BoneData *> &bones = skeletonData->_bones.setSize(n = readCount(input), NULL);
	for (int i = 0; i < n; i++) {
		if (input.overflow) return false;
		String name(input.readString(), true);
		BoneData *parent = i == 0 ? NULL : readIndexed(input, bones);
		BoneData *data = new (__FILE__, __LINE__) BoneData(i, name, parent);
		bones[i] = data;
		BonePose &setup = data->_setupPose;
		setup._rotation = input.readFloat();
		setup._x = input.readFloat() * scale;
		setup._y = input.readFloat() * scale;
		setup._scaleX = input.readFloat();
		setup._scaleY = input.readFloat();
		setup._shearX = input.readFloat();
		setup._shearY = input.readFloat();
		setup._inherit = (Inherit) readEnum(input, input.readByte(), Inherit_NoScaleOrReflection);
		data->_length = input.readFloat() * scale;
		data->_skinRequired = input.readBoolean();
		if (nonessential) {
			Color::rgba8888ToColor(data->getColor(), input.readInt());
			data->_icon.own(input.readString());
			data->_iconSize = input.readFloat();
			data->_iconRotation = input.readFloat();
			data->_visible = input.readBoolean();
		}
	}

	// Groups.
	Array<GroupData *> &groups = skeletonData->_groups.setSize(n = readCount(input), NULL);
	for (int i = 0; i < n; i++) {
		if (input.overflow) return false;
		GroupData *data = new (__FILE__, __LINE__) GroupData(i, String(input.readString(), true));
		groups[i] = data;
		int flags = input.readByte();
		data->_combine = (flags & 1) != 0;
		if ((flags & 2) != 0) Color::rgba8888ToColor(data->_setupPose._color, input.readInt());
		if ((flags & 4) != 0) {
			darkColor(data->_setupPose._darkColor, input.readInt());
			data->_setupPose._hasDarkColor = true;
		}
		data->_clipInverse = (flags & 8) != 0;
		data->_visible = (flags & 16) == 0;
		data->_clipLuminance = (flags & 32) != 0;
		if ((flags & 64) != 0) {
			data->_setupPose._clipThreshold = input.readFloat();
			data->_setupPose._clipSoftness = input.readFloat();
		}
		if ((flags & 128) != 0 && !readBlend(input, data->_setupPose, input.readByte(), data->getName())) return false;
	}

	// Slots.
	Array<SlotData *> &slots = skeletonData->_slots.setSize(n = readCount(input), NULL);
	for (int i = 0; i < n; i++) {
		if (input.overflow) return false;
		String slotName(input.readString(), true);
		BoneData *boneData = readIndexed(input, bones);
		if (!boneData) return false;
		SlotData *data = new (__FILE__, __LINE__) SlotData(i, slotName, *boneData);
		slots[i] = data;
		Color::rgba8888ToColor(data->_setupPose._color, input.readInt());

		int dark = input.readInt();
		if (dark != -1) {
			darkColor(data->_setupPose._darkColor, dark);
			data->_setupPose._hasDarkColor = true;
		}

		data->_attachmentName = input.readStringRef();
		int flags = input.readByte();
		data->_visible = (flags & 32) == 0;
		if (!readBlend(input, data->_setupPose, flags, slotName)) return false;

		int nn = readCount(input);
		Array<GroupData *> &slotGroups = data->_groups.setSize(nn, NULL);
		for (int ii = 0; ii < nn; ii++) slotGroups[ii] = readIndexed(input, groups);
	}

	// Group clip sources: 0 for none, slot index << 1 | 1, or group index + 1 << 1.
	for (int i = 0, nn = (int) groups.size(); i < nn; i++) {
		int source = input.readInt(true);
		if (source == 0) continue;
		int index = (source & 1) != 0 ? source >> 1 : (source >> 1) - 1;
		if (index < 0 || index >= ((source & 1) != 0 ? (int) slots.size() : nn)) BINARY_ERROR("Invalid group clip source: ", String().append(source));
		if ((source & 1) != 0)
			groups[i]->_clipSlot = slots[index];
		else
			groups[i]->_clipGroup = groups[index];
	}

	// Constraints.
	int constraintCount = input.readInt(true);
	Array<ConstraintData *> &constraints = skeletonData->_constraints.setSize(constraintCount, NULL);
	for (int i = 0; i < constraintCount; i++) {
		if (input.overflow) return false;
		String name(input.readString(), true);
		int nn;
		int type = input.readByte();
		switch (type) {
			case CONSTRAINT_IK: {
				IkConstraintData *data = new (__FILE__, __LINE__) IkConstraintData(name);
				constraints[i] = data;
				Array<BoneData *> &constraintBones = data->_bones.setSize(nn = readCount(input), NULL);
				for (int ii = 0; ii < nn; ii++) {
					constraintBones[ii] = readIndexed(input, bones);
					// IK reads the parent's pose: the reference runtime fails when applying.
					if (constraintBones[ii] && !constraintBones[ii]->getParent()) BINARY_ERROR("IK bone has no parent: ", name);
				}
				data->_target = readIndexed(input, bones);
				int flags = input.read();
				data->_skinRequired = (flags & 1) != 0;
				if ((flags & 2) != 0) data->_scaleYMode = (ScaleYMode) readEnum(input, input.read(), ScaleYMode_Volume);
				IkConstraintPose &setup = data->_setupPose;
				setup._bendDirection = (flags & 4) != 0 ? -1 : 1;
				setup._compress = (flags & 8) != 0;
				setup._stretch = (flags & 16) != 0;
				if ((flags & 32) != 0) setup._mix = (flags & 64) != 0 ? input.readFloat() : 1;
				if ((flags & 128) != 0) setup._softness = input.readFloat() * scale;
				break;
			}
			case CONSTRAINT_TRANSFORM: {
				TransformConstraintData *data = new (__FILE__, __LINE__) TransformConstraintData(name);
				constraints[i] = data;
				Array<BoneData *> &constraintBones = data->_bones.setSize(nn = readCount(input), NULL);
				for (int ii = 0; ii < nn; ii++) constraintBones[ii] = readIndexed(input, bones);
				data->_source = readOptionalBone(input, bones);// NULL for a vertex source, which is read after skins.
				data->_relativeSource = readOptionalBone(input, bones);
				data->_relativeTarget = readOptionalBone(input, bones);
				int flags = input.read();
				data->_skinRequired = (flags & 1) != 0;
				data->_localSource = (flags & 2) != 0;
				data->_localTarget = (flags & 4) != 0;
				data->_additive = (flags & 8) != 0;
				data->_clamp = (flags & 16) != 0;
				if ((flags & 32) != 0) data->_softness = input.readFloat();
				nn = input.readInt(true);
				for (int ii = 0; ii < nn; ii++) {
					if (input.overflow) return false;
					float fromScale;
					int fromType = input.readByte();
					FromProperty *from = fromProperty(fromType, scale, fromScale);
					if (!from) BINARY_ERROR("Invalid transform constraint from property: ", String().append(fromType));
					data->_properties.add(from);
					from->_offset = input.readFloat() * fromScale;
					int tn = input.readByte();
					for (int t = 0; t < tn; t++) {
						float toScale;
						int toType = input.readByte();
						ToProperty *to = toProperty(toType, scale, toScale);
						if (!to) BINARY_ERROR("Invalid transform constraint to property: ", String().append(toType));
						from->_to.add(to);
						to->_offset = input.readFloat() * toScale;
						to->_max = input.readFloat() * toScale;
						to->_scale = input.readFloat() * toScale / fromScale;
					}
				}
				flags = input.read();
				if ((flags & 1) != 0) data->_offsets[TransformConstraintData::ROTATION] = input.readFloat();
				if ((flags & 2) != 0) data->_offsets[TransformConstraintData::X] = input.readFloat() * scale;
				if ((flags & 4) != 0) data->_offsets[TransformConstraintData::Y] = input.readFloat() * scale;
				if ((flags & 8) != 0) data->_offsets[TransformConstraintData::SCALEX] = input.readFloat();
				if ((flags & 16) != 0) data->_offsets[TransformConstraintData::SCALEY] = input.readFloat();
				if ((flags & 32) != 0) data->_offsets[TransformConstraintData::SHEARY] = input.readFloat();
				flags = input.read();
				TransformConstraintPose &setup = data->_setupPose;
				if ((flags & 1) != 0) setup._mixRotate = input.readFloat();
				if ((flags & 2) != 0) setup._mixX = input.readFloat();
				if ((flags & 4) != 0) setup._mixY = input.readFloat();
				if ((flags & 8) != 0) setup._mixScaleX = input.readFloat();
				if ((flags & 16) != 0) setup._mixScaleY = input.readFloat();
				if ((flags & 32) != 0) setup._mixShearY = input.readFloat();
				if ((flags & 64) != 0) setup._mixDistance = input.readFloat();
				if ((flags & 128) != 0) setup._mixDirection = input.readFloat();
				break;
			}
			case CONSTRAINT_PATH: {
				PathConstraintData *data = new (__FILE__, __LINE__) PathConstraintData(name);
				constraints[i] = data;
				Array<BoneData *> &constraintBones = data->_bones.setSize(nn = readCount(input), NULL);
				for (int ii = 0; ii < nn; ii++) constraintBones[ii] = readIndexed(input, bones);
				data->_slot = readIndexed(input, slots);
				int flags = input.read();
				data->_skinRequired = (flags & 1) != 0;
				data->_positionMode = (PositionMode) ((flags >> 1) & 1);
				data->_spacingMode = (SpacingMode) ((flags >> 2) & 3);
				data->_rotateMode = (RotateMode) readEnum(input, (flags >> 4) & 3, RotateMode_ChainScale);
				if ((flags & 128) != 0) data->_offsetRotation = input.readFloat();
				PathConstraintPose &setup = data->_setupPose;
				setup._position = input.readFloat();
				if (data->_positionMode == PositionMode_Fixed) setup._position *= scale;
				setup._spacing = input.readFloat();
				if (data->_spacingMode == SpacingMode_Length || data->_spacingMode == SpacingMode_Fixed) setup._spacing *= scale;
				setup._mixRotate = input.readFloat();
				setup._mixX = input.readFloat();
				setup._mixY = input.readFloat();
				break;
			}
			case CONSTRAINT_PHYSICS: {
				PhysicsConstraintData *data = new (__FILE__, __LINE__) PhysicsConstraintData(name);
				constraints[i] = data;
				data->_bone = readIndexed(input, bones);
				int flags = input.read();
				data->_skinRequired = (flags & 1) != 0;
				if ((flags & 2) != 0) data->_x = input.readFloat();
				if ((flags & 4) != 0) data->_y = input.readFloat();
				if ((flags & 8) != 0) data->_rotate = input.readFloat();
				if ((flags & 16) != 0) {
					float scaleX = input.readFloat();
					if (scaleX < -2) {
						data->_scaleYMode = ScaleYMode_Volume;
						scaleX = -2 - scaleX;
					} else if (scaleX < 0) {
						data->_scaleYMode = ScaleYMode_Uniform;
						scaleX = -1 - scaleX;
					}
					data->_scaleX = scaleX;
				}
				if ((flags & 32) != 0) data->_shearX = input.readFloat();
				data->_limit = ((flags & 64) != 0 ? input.readFloat() : 5000) * scale;
				data->_step = 1.0f / input.readUnsignedByte();
				PhysicsConstraintPose &setup = data->_setupPose;
				setup._inertia = input.readFloat();
				setup._strength = input.readFloat();
				setup._damping = input.readFloat();
				setup._massInverse = (flags & 128) != 0 ? input.readFloat() : 1;
				setup._wind = input.readFloat();
				setup._gravity = input.readFloat();
				flags = input.read();
				if ((flags & 1) != 0) data->_inertiaGlobal = true;
				if ((flags & 2) != 0) data->_strengthGlobal = true;
				if ((flags & 4) != 0) data->_dampingGlobal = true;
				if ((flags & 8) != 0) data->_massGlobal = true;
				if ((flags & 16) != 0) data->_windGlobal = true;
				if ((flags & 32) != 0) data->_gravityGlobal = true;
				if ((flags & 64) != 0) data->_mixGlobal = true;
				setup._mix = (flags & 128) != 0 ? input.readFloat() : 1;
				break;
			}
			case CONSTRAINT_SLIDER: {
				SliderData *data = new (__FILE__, __LINE__) SliderData(name);
				constraints[i] = data;
				int flags = input.read();
				data->_skinRequired = (flags & 1) != 0;
				data->_loop = (flags & 2) != 0;
				data->_additive = (flags & 4) != 0;
				if ((flags & 8) != 0) data->_setupPose._time = input.readFloat();
				if ((flags & 16) != 0) data->_setupPose._mix = (flags & 32) != 0 ? input.readFloat() : 1;
				if ((flags & 64) != 0) {
					data->_local = (flags & 128) != 0;
					data->_bone = readOptionalBone(input, bones);// NULL for a vertex source, which is read after skins.
					data->_relative = readOptionalBone(input, bones);
					float offset = input.readFloat();
					float propertyScale;
					int propertyType = input.readByte();
					data->_property = fromProperty(propertyType, scale, propertyScale);
					if (!data->_property) BINARY_ERROR("Invalid slider property: ", String().append(propertyType));
					data->_property->_offset = offset * propertyScale;
					data->_offset = input.readFloat();
					data->_scale = input.readFloat() / propertyScale;
					data->_max = input.readFloat();
					data->_softness = input.readFloat();
				}
				break;
			}
			case CONSTRAINT_RANGE: {
				RangeConstraintData *data = new (__FILE__, __LINE__) RangeConstraintData(name);
				constraints[i] = data;
				Array<BoneData *> &constraintBones = data->_bones.setSize(nn = readCount(input), NULL);
				for (int ii = 0; ii < nn; ii++) constraintBones[ii] = readIndexed(input, bones);
				data->_relative = readOptionalBone(input, bones);
				int flags = input.read();
				data->_skinRequired = (flags & 1) != 0;
				data->_local = (flags & 2) != 0;
				RangeConstraintPose &setup = data->_setupPose;
				setup._mix = (flags & 4) != 0 ? input.readFloat() : 1;
				if ((flags & 8) != 0) setup._softness = input.readFloat();
				nn = readCount(input);
				Array<RangeProperty> &properties = data->_properties.setSize(nn, RangeProperty_Rotate);
				Array<float> &limits = setup._limits.setSize(nn << 1, 0);
				for (int ii = 0, l = 0; ii < nn; ii++, l += 2) {
					int property = input.readByte();
					if (property < 0 || property > RangeProperty_Direction) BINARY_ERROR("Invalid range property: ", String().append(property));
					properties[ii] = (RangeProperty) property;
					float propertyScale = rangeScale((RangeProperty) property);
					limits[l] = input.readFloat() * propertyScale;
					limits[l + 1] = input.readFloat() * propertyScale;
				}
				break;
			}
			default:
				BINARY_ERROR("Invalid constraint type: ", String().append(type));
		}
	}

	if (input.overflow) return false;

	// Default skin.
	Skin *defaultSkin = readSkin(input, *skeletonData, true, nonessential);
	if (failed()) return false;
	if (defaultSkin) {
		skeletonData->_defaultSkin = defaultSkin;
		skeletonData->_skins.add(defaultSkin);
	}

	// Skins.
	{
		int i = (int) skeletonData->_skins.size();
		Array<Skin *> &skins = skeletonData->_skins.setSize(n = i + input.readInt(true), NULL);
		for (; i < n; i++) {
			if (input.overflow) return false;
			skins[i] = readSkin(input, *skeletonData, false, nonessential);
			if (failed()) return false;
		}
	}

	// Linked meshes.
	for (size_t i = 0, nn = _linkedMeshes.size(); i < nn; i++) {
		LinkedMesh *linked = _linkedMeshes[i];
		if (linked->_skinIndex < 0 || linked->_skinIndex >= (int) skeletonData->_skins.size())
			BINARY_ERROR("Skin not found: ", String().append(linked->_skinIndex));
		Skin *skin = skeletonData->_skins[linked->_skinIndex];
		Attachment *source = skin->getAttachment(linked->_sourceIndex, linked->_source);
		if (!source || !source->getRTTI().instanceOf(MeshAttachment::rtti)) BINARY_ERROR("Source mesh not found: ", linked->_source);
		linked->_mesh->setTimelineAttachment(linked->_inheritTimelines ? source : linked->_mesh);
		linked->_mesh->setSourceMesh(static_cast<MeshAttachment *>(source));
		linked->_mesh->updateSequence();
	}
	ArrayUtils::deleteElements(_linkedMeshes);

	// Linked shapes.
	for (size_t i = 0, nn = _linkedShapes.size(); i < nn; i++) {
		LinkedShape *linked = _linkedShapes[i];
		if (linked->_skinIndex < 0 || linked->_skinIndex >= (int) skeletonData->_skins.size())
			BINARY_ERROR("Skin not found: ", String().append(linked->_skinIndex));
		Skin *skin = skeletonData->_skins[linked->_skinIndex];
		Attachment *sourceAttachment = skin->getAttachment(linked->_sourceIndex, linked->_source);
		if (!sourceAttachment || !sourceAttachment->getRTTI().instanceOf(ShapeAttachment::rtti))
			BINARY_ERROR("Source shape not found: ", linked->_source);
		ShapeAttachment *source = static_cast<ShapeAttachment *>(sourceAttachment);
		ShapeAttachment *shape = linked->_shape;
		shape->setSourceShape(source);
		String error;
		if (!validateShape(shape, *skeletonData, error)) BINARY_ERROR(error, "");
		shape->modified();
		// Shared timelines write the source's style block layout, which a linked shape can extend with more styles: the reference
		// runtime fails when applying to a smaller block.
		if (linked->_inheritTimelines && shape->getSetupBlock().size() < source->getSetupBlock().size())
			BINARY_ERROR("Linked shape style block is smaller than its source: ", shape->getName());
		shape->setTimelineAttachment(linked->_inheritTimelines ? source : shape);
	}
	ArrayUtils::deleteElements(_linkedShapes);

	// Vertex sources.
	if (input.overflow) return false;// Else zeros from a truncated stream would be read as missing source bones.
	for (int i = 0; i < constraintCount; i++) {
		ConstraintData *constraint = constraints[i];
		if (constraint->getRTTI().isExactly(TransformConstraintData::rtti)) {
			TransformConstraintData *data = static_cast<TransformConstraintData *>(constraint);
			if (!data->_source) {
				VertexSource *source = readVertexSource(input, *skeletonData);
				if (!source) return false;
				data->setVertexSource(source);
			}
		} else if (constraint->getRTTI().isExactly(SliderData::rtti)) {
			SliderData *data = static_cast<SliderData *>(constraint);
			if (data->_property && !data->_bone) {
				VertexSource *source = readVertexSource(input, *skeletonData);
				if (!source) return false;
				data->setVertexSource(source);
			}
		}
	}

	// Events.
	Array<EventData *> &events = skeletonData->_events.setSize(n = readCount(input), NULL);
	for (int i = 0; i < n; i++) {
		if (input.overflow) return false;
		EventData *data = new (__FILE__, __LINE__) EventData(String(input.readString(), true));
		events[i] = data;
		Event &setup = data->_setupPose;
		setup._intValue = input.readInt(false);
		setup._floatValue = input.readFloat();
		setup._stringValue.own(input.readString());
		char *audioPath = input.readString();
		bool hasAudio = audioPath != NULL;
		data->_audioPath.own(audioPath);
		data->_hasAudioPath = hasAudio;
		if (hasAudio) {
			setup._volume = input.readFloat();
			setup._balance = input.readFloat();
		}
	}

	// Animations.
	Array<Animation *> &animations = skeletonData->_animations.setSize(n = readCount(input), NULL);
	for (int i = 0; i < n; i++) {
		if (input.overflow) return false;
		String name(input.readString(), true);
		animations[i] = readAnimation(input, name, *skeletonData, nonessential);
		if (!animations[i]) {
			_error = String("Error reading animation: ").append(name).append(": ").append(_error);
			return false;
		}
	}

	for (int i = 0; i < constraintCount; i++) {
		if (constraints[i]->getRTTI().isExactly(SliderData::rtti)) {
			int index = input.readInt(true);
			if (index < 0 || index >= n) BINARY_ERROR("Slider animation not found: ", String().append(index));
			static_cast<SliderData *>(constraints[i])->_animation = animations[index];
		}
	}
	return !input.overflow;
}

Skin *SkeletonBinary::readSkin(DataInput &input, SkeletonData &skeletonData, bool defaultSkin, bool nonessential) {
	Skin *skin;
	int slotCount;
	if (defaultSkin) {
		slotCount = input.readInt(true);
		if (slotCount == 0) return NULL;
		skin = new (__FILE__, __LINE__) Skin("default");
	} else {
		skin = new (__FILE__, __LINE__) Skin(String(input.readString(), true));

		if (nonessential) Color::rgba8888ToColor(skin->getColor(), input.readInt());

		int n;
		Array<BoneData *> &skinBones = skin->getBones().setSize(n = readCount(input), NULL);
		for (int i = 0; i < n; i++) skinBones[i] = readIndexed(input, skeletonData._bones);

		Array<ConstraintData *> &skinConstraints = skin->getConstraints().setSize(n = readCount(input), NULL);
		for (int i = 0; i < n; i++) skinConstraints[i] = readIndexed(input, skeletonData._constraints);

		slotCount = input.readInt(true);
	}

	for (int i = 0; i < slotCount; i++) {
		int slotIndex = input.readInt(true);
		if (slotIndex < 0 || slotIndex >= (int) skeletonData._slots.size()) {
			delete skin;
			BINARY_ERROR("Skin slot not found: ", String().append(slotIndex));
		}
		for (int ii = 0, nn = input.readInt(true); ii < nn; ii++) {
			if (input.overflow) {
				delete skin;
				return NULL;
			}
			String placeholder(input.readStringRef());
			_attachmentLoader->clearError();// An error set by an earlier call must not fail this attachment.
			Attachment *attachment = readAttachment(input, skeletonData, *skin, slotIndex, placeholder, nonessential);
			if (!attachment && !_attachmentLoader->getError().isEmpty()) {
				setError(_attachmentLoader->getError(), "");
				_attachmentLoader->clearError();
			}
			if (failed()) {
				_error = String("Error reading attachment: ")
							 .append(placeholder)
							 .append(", skin: ")
							 .append(skin->getName())
							 .append(": ")
							 .append(_error);
				delete skin;
				return NULL;
			}
			if (attachment) skin->setAttachment(slotIndex, placeholder, attachment);
		}
	}
	return skin;
}

Attachment *SkeletonBinary::readAttachment(DataInput &input, SkeletonData &skeletonData, Skin &skin, int slotIndex, const String &placeholder,
										   bool nonessential) {
	float scale = _scale;

	int flags = input.readByte();
	String name = (flags & 8) != 0 ? String(input.readStringRef()) : placeholder;
	Attachment *attachment = NULL;
	switch (flags & 7) {
		case AttachmentType_Region: {
			const char *pathRef = (flags & 16) != 0 ? input.readStringRef() : NULL;
			int color = (flags & 32) != 0 ? input.readInt() : 0xffffffff;
			Sequence *sequence = readSequence(input, (flags & 64) != 0);
			float rotation = (flags & 128) != 0 ? input.readFloat() : 0;
			float x = input.readFloat();
			float y = input.readFloat();
			float scaleX = input.readFloat();
			float scaleY = input.readFloat();
			float width = input.readFloat();
			float height = input.readFloat();

			String path = pathRef ? String(pathRef) : name;
			RegionAttachment *region = _attachmentLoader->newRegionAttachment(skin, placeholder, name, path, sequence);
			if (!region) {
				delete sequence;
				break;
			}
			region->_path = path;
			region->setX(x * scale);
			region->setY(y * scale);
			region->setScaleX(scaleX);
			region->setScaleY(scaleY);
			region->setRotation(rotation);
			region->setWidth(width * scale);
			region->setHeight(height * scale);
			Color::rgba8888ToColor(region->getColor(), color);
			region->updateSequence();
			attachment = region;
			break;
		}
		case AttachmentType_Boundingbox: {
			int length, weighted;
			Array<float> vertices;
			Array<int> bones;
			readVertices(input, (flags & 16) != 0, length, weighted, vertices, bones);
			int color = nonessential ? input.readInt() : 0;

			BoundingBoxAttachment *box = _attachmentLoader->newBoundingBoxAttachment(skin, placeholder, name);
			if (!box) break;
			box->setWorldVerticesLength(length);
			box->setVertices(vertices);
			box->setBones(bones);
			box->setWeightedVertexCount(weighted);
			if (nonessential) Color::rgba8888ToColor(box->getColor(), color);
			attachment = box;
			break;
		}
		case AttachmentType_Mesh: {
			const char *pathRef = (flags & 16) != 0 ? input.readStringRef() : NULL;
			String path = pathRef ? String(pathRef) : name;
			int color = (flags & 32) != 0 ? input.readInt() : 0xffffffff;
			Sequence *sequence = readSequence(input, (flags & 64) != 0);
			int hullLength = input.readInt(true);
			int length, weighted;
			Array<float> vertices, uvs;
			Array<int> bones;
			readVertices(input, (flags & 128) != 0, length, weighted, vertices, bones);
			readFloatArray(input, length, 1, uvs);
			Array<unsigned short> triangles, edges;
			readUnsignedShortArray(input, (length - hullLength - 2) * 3, triangles);

			Array<int> timelineSlots;
			int slotCount = input.readInt(true);
			for (int i = 0; i < slotCount && !input.overflow; i++) timelineSlots.add(input.readInt(true));

			float width = 0, height = 0;
			if (nonessential) {
				readUnsignedShortArray(input, input.readInt(true), edges);
				width = input.readFloat();
				height = input.readFloat();
			}

			if (input.overflow) {
				delete sequence;
				break;
			}
			MeshAttachment *mesh = _attachmentLoader->newMeshAttachment(skin, placeholder, name, path, sequence);
			if (!mesh) {
				delete sequence;
				break;
			}
			mesh->_path = path;
			Color::rgba8888ToColor(mesh->getColor(), color);
			mesh->setHullLength(hullLength << 1);
			mesh->setBones(bones);
			mesh->setVertices(vertices);
			mesh->setWorldVerticesLength(length);
			mesh->setWeightedVertexCount(weighted);
			mesh->_regionUVs.clearAndAddAll(uvs);
			mesh->_triangles.clearAndAddAll(triangles);
			if (slotCount > 0) mesh->setTimelineSlots(timelineSlots);
			if (nonessential) {
				mesh->_edges.clearAndAddAll(edges);
				mesh->setWidth(width * scale);
				mesh->setHeight(height * scale);
			}
			mesh->updateSequence();
			attachment = mesh;
			break;
		}
		case AttachmentType_Linkedmesh: {
			const char *pathRef = (flags & 16) != 0 ? input.readStringRef() : NULL;
			String path = pathRef ? String(pathRef) : name;
			int color = (flags & 32) != 0 ? input.readInt() : 0xffffffff;
			Sequence *sequence = readSequence(input, (flags & 64) != 0);
			bool inheritTimelines = (flags & 128) != 0;
			int sourceIndex = input.readInt(true);
			int skinIndex = input.readInt(true);
			String source(input.readStringRef());

			float width = 0, height = 0;
			if (nonessential) {
				width = input.readFloat();
				height = input.readFloat();
			}

			MeshAttachment *mesh = _attachmentLoader->newMeshAttachment(skin, placeholder, name, path, sequence);
			if (!mesh) {
				delete sequence;
				break;
			}
			mesh->_path = path;
			Color::rgba8888ToColor(mesh->getColor(), color);
			if (nonessential) {
				mesh->setWidth(width * scale);
				mesh->setHeight(height * scale);
			}
			_linkedMeshes.add(new (__FILE__, __LINE__) LinkedMesh(*mesh, skinIndex, slotIndex, sourceIndex, source, inheritTimelines));
			attachment = mesh;
			break;
		}
		case AttachmentType_Path: {
			bool closed = (flags & 16) != 0;
			bool constantSpeed = (flags & 32) != 0;
			int length, weighted;
			Array<float> vertices, lengths;
			Array<int> bones;
			readVertices(input, (flags & 64) != 0, length, weighted, vertices, bones);
			readFloatArray(input, length / 6, scale, lengths);
			int color = nonessential ? input.readInt() : 0;

			PathAttachment *path = _attachmentLoader->newPathAttachment(skin, placeholder, name);
			if (!path) break;
			path->setClosed(closed);
			path->setConstantSpeed(constantSpeed);
			path->setWorldVerticesLength(length);
			path->setVertices(vertices);
			path->setBones(bones);
			path->setWeightedVertexCount(weighted);
			path->_lengths.clearAndAddAll(lengths);
			if (nonessential) Color::rgba8888ToColor(path->getColor(), color);
			attachment = path;
			break;
		}
		case AttachmentType_Point: {
			if ((flags & 16) != 0) {// Scissor, out of type bits.
				int endSlotIndex = input.readInt(true);
				float x = input.readFloat();
				float y = input.readFloat();
				float width = input.readFloat();
				float height = input.readFloat();
				int color = nonessential ? input.readInt() : 0;

				ScissorAttachment *scissor = _attachmentLoader->newScissorAttachment(skin, placeholder, name);
				if (!scissor) break;
				attachment = scissor;
				if (endSlotIndex < 0 || endSlotIndex >= (int) skeletonData._slots.size()) {
					setError("Scissor end slot not found: ", String().append(endSlotIndex));
					break;
				}
				scissor->setEndSlot(skeletonData._slots[endSlotIndex]);
				scissor->setX(x * scale);
				scissor->setY(y * scale);
				scissor->setWidth(width * scale);
				scissor->setHeight(height * scale);
				if (nonessential) Color::rgba8888ToColor(scissor->getColor(), color);
				break;
			}
			float rotation = input.readFloat();
			float x = input.readFloat();
			float y = input.readFloat();
			int color = nonessential ? input.readInt() : 0;

			PointAttachment *point = _attachmentLoader->newPointAttachment(skin, placeholder, name);
			if (!point) break;
			point->setX(x * scale);
			point->setY(y * scale);
			point->setRotation(rotation);
			if (nonessential) Color::rgba8888ToColor(point->getColor(), color);
			attachment = point;
			break;
		}
		case AttachmentType_Shape: {
			int color = (flags & 16) != 0 ? input.readInt() : 0xffffffff;
			if ((flags & 128) != 0) {// Linked.
				bool inheritTimelines = (flags & 64) != 0;
				int sourceIndex = input.readInt(true);
				int skinIndex = input.readInt(true);
				String source(input.readStringRef());
				int styleCount = input.readInt(true);
				Array<Style *> styles;
				for (int i = 0; i < styleCount && !input.overflow; i++) styles.add(readStyle(input));
				Array<int> rigidContours;
				readContours(input, rigidContours);
				if (input.overflow) {
					ArrayUtils::deleteElements(styles);
					break;
				}

				ShapeAttachment *shape = _attachmentLoader->newShapeAttachment(skin, placeholder, name, styles);
				if (!shape) {
					ArrayUtils::deleteElements(styles);
					break;
				}
				Color::rgba8888ToColor(shape->getColor(), color);
				shape->setRigidContours(rigidContours);
				_linkedShapes.add(new (__FILE__, __LINE__) LinkedShape(*shape, skinIndex, slotIndex, sourceIndex, source, inheritTimelines));
				shape->updateStyleBlock();
				attachment = shape;
				break;
			}

			Array<int> contours;
			int n = input.readInt(true);
			for (int i = 0; i < n && !input.overflow; i++) contours.add(input.readInt(true));
			int controlLength = input.readInt(true);
			int length, weighted;
			Array<float> vertices;
			Array<int> bones;
			readVertices(input, (flags & 64) != 0, length, weighted, vertices, bones);

			Array<int> timelineSlots;
			int slotCount = input.readInt(true);
			for (int i = 0; i < slotCount && !input.overflow; i++) timelineSlots.add(input.readInt(true));

			int styleCount = input.readInt(true);
			Array<Style *> styles;
			for (int i = 0; i < styleCount && !input.overflow; i++) styles.add(readStyle(input));
			Array<int> rigidContours, splitContours;
			readContours(input, rigidContours);
			readContours(input, splitContours);

			Array<int> cubicContours, cubicBones;
			Array<float> splits, cubicVertices;
			int cubicLength = 0, cubicWeighted = 0;
			if (nonessential) {
				n = input.readInt(true);
				for (int i = 0; i < n && !input.overflow; i++) cubicContours.add(input.readInt(true));
				readFloatArray(input, input.readInt(true), 1, splits);
				readVertices(input, (flags & 64) != 0, cubicLength, cubicWeighted, cubicVertices, cubicBones);
			}
			if (input.overflow) {
				ArrayUtils::deleteElements(styles);
				break;
			}

			ShapeAttachment *shape = _attachmentLoader->newShapeAttachment(skin, placeholder, name, styles);
			if (!shape) {
				ArrayUtils::deleteElements(styles);
				break;
			}
			Color::rgba8888ToColor(shape->getColor(), color);
			shape->setContours(contours);
			shape->setRigidContours(rigidContours);
			shape->setSplitContours(splitContours);
			shape->setControlLength(controlLength);
			shape->setBones(bones);
			shape->setVertices(vertices);
			shape->setWorldVerticesLength(length);
			shape->setWeightedVertexCount(weighted);
			if (slotCount > 0) shape->setTimelineSlots(timelineSlots);
			if (nonessential) {
				shape->setCubicContours(cubicContours);
				shape->setSplits(splits);
				shape->setCubicBones(cubicBones);
				shape->setCubicVertices(cubicVertices);
				shape->setCubicWeightedVertexCount(cubicWeighted);
			}
			shape->updateStyleBlock();
			attachment = shape;
			String error;
			if (!validateShape(shape, skeletonData, error)) {
				setError(error, "");
				break;
			}
			shape->modified();
			break;
		}
		case AttachmentType_Clipping: {
			int endSlotIndex = input.readInt(true);
			int length, weighted;
			Array<float> vertices;
			Array<int> bones;
			readVertices(input, (flags & 16) != 0, length, weighted, vertices, bones);
			int color = nonessential ? input.readInt() : 0;

			ClippingAttachment *clip = _attachmentLoader->newClippingAttachment(skin, placeholder, name);
			if (!clip) break;
			attachment = clip;
			if (endSlotIndex < 0 || endSlotIndex >= (int) skeletonData._slots.size()) {
				setError("Clipping end slot not found: ", String().append(endSlotIndex));
				break;
			}
			clip->setEndSlot(skeletonData._slots[endSlotIndex]);
			clip->setConvex((flags & 32) != 0);
			clip->setInverse((flags & 64) != 0);
			clip->setWorldVerticesLength(length);
			clip->setVertices(vertices);
			clip->setBones(bones);
			clip->setWeightedVertexCount(weighted);
			if (nonessential) Color::rgba8888ToColor(clip->getColor(), color);
			break;
		}
		default:
			break;
	}

	int n = input.readInt(true);
	if (n != 0) {
		n--;
		Array<GroupData *> groups;
		for (int i = 0; i < n && !input.overflow; i++) {
			int index = input.readInt(true);
			if (index < 0 || index >= (int) skeletonData._groups.size()) {
				setError("Attachment group not found: ", String().append(index));
				break;
			}
			groups.add(skeletonData._groups[index]);
		}
		if (attachment && !failed()) attachment->setGroups(groups);
	}
	if (input.overflow && !failed()) setError("Unexpected end of binary skeleton data.", "");
	if (failed()) {
		// Linked meshes or shapes may still reference the attachment, but they are discarded since loading fails.
		delete attachment;
		return NULL;
	}
	return attachment;
}

void SkeletonBinary::invalidStyle(DataInput &input, const char *message, const String &name) {
	// Sets the error and stops reading: the callers delete the styles when the input overflowed.
	setError(message, name);
	input.overflow = true;
	input.cursor = input.end;
}

Style *SkeletonBinary::readStyle(DataInput &input) {
	float scale = _scale;
	int flags = input.readInt(true);
	Style *style = (flags & 1) != 0 ? (Style *) new (__FILE__, __LINE__) Stroke() : (Style *) new (__FILE__, __LINE__) Fill();
	style->setName(String(input.readStringRef()));
	style->setVisible((flags & 2) != 0);
	style->setLocal((flags & (1 << 9)) == 0);
	if ((flags & 4) != 0) Color::rgba8888ToColor(style->getColor(), input.readInt());
	if ((flags & 8) != 0) {
		Paint *paint = new (__FILE__, __LINE__) Paint();
		style->setGradient(paint);
		int paintFlags = input.readByte();
		if ((paintFlags & 7) > PaintType_Conic) invalidStyle(input, "Invalid gradient type: ", style->getName());
		paint->setType((PaintType) (paintFlags & 7));
		paint->setTile((Tile) ((paintFlags >> 3) & 3));
		if ((paintFlags & 32) != 0) paint->setOffset(input.readFloat());
		Array<float> stops;
		readFloatArray(input, input.readInt(true) * 5, 1, stops);
		if (!paint->setStops(stops)) invalidStyle(input, "Invalid gradient stops: ", style->getName());
		paint->setAnchor(input.readInt(true));
	}
	if ((flags & 16) != 0) {
		Paint *paint = new (__FILE__, __LINE__) Paint();
		paint->setType(PaintType_Texture);
		style->setTexture(paint);
		int paintFlags = input.readByte();
		paint->setTileX((Tile) (paintFlags & 3));
		paint->setTileY((Tile) ((paintFlags >> 2) & 3));
		if ((paintFlags & 32) != 0) paint->setOffsetX(input.readFloat());
		if ((paintFlags & 64) != 0) paint->setOffsetY(input.readFloat());
		paint->setAnchor(input.readInt(true));
		paint->setPath(String(input.readStringRef()));
		paint->setSequence(readSequence(input, (paintFlags & 16) != 0));
	}
	if ((flags & (1 << 12)) != 0) {
		Trim *trim = new (__FILE__, __LINE__) Trim();
		style->setTrim(trim);
		if ((flags & (1 << 19)) != 0) trim->setStart(input.readFloat());
		if ((flags & (1 << 20)) != 0) trim->setEnd(input.readFloat());
		if ((flags & (1 << 21)) != 0) trim->setOffset(input.readFloat());
		trim->setSequential((flags & (1 << 17)) != 0);
	}
	if ((flags & 32) != 0) {
		Feather *feather = new (__FILE__, __LINE__) Feather();
		style->setFeather(feather);
		feather->setStrength(input.readFloat() * scale);
		feather->setInner((flags & (1 << 11)) != 0);
		feather->setAnchor(input.readInt(true));
	}
	if ((flags & 1) != 0) {
		Stroke *stroke = static_cast<Stroke *>(style);
		stroke->setWidth(input.readFloat() * scale);
		if ((flags & (1 << 18)) != 0) stroke->setMiterLimit(input.readFloat());
		int strokeFlags = input.readByte();
		stroke->setJoin((Join) readEnum(input, strokeFlags & 7, Join_Round));
		stroke->setCap((Cap) readEnum(input, (strokeFlags >> 3) & 7, Cap_Arc));
		stroke->setAlign((Align) readEnum(input, (strokeFlags >> 6) & 3, Align_Outside));
		if ((flags & (1 << 13)) != 0) {
			Dash *dash = new (__FILE__, __LINE__) Dash();
			stroke->setDash(dash);
			Array<float> pattern;
			readFloatArray(input, input.readInt(true), scale, pattern);
			dash->setPattern(pattern);
			if ((flags & (1 << 22)) != 0) dash->setPhase(input.readFloat() * scale);
			dash->setFit((flags & (1 << 16)) != 0);
		}
		if ((flags & (1 << 14)) != 0) {
			Taper *taper = new (__FILE__, __LINE__) Taper();
			stroke->setTaper(taper);
			bool relative = (flags & (1 << 15)) != 0;
			float lengthScale = relative ? 1 : scale;
			taper->setRelative(relative);
			taper->setStartLength(input.readFloat() * lengthScale);
			taper->setEndLength(input.readFloat() * lengthScale);
			taper->setStartWidth(input.readFloat());
			taper->setEndWidth(input.readFloat());
			taper->setStartEase(input.readFloat());
			taper->setEndEase(input.readFloat());
		}
	}
	style->setRotated((flags & 128) != 0);
	if ((flags & 64) != 0) {
		Array<int> contours;
		int n = input.readInt(true);
		for (int i = 0; i < n && !input.overflow; i++) contours.add(input.readInt(true));
		style->setContours(contours);
	}
	if ((flags & (1 << 8)) != 0) style->setBone(input.readInt(true));
	if ((flags & (1 << 10)) != 0) {
		int blend = input.readInt(true);
		if (blend < 0 || blend >= BlendMode_Hidden || !style->setBlend((BlendMode) blend))
			invalidStyle(input, "Invalid style blend mode: ", style->getName());
	}
	return style;
}

/// Reads a list of contour indices, empty for none.
void SkeletonBinary::readContours(DataInput &input, Array<int> &contours) {
	contours.clear();
	int n = input.readInt(true);
	for (int i = 0; i < n && !input.overflow; i++) contours.add(input.readInt(true));
}

Sequence *SkeletonBinary::readSequence(DataInput &input, bool hasPathSuffix) {
	if (!hasPathSuffix) return new (__FILE__, __LINE__) Sequence(1, false);
	int count = readCount(input);
	Sequence *sequence = new (__FILE__, __LINE__) Sequence(count, true);
	sequence->setStart(input.readInt(true));
	sequence->setDigits(input.readInt(true));
	sequence->setSetupIndex(input.readInt(true));
	if ((count == 0 || sequence->getSetupIndex() < 0) && !input.overflow) {
		// The reference runtime fails when posing: stop reading, the callers discard the attachment when the input overflowed.
		setError("Invalid sequence count or setup index: ", String().append(count).append(", ").append(sequence->getSetupIndex()));
		input.overflow = true;
		input.cursor = input.end;
	}
	return sequence;
}

void SkeletonBinary::readVertices(DataInput &input, bool hasWeights, int &length, int &weighted, Array<float> &vertices, Array<int> &bones) {
	float scale = _scale;
	int vertexCount = readCount(input);
	length = vertexCount << 1;
	weighted = 0;
	if (!hasWeights) {
		readFloatArray(input, length, scale, vertices);
		return;
	}
	int unweightedCount = readCount(input);
	if (unweightedCount > vertexCount) {
		input.overflow = true;
		return;
	}
	int weightedCount = vertexCount - unweightedCount;
	weighted = weightedCount << 1;
	int unweighted = unweightedCount << 1, n = readCount(input);
	if (unweighted < 0 || n < weightedCount || input.overflow || (size_t) n > (size_t) (input.end - input.cursor) ||
		(size_t) unweighted > (size_t) (input.end - input.cursor) / 4) {
		input.overflow = true;
		return;
	}
	bones.setSize(n, 0);
	vertices.setSize(unweighted + (n - weightedCount) * 3, 0);
	for (int i = 0; i < unweighted; i++) vertices[i] = input.readFloat() * scale;
	// Validated so computing world vertices can't read out of bounds: the reference runtime throws when it does.
	int skeletonBones = (int) input.skeletonData->_bones.size(), parsed = 0;
	for (int b = 0, w = unweighted; b < n && !input.overflow; parsed++) {
		int boneCount = input.readInt(true);
		if (boneCount < 0 || boneCount > n - b - 1 || parsed >= weightedCount || w + boneCount * 3 > (int) vertices.size()) {
			input.overflow = true;
			return;
		}
		bones[b++] = boneCount;
		for (int ii = 0; ii < boneCount; ii++, w += 3) {
			int bone = input.readInt(true);
			if (bone < 0 || bone >= skeletonBones) {
				input.overflow = true;
				return;
			}
			bones[b++] = bone;
			vertices[w] = input.readFloat() * scale;
			vertices[w + 1] = input.readFloat() * scale;
			vertices[w + 2] = input.readFloat();
		}
	}
	if (parsed != weightedCount) input.overflow = true;
}

void SkeletonBinary::readFloatArray(DataInput &input, int n, float scale, Array<float> &array) {
	if (n < 0 || (size_t) n > (size_t) (input.end - input.cursor) / 4) {
		input.overflow = true;
		n = 0;
	}
	array.setSize(n, 0);
	if (scale == 1) {
		for (int i = 0; i < n; i++) array[i] = input.readFloat();
	} else {
		for (int i = 0; i < n; i++) array[i] = input.readFloat() * scale;
	}
}

void SkeletonBinary::readUnsignedShortArray(DataInput &input, int n, Array<unsigned short> &array) {
	if (n < 0 || (size_t) n > (size_t) (input.end - input.cursor)) {
		input.overflow = true;
		n = 0;
	}
	array.setSize(n, 0);
	for (int i = 0; i < n; i++) array[i] = (unsigned short) input.readInt(true);
}

Animation *SkeletonBinary::readAnimation(DataInput &input, const String &name, SkeletonData &skeletonData, bool nonessential) {
	Array<Timeline *> timelines;
	timelines.ensureCapacity(readCount(input));
	if (!readTimelines(input, skeletonData, timelines) || failed() || input.overflow) {
		ArrayUtils::deleteElements(timelines);
		if (!failed()) setError("Unexpected end of binary skeleton data.", "");
		return NULL;
	}

	float duration = 0;
	for (size_t i = 0, n = timelines.size(); i < n; i++) duration = MathUtil::max(duration, timelines[i]->getDuration());

	Animation *animation = new (__FILE__, __LINE__) Animation(name);
	animation->setTimelines(timelines);
	animation->setDuration(duration);
	if (nonessential) Color::rgba8888ToColor(animation->getColor(), input.readInt());
	return animation;
}

bool SkeletonBinary::readTimelines(DataInput &input, SkeletonData &skeletonData, Array<Timeline *> &timelines) {
	float scale = _scale;

	// Slot timelines.
	for (int i = 0, n = input.readInt(true); i < n; i++) {
		int slotIndex = input.readInt(true);
		if (slotIndex < 0 || slotIndex >= (int) skeletonData._slots.size()) BINARY_ERROR("Slot not found: ", String().append(slotIndex));
		for (int ii = 0, nn = input.readInt(true); ii < nn; ii++) {
			if (input.overflow) return false;
			int timelineType = input.readByte(), frameCount = readCount(input);
			switch (timelineType) {
				case SLOT_ATTACHMENT: {
					AttachmentTimeline *timeline = new (__FILE__, __LINE__) AttachmentTimeline(frameCount, slotIndex);
					timelines.add(timeline);
					for (int frame = 0; frame < frameCount; frame++) {
						float time = input.readFloat();
						timeline->setFrame(frame, time, input.readStringRef());
					}
					break;
				}
				case SLOT_RGBA:
					readColorTimeline(input, timelines, new (__FILE__, __LINE__) SlotRGBATimeline(frameCount, readCount(input), slotIndex), 4);
					break;
				case SLOT_RGB:
					readColorTimeline(input, timelines, new (__FILE__, __LINE__) SlotRGBTimeline(frameCount, readCount(input), slotIndex), 3);
					break;
				case SLOT_RGBA2:
					readColorTimeline(input, timelines, new (__FILE__, __LINE__) SlotRGBA2Timeline(frameCount, readCount(input), slotIndex), 7);
					break;
				case SLOT_RGB2:
					readColorTimeline(input, timelines, new (__FILE__, __LINE__) SlotRGB2Timeline(frameCount, readCount(input), slotIndex), 6);
					break;
				case SLOT_ALPHA:
					readColorTimeline(input, timelines, new (__FILE__, __LINE__) SlotAlphaTimeline(frameCount, readCount(input), slotIndex), 1);
					break;
				case SLOT_BLEND:
					readBlendTimeline(input, timelines, new (__FILE__, __LINE__) SlotBlendTimeline(frameCount, readCount(input), slotIndex));
					break;
				default:
					BINARY_ERROR("Invalid slot timeline type: ", String().append(timelineType));
			}
		}
	}

	// Group timelines.
	for (int i = 0, n = input.readInt(true); i < n; i++) {
		int groupIndex = input.readInt(true);
		if (groupIndex < 0 || groupIndex >= (int) skeletonData._groups.size()) BINARY_ERROR("Group not found: ", String().append(groupIndex));
		for (int ii = 0, nn = input.readInt(true); ii < nn; ii++) {
			if (input.overflow) return false;
			int timelineType = input.readByte(), frameCount = readCount(input);
			switch (timelineType) {
				case GROUP_RGBA:
					readColorTimeline(input, timelines, new (__FILE__, __LINE__) GroupRGBATimeline(frameCount, readCount(input), groupIndex), 4);
					break;
				case GROUP_RGB:
					readColorTimeline(input, timelines, new (__FILE__, __LINE__) GroupRGBTimeline(frameCount, readCount(input), groupIndex), 3);
					break;
				case GROUP_RGBA2:
					readColorTimeline(input, timelines, new (__FILE__, __LINE__) GroupRGBA2Timeline(frameCount, readCount(input), groupIndex), 7);
					break;
				case GROUP_RGB2:
					readColorTimeline(input, timelines, new (__FILE__, __LINE__) GroupRGB2Timeline(frameCount, readCount(input), groupIndex), 6);
					break;
				case GROUP_ALPHA:
					readColorTimeline(input, timelines, new (__FILE__, __LINE__) GroupAlphaTimeline(frameCount, readCount(input), groupIndex), 1);
					break;
				case GROUP_CLIP:
					readTimeline(input, timelines, new (__FILE__, __LINE__) GroupClipTimeline(frameCount, readCount(input), groupIndex), 2, 1);
					break;
				case GROUP_BLEND:
					readBlendTimeline(input, timelines, new (__FILE__, __LINE__) GroupBlendTimeline(frameCount, readCount(input), groupIndex));
					break;
				default:
					BINARY_ERROR("Invalid group timeline type: ", String().append(timelineType));
			}
		}
	}

	// Bone timelines.
	for (int i = 0, boneCount = input.readInt(true); i < boneCount; i++) {
		int boneIndex = input.readInt(true);
		if (boneIndex < 0 || boneIndex >= (int) skeletonData._bones.size()) BINARY_ERROR("Bone not found: ", String().append(boneIndex));
		for (int ii = 0, nn = input.readInt(true); ii < nn; ii++) {
			if (input.overflow) return false;
			int type = input.readByte(), frameCount = readCount(input);
			if (type == BONE_INHERIT) {
				InheritTimeline *timeline = new (__FILE__, __LINE__) InheritTimeline(frameCount, boneIndex);
				timelines.add(timeline);
				for (int frame = 0; frame < frameCount; frame++) {
					float time = input.readFloat();
					timeline->setFrame(frame, time, (Inherit) readEnum(input, input.readByte(), Inherit_NoScaleOrReflection));
				}
				continue;
			}
			int bezierCount = readCount(input);
			switch (type) {
				case BONE_ROTATE:
					readTimeline(input, timelines, new (__FILE__, __LINE__) RotateTimeline(frameCount, bezierCount, boneIndex), 1, 1);
					break;
				case BONE_TRANSLATE:
					readTimeline(input, timelines, new (__FILE__, __LINE__) TranslateTimeline(frameCount, bezierCount, boneIndex), 2, scale);
					break;
				case BONE_TRANSLATEX:
					readTimeline(input, timelines, new (__FILE__, __LINE__) TranslateXTimeline(frameCount, bezierCount, boneIndex), 1, scale);
					break;
				case BONE_TRANSLATEY:
					readTimeline(input, timelines, new (__FILE__, __LINE__) TranslateYTimeline(frameCount, bezierCount, boneIndex), 1, scale);
					break;
				case BONE_SCALE:
					readTimeline(input, timelines, new (__FILE__, __LINE__) ScaleTimeline(frameCount, bezierCount, boneIndex), 2, 1);
					break;
				case BONE_SCALEX:
					readTimeline(input, timelines, new (__FILE__, __LINE__) ScaleXTimeline(frameCount, bezierCount, boneIndex), 1, 1);
					break;
				case BONE_SCALEY:
					readTimeline(input, timelines, new (__FILE__, __LINE__) ScaleYTimeline(frameCount, bezierCount, boneIndex), 1, 1);
					break;
				case BONE_SHEAR:
					readTimeline(input, timelines, new (__FILE__, __LINE__) ShearTimeline(frameCount, bezierCount, boneIndex), 2, 1);
					break;
				case BONE_SHEARX:
					readTimeline(input, timelines, new (__FILE__, __LINE__) ShearXTimeline(frameCount, bezierCount, boneIndex), 1, 1);
					break;
				case BONE_SHEARY:
					readTimeline(input, timelines, new (__FILE__, __LINE__) ShearYTimeline(frameCount, bezierCount, boneIndex), 1, 1);
					break;
				default:
					BINARY_ERROR("Invalid bone timeline type: ", String().append(type));
			}
		}
	}

	// IK constraint timelines.
	for (int i = 0, n = input.readInt(true); i < n; i++) {
		if (input.overflow) return false;
		int index = input.readInt(true), frameCount = readCount(input), frameLast = frameCount - 1;
		if (index < 0 || index >= (int) skeletonData._constraints.size() ||
			!skeletonData._constraints[index]->getRTTI().instanceOf(IkConstraintData::rtti))
			BINARY_ERROR("IK constraint not found: ", String().append(index));
		IkConstraintTimeline *timeline = new (__FILE__, __LINE__) IkConstraintTimeline(frameCount, readCount(input), index);
		timelines.add(timeline);
		int flags = input.read();
		float time = input.readFloat(), mix = (flags & 1) != 0 ? ((flags & 2) != 0 ? input.readFloat() : 1) : 0;
		float softness = (flags & 4) != 0 ? input.readFloat() * scale : 0;
		if (frameCount == 0) return false;// Java throws for curve timelines without frames.
		for (int frame = 0, bezier = 0;; frame++) {
			timeline->setFrame(frame, time, mix, softness, (flags & 8) != 0 ? 1 : -1, (flags & 16) != 0, (flags & 32) != 0);
			if (frame == frameLast || input.overflow) break;
			flags = input.read();
			float time2 = input.readFloat(), mix2 = (flags & 1) != 0 ? ((flags & 2) != 0 ? input.readFloat() : 1) : 0;
			float softness2 = (flags & 4) != 0 ? input.readFloat() * scale : 0;
			if ((flags & 64) != 0)
				timeline->setStepped(frame);
			else if ((flags & 128) != 0) {
				setBezier(input, timeline, bezier++, frame, 0, time, time2, mix, mix2, 1);
				setBezier(input, timeline, bezier++, frame, 1, time, time2, softness, softness2, scale);
			}
			time = time2;
			mix = mix2;
			softness = softness2;
		}
	}

	// Transform constraint timelines.
	for (int i = 0, n = input.readInt(true); i < n; i++) {
		if (input.overflow) return false;
		int index = input.readInt(true), frameCount = readCount(input);
		if (index < 0 || index >= (int) skeletonData._constraints.size() ||
			!skeletonData._constraints[index]->getRTTI().instanceOf(TransformConstraintData::rtti))
			BINARY_ERROR("Transform constraint not found: ", String().append(index));
		TransformConstraintData *data = static_cast<TransformConstraintData *>(skeletonData._constraints[index]);
		readTimeline(input, timelines, new (__FILE__, __LINE__) TransformConstraintTimeline(frameCount, readCount(input), index), 8, 1,
					 data->mapped());
	}

	// Path constraint timelines.
	for (int i = 0, n = input.readInt(true); i < n; i++) {
		int index = input.readInt(true);
		if (index < 0 || index >= (int) skeletonData._constraints.size() ||
			!skeletonData._constraints[index]->getRTTI().instanceOf(PathConstraintData::rtti))
			BINARY_ERROR("Path constraint not found: ", String().append(index));
		PathConstraintData *data = static_cast<PathConstraintData *>(skeletonData._constraints[index]);
		for (int ii = 0, nn = input.readInt(true); ii < nn; ii++) {
			if (input.overflow) return false;
			int type = input.readByte(), frameCount = readCount(input), bezierCount = readCount(input);
			switch (type) {
				case PATH_POSITION:
					readTimeline(input, timelines, new (__FILE__, __LINE__) PathConstraintPositionTimeline(frameCount, bezierCount, index), 1,
								 data->_positionMode == PositionMode_Fixed ? scale : 1);
					break;
				case PATH_SPACING:
					readTimeline(input, timelines, new (__FILE__, __LINE__) PathConstraintSpacingTimeline(frameCount, bezierCount, index), 1,
								 data->_spacingMode == SpacingMode_Length || data->_spacingMode == SpacingMode_Fixed ? scale : 1);
					break;
				case PATH_MIX:
					readTimeline(input, timelines, new (__FILE__, __LINE__) PathConstraintMixTimeline(frameCount, bezierCount, index), 3, 1);
					break;
				default:
					BINARY_ERROR("Invalid path constraint timeline type: ", String().append(type));
			}
		}
	}

	// Physics timelines.
	for (int i = 0, n = input.readInt(true); i < n; i++) {
		int index = input.readInt(true) - 1;
		if (index != -1 &&
			(index < 0 || index >= (int) skeletonData._constraints.size() ||
			 !skeletonData._constraints[index]->getRTTI().instanceOf(PhysicsConstraintData::rtti)))
			BINARY_ERROR("Physics constraint not found: ", String().append(index));
		for (int ii = 0, nn = input.readInt(true); ii < nn; ii++) {
			if (input.overflow) return false;
			int type = input.readByte(), frameCount = readCount(input);
			if (type == PHYSICS_RESET) {
				PhysicsConstraintResetTimeline *timeline = new (__FILE__, __LINE__) PhysicsConstraintResetTimeline(frameCount, index);
				timelines.add(timeline);
				for (int frame = 0; frame < frameCount; frame++) timeline->setFrame(frame, input.readFloat());
				continue;
			}
			int bezierCount = readCount(input);
			CurveTimeline1 *timeline;
			switch (type) {
				case PHYSICS_INERTIA:
					timeline = new (__FILE__, __LINE__) PhysicsConstraintInertiaTimeline(frameCount, bezierCount, index);
					break;
				case PHYSICS_STRENGTH:
					timeline = new (__FILE__, __LINE__) PhysicsConstraintStrengthTimeline(frameCount, bezierCount, index);
					break;
				case PHYSICS_DAMPING:
					timeline = new (__FILE__, __LINE__) PhysicsConstraintDampingTimeline(frameCount, bezierCount, index);
					break;
				case PHYSICS_MASS:
					timeline = new (__FILE__, __LINE__) PhysicsConstraintMassTimeline(frameCount, bezierCount, index);
					break;
				case PHYSICS_WIND:
					timeline = new (__FILE__, __LINE__) PhysicsConstraintWindTimeline(frameCount, bezierCount, index);
					break;
				case PHYSICS_GRAVITY:
					timeline = new (__FILE__, __LINE__) PhysicsConstraintGravityTimeline(frameCount, bezierCount, index);
					break;
				case PHYSICS_MIX:
					timeline = new (__FILE__, __LINE__) PhysicsConstraintMixTimeline(frameCount, bezierCount, index);
					break;
				default:
					BINARY_ERROR("Invalid physics constraint timeline type: ", String().append(type));
			}
			readTimeline(input, timelines, timeline, 1, 1);
		}
	}

	// Slider timelines.
	for (int i = 0, n = input.readInt(true); i < n; i++) {
		int index = input.readInt(true);
		if (index < 0 || index >= (int) skeletonData._constraints.size() || !skeletonData._constraints[index]->getRTTI().instanceOf(SliderData::rtti))
			BINARY_ERROR("Slider not found: ", String().append(index));
		for (int ii = 0, nn = input.readInt(true); ii < nn; ii++) {
			if (input.overflow) return false;
			int type = input.readByte(), frameCount = readCount(input), bezierCount = readCount(input);
			CurveTimeline1 *timeline;
			switch (type) {
				case SLIDER_TIME:
					timeline = new (__FILE__, __LINE__) SliderTimeline(frameCount, bezierCount, index);
					break;
				case SLIDER_MIX:
					timeline = new (__FILE__, __LINE__) SliderMixTimeline(frameCount, bezierCount, index);
					break;
				default:
					BINARY_ERROR("Invalid slider timeline type: ", String().append(type));
			}
			readTimeline(input, timelines, timeline, 1, 1);
		}
	}

	// Range constraint timelines.
	for (int i = 0, n = input.readInt(true); i < n; i++) {
		int index = input.readInt(true);
		if (index < 0 || index >= (int) skeletonData._constraints.size() ||
			!skeletonData._constraints[index]->getRTTI().instanceOf(RangeConstraintData::rtti))
			BINARY_ERROR("Range constraint not found: ", String().append(index));
		RangeConstraintData *data = static_cast<RangeConstraintData *>(skeletonData._constraints[index]);
		for (int ii = 0, nn = input.readInt(true); ii < nn; ii++) {
			if (input.overflow) return false;
			int type = input.readByte(), frameCount = readCount(input), bezierCount = readCount(input);
			switch (type) {
				case RANGE_MIX:
					readTimeline(input, timelines, new (__FILE__, __LINE__) RangeConstraintMixTimeline(frameCount, bezierCount, index), 1, 1);
					break;
				case RANGE_LIMITS: {
					int propertyCount = (int) data->_properties.size();
					Array<float> scales;
					scales.setSize(1 + (propertyCount << 1), 0);
					scales[0] = 1;
					for (int iii = 0, v = 1; iii < propertyCount; iii++, v += 2) scales[v] = scales[v + 1] = rangeScale(data->_properties[iii]);
					readTimeline(input, timelines, new (__FILE__, __LINE__) RangeConstraintTimeline(frameCount, bezierCount, index, propertyCount),
								 scales);
					break;
				}
				default:
					BINARY_ERROR("Invalid range constraint timeline type: ", String().append(type));
			}
		}
	}

	// Attachment timelines.
	for (int i = 0, n = input.readInt(true); i < n; i++) {
		int skinIndex = input.readInt(true);
		if (skinIndex < 0 || skinIndex >= (int) skeletonData._skins.size()) BINARY_ERROR("Skin not found: ", String().append(skinIndex));
		Skin *skin = skeletonData._skins[skinIndex];
		for (int ii = 0, nn = input.readInt(true); ii < nn; ii++) {
			int slotIndex = input.readInt(true);
			if (slotIndex < 0 || slotIndex >= (int) skeletonData._slots.size()) BINARY_ERROR("Slot not found: ", String().append(slotIndex));
			for (int iii = 0, nnn = input.readInt(true); iii < nnn; iii++) {
				if (input.overflow) return false;
				const char *attachmentName = input.readStringRef();
				Attachment *attachment = skin->getAttachment(slotIndex, String(attachmentName));
				int timelineType = input.readByte(), frameCount = readCount(input), frameLast = frameCount - 1;
				if (!attachment) {// Declined by the attachment loader.
					skipAttachmentTimeline(input, timelineType, frameCount);
					continue;
				}
				switch (timelineType) {
					case ATTACHMENT_DEFORM: {
						if (!attachment->getRTTI().instanceOf(VertexAttachment::rtti))
							BINARY_ERROR("Deform attachment is not a vertex attachment: ", attachmentName);
						VertexAttachment *vertexAttachment = static_cast<VertexAttachment *>(attachment);
						Array<float> &vertices = vertexAttachment->getVertices();
						int deformLength = (int) vertexAttachment->getDeformLength();
						int split = (int) vertexAttachment->getUnweightedVertexCount();
						bool unweighted = split == deformLength;

						DeformTimeline *timeline = new (__FILE__, __LINE__)
							DeformTimeline(frameCount, readCount(input), slotIndex, *vertexAttachment);
						timelines.add(timeline);

						float time = input.readFloat();
						Array<float> deform;
						if (frameCount == 0) return false;// Java throws for curve timelines without frames.
						for (int frame = 0, bezier = 0;; frame++) {
							int end = input.readInt(true);
							if (end == 0) {
								if (unweighted)
									deform.clearAndAddAll(vertices);
								else {
									deform.setSize(deformLength, 0);
									for (int v = 0; v < deformLength; v++) deform[v] = v < split ? vertices[v] : 0;
								}
							} else {
								deform.setSize(deformLength, 0);
								for (int v = 0; v < deformLength; v++) deform[v] = 0;
								int start = input.readInt(true);
								end += start;
								if (start < 0 || end > deformLength) BINARY_ERROR("Invalid deform vertices: ", attachmentName);
								if (scale == 1) {
									for (int v = start; v < end; v++) deform[v] = input.readFloat();
								} else {
									for (int v = start; v < end; v++) deform[v] = input.readFloat() * scale;
								}
								for (int v = 0; v < split; v++) deform[v] += vertices[v];
							}
							timeline->setFrame(frame, time, deform);
							if (frame == frameLast || input.overflow) break;
							float time2 = input.readFloat();
							switch (input.readByte()) {
								case CURVE_STEPPED:
									timeline->setStepped(frame);
									break;
								case CURVE_BEZIER:
									setBezier(input, timeline, bezier++, frame, 0, time, time2, 0, 1, 1);
									break;
							}
							time = time2;
						}
						break;
					}
					case ATTACHMENT_SCISSOR: {
						if (!attachment->getRTTI().instanceOf(ScissorAttachment::rtti))
							BINARY_ERROR("Scissor timeline attachment is not a scissor: ", attachmentName);
						readTimeline(input, timelines,
									 new (__FILE__, __LINE__)
										 ScissorTimeline(frameCount, readCount(input), slotIndex, *static_cast<ScissorAttachment *>(attachment)),
									 2, scale);
						break;
					}
					case ATTACHMENT_SEQUENCE: {
						SequenceTimeline *timeline = new (__FILE__, __LINE__) SequenceTimeline(frameCount, slotIndex, *attachment);
						timelines.add(timeline);
						for (int frame = 0; frame < frameCount; frame++) {
							float time = input.readFloat();
							int modeAndIndex = input.readInt();
							float delay = input.readFloat();
							timeline->setFrame(frame, time, (SequenceMode) readEnum(input, modeAndIndex & 0xf, SequenceMode_pingpongReverse),
											   modeAndIndex >> 4, delay);
						}
						break;
					}
					case ATTACHMENT_STYLE: {
						if (!attachment->getRTTI().instanceOf(ShapeAttachment::rtti))
							BINARY_ERROR("Style timeline attachment is not a shape: ", attachmentName);
						ShapeAttachment *shape = static_cast<ShapeAttachment *>(attachment);
						int styleFlags = input.readByte();
						int blockIndex = input.readInt(true);
						float valueScale = (styleFlags & STYLE_SCALED) != 0 ? scale : 1;
						// The timelines write the shape's style block at the index: validate it like SkeletonJson's styleBlockIndex.
						int blockSize = (int) shape->getSetupBlock().size();
						if ((styleFlags & 7) != STYLE_ARRAY) {
							int n = (styleFlags & 7) == STYLE_COLOR ? 4 : 1;
							if (blockIndex < 0 || blockIndex > blockSize - n) BINARY_ERROR("Invalid style timeline block index: ", attachmentName);
						}
						switch (styleFlags & 7) {
							case STYLE_VALUE:
								readTimeline(input, timelines,
											 new (__FILE__, __LINE__) StyleTimeline1(frameCount, readCount(input), slotIndex, *shape, blockIndex), 1,
											 valueScale);
								break;
							case STYLE_COLOR:
								readColorTimeline(input, timelines,
												  new (__FILE__, __LINE__)
													  StyleColorTimeline(frameCount, readCount(input), slotIndex, *shape, blockIndex),
												  4);
								break;
							case STYLE_BOOL: {
								StyleBoolTimeline *timeline = new (__FILE__, __LINE__) StyleBoolTimeline(frameCount, slotIndex, *shape, blockIndex);
								timelines.add(timeline);
								for (int frame = 0; frame < frameCount; frame++) {
									float time = input.readFloat();
									timeline->setFrame(frame, time, input.readBoolean());
								}
								break;
							}
							case STYLE_ARRAY: {
								int count = input.readInt(true), scaled = (styleFlags & STYLE_SCALED) != 0 ? input.readInt(true) : 0;
								if (count < 0 || blockIndex < 0 || blockIndex > blockSize - count)
									BINARY_ERROR("Invalid style timeline block index: ", attachmentName);
								StyleArrayTimeline *timeline = new (__FILE__, __LINE__)
									StyleArrayTimeline(frameCount, readCount(input), slotIndex, *shape, blockIndex, count);
								timelines.add(timeline);
								float time = input.readFloat();
								Array<float> values;
								if (frameCount == 0) return false;// Java throws for curve timelines without frames.
								for (int frame = 0, bezier = 0;; frame++) {
									readFloatArray(input, count, 1, values);
									for (int v = 0; v < scaled && v < count; v++) values[v] *= scale;
									timeline->setFrame(frame, time, values);
									if (frame == frameLast || input.overflow) break;
									float time2 = input.readFloat();
									switch (input.readByte()) {
										case CURVE_STEPPED:
											timeline->setStepped(frame);
											break;
										case CURVE_BEZIER:
											setBezier(input, timeline, bezier++, frame, 0, time, time2, 0, 1, 1);
											break;
									}
									time = time2;
								}
								break;
							}
							case STYLE_SEQUENCE: {
								StyleSequenceTimeline *timeline = new (__FILE__, __LINE__)
									StyleSequenceTimeline(frameCount, slotIndex, *shape, blockIndex);
								timelines.add(timeline);
								for (int frame = 0; frame < frameCount; frame++) {
									float time = input.readFloat();
									int modeAndIndex = input.readInt();
									float delay = input.readFloat();
									timeline->setFrame(frame, time, (SequenceMode) readEnum(input, modeAndIndex & 0xf, SequenceMode_pingpongReverse),
													   modeAndIndex >> 4, delay);
								}
								break;
							}
							default:
								BINARY_ERROR("Invalid style timeline type: ", String().append(styleFlags & 7));
						}
						break;
					}
					default:
						BINARY_ERROR("Invalid attachment timeline type: ", String().append(timelineType));
				}
			}
		}
	}

	// Draw order timeline.
	int slotCount = (int) skeletonData._slots.size();
	int drawOrderCount = readCount(input);
	if (drawOrderCount > 0) {
		DrawOrderTimeline *timeline = new (__FILE__, __LINE__) DrawOrderTimeline(drawOrderCount);
		timelines.add(timeline);
		for (int i = 0; i < drawOrderCount && !input.overflow; i++) {
			float time = input.readFloat();
			Array<int> *drawOrder = readDrawOrder(input, slotCount);
			timeline->setFrame(i, time, drawOrder);
			delete drawOrder;
		}
	}

	// Draw order folder timelines.
	int folderCount = input.readInt(true);
	for (int i = 0; i < folderCount; i++) {
		if (input.overflow) return false;
		int folderSlotCount = readCount(input);
		Array<int> folderSlots;
		for (int ii = 0; ii < folderSlotCount && !input.overflow; ii++) {
			int folderSlot = input.readInt(true);
			if (folderSlot < 0 || folderSlot >= slotCount || folderSlots.contains(folderSlot))
				BINARY_ERROR("Invalid draw order folder slot: ", String().append(folderSlot));
			folderSlots.add(folderSlot);
		}
		int keyCount = readCount(input);
		DrawOrderFolderTimeline *timeline = new (__FILE__, __LINE__) DrawOrderFolderTimeline(keyCount, folderSlots, slotCount);
		timelines.add(timeline);
		for (int ii = 0; ii < keyCount && !input.overflow; ii++) {
			float time = input.readFloat();
			Array<int> *drawOrder = readDrawOrder(input, folderSlotCount);
			timeline->setFrame(ii, time, drawOrder);
			delete drawOrder;
		}
	}

	// Event timeline.
	int eventCount = readCount(input);
	if (eventCount > 0) {
		EventTimeline *timeline = new (__FILE__, __LINE__) EventTimeline(eventCount);
		timelines.add(timeline);
		for (int i = 0; i < eventCount; i++) {
			if (input.overflow) return false;
			float time = input.readFloat();
			int eventIndex = input.readInt(true);
			if (eventIndex < 0 || eventIndex >= (int) skeletonData._events.size()) BINARY_ERROR("Event not found: ", String().append(eventIndex));
			EventData *eventData = skeletonData._events[eventIndex];
			Event *event = new (__FILE__, __LINE__) Event(time, *eventData);
			event->_intValue = input.readInt(false);
			event->_floatValue = input.readFloat();
			char *stringValue = input.readString();
			if (stringValue)
				event->_stringValue.own(stringValue);
			else
				event->_stringValue = eventData->_setupPose._stringValue;
			if (eventData->_hasAudioPath) {
				event->_volume = input.readFloat();
				event->_balance = input.readFloat();
			}
			timeline->setFrame(i, *event);
		}
	}
	return !input.overflow;
}

void SkeletonBinary::skipAttachmentTimeline(DataInput &input, int timelineType, int frameCount) {
	switch (timelineType) {
		case ATTACHMENT_DEFORM: {
			input.readInt(true);
			input.readFloat();
			for (int frame = 0; !input.overflow; frame++) {
				int end = input.readInt(true);
				if (end != 0) {
					input.readInt(true);
					input.skip(end << 2);
				}
				if (frame == frameCount - 1) break;
				input.readFloat();
				if (input.readByte() == CURVE_BEZIER) input.skip(16);
			}
			break;
		}
		case ATTACHMENT_SEQUENCE:
			input.skip(frameCount * 12);
			break;
		case ATTACHMENT_SCISSOR:
			skipCurves(input, frameCount, 8, 32);
			break;
		case ATTACHMENT_STYLE: {
			int styleFlags = input.readByte();
			input.readInt(true);
			switch (styleFlags & 7) {
				case STYLE_VALUE:
					skipCurves(input, frameCount, 4, 16);
					break;
				case STYLE_COLOR:
					skipCurves(input, frameCount, 4, 64);
					break;
				case STYLE_BOOL:
					input.skip(frameCount * 5);
					break;
				case STYLE_ARRAY: {
					int count = input.readInt(true);
					if ((styleFlags & STYLE_SCALED) != 0) input.readInt(true);
					input.readInt(true);
					input.readFloat();
					for (int frame = 0; !input.overflow; frame++) {
						input.skip(count << 2);
						if (frame == frameCount - 1) break;
						input.readFloat();
						if (input.readByte() == CURVE_BEZIER) input.skip(16);
					}
					break;
				}
				case STYLE_SEQUENCE:
					input.skip(frameCount * 12);
					break;
			}
			break;
		}
	}
}

/// Skips what readTimeline() and readColorTimeline() read, after a bezier count.
void SkeletonBinary::skipCurves(DataInput &input, int frameCount, int valueBytes, int bezierBytes) {
	input.readInt(true);
	input.skip(4 + valueBytes);
	for (int frame = 1; frame < frameCount && !input.overflow; frame++) {
		input.skip(4 + valueBytes);
		if (input.readByte() == CURVE_BEZIER) input.skip(bezierBytes);
	}
}

/// Reads the blend mode, spill, fallback, and amount of a BlendPose. Returns false with an error for an invalid mode or fallback,
/// where the reference runtime throws.
bool SkeletonBinary::readBlend(DataInput &input, BlendPose &pose, int blend, const String &name) {
	if ((blend & 31) > BlendMode_Hidden) BINARY_ERROR("Invalid blend mode: ", name);
	pose._blendMode = (BlendMode) (blend & 31);
	pose._blendSpill = (blend & 64) != 0;
	if ((blend & 128) != 0) {
		int fallback = input.readByte();
		if (fallback < 0 || fallback > BlendMode_Hidden || !pose.setBlendFallback((BlendMode) fallback))
			BINARY_ERROR("Invalid blend fallback: ", name);
	}
	if (BlendMode_hasAmount(pose._blendMode)) pose._blendAmount = input.readFloat();
	return true;
}

void SkeletonBinary::readBlendTimeline(DataInput &input, Array<Timeline *> &timelines, BlendTimeline *timeline) {
	timelines.add(timeline);
	if (timeline->getFrameCount() == 0) {// Java throws for curve timelines without frames.
		input.overflow = true;
		return;
	}
	float time = input.readFloat(), amount = input.readFloat();
	for (int frame = 0, bezier = 0, frameLast = (int) timeline->getFrameCount() - 1; !input.overflow; frame++) {
		int blend = input.readByte(), fallback = (blend & 128) != 0 ? input.readByte() : (int) BlendMode_Normal;
		if ((blend & 31) > BlendMode_Hidden || fallback < 0 || fallback > BlendMode_Hidden ||
			!timeline->setFrame(frame, time, (BlendMode) (blend & 31), (BlendMode) fallback, (blend & 64) != 0, amount)) {
			// The reference runtime throws.
			setError("Invalid blend timeline mode: ", String().append(blend & 31).append(", fallback: ").append(fallback));
			input.overflow = true;
			input.cursor = input.end;
			return;
		}
		if (frame == frameLast) break;
		float time2 = input.readFloat(), amount2 = input.readFloat();
		switch (input.readByte()) {
			case CURVE_STEPPED:
				timeline->setStepped(frame);
				break;
			case CURVE_BEZIER:
				setBezier(input, timeline, bezier++, frame, 0, time, time2, amount, amount2, 1);
				break;
		}
		time = time2;
		amount = amount2;
	}
}

void SkeletonBinary::readColorTimeline(DataInput &input, Array<Timeline *> &timelines, CurveTimeline *timeline, int n) {
	timelines.add(timeline);
	if (timeline->getFrameCount() == 0) {// Java throws for curve timelines without frames.
		input.overflow = true;
		return;
	}
	float *frames = timeline->getFrames().buffer();
	int entries = n + 1;
	frames[0] = input.readFloat();
	for (int i = 1; i <= n; i++) frames[i] = input.read() / 255.0f;
	for (int frame = 0, f = 0, bezier = 0, frameLast = (int) timeline->getFrameCount() - 1; frame < frameLast && !input.overflow;
		 frame++, f += entries) {
		int nf = f + entries;
		frames[nf] = input.readFloat();
		for (int i = 1; i <= n; i++) frames[nf + i] = input.read() / 255.0f;
		switch (input.readByte()) {
			case CURVE_STEPPED:
				timeline->setStepped(frame);
				break;
			case CURVE_BEZIER: {
				float time = frames[f], time2 = frames[nf];
				for (int i = 1; i <= n; i++) setBezier(input, timeline, bezier++, frame, i - 1, time, time2, frames[f + i], frames[nf + i], 1);
				break;
			}
		}
	}
}

/// @param mapped A bit for each value that is read. Other values are 0 and have no curve.
void SkeletonBinary::readTimeline(DataInput &input, Array<Timeline *> &timelines, CurveTimeline *timeline, int n, float scale, int mapped) {
	timelines.add(timeline);
	if (timeline->getFrameCount() == 0) {// Java throws for curve timelines without frames.
		input.overflow = true;
		return;
	}
	float *frames = timeline->getFrames().buffer();
	int entries = n + 1;
	frames[0] = input.readFloat();
	for (int i = 1; i <= n; i++)
		if ((mapped & 1 << (i - 1)) != 0) frames[i] = input.readFloat() * scale;
	for (int frame = 0, f = 0, bezier = 0, frameLast = (int) timeline->getFrameCount() - 1; frame < frameLast && !input.overflow;
		 frame++, f += entries) {
		int nf = f + entries;
		frames[nf] = input.readFloat();
		for (int i = 1; i <= n; i++)
			if ((mapped & 1 << (i - 1)) != 0) frames[nf + i] = input.readFloat() * scale;
		switch (input.readByte()) {
			case CURVE_STEPPED:
				timeline->setStepped(frame);
				break;
			case CURVE_BEZIER: {
				float time = frames[f], time2 = frames[nf];
				for (int i = 1; i <= n; i++) {
					if ((mapped & 1 << (i - 1)) != 0)
						setBezier(input, timeline, bezier++, frame, i - 1, time, time2, frames[f + i], frames[nf + i], scale);
					else
						timeline->setBezier(bezier++, frame, i - 1, time, 0, time, 0, time2, 0, time2, 0);
				}
				break;
			}
		}
	}
}

/// Reads a timeline with a scale for each value.
void SkeletonBinary::readTimeline(DataInput &input, Array<Timeline *> &timelines, CurveTimeline *timeline, Array<float> &scales) {
	timelines.add(timeline);
	if (timeline->getFrameCount() == 0) {// Java throws for curve timelines without frames.
		input.overflow = true;
		return;
	}
	float *frames = timeline->getFrames().buffer();
	int n = (int) scales.size(), entries = n + 1;
	frames[0] = input.readFloat();
	for (int i = 1; i <= n; i++) frames[i] = input.readFloat() * scales[i - 1];
	for (int frame = 0, f = 0, bezier = 0, frameLast = (int) timeline->getFrameCount() - 1; frame < frameLast && !input.overflow;
		 frame++, f += entries) {
		int nf = f + entries;
		frames[nf] = input.readFloat();
		for (int i = 1; i <= n; i++) frames[nf + i] = input.readFloat() * scales[i - 1];
		switch (input.readByte()) {
			case CURVE_STEPPED:
				timeline->setStepped(frame);
				break;
			case CURVE_BEZIER: {
				float time = frames[f], time2 = frames[nf];
				for (int i = 1; i <= n; i++)
					setBezier(input, timeline, bezier++, frame, i - 1, time, time2, frames[f + i], frames[nf + i], scales[i - 1]);
				break;
			}
		}
	}
}

float SkeletonBinary::rangeScale(RangeProperty property) {
	switch (property) {
		case RangeProperty_X:
		case RangeProperty_Y:
		case RangeProperty_Distance:
			return _scale;
		default:
			return 1;
	}
}

VertexSource *SkeletonBinary::readVertexSource(DataInput &input, SkeletonData &skeletonData) {
	int slotIndex = input.readInt(true), skinIndex = input.readInt(true);
	const char *name = input.readStringRef();
	if (slotIndex < 0 || slotIndex >= (int) skeletonData._slots.size() || skinIndex < 0 || skinIndex >= (int) skeletonData._skins.size())
		BINARY_ERROR("Vertex source attachment not found: ", name);
	SlotData *slot = skeletonData._slots[slotIndex];
	Skin *skin = skeletonData._skins[skinIndex];
	Attachment *attachment = skin->getAttachment(slot->getIndex(), String(name));
	if (!attachment || !attachment->getRTTI().instanceOf(VertexAttachment::rtti)) BINARY_ERROR("Vertex source attachment not found: ", name);
	VertexSource *source = new (__FILE__, __LINE__) VertexSource(*slot, *static_cast<VertexAttachment *>(attachment));
	Array<int> &vertices = source->_vertices;
	vertices[0] = input.readInt(true);
	vertices[1] = input.readInt(true);
	vertices[2] = input.readInt(true);
	for (int i = 0, count = (int) source->getAttachment().getWorldVerticesLength() >> 1; i < 3; i++) {
		if (vertices[i] < 0 || vertices[i] >= count) {
			delete source;
			BINARY_ERROR("Invalid vertex source vertex: ", name);
		}
	}
	float weight1 = input.readFloat();
	float weight2 = input.readFloat();
	source->setWeights(weight1, weight2);
	float scale = _scale;
	float x1 = input.readFloat() * scale, y1 = input.readFloat() * scale, x2 = input.readFloat() * scale, y2 = input.readFloat() * scale;
	source->setReference(x1, y1, x2, y2);
	source->update();
	return source;
}

BoneData *SkeletonBinary::readOptionalBone(DataInput &input, Array<BoneData *> &bones) {
	int index = input.readInt(true);
	if (index == 0) return NULL;
	if (index < 0 || index > (int) bones.size()) {// Invalid data: the reference runtime throws.
		input.overflow = true;
		input.cursor = input.end;
		return NULL;
	}
	return bones[index - 1];
}

Array<int> *SkeletonBinary::readDrawOrder(DataInput &input, int slotCount) {
	int changeCount = input.readInt(true);
	if (changeCount == 0) return NULL;
	if (changeCount < 0 || changeCount > slotCount) {
		input.overflow = true;
		return NULL;
	}
	Array<int> *drawOrder = new (__FILE__, __LINE__) Array<int>();
	drawOrder->setSize(slotCount, -1);
	for (int i = 0; i < slotCount; i++) (*drawOrder)[i] = -1;
	Array<int> unchanged;
	unchanged.setSize(slotCount - changeCount, 0);
	int originalIndex = 0, unchangedIndex = 0;
	for (int i = 0; i < changeCount; i++) {
		int slotIndex = input.readInt(true);
		if (slotIndex < originalIndex || slotIndex >= slotCount) {
			input.overflow = true;
			delete drawOrder;
			return NULL;
		}
		// Collect unchanged items.
		while (originalIndex != slotIndex) unchanged[unchangedIndex++] = originalIndex++;
		// Set changed items.
		int index = originalIndex + input.readInt(true);
		if (index < 0 || index >= slotCount) {
			input.overflow = true;
			delete drawOrder;
			return NULL;
		}
		if ((*drawOrder)[index] != -1) {// Two slots moved to the same index.
			input.overflow = true;
			delete drawOrder;
			return NULL;
		}
		(*drawOrder)[index] = originalIndex++;
	}
	// Collect remaining unchanged items.
	while (originalIndex < slotCount) unchanged[unchangedIndex++] = originalIndex++;
	// Fill in unchanged items.
	for (int i = slotCount - 1; i >= 0; i--)
		if ((*drawOrder)[i] == -1) (*drawOrder)[i] = unchanged[--unchangedIndex];
	return drawOrder;
}

void SkeletonBinary::setBezier(DataInput &input, CurveTimeline *timeline, int bezier, int frame, int value, float time1, float time2, float value1,
							   float value2, float scale) {
	if ((size_t) bezier >= (timeline->getCurves().size() - timeline->getFrameCount()) / CurveTimeline::BEZIER_SIZE) {
		// More beziers than the timeline was created with.
		input.overflow = true;
		input.cursor = input.end;
		return;
	}
	float cx1 = input.readFloat();
	float cy1 = input.readFloat() * scale;
	float cx2 = input.readFloat();
	float cy2 = input.readFloat() * scale;
	timeline->setBezier(bezier, frame, value, time1, value1, cx1, cy1, cx2, cy2, time2, value2);
}
