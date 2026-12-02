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

struct Uniforms {
    u_projection: mat4x4<f32>,
    u_viewport: vec4<f32>,
    u_clipMap: vec4<f32>,
    u_textureMap: vec4<f32>,
    u_flags: vec4<f32>,
}

var<private> v_position_1: vec3<f32>;
@group(0) @binding(0) 
var<uniform> unnamed: Uniforms;
var<private> fragColor: vec4<f32>;
@group(0) @binding(2) 
var u_texture_sampler: sampler;
@group(0) @binding(1) 
var u_texture_image: texture_2d<f32>;
var<private> v_light_1: vec4<f32>;
var<private> v_dark_1: vec4<f32>;
@group(0) @binding(4) 
var u_clip_sampler: sampler;
@group(0) @binding(3) 
var u_clip_image: texture_2d<f32>;
@group(0) @binding(6) 
var u_paint_sampler: sampler;
@group(0) @binding(5) 
var u_paint_image: texture_2d<f32>;

fn spineLuminosity_u0028_vf3_u003b(color: ptr<function, vec3<f32>>) -> f32 {
    let _e51 = (*color);
    return dot(_e51, vec3<f32>(0.3f, 0.59f, 0.11f));
}

fn spineSetLuminosity_u0028_vf3_u003b_f1_u003b(color_1: ptr<function, vec3<f32>>, luminosity: ptr<function, f32>) -> vec3<f32> {
    var param: vec3<f32>;
    var low: f32;
    var high: f32;

    let _e55 = (*luminosity);
    let _e56 = (*color_1);
    param = _e56;
    let _e57 = spineLuminosity_u0028_vf3_u003b((&param));
    let _e59 = (*color_1);
    (*color_1) = (_e59 + vec3((_e55 - _e57)));
    let _e63 = (*color_1)[0u];
    let _e65 = (*color_1)[1u];
    let _e68 = (*color_1)[2u];
    low = min(min(_e63, _e65), _e68);
    let _e71 = (*color_1)[0u];
    let _e73 = (*color_1)[1u];
    let _e76 = (*color_1)[2u];
    high = max(max(_e71, _e73), _e76);
    let _e78 = low;
    if (_e78 < 0f) {
        let _e80 = (*luminosity);
        let _e81 = (*color_1);
        let _e82 = (*luminosity);
        let _e85 = (*luminosity);
        let _e86 = (*luminosity);
        let _e87 = low;
        (*color_1) = (vec3(_e80) + ((_e81 - vec3(_e82)) * (_e85 / (_e86 - _e87))));
    }
    let _e93 = high;
    if (_e93 > 1f) {
        let _e95 = (*luminosity);
        let _e96 = (*color_1);
        let _e97 = (*luminosity);
        let _e100 = (*luminosity);
        let _e102 = high;
        let _e103 = (*luminosity);
        (*color_1) = (vec3(_e95) + ((_e96 - vec3(_e97)) * ((1f - _e100) / (_e102 - _e103))));
    }
    let _e109 = (*color_1);
    return _e109;
}

fn spineSetSaturation_u0028_vf3_u003b_f1_u003b(color_2: ptr<function, vec3<f32>>, saturation: ptr<function, f32>) -> vec3<f32> {
    var low_1: f32;
    var high_1: f32;
    var local: vec3<f32>;

    let _e56 = (*color_2)[0u];
    let _e58 = (*color_2)[1u];
    let _e61 = (*color_2)[2u];
    low_1 = min(min(_e56, _e58), _e61);
    let _e64 = (*color_2)[0u];
    let _e66 = (*color_2)[1u];
    let _e69 = (*color_2)[2u];
    high_1 = max(max(_e64, _e66), _e69);
    let _e71 = high_1;
    let _e72 = low_1;
    if (_e71 > _e72) {
        let _e74 = (*color_2);
        let _e75 = low_1;
        let _e78 = (*saturation);
        let _e79 = high_1;
        let _e80 = low_1;
        local = ((_e74 - vec3(_e75)) * (_e78 / (_e79 - _e80)));
    } else {
        local = vec3<f32>(0f, 0f, 0f);
    }
    let _e84 = local;
    return _e84;
}

fn spineSaturation_u0028_vf3_u003b(color_3: ptr<function, vec3<f32>>) -> f32 {
    let _e52 = (*color_3)[0u];
    let _e54 = (*color_3)[1u];
    let _e57 = (*color_3)[2u];
    let _e60 = (*color_3)[0u];
    let _e62 = (*color_3)[1u];
    let _e65 = (*color_3)[2u];
    return (max(max(_e52, _e54), _e57) - min(min(_e60, _e62), _e65));
}

