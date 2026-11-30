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

#pragma once

#include "SpineConstraintData.h"
#include "SpineBoneData.h"
#include "SpineConstant.h"
#include <spine/PhysicsConstraintData.h>

class SpinePhysicsConstraintPose;

class SpinePhysicsConstraintData : public SpineConstraintData {
	GDCLASS(SpinePhysicsConstraintData, SpineConstraintData)

	spine::PhysicsConstraintData *get_spine_constraint_data() {
		return (spine::PhysicsConstraintData *) SpineConstraintData::get_spine_object();
	}

protected:
	static void _bind_methods();

public:
	Ref<SpineBoneData> get_bone();

	float get_x();

	float get_y();

	float get_rotate();

	float get_scale_x();

	float get_shear_x();

	float get_limit();

	float get_step();

	SpineConstant::ScaleYMode get_scale_y_mode();
	void set_scale_y_mode(SpineConstant::ScaleYMode v);

	bool is_inertia_global();

	bool is_strength_global();

	bool is_damping_global();

	bool is_mass_global();

	bool is_wind_global();

	bool is_gravity_global();

	bool is_mix_global();

	Ref<SpinePhysicsConstraintPose> get_setup_pose();
};
