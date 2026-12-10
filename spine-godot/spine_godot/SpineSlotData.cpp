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

#include "SpineSlotData.h"
#include "SpineCommon.h"

void SpineSlotData::_bind_methods() {
	ClassDB::bind_method(D_METHOD("get_index"), &SpineSlotData::get_index);
	ClassDB::bind_method(D_METHOD("get_name"), &SpineSlotData::get_name);
	ClassDB::bind_method(D_METHOD("get_bone_data"), &SpineSlotData::get_bone_data);
	ClassDB::bind_method(D_METHOD("get_color"), &SpineSlotData::get_color);
	ClassDB::bind_method(D_METHOD("set_color", "v"), &SpineSlotData::set_color);
	ClassDB::bind_method(D_METHOD("get_dark_color"), &SpineSlotData::get_dark_color);
	ClassDB::bind_method(D_METHOD("set_dark_color", "v"), &SpineSlotData::set_dark_color);
	ClassDB::bind_method(D_METHOD("has_dark_color"), &SpineSlotData::has_dark_color);
	ClassDB::bind_method(D_METHOD("set_has_dark_color", "v"), &SpineSlotData::set_has_dark_color);
	ClassDB::bind_method(D_METHOD("get_attachment_name"), &SpineSlotData::get_attachment_name);
	ClassDB::bind_method(D_METHOD("set_attachment_name", "v"), &SpineSlotData::set_attachment_name);
	ClassDB::bind_method(D_METHOD("get_blend_mode"), &SpineSlotData::get_blend_mode);
	ClassDB::bind_method(D_METHOD("set_blend_mode", "v"), &SpineSlotData::set_blend_mode);
}

int SpineSlotData::get_index() {
	SPINE_CHECK(get_spine_object(), 0)
	return get_spine_object()->getIndex();
}

String SpineSlotData::get_name() {
	SPINE_CHECK(get_spine_object(), String(""))
	String name;
#if (VERSION_MAJOR >= 4 && VERSION_MINOR >= 5)
	name = String::utf8(get_spine_object()->getName().buffer());
#else
	name.parse_utf8(get_spine_object()->getName().buffer());
#endif
	return name;
}

Ref<SpineBoneData> SpineSlotData::get_bone_data() {
	SPINE_CHECK(get_spine_object(), nullptr)
	auto &bone_data = get_spine_object()->getBoneData();
	Ref<SpineBoneData> bone_data_ref(memnew(SpineBoneData));
	bone_data_ref->set_spine_object(get_spine_owner(), &bone_data);
	return bone_data_ref;
}

Color SpineSlotData::get_color() {
	SPINE_CHECK(get_spine_object(), Color(0, 0, 0, 0))
	auto &color = get_spine_object()->getSetupPose().getColor();
	return Color(color.r, color.g, color.b, color.a);
}

void SpineSlotData::set_color(Color v) {
	SPINE_CHECK(get_spine_object(), )
	auto &color = get_spine_object()->getSetupPose().getColor();
	color.set(v.r, v.g, v.b, v.a);
}

Color SpineSlotData::get_dark_color() {
	SPINE_CHECK(get_spine_object(), Color(0, 0, 0, 0))
	auto &color = get_spine_object()->getSetupPose().getDarkColor();
	return Color(color.r, color.g, color.b, color.a);
}

void SpineSlotData::set_dark_color(Color v) {
	SPINE_CHECK(get_spine_object(), )
	auto &color = get_spine_object()->getSetupPose().getDarkColor();
	color.set(v.r, v.g, v.b, v.a);
}

bool SpineSlotData::has_dark_color() {
	SPINE_CHECK(get_spine_object(), false)
	return get_spine_object()->getSetupPose().hasDarkColor();
}

void SpineSlotData::set_has_dark_color(bool v) {
	SPINE_CHECK(get_spine_object(), )
	get_spine_object()->getSetupPose().setHasDarkColor(v);
}

String SpineSlotData::get_attachment_name() {
	SPINE_CHECK(get_spine_object(), "")
	return get_spine_object()->getAttachmentName().buffer();
}
void SpineSlotData::set_attachment_name(const String &v) {
	SPINE_CHECK(get_spine_object(), )
	get_spine_object()->setAttachmentName(SPINE_STRING_TMP(v));
}

SpineConstant::BlendMode SpineSlotData::get_blend_mode() {
	SPINE_CHECK(get_spine_object(), SpineConstant::BlendMode_Normal)
	return (SpineConstant::BlendMode) get_spine_object()->getSetupPose().getBlendMode();
}

void SpineSlotData::set_blend_mode(SpineConstant::BlendMode v) {
	SPINE_CHECK(get_spine_object(), )
	if (v < SpineConstant::BlendMode_Normal || v > SpineConstant::BlendMode_Hidden) {
		ERR_PRINT("Invalid blend mode.");
		return;
	}
	get_spine_object()->getSetupPose().setBlendMode((spine::BlendMode) v);
}
