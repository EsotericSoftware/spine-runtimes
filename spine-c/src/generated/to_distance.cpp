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

#include "to_distance.h"
#include <spine/spine.h>

using namespace spine;

spine_to_distance spine_to_distance_create(void) {
	return (spine_to_distance) new (__FILE__, __LINE__) ToDistance();
}

void spine_to_distance_dispose(spine_to_distance self) {
	delete (ToDistance *) self;
}

spine_rtti spine_to_distance_get_rtti(spine_to_distance self) {
	ToDistance *_self = (ToDistance *) self;
	return (spine_rtti) &_self->getRTTI();
}

float spine_to_distance_mix(spine_to_distance self, spine_transform_constraint_pose pose) {
	ToDistance *_self = (ToDistance *) self;
	return _self->mix(*((TransformConstraintPose *) pose));
}

void spine_to_distance_apply(spine_to_distance self, spine_skeleton skeleton, spine_bone_pose bone, float value, float mix, bool local, bool relative,
							 bool additive) {
	ToDistance *_self = (ToDistance *) self;
	_self->apply(*((Skeleton *) skeleton), *((BonePose *) bone), value, mix, local, relative, additive);
}

spine_rtti spine_to_distance_rtti(void) {
	return (spine_rtti) &ToDistance::rtti;
}
