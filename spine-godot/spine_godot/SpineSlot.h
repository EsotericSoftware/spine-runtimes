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
#include "SpineSlotData.h"
#include "SpineAttachment.h"
#include "SpineBone.h"
#include "SpineSlotPose.h"
#include <spine/Slot.h>

class SpineSkeleton;
class SpineSprite;

/// The blend mode to draw a slot's attachment with, without combined groups, or BlendMode_Hidden to not draw it, like
/// spine::SkeletonRenderer: a hidden slot (spine::Slot::isHidden()) isn't drawn, a special mode uses its fallback, and additive
/// with a blend amount that rounds to 0 of 255 draws as normal.
inline spine::BlendMode spine_draw_blend_mode(spine::Slot &slot) {
	if (slot.isHidden()) return spine::BlendMode_Hidden;
	spine::SlotPose &pose = slot.getAppliedPose();
	spine::BlendMode blend_mode = pose.getBlendMode();
	if (spine::BlendMode_isSpecial(blend_mode)) return pose.getBlendFallback();
	if (blend_mode == spine::BlendMode_Additive && !(pose.getBlendAmount() * 255 + 0.5f >= 1)) return spine::BlendMode_Normal;
	return blend_mode;
}

class SpineSlot : public SpineControllerOwnedObject<spine::Slot> {
	GDCLASS(SpineSlot, SpineObjectWrapper)

private:
	Ref<SpineBone> _bone;
	Ref<SpineSlotData> _data;

protected:
	static void _bind_methods();

public:
	void set_to_setup_pose();

	Ref<SpineSlotData> get_data();

	Ref<SpineBone> get_bone();

	Ref<SpineSlotPose> get_pose();

	Ref<SpineSlotPose> get_applied_pose();

	bool is_hidden();
};
