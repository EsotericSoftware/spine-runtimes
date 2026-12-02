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
    row_major float4x4 _252_u_projection : packoffset(c0);
    float4 _252_u_viewport : packoffset(c4);
    float4 _252_u_clipMap : packoffset(c5);
    float4 _252_u_textureMap : packoffset(c6);
    float4 _252_u_flags : packoffset(c7);
};

Texture2D<float4> u_texture : register(t1);
SamplerState _u_texture_sampler : register(s1);
Texture2D<float4> u_clip : register(t2);
SamplerState _u_clip_sampler : register(s2);

static float4 fragColor;
static float2 v_textureCoords;
static float4 v_light;
static float4 v_dark;
static float3 v_position;

struct SPIRV_Cross_Input {
    float4 v_light : TEXCOORD0;
    float4 v_dark : TEXCOORD1;
    float2 v_textureCoords : TEXCOORD2;
    float3 v_position : TEXCOORD3;
};

struct SPIRV_Cross_Output {
    float4 fragColor : SV_Target0;
};

float4 spineTint(inout float4 textureColor, float4 light, float4 dark, float pmaMode) {
    if (pmaMode == 2.0f) {
        float _53 = textureColor.w;
        float4 _54 = textureColor;
        float3 _56 = _54.xyz * _53;
        textureColor.x = _56.x;
        textureColor.y = _56.y;
        textureColor.z = _56.z;
    }
    return float4((((((textureColor.w - 1.0f) * min(pmaMode, 1.0f)) + 1.0f).xxx - textureColor.xyz) * dark.xyz) + (textureColor.xyz * light.xyz), textureColor.w * light.w);
}

float2 spineWindow(float3 position, float4 viewport) {
    return ((position.xy / position.z.xx) * viewport.zw) + viewport.xy;
}

float2 spineClipCoords(float3 position, float4 viewport, float4 clipMap) {
    float3 param = position;
    float4 param_1 = viewport;
    return (spineWindow(param, param_1) * clipMap.xy) + clipMap.zw;
}

float3 spineSrgb(float3 c) {
    return max((pow(c, 0.4166666567325592041015625f.xxx) * 1.05499994754791259765625f) - 0.054999999701976776123046875f.xxx, 0.0f.xxx);
}

float4 spineSrgbPma(float4 color) {
    float4 _201;
    if (color.w > 0.0f) {
        float3 param = min(color.xyz / color.w.xxx, 1.0f.xxx);
        _201 = float4(spineSrgb(param) * color.w, color.w);
    }
    else {
        float3 param_1 = color.xyz;
        _201 = float4(spineSrgb(param_1), 0.0f);
    }
    return _201;
}

float4 spinePreblend(inout float4 color, float preblend) {
    if (preblend == 4.0f) {
        float _131 = color.w;
        float4 _135 = color;
        float3 _138 = _135.xyz + ((1.0f - _131) * 0.5f).xxx;
        color.x = _138.x;
        color.y = _138.y;
        color.z = _138.z;
    }
    else {
        if (preblend == 3.0f) {
            float _152 = color.w;
            float4 _153 = color;
            float3 _156 = _152.xxx - _153.xyz;
            color.x = _156.x;
            color.y = _156.y;
            color.z = _156.z;
        }
        else {
            if (preblend == 2.0f) {
                float _169 = color.w;
                float4 _171 = color;
                float3 _174 = _171.xyz + (1.0f - _169).xxx;
                color.x = _174.x;
                color.y = _174.y;
                color.z = _174.z;
            }
        }
    }
    return color;
}

void frag_main() {
    float4 param = u_texture.Sample(_u_texture_sampler, v_textureCoords);
    float4 param_1 = v_light;
    float4 param_2 = v_dark;
    float param_3 = _252_u_flags.x;
    float4 _264 = spineTint(param, param_1, param_2, param_3);
    fragColor = _264;
    float3 param_4 = v_position;
    float4 param_5 = _252_u_viewport;
    float4 param_6 = _252_u_clipMap;
    fragColor *= u_clip.Sample(_u_clip_sampler, spineClipCoords(param_4, param_5, param_6)).x;
    if (_252_u_flags.y == 4.0f) {
        float4 param_7 = fragColor;
        fragColor = spineSrgbPma(param_7);
    }
    float4 param_8 = fragColor;
    float param_9 = _252_u_flags.y;
    float4 _298 = spinePreblend(param_8, param_9);
    fragColor = _298;
}

SPIRV_Cross_Output main(SPIRV_Cross_Input stage_input) {
    v_textureCoords = stage_input.v_textureCoords;
    v_light = stage_input.v_light;
    v_dark = stage_input.v_dark;
    v_position = stage_input.v_position;
    frag_main();
    SPIRV_Cross_Output stage_output;
    stage_output.fragColor = fragColor;
    return stage_output;
}
