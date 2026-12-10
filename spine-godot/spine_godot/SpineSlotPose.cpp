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

#include "SpineSlotPose.h"
#include "SpineCommon.h"
#include "SpineController.h"
#include "SpineSprite.h"

void SpineSlotPose::_bind_methods() {
	ClassDB::bind_method(D_METHOD("get_color"), &SpineSlotPose::get_color);
	ClassDB::bind_method(D_METHOD("set_color", "v"), &SpineSlotPose::set_color);
	ClassDB::bind_method(D_METHOD("get_dark_color"), &SpineSlotPose::get_dark_color);
	ClassDB::bind_method(D_METHOD("set_dark_color", "v"), &SpineSlotPose::set_dark_color);
	ClassDB::bind_method(D_METHOD("has_dark_color"), &SpineSlotPose::has_dark_color);
	ClassDB::bind_method(D_METHOD("set_has_dark_color", "v"), &SpineSlotPose::set_has_dark_color);
	ClassDB::bind_method(D_METHOD("get_attachment"), &SpineSlotPose::get_attachment);
	ClassDB::bind_method(D_METHOD("set_attachment", "v"), &SpineSlotPose::set_attachment);
	ClassDB::bind_method(D_METHOD("get_sequence_index"), &SpineSlotPose::get_sequence_index);
	ClassDB::bind_method(D_METHOD("set_sequence_index", "v"), &SpineSlotPose::set_sequence_index);
	ClassDB::bind_method(D_METHOD("get_deform"), &SpineSlotPose::get_deform);
	ClassDB::bind_method(D_METHOD("set_deform", "v"), &SpineSlotPose::set_deform);
	ClassDB::bind_method(D_METHOD("get_blend_mode"), &SpineSlotPose::get_blend_mode);
	ClassDB::bind_method(D_METHOD("set_blend_mode", "v"), &SpineSlotPose::set_blend_mode);
	ClassDB::bind_method(D_METHOD("get_blend_fallback"), &SpineSlotPose::get_blend_fallback);
	ClassDB::bind_method(D_METHOD("set_blend_fallback", "v"), &SpineSlotPose::set_blend_fallback);
	ClassDB::bind_method(D_METHOD("get_blend_spill"), &SpineSlotPose::get_blend_spill);
	ClassDB::bind_method(D_METHOD("set_blend_spill", "v"), &SpineSlotPose::set_blend_spill);
	ClassDB::bind_method(D_METHOD("get_blend_amount"), &SpineSlotPose::get_blend_amount);
	ClassDB::bind_method(D_METHOD("set_blend_amount", "v"), &SpineSlotPose::set_blend_amount);
}

SpineConstant::BlendMode SpineSlotPose::get_blend_mode() {
	SPINE_CHECK(get_spine_object(), SpineConstant::BlendMode_Normal)
	return (SpineConstant::BlendMode) get_spine_object()->getBlendMode();
}

void SpineSlotPose::set_blend_mode(SpineConstant::BlendMode v) {
	SPINE_CHECK(get_spine_object(), )
	if (v < SpineConstant::BlendMode_Normal || v > SpineConstant::BlendMode_Hidden) {
		ERR_PRINT("Invalid blend mode.");
		return;
	}
	get_spine_object()->setBlendMode((spine::BlendMode) v);
}

SpineConstant::BlendMode SpineSlotPose::get_blend_fallback() {
	SPINE_CHECK(get_spine_object(), SpineConstant::BlendMode_Normal)
	return (SpineConstant::BlendMode) get_spine_object()->getBlendFallback();
}

bool SpineSlotPose::set_blend_fallback(SpineConstant::BlendMode v) {
	SPINE_CHECK(get_spine_object(), false)
	if (v < SpineConstant::BlendMode_Normal || v > SpineConstant::BlendMode_Hidden || !get_spine_object()->setBlendFallback((spine::BlendMode) v)) {
		ERR_PRINT("The blend fallback must be a simple blend mode or BlendMode_Hidden.");
		return false;
	}
	return true;
}

bool SpineSlotPose::get_blend_spill() {
	SPINE_CHECK(get_spine_object(), false)
	return get_spine_object()->getBlendSpill();
}

void SpineSlotPose::set_blend_spill(bool v) {
	SPINE_CHECK(get_spine_object(), )
	get_spine_object()->setBlendSpill(v);
}

float SpineSlotPose::get_blend_amount() {
	SPINE_CHECK(get_spine_object(), 1)
	return get_spine_object()->getBlendAmount();
}

void SpineSlotPose::set_blend_amount(float v) {
	SPINE_CHECK(get_spine_object(), )
	get_spine_object()->setBlendAmount(v);
}

Color SpineSlotPose::get_color() {
	SPINE_CHECK(get_spine_object(), Color(0, 0, 0, 0))
	auto &color = get_spine_object()->getColor();
	return Color(color.r, color.g, color.b, color.a);
}

void SpineSlotPose::set_color(Color v) {
	SPINE_CHECK(get_spine_object(), )
	auto &color = get_spine_object()->getColor();
	color.set(v.r, v.g, v.b, v.a);
}

Color SpineSlotPose::get_dark_color() {
	SPINE_CHECK(get_spine_object(), Color(0, 0, 0, 0))
	auto &color = get_spine_object()->getDarkColor();
	return Color(color.r, color.g, color.b, color.a);
}

void SpineSlotPose::set_dark_color(Color v) {
	SPINE_CHECK(get_spine_object(), )
	auto &color = get_spine_object()->getDarkColor();
	color.set(v.r, v.g, v.b, v.a);
}

bool SpineSlotPose::has_dark_color() {
	SPINE_CHECK(get_spine_object(), false)
	return get_spine_object()->hasDarkColor();
}

void SpineSlotPose::set_has_dark_color(bool v) {
	SPINE_CHECK(get_spine_object(), )
	get_spine_object()->setHasDarkColor(v);
}

Ref<SpineAttachment> SpineSlotPose::get_attachment() {
	SPINE_CHECK(get_spine_object(), nullptr)
	auto attachment = get_spine_object()->getAttachment();
	if (!attachment) return nullptr;
	Ref<SpineAttachment> attachment_ref(memnew(SpineAttachment));
	attachment_ref->set_spine_object(*get_spine_controller()->get_skeleton_data_res(), attachment);
	return attachment_ref;
}

void SpineSlotPose::set_attachment(Ref<SpineAttachment> v) {
	SPINE_CHECK(get_spine_object(), )
	get_spine_object()->setAttachment(v.is_valid() && v->get_spine_object() ? v->get_spine_object() : nullptr);
}

int SpineSlotPose::get_sequence_index() {
	SPINE_CHECK(get_spine_object(), -1)
	return get_spine_object()->getSequenceIndex();
}

void SpineSlotPose::set_sequence_index(int v) {
	SPINE_CHECK(get_spine_object(), )
	get_spine_object()->setSequenceIndex(v);
}

Array SpineSlotPose::get_deform() {
	Array result;
	SPINE_CHECK(get_spine_object(), result)
	auto &deform = get_spine_object()->getDeform();
	result.resize((int) deform.size());
	for (int i = 0; i < (int) deform.size(); ++i) {
		result[i] = deform[i];
	}
	return result;
}

void SpineSlotPose::set_deform(const Array &v) {
	SPINE_CHECK(get_spine_object(), )
	auto &deform = get_spine_object()->getDeform();
	deform.setSize(v.size(), 0);
	for (int i = 0; i < v.size(); ++i) {
		deform[i] = v[i];
	}
}