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

// Special blend modes and host shaders: the layer's color blended with the backdrop, the pixels it is drawn over. Colors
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
