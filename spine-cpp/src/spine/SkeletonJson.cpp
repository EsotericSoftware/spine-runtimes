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

#include <spine/SkeletonJson.h>

#include <spine/Animation.h>
#include <spine/ArrayUtils.h>
#include <spine/Atlas.h>
#include <spine/Attachment.h>
#include <spine/AttachmentLoader.h>
#include <spine/AttachmentTimeline.h>
#include <spine/AttachmentType.h>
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
#include <spine/Inherit.h>
#include <spine/InheritTimeline.h>
#include <spine/Json.h>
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
#include <spine/VertexAttachment.h>
#include <spine/VertexSource.h>

#include <math.h>
#include <stdio.h>
#include <string.h>

using namespace spine;

#define JSON_ERROR(message, value)                                                                                                                   \
	do {                                                                                                                                             \
		setError(message, value);                                                                                                                    \
		return 0;                                                                                                                                    \
	} while (0)

#define JSON_CHECK()                                                                                                                                 \
	do {                                                                                                                                             \
		if (failed()) return 0;                                                                                                                      \
	} while (0)

static inline Json *child(Json *map, const char *name) {
	Json *item = Json::getItem(map, name);
	return item ? Json::getItem(item, 0) : NULL;
}

static inline bool equals(const char *a, const char *b) {
	return a != NULL && b != NULL && strcmp(a, b) == 0;
}

/// The string value of an array entry, or "" if it is not a string. A macro so it has SkeletonJson's access to Json.
#define stringValue(entry) ((entry)->_type == Json::JSON_STRING && (entry)->_valueString != NULL ? (entry)->_valueString : "")

static const char *rangePropertyNames[] = {"rotate", "x", "y", "scaleX", "scaleY", "shearY", "distance", "direction"};

static int rangeProperty(const char *type) {
	for (int i = 0; i < 8; i++)
		if (equals(rangePropertyNames[i], type)) return i;
	return -1;
}

static float propertyScale(const char *type, float scale) {
	if (equals(type, "x") || equals(type, "y") || equals(type, "distance")) return scale;
	return 1;
}

static int joinValueOf(const char *value) {
	static const char *names[] = {"bevel", "none", "scallop", "miter", "miterClip", "arc", "round"};
	for (int i = 0; i < 7; i++)
		if (equals(names[i], value)) return i;
	return -1;
}

static int capValueOf(const char *value) {
	static const char *names[] = {"butt", "square", "triangle", "round", "arc"};
	for (int i = 0; i < 5; i++)
		if (equals(names[i], value)) return i;
	return -1;
}

static int alignValueOf(const char *value) {
	static const char *names[] = {"center", "inside", "outside"};
	for (int i = 0; i < 3; i++)
		if (equals(names[i], value)) return i;
	return -1;
}

/// Like BlendMode.valueOf: -1 for an unknown name.
static int blendModeValueOf(const char *value) {
	static const char *names[] = {"normal", "additive", "multiply", "multiply2", "screen", "darken", "lighten", "subtract",
		"exclusion", "linearBurn", "darkerColor", "colorBurn", "lighterColor", "colorDodge", "overlay", "softLight",
		"hardLight", "vividLight", "linearLight", "pinLight", "hardMix", "difference", "divide", "hue", "saturation", "color",
		"luminosity", "hidden"};
	for (int i = 0; i < (int) (sizeof(names) / sizeof(names[0])); i++)
		if (strcmp(value, names[i]) == 0) return i;
	return -1;
}

static int paintTypeValueOf(const char *value) {
	static const char *names[] = {"linear", "radial", "focalRadial", "conic", "texture"};
	for (int i = 0; i < 5; i++)
		if (equals(names[i], value)) return i;
	return -1;
}

static int tileValueOf(const char *value) {
	static const char *names[] = {"clamp", "repeat", "reflect", "none"};
	for (int i = 0; i < 4; i++)
		if (equals(names[i], value)) return i;
	return -1;
}

/// Returns the index of the first entry that isn't ascending, unique, and below the count, else -1.
static int invalidContour(Array<int> &contours, int count) {
	for (int i = 0, previous = -1, n = (int) contours.size(); i < n; i++) {
		int c = contours[i];
		if (c <= previous || c >= count) return i;
		previous = c;
	}
	return -1;
}

static int hexValue(char c) {
	if (c >= '0' && c <= '9') return c - '0';
	if (c >= 'a' && c <= 'f') return c - 'a' + 10;
	if (c >= 'A' && c <= 'F') return c - 'A' + 10;
	return 0;
}

static void hex(const char *color, float *frames, int f, int n) {
	size_t length = color ? strlen(color) : 0;
	for (int i = 0, c = 0; i < n; i++, c += 2) {
		int value = (size_t) c + 1 < length ? (hexValue(color[c]) << 4) | hexValue(color[c + 1]) : 0;
		frames[f + i] = value / 255.0f;
	}
}

static void color(Json *keyMap, float *frames, int f, int n) {
	if (n > 4) {
		hex(Json::getString(keyMap, "light", NULL), frames, f, n - 3);
		hex(Json::getString(keyMap, "dark", NULL), frames, f + n - 3, 3);
	} else
		hex(Json::getString(keyMap, "color", NULL), frames, f, n);
}

static void values(Json *keyMap, float *frames, int f, const char **names, int n, const float *defaults, float scale, int mapped) {
	for (int i = 0; i < n; i++) {
		if ((mapped & 1 << i) == 0) continue;
		float defaultValue = defaults[i];
		if (defaultValue != defaultValue)// Previous value, eg mixY defaults to mixX, or 1 when the previous isn't mapped.
			defaultValue = (mapped & 1 << (i - 1)) != 0 ? frames[f + i - 1] : 1;
		frames[f + i] = Json::getFloat(keyMap, names[i], defaultValue) * scale;
	}
}

static Stroke *stroke(Style *style) {
	return style->getRTTI().instanceOf(Stroke::rtti) ? static_cast<Stroke *>(style) : NULL;
}

SkeletonJson::SkeletonJson(Atlas &atlas) : SkeletonLoader(atlas) {
}

SkeletonJson::SkeletonJson(AttachmentLoader &attachmentLoader, bool ownsLoader) : SkeletonLoader(attachmentLoader, ownsLoader) {
}

SkeletonJson::~SkeletonJson() {
	ArrayUtils::deleteElements(_linkedMeshes);
	ArrayUtils::deleteElements(_linkedShapes);
}

void SkeletonJson::setError(const String &message, const String &value) {
	if (failed()) return;// Keep the first error.
	_error = String(message).append(value);
	if (_error.length() == 0) _error = "Error reading JSON skeleton data.";
}

