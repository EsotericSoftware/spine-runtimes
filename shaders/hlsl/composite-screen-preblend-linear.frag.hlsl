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
    row_major float4x4 _223_u_projection : packoffset(c0);
    float4 _223_u_viewport : packoffset(c4);
    float4 _223_u_clipMap : packoffset(c5);
    float4 _223_u_textureMap : packoffset(c6);
    float4 _223_u_flags : packoffset(c7);
};

Texture2D<float4> u_texture : register(t1);
SamplerState _u_texture_sampler : register(s1);
Texture2D<float4> u_clip : register(t2);
SamplerState _u_clip_sampler : register(s2);

static float3 v_position;
static float4 fragColor;
static float4 v_light;
static float4 v_dark;

struct SPIRV_Cross_Input {
    float4 v_light : TEXCOORD0;
    float4 v_dark : TEXCOORD1;
    float3 v_position : TEXCOORD2;
};

struct SPIRV_Cross_Output {
    float4 fragColor : SV_Target0;
};

float2 spineWindow(float3 position, float4 viewport) {
    return ((position.xy / position.z.xx) * viewport.zw) + viewport.xy;
}

float4 spineTint(inout float4 textureColor, float4 light, float4 dark, float pmaMode) {
    if (pmaMode == 2.0f) {
        float _47 = textureColor.w;
        float4 _48 = textureColor;
        float3 _50 = _48.xyz * _47;
        textureColor.x = _50.x;
        textureColor.y = _50.y;
        textureColor.z = _50.z;
    }
    return float4((((((textureColor.w - 1.0f) * min(pmaMode, 1.0f)) + 1.0f).xxx - textureColor.xyz) * dark.xyz) + (textureColor.xyz * light.xyz), textureColor.w * light.w);
}

float3 spineSrgb(float3 c) {
    return max((pow(c, 0.4166666567325592041015625f.xxx) * 1.05499994754791259765625f) - 0.054999999701976776123046875f.xxx, 0.0f.xxx);
}

float4 spineSrgbPma(float4 color) {
    float4 _182;
    if (color.w > 0.0f) {
        float3 param = min(color.xyz / color.w.xxx, 1.0f.xxx);
        _182 = float4(spineSrgb(param) * color.w, color.w);
    }
    else {
        float3 param_1 = color.xyz;
        _182 = float4(spineSrgb(param_1), 0.0f);
    }
    return _182;
}

float4 spinePreblend(inout float4 color, float preblend) {
    if (preblend == 4.0f) {
        float _112 = color.w;
        float4 _116 = color;
        float3 _119 = _116.xyz + ((1.0f - _112) * 0.5f).xxx;
        color.x = _119.x;
        color.y = _119.y;
        color.z = _119.z;
    }
    else {
        if (preblend == 3.0f) {
            float _133 = color.w;
            float4 _134 = color;
            float3 _137 = _133.xxx - _134.xyz;
            color.x = _137.x;
            color.y = _137.y;
            color.z = _137.z;
        }
        else {
            if (preblend == 2.0f) {
                float _150 = color.w;
                float4 _152 = color;
                float3 _155 = _152.xyz + (1.0f - _150).xxx;
                color.x = _155.x;
                color.y = _155.y;
                color.z = _155.z;
            }
        }
    }
    return color;
}

void frag_main() {
    float3 param = v_position;
    float4 param_1 = _223_u_viewport;
    float2 window = spineWindow(param, param_1);
    float2 coords = (window * _223_u_textureMap.xy) + _223_u_textureMap.zw;
    float2 clipCoords = (window * _223_u_clipMap.xy) + _223_u_clipMap.zw;
    float4 param_2 = u_texture.Sample(_u_texture_sampler, coords);
    float4 param_3 = v_light;
    float4 param_4 = v_dark;
    float param_5 = _223_u_flags.x;
    float4 _277 = spineTint(param_2, param_3, param_4, param_5);
    fragColor = _277;
    fragColor *= u_clip.Sample(_u_clip_sampler, clipCoords).x;
    if (_223_u_flags.y == 4.0f) {
        float4 param_6 = fragColor;
        fragColor = spineSrgbPma(param_6);
    }
    float4 param_7 = fragColor;
    float param_8 = _223_u_flags.y;
    float4 _298 = spinePreblend(param_7, param_8);
    fragColor = _298;
}

SPIRV_Cross_Output main(SPIRV_Cross_Input stage_input) {
    v_position = stage_input.v_position;
    v_light = stage_input.v_light;
    v_dark = stage_input.v_dark;
    frag_main();
    SPIRV_Cross_Output stage_output;
    stage_output.fragColor = fragColor;
    return stage_output;
}
