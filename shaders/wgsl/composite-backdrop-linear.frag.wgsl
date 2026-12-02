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

var<private> v_textureCoords_1: vec2<f32>;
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
    let _e56 = (*c);
    let _e57 = (*c);
    let _e58 = (*c);
    return (_e56 * ((_e57 * ((_e58 * 0.30530602f) + vec3(0.6821711f))) + vec3(0.012522878f)));
}

fn spineLuminosity_u0028_vf3_u003b(color: ptr<function, vec3<f32>>) -> f32 {
    let _e56 = (*color);
    return dot(_e56, vec3<f32>(0.3f, 0.59f, 0.11f));
}

fn spineSetLuminosity_u0028_vf3_u003b_f1_u003b(color_1: ptr<function, vec3<f32>>, luminosity: ptr<function, f32>) -> vec3<f32> {
    var param: vec3<f32>;
    var low: f32;
    var high: f32;

    let _e60 = (*luminosity);
    let _e61 = (*color_1);
    param = _e61;
    let _e62 = spineLuminosity_u0028_vf3_u003b((&param));
    let _e64 = (*color_1);
    (*color_1) = (_e64 + vec3((_e60 - _e62)));
    let _e68 = (*color_1)[0u];
    let _e70 = (*color_1)[1u];
    let _e73 = (*color_1)[2u];
    low = min(min(_e68, _e70), _e73);
    let _e76 = (*color_1)[0u];
    let _e78 = (*color_1)[1u];
    let _e81 = (*color_1)[2u];
    high = max(max(_e76, _e78), _e81);
    let _e83 = low;
    if (_e83 < 0f) {
        let _e85 = (*luminosity);
        let _e86 = (*color_1);
        let _e87 = (*luminosity);
        let _e90 = (*luminosity);
        let _e91 = (*luminosity);
        let _e92 = low;
        (*color_1) = (vec3(_e85) + ((_e86 - vec3(_e87)) * (_e90 / (_e91 - _e92))));
    }
    let _e98 = high;
    if (_e98 > 1f) {
        let _e100 = (*luminosity);
        let _e101 = (*color_1);
        let _e102 = (*luminosity);
        let _e105 = (*luminosity);
        let _e107 = high;
        let _e108 = (*luminosity);
        (*color_1) = (vec3(_e100) + ((_e101 - vec3(_e102)) * ((1f - _e105) / (_e107 - _e108))));
    }
    let _e114 = (*color_1);
    return _e114;
}

fn spineSetSaturation_u0028_vf3_u003b_f1_u003b(color_2: ptr<function, vec3<f32>>, saturation: ptr<function, f32>) -> vec3<f32> {
    var low_1: f32;
    var high_1: f32;
    var local: vec3<f32>;

    let _e61 = (*color_2)[0u];
    let _e63 = (*color_2)[1u];
    let _e66 = (*color_2)[2u];
    low_1 = min(min(_e61, _e63), _e66);
    let _e69 = (*color_2)[0u];
    let _e71 = (*color_2)[1u];
    let _e74 = (*color_2)[2u];
    high_1 = max(max(_e69, _e71), _e74);
    let _e76 = high_1;
    let _e77 = low_1;
    if (_e76 > _e77) {
        let _e79 = (*color_2);
        let _e80 = low_1;
        let _e83 = (*saturation);
        let _e84 = high_1;
        let _e85 = low_1;
        local = ((_e79 - vec3(_e80)) * (_e83 / (_e84 - _e85)));
    } else {
        local = vec3<f32>(0f, 0f, 0f);
    }
    let _e89 = local;
    return _e89;
}

fn spineSaturation_u0028_vf3_u003b(color_3: ptr<function, vec3<f32>>) -> f32 {
    let _e57 = (*color_3)[0u];
    let _e59 = (*color_3)[1u];
    let _e62 = (*color_3)[2u];
    let _e65 = (*color_3)[0u];
    let _e67 = (*color_3)[1u];
    let _e70 = (*color_3)[2u];
    return (max(max(_e57, _e59), _e62) - min(min(_e65, _e67), _e70));
}

