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
    row_major float4x4 _86_u_projection : packoffset(c0);
    float4 _86_u_viewport : packoffset(c4);
    float4 _86_u_clipMap : packoffset(c5);
    float4 _86_u_textureMap : packoffset(c6);
    float4 _86_u_flags : packoffset(c7);
};

Texture2D<float4> u_texture : register(t1);
SamplerState _u_texture_sampler : register(s1);

static float2 v_textureCoords;
static float4 v_light;
static float4 fragColor;
static float4 v_dark;

struct SPIRV_Cross_Input {
    float4 v_light : TEXCOORD0;
    float4 v_dark : TEXCOORD1;
    float2 v_textureCoords : TEXCOORD2;
};

struct SPIRV_Cross_Output {
    float4 fragColor : SV_Target0;
};

float mod(float x, float y) {
    return x - y * floor(x / y);
}

float2 mod(float2 x, float2 y) {
    return x - y * floor(x / y);
}

float3 mod(float3 x, float3 y) {
    return x - y * floor(x / y);
}

float4 mod(float4 x, float4 y) {
    return x - y * floor(x / y);
}

float clipRemap(float c, float perPixel) {
    return clamp(((c - _86_u_clipMap.x) / max(_86_u_clipMap.y, min(perPixel, 2.0f * min(c, 1.0f - c)))) + 0.5f, 0.0f, 1.0f);
}

float4 remapSource(float value, float alpha) {
    bool _inverse = mod(_86_u_clipMap.w, 2.0f) == 1.0f;
    float none = float(_inverse);
    float _123;
    if (_inverse) {
        _123 = alpha - value;
    }
    else {
        _123 = value;
    }
    float2 c = _123.xx + (float2(none, 1.0f - none) * (1.0f - alpha));
    float2 dx = ddx(c);
    float2 dy = ddy(c);
    float2 perPixel = sqrt((dx * dx) + (dy * dy));
    float param = c.x;
    float param_1 = perPixel.x;
    float over = clipRemap(param, param_1);
    float param_2 = c.y;
    float param_3 = perPixel.y;
    float full = clipRemap(param_2, param_3);
    float background = _86_u_clipMap.z;
    float param_4 = 1.0f - none;
    float param_5 = 0.0f;
    float range = clipRemap(param_4, param_5) - background;
    float _186;
    if (range != 0.0f) {
        _186 = min(1.0f - ((full - over) / range), 1.0f);
    }
    else {
        _186 = 0.0f;
    }
    float a = _186;
    return float4((over - ((1.0f - a) * background)).xxx, a);
}

float4 spineTint(inout float4 textureColor, float4 light, float4 dark, float pmaMode) {
    if (pmaMode == 2.0f) {
        float _36 = textureColor.w;
        float4 _38 = textureColor;
        float3 _40 = _38.xyz * _36;
        textureColor.x = _40.x;
        textureColor.y = _40.y;
        textureColor.z = _40.z;
    }
    return float4((((((textureColor.w - 1.0f) * min(pmaMode, 1.0f)) + 1.0f).xxx - textureColor.xyz) * dark.xyz) + (textureColor.xyz * light.xyz), textureColor.w * light.w);
}

void frag_main() {
    float4 texel = u_texture.Sample(_u_texture_sampler, v_textureCoords);
    if (_86_u_clipMap.w < 2.0f) {
        float alpha = texel.w * v_light.w;
        float4 _241;
        if (_86_u_clipMap.y > 0.0f) {
            float param = alpha;
            float param_1 = alpha;
            _241 = remapSource(param, param_1);
        }
        else {
            _241 = alpha.xxxx;
        }
        fragColor = _241;
        return;
    }
    float4 param_2 = texel;
    float4 param_3 = v_light;
    float4 param_4 = v_dark;
    float param_5 = _86_u_flags.x;
    float4 _266 = spineTint(param_2, param_3, param_4, param_5);
    float4 color = _266;
    float luminance = dot(color.xyz, float3(0.2125000059604644775390625f, 0.7153999805450439453125f, 0.07209999859333038330078125f));
    if (_86_u_clipMap.y > 0.0f) {
        float param_6 = luminance;
        float param_7 = color.w;
        fragColor = remapSource(param_6, param_7);
    }
    else {
        float _291;
        if (_86_u_clipMap.w == 3.0f) {
            _291 = color.w - luminance;
        }
        else {
            _291 = luminance;
        }
        fragColor = float4(_291.xxx, color.w);
    }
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
