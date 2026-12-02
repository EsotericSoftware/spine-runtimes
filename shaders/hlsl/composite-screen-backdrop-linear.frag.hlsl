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
    row_major float4x4 _765_u_projection : packoffset(c0);
    float4 _765_u_viewport : packoffset(c4);
    float4 _765_u_clipMap : packoffset(c5);
    float4 _765_u_textureMap : packoffset(c6);
    float4 _765_u_flags : packoffset(c7);
};

Texture2D<float4> u_texture : register(t1);
SamplerState _u_texture_sampler : register(s1);
Texture2D<float4> u_clip : register(t2);
SamplerState _u_clip_sampler : register(s2);
Texture2D<float4> u_paint : register(t3);
SamplerState _u_paint_sampler : register(s3);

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
        float _88 = textureColor.w;
        float4 _89 = textureColor;
        float3 _91 = _89.xyz * _88;
        textureColor.x = _91.x;
        textureColor.y = _91.y;
        textureColor.z = _91.z;
    }
    return float4((((((textureColor.w - 1.0f) * min(pmaMode, 1.0f)) + 1.0f).xxx - textureColor.xyz) * dark.xyz) + (textureColor.xyz * light.xyz), textureColor.w * light.w);
}

float spineCoverage(float4 color) {
    return max(max(color.x, color.y), max(color.z, color.w));
}

float3 spineSrgb(float3 c) {
    return max((pow(c, 0.4166666567325592041015625f.xxx) * 1.05499994754791259765625f) - 0.054999999701976776123046875f.xxx, 0.0f.xxx);
}

float3 spineColorBurn(float3 d, float3 s) {
    return 1.0f.xxx - min((1.0f.xxx - d) / max(s, 9.9999997473787516355514526367188e-05f.xxx), 1.0f.xxx);
}

float3 spineColorDodge(float3 d, float3 s) {
    return min(d / max(1.0f.xxx - s, 9.9999997473787516355514526367188e-05f.xxx), 1.0f.xxx);
}

float3 spineHardLight(float3 d, float3 s) {
    return lerp((s * 2.0f) * d, 1.0f.xxx - (((1.0f.xxx - s) * 2.0f) * (1.0f.xxx - d)), step(0.5f.xxx, s));
}

float spineSaturation(float3 color) {
    return max(max(color.x, color.y), color.z) - min(min(color.x, color.y), color.z);
}

float3 spineSetSaturation(float3 color, float saturation) {
    float low = min(min(color.x, color.y), color.z);
    float high = max(max(color.x, color.y), color.z);
    float3 _288;
    if (high > low) {
        _288 = (color - low.xxx) * (saturation / (high - low));
    }
    else {
        _288 = 0.0f.xxx;
    }
    return _288;
}

float spineLuminosity(float3 color) {
    return dot(color, float3(0.300000011920928955078125f, 0.589999973773956298828125f, 0.10999999940395355224609375f));
}

float3 spineSetLuminosity(inout float3 color, float luminosity) {
    float3 param = color;
    color += (luminosity - spineLuminosity(param)).xxx;
    float low = min(min(color.x, color.y), color.z);
    float high = max(max(color.x, color.y), color.z);
    if (low < 0.0f) {
        color = luminosity.xxx + ((color - luminosity.xxx) * (luminosity / (luminosity - low)));
    }
    if (high > 1.0f) {
        color = luminosity.xxx + ((color - luminosity.xxx) * ((1.0f - luminosity) / (high - luminosity)));
    }
    return color;
}

