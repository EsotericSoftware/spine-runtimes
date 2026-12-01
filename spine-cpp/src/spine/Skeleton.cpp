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

#include <spine/Skeleton.h>
#include <spine/Group.h>
#include <spine/ShapeAttachment.h>

#include <spine/Attachment.h>
#include <spine/Bone.h>
#include <spine/BonePose.h>
#include <spine/IkConstraint.h>
#include <spine/PathConstraint.h>
#include <spine/PhysicsConstraint.h>
#include <spine/SkeletonData.h>
#include <spine/Skin.h>
#include <spine/Slider.h>
#include <spine/Slot.h>
#include <spine/TransformConstraint.h>

#include <spine/BoneData.h>
#include <spine/ClippingAttachment.h>
#include <spine/IkConstraintData.h>
#include <spine/MeshAttachment.h>
#include <spine/PathAttachment.h>
#include <spine/PathConstraintData.h>
#include <spine/PhysicsConstraintData.h>
#include <spine/RegionAttachment.h>
#include <spine/SkeletonClipping.h>
#include <spine/SlotData.h>
#include <spine/TransformConstraintData.h>

#include <spine/ArrayUtils.h>

#include <float.h>
#include <limits.h>

using namespace spine;

Skeleton::Skeleton(SkeletonData &skeletonData)
	: _data(skeletonData), _drawOrder(_slots), _skin(NULL), _color(1, 1, 1, 1), _x(0), _y(0), _scaleX(1), _scaleY(1), _windX(1), _windY(0),
	  _gravityX(0), _gravityY(1), _time(0), _update(1), _applying(false), _activeChanged(false), _skinChanged(false), _newSkin(NULL) {

	_bones.ensureCapacity(_data.getBones().size());
	for (size_t i = 0; i < _data.getBones().size(); ++i) {
		BoneData *data = _data.getBones()[i];

		Bone *bone;
		if (data->getParent() == NULL) {
			bone = new (__FILE__, __LINE__) Bone(*data, NULL);
		} else {
			Bone *parent = _bones[data->getParent()->getIndex()];
			bone = new (__FILE__, __LINE__) Bone(*data, parent);
			parent->getChildren().add(bone);
		}

		_bones.add(bone);
	}

	_groups.ensureCapacity(_data.getGroups().size());
	for (size_t i = 0; i < _data.getGroups().size(); ++i) _groups.add(new (__FILE__, __LINE__) Group(*_data.getGroups()[i]));

	_slots.ensureCapacity(_data.getSlots().size());
	for (size_t i = 0; i < _data.getSlots().size(); ++i) {
		SlotData *data = _data.getSlots()[i];
		Slot *slot = new (__FILE__, __LINE__) Slot(*data, *this);
		_slots.add(slot);
	}
	_drawOrder.setupPose();

	_physics.ensureCapacity(8);
	_constraints.ensureCapacity(_data.getConstraints().size());
	for (size_t i = 0; i < _data.getConstraints().size(); ++i) {
		ConstraintData *constraintData = _data.getConstraints()[i];
		Constraint *constraint = &constraintData->create(*this);
		if (constraint->getRTTI().instanceOf(PhysicsConstraint::rtti)) {
			_physics.add(static_cast<PhysicsConstraint *>(constraint));
		}
		_constraints.add(constraint);
	}

	updateActive();
}

