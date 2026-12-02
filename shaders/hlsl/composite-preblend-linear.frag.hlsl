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
    row_major float4x4 _207_u_projection : packoffset(c0);
    float4 _207_u_viewport : packoffset(c4);
    float4 _207_u_clipMap : packoffset(c5);
    float4 _207_u_textureMap : packoffset(c6);
    float4 _207_u_flags : packoffset(c7);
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
        float _41 = textureColor.w;
        float4 _42 = textureColor;
        float3 _44 = _42.xyz * _41;
        textureColor.x = _44.x;
        textureColor.y = _44.y;
        textureColor.z = _44.z;
    }
    return float4((((((textureColor.w - 1.0f) * min(pmaMode, 1.0f)) + 1.0f).xxx - textureColor.xyz) * dark.xyz) + (textureColor.xyz * light.xyz), textureColor.w * light.w);
}

float3 spineSrgb(float3 c) {
    return max((pow(c, 0.4166666567325592041015625f.xxx) * 1.05499994754791259765625f) - 0.054999999701976776123046875f.xxx, 0.0f.xxx);
}

float4 spineSrgbPma(float4 color) {
    float4 _162;
    if (color.w > 0.0f) {
        float3 param = min(color.xyz / color.w.xxx, 1.0f.xxx);
        _162 = float4(spineSrgb(param) * color.w, color.w);
    }
    else {
        float3 param_1 = color.xyz;
        _162 = float4(spineSrgb(param_1), 0.0f);
    }
    return _162;
}

float4 spinePreblend(inout float4 color, float preblend) {
    if (preblend == 4.0f) {
        float _92 = color.w;
        float4 _96 = color;
        float3 _99 = _96.xyz + ((1.0f - _92) * 0.5f).xxx;
        color.x = _99.x;
        color.y = _99.y;
        color.z = _99.z;
    }
    else {
        if (preblend == 3.0f) {
            float _113 = color.w;
            float4 _114 = color;
            float3 _117 = _113.xxx - _114.xyz;
            color.x = _117.x;
            color.y = _117.y;
            color.z = _117.z;
        }
        else {
            if (preblend == 2.0f) {
                float _130 = color.w;
                float4 _132 = color;
                float3 _135 = _132.xyz + (1.0f - _130).xxx;
                color.x = _135.x;
                color.y = _135.y;
                color.z = _135.z;
            }
        }
    }
    return color;
}

void frag_main() {
    float2 coords = v_textureCoords;
    float2 clipCoords = (coords * _207_u_clipMap.xy) + _207_u_clipMap.zw;
    float4 param = u_texture.Sample(_u_texture_sampler, coords);
    float4 param_1 = v_light;
    float4 param_2 = v_dark;
    float param_3 = _207_u_flags.x;
    float4 _241 = spineTint(param, param_1, param_2, param_3);
    fragColor = _241;
    fragColor *= u_clip.Sample(_u_clip_sampler, clipCoords).x;
    if (_207_u_flags.y == 4.0f) {
        float4 param_4 = fragColor;
        fragColor = spineSrgbPma(param_4);
    }
    float4 param_5 = fragColor;
    float param_6 = _207_u_flags.y;
    float4 _262 = spinePreblend(param_5, param_6);
    fragColor = _262;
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