float3 spineBlendColor(float3 d, inout float3 s, float mode, float amount) {
    if (mode < 15.0f) {
        if (mode == 10.0f) {
            bool3 _371 = (dot(s, 1.0f.xxx) < dot(d, 1.0f.xxx)).xxx;
            return float3(_371.x ? s.x : d.x, _371.y ? s.y : d.y, _371.z ? s.z : d.z);
        }
        if (mode == 11.0f) {
            float3 param = d;
            float3 param_1 = (s * amount) + (1.0f - amount).xxx;
            return spineColorBurn(param, param_1);
        }
        if (mode == 12.0f) {
            bool3 _403 = (dot(d, 1.0f.xxx) > dot(s, 1.0f.xxx)).xxx;
            return float3(_403.x ? d.x : s.x, _403.y ? d.y : s.y, _403.z ? d.z : s.z);
        }
        if (mode == 13.0f) {
            float3 param_2 = d;
            float3 param_3 = s * amount;
            return spineColorDodge(param_2, param_3);
        }
        float3 param_4 = s;
        float3 param_5 = d;
        return spineHardLight(param_4, param_5);
    }
    if (mode < 19.0f) {
        if (mode == 15.0f) {
            return lerp(d - (((1.0f.xxx - (s * 2.0f)) * d) * (1.0f.xxx - d)), d + (((s * 2.0f) - 1.0f.xxx) * (sqrt(d) - d)), step(0.5f.xxx, s));
        }
        if (mode == 16.0f) {
            float3 param_6 = d;
            float3 param_7 = s;
            return spineHardLight(param_6, param_7);
        }
        if (mode == 17.0f) {
            s = (s * amount) + (0.5f * (1.0f - amount)).xxx;
            float3 param_8 = d;
            float3 param_9 = s * 2.0f;
            float3 param_10 = d;
            float3 param_11 = (s * 2.0f) - 1.0f.xxx;
            return lerp(spineColorBurn(param_8, param_9), spineColorDodge(param_10, param_11), step(0.5f.xxx, s));
        }
        return clamp(d + (((s * 2.0f) - 1.0f.xxx) * amount), 0.0f.xxx, 1.0f.xxx);
    }
    if (mode < 23.0f) {
        if (mode == 19.0f) {
            s = (s * amount) + (0.5f * (1.0f - amount)).xxx;
            return lerp(min(d, s * 2.0f), max(d, (s * 2.0f) - 1.0f.xxx), step(0.5f.xxx, s));
        }
        if (mode == 20.0f) {
            if (amount < 1.0f) {
                return clamp((d - ((1.0f.xxx - s) * amount)) / (1.0f - amount).xxx, 0.0f.xxx, 1.0f.xxx);
            }
            return step(0.998039186000823974609375f.xxx, d + s);
        }
        if (mode == 21.0f) {
            return abs(d - (s * amount));
        }
        s = (s * amount) + (1.0f - amount).xxx;
        return lerp(1.0f.xxx, min(d / max(s, 9.9999997473787516355514526367188e-05f.xxx), 1.0f.xxx), step(9.9999997473787516355514526367188e-05f.xxx, s));
    }
    if (mode == 23.0f) {
        float3 param_12 = d;
        float3 param_13 = s;
        float param_14 = spineSaturation(param_12);
        float3 param_15 = d;
        float3 param_16 = spineSetSaturation(param_13, param_14);
        float param_17 = spineLuminosity(param_15);
        float3 _627 = spineSetLuminosity(param_16, param_17);
        return _627;
    }
    if (mode == 24.0f) {
        float3 param_18 = s;
        float3 param_19 = d;
        float param_20 = spineSaturation(param_18);
        float3 param_21 = d;
        float3 param_22 = spineSetSaturation(param_19, param_20);
        float param_23 = spineLuminosity(param_21);
        float3 _646 = spineSetLuminosity(param_22, param_23);
        return _646;
    }
    if (mode == 25.0f) {
        float3 param_24 = d;
        float3 param_25 = s;
        float param_26 = spineLuminosity(param_24);
        float3 _659 = spineSetLuminosity(param_25, param_26);
        return _659;
    }
    float3 param_27 = s;
    float3 param_28 = d;
    float param_29 = spineLuminosity(param_27);
    float3 _667 = spineSetLuminosity(param_28, param_29);
    return _667;
}

float3 spineLinear(float3 c) {
    return c * ((c * ((c * 0.305306017398834228515625f) + 0.6821711063385009765625f.xxx)) + 0.01252287812530994415283203125f.xxx);
}

float4 spineBlend(float4 layer, float4 backdrop, float mode, float amount) {
    float4 param = layer;
    float sa = spineCoverage(param);
    float4 param_1 = backdrop;
    float da = spineCoverage(param_1);
    float3 _694;
    if (sa > 0.0f) {
        _694 = layer.xyz / sa.xxx;
    }
    else {
        _694 = 0.0f.xxx;
    }
    float3 s = _694;
    float3 _707;
    if (da > 0.0f) {
        _707 = backdrop.xyz / da.xxx;
    }
    else {
        _707 = 0.0f.xxx;
    }
    float3 d = _707;
    float3 param_2 = d;
    float3 param_3 = s;
    float3 param_4 = spineSrgb(param_2);
    float3 param_5 = spineSrgb(param_3);
    float param_6 = abs(mode);
    float param_7 = amount;
    float3 _731 = spineBlendColor(param_4, param_5, param_6, param_7);
    float3 param_8 = _731;
    float3 color = spineLinear(param_8);
    color *= (sa * da);
    if (mode < 0.0f) {
        color += (layer.xyz * (1.0f - da));
    }
    return float4(color, sa);
}

void frag_main() {
    float3 param = v_position;
    float4 param_1 = _765_u_viewport;
    float2 window = spineWindow(param, param_1);
    float2 coords = (window * _765_u_textureMap.xy) + _765_u_textureMap.zw;
    float2 clipCoords = (window * _765_u_clipMap.xy) + _765_u_clipMap.zw;
    float4 param_2 = u_texture.Sample(_u_texture_sampler, coords);
    float4 param_3 = v_light;
    float4 param_4 = v_dark;
    float param_5 = _765_u_flags.x;
    float4 _819 = spineTint(param_2, param_3, param_4, param_5);
    fragColor = _819;
    fragColor *= u_clip.Sample(_u_clip_sampler, clipCoords).x;
    float4 param_6 = fragColor;
    float4 param_7 = u_paint.Sample(_u_paint_sampler, coords);
    float param_8 = _765_u_flags.y;
    float param_9 = _765_u_flags.z;
    fragColor = spineBlend(param_6, param_7, param_8, param_9);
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