Skeleton::Skeleton(Skeleton &skeleton)
	: _data(skeleton._data), _drawOrder(_slots), _skin(skeleton._skin), _color(skeleton._color), _x(skeleton._x), _y(skeleton._y),
	  _scaleX(skeleton._scaleX), _scaleY(skeleton._scaleY), _windX(skeleton._windX), _windY(skeleton._windY), _gravityX(skeleton._gravityX),
	  _gravityY(skeleton._gravityY), _time(skeleton._time), _update(1), _applying(false), _activeChanged(false), _skinChanged(skeleton._skinChanged),
	  _newSkin(skeleton._newSkin) {
	_bones.ensureCapacity(skeleton._bones.size());
	for (size_t i = 0, n = skeleton._bones.size(); i < n; i++) {
		Bone *bone = skeleton._bones[i], *newBone;
		if (bone->getParent() == NULL)
			newBone = new (__FILE__, __LINE__) Bone(*bone, NULL);
		else {
			Bone *parent = _bones[bone->getParent()->getData().getIndex()];
			newBone = new (__FILE__, __LINE__) Bone(*bone, parent);
			parent->getChildren().add(newBone);
		}
		_bones.add(newBone);
	}

	_groups.ensureCapacity(skeleton._groups.size());
	for (size_t i = 0, n = skeleton._groups.size(); i < n; i++) _groups.add(new (__FILE__, __LINE__) Group(*skeleton._groups[i]));

	_slots.ensureCapacity(skeleton._slots.size());
	for (size_t i = 0, n = skeleton._slots.size(); i < n; i++) {
		Slot *slot = skeleton._slots[i];
		_slots.add(new (__FILE__, __LINE__) Slot(*slot, *_bones[slot->getBone().getData().getIndex()], *this));
	}

	Array<Slot *> &drawOrder = _drawOrder.getPose(), &order = skeleton._drawOrder.getPose();
	drawOrder.clear();
	for (size_t i = 0, n = order.size(); i < n; i++) drawOrder.add(_slots[order[i]->getData().getIndex()]);

	_physics.ensureCapacity(skeleton._physics.size());
	_constraints.ensureCapacity(skeleton._constraints.size());
	for (size_t i = 0, n = skeleton._constraints.size(); i < n; i++) {
		Constraint *constraint = &skeleton._constraints[i]->copy(*this);
		if (constraint->getRTTI().instanceOf(PhysicsConstraint::rtti)) _physics.add(static_cast<PhysicsConstraint *>(constraint));
		_constraints.add(constraint);
	}

	updateActive();
}

Skeleton::~Skeleton() {
	ArrayUtils::deleteElements(_bones);
	ArrayUtils::deleteElements(_slots);
	ArrayUtils::deleteElements(_groups);
	ArrayUtils::deleteElements(_constraints);
}

void Skeleton::updateActive() {
	if (_applying) {
		_activeChanged = true;
		return;
	}
	_activeChanged = false;

	size_t boneCount = _bones.size();
	Bone **bones = _bones.buffer();
	for (size_t i = 0; i < boneCount; i++) {
		Bone *bone = bones[i];
		bone->_active = !bone->_data.getSkinRequired();
	}
	if (_skin) {
		Array<BoneData *> &skinBones = _skin->getBones();
		for (size_t i = 0, n = skinBones.size(); i < n; i++) {
			Bone *bone = _bones[skinBones[i]->getIndex()];
			do {
				bone->_active = true;
				bone = bone->_parent;
			} while (bone);
		}
	}
	_activeBones.clear();
	for (size_t i = 0; i < boneCount; i++)
		if (bones[i]->_active) _activeBones.add(bones[i]);

	_activeConstraints.clear();
	Constraint **constraints = _constraints.buffer();
	for (size_t i = 0, n = _constraints.size(); i < n; i++) {
		Constraint *constraint = constraints[i];
		bool active = constraint->isSourceActive() &&
			((!constraint->getData().getSkinRequired()) || (_skin && _skin->_constraints.contains(&constraint->getData())));
		constraint->setActive(active);
		if (active) _activeConstraints.add(constraint);
	}
}

void spine::addConstrainedPosed(Skeleton &skeleton, Posed &object) {
	skeleton._constrained.add(&object);
}