fn spineHardLight_u0028_vf3_u003b_vf3_u003b(d: ptr<function, vec3<f32>>, s: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e57 = (*s);
    let _e59 = (*d);
    let _e61 = (*s);
    let _e65 = (*d);
    let _e71 = (*s);
    return mix(((_e57 * 2f) * _e59), (vec3(1f) - (((vec3(1f) - _e61) * 2f) * (vec3(1f) - _e65))), step(vec3(0.5f), _e71));
}

fn spineColorDodge_u0028_vf3_u003b_vf3_u003b(d_1: ptr<function, vec3<f32>>, s_1: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e57 = (*d_1);
    let _e58 = (*s_1);
    return min((_e57 / max((vec3(1f) - _e58), vec3(0.0001f))), vec3(1f));
}

fn spineColorBurn_u0028_vf3_u003b_vf3_u003b(d_2: ptr<function, vec3<f32>>, s_2: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e57 = (*d_2);
    let _e60 = (*s_2);
    return (vec3(1f) - min(((vec3(1f) - _e57) / max(_e60, vec3(0.0001f))), vec3(1f)));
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

    let _e89 = (*mode);
    if (_e89 < 15f) {
        let _e91 = (*mode);
        if (_e91 == 10f) {
            let _e93 = (*s_3);
            let _e95 = (*d_3);
            let _e98 = (*s_3);
            let _e99 = (*d_3);
            return select(_e99, _e98, vec3((dot(_e93, vec3<f32>(1f, 1f, 1f)) < dot(_e95, vec3<f32>(1f, 1f, 1f)))));
        }
        let _e102 = (*mode);
        if (_e102 == 11f) {
            let _e104 = (*s_3);
            let _e105 = (*amount);
            let _e107 = (*amount);
            let _e111 = (*d_3);
            param_1 = _e111;
            param_2 = ((_e104 * _e105) + vec3((1f - _e107)));
            let _e112 = spineColorBurn_u0028_vf3_u003b_vf3_u003b((&param_1), (&param_2));
            return _e112;
        }
        let _e113 = (*mode);
        if (_e113 == 12f) {
            let _e115 = (*d_3);
            let _e117 = (*s_3);
            let _e120 = (*d_3);
            let _e121 = (*s_3);
            return select(_e121, _e120, vec3((dot(_e115, vec3<f32>(1f, 1f, 1f)) > dot(_e117, vec3<f32>(1f, 1f, 1f)))));
        }
        let _e124 = (*mode);
        if (_e124 == 13f) {
            let _e126 = (*s_3);
            let _e127 = (*amount);
            let _e129 = (*d_3);
            param_3 = _e129;
            param_4 = (_e126 * _e127);
            let _e130 = spineColorDodge_u0028_vf3_u003b_vf3_u003b((&param_3), (&param_4));
            return _e130;
        }
        let _e131 = (*s_3);
        param_5 = _e131;
        let _e132 = (*d_3);
        param_6 = _e132;
        let _e133 = spineHardLight_u0028_vf3_u003b_vf3_u003b((&param_5), (&param_6));
        return _e133;
    }
    let _e134 = (*mode);
    if (_e134 < 19f) {
        let _e136 = (*mode);
        if (_e136 == 15f) {
            let _e138 = (*d_3);
            let _e139 = (*s_3);
            let _e143 = (*d_3);
            let _e145 = (*d_3);
            let _e150 = (*d_3);
            let _e151 = (*s_3);
            let _e155 = (*d_3);
            let _e157 = (*d_3);
            let _e161 = (*s_3);
            return mix((_e138 - (((vec3(1f) - (_e139 * 2f)) * _e143) * (vec3(1f) - _e145))), (_e150 + (((_e151 * 2f) - vec3(1f)) * (sqrt(_e155) - _e157))), step(vec3(0.5f), _e161));
        }
        let _e165 = (*mode);
        if (_e165 == 16f) {
            let _e167 = (*d_3);
            param_7 = _e167;
            let _e168 = (*s_3);
            param_8 = _e168;
            let _e169 = spineHardLight_u0028_vf3_u003b_vf3_u003b((&param_7), (&param_8));
            return _e169;
        }
        let _e170 = (*mode);
        if (_e170 == 17f) {
            let _e172 = (*s_3);
            let _e173 = (*amount);
            let _e175 = (*amount);
            (*s_3) = ((_e172 * _e173) + vec3((0.5f * (1f - _e175))));
            let _e180 = (*s_3);
            let _e182 = (*d_3);
            param_9 = _e182;
            param_10 = (_e180 * 2f);
            let _e183 = spineColorBurn_u0028_vf3_u003b_vf3_u003b((&param_9), (&param_10));
            let _e184 = (*s_3);
            let _e188 = (*d_3);
            param_11 = _e188;
            param_12 = ((_e184 * 2f) - vec3(1f));
            let _e189 = spineColorDodge_u0028_vf3_u003b_vf3_u003b((&param_11), (&param_12));
            let _e190 = (*s_3);
            return mix(_e183, _e189, step(vec3(0.5f), _e190));
        }
        let _e194 = (*d_3);
        let _e195 = (*s_3);
        let _e199 = (*amount);
        return clamp((_e194 + (((_e195 * 2f) - vec3(1f)) * _e199)), vec3(0f), vec3(1f));
    }
    let _e205 = (*mode);
    if (_e205 < 23f) {
        let _e207 = (*mode);
        if (_e207 == 19f) {
            let _e209 = (*s_3);
            let _e210 = (*amount);
            let _e212 = (*amount);
            (*s_3) = ((_e209 * _e210) + vec3((0.5f * (1f - _e212))));
            let _e217 = (*d_3);
            let _e218 = (*s_3);
            let _e221 = (*d_3);
            let _e222 = (*s_3);
            let _e227 = (*s_3);
            return mix(min(_e217, (_e218 * 2f)), max(_e221, ((_e222 * 2f) - vec3(1f))), step(vec3(0.5f), _e227));
        }
        let _e231 = (*mode);
        if (_e231 == 20f) {
            let _e233 = (*amount);
            if (_e233 < 1f) {
                let _e235 = (*d_3);
                let _e236 = (*amount);
                let _e237 = (*s_3);
                let _e242 = (*amount);
                return clamp(((_e235 - ((vec3(1f) - _e237) * _e236)) / vec3((1f - _e242))), vec3(0f), vec3(1f));
            }
            let _e249 = (*d_3);
            let _e250 = (*s_3);
            return step(vec3(0.9980392f), (_e249 + _e250));
        }
        let _e254 = (*mode);
        if (_e254 == 21f) {
            let _e256 = (*d_3);
            let _e257 = (*s_3);
            let _e258 = (*amount);
            return abs((_e256 - (_e257 * _e258)));
        }
        let _e262 = (*s_3);
        let _e263 = (*amount);
        let _e265 = (*amount);
        (*s_3) = ((_e262 * _e263) + vec3((1f - _e265)));
        let _e269 = (*d_3);
        let _e270 = (*s_3);
        let _e276 = (*s_3);
        return mix(vec3<f32>(1f, 1f, 1f), min((_e269 / max(_e270, vec3(0.0001f))), vec3(1f)), step(vec3(0.0001f), _e276));
    }
    let _e280 = (*mode);
    if (_e280 == 23f) {
        let _e282 = (*d_3);
        param_13 = _e282;
        let _e283 = spineSaturation_u0028_vf3_u003b((&param_13));
        let _e284 = (*s_3);
        param_14 = _e284;
        param_15 = _e283;
        let _e285 = spineSetSaturation_u0028_vf3_u003b_f1_u003b((&param_14), (&param_15));
        let _e286 = (*d_3);
        param_16 = _e286;
        let _e287 = spineLuminosity_u0028_vf3_u003b((&param_16));
        param_17 = _e285;
        param_18 = _e287;
        let _e288 = spineSetLuminosity_u0028_vf3_u003b_f1_u003b((&param_17), (&param_18));
        return _e288;
    }
    let _e289 = (*mode);
    if (_e289 == 24f) {
        let _e291 = (*s_3);
        param_19 = _e291;
        let _e292 = spineSaturation_u0028_vf3_u003b((&param_19));
        let _e293 = (*d_3);
        param_20 = _e293;
        param_21 = _e292;
        let _e294 = spineSetSaturation_u0028_vf3_u003b_f1_u003b((&param_20), (&param_21));
        let _e295 = (*d_3);
        param_22 = _e295;
        let _e296 = spineLuminosity_u0028_vf3_u003b((&param_22));
        param_23 = _e294;
        param_24 = _e296;
        let _e297 = spineSetLuminosity_u0028_vf3_u003b_f1_u003b((&param_23), (&param_24));
        return _e297;
    }
    let _e298 = (*mode);
    if (_e298 == 25f) {
        let _e300 = (*d_3);
        param_25 = _e300;
        let _e301 = spineLuminosity_u0028_vf3_u003b((&param_25));
        let _e302 = (*s_3);
        param_26 = _e302;
        param_27 = _e301;
        let _e303 = spineSetLuminosity_u0028_vf3_u003b_f1_u003b((&param_26), (&param_27));
        return _e303;
    }
    let _e304 = (*s_3);
    param_28 = _e304;
    let _e305 = spineLuminosity_u0028_vf3_u003b((&param_28));
    let _e306 = (*d_3);
    param_29 = _e306;
    param_30 = _e305;
    let _e307 = spineSetLuminosity_u0028_vf3_u003b_f1_u003b((&param_29), (&param_30));
    return _e307;
}