fn spineHardLight_u0028_vf3_u003b_vf3_u003b(d: ptr<function, vec3<f32>>, s: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e52 = (*s);
    let _e54 = (*d);
    let _e56 = (*s);
    let _e60 = (*d);
    let _e66 = (*s);
    return mix(((_e52 * 2f) * _e54), (vec3(1f) - (((vec3(1f) - _e56) * 2f) * (vec3(1f) - _e60))), step(vec3(0.5f), _e66));
}

fn spineColorDodge_u0028_vf3_u003b_vf3_u003b(d_1: ptr<function, vec3<f32>>, s_1: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e52 = (*d_1);
    let _e53 = (*s_1);
    return min((_e52 / max((vec3(1f) - _e53), vec3(0.0001f))), vec3(1f));
}

fn spineColorBurn_u0028_vf3_u003b_vf3_u003b(d_2: ptr<function, vec3<f32>>, s_2: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e52 = (*d_2);
    let _e55 = (*s_2);
    return (vec3(1f) - min(((vec3(1f) - _e52) / max(_e55, vec3(0.0001f))), vec3(1f)));
}

fn spineBlendColor_u0028_vf3_u003b_vf3_u003b_f1_u003b_f1_u003b(d_3: ptr<function, vec3<f32>>, s_3: ptr<function, vec3<f32>>, mode: ptr<function, f32>, amount: ptr<function, f32>) -> vec3<f32> {
    var param_1: vec3<f32>;
    var param_2: vec3<f32>;
    var param_3: vec3<f32>;
    var param_4: vec3<f32>;
    var param_5: vec3<f32>;
    var param_6: vec3<f32>;
    var param_7: vec3<f32>;
    var param_8: vec3<f32>;
    var param_9: vec3<f32>;
    var param_10: vec3<f32>;
    var param_11: vec3<f32>;
    var param_12: vec3<f32>;
    var param_13: vec3<f32>;
    var param_14: vec3<f32>;
    var param_15: f32;
    var param_16: vec3<f32>;
    var param_17: vec3<f32>;
    var param_18: f32;
    var param_19: vec3<f32>;
    var param_20: vec3<f32>;
    var param_21: f32;
    var param_22: vec3<f32>;
    var param_23: vec3<f32>;
    var param_24: f32;
    var param_25: vec3<f32>;
    var param_26: vec3<f32>;
    var param_27: f32;
    var param_28: vec3<f32>;
    var param_29: vec3<f32>;
    var param_30: f32;

    let _e84 = (*mode);
    if (_e84 < 15f) {
        let _e86 = (*mode);
        if (_e86 == 10f) {
            let _e88 = (*s_3);
            let _e90 = (*d_3);
            let _e93 = (*s_3);
            let _e94 = (*d_3);
            return select(_e94, _e93, vec3((dot(_e88, vec3<f32>(1f, 1f, 1f)) < dot(_e90, vec3<f32>(1f, 1f, 1f)))));
        }
        let _e97 = (*mode);
        if (_e97 == 11f) {
            let _e99 = (*s_3);
            let _e100 = (*amount);
            let _e102 = (*amount);
            let _e106 = (*d_3);
            param_1 = _e106;
            param_2 = ((_e99 * _e100) + vec3((1f - _e102)));
            let _e107 = spineColorBurn_u0028_vf3_u003b_vf3_u003b((&param_1), (&param_2));
            return _e107;
        }
        let _e108 = (*mode);
        if (_e108 == 12f) {
            let _e110 = (*d_3);
            let _e112 = (*s_3);
            let _e115 = (*d_3);
            let _e116 = (*s_3);
            return select(_e116, _e115, vec3((dot(_e110, vec3<f32>(1f, 1f, 1f)) > dot(_e112, vec3<f32>(1f, 1f, 1f)))));
        }
        let _e119 = (*mode);
        if (_e119 == 13f) {
            let _e121 = (*s_3);
            let _e122 = (*amount);
            let _e124 = (*d_3);
            param_3 = _e124;
            param_4 = (_e121 * _e122);
            let _e125 = spineColorDodge_u0028_vf3_u003b_vf3_u003b((&param_3), (&param_4));
            return _e125;
        }
        let _e126 = (*s_3);
        param_5 = _e126;
        let _e127 = (*d_3);
        param_6 = _e127;
        let _e128 = spineHardLight_u0028_vf3_u003b_vf3_u003b((&param_5), (&param_6));
        return _e128;
    }
    let _e129 = (*mode);
    if (_e129 < 19f) {
        let _e131 = (*mode);
        if (_e131 == 15f) {
            let _e133 = (*d_3);
            let _e134 = (*s_3);
            let _e138 = (*d_3);
            let _e140 = (*d_3);
            let _e145 = (*d_3);
            let _e146 = (*s_3);
            let _e150 = (*d_3);
            let _e152 = (*d_3);
            let _e156 = (*s_3);
            return mix((_e133 - (((vec3(1f) - (_e134 * 2f)) * _e138) * (vec3(1f) - _e140))), (_e145 + (((_e146 * 2f) - vec3(1f)) * (sqrt(_e150) - _e152))), step(vec3(0.5f), _e156));
        }
        let _e160 = (*mode);
        if (_e160 == 16f) {
            let _e162 = (*d_3);
            param_7 = _e162;
            let _e163 = (*s_3);
            param_8 = _e163;
            let _e164 = spineHardLight_u0028_vf3_u003b_vf3_u003b((&param_7), (&param_8));
            return _e164;
        }
        let _e165 = (*mode);
        if (_e165 == 17f) {
            let _e167 = (*s_3);
            let _e168 = (*amount);
            let _e170 = (*amount);
            (*s_3) = ((_e167 * _e168) + vec3((0.5f * (1f - _e170))));
            let _e175 = (*s_3);
            let _e177 = (*d_3);
            param_9 = _e177;
            param_10 = (_e175 * 2f);
            let _e178 = spineColorBurn_u0028_vf3_u003b_vf3_u003b((&param_9), (&param_10));
            let _e179 = (*s_3);
            let _e183 = (*d_3);
            param_11 = _e183;
            param_12 = ((_e179 * 2f) - vec3(1f));
            let _e184 = spineColorDodge_u0028_vf3_u003b_vf3_u003b((&param_11), (&param_12));
            let _e185 = (*s_3);
            return mix(_e178, _e184, step(vec3(0.5f), _e185));
        }
        let _e189 = (*d_3);
        let _e190 = (*s_3);
        let _e194 = (*amount);
        return clamp((_e189 + (((_e190 * 2f) - vec3(1f)) * _e194)), vec3(0f), vec3(1f));
    }
    let _e200 = (*mode);
    if (_e200 < 23f) {
        let _e202 = (*mode);
        if (_e202 == 19f) {
            let _e204 = (*s_3);
            let _e205 = (*amount);
            let _e207 = (*amount);
            (*s_3) = ((_e204 * _e205) + vec3((0.5f * (1f - _e207))));
            let _e212 = (*d_3);
            let _e213 = (*s_3);
            let _e216 = (*d_3);
            let _e217 = (*s_3);
            let _e222 = (*s_3);
            return mix(min(_e212, (_e213 * 2f)), max(_e216, ((_e217 * 2f) - vec3(1f))), step(vec3(0.5f), _e222));
        }
        let _e226 = (*mode);
        if (_e226 == 20f) {
            let _e228 = (*amount);
            if (_e228 < 1f) {
                let _e230 = (*d_3);
                let _e231 = (*amount);
                let _e232 = (*s_3);
                let _e237 = (*amount);
                return clamp(((_e230 - ((vec3(1f) - _e232) * _e231)) / vec3((1f - _e237))), vec3(0f), vec3(1f));
            }
            let _e244 = (*d_3);
            let _e245 = (*s_3);
            return step(vec3(0.9980392f), (_e244 + _e245));
        }
        let _e249 = (*mode);
        if (_e249 == 21f) {
            let _e251 = (*d_3);
            let _e252 = (*s_3);
            let _e253 = (*amount);
            return abs((_e251 - (_e252 * _e253)));
        }
        let _e257 = (*s_3);
        let _e258 = (*amount);
        let _e260 = (*amount);
        (*s_3) = ((_e257 * _e258) + vec3((1f - _e260)));
        let _e264 = (*d_3);
        let _e265 = (*s_3);
        let _e271 = (*s_3);
        return mix(vec3<f32>(1f, 1f, 1f), min((_e264 / max(_e265, vec3(0.0001f))), vec3(1f)), step(vec3(0.0001f), _e271));
    }
    let _e275 = (*mode);
    if (_e275 == 23f) {
        let _e277 = (*d_3);
        param_13 = _e277;
        let _e278 = spineSaturation_u0028_vf3_u003b((&param_13));
        let _e279 = (*s_3);
        param_14 = _e279;
        param_15 = _e278;
        let _e280 = spineSetSaturation_u0028_vf3_u003b_f1_u003b((&param_14), (&param_15));
        let _e281 = (*d_3);
        param_16 = _e281;
        let _e282 = spineLuminosity_u0028_vf3_u003b((&param_16));
        param_17 = _e280;
        param_18 = _e282;
        let _e283 = spineSetLuminosity_u0028_vf3_u003b_f1_u003b((&param_17), (&param_18));
        return _e283;
    }
    let _e284 = (*mode);
    if (_e284 == 24f) {
        let _e286 = (*s_3);
        param_19 = _e286;
        let _e287 = spineSaturation_u0028_vf3_u003b((&param_19));
        let _e288 = (*d_3);
        param_20 = _e288;
        param_21 = _e287;
        let _e289 = spineSetSaturation_u0028_vf3_u003b_f1_u003b((&param_20), (&param_21));
        let _e290 = (*d_3);
        param_22 = _e290;
        let _e291 = spineLuminosity_u0028_vf3_u003b((&param_22));
        param_23 = _e289;
        param_24 = _e291;
        let _e292 = spineSetLuminosity_u0028_vf3_u003b_f1_u003b((&param_23), (&param_24));
        return _e292;
    }
    let _e293 = (*mode);
    if (_e293 == 25f) {
        let _e295 = (*d_3);
        param_25 = _e295;
        let _e296 = spineLuminosity_u0028_vf3_u003b((&param_25));
        let _e297 = (*s_3);
        param_26 = _e297;
        param_27 = _e296;
        let _e298 = spineSetLuminosity_u0028_vf3_u003b_f1_u003b((&param_26), (&param_27));
        return _e298;
    }
    let _e299 = (*s_3);
    param_28 = _e299;
    let _e300 = spineLuminosity_u0028_vf3_u003b((&param_28));
    let _e301 = (*d_3);
    param_29 = _e301;
    param_30 = _e300;
    let _e302 = spineSetLuminosity_u0028_vf3_u003b_f1_u003b((&param_29), (&param_30));
    return _e302;
}

