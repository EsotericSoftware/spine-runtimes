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

#include "blend_pose.h"
#include <spine/spine.h>

using namespace spine;

void spine_blend_pose_dispose(spine_blend_pose self) {
	delete (BlendPose *) self;
}

spine_blend_mode spine_blend_pose_get_blend_mode(spine_blend_pose self) {
	BlendPose *_self = (BlendPose *) self;
	return (spine_blend_mode) _self->getBlendMode();
}

void spine_blend_pose_set_blend_mode(spine_blend_pose self, spine_blend_mode blendMode) {
	BlendPose *_self = (BlendPose *) self;
	_self->setBlendMode((BlendMode) blendMode);
}

spine_blend_mode spine_blend_pose_get_blend_fallback(spine_blend_pose self) {
	BlendPose *_self = (BlendPose *) self;
	return (spine_blend_mode) _self->getBlendFallback();
}

bool spine_blend_pose_set_blend_fallback(spine_blend_pose self, spine_blend_mode blendFallback) {
	BlendPose *_self = (BlendPose *) self;
	return _self->setBlendFallback((BlendMode) blendFallback);
}

bool spine_blend_pose_get_blend_spill(spine_blend_pose self) {
	BlendPose *_self = (BlendPose *) self;
	return _self->getBlendSpill();
}

void spine_blend_pose_set_blend_spill(spine_blend_pose self, bool blendSpill) {
	BlendPose *_self = (BlendPose *) self;
	_self->setBlendSpill(blendSpill);
}

float spine_blend_pose_get_blend_amount(spine_blend_pose self) {
	BlendPose *_self = (BlendPose *) self;
	return _self->getBlendAmount();
}

void spine_blend_pose_set_blend_amount(spine_blend_pose self, float blendAmount) {
	BlendPose *_self = (BlendPose *) self;
	_self->setBlendAmount(blendAmount);
}
