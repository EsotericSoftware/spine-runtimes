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

#include "SpineEventData.h"
#include "SpineCommon.h"

void SpineEventData::_bind_methods() {
	ClassDB::bind_method(D_METHOD("get_event_name"), &SpineEventData::get_event_name);
	ClassDB::bind_method(D_METHOD("get_int_value"), &SpineEventData::get_int_value);
	ClassDB::bind_method(D_METHOD("set_int_value", "v"), &SpineEventData::set_int_value);
	ClassDB::bind_method(D_METHOD("get_float_value"), &SpineEventData::get_float_value);
	ClassDB::bind_method(D_METHOD("set_float_value", "v"), &SpineEventData::set_float_value);
	ClassDB::bind_method(D_METHOD("get_string_value"), &SpineEventData::get_string_value);
	ClassDB::bind_method(D_METHOD("set_string_value", "v"), &SpineEventData::set_string_value);
	ClassDB::bind_method(D_METHOD("get_audio_path"), &SpineEventData::get_audio_path);
	ClassDB::bind_method(D_METHOD("set_audio_path", "v"), &SpineEventData::set_audio_path);
	ClassDB::bind_method(D_METHOD("get_volume"), &SpineEventData::get_volume);
	ClassDB::bind_method(D_METHOD("set_volume", "v"), &SpineEventData::set_volume);
	ClassDB::bind_method(D_METHOD("get_balance"), &SpineEventData::get_balance);
	ClassDB::bind_method(D_METHOD("set_balance", "v"), &SpineEventData::set_balance);
}

String SpineEventData::get_event_name() {
	SPINE_CHECK(get_spine_object(), "")
	String name;
#if (VERSION_MAJOR >= 4 && VERSION_MINOR >= 5)
	name = String::utf8(get_spine_object()->getName().buffer());
#else
	name.parse_utf8(get_spine_object()->getName().buffer());
#endif
	return name;
}

int SpineEventData::get_int_value() {
	SPINE_CHECK(get_spine_object(), 0)
	return get_spine_object()->getSetupPose().getInt();
}

void SpineEventData::set_int_value(int v) {
	SPINE_CHECK(get_spine_object(), )
	get_spine_object()->getSetupPose().setInt(v);
}

float SpineEventData::get_float_value() {
	SPINE_CHECK(get_spine_object(), 0)
	return get_spine_object()->getSetupPose().getFloat();
}

void SpineEventData::set_float_value(float v) {
	SPINE_CHECK(get_spine_object(), )
	get_spine_object()->getSetupPose().setFloat(v);
}

String SpineEventData::get_string_value() {
	SPINE_CHECK(get_spine_object(), "")
	return get_spine_object()->getSetupPose().getString().buffer();
}

void SpineEventData::set_string_value(const String &v) {
	SPINE_CHECK(get_spine_object(), )
	get_spine_object()->getSetupPose().setString(spine::String(v.utf8().ptr()));
}

String SpineEventData::get_audio_path() {
	SPINE_CHECK(get_spine_object(), "")
	return get_spine_object()->getAudioPath().buffer();
}

void SpineEventData::set_audio_path(const String &v) {
	SPINE_CHECK(get_spine_object(), )
	get_spine_object()->setAudioPath(spine::String(v.utf8().ptr()));
}

float SpineEventData::get_volume() {
	SPINE_CHECK(get_spine_object(), 0)
	return get_spine_object()->getSetupPose().getVolume();
}

void SpineEventData::set_volume(float v) {
	SPINE_CHECK(get_spine_object(), )
	get_spine_object()->getSetupPose().setVolume(v);
}

float SpineEventData::get_balance() {
	SPINE_CHECK(get_spine_object(), 0)
	return get_spine_object()->getSetupPose().getBalance();
}

void SpineEventData::set_balance(float v) {
	SPINE_CHECK(get_spine_object(), )
	get_spine_object()->getSetupPose().setBalance(v);
}
