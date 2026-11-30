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

#include "SpineCommon.h"
#include "SpineBoneData.h"
#include "SpineBonePose.h"
#include "SpineConstant.h"
#ifdef SPINE_GODOT_EXTENSION
#include <godot_cpp/classes/node2d.hpp>
#else
#include "scene/2d/node_2d.h"
#endif
#include <spine/Bone.h>

class SpineSkeleton;

class SpineBone : public SpineControllerOwnedObject<spine::Bone> {
	GDCLASS(SpineBone, SpineObjectWrapper)

protected:
	static void _bind_methods();

public:
	Vector2 world_to_local(Vector2 world_position);

	Vector2 world_to_parent(Vector2 world_position);

	Vector2 local_to_world(Vector2 local_position);

	Vector2 parent_to_world(Vector2 local_position);

	float world_to_local_rotation(float world_rotation);

	float local_to_world_rotation(float local_rotation);

	void rotate_world(float degrees);

	Ref<SpineBoneData> get_data();

	Ref<SpineBone> get_parent();

	Array get_children();

	Ref<SpineBonePose> get_pose();

	Ref<SpineBonePose> get_applied_pose();

	bool is_active();

	void set_active(bool v);

	void update(Ref<SpineSkeleton> skeleton, SpineConstant::Physics physics);

	// External feature functions
	void apply_world_transform_2d(const Variant &o);

	Transform2D get_transform();

	void set_transform(Transform2D transform);
};