fn spineCoverage_u0028_vf4_u003b(color_4: ptr<function, vec4<f32>>) -> f32 {
    let _e52 = (*color_4)[0u];
    let _e54 = (*color_4)[1u];
    let _e57 = (*color_4)[2u];
    let _e59 = (*color_4)[3u];
    return max(max(_e52, _e54), max(_e57, _e59));
}

fn spineBlend_u0028_vf4_u003b_vf4_u003b_f1_u003b_f1_u003b(layer: ptr<function, vec4<f32>>, backdrop: ptr<function, vec4<f32>>, mode_1: ptr<function, f32>, amount_1: ptr<function, f32>) -> vec4<f32> {
    var sa: f32;
    var param_31: vec4<f32>;
    var da: f32;
    var param_32: vec4<f32>;
    var s_4: vec3<f32>;
    var local_1: vec3<f32>;
    var d_4: vec3<f32>;
    var local_2: vec3<f32>;
    var color_5: vec3<f32>;
    var param_33: vec3<f32>;
    var param_34: vec3<f32>;
    var param_35: f32;
    var param_36: f32;

    let _e67 = (*layer);
    param_31 = _e67;
    let _e68 = spineCoverage_u0028_vf4_u003b((&param_31));
    sa = _e68;
    let _e69 = (*backdrop);
    param_32 = _e69;
    let _e70 = spineCoverage_u0028_vf4_u003b((&param_32));
    da = _e70;
    let _e71 = sa;
    if (_e71 > 0f) {
        let _e73 = (*layer);
        let _e75 = sa;
        local_1 = (_e73.xyz / vec3(_e75));
    } else {
        local_1 = vec3<f32>(0f, 0f, 0f);
    }
    let _e78 = local_1;
    s_4 = _e78;
    let _e79 = da;
    if (_e79 > 0f) {
        let _e81 = (*backdrop);
        let _e83 = da;
        local_2 = (_e81.xyz / vec3(_e83));
    } else {
        local_2 = vec3<f32>(0f, 0f, 0f);
    }
    let _e86 = local_2;
    d_4 = _e86;
    let _e87 = (*mode_1);
    let _e89 = d_4;
    param_33 = _e89;
    let _e90 = s_4;
    param_34 = _e90;
    param_35 = abs(_e87);
    let _e91 = (*amount_1);
    param_36 = _e91;
    let _e92 = spineBlendColor_u0028_vf3_u003b_vf3_u003b_f1_u003b_f1_u003b((&param_33), (&param_34), (&param_35), (&param_36));
    color_5 = _e92;
    let _e93 = sa;
    let _e94 = da;
    let _e96 = color_5;
    color_5 = (_e96 * (_e93 * _e94));
    let _e98 = (*mode_1);
    if (_e98 < 0f) {
        let _e100 = da;
        let _e102 = (*layer);
        let _e105 = color_5;
        color_5 = (_e105 + (_e102.xyz * (1f - _e100)));
    }
    let _e107 = color_5;
    let _e108 = sa;
    return vec4<f32>(_e107.x, _e107.y, _e107.z, _e108);
}

