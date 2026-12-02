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

fn spineLinear_u0028_vf3_u003b(c: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e58 = (*c);
    let _e59 = (*c);
    let _e60 = (*c);
    return (_e58 * ((_e59 * ((_e60 * 0.30530602f) + vec3(0.6821711f))) + vec3(0.012522878f)));
}

fn spineLuminosity_u0028_vf3_u003b(color: ptr<function, vec3<f32>>) -> f32 {
    let _e58 = (*color);
    return dot(_e58, vec3<f32>(0.3f, 0.59f, 0.11f));
}

fn spineSetLuminosity_u0028_vf3_u003b_f1_u003b(color_1: ptr<function, vec3<f32>>, luminosity: ptr<function, f32>) -> vec3<f32> {
    var param: vec3<f32>;
    var low: f32;
    var high: f32;

    let _e62 = (*luminosity);
    let _e63 = (*color_1);
    param = _e63;
    let _e64 = spineLuminosity_u0028_vf3_u003b((&param));
    let _e66 = (*color_1);
    (*color_1) = (_e66 + vec3((_e62 - _e64)));
    let _e70 = (*color_1)[0u];
    let _e72 = (*color_1)[1u];
    let _e75 = (*color_1)[2u];
    low = min(min(_e70, _e72), _e75);
    let _e78 = (*color_1)[0u];
    let _e80 = (*color_1)[1u];
    let _e83 = (*color_1)[2u];
    high = max(max(_e78, _e80), _e83);
    let _e85 = low;
    if (_e85 < 0f) {
        let _e87 = (*luminosity);
        let _e88 = (*color_1);
        let _e89 = (*luminosity);
        let _e92 = (*luminosity);
        let _e93 = (*luminosity);
        let _e94 = low;
        (*color_1) = (vec3(_e87) + ((_e88 - vec3(_e89)) * (_e92 / (_e93 - _e94))));
    }
    let _e100 = high;
    if (_e100 > 1f) {
        let _e102 = (*luminosity);
        let _e103 = (*color_1);
        let _e104 = (*luminosity);
        let _e107 = (*luminosity);
        let _e109 = high;
        let _e110 = (*luminosity);
        (*color_1) = (vec3(_e102) + ((_e103 - vec3(_e104)) * ((1f - _e107) / (_e109 - _e110))));
    }
    let _e116 = (*color_1);
    return _e116;
}

fn spineSetSaturation_u0028_vf3_u003b_f1_u003b(color_2: ptr<function, vec3<f32>>, saturation: ptr<function, f32>) -> vec3<f32> {
    var low_1: f32;
    var high_1: f32;
    var local: vec3<f32>;

    let _e63 = (*color_2)[0u];
    let _e65 = (*color_2)[1u];
    let _e68 = (*color_2)[2u];
    low_1 = min(min(_e63, _e65), _e68);
    let _e71 = (*color_2)[0u];
    let _e73 = (*color_2)[1u];
    let _e76 = (*color_2)[2u];
    high_1 = max(max(_e71, _e73), _e76);
    let _e78 = high_1;
    let _e79 = low_1;
    if (_e78 > _e79) {
        let _e81 = (*color_2);
        let _e82 = low_1;
        let _e85 = (*saturation);
        let _e86 = high_1;
        let _e87 = low_1;
        local = ((_e81 - vec3(_e82)) * (_e85 / (_e86 - _e87)));
    } else {
        local = vec3<f32>(0f, 0f, 0f);
    }
    let _e91 = local;
    return _e91;
}

fn spineSaturation_u0028_vf3_u003b(color_3: ptr<function, vec3<f32>>) -> f32 {
    let _e59 = (*color_3)[0u];
    let _e61 = (*color_3)[1u];
    let _e64 = (*color_3)[2u];
    let _e67 = (*color_3)[0u];
    let _e69 = (*color_3)[1u];
    let _e72 = (*color_3)[2u];
    return (max(max(_e59, _e61), _e64) - min(min(_e67, _e69), _e72));
}

