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

#ifndef SPINE_SPINE_TAPER_H
#define SPINE_SPINE_TAPER_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_taper spine_taper_create(void);
SPINE_C_API spine_taper spine_taper_create2(spine_taper other);

SPINE_C_API void spine_taper_dispose(spine_taper self);

SPINE_C_API float spine_taper_get_start_length(spine_taper self);
SPINE_C_API void spine_taper_set_start_length(spine_taper self, float startLength);
SPINE_C_API float spine_taper_get_end_length(spine_taper self);
SPINE_C_API void spine_taper_set_end_length(spine_taper self, float endLength);
/**
 * The width at the start, as a fraction of the stroke width from 0 to 1.
 */
SPINE_C_API float spine_taper_get_start_width(spine_taper self);
SPINE_C_API void spine_taper_set_start_width(spine_taper self, float startWidth);
/**
 * The width at the end, as a fraction of the stroke width from 0 to 1.
 */
SPINE_C_API float spine_taper_get_end_width(spine_taper self);
SPINE_C_API void spine_taper_set_end_width(spine_taper self, float endWidth);
/**
 * How the start narrows, from -1 to 1: -1 is pointy, 0 linear, and 1 round.
 */
SPINE_C_API float spine_taper_get_start_ease(spine_taper self);
SPINE_C_API void spine_taper_set_start_ease(spine_taper self, float startEase);
/**
 * How the end narrows, from -1 to 1: -1 is pointy, 0 linear, and 1 round.
 */
SPINE_C_API float spine_taper_get_end_ease(spine_taper self);
SPINE_C_API void spine_taper_set_end_ease(spine_taper self, float endEase);
/**
 * When true, the lengths are fractions of each contour's length from 0 to 1,
 * else stroke units.
 */
SPINE_C_API bool spine_taper_get_relative(spine_taper self);
SPINE_C_API void spine_taper_set_relative(spine_taper self, bool relative);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_TAPER_H */
