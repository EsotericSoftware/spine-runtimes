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
    row_major float4x4 _147_u_projection : packoffset(c0);
    float4 _147_u_viewport : packoffset(c4);
    float4 _147_u_clipMap : packoffset(c5);
    float4 _147_u_textureMap : packoffset(c6);
    float4 _147_u_flags : packoffset(c7);
};

Texture2D<float4> u_texture : register(t1);
SamplerState _u_texture_sampler : register(s1);
Texture2D<float4> u_clip : register(t2);
SamplerState _u_clip_sampler : register(s2);

static float2 v_textureCoords;
static float4 fragColor;
static float4 v_light;
static float4 v_dark;

struct SPIRV_Cross_Input {
    float4 v_light : TEXCOORD0;
    float4 v_dark : TEXCOORD1;
    float2 v_textureCoords : TEXCOORD2;
};

struct SPIRV_Cross_Output {
    float4 fragColor : SV_Target0;
};

float4 spineTint(inout float4 textureColor, float4 light, float4 dark, float pmaMode) {
    if (pmaMode == 2.0f) {
        float _31 = textureColor.w;
        float4 _33 = textureColor;
        float3 _35 = _33.xyz * _31;
        textureColor.x = _35.x;
        textureColor.y = _35.y;
        textureColor.z = _35.z;
    }
    return float4((((((textureColor.w - 1.0f) * min(pmaMode, 1.0f)) + 1.0f).xxx - textureColor.xyz) * dark.xyz) + (textureColor.xyz * light.xyz), textureColor.w * light.w);
}

float4 spinePreblend(inout float4 color, float preblend) {
    if (preblend == 4.0f) {
        float _83 = color.w;
        float4 _87 = color;
        float3 _90 = _87.xyz + ((1.0f - _83) * 0.5f).xxx;
        color.x = _90.x;
        color.y = _90.y;
        color.z = _90.z;
    }
    else {
        if (preblend == 3.0f) {
            float _104 = color.w;
            float4 _105 = color;
            float3 _108 = _104.xxx - _105.xyz;
            color.x = _108.x;
            color.y = _108.y;
            color.z = _108.z;
        }
        else {
            if (preblend == 2.0f) {
                float _121 = color.w;
                float4 _123 = color;
                float3 _126 = _123.xyz + (1.0f - _121).xxx;
                color.x = _126.x;
                color.y = _126.y;
                color.z = _126.z;
            }
        }
    }
    return color;
}

void frag_main() {
    float2 coords = v_textureCoords;
    float2 clipCoords = (coords * _147_u_clipMap.xy) + _147_u_clipMap.zw;
    float4 param = u_texture.Sample(_u_texture_sampler, coords);
    float4 param_1 = v_light;
    float4 param_2 = v_dark;
    float param_3 = _147_u_flags.x;
    float4 _181 = spineTint(param, param_1, param_2, param_3);
    fragColor = _181;
    fragColor *= u_clip.Sample(_u_clip_sampler, clipCoords).x;
    float4 param_4 = fragColor;
    float param_5 = _147_u_flags.y;
    float4 _194 = spinePreblend(param_4, param_5);
    fragColor = _194;
}

SPIRV_Cross_Output main(SPIRV_Cross_Input stage_input) {
    v_textureCoords = stage_input.v_textureCoords;
    v_light = stage_input.v_light;
    v_dark = stage_input.v_dark;
    frag_main();
    SPIRV_Cross_Output stage_output;
    stage_output.fragColor = fragColor;
    return stage_output;
}