fn spineHardLight_u0028_vf3_u003b_vf3_u003b(d: ptr<function, vec3<f32>>, s: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e59 = (*s);
    let _e61 = (*d);
    let _e63 = (*s);
    let _e67 = (*d);
    let _e73 = (*s);
    return mix(((_e59 * 2f) * _e61), (vec3(1f) - (((vec3(1f) - _e63) * 2f) * (vec3(1f) - _e67))), step(vec3(0.5f), _e73));
}

fn spineColorDodge_u0028_vf3_u003b_vf3_u003b(d_1: ptr<function, vec3<f32>>, s_1: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e59 = (*d_1);
    let _e60 = (*s_1);
    return min((_e59 / max((vec3(1f) - _e60), vec3(0.0001f))), vec3(1f));
}

fn spineColorBurn_u0028_vf3_u003b_vf3_u003b(d_2: ptr<function, vec3<f32>>, s_2: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e59 = (*d_2);
    let _e62 = (*s_2);
    return (vec3(1f) - min(((vec3(1f) - _e59) / max(_e62, vec3(0.0001f))), vec3(1f)));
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

    let _e91 = (*mode);
    if (_e91 < 15f) {
        let _e93 = (*mode);
        if (_e93 == 10f) {
            let _e95 = (*s_3);
            let _e97 = (*d_3);
            let _e100 = (*s_3);
            let _e101 = (*d_3);
            return select(_e101, _e100, vec3((dot(_e95, vec3<f32>(1f, 1f, 1f)) < dot(_e97, vec3<f32>(1f, 1f, 1f)))));
        }
        let _e104 = (*mode);
        if (_e104 == 11f) {
            let _e106 = (*s_3);
            let _e107 = (*amount);
            let _e109 = (*amount);
            let _e113 = (*d_3);
            param_1 = _e113;
            param_2 = ((_e106 * _e107) + vec3((1f - _e109)));
            let _e114 = spineColorBurn_u0028_vf3_u003b_vf3_u003b((&param_1), (&param_2));
            return _e114;
        }
        let _e115 = (*mode);
        if (_e115 == 12f) {
            let _e117 = (*d_3);
            let _e119 = (*s_3);
            let _e122 = (*d_3);
            let _e123 = (*s_3);
            return select(_e123, _e122, vec3((dot(_e117, vec3<f32>(1f, 1f, 1f)) > dot(_e119, vec3<f32>(1f, 1f, 1f)))));
        }
        let _e126 = (*mode);
        if (_e126 == 13f) {
            let _e128 = (*s_3);
            let _e129 = (*amount);
            let _e131 = (*d_3);
            param_3 = _e131;
            param_4 = (_e128 * _e129);
            let _e132 = spineColorDodge_u0028_vf3_u003b_vf3_u003b((&param_3), (&param_4));
            return _e132;
        }
        let _e133 = (*s_3);
        param_5 = _e133;
        let _e134 = (*d_3);
        param_6 = _e134;
        let _e135 = spineHardLight_u0028_vf3_u003b_vf3_u003b((&param_5), (&param_6));
        return _e135;
    }
    let _e136 = (*mode);
    if (_e136 < 19f) {
        let _e138 = (*mode);
        if (_e138 == 15f) {
            let _e140 = (*d_3);
            let _e141 = (*s_3);
            let _e145 = (*d_3);
            let _e147 = (*d_3);
            let _e152 = (*d_3);
            let _e153 = (*s_3);
            let _e157 = (*d_3);
            let _e159 = (*d_3);
            let _e163 = (*s_3);
            return mix((_e140 - (((vec3(1f) - (_e141 * 2f)) * _e145) * (vec3(1f) - _e147))), (_e152 + (((_e153 * 2f) - vec3(1f)) * (sqrt(_e157) - _e159))), step(vec3(0.5f), _e163));
        }
        let _e167 = (*mode);
        if (_e167 == 16f) {
            let _e169 = (*d_3);
            param_7 = _e169;
            let _e170 = (*s_3);
            param_8 = _e170;
            let _e171 = spineHardLight_u0028_vf3_u003b_vf3_u003b((&param_7), (&param_8));
            return _e171;
        }
        let _e172 = (*mode);
        if (_e172 == 17f) {
            let _e174 = (*s_3);
            let _e175 = (*amount);
            let _e177 = (*amount);
            (*s_3) = ((_e174 * _e175) + vec3((0.5f * (1f - _e177))));
            let _e182 = (*s_3);
            let _e184 = (*d_3);
            param_9 = _e184;
            param_10 = (_e182 * 2f);
            let _e185 = spineColorBurn_u0028_vf3_u003b_vf3_u003b((&param_9), (&param_10));
            let _e186 = (*s_3);
            let _e190 = (*d_3);
            param_11 = _e190;
            param_12 = ((_e186 * 2f) - vec3(1f));
            let _e191 = spineColorDodge_u0028_vf3_u003b_vf3_u003b((&param_11), (&param_12));
            let _e192 = (*s_3);
            return mix(_e185, _e191, step(vec3(0.5f), _e192));
        }
        let _e196 = (*d_3);
        let _e197 = (*s_3);
        let _e201 = (*amount);
        return clamp((_e196 + (((_e197 * 2f) - vec3(1f)) * _e201)), vec3(0f), vec3(1f));
    }
    let _e207 = (*mode);
    if (_e207 < 23f) {
        let _e209 = (*mode);
        if (_e209 == 19f) {
            let _e211 = (*s_3);
            let _e212 = (*amount);
            let _e214 = (*amount);
            (*s_3) = ((_e211 * _e212) + vec3((0.5f * (1f - _e214))));
            let _e219 = (*d_3);
            let _e220 = (*s_3);
            let _e223 = (*d_3);
            let _e224 = (*s_3);
            let _e229 = (*s_3);
            return mix(min(_e219, (_e220 * 2f)), max(_e223, ((_e224 * 2f) - vec3(1f))), step(vec3(0.5f), _e229));
        }
        let _e233 = (*mode);
        if (_e233 == 20f) {
            let _e235 = (*amount);
            if (_e235 < 1f) {
                let _e237 = (*d_3);
                let _e238 = (*amount);
                let _e239 = (*s_3);
                let _e244 = (*amount);
                return clamp(((_e237 - ((vec3(1f) - _e239) * _e238)) / vec3((1f - _e244))), vec3(0f), vec3(1f));
            }
            let _e251 = (*d_3);
            let _e252 = (*s_3);
            return step(vec3(0.9980392f), (_e251 + _e252));
        }
        let _e256 = (*mode);
        if (_e256 == 21f) {
            let _e258 = (*d_3);
            let _e259 = (*s_3);
            let _e260 = (*amount);
            return abs((_e258 - (_e259 * _e260)));
        }
        let _e264 = (*s_3);
        let _e265 = (*amount);
        let _e267 = (*amount);
        (*s_3) = ((_e264 * _e265) + vec3((1f - _e267)));
        let _e271 = (*d_3);
        let _e272 = (*s_3);
        let _e278 = (*s_3);
        return mix(vec3<f32>(1f, 1f, 1f), min((_e271 / max(_e272, vec3(0.0001f))), vec3(1f)), step(vec3(0.0001f), _e278));
    }
    let _e282 = (*mode);
    if (_e282 == 23f) {
        let _e284 = (*d_3);
        param_13 = _e284;
        let _e285 = spineSaturation_u0028_vf3_u003b((&param_13));
        let _e286 = (*s_3);
        param_14 = _e286;
        param_15 = _e285;
        let _e287 = spineSetSaturation_u0028_vf3_u003b_f1_u003b((&param_14), (&param_15));
        let _e288 = (*d_3);
        param_16 = _e288;
        let _e289 = spineLuminosity_u0028_vf3_u003b((&param_16));
        param_17 = _e287;
        param_18 = _e289;
        let _e290 = spineSetLuminosity_u0028_vf3_u003b_f1_u003b((&param_17), (&param_18));
        return _e290;
    }
    let _e291 = (*mode);
    if (_e291 == 24f) {
        let _e293 = (*s_3);
        param_19 = _e293;
        let _e294 = spineSaturation_u0028_vf3_u003b((&param_19));
        let _e295 = (*d_3);
        param_20 = _e295;
        param_21 = _e294;
        let _e296 = spineSetSaturation_u0028_vf3_u003b_f1_u003b((&param_20), (&param_21));
        let _e297 = (*d_3);
        param_22 = _e297;
        let _e298 = spineLuminosity_u0028_vf3_u003b((&param_22));
        param_23 = _e296;
        param_24 = _e298;
        let _e299 = spineSetLuminosity_u0028_vf3_u003b_f1_u003b((&param_23), (&param_24));
        return _e299;
    }
    let _e300 = (*mode);
    if (_e300 == 25f) {
        let _e302 = (*d_3);
        param_25 = _e302;
        let _e303 = spineLuminosity_u0028_vf3_u003b((&param_25));
        let _e304 = (*s_3);
        param_26 = _e304;
        param_27 = _e303;
        let _e305 = spineSetLuminosity_u0028_vf3_u003b_f1_u003b((&param_26), (&param_27));
        return _e305;
    }
    let _e306 = (*s_3);
    param_28 = _e306;
    let _e307 = spineLuminosity_u0028_vf3_u003b((&param_28));
    let _e308 = (*d_3);
    param_29 = _e308;
    param_30 = _e307;
    let _e309 = spineSetLuminosity_u0028_vf3_u003b_f1_u003b((&param_29), (&param_30));
    return _e309;
}

