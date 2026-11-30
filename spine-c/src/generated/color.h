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

#ifndef SPINE_SPINE_COLOR_H
#define SPINE_SPINE_COLOR_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_color spine_color_create(void);
SPINE_C_API spine_color spine_color_create2(float r, float g, float b, float a);

SPINE_C_API void spine_color_dispose(spine_color self);

SPINE_C_API spine_color spine_color_set_1(spine_color self, float _r, float _g, float _b, float _a);
SPINE_C_API spine_color spine_color_set_2(spine_color self, float _r, float _g, float _b);
SPINE_C_API spine_color spine_color_set_3(spine_color self, spine_color other);
SPINE_C_API spine_color spine_color_add_1(spine_color self, float _r, float _g, float _b, float _a);
SPINE_C_API spine_color spine_color_add_2(spine_color self, float _r, float _g, float _b);
SPINE_C_API spine_color spine_color_add_3(spine_color self, spine_color other);
SPINE_C_API spine_color spine_color_clamp(spine_color self);
SPINE_C_API float spine_color_parse_hex(/*@null*/ const char *value, size_t index);
/**
 * Convert packed RGBA8888 integer to Color
 */
SPINE_C_API void spine_color_rgba8888_to_color(spine_color color, int value);
/**
 * Convert packed RGB888 integer to Color (no alpha)
 */
SPINE_C_API void spine_color_rgb888_to_color(spine_color color, int value);
SPINE_C_API float spine_color_get_r(spine_color self);
SPINE_C_API void spine_color_set_r(spine_color self, float value);
SPINE_C_API float spine_color_get_g(spine_color self);
SPINE_C_API void spine_color_set_g(spine_color self, float value);
SPINE_C_API float spine_color_get_b(spine_color self);
SPINE_C_API void spine_color_set_b(spine_color self, float value);
SPINE_C_API float spine_color_get_a(spine_color self);
SPINE_C_API void spine_color_set_a(spine_color self, float value);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_COLOR_H */
