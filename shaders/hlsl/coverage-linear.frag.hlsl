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
    row_major float4x4 _146_u_projection : packoffset(c0);
    float4 _146_u_viewport : packoffset(c4);
    float4 _146_u_clipMap : packoffset(c5);
    float4 _146_u_textureMap : packoffset(c6);
    float4 _146_u_flags : packoffset(c7);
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
    return clamp(((c - _146_u_clipMap.x) / max(_146_u_clipMap.y, min(perPixel, 2.0f * min(c, 1.0f - c)))) + 0.5f, 0.0f, 1.0f);
}

float4 remapSource(float value, float alpha) {
    bool _inverse = mod(_146_u_clipMap.w, 2.0f) == 1.0f;
    float none = float(_inverse);
    float _182;
    if (_inverse) {
        _182 = alpha - value;
    }
    else {
        _182 = value;
    }
    float2 c = _182.xx + (float2(none, 1.0f - none) * (1.0f - alpha));
    float2 dx = ddx(c);
    float2 dy = ddy(c);
    float2 perPixel = sqrt((dx * dx) + (dy * dy));
    float param = c.x;
    float param_1 = perPixel.x;
    float over = clipRemap(param, param_1);
    float param_2 = c.y;
    float param_3 = perPixel.y;
    float full = clipRemap(param_2, param_3);
    float background = _146_u_clipMap.z;
    float param_4 = 1.0f - none;
    float param_5 = 0.0f;
    float range = clipRemap(param_4, param_5) - background;
    float _245;
    if (range != 0.0f) {
        _245 = min(1.0f - ((full - over) / range), 1.0f);
    }
    else {
        _245 = 0.0f;
    }
    float a = _245;
    return float4((over - ((1.0f - a) * background)).xxx, a);
}

float4 spineTint(inout float4 textureColor, float4 light, float4 dark, float pmaMode) {
    if (pmaMode == 2.0f) {
        float _46 = textureColor.w;
        float4 _47 = textureColor;
        float3 _49 = _47.xyz * _46;
        textureColor.x = _49.x;
        textureColor.y = _49.y;
        textureColor.z = _49.z;
    }
    return float4((((((textureColor.w - 1.0f) * min(pmaMode, 1.0f)) + 1.0f).xxx - textureColor.xyz) * dark.xyz) + (textureColor.xyz * light.xyz), textureColor.w * light.w);
}

float3 spineSrgb(float3 c) {
    return max((pow(c, 0.4166666567325592041015625f.xxx) * 1.05499994754791259765625f) - 0.054999999701976776123046875f.xxx, 0.0f.xxx);
}

float4 spineSrgbPma(float4 color) {
    float4 _108;
    if (color.w > 0.0f) {
        float3 param = min(color.xyz / color.w.xxx, 1.0f.xxx);
        _108 = float4(spineSrgb(param) * color.w, color.w);
    }
    else {
        float3 param_1 = color.xyz;
        _108 = float4(spineSrgb(param_1), 0.0f);
    }
    return _108;
}

void frag_main() {
    float4 texel = u_texture.Sample(_u_texture_sampler, v_textureCoords);
    if (_146_u_clipMap.w < 2.0f) {
        float alpha = texel.w * v_light.w;
        float4 _300;
        if (_146_u_clipMap.y > 0.0f) {
            float param = alpha;
            float param_1 = alpha;
            _300 = remapSource(param, param_1);
        }
        else {
            _300 = alpha.xxxx;
        }
        fragColor = _300;
        return;
    }
    float4 param_2 = texel;
    float4 param_3 = v_light;
    float4 param_4 = v_dark;
    float param_5 = _146_u_flags.x;
    float4 _325 = spineTint(param_2, param_3, param_4, param_5);
    float4 color = _325;
    float4 param_6 = color;
    color = spineSrgbPma(param_6);
    float luminance = dot(color.xyz, float3(0.2125000059604644775390625f, 0.7153999805450439453125f, 0.07209999859333038330078125f));
    if (_146_u_clipMap.y > 0.0f) {
        float param_7 = luminance;
        float param_8 = color.w;
        fragColor = remapSource(param_7, param_8);
    }
    else {
        float _353;
        if (_146_u_clipMap.w == 3.0f) {
            _353 = color.w - luminance;
        }
        else {
            _353 = luminance;
        }
        fragColor = float4(_353.xxx, color.w);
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
