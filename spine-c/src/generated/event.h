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

#ifndef SPINE_SPINE_EVENT_H
#define SPINE_SPINE_EVENT_H

#include "../base.h"
#include "types.h"
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif

SPINE_C_API spine_event spine_event_create(float time, spine_event_data data);

SPINE_C_API void spine_event_dispose(spine_event self);

/**
 * The event's setup pose data.
 */
SPINE_C_API spine_event_data spine_event_get_data(spine_event self);
/**
 * The animation time this event was keyed, or -1 for the setup pose.
 */
SPINE_C_API float spine_event_get_time(spine_event self);
/**
 * The integer payload for this event.
 */
SPINE_C_API int spine_event_get_int(spine_event self);
SPINE_C_API void spine_event_set_int(spine_event self, int inValue);
/**
 * The float payload for this event.
 */
SPINE_C_API float spine_event_get_float(spine_event self);
SPINE_C_API void spine_event_set_float(spine_event self, float inValue);
/**
 * The string payload for this event.
 */
SPINE_C_API const char *spine_event_get_string(spine_event self);
SPINE_C_API void spine_event_set_string(spine_event self, const char *inValue);
/**
 * If an audio path is set, the volume for the audio.
 */
SPINE_C_API float spine_event_get_volume(spine_event self);
SPINE_C_API void spine_event_set_volume(spine_event self, float inValue);
/**
 * If an audio path is set, the left/right balance for the audio.
 */
SPINE_C_API float spine_event_get_balance(spine_event self);
SPINE_C_API void spine_event_set_balance(spine_event self, float inValue);

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_EVENT_H */