fn spineSrgb_u0028_vf3_u003b(c_1: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e56 = (*c_1);
    return max(((pow(_e56, vec3<f32>(0.41666666f, 0.41666666f, 0.41666666f)) * 1.055f) - vec3(0.055f)), vec3(0f));
}

fn spineCoverage_u0028_vf4_u003b(color_4: ptr<function, vec4<f32>>) -> f32 {
    let _e57 = (*color_4)[0u];
    let _e59 = (*color_4)[1u];
    let _e62 = (*color_4)[2u];
    let _e64 = (*color_4)[3u];
    return max(max(_e57, _e59), max(_e62, _e64));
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

    let _e75 = (*layer);
    param_31 = _e75;
    let _e76 = spineCoverage_u0028_vf4_u003b((&param_31));
    sa = _e76;
    let _e77 = (*backdrop);
    param_32 = _e77;
    let _e78 = spineCoverage_u0028_vf4_u003b((&param_32));
    da = _e78;
    let _e79 = sa;
    if (_e79 > 0f) {
        let _e81 = (*layer);
        let _e83 = sa;
        local_1 = (_e81.xyz / vec3(_e83));
    } else {
        local_1 = vec3<f32>(0f, 0f, 0f);
    }
    let _e86 = local_1;
    s_4 = _e86;
    let _e87 = da;
    if (_e87 > 0f) {
        let _e89 = (*backdrop);
        let _e91 = da;
        local_2 = (_e89.xyz / vec3(_e91));
    } else {
        local_2 = vec3<f32>(0f, 0f, 0f);
    }
    let _e94 = local_2;
    d_4 = _e94;
    let _e95 = d_4;
    param_33 = _e95;
    let _e96 = spineSrgb_u0028_vf3_u003b((&param_33));
    let _e97 = s_4;
    param_34 = _e97;
    let _e98 = spineSrgb_u0028_vf3_u003b((&param_34));
    let _e99 = (*mode_1);
    param_35 = _e96;
    param_36 = _e98;
    param_37 = abs(_e99);
    let _e101 = (*amount_1);
    param_38 = _e101;
    let _e102 = spineBlendColor_u0028_vf3_u003b_vf3_u003b_f1_u003b_f1_u003b((&param_35), (&param_36), (&param_37), (&param_38));
    param_39 = _e102;
    let _e103 = spineLinear_u0028_vf3_u003b((&param_39));
    color_5 = _e103;
    let _e104 = sa;
    let _e105 = da;
    let _e107 = color_5;
    color_5 = (_e107 * (_e104 * _e105));
    let _e109 = (*mode_1);
    if (_e109 < 0f) {
        let _e111 = da;
        let _e113 = (*layer);
        let _e116 = color_5;
        color_5 = (_e116 + (_e113.xyz * (1f - _e111)));
    }
    let _e118 = color_5;
    let _e119 = sa;
    return vec4<f32>(_e118.x, _e118.y, _e118.z, _e119);
}

