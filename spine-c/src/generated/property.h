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

#ifndef SPINE_SPINE_PROPERTY_H
#define SPINE_SPINE_PROPERTY_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum spine_property {
	SPINE_PROPERTY_ROTATE = 0,
	SPINE_PROPERTY_X,
	SPINE_PROPERTY_Y,
	SPINE_PROPERTY_SCALE_X,
	SPINE_PROPERTY_SCALE_Y,
	SPINE_PROPERTY_SHEAR_X,
	SPINE_PROPERTY_SHEAR_Y,
	SPINE_PROPERTY_INHERIT,
	SPINE_PROPERTY_RGB,
	SPINE_PROPERTY_ALPHA,
	SPINE_PROPERTY_RGB2,
	SPINE_PROPERTY_ATTACHMENT,
	SPINE_PROPERTY_DEFORM,
	SPINE_PROPERTY_EVENT,
	SPINE_PROPERTY_DRAW_ORDER,
	SPINE_PROPERTY_IK_CONSTRAINT,
	SPINE_PROPERTY_TRANSFORM_CONSTRAINT,
	SPINE_PROPERTY_PATH_CONSTRAINT_POSITION,
	SPINE_PROPERTY_PATH_CONSTRAINT_SPACING,
	SPINE_PROPERTY_PATH_CONSTRAINT_MIX,
	SPINE_PROPERTY_PHYSICS_CONSTRAINT_INERTIA,
	SPINE_PROPERTY_PHYSICS_CONSTRAINT_STRENGTH,
	SPINE_PROPERTY_PHYSICS_CONSTRAINT_DAMPING,
	SPINE_PROPERTY_PHYSICS_CONSTRAINT_MASS,
	SPINE_PROPERTY_PHYSICS_CONSTRAINT_WIND,
	SPINE_PROPERTY_PHYSICS_CONSTRAINT_GRAVITY,
	SPINE_PROPERTY_PHYSICS_CONSTRAINT_MIX,
	SPINE_PROPERTY_PHYSICS_CONSTRAINT_RESET,
	SPINE_PROPERTY_SEQUENCE,
	SPINE_PROPERTY_SLIDER_TIME,
	SPINE_PROPERTY_SLIDER_MIX,
	SPINE_PROPERTY_DRAW_ORDER_FOLDER
} spine_property;

#ifdef __cplusplus
}
#endif

#endif /* SPINE_SPINE_PROPERTY_H */
