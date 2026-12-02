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

// COVERAGE: raster group clip sources.
#if defined(GL_ES) && __VERSION__ < 300
	#extension GL_OES_standard_derivatives : enable
	#ifndef GL_OES_standard_derivatives
		#define NO_DERIVATIVES
	#endif
#endif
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
		highp vec4 u_clipMap; // x: edge center, y: softness (0 no remap), z: background, w: 1 inverse + 2 luminance.
		highp vec4 u_textureMap;
		highp vec4 u_flags;
	};
#else
	uniform vec4 u_clipMap, u_flags;
#endif

uniform LOWP sampler2D u_texture;
varying LOWP vec4 v_light;
varying LOWP vec4 v_dark;
varying vec2 v_textureCoords;

#include "raster.inc"
#ifdef LINEAR_COLOR
	#include "linear.inc"
#endif

const vec3 LUMINANCE = vec3(0.2125, 0.7154, 0.0721); // CSS Masking.

// Softness is floored to c's change per pixel, except at 0 and 1 which stay exact.
float clipRemap (float c, float perPixel) {
	return clamp((c - u_clipMap.x) / max(u_clipMap.y, min(perPixel, 2.0 * min(c, 1.0 - c))) + 0.5, 0.0, 1.0);
}

// Output whose normal blending over the background (u_clipMap.z) and over the opposite extreme gives the remapped coverage:
// exact for one source, overlapping alpha sources never lower it (inverse: raise). Alpha clamps to 1 as the AA widths may differ.
vec4 remapSource (float value, float alpha) {
	bool inverse = mod(u_clipMap.w, 2.0) == 1.0;
	float none = inverse ? 1.0 : 0.0;
	vec2 c = (inverse ? alpha - value : value) + (1.0 - alpha) * vec2(none, 1.0 - none); // Over none, over the opposite.
	#ifdef NO_DERIVATIVES
		vec2 perPixel = vec2(0.0); // No AA floor, as canvases.
	#else
		vec2 dx = dFdx(c), dy = dFdy(c), perPixel = sqrt(dx * dx + dy * dy);
	#endif
	float over = clipRemap(c.x, perPixel.x), full = clipRemap(c.y, perPixel.y), background = u_clipMap.z;
	float range = clipRemap(1.0 - none, 0.0) - background, a = range != 0.0 ? min(1.0 - (full - over) / range, 1.0) : 0.0;
	return vec4(vec3(over - (1.0 - a) * background), a);
}

void main () {
	vec4 texel = texture2D(u_texture, v_textureCoords);
	if (u_clipMap.w < 2.0) { // Alpha.
		float alpha = texel.a * v_light.a;
		fragColor = u_clipMap.y > 0.0 ? remapSource(alpha, alpha) : vec4(alpha); // Inverse by the blend.
		return;
	}
	vec4 color = spineTint(texel, v_light, v_dark, u_flags.x);
	#ifdef LINEAR_COLOR
		color = spineSrgbPma(color);
	#endif
	float luminance = dot(color.rgb, LUMINANCE);
	if (u_clipMap.y > 0.0)
		fragColor = remapSource(luminance, color.a);
	else
		fragColor = vec4(vec3(u_clipMap.w == 3.0 ? color.a - luminance : luminance), color.a);
}
