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

/** The renderer's GLSL shader files in shaders/glsl, by name. {@link WebGLShaders.shaderSource} expands their includes. */
export const ShaderSources: Record<string, string> = {
	"blend.inc": `// Special blend modes and host shaders: the layer's color blended with the backdrop, the pixels it is drawn over. Colors
// are sRGB. Uses no uniforms.

const float SPINE_BLEND_DARKER_COLOR = 10.0, SPINE_BLEND_COLOR_BURN = 11.0, SPINE_BLEND_LIGHTER_COLOR = 12.0,
	SPINE_BLEND_COLOR_DODGE = 13.0, SPINE_BLEND_OVERLAY = 14.0, SPINE_BLEND_SOFT_LIGHT = 15.0, SPINE_BLEND_HARD_LIGHT = 16.0,
	SPINE_BLEND_VIVID_LIGHT = 17.0, SPINE_BLEND_LINEAR_LIGHT = 18.0, SPINE_BLEND_PIN_LIGHT = 19.0, SPINE_BLEND_HARD_MIX = 20.0,
	SPINE_BLEND_DIFFERENCE = 21.0, SPINE_BLEND_DIVIDE = 22.0, SPINE_BLEND_HUE = 23.0, SPINE_BLEND_SATURATION = 24.0,
	SPINE_BLEND_COLOR = 25.0, SPINE_BLEND_LUMINOSITY = 26.0;

float spineLuminosity (vec3 color) {
	return dot(color, vec3(0.3, 0.59, 0.11));
}

// The color at a luminosity, clipped to 0-1 keeping the luminosity.
vec3 spineSetLuminosity (vec3 color, float luminosity) {
	color += luminosity - spineLuminosity(color);
	float low = min(min(color.r, color.g), color.b), high = max(max(color.r, color.g), color.b);
	if (low < 0.0) color = luminosity + (color - luminosity) * (luminosity / (luminosity - low));
	if (high > 1.0) color = luminosity + (color - luminosity) * ((1.0 - luminosity) / (high - luminosity));
	return color;
}

float spineSaturation (vec3 color) {
	return max(max(color.r, color.g), color.b) - min(min(color.r, color.g), color.b);
}

vec3 spineSetSaturation (vec3 color, float saturation) {
	float low = min(min(color.r, color.g), color.b), high = max(max(color.r, color.g), color.b);
	return high > low ? (color - low) * (saturation / (high - low)) : vec3(0.0);
}

vec3 spineColorBurn (vec3 d, vec3 s) {
	return 1.0 - min((1.0 - d) / max(s, 0.0001), 1.0);
}

vec3 spineColorDodge (vec3 d, vec3 s) {
	return min(d / max(1.0 - s, 0.0001), 1.0);
}

vec3 spineHardLight (vec3 d, vec3 s) {
	return mix(2.0 * s * d, 1.0 - 2.0 * (1.0 - s) * (1.0 - d), step(0.5, s));
}

// Straight colors: d the backdrop, s the layer. Soft light as Photoshop, others as W3C compositing. Lowering amount (1-0) moves s
// toward the color the mode does nothing with, or for hard mix softens the threshold: 0 leaves the backdrop.
vec3 spineBlendColor (vec3 d, vec3 s, float mode, float amount) {
	if (mode < SPINE_BLEND_SOFT_LIGHT) {
		if (mode == SPINE_BLEND_DARKER_COLOR) return dot(s, vec3(1.0)) < dot(d, vec3(1.0)) ? s : d;
		if (mode == SPINE_BLEND_COLOR_BURN) return spineColorBurn(d, s * amount + (1.0 - amount));
		if (mode == SPINE_BLEND_LIGHTER_COLOR) return dot(d, vec3(1.0)) > dot(s, vec3(1.0)) ? d : s;
		if (mode == SPINE_BLEND_COLOR_DODGE) return spineColorDodge(d, s * amount);
		return spineHardLight(s, d); // Overlay.
	}
	if (mode < SPINE_BLEND_PIN_LIGHT) {
		if (mode == SPINE_BLEND_SOFT_LIGHT)
			return mix(d - (1.0 - 2.0 * s) * d * (1.0 - d), d + (2.0 * s - 1.0) * (sqrt(d) - d), step(0.5, s));
		if (mode == SPINE_BLEND_HARD_LIGHT) return spineHardLight(d, s);
		if (mode == SPINE_BLEND_VIVID_LIGHT) {
			s = s * amount + 0.5 * (1.0 - amount);
			return mix(spineColorBurn(d, 2.0 * s), spineColorDodge(d, 2.0 * s - 1.0), step(0.5, s));
		}
		return clamp(d + (2.0 * s - 1.0) * amount, 0.0, 1.0); // Linear light.
	}
	if (mode < SPINE_BLEND_HUE) {
		if (mode == SPINE_BLEND_PIN_LIGHT) {
			s = s * amount + 0.5 * (1.0 - amount);
			return mix(min(d, 2.0 * s), max(d, 2.0 * s - 1.0), step(0.5, s));
		}
		if (mode == SPINE_BLEND_HARD_MIX) {
			if (amount < 1.0) return clamp((d - amount * (1.0 - s)) / (1.0 - amount), 0.0, 1.0);
			return step(1.0 - 0.5 / 255.0, d + s);
		}
		if (mode == SPINE_BLEND_DIFFERENCE) return abs(d - s * amount);
		s = s * amount + (1.0 - amount);
		return mix(vec3(1.0), min(d / max(s, 0.0001), 1.0), step(0.0001, s)); // Divide.
	}
	if (mode == SPINE_BLEND_HUE) return spineSetLuminosity(spineSetSaturation(s, spineSaturation(d)), spineLuminosity(d));
	if (mode == SPINE_BLEND_SATURATION) return spineSetLuminosity(spineSetSaturation(d, spineSaturation(s)), spineLuminosity(d));
	if (mode == SPINE_BLEND_COLOR) return spineSetLuminosity(s, spineLuminosity(d));
	return spineSetLuminosity(d, spineLuminosity(s)); // Luminosity.
}

// Coverage of a premultiplied color. Color brighter than its alpha (additive) counts as coverage.
float spineCoverage (vec4 color) {
	return max(max(color.r, color.g), max(color.b, color.a));
}

// Blends a premultiplied layer color with the premultiplied backdrop for the BACKDROP blend. mode: u_flags.y, negative to
// also draw the layer where the backdrop is transparent (spill), for the COMPOSITE blend. amount: u_flags.z. With linear color
// define SPINE_TO_SRGB and SPINE_TO_LINEAR before including, eg as linear.inc's spineSrgb and spineLinear.
vec4 spineBlend (vec4 layer, vec4 backdrop, float mode, float amount) {
	float sa = spineCoverage(layer), da = spineCoverage(backdrop);
	vec3 s = sa > 0.0 ? layer.rgb / sa : vec3(0.0), d = da > 0.0 ? backdrop.rgb / da : vec3(0.0);
	#ifdef SPINE_TO_SRGB
		vec3 color = SPINE_TO_LINEAR(spineBlendColor(SPINE_TO_SRGB(d), SPINE_TO_SRGB(s), abs(mode), amount));
	#else
		vec3 color = spineBlendColor(d, s, abs(mode), amount);
	#endif
	color *= sa * da;
	if (mode < 0.0) color += (1.0 - da) * layer.rgb;
	return vec4(color, sa);
}
`,
	"composite.frag": `// COMPOSITE: tinted scope buffer or parent clip page times clip coverage, u_clip white when unclipped. SHADE needs WINDOW and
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
`,
	"coverage.frag": `// COVERAGE: raster group clip sources.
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
`,
	"linear.inc": `// LINEAR_COLOR conversions, also for host shaders. Uses no uniforms.

// sRGB to linear, a cubic fit within 0.002 of the sRGB curve.
vec3 spineLinear (vec3 c) {
	return c * (c * (c * 0.305306011 + 0.682171111) + 0.012522878);
}

// Linear to sRGB, without the sRGB curve's linear segment.
vec3 spineSrgb (vec3 c) {
	return max(1.055 * pow(c, vec3(0.416666667)) - 0.055, 0.0);
}

// Premultiplied sRGB to linear. Dark colors pass the light alpha, which premultiplied them. Zero alpha converts as is.
vec3 spineLinearPma (vec3 rgb, float alpha) {
	return alpha > 0.0 ? spineLinear(min(rgb / alpha, 1.0)) * alpha : spineLinear(rgb);
}

// Premultiplied linear to sRGB, for luminance.
vec4 spineSrgbPma (vec4 color) {
	return color.a > 0.0 ? vec4(spineSrgb(min(color.rgb / color.a, 1.0)) * color.a, color.a) : vec4(spineSrgb(color.rgb), 0.0);
}
`,
	"polygon.frag": `// POLYGON: polygon clip pages. GROUP_CLIP outputs the group clip coverage, multiplied into the page by blending.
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

#ifdef GROUP_CLIP
	uniform LOWP sampler2D u_clip;
#endif

void main () {
	#ifdef GROUP_CLIP
		fragColor = vec4(texture2D(u_clip, gl_FragCoord.xy * u_clipMap.xy + u_clipMap.zw).r);
	#else
		fragColor = vec4(1.0);
	#endif
}
`,
	"polygon.vert": `#if __VERSION__ >= 130
	#define attribute in
#endif

attribute vec2 a_position;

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

void main () {
	gl_Position = u_projection * vec4(a_position, 0.0, 1.0);
}
`,
	"raster.frag": `// RASTER: GROUP_CLIP needs WINDOW in raster.vert.
#ifdef GL_ES
	#ifdef DEBUG_FORCE_HIGHP
		#define LOWP highp
	#else
		#define LOWP lowp
	#endif
	#if defined(GROUP_CLIP) && defined(GL_FRAGMENT_PRECISION_HIGH)
		precision highp float; // Clip page UV math exceeds fp16.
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
varying LOWP vec4 v_light;
varying LOWP vec4 v_dark;
varying vec2 v_textureCoords;
#ifdef GROUP_CLIP
	uniform LOWP sampler2D u_clip;
	varying vec3 v_position;
#endif

#include "raster.inc"
#ifdef LINEAR_COLOR
	#include "linear.inc"
#endif

void main () {
	fragColor = spineTint(texture2D(u_texture, v_textureCoords), v_light, v_dark, u_flags.x);
	#ifdef GROUP_CLIP
		fragColor *= texture2D(u_clip, spineClipCoords(v_position, u_viewport, u_clipMap)).r;
	#endif
	#ifdef PREBLEND
		#ifdef LINEAR_COLOR
			if (u_flags.y == SPINE_PREBLEND_MULTIPLY2) fragColor = spineSrgbPma(fragColor);
		#endif
		fragColor = spinePreblend(fragColor, u_flags.y);
	#endif
}
`,
	"raster.inc": `// Raster contract, also for host shaders: spineTint, lighting, group clip coverage, then spinePreblend. Uses no uniforms.

// Preblend values, u_flags.y: the blend whose equation the output is adjusted for, 0 for none.
const float SPINE_PREBLEND_LIGHTEN = 1.0, SPINE_PREBLEND_DARKEN = 2.0, SPINE_PREBLEND_LINEAR_BURN = 3.0,
	SPINE_PREBLEND_MULTIPLY2 = 4.0;

// Tint black color of a texture sample. pmaMode: u_flags.x, 0 straight in and out, 1 PMA, 2 premultiply after sampling.
vec4 spineTint (vec4 textureColor, vec4 light, vec4 dark, float pmaMode) {
	if (pmaMode == 2.0) textureColor.rgb *= textureColor.a;
	return vec4(((textureColor.a - 1.0) * min(pmaMode, 1.0) + 1.0 - textureColor.rgb) * dark.rgb + textureColor.rgb * light.rgb,
		textureColor.a * light.a);
}

// Pixel position in the pass's target, a page of combined groups' buffers in its pass. Not gl_FragCoord: the target may differ.
// position: gl_Position.xyw (raster.vert's v_position with WINDOW). viewport: u_viewport.
vec2 spineWindow (vec3 position, vec4 viewport) {
	return position.xy / position.z * viewport.zw + viewport.xy;
}

// Group clip page coordinates, where u_clip's red channel is coverage. Needs highp on large pages.
vec2 spineClipCoords (vec3 position, vec4 viewport, vec4 clipMap) {
	return spineWindow(position, viewport) * clipMap.xy + clipMap.zw;
}

// Adjusts the output for the blend: multiply2 over 50% gray, halved, linear burn inverted for reverse subtract, darken over white
// for GL_MIN, lighten unchanged. Multiply2 needs sRGB color: with linear color convert before calling, as raster.frag does.
vec4 spinePreblend (vec4 color, float preblend) {
	if (preblend == SPINE_PREBLEND_MULTIPLY2)
		color.rgb += (1.0 - color.a) * 0.5;
	else if (preblend == SPINE_PREBLEND_LINEAR_BURN)
		color.rgb = color.a - color.rgb;
	else if (preblend == SPINE_PREBLEND_DARKEN)
		color.rgb += 1.0 - color.a;
	return color;
}
`,
	"raster.vert": `#if __VERSION__ >= 130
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
`,
	"vector.frag": `// VECTOR: BITOPS needs GLSL 1.30+ or ES 3.00. SHADE calls shade, which the host appends.
#ifdef GL_ES
	#if __VERSION__ >= 300
		out highp vec4 fragColor;
	#else
		#extension GL_OES_standard_derivatives : enable
		#define fragColor gl_FragColor
	#endif
	precision highp float;
	#define HIGHP highp
	#ifdef DEBUG_FORCE_HIGHP
		#define LOWP highp
	#else
		#define LOWP lowp
	#endif
#else
	#if __VERSION__ >= 130
		out vec4 fragColor;
	#else
		#define fragColor gl_FragColor
	#endif
	#define HIGHP
	#define LOWP
#endif
#if __VERSION__ >= 130
	#define varying in
	#define texture2D texture
#endif

// RenderSettings, prepended by the loader.
#ifndef VECTOR_AA
	#define VECTOR_AA true
#endif
#ifndef VECTOR_ALPHA_DITHER
	#define VECTOR_ALPHA_DITHER false
#endif
#ifndef VECTOR_COLOR_DITHER
	#define VECTOR_COLOR_DITHER true
#endif
#ifndef VECTOR_FEATHER_FIXED
	#define VECTOR_FEATHER_FIXED false
#endif
#ifndef VECTOR_FEATHER_MIN
	#define VECTOR_FEATHER_MIN 2
#endif
#ifndef VECTOR_FEATHER_MAX
	#define VECTOR_FEATHER_MAX 3
#endif
const bool AA = VECTOR_AA, ALPHA_DITHER = VECTOR_ALPHA_DITHER, COLOR_DITHER = VECTOR_COLOR_DITHER;
const bool FEATHER_FIXED = VECTOR_FEATHER_FIXED;
const int FEATHER_MIN = VECTOR_FEATHER_MIN, FEATHER_MAX = VECTOR_FEATHER_MAX;

const float GAUSS_LO = 0.5 - 0.5 * 0.5773503, GAUSS_HI = 0.5 + 0.5 * 0.5773503, TAP_WEIGHT = 0.375;
const float FLATNESS = 0.04, FOCUS = 0.000001, LINEAR_Y = 0.004, NO_ROOT = -1.0e9, FAR = 1e20;
const int DATA_WIDTH = 256, DATA_SHIFT = 8, MAX_SLAB_SEGMENTS = 256, MAX_GRADIENT_STOPS = 16;
const float RECORD_LINEAR = 0.0, RECORD_RADIAL = 1.0, RECORD_FOCAL = 2.0, RECORD_CONIC = 3.0, RECORD_TEXTURE = 4.0,
	RECORD_FEATHER = 5.0, RECORD_FEATHER_WINDOW = 6.0;
const float TILE_CLAMP = 0.0, TILE_REPEAT = 1.0, TILE_REFLECT = 2.0, TILE_NONE = 3.0;
const vec3 LUMINANCE = vec3(0.2125, 0.7154, 0.0721);
const vec2 COLOR_DITHER_OFFSET = ALPHA_DITHER ? vec2(19.0, 47.0) : vec2(0.0);

#ifdef UBO
	layout(std140) uniform Uniforms {
		highp mat4 u_projection;
		highp vec4 u_viewport; // Center x, y, half width, height.
		highp vec4 u_clipMap; // Uniform clip uv = window * xy + zw. Coverage only: the remap, as in coverage.frag.
		highp vec4 u_textureMap; // x: data page inverse height, without BITOPS.
		highp vec4 u_flags; // x: paint pma, y: preblend, z: coverage only (1 alpha, 2 luminance, 3 inverse), w: uniform clip.
	};
#else
	uniform vec4 u_viewport, u_clipMap, u_textureMap, u_flags;
#endif

uniform HIGHP sampler2D u_data;
uniform LOWP sampler2D u_paint;
uniform LOWP sampler2D u_clip;
uniform LOWP sampler2D u_feather;
varying vec2 v_local;
varying vec3 v_position;
#ifdef SHADE
	varying vec2 v_world;
#endif
#ifdef BITOPS
	flat varying float v_slab;
#else
	varying float v_slab;
#endif
#include "raster.inc"
#ifdef LINEAR_COLOR
	#include "linear.inc"

	float lightRecord (inout vec4 color) {
		float additive = floor(color.a * 0.5);
		color.a -= additive * 2.0;
		color.rgb = spineLinearPma(color.rgb, color.a);
		return 1.0 - additive * (1.0 / 255.0);
	}
#endif

#ifdef BITOPS
	vec4 fetch (float texel) {
		HIGHP int t = int(texel);
		return texelFetch(u_data, ivec2(t & (DATA_WIDTH - 1), t >> DATA_SHIFT), 0);
	}

	vec4 paintSample (vec2 uv, vec2 uvdx, vec2 uvdy) {
		return textureGrad(u_paint, uv, uvdx, uvdy);
	}

	vec4 sample0 (LOWP sampler2D s, vec2 uv) {
		return textureLod(s, uv, 0.0);
	}
#else
	vec4 fetch (float texel) {
		float row = floor(texel * (1.0 / float(DATA_WIDTH)));
		return texture2D(u_data,
			vec2((texel - row * float(DATA_WIDTH) + 0.5) * (1.0 / float(DATA_WIDTH)), (row + 0.5) * u_textureMap.x));
	}

	vec4 paintSample (vec2 uv, vec2 uvdx, vec2 uvdy) {
		return texture2D(u_paint, uv);
	}

	vec4 sample0 (LOWP sampler2D s, vec2 uv) {
		return texture2D(s, uv);
	}
#endif

float det (vec2 a, vec2 b) {
	return a.x * b.y - b.x * a.y;
}

void nearest (vec2 b0, vec2 b1, vec2 b2, inout float dist2, inout vec2 near) {
	vec2 leg = b1 - b0, chord = b2 - b0;
	float chord2 = dot(chord, chord);
	float a = det(b0, b2), b = 2.0 * det(b1, b0), d = 2.0 * det(b2, b1), s = 2.0 * a + b + d, t;
	if (s * s <= FLATNESS * chord2 * chord2) {
		float invChord2 = chord2 > 0.0 ? 1.0 / chord2 : 0.0, u = clamp(-dot(b0, chord) * invChord2, 0.0, 1.0);
		float lambda = dot(leg, chord) * invChord2;
		t = clamp(u / max(lambda + sqrt(max(lambda * lambda + (1.0 - 2.0 * lambda) * u, 0.0)), 1e-20), 0.0, 1.0);
	} else { // RAVG (Nehab and Hoppe).
		vec2 gradient = 2.0 * (b * (b2 - b1) + d * leg + a * chord);
		gradient = vec2(gradient.y, -gradient.x);
		float gradient2 = dot(gradient, gradient);
		if (gradient2 < FOCUS * s * s * chord2)
			t = dot(b0, b0) < dot(b2, b2) ? 0.0 : 1.0;
		else {
			vec2 b0p = b0 + (b * d - a * a) * gradient / gradient2;
			t = clamp((det(b0p, chord) + 2.0 * det(leg, b0p)) / s, 0.0, 1.0);
		}
	}
	vec2 v = b0 + (2.0 * leg + (chord - 2.0 * leg) * t) * t;
	float d2 = dot(v, v);
	if (d2 < dist2) {
		dist2 = d2;
		near = v;
	}
}

// Slug's CalcRootCode.
#ifdef BITOPS
	vec2 rootCode (float y1, float y2, float y3) {
		int code = 0x2E74 >> ((y1 < 0.0 ? 1 : 0) | (y2 < 0.0 ? 2 : 0) | (y3 < 0.0 ? 4 : 0));
		return vec2((code & 1) != 0 ? 1.0 : 0.0, (code & 256) != 0 ? 1.0 : 0.0);
	}
#else
	vec2 rootCode (float y1, float y2, float y3) {
		bool s1 = y1 < 0.0, s2 = y2 < 0.0, s3 = y3 < 0.0;
		return vec2((s1 ? (!s2 && s3) : (s2 || s3)) ? 1.0 : 0.0, (s1 ? (!s2 || !s3) : (s2 && !s3)) ? 1.0 : 0.0);
	}
#endif

float wholeCrossings (float y1, float y2, float y3) {
	vec2 code = rootCode(y1, y2, y3);
	return code.x - code.y;
}

// Slug's SolveHorizPoly.
vec2 rootsX (vec2 p1, vec2 p2, vec2 p3) {
	vec2 a = p1 - p2 * 2.0 + p3, b = p1 - p2, t;
	if (abs(a.y) < LINEAR_Y * (abs(b.y) + abs(b.y - a.y))) {
		if ((p1.y < 0.0) == (p3.y < 0.0)) return vec2(NO_ROOT);
		t = vec2(p1.y / (p1.y - p3.y));
	} else {
		float discriminant = b.y * b.y - a.y * p1.y;
		if (discriminant <= 0.0)
			t = vec2(b.y / a.y);
		else {
			float root = sqrt(discriminant), q = b.y + (b.y < 0.0 ? -root : root);
			t = b.y < 0.0 ? vec2(q / a.y, p1.y / q) : vec2(p1.y / q, q / a.y);
		}
	}
	return (a.x * t - b.x * 2.0) * t + p1.x;
}

void crossings (vec2 a, vec2 b, vec2 c, float invAaX, inout float winding, inout float crossWeight) {
	vec2 code = rootCode(a.y, b.y, c.y);
	if (code.x + code.y == 0.0) return;
	vec2 x = rootsX(a, b, c) * invAaX;
	if (code.x > 0.0) {
		winding += clamp(x.x + 0.5, 0.0, 1.0);
		if (AA) crossWeight = max(crossWeight, clamp(1.0 - abs(x.x) * 2.0, 0.0, 1.0));
	}
	if (code.y > 0.0) {
		winding -= clamp(x.y + 0.5, 0.0, 1.0);
		if (AA) crossWeight = max(crossWeight, clamp(1.0 - abs(x.y) * 2.0, 0.0, 1.0));
	}
}

float crispAlpha (float winding, float crossWeight, float dist2, vec2 near, vec2 dpdx, vec2 dpdy, float aaScale) {
	float cover = abs(winding);
	if (cover >= 1.0) return 1.0;
	if (!AA) return cover;
	float invDist = inversesqrt(max(dist2, 1e-30)), dist = dist2 * invDist;
	float aa = max((abs(dot(near, dpdx)) + abs(dot(near, dpdy))) * invDist * aaScale, 1e-20);
	return mix(clamp(0.5 - (cover > 0.5 ? -dist : dist) / aa, 0.0, 1.0), cover, crossWeight);
}

void blurTap (vec2 a, vec2 b, vec2 c, float y, float interval, float invRadius, inout float winding) {
	vec2 code = rootCode(a.y - y, b.y - y, c.y - y);
	if (code.x + code.y == 0.0) return;
	float u = y * invRadius, weight = (1.0 - u * u) * (TAP_WEIGHT * interval * invRadius);
	vec2 x = rootsX(vec2(a.x, a.y - y), vec2(b.x, b.y - y), vec2(c.x, c.y - y)) * invRadius;
	if (code.x > 0.0) winding += weight * smoothstep(-1.0, 1.0, x.x);
	if (code.y > 0.0) winding -= weight * smoothstep(-1.0, 1.0, x.y);
}

void blurSegment (vec2 a, vec2 b, vec2 c, float xSpan, float radius, float invRadius, inout float winding) {
	float yMin = min(a.y, c.y), yMax = max(a.y, c.y), curve = a.y - 2.0 * b.y + c.y;
	float tExtremum = curve != 0.0 ? (a.y - b.y) / curve : 0.0;
	float yExtremum = tExtremum > 0.0 && tExtremum < 1.0 ? (curve * tExtremum + 2.0 * (b.y - a.y)) * tExtremum + a.y : yMax;
	float ySpan = yMax - yMin, spans = float(FEATHER_MIN);
	if (!FEATHER_FIXED) {
		spans = clamp(ceil(xSpan * min(ySpan, 2.0 * radius) / max(ySpan, 1e-20) * 0.5 * invRadius), float(FEATHER_MIN),
			float(FEATHER_MAX));
	}
	float spanLo = max(yMin, -radius), interval = (min(yMax, radius) - spanLo) / spans;
	if (interval > 0.0) {
		for (int i = 0; i < FEATHER_MAX; i++) {
			if (!FEATHER_FIXED && float(i) >= spans) break;
			float y = spanLo + interval * float(i);
			blurTap(a, b, c, y + interval * GAUSS_LO, interval, invRadius, winding);
			blurTap(a, b, c, y + interval * GAUSS_HI, interval, invRadius, winding);
		}
	}
	float tipLo = max(min(yExtremum, yMax), -radius), tip = min(max(yExtremum, yMin), radius) - tipLo;
	if (tip > 0.0) {
		blurTap(a, b, c, tipLo + tip * GAUSS_LO, tip, invRadius, winding);
		blurTap(a, b, c, tipLo + tip * GAUSS_HI, tip, invRadius, winding);
	}
}

float coverage (vec4 slab, vec2 p, vec2 shapeShift, vec2 dpdx, vec2 dpdy, float aaScale, vec4 feather) {
	vec2 footprint = abs(dpdx) + abs(dpdy);
	float footprintMax = max(footprint.x, footprint.y);
	float aa = max(footprintMax * aaScale, 1e-20), invAaX = 1.0 / max(footprint.x * aaScale, 1e-20);
	float radius = 0.0, invRadius = 0.0, innerFade = 1.0;
	bool inner = false, innerBlend = false, blur = false;
	if (feather.x >= 0.0) {
		radius = max(feather.x, aa * 0.5);
		invRadius = 1.0 / radius;
		inner = feather.w > 0.5;
		if (inner) {
			blur = feather.x > 0.0;
			if (blur) {
				innerFade = min(feather.x / max(footprintMax, 1e-20), 1.0);
				innerBlend = innerFade < 1.0 && (feather.y != 0.0 || feather.z != 0.0);
			}
		} else
			blur = feather.x > min(footprint.x, footprint.y) * 0.5;
	}
	bool crisp = !blur || innerBlend;
	float window = aa + radius + (inner ? abs(shapeShift.x) : 0.0);

	float dist2 = FAR, winding = 0.0, crossWeight = 0.0, blurWinding = 0.0;
	float shapeDist2 = FAR, shapeWinding = 0.0, shapeCrossWeight = 0.0;
	vec2 near = vec2(0.0), shapeNear = vec2(0.0);
	int count = int(slab.y);
	float indexTexel = slab.x;
	for (int i = 0; i < MAX_SLAB_SEGMENTS; i += 4) {
		if (i >= count) break;
		vec4 indices = fetch(indexTexel);
		indexTexel += 1.0;
		for (int lane = 0; lane < 4; lane++) {
			if (i + lane >= count) break;
			float segment = slab.x - indices.x;
			indices = indices.yzwx;
			vec4 ys = fetch(segment);
			float ay = ys.x - p.y, by = ys.y - p.y, cy = ys.z - p.y, xLo = ys.w - p.x;
			if (xLo > window) {
				if (blur) blurWinding += smoothstep(-1.0, 1.0, ay * invRadius) - smoothstep(-1.0, 1.0, cy * invRadius);
				if (crisp) winding += wholeCrossings(ay, by, cy);
				if (inner) shapeWinding += wholeCrossings(ay + shapeShift.y, by + shapeShift.y, cy + shapeShift.y);
				continue;
			}
			vec4 xs = fetch(segment + 1.0);
			float xHi = xs.w - p.x;
			if (xHi < -window) continue;
			vec2 a = vec2(xs.x - p.x, ay), b = vec2(xs.y - p.x, by), c = vec2(xs.z - p.x, cy);
			if (blur) blurSegment(a, b, c, xHi - xLo, radius, invRadius, blurWinding);
			if (crisp && xHi >= -aa) {
				if (AA) {
					float dx = max(max(xLo, -xHi), 0.0);
					if (dx * dx < dist2) nearest(a, b, c, dist2, near);
				}
				crossings(a, b, c, invAaX, winding, crossWeight);
			}
			if (inner) {
				vec2 sa = a + shapeShift, sb = b + shapeShift, sc = c + shapeShift;
				float shapeLo = xLo + shapeShift.x, shapeHi = xHi + shapeShift.x;
				if (shapeLo > aa)
					shapeWinding += wholeCrossings(sa.y, sb.y, sc.y);
				else if (shapeHi >= -aa) {
					if (AA) {
						float shapeDx = max(max(shapeLo, -shapeHi), 0.0);
						if (shapeDx * shapeDx < shapeDist2) nearest(sa, sb, sc, shapeDist2, shapeNear);
					}
					crossings(sa, sb, sc, invAaX, shapeWinding, shapeCrossWeight);
				}
			}
		}
	}

	float fillAlpha = crisp ? crispAlpha(winding, crossWeight, dist2, near, dpdx, dpdy, aaScale) : 0.0;
	float alpha = blur ? min(abs(blurWinding), 1.0) : fillAlpha;
	if (!inner) return alpha;
	float shapeAlpha = crispAlpha(shapeWinding, shapeCrossWeight, shapeDist2, shapeNear, dpdx, dpdy, aaScale);
	float crispInner = max(shapeAlpha - fillAlpha, 0.0);
	if (!blur) return crispInner;
	float shadow = (1.0 - alpha) * shapeAlpha;
	return innerBlend ? mix(crispInner, shadow, innerFade) : shadow * innerFade;
}

float tile (float t, float mode) {
	if (mode == TILE_REFLECT) return abs(t - 2.0 * floor(t * 0.5 + 0.5));
	if (mode == TILE_REPEAT) return fract(t);
	return clamp(t, 0.0, 1.0);
}

float tileNone (float t, float fw) {
	if (fw <= 0.0) return 0.0;
	float h = fw * 0.5, cover = clamp((min(t + h, 1.0) - max(t - h, 0.0)) / fw, 0.0, 1.0);
	return AA ? cover : step(0.5, cover);
}

float tileNoneRadial (float t, float fw, float offset) {
	if (fw <= 0.0) return 0.0;
	float lo = t - fw * 0.5, hi = t + fw * 0.5, hole = -2.0 * offset;
	float cover = clamp((max(min(hi, 1.0) - max(lo, hole - 1.0), 0.0) - max(min(hi, 0.0) - max(lo, hole), 0.0)) / fw, 0.0, 1.0);
	return AA ? cover : step(0.5, cover);
}

float atan2Turns (float y, float x) {
	float ax = abs(x), ay = abs(y), z = min(ax, ay) / max(max(ax, ay), 1e-20);
	float a = (0.16846226 - 0.04346225 * z) * z;
	if (ay > ax) a = 0.25 - a;
	if (x < 0.0) a = 0.5 - a;
	return y < 0.0 ? -a : a;
}

vec2 window () {
	return v_position.xy / v_position.z * u_viewport.zw + u_viewport.xy;
}

#ifdef SHADE
	// Returns lit color. Which passes to shade: RenderCommands.
	// color: premultiplied, coverage and clips applied. Scale added light by color.a.
	// world: skeleton plane position.
	// target: pixel position in the pass's target, a page of combined groups' buffers in its pass.
	vec4 shade (vec4 color, vec2 world, vec2 target);
#endif

vec4 ramp (float t, float colors, float transitions) {
	vec4 color = fetch(colors);
	int n = int(transitions);
	float stop = colors + 1.0;
	for (int i = 0; i < MAX_GRADIENT_STOPS - 1; i++) {
		if (i >= n) break;
		vec4 s = fetch(stop);
		if (t <= s.x) break;
		color += fetch(stop + 1.0) * min((t - s.x) * s.y, 1.0);
		stop += 2.0;
	}
	#ifdef LINEAR_COLOR
		color.rgb = spineLinearPma(color.rgb, color.a);
	#endif
	return color;
}

vec4 sampled (float record, vec4 r0, vec4 r1, vec2 p, vec2 dpdx, vec2 dpdy) {
	vec4 r2 = fetch(record + 2.0);
	float type = r1.y;
	vec2 at = type == RECORD_FEATHER_WINDOW ? window() : p;
	float tiles = mod(r1.x, 16.0), tileY = floor(tiles * 0.25), tileX = tiles - tileY * 4.0;
	vec2 st = vec2(dot(r0.xy, at) + r2.z, dot(r0.zw, at) + r2.w);
	vec2 uv = r1.zw + vec2(tile(st.x, tileX), tile(st.y, tileY)) * r2.xy;
	if (type >= RECORD_FEATHER) return vec4(abs(r1.x * (1.0 / 16.0) - sample0(u_feather, uv).r));
	vec2 stdx = vec2(dot(r0.xy, dpdx), dot(r0.zw, dpdx)), stdy = vec2(dot(r0.xy, dpdy), dot(r0.zw, dpdy));
	vec4 color = paintSample(uv, stdx * r2.xy, stdy * r2.xy);
	if (u_flags.x == 2.0) color.rgb *= color.a;
	if (tileX == TILE_NONE) color *= tileNone(st.x, abs(stdx.x) + abs(stdy.x));
	if (tileY == TILE_NONE) color *= tileNone(st.y, abs(stdx.y) + abs(stdy.y));
	return color;
}

vec4 paint (float record, vec2 p, vec2 dpdx, vec2 dpdy, inout bool gradient) {
	vec4 r0 = fetch(record), r1 = fetch(record + 1.0), color = vec4(1.0);
	float type = r1.y;
	if (type < RECORD_TEXTURE) {
		gradient = true;
		float colors = record + 2.0, t, cover = 1.0;
		bool none = r1.z == TILE_NONE;
		if (type == RECORD_LINEAR) {
			t = dot(p - r0.xy, r0.zw);
			if (none) cover = tileNone(t, abs(dot(r0.zw, dpdx)) + abs(dot(r0.zw, dpdy)));
		} else if (type == RECORD_RADIAL) {
			vec2 d = p - r0.xy;
			t = length(d) * r0.z - r0.w;
			if (none) {
				float d2 = dot(d, d);
				vec2 dt = d2 > 0.0 ? d * (r0.z * inversesqrt(d2)) : vec2(r0.z, 0.0);
				cover = tileNoneRadial(t, abs(dot(dt, dpdx)) + abs(dot(dt, dpdy)), r0.w);
			}
		} else if (type == RECORD_CONIC) {
			vec2 d = p - r0.xy;
			t = fract(atan2Turns(det(r0.zw, d), dot(r0.zw, d)));
		} else {
			vec4 focal = fetch(colors);
			colors += 1.0;
			vec2 d = (p - r0.xy) * r0.z;
			float de = dot(d, focal.xy), root = sqrt(de * de + dot(d, d) * focal.w);
			t = (root - de) * focal.z - r0.w;
			if (none) {
				vec2 dt = ((de * focal.xy + focal.w * d) / max(root, 1e-20) - focal.xy) * (focal.z * r0.z);
				cover = tileNoneRadial(t, abs(dot(dt, dpdx)) + abs(dot(dt, dpdy)), r0.w);
			}
		}
		color = ramp(tile(t, r1.z), colors, r1.x) * cover;
		if (r1.w == 0.0) return color;
		record += r1.w;
		r0 = fetch(record);
		r1 = fetch(record + 1.0);
	}
	color *= sampled(record, r0, r1, p, dpdx, dpdy);
	if (r1.y == RECORD_TEXTURE && r1.x >= 16.0) {
		record += floor(r1.x * (1.0 / 16.0));
		color *= sampled(record, fetch(record), fetch(record + 1.0), p, dpdx, dpdy);
	}
	return color;
}

float dither (vec2 p) {
	return fract(52.9829189 * fract(dot(p, vec2(0.06711056, 0.00583715)))) - 0.5;
}

float clipSample (float record) {
	if (record >= 0.0) {
		vec4 mapping = fetch(record);
		return sample0(u_clip, window() * mapping.xy + mapping.zw).r;
	}
	if (u_flags.w != 0.0) return sample0(u_clip, window() * u_clipMap.xy + u_clipMap.zw).r;
	return 1.0;
}

float clipLuminance (vec4 color) {
	return dot(color.rgb, LUMINANCE);
}

// As in coverage.frag.
float clipRemap (float c, float perPixel) {
	return clamp((c - u_clipMap.x) / max(u_clipMap.y, min(perPixel, 2.0 * min(c, 1.0 - c))) + 0.5, 0.0, 1.0);
}

// As in coverage.frag.
vec4 remapSource (float value, float alpha) {
	bool inverse = mod(u_clipMap.w, 2.0) == 1.0;
	float none = inverse ? 1.0 : 0.0;
	vec2 c = (inverse ? alpha - value : value) + (1.0 - alpha) * vec2(none, 1.0 - none);
	vec2 dx = dFdx(c), dy = dFdy(c), perPixel = sqrt(dx * dx + dy * dy);
	float over = clipRemap(c.x, perPixel.x), full = clipRemap(c.y, perPixel.y), background = u_clipMap.z;
	float range = clipRemap(1.0 - none, 0.0) - background, a = range != 0.0 ? min(1.0 - (full - over) / range, 1.0) : 0.0;
	return vec4(vec3(over - (1.0 - a) * background), a);
}

// As coverage.frag's main.
vec4 coverageOutput (vec4 color) {
	float value = color.a;
	if (u_flags.z >= 2.0) {
		#ifdef LINEAR_COLOR
			color = spineSrgbPma(color);
		#endif
		value = clipLuminance(color);
	}
	if (u_clipMap.y > 0.0) return remapSource(value, color.a);
	if (u_flags.z == 1.0) return vec4(color.a);
	return vec4(vec3(u_flags.z == 3.0 ? color.a - value : value), color.a);
}

vec4 preblendOutput (vec4 color) {
	#ifdef LINEAR_COLOR
		if (u_flags.y == SPINE_PREBLEND_MULTIPLY2) color = spineSrgbPma(color);
	#endif
	return spinePreblend(color, u_flags.y);
}

vec4 featherColor (vec4 slab) {
	vec4 mapping = fetch(slab.x);
	vec4 color = fetch(slab.x + 2.0);
	#ifdef LINEAR_COLOR
		float keep = lightRecord(color);
		color.a *= keep;
	#endif
	return color * (sample0(u_feather, window() * mapping.xy + mapping.zw).r * clipSample(slab.z));
}

vec4 shapeColor (vec4 slab, vec2 dpdx, vec2 dpdy, out bool covered, out bool gradient, out float polygonRecord) {
	float paintRecord = -1.0, featherRecord = -1.0, aaScale = 1.0;
	bool dark = false;
	gradient = false;
	polygonRecord = -1.0;
	if (slab.w >= 0.0) {
		if (slab.w <= 1.0)
			aaScale = slab.w;
		else
			paintRecord = slab.w - 2.0;
	} else if (slab.w <= -2.0)
		featherRecord = -slab.w - 2.0;
	else {
		vec4 appearance = fetch(slab.z + 1.0);
		paintRecord = appearance.x;
		featherRecord = appearance.y;
		aaScale = appearance.z;
		float polygonBits = floor(appearance.w * 0.5);
		dark = appearance.w - polygonBits * 2.0 > 0.5;
		polygonRecord = polygonBits - 1.0;
	}
	vec4 feather = featherRecord >= 0.0 ? fetch(featherRecord) : vec4(-1.0, 0.0, 0.0, 0.0);
	vec2 p = v_local - feather.yz;
	float alpha = coverage(slab, p, p - v_local, dpdx, dpdy, aaScale, feather);
	covered = alpha > 0.0;
	if (!covered) return vec4(0.0);

	vec4 color = fetch(slab.z);
	#ifdef LINEAR_COLOR
		float keep = lightRecord(color);
	#endif
	vec4 paintColor = paintRecord >= 0.0 ? paint(paintRecord, p, dpdx, dpdy, gradient) : vec4(1.0);
	if (dark) {
		vec4 darkColor = fetch(slab.z + 2.0), style = fetch(slab.z + 3.0);
		#ifdef LINEAR_COLOR
			darkColor.rgb = spineLinearPma(darkColor.rgb, color.a);
			style.rgb = spineLinearPma(style.rgb, style.a);
		#endif
		paintColor *= style;
		color = vec4(darkColor.rgb * (paintColor.a - paintColor.rgb) + color.rgb * paintColor.rgb,
			paintColor.a * color.a);
	} else
		color *= paintColor;
	#ifdef LINEAR_COLOR
		color.a *= keep;
	#endif

	if (ALPHA_DITHER && alpha < 1.0) alpha = clamp(alpha + dither(gl_FragCoord.xy) * (1.0 / 255.0), 0.0, 1.0);
	return color * alpha;
}

void main () {
	vec2 dpdx = dFdx(v_local), dpdy = dFdy(v_local);
	#ifdef BITOPS
		float slabTexel = v_slab;
	#else
		float slabTexel = floor(v_slab + 0.5);
	#endif
	vec4 slab = fetch(slabTexel);
	bool covered, gradient;
	float polygonRecord;
	if (u_flags.z != 0.0) {
		vec4 color;
		if (slab.y < 0.0)
			color = featherColor(slab);
		else
			color = shapeColor(slab, dpdx, dpdy, covered, gradient, polygonRecord);
		fragColor = coverageOutput(color);
		return;
	}
	if (slab.y < 0.0) {
		fragColor = featherColor(slab);
		#ifdef SHADE
			fragColor = shade(fragColor, v_world, window());
		#endif
		fragColor = preblendOutput(fragColor);
		return;
	}
	vec4 color = shapeColor(slab, dpdx, dpdy, covered, gradient, polygonRecord);
	if (!covered) {
		fragColor = spinePreblend(vec4(0.0), u_flags.y);
		return;
	}
	if (COLOR_DITHER && gradient && color.a > 254.0 / 255.0)
		color.rgb = clamp(color.rgb + dither(gl_FragCoord.xy + COLOR_DITHER_OFFSET) * (1.0 / 255.0), 0.0, 1.0);
	fragColor = color * clipSample(polygonRecord);
	#ifdef SHADE
		fragColor = shade(fragColor, v_world, window());
	#endif
	fragColor = preblendOutput(fragColor);
}
`,
	"vector.vert": `#if __VERSION__ >= 130
	#define attribute in
	#define varying out
#endif

attribute vec2 a_position;
attribute vec2 a_local;
attribute float a_slab;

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

varying vec2 v_local;
varying vec3 v_position;
#ifdef SHADE
	varying vec2 v_world;
#endif
#ifdef BITOPS
	flat varying float v_slab;
#else
	varying float v_slab;
#endif

void main () {
	v_local = a_local;
	v_slab = a_slab;
	gl_Position = u_projection * vec4(a_position, 0.0, 1.0);
	v_position = gl_Position.xyw;
	#ifdef SHADE
		v_world = a_position;
	#endif
}
`,
};