void Skeleton::updateWorldTransform(Physics physics) {
	int update = ++_update;
	if (update == 0) _update = update = 1;

	if (_skinChanged) setSkin(_newSkin);// Requested while constraints were applied.
	if (_activeChanged) updateActive();

	Posed **constrained = _constrained.buffer();
	for (size_t i = 0, n = _constrained.size(); i < n; i++) constrained[i]->unconstrained();
	_constrained.clear();
	_drawOrder.unconstrained();

	_applying = true;
	Constraint **constraints = _activeConstraints.buffer();
	for (size_t i = 0, n = _activeConstraints.size(); i < n; i++) constraints[i]->apply(*this, physics);
	_applying = false;

	Bone **bones = _activeBones.buffer();
	for (size_t i = 0, n = _activeBones.size(); i < n; i++) {
		BonePose &pose = *bones[i]->_appliedPose;
		if (pose._world != update) pose.updateWorldTransform(*this);
	}
}

void Skeleton::setupPose() {
	setupPoseBones();
	setupPoseGroups();
	setupPoseSlots();
}

void Skeleton::setupPoseGroups() {
	for (size_t i = 0, n = _groups.size(); i < n; i++) _groups[i]->setupPose();
}

Array<Group *> &Skeleton::getGroups() {
	return _groups;
}

Group *Skeleton::findGroup(const String &groupName) {
	for (size_t i = 0, n = _groups.size(); i < n; i++)
		if (_groups[i]->getData().getName() == groupName) return _groups[i];
	return NULL;
}

void Skeleton::setupPoseBones() {
	Bone **bones = _bones.buffer();
	for (size_t i = 0, n = _bones.size(); i < n; ++i) {
		bones[i]->setupPose();
	}

	Constraint **constraints = _constraints.buffer();
	for (size_t i = 0, n = _constraints.size(); i < n; ++i) {
		constraints[i]->setupPose();
	}
}

void Skeleton::setupPoseSlots() {
	Slot **slots = _slots.buffer();
	size_t n = _slots.size();
	_drawOrder.setupPose();
	for (size_t i = 0; i < n; ++i) {
		slots[i]->setupPose();
	}
}

SkeletonData &Skeleton::getData() {
	return _data;
}

Array<Bone *> &Skeleton::getBones() {
	return _bones;
}

Bone *Skeleton::getRootBone() {
	return _bones.size() == 0 ? NULL : _bones[0];
}

Bone *Skeleton::findBone(const String &boneName) {
	if (boneName.isEmpty()) return NULL;
	Bone **bones = _bones.buffer();
	for (size_t i = 0, n = _bones.size(); i < n; i++) {
		if (bones[i]->_data.getName() == boneName) return bones[i];
	}
	return NULL;
}

Array<Slot *> &Skeleton::getSlots() {
	return _slots;
}

Slot *Skeleton::findSlot(const String &slotName) {
	if (slotName.isEmpty()) return NULL;
	Slot **slots = _slots.buffer();
	for (size_t i = 0, n = _slots.size(); i < n; i++) {
		if (slots[i]->_data.getName() == slotName) return slots[i];
	}
	return NULL;
}

DrawOrder &Skeleton::getDrawOrder() {
	return _drawOrder;
}

Skin *Skeleton::getSkin() {
	return _skin;
}

void Skeleton::setSkin(const String &skinName) {
	Skin *skin = skinName.isEmpty() ? NULL : _data.findSkin(skinName);
	if (skin == NULL) return;
	setSkin(skin);
}

void Skeleton::setSkin(Skin *newSkin) {
	if (_applying) {
		_newSkin = newSkin;
		_skinChanged = true;
		return;
	}
	_skinChanged = false;// A newer skin overrides one requested by a constraint.
	_newSkin = NULL;
	if (_skin == newSkin) return;
	if (newSkin != NULL) {
		if (_skin != NULL) {
			newSkin->attachAll(*this, *_skin);
		} else {
			Slot **slots = _slots.buffer();
			for (size_t i = 0, n = _slots.size(); i < n; ++i) {
				Slot *slot = slots[i];
				const String &name = slot->_data.getAttachmentName();
				if (name.length() > 0) {
					Attachment *attachment = newSkin->getAttachment(i, name);
					if (attachment != NULL) {
						slot->_pose.setAttachment(attachment);
					}
				}
			}
		}
	}
	_skin = newSkin;
	updateActive();
}