fn spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b(textureColor: ptr<function, vec4<f32>>, light: ptr<function, vec4<f32>>, dark: ptr<function, vec4<f32>>, pmaMode: ptr<function, f32>) -> vec4<f32> {
    let _e54 = (*pmaMode);
    if (_e54 == 2f) {
        let _e57 = (*textureColor)[3u];
        let _e58 = (*textureColor);
        let _e60 = (_e58.xyz * _e57);
        (*textureColor)[0u] = _e60.x;
        (*textureColor)[1u] = _e60.y;
        (*textureColor)[2u] = _e60.z;
    }
    let _e68 = (*textureColor)[3u];
    let _e70 = (*pmaMode);
    let _e74 = (*textureColor);
    let _e78 = (*dark);
    let _e81 = (*textureColor);
    let _e83 = (*light);
    let _e86 = (((vec3((((_e68 - 1f) * min(_e70, 1f)) + 1f)) - _e74.xyz) * _e78.xyz) + (_e81.xyz * _e83.xyz));
    let _e88 = (*textureColor)[3u];
    let _e90 = (*light)[3u];
    return vec4<f32>(_e86.x, _e86.y, _e86.z, (_e88 * _e90));
}

fn spineWindow_u0028_vf3_u003b_vf4_u003b(position: ptr<function, vec3<f32>>, viewport: ptr<function, vec4<f32>>) -> vec2<f32> {
    let _e52 = (*position);
    let _e55 = (*position)[2u];
    let _e58 = (*viewport);
    let _e61 = (*viewport);
    return (((_e52.xy / vec2(_e55)) * _e58.zw) + _e61.xy);
}

