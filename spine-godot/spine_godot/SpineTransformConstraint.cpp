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

#include "SpineTransformConstraint.h"
#include "SpineTransformConstraintPose.h"
#include "SpineCommon.h"
#include "SpineController.h"
#include "SpineSkeleton.h"
#include "SpineSprite.h"

void SpineTransformConstraint::_bind_methods() {
	ClassDB::bind_method(D_METHOD("update", "skeleton"), &SpineTransformConstraint::update);
	ClassDB::bind_method(D_METHOD("get_data"), &SpineTransformConstraint::get_data);
	ClassDB::bind_method(D_METHOD("get_bones"), &SpineTransformConstraint::get_bones);
	ClassDB::bind_method(D_METHOD("get_source"), &SpineTransformConstraint::get_source);
	ClassDB::bind_method(D_METHOD("set_source", "v"), &SpineTransformConstraint::set_source);
	ClassDB::bind_method(D_METHOD("get_source_slot"), &SpineTransformConstraint::get_source_slot);
	ClassDB::bind_method(D_METHOD("set_source_slot", "v"), &SpineTransformConstraint::set_source_slot);
	ClassDB::bind_method(D_METHOD("get_relative_source"), &SpineTransformConstraint::get_relative_source);
	ClassDB::bind_method(D_METHOD("set_relative_source", "v"), &SpineTransformConstraint::set_relative_source);
	ClassDB::bind_method(D_METHOD("get_relative_target"), &SpineTransformConstraint::get_relative_target);
	ClassDB::bind_method(D_METHOD("set_relative_target", "v"), &SpineTransformConstraint::set_relative_target);
	ClassDB::bind_method(D_METHOD("get_pose"), &SpineTransformConstraint::get_pose);
	ClassDB::bind_method(D_METHOD("get_applied_pose"), &SpineTransformConstraint::get_applied_pose);
	ClassDB::bind_method(D_METHOD("is_active"), &SpineTransformConstraint::is_active);
	ClassDB::bind_method(D_METHOD("set_active", "v"), &SpineTransformConstraint::set_active);
}

void SpineTransformConstraint::update(Ref<SpineSkeleton> skeleton) {
	SPINE_CHECK(get_spine_object(), )
	SPINE_CHECK(skeleton.is_valid() && skeleton->get_spine_object(), )
	get_spine_object()->apply(*skeleton->get_spine_object(), spine::Physics_Update);
}

Ref<SpineTransformConstraintData> SpineTransformConstraint::get_data() {
	SPINE_CHECK(get_spine_object(), nullptr)
	auto &data = get_spine_object()->getData();
	Ref<SpineTransformConstraintData> data_ref(memnew(SpineTransformConstraintData));
	data_ref->set_spine_object(*get_spine_controller()->get_skeleton_data_res(), &data);
	return data_ref;
}

Array SpineTransformConstraint::get_bones() {
	Array result;
	SPINE_CHECK(get_spine_object(), result)
	auto &bones = get_spine_object()->getBones();
	result.resize((int) bones.size());
	for (int i = 0; i < bones.size(); ++i) {
		auto bone = bones[i];
		Ref<SpineBone> bone_ref(memnew(SpineBone));
		bone_ref->set_spine_object(get_spine_controller(), bone);
		result[i] = bone_ref;
	}
	return result;
}

Ref<SpineBone> SpineTransformConstraint::get_source() {
	SPINE_CHECK(get_spine_object(), nullptr)
	auto source = get_spine_object()->getSource();
	if (!source) return nullptr;
	Ref<SpineBone> target_ref(memnew(SpineBone));
	target_ref->set_spine_object(get_spine_controller(), source);
	return target_ref;
}

void SpineTransformConstraint::set_source(Ref<SpineBone> v) {
	SPINE_CHECK(get_spine_object(), )
	if (v.is_valid() && v->get_spine_object()) {
		get_spine_object()->setSource(v->get_spine_object());
	}
}

Ref<SpineSlot> SpineTransformConstraint::get_source_slot() {
	SPINE_CHECK(get_spine_object(), nullptr)
	auto slot = get_spine_object()->getSourceSlot();
	if (!slot) return nullptr;
	Ref<SpineSlot> slot_ref(memnew(SpineSlot));
	slot_ref->set_spine_object(get_spine_controller(), slot);
	return slot_ref;
}

void SpineTransformConstraint::set_source_slot(Ref<SpineSlot> v) {
	SPINE_CHECK(get_spine_object(), )
	spine::Slot *slot = v.is_valid() ? v->get_spine_object() : nullptr;
	if (slot && !get_spine_object()->getData().getVertexSource()) {
		ERR_PRINT("The transform constraint data has no vertex source.");
		return;
	}
	if (!slot && !get_spine_object()->getSource()) {
		ERR_PRINT("A transform constraint without a source bone requires a source slot.");
		return;
	}
	get_spine_object()->setSourceSlot(slot);
}

Ref<SpineBone> SpineTransformConstraint::get_relative_source() {
	SPINE_CHECK(get_spine_object(), nullptr)
	auto bone = get_spine_object()->getRelativeSource();
	if (!bone) return nullptr;
	Ref<SpineBone> bone_ref(memnew(SpineBone));
	bone_ref->set_spine_object(get_spine_controller(), bone);
	return bone_ref;
}

void SpineTransformConstraint::set_relative_source(Ref<SpineBone> v) {
	SPINE_CHECK(get_spine_object(), )
	get_spine_object()->setRelativeSource(v.is_valid() ? v->get_spine_object() : nullptr);
}

Ref<SpineBone> SpineTransformConstraint::get_relative_target() {
	SPINE_CHECK(get_spine_object(), nullptr)
	auto bone = get_spine_object()->getRelativeTarget();
	if (!bone) return nullptr;
	Ref<SpineBone> bone_ref(memnew(SpineBone));
	bone_ref->set_spine_object(get_spine_controller(), bone);
	return bone_ref;
}

void SpineTransformConstraint::set_relative_target(Ref<SpineBone> v) {
	SPINE_CHECK(get_spine_object(), )
	get_spine_object()->setRelativeTarget(v.is_valid() ? v->get_spine_object() : nullptr);
}

Ref<SpineTransformConstraintPose> SpineTransformConstraint::get_pose() {
	SPINE_CHECK(get_spine_object(), nullptr)
	auto &pose = get_spine_object()->getPose();
	Ref<SpineTransformConstraintPose> pose_ref(memnew(SpineTransformConstraintPose));
	pose_ref->set_spine_object(get_spine_controller(), &pose);
	return pose_ref;
}

Ref<SpineTransformConstraintPose> SpineTransformConstraint::get_applied_pose() {
	SPINE_CHECK(get_spine_object(), nullptr)
	auto &pose = get_spine_object()->getAppliedPose();
	Ref<SpineTransformConstraintPose> pose_ref(memnew(SpineTransformConstraintPose));
	pose_ref->set_spine_object(get_spine_controller(), &pose);
	return pose_ref;
}

bool SpineTransformConstraint::is_active() {
	SPINE_CHECK(get_spine_object(), false)
	return get_spine_object()->isActive();
}

void SpineTransformConstraint::set_active(bool v) {
	SPINE_CHECK(get_spine_object(), )
	static_cast<spine::PosedActive *>(get_spine_object())->setActive(v);
}
