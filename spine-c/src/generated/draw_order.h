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

#ifndef SPINE_SPINE_DRAW_ORDER_H
#define SPINE_SPINE_DRAW_ORDER_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_draw_order spine_draw_order_create(spine_array_slot setupPose);

SPINE_C_API void spine_draw_order_dispose(spine_draw_order self);

/**
 * Sets the unconstrained draw order to the setup pose order.
 */
SPINE_C_API void spine_draw_order_setup_pose(spine_draw_order self);
/**
 * The unconstrained draw order, set by animations and application code.
 */
SPINE_C_API spine_array_slot spine_draw_order_get_pose(spine_draw_order self);
/**
 * The constrained draw order for rendering. If no constraints modify the draw
 * order, this is the same as getPose(). Otherwise it is a copy of getPose()
 * modified by constraints.
 */
SPINE_C_API spine_array_slot spine_draw_order_get_applied_pose(spine_draw_order self);
/**
 * Sets the applied pose to the unconstrained pose.
 */
SPINE_C_API void spine_draw_order_unconstrained(spine_draw_order self);
/**
 * Returns the constrained draw order for a constraint to modify. The first time
 * this is called after Skeleton::updateWorldTransform(Physics), the constrained
 * draw order becomes the applied pose.
 *
 * @param copy True to copy the unconstrained draw order to the constrained draw order, false when all entries will be replaced.
 */
SPINE_C_API spine_array_slot spine_draw_order_constrain(spine_draw_order self, bool copy);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_DRAW_ORDER_H */
