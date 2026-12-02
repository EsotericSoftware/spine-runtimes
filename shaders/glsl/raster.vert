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

#if __VERSION__ >= 130
	#define attribute in
	#define varying out
#endif

attribute vec4 a_position;
attribute vec4 a_light;
attribute vec4 a_dark;
attribute vec2 a_textureCoords;

#ifdef UBO
	layout(std140) uniform Uniforms {
		highp mat4 u_projection;
		highp vec4 u_viewport;
		highp vec4 u_clipMap;
		highp vec4 u_textureMap;
		highp vec4 u_flags;
	};
#else
	uniform mat4 u_projection;
#endif

varying vec4 v_light;
varying vec4 v_dark;
varying vec2 v_textureCoords;
#ifdef WINDOW
	varying vec3 v_position;
#endif
#ifdef SHADE
	varying vec2 v_world;
#endif

#ifdef LINEAR_COLOR
	#include "linear.inc"
#endif

void main () {
	v_light = a_light;
	#ifdef ALPHA_254
		v_light.a = v_light.a * (255.0 / 254.0); // libgdx packs alpha to at most 254.
	#endif
	v_dark = a_dark;
	#ifdef LINEAR_COLOR
		v_dark.rgb = spineLinearPma(v_dark.rgb, v_light.a);
		v_light.rgb = spineLinearPma(v_light.rgb, v_light.a);
		// Dark alpha is how additive the draw is.
		#ifdef ALPHA_254
			v_light.a *= 1.0 - v_dark.a * (255.0 / 254.0);
		#else
			v_light.a *= 1.0 - v_dark.a;
		#endif
	#endif
	v_textureCoords = a_textureCoords;
	gl_Position = u_projection * a_position;
	#ifdef WINDOW
		v_position = gl_Position.xyw;
	#endif
	#ifdef SHADE
		v_world = a_position.xy;
	#endif
}