SkeletonData *SkeletonJson::readSkeletonDataFile(const String &path) {
	int length;
	const char *json = SpineExtension::readFile(path, &length);
	if (length == 0 || !json) {
		_error = "";
		setError("Unable to read skeleton file: ", path);
		return NULL;
	}

	// readFile doesn't NUL terminate, which the JSON parser needs to stop at the end of malformed input.
	char *terminated = SpineExtension::alloc<char>(length + 1, __FILE__, __LINE__);
	memcpy(terminated, json, length);
	terminated[length] = 0;
	SpineExtension::free(json, __FILE__, __LINE__);
	SkeletonData *skeletonData = readSkeletonData(terminated);
	SpineExtension::free(terminated, __FILE__, __LINE__);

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

SkeletonData *SkeletonJson::readSkeletonData(const char *json) {
	_error = "";
	_attachmentLoader->clearError();
	ArrayUtils::deleteElements(_linkedMeshes);
	ArrayUtils::deleteElements(_linkedShapes);

	Json::_error = NULL;
	Json *root = new (__FILE__, __LINE__) Json(json);
	if (Json::getError()) {
		delete root;
		setError("Invalid skeleton JSON: ", Json::getError());
		return NULL;
	}

	SkeletonData *skeletonData = new (__FILE__, __LINE__) SkeletonData();
	bool success = readSkeletonData(root, skeletonData);
	delete root;
	ArrayUtils::deleteElements(_linkedMeshes);
	ArrayUtils::deleteElements(_linkedShapes);
	if (!success || failed()) {
		if (!failed()) setError("Error reading JSON skeleton data.", "");
		if (skeletonData->_version.length() > 0) _error = String(_error).append(", version: ").append(skeletonData->_version);
		delete skeletonData;
		return NULL;
	}
	return skeletonData;
}

bool SkeletonJson::readSkeletonData(Json *root, SkeletonData *skeletonData) {
	float scale = _scale;

	// Skeleton.
	Json *skeletonMap = Json::getItem(root, "skeleton");
	if (skeletonMap) {
		skeletonData->_hash = Json::getString(skeletonMap, "hash", NULL);
		skeletonData->_version = Json::getString(skeletonMap, "spine", NULL);
		if (!checkVersion(skeletonData->_version)) {
			setError(String("Skeleton data exported by Spine ").append(skeletonData->_version),
					 " is incompatible with this runtime, which requires Spine 5.0 exports.");
			return false;
		}
		skeletonData->_x = Json::getFloat(skeletonMap, "x", 0);
		skeletonData->_y = Json::getFloat(skeletonMap, "y", 0);
		skeletonData->_width = Json::getFloat(skeletonMap, "width", 0);
		skeletonData->_height = Json::getFloat(skeletonMap, "height", 0);
		skeletonData->_referenceScale = Json::getFloat(skeletonMap, "referenceScale", 100) * scale;
		skeletonData->_fps = Json::getFloat(skeletonMap, "fps", 30);
		skeletonData->_imagesPath = Json::getString(skeletonMap, "images", NULL);
		skeletonData->_audioPath = Json::getString(skeletonMap, "audio", NULL);
	}

	// Bones.
	for (Json *boneMap = child(root, "bones"); boneMap; boneMap = boneMap->_next) {
		BoneData *parent = NULL;
		const char *parentName = Json::getString(boneMap, "parent", NULL);
		if (parentName) {
			parent = skeletonData->findBone(parentName);
			if (!parent) JSON_ERROR("Parent bone not found: ", parentName);
		}
		BoneData *data = new (__FILE__, __LINE__) BoneData((int) skeletonData->_bones.size(), Json::getString(boneMap, "name", ""), parent);
		skeletonData->_bones.add(data);
		data->_length = Json::getFloat(boneMap, "length", 0) * scale;
		BonePose &setup = data->_setupPose;
		setup._x = Json::getFloat(boneMap, "x", 0) * scale;
		setup._y = Json::getFloat(boneMap, "y", 0) * scale;
		setup._rotation = Json::getFloat(boneMap, "rotation", 0);
		setup._scaleX = Json::getFloat(boneMap, "scaleX", 1);
		setup._scaleY = Json::getFloat(boneMap, "scaleY", 1);
		setup._shearX = Json::getFloat(boneMap, "shearX", 0);
		setup._shearY = Json::getFloat(boneMap, "shearY", 0);
		setup._inherit = Inherit_valueOf(Json::getString(boneMap, "inherit", "normal"));
		data->_skinRequired = Json::getBoolean(boneMap, "skin", false);

		const char *color = Json::getString(boneMap, "color", NULL);
		if (color) Color::valueOf(color, data->getColor());

		data->_icon = Json::getString(boneMap, "icon", NULL);
		data->_iconSize = Json::getFloat(boneMap, "iconSize", 1);
		data->_iconRotation = Json::getFloat(boneMap, "iconRotation", 0);
		data->_visible = Json::getBoolean(boneMap, "visible", true);
	}

	// Groups.
	Array<const char *> clipSlots, clipGroups;
	for (Json *groupMap = child(root, "groups"); groupMap; groupMap = groupMap->_next) {
		GroupData *data = new (__FILE__, __LINE__) GroupData((int) skeletonData->_groups.size(), Json::getString(groupMap, "name", ""));
		skeletonData->_groups.add(data);
		data->_combine = Json::getBoolean(groupMap, "combine", false);
		int groupBlend = blendModeValueOf(Json::getString(groupMap, "blend", "normal"));
		if (groupBlend == -1) JSON_ERROR("Invalid group blend mode: ", Json::getString(groupMap, "blend", ""));
		data->setBlendMode((BlendMode) groupBlend);
		int groupFallback = blendModeValueOf(Json::getString(groupMap, "blendFallback", "normal"));
		if (groupFallback == -1 || !data->setBlendFallback((BlendMode) groupFallback))
			JSON_ERROR("Invalid group blend fallback: ", Json::getString(groupMap, "blendFallback", ""));
		data->_blendSpill = Json::getBoolean(groupMap, "blendSpill", false);
		data->_clipInverse = Json::getBoolean(groupMap, "clipInverse", false);
		data->_clipLuminance = Json::getBoolean(groupMap, "clipLuminance", false);
		data->_setupPose._clipThreshold = Json::getFloat(groupMap, "clipThreshold", 0.5f);
		data->_setupPose._clipSoftness = Json::getFloat(groupMap, "clipSoftness", 1);
		data->_visible = Json::getBoolean(groupMap, "visible", true);

		const char *color = Json::getString(groupMap, "color", NULL);
		if (color) Color::valueOf(color, data->_setupPose._color);

		const char *dark = Json::getString(groupMap, "dark", NULL);
		if (dark) {
			data->_setupPose._darkColor = Color(1, 1, 1, 1);
			Color::valueOf(dark, data->_setupPose._darkColor);
			data->_setupPose._hasDarkColor = true;
		}

		clipSlots.add(Json::getString(groupMap, "clipSlot", NULL));
		clipGroups.add(Json::getString(groupMap, "clipGroup", NULL));
	}

	// Slots.
	for (Json *slotMap = child(root, "slots"); slotMap; slotMap = slotMap->_next) {
		const char *slotName = Json::getString(slotMap, "name", "");
		const char *boneName = Json::getString(slotMap, "bone", "");
		BoneData *boneData = skeletonData->findBone(boneName);
		if (!boneData) JSON_ERROR("Slot bone not found: ", boneName);

		SlotData *data = new (__FILE__, __LINE__) SlotData((int) skeletonData->_slots.size(), slotName, *boneData);
		skeletonData->_slots.add(data);

		const char *color = Json::getString(slotMap, "color", NULL);
		if (color) Color::valueOf(color, data->_setupPose.getColor());

		const char *dark = Json::getString(slotMap, "dark", NULL);
		if (dark) {
			data->_setupPose._darkColor = Color::valueOf(dark);
			data->_setupPose._hasDarkColor = true;
		}

		data->setAttachmentName(Json::getString(slotMap, "attachment", NULL));
		int blendMode = blendModeValueOf(Json::getString(slotMap, "blend", "normal"));
		if (blendMode == -1) JSON_ERROR("Invalid slot blend mode: ", Json::getString(slotMap, "blend", ""));
		data->_blendMode = (BlendMode) blendMode;
		int blendFallback = blendModeValueOf(Json::getString(slotMap, "blendFallback", "normal"));
		if (blendFallback == -1 || !data->setBlendFallback((BlendMode) blendFallback))
			JSON_ERROR("Invalid slot blend fallback: ", Json::getString(slotMap, "blendFallback", ""));
		data->_blendSpill = Json::getBoolean(slotMap, "blendSpill", false);
		data->_visible = Json::getBoolean(slotMap, "visible", true);

		for (Json *entry = child(slotMap, "groups"); entry; entry = entry->_next) {
			GroupData *group = skeletonData->findGroup(stringValue(entry));
			if (!group) JSON_ERROR(String("Slot group not found: ").append(stringValue(entry)), String(", slot: ").append(slotName));
			data->_groups.add(group);
		}
	}

	// Group clip slots.
	for (size_t i = 0, n = skeletonData->_groups.size(); i < n; i++) {
		GroupData *group = skeletonData->_groups[i];
		const char *name = clipSlots[i];
		if (name) {
			group->_clipSlot = skeletonData->findSlot(name);
			if (!group->_clipSlot) JSON_ERROR("Group clip slot not found: ", name);
		}
		name = clipGroups[i];
		if (name) {
			group->_clipGroup = skeletonData->findGroup(name);
			if (!group->_clipGroup) JSON_ERROR("Group clip group not found: ", name);
		}
	}

	// Constraints.
	for (Json *constraintMap = child(root, "constraints"); constraintMap; constraintMap = constraintMap->_next) {
		const char *name = Json::getString(constraintMap, "name", "");
		bool skinRequired = Json::getBoolean(constraintMap, "skin", false);
		const char *type = Json::getString(constraintMap, "type", "");
		if (equals(type, "ik")) {
			IkConstraintData *data = new (__FILE__, __LINE__) IkConstraintData(name);
			skeletonData->_constraints.add(data);
			data->_skinRequired = skinRequired;

			for (Json *entry = child(constraintMap, "bones"); entry; entry = entry->_next) {
				BoneData *bone = skeletonData->findBone(stringValue(entry));
				if (!bone) JSON_ERROR("IK bone not found: ", stringValue(entry));
				// IK reads the parent's pose: the reference runtime fails when applying.
				if (!bone->getParent()) JSON_ERROR("IK bone has no parent: ", stringValue(entry));
				data->_bones.add(bone);
			}

			const char *targetName = Json::getString(constraintMap, "target", "");
			data->_target = skeletonData->findBone(targetName);
			if (!data->_target) JSON_ERROR("IK target bone not found: ", targetName);

			const char *scaleY = Json::getString(constraintMap, "scaleY", NULL);
			if (scaleY) data->_scaleYMode = ScaleYMode_valueOf(scaleY);

			IkConstraintPose &setup = data->_setupPose;
			setup._mix = Json::getFloat(constraintMap, "mix", 1);
			setup._softness = Json::getFloat(constraintMap, "softness", 0) * scale;
			setup._bendDirection = Json::getBoolean(constraintMap, "bendPositive", true) ? 1 : -1;
			setup._compress = Json::getBoolean(constraintMap, "compress", false);
			setup._stretch = Json::getBoolean(constraintMap, "stretch", false);
		} else if (equals(type, "transform")) {
			TransformConstraintData *data = new (__FILE__, __LINE__) TransformConstraintData(name);
			skeletonData->_constraints.add(data);
			data->_skinRequired = skinRequired;

			for (Json *entry = child(constraintMap, "bones"); entry; entry = entry->_next) {
				BoneData *bone = skeletonData->findBone(stringValue(entry));
				if (!bone) JSON_ERROR("Transform constraint bone not found: ", stringValue(entry));
				data->_bones.add(bone);
			}

			if (!Json::getItem(constraintMap, "vertices")) {// Else read after skins.
				const char *sourceName = Json::getString(constraintMap, "source", "");
				data->_source = skeletonData->findBone(sourceName);
				if (!data->_source) JSON_ERROR("Transform constraint source bone not found: ", sourceName);
			}
			if (!bone(skeletonData, constraintMap, "relativeSource", data->_relativeSource)) return false;
			if (!bone(skeletonData, constraintMap, "relativeTarget", data->_relativeTarget)) return false;

			data->_localSource = Json::getBoolean(constraintMap, "localSource", false);
			data->_localTarget = Json::getBoolean(constraintMap, "localTarget", false);
			data->_additive = Json::getBoolean(constraintMap, "additive", false);
			data->_clamp = Json::getBoolean(constraintMap, "clamp", false);
			data->_softness = Json::getFloat(constraintMap, "softness", 0);

			bool rotate = false, x = false, y = false, scaleX = false, scaleY = false, shearY = false, distance = false, direction = false;
			for (Json *fromEntry = child(constraintMap, "properties"); fromEntry; fromEntry = fromEntry->_next) {
				FromProperty *from = fromProperty(fromEntry->_name);
				if (!from) return false;
				float fromScale = propertyScale(fromEntry->_name, scale);
				from->_offset = Json::getFloat(fromEntry, "offset", 0) * fromScale;
				for (Json *toEntry = child(fromEntry, "to"); toEntry; toEntry = toEntry->_next) {
					float toScale = 1;
					ToProperty *to;
					const char *toName = toEntry->_name;
					if (equals(toName, "rotate")) {
						rotate = true;
						to = new (__FILE__, __LINE__) ToRotate();
					} else if (equals(toName, "x")) {
						x = true;
						to = new (__FILE__, __LINE__) ToX();
						toScale = scale;
					} else if (equals(toName, "y")) {
						y = true;
						to = new (__FILE__, __LINE__) ToY();
						toScale = scale;
					} else if (equals(toName, "scaleX")) {
						scaleX = true;
						to = new (__FILE__, __LINE__) ToScaleX();
					} else if (equals(toName, "scaleY")) {
						scaleY = true;
						to = new (__FILE__, __LINE__) ToScaleY();
					} else if (equals(toName, "shearY")) {
						shearY = true;
						to = new (__FILE__, __LINE__) ToShearY();
					} else if (equals(toName, "distance")) {
						distance = true;
						to = new (__FILE__, __LINE__) ToDistance();
						toScale = scale;
					} else if (equals(toName, "direction")) {
						direction = true;
						to = new (__FILE__, __LINE__) ToDirection();
					} else {
						ArrayUtils::deleteElements(from->_to);
						delete from;
						JSON_ERROR("Invalid transform constraint to property: ", toName);
					}
					to->_offset = Json::getFloat(toEntry, "offset", 0) * toScale;
					to->_max = Json::getFloat(toEntry, "max", 1) * toScale;
					to->_scale = Json::getFloat(toEntry, "scale", 1) * toScale / fromScale;
					from->_to.add(to);
				}
				if (from->_to.size() > 0)
					data->_properties.add(from);
				else
					delete from;
			}

			data->_offsets[TransformConstraintData::ROTATION] = Json::getFloat(constraintMap, "rotation", 0);
			data->_offsets[TransformConstraintData::X] = Json::getFloat(constraintMap, "x", 0) * scale;
			data->_offsets[TransformConstraintData::Y] = Json::getFloat(constraintMap, "y", 0) * scale;
			data->_offsets[TransformConstraintData::SCALEX] = Json::getFloat(constraintMap, "scaleX", 0);
			data->_offsets[TransformConstraintData::SCALEY] = Json::getFloat(constraintMap, "scaleY", 0);
			data->_offsets[TransformConstraintData::SHEARY] = Json::getFloat(constraintMap, "shearY", 0);

			TransformConstraintPose &setup = data->_setupPose;
			if (rotate) setup._mixRotate = Json::getFloat(constraintMap, "mixRotate", 1);
			if (x) setup._mixX = Json::getFloat(constraintMap, "mixX", 1);
			if (y) setup._mixY = Json::getFloat(constraintMap, "mixY", x ? setup._mixX : 1);
			if (scaleX) setup._mixScaleX = Json::getFloat(constraintMap, "mixScaleX", 1);
			if (scaleY) setup._mixScaleY = Json::getFloat(constraintMap, "mixScaleY", scaleX ? setup._mixScaleX : 1);
			if (shearY) setup._mixShearY = Json::getFloat(constraintMap, "mixShearY", 1);
			if (distance) setup._mixDistance = Json::getFloat(constraintMap, "mixDistance", 1);
			if (direction) setup._mixDirection = Json::getFloat(constraintMap, "mixDirection", 1);
		} else if (equals(type, "path")) {
			PathConstraintData *data = new (__FILE__, __LINE__) PathConstraintData(name);
			skeletonData->_constraints.add(data);
			data->_skinRequired = skinRequired;

			for (Json *entry = child(constraintMap, "bones"); entry; entry = entry->_next) {
				BoneData *bone = skeletonData->findBone(stringValue(entry));
				if (!bone) JSON_ERROR("Path bone not found: ", stringValue(entry));
				data->_bones.add(bone);
			}

			const char *slotName = Json::getString(constraintMap, "slot", "");
			data->_slot = skeletonData->findSlot(slotName);
			if (!data->_slot) JSON_ERROR("Path slot not found: ", slotName);

			data->_positionMode = PositionMode_valueOf(Json::getString(constraintMap, "positionMode", "percent"));
			data->_spacingMode = SpacingMode_valueOf(Json::getString(constraintMap, "spacingMode", "length"));
			data->_rotateMode = RotateMode_valueOf(Json::getString(constraintMap, "rotateMode", "tangent"));
			data->_offsetRotation = Json::getFloat(constraintMap, "rotation", 0);
			PathConstraintPose &setup = data->_setupPose;
			setup._position = Json::getFloat(constraintMap, "position", 0);
			if (data->_positionMode == PositionMode_Fixed) setup._position *= scale;
			setup._spacing = Json::getFloat(constraintMap, "spacing", 0);
			if (data->_spacingMode == SpacingMode_Length || data->_spacingMode == SpacingMode_Fixed) setup._spacing *= scale;
			setup._mixRotate = Json::getFloat(constraintMap, "mixRotate", 1);
			setup._mixX = Json::getFloat(constraintMap, "mixX", 1);
			setup._mixY = Json::getFloat(constraintMap, "mixY", setup._mixX);
		} else if (equals(type, "physics")) {
			PhysicsConstraintData *data = new (__FILE__, __LINE__) PhysicsConstraintData(name);
			skeletonData->_constraints.add(data);
			data->_skinRequired = skinRequired;

			const char *boneName = Json::getString(constraintMap, "bone", "");
			data->_bone = skeletonData->findBone(boneName);
			if (!data->_bone) JSON_ERROR("Physics bone not found: ", boneName);

			data->_x = Json::getFloat(constraintMap, "x", 0);
			data->_y = Json::getFloat(constraintMap, "y", 0);
			data->_rotate = Json::getFloat(constraintMap, "rotate", 0);
			data->_scaleX = Json::getFloat(constraintMap, "scaleX", 0);

			const char *scaleY = Json::getString(constraintMap, "scaleY", NULL);
			if (scaleY) data->_scaleYMode = ScaleYMode_valueOf(scaleY);

			data->_shearX = Json::getFloat(constraintMap, "shearX", 0);
			data->_limit = Json::getFloat(constraintMap, "limit", 5000) * scale;
			data->_step = 1.0f / Json::getInt(constraintMap, "fps", 60);
			PhysicsConstraintPose &setup = data->_setupPose;
			setup._inertia = Json::getFloat(constraintMap, "inertia", 0.5f);
			setup._strength = Json::getFloat(constraintMap, "strength", 100);
			setup._damping = Json::getFloat(constraintMap, "damping", 0.85f);
			setup._massInverse = 1 / Json::getFloat(constraintMap, "mass", 1);
			setup._wind = Json::getFloat(constraintMap, "wind", 0);
			setup._gravity = Json::getFloat(constraintMap, "gravity", 0);
			setup._mix = Json::getFloat(constraintMap, "mix", 1);
			data->_inertiaGlobal = Json::getBoolean(constraintMap, "inertiaGlobal", false);
			data->_strengthGlobal = Json::getBoolean(constraintMap, "strengthGlobal", false);
			data->_dampingGlobal = Json::getBoolean(constraintMap, "dampingGlobal", false);
			data->_massGlobal = Json::getBoolean(constraintMap, "massGlobal", false);
			data->_windGlobal = Json::getBoolean(constraintMap, "windGlobal", false);
			data->_gravityGlobal = Json::getBoolean(constraintMap, "gravityGlobal", false);
			data->_mixGlobal = Json::getBoolean(constraintMap, "mixGlobal", false);
		} else if (equals(type, "slider")) {
			SliderData *data = new (__FILE__, __LINE__) SliderData(name);
			skeletonData->_constraints.add(data);
			data->_skinRequired = skinRequired;
			data->_additive = Json::getBoolean(constraintMap, "additive", false);
			data->_loop = Json::getBoolean(constraintMap, "loop", false);
			data->_setupPose._mix = Json::getFloat(constraintMap, "mix", 1);

			const char *boneName = Json::getString(constraintMap, "bone", NULL);
			if (boneName || Json::getItem(constraintMap, "vertices")) {// Vertices are read after skins.
				if (boneName) {
					data->_bone = skeletonData->findBone(boneName);
					if (!data->_bone) JSON_ERROR("Slider bone not found: ", boneName);
				}
				if (!bone(skeletonData, constraintMap, "relative", data->_relative)) return false;
				const char *property = Json::getString(constraintMap, "property", "");
				data->_property = fromProperty(property);
				if (!data->_property) return false;
				float scaleValue = propertyScale(property, scale);
				data->_property->_offset = Json::getFloat(constraintMap, "from", 0) * scaleValue;
				data->_offset = Json::getFloat(constraintMap, "to", 0);
				data->_scale = Json::getFloat(constraintMap, "scale", 1) / scaleValue;
				data->_max = Json::getFloat(constraintMap, "max", 0);
				data->_softness = Json::getFloat(constraintMap, "softness", 0);
				data->_local = Json::getBoolean(constraintMap, "local", false);
			} else
				data->_setupPose._time = Json::getFloat(constraintMap, "time", 0);
		} else if (equals(type, "range")) {
			RangeConstraintData *data = new (__FILE__, __LINE__) RangeConstraintData(name);
			skeletonData->_constraints.add(data);
			data->_skinRequired = skinRequired;

			for (Json *entry = child(constraintMap, "bones"); entry; entry = entry->_next) {
				BoneData *bone = skeletonData->findBone(stringValue(entry));
				if (!bone) JSON_ERROR("Range constraint bone not found: ", stringValue(entry));
				data->_bones.add(bone);
			}

			if (!bone(skeletonData, constraintMap, "relative", data->_relative)) return false;
			data->_local = Json::getBoolean(constraintMap, "local", false);

			RangeConstraintPose &setup = data->_setupPose;
			setup._mix = Json::getFloat(constraintMap, "mix", 1);
			setup._softness = Json::getFloat(constraintMap, "softness", 0);
			Json *properties = Json::getItem(constraintMap, "properties");
			setup._limits.setSize(properties ? properties->_size << 1 : 0, 0);
			int l = 0;
			for (Json *entry = properties ? properties->_child : NULL; entry; entry = entry->_next, l += 2) {
				int property = rangeProperty(entry->_name);
				if (property == -1) JSON_ERROR("Invalid range property: ", entry->_name);
				data->_properties.add((RangeProperty) property);
				float scaleValue = propertyScale(entry->_name, scale);
				setup._limits[l] = Json::getFloat(entry, "min", 0) * scaleValue;
				setup._limits[l + 1] = Json::getFloat(entry, "max", 0) * scaleValue;
			}
		}
	}

	// Skins.
	for (Json *skinMap = child(root, "skins"); skinMap; skinMap = skinMap->_next) {
		Skin *skin = new (__FILE__, __LINE__) Skin(Json::getString(skinMap, "name", ""));
		skeletonData->_skins.add(skin);
		for (Json *entry = child(skinMap, "bones"); entry; entry = entry->_next) {
			BoneData *bone = skeletonData->findBone(stringValue(entry));
			if (!bone) JSON_ERROR("Skin bone not found: ", stringValue(entry));
			skin->getBones().add(bone);
		}
		for (Json *entry = child(skinMap, "ik"); entry; entry = entry->_next) {
			IkConstraintData *constraint = skeletonData->findConstraint<IkConstraintData>(stringValue(entry));
			if (!constraint) JSON_ERROR("Skin IK constraint not found: ", stringValue(entry));
			skin->getConstraints().add(constraint);
		}
		for (Json *entry = child(skinMap, "transform"); entry; entry = entry->_next) {
			TransformConstraintData *constraint = skeletonData->findConstraint<TransformConstraintData>(stringValue(entry));
			if (!constraint) JSON_ERROR("Skin transform constraint not found: ", stringValue(entry));
			skin->getConstraints().add(constraint);
		}
		for (Json *entry = child(skinMap, "path"); entry; entry = entry->_next) {
			PathConstraintData *constraint = skeletonData->findConstraint<PathConstraintData>(stringValue(entry));
			if (!constraint) JSON_ERROR("Skin path constraint not found: ", stringValue(entry));
			skin->getConstraints().add(constraint);
		}
		for (Json *entry = child(skinMap, "physics"); entry; entry = entry->_next) {
			PhysicsConstraintData *constraint = skeletonData->findConstraint<PhysicsConstraintData>(stringValue(entry));
			if (!constraint) JSON_ERROR("Skin physics constraint not found: ", stringValue(entry));
			skin->getConstraints().add(constraint);
		}
		for (Json *entry = child(skinMap, "slider"); entry; entry = entry->_next) {
			SliderData *constraint = skeletonData->findConstraint<SliderData>(stringValue(entry));
			if (!constraint) JSON_ERROR("Skin slider not found: ", stringValue(entry));
			skin->getConstraints().add(constraint);
		}
		for (Json *entry = child(skinMap, "range"); entry; entry = entry->_next) {
			RangeConstraintData *constraint = skeletonData->findConstraint<RangeConstraintData>(stringValue(entry));
			if (!constraint) JSON_ERROR("Skin range constraint not found: ", stringValue(entry));
			skin->getConstraints().add(constraint);
		}
		for (Json *slotEntry = child(skinMap, "attachments"); slotEntry; slotEntry = slotEntry->_next) {
			SlotData *slot = skeletonData->findSlot(slotEntry->_name);
			if (!slot) JSON_ERROR("Skin slot not found: ", slotEntry->_name);
			for (Json *entry = slotEntry->_child; entry; entry = entry->_next) {
				_attachmentLoader->clearError();// An error set by an earlier call must not fail this attachment.
				Attachment *attachment = readAttachment(entry, skin, slot->getIndex(), entry->_name, skeletonData);
				if (!attachment && !_attachmentLoader->getError().isEmpty()) {
					setError(_attachmentLoader->getError(), "");
					_attachmentLoader->clearError();
				}
				if (failed()) {
					_error = String("Error reading attachment: ")
								 .append(entry->_name)
								 .append(", skin: ")
								 .append(skin->getName())
								 .append(": ")
								 .append(_error);
					return false;
				}
				if (attachment) skin->setAttachment(slot->getIndex(), entry->_name, attachment);
			}
		}

		const char *color = Json::getString(skinMap, "color", NULL);
		if (color) Color::valueOf(color, skin->getColor());

		if (skin->getName() == "default") skeletonData->_defaultSkin = skin;
	}

	// Linked meshes.
	for (size_t i = 0, n = _linkedMeshes.size(); i < n; i++) {
		LinkedMesh *linked = _linkedMeshes[i];
		Skin *skin = linked->_skin.length() == 0 ? skeletonData->_defaultSkin : skeletonData->findSkin(linked->_skin);
		if (!skin) JSON_ERROR("Skin not found: ", linked->_skin);
		Attachment *source = skin->getAttachment(linked->_sourceIndex, linked->_source);
		if (!source || !source->getRTTI().instanceOf(MeshAttachment::rtti)) JSON_ERROR("Source mesh not found: ", linked->_source);
		linked->_mesh->setTimelineAttachment(linked->_inheritTimelines ? source : linked->_mesh);
		linked->_mesh->setSourceMesh(static_cast<MeshAttachment *>(source));
		linked->_mesh->updateSequence();
		if (linked->_inheritTimelines && linked->_slotIndex != linked->_sourceIndex) addTimelineSlot(source, (int) linked->_slotIndex);
	}
	ArrayUtils::deleteElements(_linkedMeshes);

	// Linked shapes.
	for (size_t i = 0, n = _linkedShapes.size(); i < n; i++) {
		LinkedShape *linked = _linkedShapes[i];
		Skin *skin = linked->_skin.length() == 0 ? skeletonData->_defaultSkin : skeletonData->findSkin(linked->_skin);
		if (!skin) JSON_ERROR("Skin not found: ", linked->_skin);
		Attachment *sourceAttachment = skin->getAttachment(linked->_sourceIndex, linked->_source);
		if (!sourceAttachment || !sourceAttachment->getRTTI().instanceOf(ShapeAttachment::rtti))
			JSON_ERROR("Source shape not found: ", linked->_source);
		ShapeAttachment *source = static_cast<ShapeAttachment *>(sourceAttachment);
		ShapeAttachment *shape = linked->_shape;
		shape->setSourceShape(source);
		if (!validateShape(shape, skeletonData)) return false;
		shape->modified();
		// Shared timelines write the source's style block layout, which a linked shape can extend with more styles: the reference
		// runtime fails when applying to a smaller block.
		if (linked->_inheritTimelines && shape->getSetupBlock().size() < source->getSetupBlock().size())
			JSON_ERROR("Linked shape style block is smaller than its source: ", shape->getName());
		shape->setTimelineAttachment(linked->_inheritTimelines ? source : shape);
		if (linked->_inheritTimelines && linked->_slotIndex != linked->_sourceIndex) addTimelineSlot(source, linked->_slotIndex);
	}
	ArrayUtils::deleteElements(_linkedShapes);

	// Vertex sources.
	for (Json *constraintMap = child(root, "constraints"); constraintMap; constraintMap = constraintMap->_next) {
		Json *map = Json::getItem(constraintMap, "vertices");
		if (!map) continue;
		const char *name = Json::getString(constraintMap, "name", "");
		const char *type = Json::getString(constraintMap, "type", "");
		if (equals(type, "transform")) {
			VertexSource *source = readVertexSource(map, skeletonData);
			if (!source) return false;
			skeletonData->findConstraint<TransformConstraintData>(name)->setVertexSource(source);
		} else if (equals(type, "slider")) {
			VertexSource *source = readVertexSource(map, skeletonData);
			if (!source) return false;
			skeletonData->findConstraint<SliderData>(name)->setVertexSource(source);
		}
	}

	// Events.
	for (Json *eventMap = child(root, "events"); eventMap; eventMap = eventMap->_next) {
		EventData *data = new (__FILE__, __LINE__) EventData(eventMap->_name);
		skeletonData->_events.add(data);
		Event &setup = data->_setupPose;
		setup._intValue = Json::getInt(eventMap, "int", 0);
		setup._floatValue = Json::getFloat(eventMap, "float", 0);
		setup._stringValue = Json::getString(eventMap, "string", "");
		const char *audioPath = Json::getString(eventMap, "audio", NULL);
		data->_audioPath = audioPath;
		data->_hasAudioPath = audioPath != NULL;
		if (audioPath) {
			setup._volume = Json::getFloat(eventMap, "volume", 1);
			setup._balance = Json::getFloat(eventMap, "balance", 0);
		}
	}

	// Animations.
	for (Json *animationMap = child(root, "animations"); animationMap; animationMap = animationMap->_next) {
		if (!readAnimation(animationMap, animationMap->_name, skeletonData)) {
			_error = String("Error reading animation: ").append(animationMap->_name).append(": ").append(_error);
			return false;
		}
	}

	// Slider animations.
	for (Json *constraintMap = child(root, "constraints"); constraintMap; constraintMap = constraintMap->_next) {
		if (equals(Json::getString(constraintMap, "type", ""), "slider")) {
			SliderData *data = skeletonData->findConstraint<SliderData>(Json::getString(constraintMap, "name", ""));
			const char *animationName = Json::getString(constraintMap, "animation", "");
			data->_animation = skeletonData->findAnimation(animationName);
			if (!data->_animation) JSON_ERROR("Slider animation not found: ", animationName);
		}
	}

	return true;
}

FromProperty *SkeletonJson::fromProperty(const char *type) {
	if (equals(type, "rotate")) return new (__FILE__, __LINE__) FromRotate();
	if (equals(type, "x")) return new (__FILE__, __LINE__) FromX();
	if (equals(type, "y")) return new (__FILE__, __LINE__) FromY();
	if (equals(type, "scaleX")) return new (__FILE__, __LINE__) FromScaleX();
	if (equals(type, "scaleY")) return new (__FILE__, __LINE__) FromScaleY();
	if (equals(type, "shearY")) return new (__FILE__, __LINE__) FromShearY();
	if (equals(type, "distance")) return new (__FILE__, __LINE__) FromDistance();
	if (equals(type, "direction")) return new (__FILE__, __LINE__) FromDirection();
	JSON_ERROR("Invalid from property: ", type);
}

VertexSource *SkeletonJson::readVertexSource(Json *map, SkeletonData *skeletonData) {
	const char *slotName = Json::getString(map, "slot", "");
	SlotData *slot = skeletonData->findSlot(slotName);
	if (!slot) JSON_ERROR("Vertex source slot not found: ", slotName);
	const char *skinName = Json::getString(map, "skin", NULL);
	Skin *skin = !skinName ? skeletonData->_defaultSkin : skeletonData->findSkin(skinName);
	if (!skin) JSON_ERROR("Vertex source skin not found: ", skinName ? skinName : "");
	const char *attachmentName = Json::getString(map, "attachment", "");
	Attachment *attachment = skin->getAttachment(slot->getIndex(), attachmentName);
	if (!attachment || !attachment->getRTTI().instanceOf(VertexAttachment::rtti)) JSON_ERROR("Vertex source attachment not found: ", attachmentName);
	Array<int> vertices;
	Array<float> weights, reference;
	if (!Json::asIntArray(Json::getItem(map, "indices"), vertices)) JSON_ERROR("Missing vertex source indices: ", attachmentName);
	if (vertices.size() != 3) JSON_ERROR("Vertex source requires 3 vertices: ", attachmentName);
	if (!Json::asFloatArray(Json::getItem(map, "weights"), weights) || weights.size() < 2)
		JSON_ERROR("Missing vertex source weights: ", attachmentName);
	if (!Json::asFloatArray(Json::getItem(map, "reference"), reference) || reference.size() < 4)
		JSON_ERROR("Missing vertex source reference: ", attachmentName);
	for (int i = 0, count = (int) static_cast<VertexAttachment *>(attachment)->getWorldVerticesLength() >> 1; i < 3; i++)
		if (vertices[i] < 0 || vertices[i] >= count) JSON_ERROR("Invalid vertex source vertex: ", attachmentName);
	VertexSource *source = new (__FILE__, __LINE__) VertexSource(*slot, *static_cast<VertexAttachment *>(attachment));
	for (int i = 0; i < 3; i++) source->_vertices[i] = vertices[i];
	source->setWeights(weights[0], weights[1]);
	float scale = _scale;
	source->setReference(reference[0] * scale, reference[1] * scale, reference[2] * scale, reference[3] * scale);
	source->update();
	return source;
}

bool SkeletonJson::bone(SkeletonData *skeletonData, Json *constraintMap, const char *key, BoneData *&bone) {
	bone = NULL;
	const char *name = Json::getString(constraintMap, key, NULL);
	if (!name) return true;
	bone = skeletonData->findBone(name);
	if (!bone) JSON_ERROR(String("Constraint ").append(key).append(" bone not found: "), name);
	return true;
}

Attachment *SkeletonJson::readAttachment(Json *map, Skin *skin, int slotIndex, const char *placeholder, SkeletonData *skeletonData) {
	float scale = _scale;
	const char *name = Json::getString(map, "name", placeholder);

	Attachment *attachment = NULL;
	switch (AttachmentType_valueOf(Json::getString(map, "type", "region"))) {
		case AttachmentType_Region: {
			const char *path = Json::getString(map, "path", name);
			Sequence *sequence = readSequence(Json::getItem(map, "sequence"));
			RegionAttachment *region = _attachmentLoader->newRegionAttachment(*skin, placeholder, name, path, sequence);
			if (!region) {
				delete sequence;
				return NULL;
			}
			region->_path = path;
			region->setX(Json::getFloat(map, "x", 0) * scale);
			region->setY(Json::getFloat(map, "y", 0) * scale);
			region->setScaleX(Json::getFloat(map, "scaleX", 1));
			region->setScaleY(Json::getFloat(map, "scaleY", 1));
			region->setRotation(Json::getFloat(map, "rotation", 0));
			region->setWidth(Json::getFloat(map, "width", 0) * scale);
			region->setHeight(Json::getFloat(map, "height", 0) * scale);

			const char *color = Json::getString(map, "color", NULL);
			if (color) Color::valueOf(color, region->getColor());

			region->updateSequence();
			attachment = region;
			break;
		}
		case AttachmentType_Boundingbox: {
			BoundingBoxAttachment *box = _attachmentLoader->newBoundingBoxAttachment(*skin, placeholder, name);
			if (!box) return NULL;
			attachment = box;
			if (!readVertices(map, box, Json::getInt(map, "vertexCount", 0) << 1, skeletonData)) break;

			const char *color = Json::getString(map, "color", NULL);
			if (color) Color::valueOf(color, box->getColor());
			break;
		}
		case AttachmentType_Mesh:
		case AttachmentType_Linkedmesh: {
			const char *path = Json::getString(map, "path", name);
			Sequence *sequence = readSequence(Json::getItem(map, "sequence"));
			MeshAttachment *mesh = _attachmentLoader->newMeshAttachment(*skin, placeholder, name, path, sequence);
			if (!mesh) {
				delete sequence;
				return NULL;
			}
			attachment = mesh;
			mesh->_path = path;

			const char *color = Json::getString(map, "color", NULL);
			if (color) Color::valueOf(color, mesh->getColor());

			mesh->setWidth(Json::getFloat(map, "width", 0) * scale);
			mesh->setHeight(Json::getFloat(map, "height", 0) * scale);

			const char *source = Json::getString(map, "source", NULL);
			if (source) {
				int sourceIndex = slotIndex;
				const char *slot = Json::getString(map, "slot", NULL);
				if (slot) {
					SlotData *sourceSlot = skeletonData->findSlot(slot);
					if (!sourceSlot) {
						setError("Source mesh slot not found: ", slot);
						break;
					}
					sourceIndex = sourceSlot->getIndex();
				}
				_linkedMeshes.add(new (__FILE__, __LINE__) LinkedMesh(*mesh, Json::getString(map, "skin", NULL), slotIndex, sourceIndex, source,
																	  Json::getBoolean(map, "timelines", true)));
				break;
			}

			Array<float> uvs;
			if (!Json::asFloatArray(Json::getItem(map, "uvs"), uvs)) {
				setError("Missing mesh uvs: ", name);
				break;
			}
			if (!readVertices(map, mesh, (int) uvs.size(), skeletonData)) break;
			if (!Json::asUnsignedShortArray(Json::getItem(map, "triangles"), mesh->_triangles)) {
				setError("Missing mesh triangles: ", name);
				break;
			}
			mesh->_regionUVs.clearAndAddAll(uvs);

			Json *hull = Json::getItem(map, "hull");
			if (hull) mesh->setHullLength(hull->_valueInt << 1);
			Json *edges = Json::getItem(map, "edges");
			if (edges) Json::asUnsignedShortArray(edges, mesh->_edges);

			mesh->updateSequence();
			break;
		}
		case AttachmentType_Path: {
			PathAttachment *path = _attachmentLoader->newPathAttachment(*skin, placeholder, name);
			if (!path) return NULL;
			attachment = path;
			path->setClosed(Json::getBoolean(map, "closed", false));
			path->setConstantSpeed(Json::getBoolean(map, "constantSpeed", true));

			int vertexCount = Json::getInt(map, "vertexCount", 0);
			if (!readVertices(map, path, vertexCount << 1, skeletonData)) break;

			Json *lengths = Json::getItem(map, "lengths");
			if (!lengths) {
				setError("Missing path lengths: ", name);
				break;
			}
			path->_lengths.setSize(vertexCount / 3, 0);
			int i = 0;
			for (Json *curves = lengths->_child; curves && i < vertexCount / 3; curves = curves->_next)
				path->_lengths[i++] = curves->_valueFloat * scale;

			const char *color = Json::getString(map, "color", NULL);
			if (color) Color::valueOf(color, path->getColor());
			break;
		}
		case AttachmentType_Point: {
			PointAttachment *point = _attachmentLoader->newPointAttachment(*skin, placeholder, name);
			if (!point) return NULL;
			attachment = point;
			point->setX(Json::getFloat(map, "x", 0) * scale);
			point->setY(Json::getFloat(map, "y", 0) * scale);
			point->setRotation(Json::getFloat(map, "rotation", 0));

			const char *color = Json::getString(map, "color", NULL);
			if (color) Color::valueOf(color, point->getColor());
			break;
		}
		case AttachmentType_Shape: {
			Array<Style *> styles;
			for (Json *styleMap = child(map, "styles"); styleMap; styleMap = styleMap->_next) {
				Style *style = readStyle(styleMap, skeletonData);
				if (!style) {
					ArrayUtils::deleteElements(styles);
					return NULL;
				}
				styles.add(style);
			}
			ShapeAttachment *shape = _attachmentLoader->newShapeAttachment(*skin, placeholder, name, styles);
			if (!shape) {
				ArrayUtils::deleteElements(styles);
				return NULL;
			}
			attachment = shape;

			const char *color = Json::getString(map, "color", NULL);
			if (color) Color::valueOf(color, shape->getColor());
			Json *rigid = Json::getItem(map, "rigid");
			if (rigid) {
				Array<int> contours;
				Json::asIntArray(rigid, contours);
				shape->setRigidContours(contours);
			}

			const char *source = Json::getString(map, "source", NULL);
			if (source) {
				int sourceIndex = slotIndex;
				const char *slot = Json::getString(map, "slot", NULL);
				if (slot) {
					SlotData *sourceSlot = skeletonData->findSlot(slot);
					if (!sourceSlot) {
						setError("Source shape slot not found: ", slot);
						break;
					}
					sourceIndex = sourceSlot->getIndex();
				}
				_linkedShapes.add(new (__FILE__, __LINE__) LinkedShape(*shape, Json::getString(map, "skin", NULL), slotIndex, sourceIndex, source,
																	   Json::getBoolean(map, "timelines", true)));
				shape->updateStyleBlock();
				break;
			}

			Array<int> contours;
			if (!Json::asIntArray(Json::getItem(map, "contours"), contours)) {
				setError("Missing shape contours: ", name);
				break;
			}
			shape->setContours(contours);
			Json *split = Json::getItem(map, "split");
			if (split && split->_size > 0) {// Binary has no empty form.
				Array<int> splitContours;
				Json::asIntArray(split, splitContours);
				shape->setSplitContours(splitContours);
			}
			shape->setControlLength(Json::getInt(map, "controls", 0));
			if (!readVertices(map, shape, Json::getInt(map, "vertexCount", 0) << 1, skeletonData)) break;

			Json *cubics = Json::getItem(map, "cubics");
			if (cubics) {
				Array<int> cubicContours;
				Array<float> splits, vertices;
				if (!Json::asIntArray(Json::getItem(cubics, "contours"), cubicContours) ||
					!Json::asFloatArray(Json::getItem(cubics, "splits"), splits) ||
					!Json::asFloatArray(Json::getItem(cubics, "vertices"), vertices)) {
					setError("Invalid shape cubics: ", name);
					break;
				}
				shape->setCubicContours(cubicContours);
				shape->setSplits(splits);
				int vertexCount = Json::getInt(cubics, "vertexCount", 0);
				int weighted = Json::getInt(cubics, "weighted", 0);
				if (weighted < 0 || weighted > vertexCount) {
					setError("Invalid weighted vertex count: ", name);
					break;
				}
				if (weighted == 0) {
					if ((int) vertices.size() != vertexCount << 1) {
						setError("Invalid vertices length: ", name);
						break;
					}
					if (scale != 1) {
						for (size_t i = 0, n = vertices.size(); i < n; i++) vertices[i] *= scale;
					}
					shape->setCubicVertices(vertices);
				} else {
					shape->setCubicWeightedVertexCount(weighted << 1);
					int unweighted = (vertexCount - weighted) << 1;
					Array<float> weights;
					Array<int> bones;
					weights.ensureCapacity(vertexCount * 3 * 3);
					bones.ensureCapacity(vertexCount * 3);
					int n = (int) vertices.size();
					for (int i = 0; i < unweighted && i < n; i++) weights.add(vertices[i] * scale);
					for (int i = unweighted; i < n;) {
						int boneCount = (int) vertices[i++];
						bones.add(boneCount);
						for (int nn = i + (boneCount << 2); i < nn && i + 3 < n; i += 4) {
							bones.add((int) vertices[i]);
							weights.add(vertices[i + 1] * scale);
							weights.add(vertices[i + 2] * scale);
							weights.add(vertices[i + 3]);
						}
					}
					shape->setCubicBones(bones);
					shape->setCubicVertices(weights);
				}
			}

			shape->updateStyleBlock();
			if (!validateShape(shape, skeletonData)) break;
			shape->modified();
			break;
		}
		case AttachmentType_Clipping: {
			ClippingAttachment *clip = _attachmentLoader->newClippingAttachment(*skin, placeholder, name);
			if (!clip) return NULL;
			attachment = clip;

			const char *end = Json::getString(map, "end", NULL);
			if (end) {
				SlotData *slot = skeletonData->findSlot(end);
				if (!slot) {
					setError("Clipping end slot not found: ", end);
					break;
				}
				clip->setEndSlot(slot);
			}

			clip->setConvex(Json::getBoolean(map, "convex", false));
			clip->setInverse(Json::getBoolean(map, "inverse", false));

			if (!readVertices(map, clip, Json::getInt(map, "vertexCount", 0) << 1, skeletonData)) break;

			const char *color = Json::getString(map, "color", NULL);
			if (color) Color::valueOf(color, clip->getColor());
			break;
		}
		case AttachmentType_Scissor: {
			ScissorAttachment *scissor = _attachmentLoader->newScissorAttachment(*skin, placeholder, name);
			if (!scissor) return NULL;
			attachment = scissor;

			const char *end = Json::getString(map, "end", NULL);
			if (end) {
				SlotData *slot = skeletonData->findSlot(end);
				if (!slot) {
					setError("Scissor end slot not found: ", end);
					break;
				}
				scissor->setEndSlot(slot);
			}

			scissor->setX(Json::getFloat(map, "x", 0) * scale);
			scissor->setY(Json::getFloat(map, "y", 0) * scale);
			scissor->setWidth(Json::getFloat(map, "width", 0) * scale);
			scissor->setHeight(Json::getFloat(map, "height", 0) * scale);

			const char *color = Json::getString(map, "color", NULL);
			if (color) Color::valueOf(color, scissor->getColor());
			break;
		}
		default:
			return NULL;
	}

	if (attachment && !failed()) {
		Json *groupsMap = Json::getItem(map, "groups");
		if (groupsMap) {// Empty means no groups, absent inherits the slot's.
			Array<GroupData *> groups;
			for (Json *entry = groupsMap->_child; entry; entry = entry->_next) {
				GroupData *group = skeletonData->findGroup(stringValue(entry));
				if (!group) {
					setError(String("Attachment group not found: ").append(stringValue(entry)), String(", attachment: ").append(name));
					break;
				}
				groups.add(group);
			}
			if (!failed()) attachment->setGroups(groups);
		}
	}
	if (failed()) {
		// Linked meshes or shapes may still reference the attachment, but they are discarded since loading fails.
		delete attachment;
		return NULL;
	}
	return attachment;
}

Style *SkeletonJson::readStyle(Json *map, SkeletonData *skeletonData) {
	float scale = _scale;
	Style *style;
	if (equals(Json::getString(map, "type", "fill"), "stroke")) {
		Stroke *stroke = new (__FILE__, __LINE__) Stroke();
		style = stroke;
		stroke->setWidth(Json::getFloat(map, "width", 1) * scale);
		int join = joinValueOf(Json::getString(map, "join", "miter"));
		int cap = capValueOf(Json::getString(map, "cap", "butt"));
		int align = alignValueOf(Json::getString(map, "align", "center"));
		if (join == -1 || cap == -1 || align == -1) {
			delete style;
			JSON_ERROR("Invalid stroke join, cap, or align: ", Json::getString(map, "name", ""));
		}
		stroke->setJoin((Join) join);
		stroke->setCap((Cap) cap);
		stroke->setAlign((Align) align);
		stroke->setMiterLimit(Json::getFloat(map, "miterLimit", 4));
		stroke->setLocal(Json::getBoolean(map, "local", true));
		Json *dashMap = Json::getItem(map, "dash");
		if (dashMap) {
			Dash *dash = new (__FILE__, __LINE__) Dash();
			stroke->setDash(dash);
			Array<float> pattern;
			Json::asFloatArray(Json::getItem(dashMap, "pattern"), pattern);
			if (scale != 1) {
				for (size_t i = 0, n = pattern.size(); i < n; i++) pattern[i] *= scale;
			}
			dash->setPattern(pattern);
			dash->setPhase(Json::getFloat(dashMap, "phase", 0) * scale);
			dash->setFit(Json::getBoolean(dashMap, "fit", false));
		}
		Json *trimMap = Json::getItem(map, "trim");
		if (trimMap) {
			Trim *trim = new (__FILE__, __LINE__) Trim();
			stroke->setTrim(trim);
			trim->setStart(Json::getFloat(trimMap, "start", 0));
			trim->setEnd(Json::getFloat(trimMap, "end", 1));
			trim->setOffset(Json::getFloat(trimMap, "offset", 0));
			trim->setSequential(Json::getBoolean(trimMap, "sequential", false));
		}
		Json *taperMap = Json::getItem(map, "taper");
		if (taperMap) {
			Taper *taper = new (__FILE__, __LINE__) Taper();
			stroke->setTaper(taper);
			bool relative = Json::getBoolean(taperMap, "relative", true);
			float lengthScale = relative ? 1 : scale;
			taper->setRelative(relative);
			taper->setStartLength(Json::getFloat(taperMap, "startLength", 0.25f) * lengthScale);
			taper->setEndLength(Json::getFloat(taperMap, "endLength", 0.25f) * lengthScale);
			taper->setStartWidth(Json::getFloat(taperMap, "startWidth", 0));
			taper->setEndWidth(Json::getFloat(taperMap, "endWidth", 0));
			taper->setStartEase(Json::getFloat(taperMap, "startEase", 1));
			taper->setEndEase(Json::getFloat(taperMap, "endEase", 1));
		}
	} else
		style = new (__FILE__, __LINE__) Fill();
	style->setName(Json::getString(map, "name", ""));
	style->setVisible(Json::getBoolean(map, "visible", true));
	const char *color = Json::getString(map, "color", NULL);
	if (color) Color::valueOf(color, style->getColor());

	const char *blend = Json::getString(map, "blend", NULL);
	if (blend) {
		int blendMode = blendModeValueOf(blend);
		if (blendMode == -1 || !style->setBlend((BlendMode) blendMode)) {
			delete style;
			JSON_ERROR("Invalid style blend mode: ", blend);
		}
	}

	Json *paintMap = Json::getItem(map, "gradient");
	if (paintMap) {
		Paint *paint = new (__FILE__, __LINE__) Paint();
		style->setGradient(paint);
		int type = paintTypeValueOf(Json::getString(paintMap, "type", "linear"));
		int tile = tileValueOf(Json::getString(paintMap, "tile", "clamp"));
		if (type == -1 || type == PaintType_Texture || tile == -1) {
			delete style;
			JSON_ERROR("Invalid gradient type or tile: ", Json::getString(map, "name", ""));
		}
		paint->setType((PaintType) type);
		paint->setTile((Tile) tile);
		Array<float> stops;
		Json::asFloatArray(Json::getItem(paintMap, "stops"), stops);
		if (!paint->setStops(stops)) {
			delete style;
			JSON_ERROR("Invalid gradient stops: ", Json::getString(map, "name", ""));
		}
		paint->setAnchor(Json::getInt(paintMap, "anchor", 0));
	}
	paintMap = Json::getItem(map, "texture");
	if (paintMap) {
		Paint *paint = new (__FILE__, __LINE__) Paint();
		paint->setType(PaintType_Texture);
		style->setTexture(paint);
		int tileX = tileValueOf(Json::getString(paintMap, "tileX", "clamp"));
		int tileY = tileValueOf(Json::getString(paintMap, "tileY", "clamp"));
		if (tileX == -1 || tileY == -1) {
			delete style;
			JSON_ERROR("Invalid texture tile: ", Json::getString(map, "name", ""));
		}
		paint->setTileX((Tile) tileX);
		paint->setTileY((Tile) tileY);
		paint->setAnchor(Json::getInt(paintMap, "anchor", 0));
		paint->setPath(Json::getString(paintMap, "path", ""));
		paint->setSequence(readSequence(Json::getItem(paintMap, "sequence")));
	}
	Json *featherMap = Json::getItem(map, "feather");
	if (featherMap) {
		Feather *feather = new (__FILE__, __LINE__) Feather();
		style->setFeather(feather);
		feather->setStrength(Json::getFloat(featherMap, "strength", 10) * scale);
		feather->setInner(Json::getBoolean(featherMap, "inner", false));
		feather->setAnchor(Json::getInt(featherMap, "anchor", 0));
	}
	Json *contours = Json::getItem(map, "contours");
	if (contours) {
		Array<int> values;
		Json::asIntArray(contours, values);
		style->setContours(values);
	}
	style->setRotated(Json::getBoolean(map, "rotated", false));
	const char *bone = Json::getString(map, "bone", NULL);
	if (bone) {
		BoneData *boneData = skeletonData->findBone(bone);
		if (!boneData) {
			delete style;
			JSON_ERROR("Style bone not found: ", bone);
		}
		style->setBone(boneData->getIndex());
	}
	return style;
}

Sequence *SkeletonJson::readSequence(Json *map) {
	if (!map) return new (__FILE__, __LINE__) Sequence(1, false);
	Sequence *sequence = new (__FILE__, __LINE__) Sequence(Json::getInt(map, "count", 0), true);
	sequence->setStart(Json::getInt(map, "start", 1));
	sequence->setDigits(Json::getInt(map, "digits", 0));
	sequence->setSetupIndex(Json::getInt(map, "setup", 0));
	return sequence;
}

bool SkeletonJson::readVertices(Json *map, VertexAttachment *attachment, int verticesLength, SkeletonData *skeletonData) {
	float scale = _scale;
	attachment->setWorldVerticesLength(verticesLength);
	Array<float> vertices;
	if (!Json::asFloatArray(Json::getItem(map, "vertices"), vertices)) JSON_ERROR("Missing vertices: ", attachment->getName());
	int weighted = Json::getInt(map, "weighted", 0);
	if (weighted == 0) {
		if (verticesLength != (int) vertices.size()) JSON_ERROR("Invalid vertices length: ", attachment->getName());
		if (scale != 1) {
			for (size_t i = 0, n = vertices.size(); i < n; i++) vertices[i] *= scale;
		}
		attachment->setVertices(vertices);
		return true;
	}
	if (weighted < 0 || weighted > verticesLength >> 1) JSON_ERROR("Invalid weighted vertex count: ", attachment->getName());
	attachment->setWeightedVertexCount(weighted << 1);
	int unweighted = verticesLength - (weighted << 1);
	Array<float> weights;
	Array<int> bones;
	weights.ensureCapacity(verticesLength * 3 * 3);
	bones.ensureCapacity(verticesLength * 3);
	int n = (int) vertices.size();
	if (unweighted > n) JSON_ERROR("Invalid weighted vertices: ", attachment->getName());
	for (int i = 0; i < unweighted; i++) weights.add(vertices[i] * scale);
	int i = unweighted;
	for (int ii = 0; ii < weighted; ii++) {
		if (i >= n) JSON_ERROR("Invalid weighted vertices: ", attachment->getName());
		int boneCount = (int) vertices[i++];
		if (boneCount < 0) JSON_ERROR("Invalid weighted vertices: ", attachment->getName());
		bones.add(boneCount);
		bool influence = false;
		int nn = i + (boneCount << 2);
		if (nn > n) JSON_ERROR("Invalid weighted vertices: ", attachment->getName());
		for (; i < nn; i += 4) {
			int bone = (int) vertices[i];
			if (bone < 0 || bone >= (int) skeletonData->getBones().size()) JSON_ERROR("Invalid weighted vertex bone: ", attachment->getName());
			bones.add(bone);
			weights.add(vertices[i + 1] * scale);
			weights.add(vertices[i + 2] * scale);
			weights.add(vertices[i + 3]);
			if (vertices[i + 3] != 0) influence = true;
		}
		if (!influence) JSON_ERROR("Weighted vertex has no influence: ", attachment->getName());
	}
	if (i != n) JSON_ERROR("Invalid weighted vertices: ", attachment->getName());
	attachment->setBones(bones);
	attachment->setVertices(weights);
	return true;
}

bool SkeletonJson::readAnimation(Json *map, const char *name, SkeletonData *skeletonData) {
	Array<Timeline *> timelines;
	if (!readTimelines(map, skeletonData, timelines) || failed()) {
		ArrayUtils::deleteElements(timelines);
		if (!failed()) setError("Error reading animation: ", name);
		return false;
	}

	float duration = 0;
	for (size_t i = 0, n = timelines.size(); i < n; i++) duration = MathUtil::max(duration, timelines[i]->getDuration());

	Animation *animation = new (__FILE__, __LINE__) Animation(name);
	animation->setTimelines(timelines);
	animation->setDuration(duration);

	const char *color = Json::getString(map, "color", NULL);
	if (color) Color::valueOf(color, animation->getColor());

	skeletonData->_animations.add(animation);
	return true;
}

bool SkeletonJson::readTimelines(Json *map, SkeletonData *skeletonData, Array<Timeline *> &timelines) {
	float scale = _scale;

	// Slot timelines.
	for (Json *slotMap = child(map, "slots"); slotMap; slotMap = slotMap->_next) {
		SlotData *slot = skeletonData->findSlot(slotMap->_name);
		if (!slot) JSON_ERROR("Slot not found: ", slotMap->_name);
		int slotIndex = slot->getIndex();
		for (Json *timelineMap = slotMap->_child; timelineMap; timelineMap = timelineMap->_next) {
			Json *keyMap = timelineMap->_child;
			if (!keyMap) continue;

			int frames = timelineMap->_size;
			const char *timelineName = timelineMap->_name;
			if (equals(timelineName, "attachment")) {
				AttachmentTimeline *timeline = new (__FILE__, __LINE__) AttachmentTimeline(frames, slotIndex);
				for (int frame = 0; keyMap; keyMap = keyMap->_next, frame++)
					timeline->setFrame(frame, Json::getFloat(keyMap, "time", 0), Json::getString(keyMap, "name", NULL));
				timelines.add(timeline);
			} else if (equals(timelineName, "rgba"))
				readColorTimeline(timelines, keyMap, new (__FILE__, __LINE__) SlotRGBATimeline(frames, frames << 2, slotIndex), 4);
			else if (equals(timelineName, "rgb"))
				readColorTimeline(timelines, keyMap, new (__FILE__, __LINE__) SlotRGBTimeline(frames, frames * 3, slotIndex), 3);
			else if (equals(timelineName, "alpha"))
				readTimeline(timelines, keyMap, new (__FILE__, __LINE__) SlotAlphaTimeline(frames, frames, slotIndex), 0, 1);
			else if (equals(timelineName, "rgba2"))
				readColorTimeline(timelines, keyMap, new (__FILE__, __LINE__) SlotRGBA2Timeline(frames, frames * 7, slotIndex), 7);
			else if (equals(timelineName, "rgb2"))
				readColorTimeline(timelines, keyMap, new (__FILE__, __LINE__) SlotRGB2Timeline(frames, frames * 6, slotIndex), 6);
		}
	}

	// Group timelines.
	for (Json *groupMap = child(map, "groups"); groupMap; groupMap = groupMap->_next) {
		GroupData *group = skeletonData->findGroup(groupMap->_name);
		if (!group) JSON_ERROR("Group not found: ", groupMap->_name);
		int groupIndex = group->getIndex();
		for (Json *timelineMap = groupMap->_child; timelineMap; timelineMap = timelineMap->_next) {
			Json *keyMap = timelineMap->_child;
			if (!keyMap) continue;

			int frames = timelineMap->_size;
			const char *timelineName = timelineMap->_name;
			if (equals(timelineName, "rgba"))
				readColorTimeline(timelines, keyMap, new (__FILE__, __LINE__) GroupRGBATimeline(frames, frames << 2, groupIndex), 4);
			else if (equals(timelineName, "rgb"))
				readColorTimeline(timelines, keyMap, new (__FILE__, __LINE__) GroupRGBTimeline(frames, frames * 3, groupIndex), 3);
			else if (equals(timelineName, "alpha"))
				readTimeline(timelines, keyMap, new (__FILE__, __LINE__) GroupAlphaTimeline(frames, frames, groupIndex), 0, 1);
			else if (equals(timelineName, "rgba2"))
				readColorTimeline(timelines, keyMap, new (__FILE__, __LINE__) GroupRGBA2Timeline(frames, frames * 7, groupIndex), 7);
			else if (equals(timelineName, "rgb2"))
				readColorTimeline(timelines, keyMap, new (__FILE__, __LINE__) GroupRGB2Timeline(frames, frames * 6, groupIndex), 6);
			else if (equals(timelineName, "clip")) {
				static const float defaults[] = {0.5f, 1};
				static const char *names[] = {"threshold", "softness"};
				readTimeline(timelines, keyMap, new (__FILE__, __LINE__) GroupClipTimeline(frames, frames << 1, groupIndex), defaults, 1, -1, names,
							 2);
			}
		}
	}

	// Bone timelines.
	for (Json *boneMap = child(map, "bones"); boneMap; boneMap = boneMap->_next) {
		BoneData *bone = skeletonData->findBone(boneMap->_name);
		if (!bone) JSON_ERROR("Bone not found: ", boneMap->_name);
		int boneIndex = bone->getIndex();
		for (Json *timelineMap = boneMap->_child; timelineMap; timelineMap = timelineMap->_next) {
			Json *keyMap = timelineMap->_child;
			if (!keyMap) continue;

			int frames = timelineMap->_size;
			const char *timelineName = timelineMap->_name;
			static const float zeros[] = {0, 0}, ones[] = {1, 1};
			static const char *xy[] = {"x", "y"};
			if (equals(timelineName, "rotate"))
				readTimeline(timelines, keyMap, new (__FILE__, __LINE__) RotateTimeline(frames, frames, boneIndex), 0, 1);
			else if (equals(timelineName, "translate"))
				readTimeline(timelines, keyMap, new (__FILE__, __LINE__) TranslateTimeline(frames, frames << 1, boneIndex), zeros, scale, -1, xy, 2);
			else if (equals(timelineName, "translatex"))
				readTimeline(timelines, keyMap, new (__FILE__, __LINE__) TranslateXTimeline(frames, frames, boneIndex), 0, scale);
			else if (equals(timelineName, "translatey"))
				readTimeline(timelines, keyMap, new (__FILE__, __LINE__) TranslateYTimeline(frames, frames, boneIndex), 0, scale);
			else if (equals(timelineName, "scale"))
				readTimeline(timelines, keyMap, new (__FILE__, __LINE__) ScaleTimeline(frames, frames << 1, boneIndex), ones, 1, -1, xy, 2);
			else if (equals(timelineName, "scalex"))
				readTimeline(timelines, keyMap, new (__FILE__, __LINE__) ScaleXTimeline(frames, frames, boneIndex), 1, 1);
			else if (equals(timelineName, "scaley"))
				readTimeline(timelines, keyMap, new (__FILE__, __LINE__) ScaleYTimeline(frames, frames, boneIndex), 1, 1);
			else if (equals(timelineName, "shear"))
				readTimeline(timelines, keyMap, new (__FILE__, __LINE__) ShearTimeline(frames, frames << 1, boneIndex), zeros, 1, -1, xy, 2);
			else if (equals(timelineName, "shearx"))
				readTimeline(timelines, keyMap, new (__FILE__, __LINE__) ShearXTimeline(frames, frames, boneIndex), 0, 1);
			else if (equals(timelineName, "sheary"))
				readTimeline(timelines, keyMap, new (__FILE__, __LINE__) ShearYTimeline(frames, frames, boneIndex), 0, 1);
			else if (equals(timelineName, "inherit")) {
				InheritTimeline *timeline = new (__FILE__, __LINE__) InheritTimeline(frames, boneIndex);
				for (int frame = 0; keyMap; keyMap = keyMap->_next, frame++)
					timeline->setFrame(frame, Json::getFloat(keyMap, "time", 0), Inherit_valueOf(Json::getString(keyMap, "inherit", "normal")));
				timelines.add(timeline);
			}
		}
	}

	// IK constraint timelines.
	for (Json *timelineMap = child(map, "ik"); timelineMap; timelineMap = timelineMap->_next) {
		Json *keyMap = timelineMap->_child;
		if (!keyMap) continue;
		IkConstraintData *constraint = skeletonData->findConstraint<IkConstraintData>(timelineMap->_name);
		if (!constraint) JSON_ERROR("IK constraint not found: ", timelineMap->_name);
		IkConstraintTimeline *timeline = new (__FILE__, __LINE__)
			IkConstraintTimeline(timelineMap->_size, timelineMap->_size << 1, skeletonData->_constraints.indexOf(constraint));
		float time = Json::getFloat(keyMap, "time", 0);
		float mix = Json::getFloat(keyMap, "mix", 1), softness = Json::getFloat(keyMap, "softness", 0) * scale;
		for (int frame = 0, bezier = 0;; frame++) {
			timeline->setFrame(frame, time, mix, softness, Json::getBoolean(keyMap, "bendPositive", true) ? 1 : -1,
							   Json::getBoolean(keyMap, "compress", false), Json::getBoolean(keyMap, "stretch", false));
			Json *nextMap = keyMap->_next;
			if (!nextMap) {
				timeline->shrink(bezier);
				break;
			}
			float time2 = Json::getFloat(nextMap, "time", 0);
			float mix2 = Json::getFloat(nextMap, "mix", 1), softness2 = Json::getFloat(nextMap, "softness", 0) * scale;
			Json *curve = Json::getItem(keyMap, "curve");
			if (curve) {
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
	for (Json *timelineMap = child(map, "transform"); timelineMap; timelineMap = timelineMap->_next) {
		Json *keyMap = timelineMap->_child;
		if (!keyMap) continue;
		TransformConstraintData *constraint = skeletonData->findConstraint<TransformConstraintData>(timelineMap->_name);
		if (!constraint) JSON_ERROR("Transform constraint not found: ", timelineMap->_name);
		static const float defaults[] = {1, 1, NAN, 1, NAN, 1, 1, 1};
		static const char *names[] = {"mixRotate", "mixX", "mixY", "mixScaleX", "mixScaleY", "mixShearY", "mixDistance", "mixDirection"};
		readTimeline(timelines, keyMap,
					 new (__FILE__, __LINE__)
						 TransformConstraintTimeline(timelineMap->_size, timelineMap->_size * 8, skeletonData->_constraints.indexOf(constraint)),
					 defaults, 1, constraint->mapped(), names, 8);
	}

	// Path constraint timelines.
	for (Json *constraintMap = child(map, "path"); constraintMap; constraintMap = constraintMap->_next) {
		PathConstraintData *constraint = skeletonData->findConstraint<PathConstraintData>(constraintMap->_name);
		if (!constraint) JSON_ERROR("Path constraint not found: ", constraintMap->_name);
		int index = skeletonData->_constraints.indexOf(constraint);
		for (Json *timelineMap = constraintMap->_child; timelineMap; timelineMap = timelineMap->_next) {
			Json *keyMap = timelineMap->_child;
			if (!keyMap) continue;

			int frames = timelineMap->_size;
			const char *timelineName = timelineMap->_name;
			if (equals(timelineName, "position")) {
				readTimeline(timelines, keyMap, new (__FILE__, __LINE__) PathConstraintPositionTimeline(frames, frames, index), 0,
							 constraint->_positionMode == PositionMode_Fixed ? scale : 1);
			} else if (equals(timelineName, "spacing")) {
				readTimeline(timelines, keyMap, new (__FILE__, __LINE__) PathConstraintSpacingTimeline(frames, frames, index), 0,
							 constraint->_spacingMode == SpacingMode_Length || constraint->_spacingMode == SpacingMode_Fixed ? scale : 1);
			} else if (equals(timelineName, "mix")) {
				static const float defaults[] = {1, 1, NAN};
				static const char *names[] = {"mixRotate", "mixX", "mixY"};
				readTimeline(timelines, keyMap, new (__FILE__, __LINE__) PathConstraintMixTimeline(frames, frames * 3, index), defaults, 1, -1, names,
							 3);
			}
		}
	}

	// Physics constraint timelines.
	for (Json *constraintMap = child(map, "physics"); constraintMap; constraintMap = constraintMap->_next) {
		int index = -1;
		if (constraintMap->_name && strlen(constraintMap->_name) > 0) {
			PhysicsConstraintData *constraint = skeletonData->findConstraint<PhysicsConstraintData>(constraintMap->_name);
			if (!constraint) JSON_ERROR("Physics constraint not found: ", constraintMap->_name);
			index = skeletonData->_constraints.indexOf(constraint);
		}
		for (Json *timelineMap = constraintMap->_child; timelineMap; timelineMap = timelineMap->_next) {
			Json *keyMap = timelineMap->_child;
			if (!keyMap) continue;

			int frames = timelineMap->_size;
			const char *timelineName = timelineMap->_name;
			CurveTimeline1 *timeline;
			float defaultValue = 0;
			if (equals(timelineName, "reset")) {
				PhysicsConstraintResetTimeline *resetTimeline = new (__FILE__, __LINE__) PhysicsConstraintResetTimeline(frames, index);
				for (int frame = 0; keyMap; keyMap = keyMap->_next, frame++) resetTimeline->setFrame(frame, Json::getFloat(keyMap, "time", 0));
				timelines.add(resetTimeline);
				continue;
			} else if (equals(timelineName, "inertia"))
				timeline = new (__FILE__, __LINE__) PhysicsConstraintInertiaTimeline(frames, frames, index);
			else if (equals(timelineName, "strength"))
				timeline = new (__FILE__, __LINE__) PhysicsConstraintStrengthTimeline(frames, frames, index);
			else if (equals(timelineName, "damping"))
				timeline = new (__FILE__, __LINE__) PhysicsConstraintDampingTimeline(frames, frames, index);
			else if (equals(timelineName, "mass"))
				timeline = new (__FILE__, __LINE__) PhysicsConstraintMassTimeline(frames, frames, index);
			else if (equals(timelineName, "wind"))
				timeline = new (__FILE__, __LINE__) PhysicsConstraintWindTimeline(frames, frames, index);
			else if (equals(timelineName, "gravity"))
				timeline = new (__FILE__, __LINE__) PhysicsConstraintGravityTimeline(frames, frames, index);
			else if (equals(timelineName, "mix")) {
				defaultValue = 1;
				timeline = new (__FILE__, __LINE__) PhysicsConstraintMixTimeline(frames, frames, index);
			} else
				continue;
			readTimeline(timelines, keyMap, timeline, defaultValue, 1);
		}
	}

	// Slider timelines.
	for (Json *constraintMap = child(map, "slider"); constraintMap; constraintMap = constraintMap->_next) {
		SliderData *constraint = skeletonData->findConstraint<SliderData>(constraintMap->_name);
		if (!constraint) JSON_ERROR("Slider not found: ", constraintMap->_name);
		int index = skeletonData->_constraints.indexOf(constraint);
		for (Json *timelineMap = constraintMap->_child; timelineMap; timelineMap = timelineMap->_next) {
			Json *keyMap = timelineMap->_child;
			if (!keyMap) continue;

			int frames = timelineMap->_size;
			const char *timelineName = timelineMap->_name;
			if (equals(timelineName, "time"))
				readTimeline(timelines, keyMap, new (__FILE__, __LINE__) SliderTimeline(frames, frames, index), 1, 1);
			else if (equals(timelineName, "mix"))
				readTimeline(timelines, keyMap, new (__FILE__, __LINE__) SliderMixTimeline(frames, frames, index), 1, 1);
		}
	}

	// Range constraint timelines.
	for (Json *constraintMap = child(map, "range"); constraintMap; constraintMap = constraintMap->_next) {
		RangeConstraintData *constraint = skeletonData->findConstraint<RangeConstraintData>(constraintMap->_name);
		if (!constraint) JSON_ERROR("Range constraint not found: ", constraintMap->_name);
		int index = skeletonData->_constraints.indexOf(constraint);
		for (Json *timelineMap = constraintMap->_child; timelineMap; timelineMap = timelineMap->_next) {
			Json *keyMap = timelineMap->_child;
			if (!keyMap) continue;

			int frames = timelineMap->_size;
			const char *timelineName = timelineMap->_name;
			if (equals(timelineName, "mix"))
				readTimeline(timelines, keyMap, new (__FILE__, __LINE__) RangeConstraintMixTimeline(frames, frames, index), 1, 1);
			else if (equals(timelineName, "limits")) {
				int propertyCount = (int) constraint->_properties.size(), valueCount = 1 + (propertyCount << 1);
				RangeConstraintTimeline *timeline = new (__FILE__, __LINE__)
					RangeConstraintTimeline(frames, frames * valueCount, index, propertyCount);
				Array<String> names;
				Array<float> scales;
				names.add("softness");
				scales.add(1);
				for (int i = 0; i < propertyCount; i++) {
					const char *propertyName = rangePropertyNames[constraint->_properties[i]];
					names.add(String(propertyName).append("Min"));
					names.add(String(propertyName).append("Max"));
					float propertyScaleValue = propertyScale(propertyName, scale);
					scales.add(propertyScaleValue);
					scales.add(propertyScaleValue);
				}
				readTimeline(timelines, keyMap, timeline, names, scales);
			}
		}
	}

	// Attachment timelines.
	for (Json *attachmentsMap = child(map, "attachments"); attachmentsMap; attachmentsMap = attachmentsMap->_next) {
		Skin *skin = skeletonData->findSkin(attachmentsMap->_name);
		if (!skin) JSON_ERROR("Skin not found: ", attachmentsMap->_name);
		for (Json *slotMap = attachmentsMap->_child; slotMap; slotMap = slotMap->_next) {
			SlotData *slot = skeletonData->findSlot(slotMap->_name);
			if (!slot) JSON_ERROR("Attachment slot not found: ", slotMap->_name);
			int slotIndex = slot->getIndex();
			for (Json *attachmentMap = slotMap->_child; attachmentMap; attachmentMap = attachmentMap->_next) {
				Attachment *attachment = skin->getAttachment(slotIndex, attachmentMap->_name);
				if (!attachment) continue;// Declined by the attachment loader.
				for (Json *timelineMap = attachmentMap->_child; timelineMap; timelineMap = timelineMap->_next) {
					Json *keyMap = timelineMap->_child;
					if (!keyMap) continue;
					int frames = timelineMap->_size;
					const char *timelineName = timelineMap->_name;
					if (equals(timelineName, "deform")) {
						if (!attachment->getRTTI().instanceOf(VertexAttachment::rtti))
							JSON_ERROR("Deform attachment is not a vertex attachment: ", attachmentMap->_name);
						VertexAttachment *vertexAttachment = static_cast<VertexAttachment *>(attachment);
						Array<float> &vertices = vertexAttachment->getVertices();
						int deformLength = (int) vertexAttachment->getDeformLength();
						int split = (int) vertexAttachment->getUnweightedVertexCount();
						bool unweighted = split == deformLength;

						DeformTimeline *timeline = new (__FILE__, __LINE__) DeformTimeline(frames, frames, slotIndex, *vertexAttachment);
						float time = Json::getFloat(keyMap, "time", 0);
						Array<float> deform;
						for (int frame = 0, bezier = 0;; frame++) {
							Json *verticesValue = Json::getItem(keyMap, "vertices");
							if (!verticesValue) {
								if (unweighted)
									deform.clearAndAddAll(vertices);
								else {
									deform.setSize(deformLength, 0);
									for (int i = 0; i < deformLength; i++) deform[i] = i < split ? vertices[i] : 0;
								}
							} else {
								deform.setSize(deformLength, 0);
								for (int i = 0; i < deformLength; i++) deform[i] = 0;
								int start = Json::getInt(keyMap, "offset", 0);
								Json *vertex = verticesValue->_child;
								for (int i = start; vertex && i < deformLength; vertex = vertex->_next, i++) deform[i] = vertex->_valueFloat * scale;
								for (int i = 0; i < split; i++) deform[i] += vertices[i];
							}

							timeline->setFrame(frame, time, deform);
							Json *nextMap = keyMap->_next;
							if (!nextMap) {
								timeline->shrink(bezier);
								break;
							}
							float time2 = Json::getFloat(nextMap, "time", 0);
							Json *curve = Json::getItem(keyMap, "curve");
							if (curve) bezier = readCurve(curve, timeline, bezier, frame, 0, time, time2, 0, 1, 1);
							time = time2;
							keyMap = nextMap;
						}
						timelines.add(timeline);
					} else if (equals(timelineName, "scissor")) {
						if (!attachment->getRTTI().instanceOf(ScissorAttachment::rtti))
							JSON_ERROR("Scissor timeline attachment is not a scissor: ", attachmentMap->_name);
						static const float defaults[] = {0, 0};
						static const char *names[] = {"width", "height"};
						readTimeline(timelines, keyMap,
									 new (__FILE__, __LINE__)
										 ScissorTimeline(frames, frames << 1, slotIndex, *static_cast<ScissorAttachment *>(attachment)),
									 defaults, scale, -1, names, 2);
					} else if (equals(timelineName, "sequence")) {
						SequenceTimeline *timeline = new (__FILE__, __LINE__) SequenceTimeline(frames, slotIndex, *attachment);
						float lastDelay = 0;
						for (int frame = 0; keyMap; keyMap = keyMap->_next, frame++) {
							float delay = Json::getFloat(keyMap, "delay", lastDelay);
							timeline->setFrame(frame, Json::getFloat(keyMap, "time", 0),
											   SequenceMode_valueOf(Json::getString(keyMap, "mode", "hold")), Json::getInt(keyMap, "index", 0),
											   delay);
							lastDelay = delay;
						}
						timelines.add(timeline);
					} else if (equals(timelineName, "styles")) {
						if (!attachment->getRTTI().instanceOf(ShapeAttachment::rtti))
							JSON_ERROR("Style timeline attachment is not a shape: ", attachmentMap->_name);
						if (!readStyleTimelines(timelineMap, static_cast<ShapeAttachment *>(attachment), slotIndex, timelines)) return false;
					}
				}
			}
		}
	}

	// Draw order timeline.
	Json *drawOrderMap = Json::getItem(map, "drawOrder");
	if (drawOrderMap) {
		DrawOrderTimeline *timeline = new (__FILE__, __LINE__) DrawOrderTimeline(drawOrderMap->_size);
		timelines.add(timeline);
		int slotCount = (int) skeletonData->_slots.size(), frame = 0;
		for (Json *keyMap = drawOrderMap->_child; keyMap; keyMap = keyMap->_next, frame++) {
			Array<int> *drawOrder = NULL;
			if (!readDrawOrder(skeletonData, keyMap, slotCount, NULL, drawOrder)) return false;
			timeline->setFrame(frame, Json::getFloat(keyMap, "time", 0), drawOrder);
			delete drawOrder;
		}
	}

	// Draw order folder timelines.
	Json *drawOrderFoldersMap = Json::getItem(map, "drawOrderFolder");
	if (drawOrderFoldersMap) {
		for (Json *timelineMap = drawOrderFoldersMap->_child; timelineMap; timelineMap = timelineMap->_next) {
			Array<int> folderSlots;
			for (Json *slotEntry = child(timelineMap, "slots"); slotEntry; slotEntry = slotEntry->_next) {
				SlotData *slot = skeletonData->findSlot(stringValue(slotEntry));
				if (!slot) JSON_ERROR("Draw order folder slot not found: ", stringValue(slotEntry));
				folderSlots.add(slot->getIndex());
			}

			Json *keyMap = Json::getItem(timelineMap, "keys");
			DrawOrderFolderTimeline *timeline = new (__FILE__, __LINE__)
				DrawOrderFolderTimeline(keyMap ? keyMap->_size : 0, folderSlots, skeletonData->_slots.size());
			timelines.add(timeline);
			int frame = 0;
			for (keyMap = keyMap ? keyMap->_child : NULL; keyMap; keyMap = keyMap->_next, frame++) {
				Array<int> *drawOrder = NULL;
				if (!readDrawOrder(skeletonData, keyMap, (int) folderSlots.size(), &folderSlots, drawOrder)) return false;
				timeline->setFrame(frame, Json::getFloat(keyMap, "time", 0), drawOrder);
				delete drawOrder;
			}
		}
	}

	// Event timeline.
	Json *eventsMap = Json::getItem(map, "events");
	if (eventsMap) {
		EventTimeline *timeline = new (__FILE__, __LINE__) EventTimeline(eventsMap->_size);
		timelines.add(timeline);
		int frame = 0;
		for (Json *keyMap = eventsMap->_child; keyMap; keyMap = keyMap->_next, frame++) {
			const char *eventName = Json::getString(keyMap, "name", "");
			EventData *data = skeletonData->findEvent(eventName);
			if (!data) JSON_ERROR("Event not found: ", eventName);
			Event &setup = data->_setupPose;
			Event *event = new (__FILE__, __LINE__) Event(Json::getFloat(keyMap, "time", 0), *data);
			event->_intValue = Json::getInt(keyMap, "int", setup._intValue);
			event->_floatValue = Json::getFloat(keyMap, "float", setup._floatValue);
			event->_stringValue = Json::getString(keyMap, "string", setup._stringValue.buffer());
			if (data->_hasAudioPath) {
				event->_volume = Json::getFloat(keyMap, "volume", setup._volume);
				event->_balance = Json::getFloat(keyMap, "balance", setup._balance);
			}
			timeline->setFrame(frame, *event);
		}
	}
	return true;
}

bool SkeletonJson::readStyleTimelines(Json *timelineMap, ShapeAttachment *shape, int slotIndex, Array<Timeline *> &timelines) {
	float scale = _scale;
	for (Json *styleMap = timelineMap->_child; styleMap; styleMap = styleMap->_next) {
		Style *style = shape->findStyle(styleMap->_name);
		if (!style) JSON_ERROR("Style not found: ", styleMap->_name);
		for (Json *propMap = styleMap->_child; propMap; propMap = propMap->_next) {
			Json *keyMap = propMap->_child;
			if (!keyMap) continue;
			int frameCount = propMap->_size;
			const char *propName = propMap->_name;
			if (equals(propName, "visible")) {
				int offset = styleOffset(shape, style->getOffset() + Style::VISIBLE, 1);
				JSON_CHECK();
				StyleBoolTimeline *timeline = new (__FILE__, __LINE__) StyleBoolTimeline(frameCount, slotIndex, *shape, offset);
				for (int frame = 0; keyMap; keyMap = keyMap->_next, frame++)
					timeline->setFrame(frame, Json::getFloat(keyMap, "time", 0), Json::getBoolean(keyMap, "value", true));
				timelines.add(timeline);
			} else if (equals(propName, "color")) {
				int offset = styleOffset(shape, style->getOffset() + Style::R, 4);
				JSON_CHECK();
				readColorTimeline(timelines, keyMap,
								  new (__FILE__, __LINE__) StyleColorTimeline(frameCount, frameCount << 2, slotIndex, *shape, offset), 4);
			} else if (equals(propName, "gradient")) {
				Paint *paint = style->getGradient();
				if (!paint) JSON_ERROR("Style has no gradient: ", style->getName());
				int count = (int) paint->getStops().size();
				int offset = styleOffset(shape, style->getStopsOffset(), count);
				JSON_CHECK();
				StyleArrayTimeline *timeline = new (__FILE__, __LINE__) StyleArrayTimeline(frameCount, frameCount, slotIndex, *shape, offset, count);
				if (!readStyleArrayTimeline(timelines, keyMap, timeline, 0)) return false;
			} else if (equals(propName, "dashPattern")) {
				Stroke *s = stroke(style);
				if (!s) JSON_ERROR("Style is not a stroke: ", style->getName());
				if (!s->getDash()) JSON_ERROR("Stroke has no dash: ", style->getName());
				int count = (int) s->getDash()->getPattern().size();
				int offset = styleOffset(shape, s->getDashOffset() + Stroke::DASH_PATTERN, count);
				JSON_CHECK();
				StyleArrayTimeline *timeline = new (__FILE__, __LINE__) StyleArrayTimeline(frameCount, frameCount, slotIndex, *shape, offset, count);
				if (!readStyleArrayTimeline(timelines, keyMap, timeline, count)) return false;
			} else if (equals(propName, "taper")) {
				Stroke *s = stroke(style);
				if (!s) JSON_ERROR("Style is not a stroke: ", style->getName());
				if (!s->getTaper()) JSON_ERROR("Stroke has no taper: ", style->getName());
				int count = Stroke::TAPER_END_EASE + 1;
				int offset = styleOffset(shape, s->getTaperOffset(), count);
				JSON_CHECK();
				StyleArrayTimeline *timeline = new (__FILE__, __LINE__) StyleArrayTimeline(frameCount, frameCount, slotIndex, *shape, offset, count);
				if (!readStyleArrayTimeline(timelines, keyMap, timeline, s->getTaper()->getRelative() ? 0 : Stroke::TAPER_END_LENGTH + 1))
					return false;
			} else if (equals(propName, "sequenceIndex")) {
				int offset = styleOffset(shape, style->getSequenceOffset(), 1);
				JSON_CHECK();
				StyleSequenceTimeline *timeline = new (__FILE__, __LINE__) StyleSequenceTimeline(frameCount, slotIndex, *shape, offset);
				float lastDelay = 0;
				for (int frame = 0; keyMap; keyMap = keyMap->_next, frame++) {
					float delay = Json::getFloat(keyMap, "delay", lastDelay);
					timeline->setFrame(frame, Json::getFloat(keyMap, "time", 0), SequenceMode_valueOf(Json::getString(keyMap, "mode", "hold")),
									   Json::getInt(keyMap, "index", 0), delay);
					lastDelay = delay;
				}
				timelines.add(timeline);
			} else {
				int offset;
				float valueScale = 1, defaultValue = 0;
				bool strokeProperty = !equals(propName, "featherStrength");
				Stroke *s = stroke(style);
				if (strokeProperty && !s) {
					if (equals(propName, "width") || equals(propName, "miterLimit") || equals(propName, "dashPhase") ||
						equals(propName, "trimStart") || equals(propName, "trimEnd") || equals(propName, "trimOffset"))
						JSON_ERROR("Style is not a stroke: ", style->getName());
					JSON_ERROR("Invalid style property: ", propName);
				}
				if (equals(propName, "width")) {
					offset = s->getOffset() + Stroke::WIDTH;
					valueScale = scale;
				} else if (equals(propName, "miterLimit"))
					offset = s->getOffset() + Stroke::MITER_LIMIT;
				else if (equals(propName, "dashPhase")) {
					offset = s->getDashOffset() + Stroke::DASH_PHASE;
					valueScale = scale;
				} else if (equals(propName, "trimStart"))
					offset = s->getTrimOffset() + Stroke::TRIM_START;
				else if (equals(propName, "trimEnd")) {
					offset = s->getTrimOffset() + Stroke::TRIM_END;
					defaultValue = 1;
				} else if (equals(propName, "trimOffset"))
					offset = s->getTrimOffset() + Stroke::TRIM_OFFSET;
				else if (equals(propName, "featherStrength")) {
					offset = style->getFeatherOffset();
					valueScale = scale;
				} else
					JSON_ERROR("Invalid style property: ", propName);
				offset = styleOffset(shape, offset, 1);
				JSON_CHECK();
				readTimeline(timelines, keyMap, new (__FILE__, __LINE__) StyleTimeline1(frameCount, frameCount, slotIndex, *shape, offset),
							 defaultValue, valueScale);
			}
		}
	}
	return true;
}

/// @param scaled The number of leading values that are lengths, scaled by the skeleton scale.
bool SkeletonJson::readStyleArrayTimeline(Array<Timeline *> &timelines, Json *keyMap, StyleArrayTimeline *timeline, int scaled) {
	timelines.add(timeline);
	float scale = _scale, time = Json::getFloat(keyMap, "time", 0);
	Array<float> values;
	for (int frame = 0, bezier = 0;; frame++) {
		Json::asFloatArray(Json::getItem(keyMap, "values"), values);
		// Applying reads getCount() values: the reference runtime fails when applying fewer.
		if ((int) values.size() != timeline->getCount()) JSON_ERROR("Invalid style timeline values count: ", String().append((int) values.size()));
		if (scale != 1) {
			for (int i = 0; i < scaled && i < (int) values.size(); i++) values[i] *= scale;
		}
		timeline->setFrame(frame, time, values);
		Json *nextMap = keyMap->_next;
		if (!nextMap) {
			timeline->shrink(bezier);
			break;
		}
		float time2 = Json::getFloat(nextMap, "time", 0);
		Json *curve = Json::getItem(keyMap, "curve");
		if (curve) bezier = readCurve(curve, timeline, bezier, frame, 0, time, time2, 0, 1, 1);
		time = time2;
		keyMap = nextMap;
	}
	return true;
}

bool SkeletonJson::readColorTimeline(Array<Timeline *> &timelines, Json *keyMap, CurveTimeline *timeline, int n) {
	float *frames = timeline->getFrames().buffer();
	int entries = n + 1;
	frames[0] = Json::getFloat(keyMap, "time", 0);
	color(keyMap, frames, 1, n);
	for (int frame = 0, f = 0, bezier = 0;; frame++, f += entries) {
		Json *nextMap = keyMap->_next;
		if (!nextMap) {
			timeline->shrink(bezier);
			break;
		}
		int nf = f + entries;
		frames[nf] = Json::getFloat(nextMap, "time", 0);
		color(nextMap, frames, nf + 1, n);
		Json *curve = Json::getItem(keyMap, "curve");
		if (curve) {
			float time = frames[f], time2 = frames[nf];
			for (int i = 1; i <= n; i++) bezier = readCurve(curve, timeline, bezier, frame, i - 1, time, time2, frames[f + i], frames[nf + i], 1);
		}
		keyMap = nextMap;
	}
	timelines.add(timeline);
	return true;
}

void SkeletonJson::readTimeline(Array<Timeline *> &timelines, Json *keyMap, CurveTimeline1 *timeline, float defaultValue, float scale) {
	static const char *names[] = {"value"};
	readTimeline(timelines, keyMap, timeline, &defaultValue, scale, -1, names, 1);
}

void SkeletonJson::readTimeline(Array<Timeline *> &timelines, Json *keyMap, CurveTimeline *timeline, const float *defaults, float scale, int mapped,
								const char **names, int n) {
	float *frames = timeline->getFrames().buffer();
	int entries = n + 1;
	frames[0] = Json::getFloat(keyMap, "time", 0);
	values(keyMap, frames, 1, names, n, defaults, scale, mapped);
	for (int frame = 0, f = 0, bezier = 0;; frame++, f += entries) {
		Json *nextMap = keyMap->_next;
		if (!nextMap) {
			timeline->shrink(bezier);
			break;
		}
		int nf = f + entries;
		frames[nf] = Json::getFloat(nextMap, "time", 0);
		values(nextMap, frames, nf + 1, names, n, defaults, scale, mapped);
		Json *curve = Json::getItem(keyMap, "curve");
		if (curve) {
			float time = frames[f], time2 = frames[nf];
			for (int i = 1, index = 0; i <= n; i++) {
				if ((mapped & 1 << (i - 1)) != 0)
					bezier = readCurve(curve, timeline, bezier, frame, i - 1, index++, time, time2, frames[f + i], frames[nf + i], scale);
				else if (curve->_type != Json::JSON_STRING)
					timeline->setBezier(bezier++, frame, i - 1, time, 0, time, 0, time2, 0, time2, 0);
			}
		}
		keyMap = nextMap;
	}
	timelines.add(timeline);
}

/// Reads a timeline with a scale for each value. Missing values are 0.
void SkeletonJson::readTimeline(Array<Timeline *> &timelines, Json *keyMap, CurveTimeline *timeline, Array<String> &names, Array<float> &scales) {
	float *frames = timeline->getFrames().buffer();
	int n = (int) names.size(), entries = n + 1;
	int f = 0;
	for (Json *entry = keyMap; entry; entry = entry->_next, f += entries) {
		frames[f] = Json::getFloat(entry, "time", 0);
		for (int i = 0; i < n; i++) frames[f + 1 + i] = Json::getFloat(entry, names[i].buffer(), 0) * scales[i];
	}
	int bezier = 0;
	f = 0;
	for (int frame = 0; keyMap->_next; keyMap = keyMap->_next, frame++, f += entries) {
		Json *curve = Json::getItem(keyMap, "curve");
		if (!curve) continue;
		float time = frames[f], time2 = frames[f + entries];
		for (int i = 1; i <= n; i++)
			bezier = readCurve(curve, timeline, bezier, frame, i - 1, time, time2, frames[f + i], frames[f + entries + i], scales[i - 1]);
	}
	timeline->shrink(bezier);
	timelines.add(timeline);
}

bool SkeletonJson::readDrawOrder(SkeletonData *skeletonData, Json *keyMap, int slotCount, Array<int> *folderSlots, Array<int> *&drawOrder) {
	drawOrder = NULL;
	Json *changes = Json::getItem(keyMap, "offsets");
	if (!changes) return true;// Setup draw order.
	Array<int> *result = new (__FILE__, __LINE__) Array<int>();
	result->setSize(slotCount, -1);
	for (int i = 0; i < slotCount; i++) (*result)[i] = -1;
	Array<int> unchanged;
	unchanged.setSize(slotCount - changes->_size > 0 ? slotCount - changes->_size : 0, 0);
	int originalIndex = 0, unchangedIndex = 0;
	for (Json *offsetMap = changes->_child; offsetMap; offsetMap = offsetMap->_next) {
		const char *slotName = Json::getString(offsetMap, "slot", "");
		SlotData *slot = skeletonData->findSlot(slotName);
		if (!slot) {
			delete result;
			JSON_ERROR("Draw order slot not found: ", slotName);
		}
		int index;
		if (!folderSlots)
			index = slot->getIndex();
		else {
			index = -1;
			for (int i = 0; i < slotCount; i++) {
				if ((*folderSlots)[i] == slot->getIndex()) {
					index = i;
					break;
				}
			}
			if (index == -1) {
				delete result;
				JSON_ERROR("Slot not in folder: ", slotName);
			}
		}
		// Collect unchanged items.
		while (originalIndex != index) unchanged[unchangedIndex++] = originalIndex++;
		// Set changed items.
		(*result)[originalIndex + Json::getInt(offsetMap, "offset", 0)] = originalIndex;
		originalIndex++;
	}
	// Collect remaining unchanged items.
	while (originalIndex < slotCount) unchanged[unchangedIndex++] = originalIndex++;
	// Fill in unchanged items.
	for (int i = slotCount - 1; i >= 0; i--)
		if ((*result)[i] == -1) (*result)[i] = unchanged[--unchangedIndex];
	drawOrder = result;
	return true;
}

int SkeletonJson::readCurve(Json *curve, CurveTimeline *timeline, int bezier, int frame, int value, float time1, float time2, float value1,
							float value2, float scale) {
	return readCurve(curve, timeline, bezier, frame, value, value, time1, time2, value1, value2, scale);
}

/// @param index The curve's index in the curve array.
int SkeletonJson::readCurve(Json *curve, CurveTimeline *timeline, int bezier, int frame, int value, int index, float time1, float time2, float value1,
							float value2, float scale) {
	if (curve->_type == Json::JSON_STRING) {
		if (equals(stringValue(curve), "stepped")) timeline->setStepped(frame);
		return bezier;
	}
	curve = Json::getItem(curve, index << 2);
	float cx1 = curve->_valueFloat;
	curve = curve->_next;
	float cy1 = curve->_valueFloat * scale;
	curve = curve->_next;
	float cx2 = curve->_valueFloat;
	curve = curve->_next;
	float cy2 = curve->_valueFloat * scale;
	timeline->setBezier(bezier, frame, value, time1, value1, cx1, cy1, cx2, cy2, time2, value2);
	return bezier + 1;
}

void SkeletonJson::addTimelineSlot(Attachment *source, int slotIndex) {
	Array<int> &slots = source->getTimelineSlots();
	for (size_t i = 0, n = slots.size(); i < n; i++)
		if (slots[i] == slotIndex) return;
	slots.add(slotIndex);
}

/// Fails when shape data is out of range: contours, control length, contour lists, style bones, anchors, or a style block over the
/// timeline offset limit. Rendering doesn't check them.
bool SkeletonJson::validateShape(ShapeAttachment *shape, SkeletonData *skeletonData) {
	const String &name = shape->getName();
	String suffix = String(", shape: ").append(name);
	Array<int> &shapeContours = shape->getContours();
	int count = (int) shapeContours.size(), controlLength = shape->getControlLength(), length = (int) shape->getWorldVerticesLength();
	if (controlLength < 0 || (controlLength & 1) != 0 || controlLength > length)
		JSON_ERROR(String("Invalid control length: ").append(controlLength), suffix);
	for (int i = 0, previous = -1; i < count; i++) {
		int start = shapeContours[i] >> 1;
		if (start <= previous || (start & 1) != 0 || start >= controlLength) JSON_ERROR(String("Invalid contour: ").append(shapeContours[i]), suffix);
		previous = start;
	}
	Array<Style *> &styles = shape->getStyles();
	for (size_t i = 0, n = styles.size(); i < n; i++) {
		Style *style = styles[i];
		String styleSuffix = String(", style: ").append(style->getName()).append(suffix);
		if (style->hasContours()) {
			Array<int> &contours = style->getContours();
			int invalid = invalidContour(contours, count);
			if (invalid != -1) JSON_ERROR(String("Invalid style contour: ").append(contours[invalid]), styleSuffix);
		}
		int bone = style->getBone();
		if (bone < -1 || bone >= (int) skeletonData->_bones.size()) JSON_ERROR(String("Invalid style bone: ").append(bone), styleSuffix);
		Paint *gradient = style->getGradient();
		if (gradient && !validateAnchor(gradient->getAnchor(), gradient->getType() == PaintType_FocalRadial ? 6 : 4, length, style, name))
			return false;
		Paint *texture = style->getTexture();
		if (texture && !validateAnchor(texture->getAnchor(), 6, length, style, name)) return false;
		Feather *feather = style->getFeather();
		if (feather && !validateAnchor(feather->getAnchor(), 4, length, style, name)) return false;
	}
	if (shape->getSetupBlock().size() > 32768)// Timeline property IDs keep 15 bits of offsets.
		JSON_ERROR(String("Style block too large: ").append((int) shape->getSetupBlock().size()), suffix);
	Array<int> &rigid = shape->getRigidContours();
	int invalid = invalidContour(rigid, count);
	if (invalid != -1) JSON_ERROR(String("Invalid rigid contour: ").append(rigid[invalid]), suffix);
	Array<int> &split = shape->getSplitContours();
	invalid = invalidContour(split, count);
	if (invalid != -1) JSON_ERROR(String("Invalid split contour: ").append(split[invalid]), suffix);
	return true;
}

bool SkeletonJson::validateAnchor(int anchor, int floats, int length, Style *style, const String &name) {
	if (anchor < 0 || (anchor & 1) != 0 || anchor + floats > length)
		JSON_ERROR(String("Invalid anchor: ").append(anchor), String(", style: ").append(style->getName()).append(", shape: ").append(name));
	return true;
}

int SkeletonJson::styleOffset(ShapeAttachment *shape, int offset, int count) {
	if (offset < 0 || offset + count > (int) shape->getSetupBlock().size()) {
		setError(String("Invalid style timeline offset: ").append(offset), String(", shape: ").append(shape->getName()));
		return -1;
	}
	return offset;
}
