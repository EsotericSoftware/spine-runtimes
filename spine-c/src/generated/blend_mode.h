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

#ifndef SPINE_SPINE_BLEND_MODE_H
#define SPINE_SPINE_BLEND_MODE_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum spine_blend_mode {
	SPINE_BLEND_MODE_NORMAL = 0,
	SPINE_BLEND_MODE_ADDITIVE,
	SPINE_BLEND_MODE_MULTIPLY,
	SPINE_BLEND_MODE_MULTIPLY2,
	SPINE_BLEND_MODE_SCREEN,
	SPINE_BLEND_MODE_DARKEN,
	SPINE_BLEND_MODE_LIGHTEN,
	SPINE_BLEND_MODE_SUBTRACT,
	SPINE_BLEND_MODE_EXCLUSION,
	SPINE_BLEND_MODE_LINEAR_BURN,
	SPINE_BLEND_MODE_DARKER_COLOR,
	SPINE_BLEND_MODE_COLOR_BURN,
	SPINE_BLEND_MODE_LIGHTER_COLOR,
	SPINE_BLEND_MODE_COLOR_DODGE,
	SPINE_BLEND_MODE_OVERLAY,
	SPINE_BLEND_MODE_SOFT_LIGHT,
	SPINE_BLEND_MODE_HARD_LIGHT,
	SPINE_BLEND_MODE_VIVID_LIGHT,
	SPINE_BLEND_MODE_LINEAR_LIGHT,
	SPINE_BLEND_MODE_PIN_LIGHT,
	SPINE_BLEND_MODE_HARD_MIX,
	SPINE_BLEND_MODE_DIFFERENCE,
	SPINE_BLEND_MODE_DIVIDE,
	SPINE_BLEND_MODE_HUE,
	SPINE_BLEND_MODE_SATURATION,
	SPINE_BLEND_MODE_COLOR,
	SPINE_BLEND_MODE_LUMINOSITY,
	SPINE_BLEND_MODE_HIDDEN
} spine_blend_mode;

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_BLEND_MODE_H */