fn spineSrgb_u0028_vf3_u003b(c_1: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e58 = (*c_1);
    return max(((pow(_e58, vec3<f32>(0.41666666f, 0.41666666f, 0.41666666f)) * 1.055f) - vec3(0.055f)), vec3(0f));
}

fn spineCoverage_u0028_vf4_u003b(color_4: ptr<function, vec4<f32>>) -> f32 {
    let _e59 = (*color_4)[0u];
    let _e61 = (*color_4)[1u];
    let _e64 = (*color_4)[2u];
    let _e66 = (*color_4)[3u];
    return max(max(_e59, _e61), max(_e64, _e66));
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
    var param_35: vec3<f32>;
    var param_36: vec3<f32>;
    var param_37: f32;
    var param_38: f32;
    var param_39: vec3<f32>;

    let _e77 = (*layer);
    param_31 = _e77;
    let _e78 = spineCoverage_u0028_vf4_u003b((&param_31));
    sa = _e78;
    let _e79 = (*backdrop);
    param_32 = _e79;
    let _e80 = spineCoverage_u0028_vf4_u003b((&param_32));
    da = _e80;
    let _e81 = sa;
    if (_e81 > 0f) {
        let _e83 = (*layer);
        let _e85 = sa;
        local_1 = (_e83.xyz / vec3(_e85));
    } else {
        local_1 = vec3<f32>(0f, 0f, 0f);
    }
    let _e88 = local_1;
    s_4 = _e88;
    let _e89 = da;
    if (_e89 > 0f) {
        let _e91 = (*backdrop);
        let _e93 = da;
        local_2 = (_e91.xyz / vec3(_e93));
    } else {
        local_2 = vec3<f32>(0f, 0f, 0f);
    }
    let _e96 = local_2;
    d_4 = _e96;
    let _e97 = d_4;
    param_33 = _e97;
    let _e98 = spineSrgb_u0028_vf3_u003b((&param_33));
    let _e99 = s_4;
    param_34 = _e99;
    let _e100 = spineSrgb_u0028_vf3_u003b((&param_34));
    let _e101 = (*mode_1);
    param_35 = _e98;
    param_36 = _e100;
    param_37 = abs(_e101);
    let _e103 = (*amount_1);
    param_38 = _e103;
    let _e104 = spineBlendColor_u0028_vf3_u003b_vf3_u003b_f1_u003b_f1_u003b((&param_35), (&param_36), (&param_37), (&param_38));
    param_39 = _e104;
    let _e105 = spineLinear_u0028_vf3_u003b((&param_39));
    color_5 = _e105;
    let _e106 = sa;
    let _e107 = da;
    let _e109 = color_5;
    color_5 = (_e109 * (_e106 * _e107));
    let _e111 = (*mode_1);
    if (_e111 < 0f) {
        let _e113 = da;
        let _e115 = (*layer);
        let _e118 = color_5;
        color_5 = (_e118 + (_e115.xyz * (1f - _e113)));
    }
    let _e120 = color_5;
    let _e121 = sa;
    return vec4<f32>(_e120.x, _e120.y, _e120.z, _e121);
}

