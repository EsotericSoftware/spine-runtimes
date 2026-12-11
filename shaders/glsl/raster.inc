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

// Raster contract, also for host shaders: spineTint, lighting, group clip coverage, then spinePreblend. Uses no uniforms.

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
