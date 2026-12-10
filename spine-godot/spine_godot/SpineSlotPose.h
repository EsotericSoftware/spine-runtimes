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
#include "SpineAttachment.h"
#include "SpineConstant.h"
#include <spine/SlotPose.h>

class SpineSprite;

class SpineSlotPose : public SpineControllerOwnedObject<spine::SlotPose> {
	GDCLASS(SpineSlotPose, SpineObjectWrapper)

protected:
	static void _bind_methods();

public:
	Color get_color();
	void set_color(Color v);

	Color get_dark_color();
	void set_dark_color(Color v);

	bool has_dark_color();
	void set_has_dark_color(bool v);

	Ref<SpineAttachment> get_attachment();
	void set_attachment(Ref<SpineAttachment> v);

	int get_sequence_index();
	void set_sequence_index(int v);

	Array get_deform();
	void set_deform(const Array &v);

	SpineConstant::BlendMode get_blend_mode();
	void set_blend_mode(SpineConstant::BlendMode v);

	SpineConstant::BlendMode get_blend_fallback();
	bool set_blend_fallback(SpineConstant::BlendMode v);

	bool get_blend_spill();
	void set_blend_spill(bool v);

	float get_blend_amount();
	void set_blend_amount(float v);
};