fn spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b(textureColor: ptr<function, vec4<f32>>, light: ptr<function, vec4<f32>>, dark: ptr<function, vec4<f32>>, pmaMode: ptr<function, f32>) -> vec4<f32> {
    let _e61 = (*pmaMode);
    if (_e61 == 2f) {
        let _e64 = (*textureColor)[3u];
        let _e65 = (*textureColor);
        let _e67 = (_e65.xyz * _e64);
        (*textureColor)[0u] = _e67.x;
        (*textureColor)[1u] = _e67.y;
        (*textureColor)[2u] = _e67.z;
    }
    let _e75 = (*textureColor)[3u];
    let _e77 = (*pmaMode);
    let _e81 = (*textureColor);
    let _e85 = (*dark);
    let _e88 = (*textureColor);
    let _e90 = (*light);
    let _e93 = (((vec3((((_e75 - 1f) * min(_e77, 1f)) + 1f)) - _e81.xyz) * _e85.xyz) + (_e88.xyz * _e90.xyz));
    let _e95 = (*textureColor)[3u];
    let _e97 = (*light)[3u];
    return vec4<f32>(_e93.x, _e93.y, _e93.z, (_e95 * _e97));
}

fn spineWindow_u0028_vf3_u003b_vf4_u003b(position: ptr<function, vec3<f32>>, viewport: ptr<function, vec4<f32>>) -> vec2<f32> {
    let _e59 = (*position);
    let _e62 = (*position)[2u];
    let _e65 = (*viewport);
    let _e68 = (*viewport);
    return (((_e59.xy / vec2(_e62)) * _e65.zw) + _e68.xy);
}

