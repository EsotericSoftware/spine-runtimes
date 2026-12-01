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
#include "SpineSkeleton.h"
#include "SpineTransformConstraintData.h"
#include "SpineBone.h"
#include "SpineSlot.h"
#include <spine/TransformConstraint.h>

class SpineTransformConstraintPose;

class SpineTransformConstraint : public SpineControllerOwnedObject<spine::TransformConstraint> {
	GDCLASS(SpineTransformConstraint, SpineObjectWrapper)

protected:
	static void _bind_methods();

public:
	void update(Ref<SpineSkeleton> skeleton);

	Ref<SpineTransformConstraintData> get_data();

	Array get_bones();

	Ref<SpineBone> get_source();

	void set_source(Ref<SpineBone> v);

	Ref<SpineSlot> get_source_slot();

	void set_source_slot(Ref<SpineSlot> v);

	Ref<SpineBone> get_relative_source();

	void set_relative_source(Ref<SpineBone> v);

	Ref<SpineBone> get_relative_target();

	void set_relative_target(Ref<SpineBone> v);

	Ref<SpineTransformConstraintPose> get_pose();

	Ref<SpineTransformConstraintPose> get_applied_pose();

	bool is_active();

	void set_active(bool v);
};