Attachment *Skeleton::getAttachment(const String &slotName, const String &placeholder) {
	SlotData *slot = _data.findSlot(slotName);
	if (slot == NULL) return NULL;
	return getAttachment(slot->getIndex(), placeholder);
}

Attachment *Skeleton::getAttachment(int slotIndex, const String &placeholder) {
	if (placeholder.isEmpty()) return NULL;
	if (_skin != NULL) {
		Attachment *attachment = _skin->getAttachment(slotIndex, placeholder);
		if (attachment != NULL) return attachment;
	}
	if (_data.getDefaultSkin() != NULL) return _data.getDefaultSkin()->getAttachment(slotIndex, placeholder);
	return NULL;
}

void Skeleton::setAttachment(const String &slotName, const String &placeholder) {
	if (slotName.isEmpty()) return;
	Slot *slot = findSlot(slotName);
	if (slot == NULL) return;
	Attachment *attachment = NULL;
	if (!placeholder.isEmpty()) {
		attachment = getAttachment(slot->_data.getIndex(), placeholder);
		if (attachment == NULL) return;
	}
	slot->_pose.setAttachment(attachment);
}

Array<Constraint *> &Skeleton::getConstraints() {
	return _constraints;
}

Array<PhysicsConstraint *> &Skeleton::getPhysicsConstraints() {
	return _physics;
}

bool Skeleton::getBounds(float &outX, float &outY, float &outWidth, float &outHeight) {
	Array<float> outVertexBuffer;
	return getBounds(outX, outY, outWidth, outHeight, outVertexBuffer, NULL);
}

bool Skeleton::getBounds(float &outX, float &outY, float &outWidth, float &outHeight, Array<float> &outVertexBuffer, SkeletonClipping *clipper) {
	static unsigned short quadIndices[] = {0, 1, 2, 2, 3, 0};
	// Integer limits like the reference runtime, so a skeleton without bounded attachments gives the same values.
	float minX = (float) INT_MAX, minY = (float) INT_MAX, maxX = (float) INT_MIN, maxY = (float) INT_MIN;

	Array<Slot *> &drawOrder = _drawOrder.getAppliedPose();
	Slot **drawOrderSlots = drawOrder.buffer();
	for (size_t i = 0, n = drawOrder.size(); i < n; ++i) {
		Slot *slot = drawOrderSlots[i];
		Attachment *attachment = slot->getAppliedPose().getAttachment();
		if (!slot->_bone._active ||
			(slot->getData().getBlendMode() == BlendMode_Hidden && !(attachment && attachment->getRTTI().instanceOf(ClippingAttachment::rtti)))) {
			if (clipper != NULL) clipper->clipEnd(*slot);
			continue;
		}
		size_t verticesLength = 0;
		float *vertices = NULL;
		unsigned short *triangles = NULL;
		size_t trianglesLength = 0;

		if (attachment != NULL) {
			if (attachment->getRTTI().instanceOf(RegionAttachment::rtti)) {
				RegionAttachment *regionAttachment = static_cast<RegionAttachment *>(attachment);
				verticesLength = 8;
				outVertexBuffer.setSize(8, 0);
				regionAttachment->computeWorldVertices(*slot, regionAttachment->getOffsets(slot->getAppliedPose()), outVertexBuffer, 0);
				vertices = outVertexBuffer.buffer();
				triangles = quadIndices;
				trianglesLength = 6;
			} else if (attachment->getRTTI().instanceOf(MeshAttachment::rtti)) {
				MeshAttachment *mesh = static_cast<MeshAttachment *>(attachment);
				verticesLength = mesh->getWorldVerticesLength();
				outVertexBuffer.setSize(verticesLength, 0);
				mesh->computeWorldVertices(*this, *slot, outVertexBuffer.buffer(), 0);
				vertices = outVertexBuffer.buffer();
				triangles = mesh->getTriangles().buffer();
				trianglesLength = mesh->getTriangles().size();
			} else if (attachment->getRTTI().instanceOf(ShapeAttachment::rtti)) {
				float bounds[4];
				if (static_cast<ShapeAttachment *>(attachment)->getWorldBounds(*this, *slot, bounds, outVertexBuffer)) {
					minX = MathUtil::min(minX, bounds[0]);
					minY = MathUtil::min(minY, bounds[1]);
					maxX = MathUtil::max(maxX, bounds[2]);
					maxY = MathUtil::max(maxY, bounds[3]);
				}
			} else if (attachment->getRTTI().instanceOf(ClippingAttachment::rtti) && clipper != NULL) {
				clipper->clipEnd(*slot);
				clipper->clipStart(*this, *slot, static_cast<ClippingAttachment *>(attachment));
				continue;
			}

			if (vertices != NULL) {
				if (clipper != NULL && clipper->isClipping() && clipper->clipTriangles(vertices, triangles, trianglesLength)) {
					vertices = clipper->getClippedVertices().buffer();
					verticesLength = clipper->getClippedVertices().size();
				}
				for (size_t ii = 0; ii < verticesLength; ii += 2) {
					float x = vertices[ii], y = vertices[ii + 1];
					minX = MathUtil::min(minX, x);
					minY = MathUtil::min(minY, y);
					maxX = MathUtil::max(maxX, x);
					maxY = MathUtil::max(maxY, y);
				}
			}
		}
		if (clipper != NULL) clipper->clipEnd(*slot);
	}
	if (clipper != NULL) clipper->clipEnd();

	outX = minX;
	outY = minY;
	outWidth = maxX - minX;
	outHeight = maxY - minY;
	return minX <= maxX;
}