fn main_1() {
    var window: vec2<f32>;
    var param_40: vec3<f32>;
    var param_41: vec4<f32>;
    var coords: vec2<f32>;
    var clipCoords: vec2<f32>;
    var param_42: vec4<f32>;
    var param_43: vec4<f32>;
    var param_44: vec4<f32>;
    var param_45: f32;
    var param_46: vec4<f32>;
    var param_47: vec4<f32>;
    var param_48: f32;
    var param_49: f32;

    let _e70 = v_position_1;
    param_40 = _e70;
    let _e72 = unnamed.u_viewport;
    param_41 = _e72;
    let _e73 = spineWindow_u0028_vf3_u003b_vf4_u003b((&param_40), (&param_41));
    window = _e73;
    let _e74 = window;
    let _e76 = unnamed.u_textureMap;
    let _e80 = unnamed.u_textureMap;
    coords = ((_e74 * _e76.xy) + _e80.zw);
    let _e83 = window;
    let _e85 = unnamed.u_clipMap;
    let _e89 = unnamed.u_clipMap;
    clipCoords = ((_e83 * _e85.xy) + _e89.zw);
    let _e92 = coords;
    let _e93 = textureSample(u_texture_image, u_texture_sampler, _e92);
    param_42 = _e93;
    let _e94 = v_light_1;
    param_43 = _e94;
    let _e95 = v_dark_1;
    param_44 = _e95;
    let _e98 = unnamed.u_flags[0u];
    param_45 = _e98;
    let _e99 = spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b((&param_42), (&param_43), (&param_44), (&param_45));
    fragColor = _e99;
    let _e100 = clipCoords;
    let _e101 = textureSample(u_clip_image, u_clip_sampler, _e100);
    let _e103 = fragColor;
    fragColor = (_e103 * _e101.x);
    let _e105 = coords;
    let _e106 = textureSample(u_paint_image, u_paint_sampler, _e105);
    let _e107 = fragColor;
    param_46 = _e107;
    param_47 = _e106;
    let _e110 = unnamed.u_flags[1u];
    param_48 = _e110;
    let _e113 = unnamed.u_flags[2u];
    param_49 = _e113;
    let _e114 = spineBlend_u0028_vf4_u003b_vf4_u003b_f1_u003b_f1_u003b((&param_46), (&param_47), (&param_48), (&param_49));
    fragColor = _e114;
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
