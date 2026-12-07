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

#ifndef SPINE_SPINE_FEATHER_H
#define SPINE_SPINE_FEATHER_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_feather spine_feather_create(void);
SPINE_C_API spine_feather spine_feather_create2(spine_feather other);

SPINE_C_API void spine_feather_dispose(spine_feather self);

/**
 * Blur radius in shape coordinates, or world coordinates for a style that isn't
 * Style::getLocal().
 */
SPINE_C_API float spine_feather_get_strength(spine_feather self);
SPINE_C_API void spine_feather_set_strength(spine_feather self, float strength);
/**
 * True if the inverse blur is clipped by the contour.
 */
SPINE_C_API bool spine_feather_get_inner(spine_feather self);
SPINE_C_API void spine_feather_set_inner(spine_feather self, bool inner);
/**
 * The offset in the ShapeAttachment world vertices of the origin anchor point,
 * followed by the tip.
 */
SPINE_C_API int spine_feather_get_anchor(spine_feather self);
SPINE_C_API void spine_feather_set_anchor(spine_feather self, int anchor);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_FEATHER_H */