Color &Skeleton::getColor() {
	return _color;
}

void Skeleton::setColor(Color &color) {
	_color.set(color.r, color.g, color.b, color.a);
}

void Skeleton::setColor(float r, float g, float b, float a) {
	_color.set(r, g, b, a);
}

float Skeleton::getScaleX() {
	return _scaleX;
}

void Skeleton::setScaleX(float inValue) {
	_scaleX = inValue;
}

float Skeleton::getScaleY() {
	return _scaleY * (Bone::isYDown() ? -1 : 1);
}

void Skeleton::setScaleY(float inValue) {
	_scaleY = inValue;
}

void Skeleton::setScale(float scaleX, float scaleY) {
	_scaleX = scaleX;
	_scaleY = scaleY;
}

float Skeleton::getX() {
	return _x;
}

void Skeleton::setX(float inValue) {
	_x = inValue;
}

float Skeleton::getY() {
	return _y;
}

void Skeleton::setY(float inValue) {
	_y = inValue;
}

void Skeleton::setPosition(float x, float y) {
	_x = x;
	_y = y;
}

void Skeleton::getPosition(float &x, float &y) {
	x = _x;
	y = _y;
}

float Skeleton::getWindX() {
	return _windX;
}

void Skeleton::setWindX(float windX) {
	_windX = windX;
}

float Skeleton::getWindY() {
	return _windY;
}

void Skeleton::setWindY(float windY) {
	_windY = windY;
}

float Skeleton::getGravityX() {
	return _gravityX;
}

void Skeleton::setGravityX(float gravityX) {
	_gravityX = gravityX;
}

float Skeleton::getGravityY() {
	return _gravityY;
}

void Skeleton::setGravityY(float gravityY) {
	_gravityY = gravityY;
}

void Skeleton::physicsTranslate(float x, float y) {
	PhysicsConstraint **constraints = _physics.buffer();
	for (size_t i = 0, n = _physics.size(); i < n; i++) {
		constraints[i]->translate(x, y);
	}
}

void Skeleton::physicsRotate(float x, float y, float degrees) {
	PhysicsConstraint **constraints = _physics.buffer();
	for (size_t i = 0, n = _physics.size(); i < n; i++) {
		constraints[i]->rotate(x, y, degrees);
	}
}

float Skeleton::getTime() {
	return _time;
}

void Skeleton::setTime(float time) {
	_time = time;
}

void Skeleton::update(float delta) {
	_time += delta;
}