fn main_1() {
    var window: vec2<f32>;
    var param_37: vec3<f32>;
    var param_38: vec4<f32>;
    var coords: vec2<f32>;
    var clipCoords: vec2<f32>;
    var param_39: vec4<f32>;
    var param_40: vec4<f32>;
    var param_41: vec4<f32>;
    var param_42: f32;
    var param_43: vec4<f32>;
    var param_44: vec4<f32>;
    var param_45: f32;
    var param_46: f32;

    let _e63 = v_position_1;
    param_37 = _e63;
    let _e65 = unnamed.u_viewport;
    param_38 = _e65;
    let _e66 = spineWindow_u0028_vf3_u003b_vf4_u003b((&param_37), (&param_38));
    window = _e66;
    let _e67 = window;
    let _e69 = unnamed.u_textureMap;
    let _e73 = unnamed.u_textureMap;
    coords = ((_e67 * _e69.xy) + _e73.zw);
    let _e76 = window;
    let _e78 = unnamed.u_clipMap;
    let _e82 = unnamed.u_clipMap;
    clipCoords = ((_e76 * _e78.xy) + _e82.zw);
    let _e85 = coords;
    let _e86 = textureSample(u_texture_image, u_texture_sampler, _e85);
    param_39 = _e86;
    let _e87 = v_light_1;
    param_40 = _e87;
    let _e88 = v_dark_1;
    param_41 = _e88;
    let _e91 = unnamed.u_flags[0u];
    param_42 = _e91;
    let _e92 = spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b((&param_39), (&param_40), (&param_41), (&param_42));
    fragColor = _e92;
    let _e93 = clipCoords;
    let _e94 = textureSample(u_clip_image, u_clip_sampler, _e93);
    let _e96 = fragColor;
    fragColor = (_e96 * _e94.x);
    let _e98 = coords;
    let _e99 = textureSample(u_paint_image, u_paint_sampler, _e98);
    let _e100 = fragColor;
    param_43 = _e100;
    param_44 = _e99;
    let _e103 = unnamed.u_flags[1u];
    param_45 = _e103;
    let _e106 = unnamed.u_flags[2u];
    param_46 = _e106;
    let _e107 = spineBlend_u0028_vf4_u003b_vf4_u003b_f1_u003b_f1_u003b((&param_43), (&param_44), (&param_45), (&param_46));
    fragColor = _e107;
    return;
}

@fragment 
fn main(@location(2) v_position: vec3<f32>, @location(0) v_light: vec4<f32>, @location(1) v_dark: vec4<f32>) -> @location(0) vec4<f32> {
    v_position_1 = v_position;
    v_light_1 = v_light;
    v_dark_1 = v_dark;
    main_1();
    let _e7 = fragColor;
    return _e7;
}