fn spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b(textureColor: ptr<function, vec4<f32>>, light: ptr<function, vec4<f32>>, dark: ptr<function, vec4<f32>>, pmaMode: ptr<function, f32>) -> vec4<f32> {
    let _e59 = (*pmaMode);
    if (_e59 == 2f) {
        let _e62 = (*textureColor)[3u];
        let _e63 = (*textureColor);
        let _e65 = (_e63.xyz * _e62);
        (*textureColor)[0u] = _e65.x;
        (*textureColor)[1u] = _e65.y;
        (*textureColor)[2u] = _e65.z;
    }
    let _e73 = (*textureColor)[3u];
    let _e75 = (*pmaMode);
    let _e79 = (*textureColor);
    let _e83 = (*dark);
    let _e86 = (*textureColor);
    let _e88 = (*light);
    let _e91 = (((vec3((((_e73 - 1f) * min(_e75, 1f)) + 1f)) - _e79.xyz) * _e83.xyz) + (_e86.xyz * _e88.xyz));
    let _e93 = (*textureColor)[3u];
    let _e95 = (*light)[3u];
    return vec4<f32>(_e91.x, _e91.y, _e91.z, (_e93 * _e95));
}

fn main_1() {
    var coords: vec2<f32>;
    var clipCoords: vec2<f32>;
    var param_40: vec4<f32>;
    var param_41: vec4<f32>;
    var param_42: vec4<f32>;
    var param_43: f32;
    var param_44: vec4<f32>;
    var param_45: vec4<f32>;
    var param_46: f32;
    var param_47: f32;

    let _e65 = v_textureCoords_1;
    coords = _e65;
    let _e66 = coords;
    let _e68 = unnamed.u_clipMap;
    let _e72 = unnamed.u_clipMap;
    clipCoords = ((_e66 * _e68.xy) + _e72.zw);
    let _e75 = coords;
    let _e76 = textureSample(u_texture_image, u_texture_sampler, _e75);
    param_40 = _e76;
    let _e77 = v_light_1;
    param_41 = _e77;
    let _e78 = v_dark_1;
    param_42 = _e78;
    let _e81 = unnamed.u_flags[0u];
    param_43 = _e81;
    let _e82 = spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b((&param_40), (&param_41), (&param_42), (&param_43));
    fragColor = _e82;
    let _e83 = clipCoords;
    let _e84 = textureSample(u_clip_image, u_clip_sampler, _e83);
    let _e86 = fragColor;
    fragColor = (_e86 * _e84.x);
    let _e88 = coords;
    let _e89 = textureSample(u_paint_image, u_paint_sampler, _e88);
    let _e90 = fragColor;
    param_44 = _e90;
    param_45 = _e89;
    let _e93 = unnamed.u_flags[1u];
    param_46 = _e93;
    let _e96 = unnamed.u_flags[2u];
    param_47 = _e96;
    let _e97 = spineBlend_u0028_vf4_u003b_vf4_u003b_f1_u003b_f1_u003b((&param_44), (&param_45), (&param_46), (&param_47));
    fragColor = _e97;
    return;
}

@fragment 
fn main(@location(2) v_textureCoords: vec2<f32>, @location(0) v_light: vec4<f32>, @location(1) v_dark: vec4<f32>) -> @location(0) vec4<f32> {
    v_textureCoords_1 = v_textureCoords;
    v_light_1 = v_light;
    v_dark_1 = v_dark;
    main_1();
    let _e7 = fragColor;
    return _e7;
}
