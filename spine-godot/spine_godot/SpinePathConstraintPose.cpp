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

#include "SpinePathConstraintPose.h"
#include "SpineCommon.h"

void SpinePathConstraintPose::_bind_methods() {
	ClassDB::bind_method(D_METHOD("get_position"), &SpinePathConstraintPose::get_position);
	ClassDB::bind_method(D_METHOD("set_position", "value"), &SpinePathConstraintPose::set_position);
	ClassDB::bind_method(D_METHOD("get_spacing"), &SpinePathConstraintPose::get_spacing);
	ClassDB::bind_method(D_METHOD("set_spacing", "value"), &SpinePathConstraintPose::set_spacing);
	ClassDB::bind_method(D_METHOD("get_mix_rotate"), &SpinePathConstraintPose::get_mix_rotate);
	ClassDB::bind_method(D_METHOD("set_mix_rotate", "value"), &SpinePathConstraintPose::set_mix_rotate);
	ClassDB::bind_method(D_METHOD("get_mix_x"), &SpinePathConstraintPose::get_mix_x);
	ClassDB::bind_method(D_METHOD("set_mix_x", "value"), &SpinePathConstraintPose::set_mix_x);
	ClassDB::bind_method(D_METHOD("get_mix_y"), &SpinePathConstraintPose::get_mix_y);
	ClassDB::bind_method(D_METHOD("set_mix_y", "value"), &SpinePathConstraintPose::set_mix_y);
}

float SpinePathConstraintPose::get_position() {
	SPINE_CHECK(get_spine_object(), 0)
	return get_spine_object()->getPosition();
}

void SpinePathConstraintPose::set_position(float value) {
	SPINE_CHECK(get_spine_object(), )
	get_spine_object()->setPosition(value);
}

float SpinePathConstraintPose::get_spacing() {
	SPINE_CHECK(get_spine_object(), 0)
	return get_spine_object()->getSpacing();
}

void SpinePathConstraintPose::set_spacing(float value) {
	SPINE_CHECK(get_spine_object(), )
	get_spine_object()->setSpacing(value);
}

float SpinePathConstraintPose::get_mix_rotate() {
	SPINE_CHECK(get_spine_object(), 0)
	return get_spine_object()->getMixRotate();
}

void SpinePathConstraintPose::set_mix_rotate(float value) {
	SPINE_CHECK(get_spine_object(), )
	get_spine_object()->setMixRotate(value);
}

float SpinePathConstraintPose::get_mix_x() {
	SPINE_CHECK(get_spine_object(), 0)
	return get_spine_object()->getMixX();
}

void SpinePathConstraintPose::set_mix_x(float value) {
	SPINE_CHECK(get_spine_object(), )
	get_spine_object()->setMixX(value);
}

float SpinePathConstraintPose::get_mix_y() {
	SPINE_CHECK(get_spine_object(), 0)
	return get_spine_object()->getMixY();
}

void SpinePathConstraintPose::set_mix_y(float value) {
	SPINE_CHECK(get_spine_object(), )
	get_spine_object()->setMixY(value);
}