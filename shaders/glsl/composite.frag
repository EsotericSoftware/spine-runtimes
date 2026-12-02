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

// COMPOSITE: tinted scope buffer or parent clip page times clip coverage, u_clip white when unclipped. SHADE needs WINDOW and
// SHADE in raster.vert.
// COMPOSITE_SCREEN: with SCREEN, sampled in window space for projective views. Needs WINDOW in raster.vert.
#ifdef GL_ES
	#ifdef DEBUG_FORCE_HIGHP
		#define LOWP highp
	#else
		#define LOWP lowp
	#endif
	#ifdef GL_FRAGMENT_PRECISION_HIGH
		precision highp float;
	#else
		precision mediump float;
	#endif
#else
	#define LOWP
#endif
#if __VERSION__ >= 130
	#define varying in
	#define texture2D texture
	out vec4 fragColor;
#else
	#define fragColor gl_FragColor
#endif

#ifdef UBO
	layout(std140) uniform Uniforms {
		highp mat4 u_projection;
		highp vec4 u_viewport;
		highp vec4 u_clipMap;
		highp vec4 u_textureMap;
		highp vec4 u_flags;
	};
#else
	uniform vec4 u_viewport, u_clipMap, u_textureMap, u_flags;
#endif

uniform LOWP sampler2D u_texture;
uniform LOWP sampler2D u_clip;
#ifdef BACKDROP
	uniform LOWP sampler2D u_paint; // The target's content under the layer.
#endif
varying LOWP vec4 v_light;
varying LOWP vec4 v_dark;
#ifndef SCREEN
	varying vec2 v_textureCoords;
#endif
#if defined(SCREEN) || defined(SHADE)
	varying vec3 v_position;
#endif
#ifdef SHADE
	varying vec2 v_world;
#endif

#include "raster.inc"
#ifdef LINEAR_COLOR
	#include "linear.inc"
	#define SPINE_TO_SRGB spineSrgb
	#define SPINE_TO_LINEAR spineLinear
#endif
#ifdef BACKDROP
	#include "blend.inc"
#endif

#ifdef SHADE
	vec4 shade (vec4 color, vec2 world, vec2 target); // As in vector.frag.
#endif

void main () {
	#if defined(SCREEN) || defined(SHADE)
		vec2 window = spineWindow(v_position, u_viewport);
	#endif
	#ifdef SCREEN
		vec2 coords = window * u_textureMap.xy + u_textureMap.zw, clipCoords = window * u_clipMap.xy + u_clipMap.zw;
	#else
		vec2 coords = v_textureCoords, clipCoords = coords * u_clipMap.xy + u_clipMap.zw;
	#endif
	fragColor = spineTint(texture2D(u_texture, coords), v_light, v_dark, u_flags.x);
	fragColor *= texture2D(u_clip, clipCoords).r;
	#ifdef SHADE
		fragColor = shade(fragColor, v_world, window);
	#endif
	#ifdef PREBLEND
		#ifdef LINEAR_COLOR
			if (u_flags.y == SPINE_PREBLEND_MULTIPLY2) fragColor = spineSrgbPma(fragColor);
		#endif
		fragColor = spinePreblend(fragColor, u_flags.y);
	#endif
	#ifdef BACKDROP
		fragColor = spineBlend(fragColor, texture2D(u_paint, coords), u_flags.y, u_flags.z);
	#endif
}
