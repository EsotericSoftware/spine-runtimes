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

cbuffer Uniforms : register(b0) {
    row_major float4x4 _122_u_projection : packoffset(c0);
    float4 _122_u_viewport : packoffset(c4);
    float4 _122_u_clipMap : packoffset(c5);
    float4 _122_u_textureMap : packoffset(c6);
    float4 _122_u_flags : packoffset(c7);
};


static float4 gl_Position;
static float4 v_light;
static float4 a_light;
static float4 v_dark;
static float4 a_dark;
static float2 v_textureCoords;
static float2 a_textureCoords;
static float4 a_position;
static float3 v_position;

struct SPIRV_Cross_Input {
    float4 a_position : TEXCOORD0;
    float4 a_light : TEXCOORD1;
    float4 a_dark : TEXCOORD2;
    float2 a_textureCoords : TEXCOORD3;
};

struct SPIRV_Cross_Output {
    float4 v_light : TEXCOORD0;
    float4 v_dark : TEXCOORD1;
    float2 v_textureCoords : TEXCOORD2;
    float3 v_position : TEXCOORD3;
    float4 gl_Position : SV_Position;
};

float3 spineLinear(float3 c) {
    return c * ((c * ((c * 0.305306017398834228515625f) + 0.6821711063385009765625f.xxx)) + 0.01252287812530994415283203125f.xxx);
}

float3 spineLinearPma(float3 rgb, float alpha) {
    float3 _38;
    if (alpha > 0.0f) {
        float3 param = min(rgb / alpha.xxx, 1.0f.xxx);
        _38 = spineLinear(param) * alpha;
    }
    else {
        float3 param_1 = rgb;
        _38 = spineLinear(param_1);
    }
    return _38;
}

void vert_main() {
    v_light = a_light;
    v_dark = a_dark;
    float3 param = v_dark.xyz;
    float param_1 = v_light.w;
    float3 _77 = spineLinearPma(param, param_1);
    v_dark.x = _77.x;
    v_dark.y = _77.y;
    v_dark.z = _77.z;
    float3 param_2 = v_light.xyz;
    float param_3 = v_light.w;
    float3 _93 = spineLinearPma(param_2, param_3);
    v_light.x = _93.x;
    v_light.y = _93.y;
    v_light.z = _93.z;
    v_light.w *= (1.0f - v_dark.w);
    v_textureCoords = a_textureCoords;
    gl_Position = mul(a_position, _122_u_projection);
    v_position = gl_Position.xyw;
}

SPIRV_Cross_Output main(SPIRV_Cross_Input stage_input) {
    a_light = stage_input.a_light;
    a_dark = stage_input.a_dark;
    a_textureCoords = stage_input.a_textureCoords;
    a_position = stage_input.a_position;
    vert_main();
    SPIRV_Cross_Output stage_output;
    stage_output.gl_Position = gl_Position;
    stage_output.v_light = v_light;
    stage_output.v_dark = v_dark;
    stage_output.v_textureCoords = v_textureCoords;
    stage_output.v_position = v_position;
    return stage_output;
}
