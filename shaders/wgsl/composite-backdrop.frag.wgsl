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

fn spineLuminosity_u0028_vf3_u003b(color: ptr<function, vec3<f32>>) -> f32 {
    let _e49 = (*color);
    return dot(_e49, vec3<f32>(0.3f, 0.59f, 0.11f));
}

fn spineSetLuminosity_u0028_vf3_u003b_f1_u003b(color_1: ptr<function, vec3<f32>>, luminosity: ptr<function, f32>) -> vec3<f32> {
    var param: vec3<f32>;
    var low: f32;
    var high: f32;

    let _e53 = (*luminosity);
    let _e54 = (*color_1);
    param = _e54;
    let _e55 = spineLuminosity_u0028_vf3_u003b((&param));
    let _e57 = (*color_1);
    (*color_1) = (_e57 + vec3((_e53 - _e55)));
    let _e61 = (*color_1)[0u];
    let _e63 = (*color_1)[1u];
    let _e66 = (*color_1)[2u];
    low = min(min(_e61, _e63), _e66);
    let _e69 = (*color_1)[0u];
    let _e71 = (*color_1)[1u];
    let _e74 = (*color_1)[2u];
    high = max(max(_e69, _e71), _e74);
    let _e76 = low;
    if (_e76 < 0f) {
        let _e78 = (*luminosity);
        let _e79 = (*color_1);
        let _e80 = (*luminosity);
        let _e83 = (*luminosity);
        let _e84 = (*luminosity);
        let _e85 = low;
        (*color_1) = (vec3(_e78) + ((_e79 - vec3(_e80)) * (_e83 / (_e84 - _e85))));
    }
    let _e91 = high;
    if (_e91 > 1f) {
        let _e93 = (*luminosity);
        let _e94 = (*color_1);
        let _e95 = (*luminosity);
        let _e98 = (*luminosity);
        let _e100 = high;
        let _e101 = (*luminosity);
        (*color_1) = (vec3(_e93) + ((_e94 - vec3(_e95)) * ((1f - _e98) / (_e100 - _e101))));
    }
    let _e107 = (*color_1);
    return _e107;
}

fn spineSetSaturation_u0028_vf3_u003b_f1_u003b(color_2: ptr<function, vec3<f32>>, saturation: ptr<function, f32>) -> vec3<f32> {
    var low_1: f32;
    var high_1: f32;
    var local: vec3<f32>;

    let _e54 = (*color_2)[0u];
    let _e56 = (*color_2)[1u];
    let _e59 = (*color_2)[2u];
    low_1 = min(min(_e54, _e56), _e59);
    let _e62 = (*color_2)[0u];
    let _e64 = (*color_2)[1u];
    let _e67 = (*color_2)[2u];
    high_1 = max(max(_e62, _e64), _e67);
    let _e69 = high_1;
    let _e70 = low_1;
    if (_e69 > _e70) {
        let _e72 = (*color_2);
        let _e73 = low_1;
        let _e76 = (*saturation);
        let _e77 = high_1;
        let _e78 = low_1;
        local = ((_e72 - vec3(_e73)) * (_e76 / (_e77 - _e78)));
    } else {
        local = vec3<f32>(0f, 0f, 0f);
    }
    let _e82 = local;
    return _e82;
}

fn spineSaturation_u0028_vf3_u003b(color_3: ptr<function, vec3<f32>>) -> f32 {
    let _e50 = (*color_3)[0u];
    let _e52 = (*color_3)[1u];
    let _e55 = (*color_3)[2u];
    let _e58 = (*color_3)[0u];
    let _e60 = (*color_3)[1u];
    let _e63 = (*color_3)[2u];
    return (max(max(_e50, _e52), _e55) - min(min(_e58, _e60), _e63));
}

fn spineHardLight_u0028_vf3_u003b_vf3_u003b(d: ptr<function, vec3<f32>>, s: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e50 = (*s);
    let _e52 = (*d);
    let _e54 = (*s);
    let _e58 = (*d);
    let _e64 = (*s);
    return mix(((_e50 * 2f) * _e52), (vec3(1f) - (((vec3(1f) - _e54) * 2f) * (vec3(1f) - _e58))), step(vec3(0.5f), _e64));
}

fn spineColorDodge_u0028_vf3_u003b_vf3_u003b(d_1: ptr<function, vec3<f32>>, s_1: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e50 = (*d_1);
    let _e51 = (*s_1);
    return min((_e50 / max((vec3(1f) - _e51), vec3(0.0001f))), vec3(1f));
}

fn spineColorBurn_u0028_vf3_u003b_vf3_u003b(d_2: ptr<function, vec3<f32>>, s_2: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e50 = (*d_2);
    let _e53 = (*s_2);
    return (vec3(1f) - min(((vec3(1f) - _e50) / max(_e53, vec3(0.0001f))), vec3(1f)));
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

    let _e82 = (*mode);
    if (_e82 < 15f) {
        let _e84 = (*mode);
        if (_e84 == 10f) {
            let _e86 = (*s_3);
            let _e88 = (*d_3);
            let _e91 = (*s_3);
            let _e92 = (*d_3);
            return select(_e92, _e91, vec3((dot(_e86, vec3<f32>(1f, 1f, 1f)) < dot(_e88, vec3<f32>(1f, 1f, 1f)))));
        }
        let _e95 = (*mode);
        if (_e95 == 11f) {
            let _e97 = (*s_3);
            let _e98 = (*amount);
            let _e100 = (*amount);
            let _e104 = (*d_3);
            param_1 = _e104;
            param_2 = ((_e97 * _e98) + vec3((1f - _e100)));
            let _e105 = spineColorBurn_u0028_vf3_u003b_vf3_u003b((&param_1), (&param_2));
            return _e105;
        }
        let _e106 = (*mode);
        if (_e106 == 12f) {
            let _e108 = (*d_3);
            let _e110 = (*s_3);
            let _e113 = (*d_3);
            let _e114 = (*s_3);
            return select(_e114, _e113, vec3((dot(_e108, vec3<f32>(1f, 1f, 1f)) > dot(_e110, vec3<f32>(1f, 1f, 1f)))));
        }
        let _e117 = (*mode);
        if (_e117 == 13f) {
            let _e119 = (*s_3);
            let _e120 = (*amount);
            let _e122 = (*d_3);
            param_3 = _e122;
            param_4 = (_e119 * _e120);
            let _e123 = spineColorDodge_u0028_vf3_u003b_vf3_u003b((&param_3), (&param_4));
            return _e123;
        }
        let _e124 = (*s_3);
        param_5 = _e124;
        let _e125 = (*d_3);
        param_6 = _e125;
        let _e126 = spineHardLight_u0028_vf3_u003b_vf3_u003b((&param_5), (&param_6));
        return _e126;
    }
    let _e127 = (*mode);
    if (_e127 < 19f) {
        let _e129 = (*mode);
        if (_e129 == 15f) {
            let _e131 = (*d_3);
            let _e132 = (*s_3);
            let _e136 = (*d_3);
            let _e138 = (*d_3);
            let _e143 = (*d_3);
            let _e144 = (*s_3);
            let _e148 = (*d_3);
            let _e150 = (*d_3);
            let _e154 = (*s_3);
            return mix((_e131 - (((vec3(1f) - (_e132 * 2f)) * _e136) * (vec3(1f) - _e138))), (_e143 + (((_e144 * 2f) - vec3(1f)) * (sqrt(_e148) - _e150))), step(vec3(0.5f), _e154));
        }
        let _e158 = (*mode);
        if (_e158 == 16f) {
            let _e160 = (*d_3);
            param_7 = _e160;
            let _e161 = (*s_3);
            param_8 = _e161;
            let _e162 = spineHardLight_u0028_vf3_u003b_vf3_u003b((&param_7), (&param_8));
            return _e162;
        }
        let _e163 = (*mode);
        if (_e163 == 17f) {
            let _e165 = (*s_3);
            let _e166 = (*amount);
            let _e168 = (*amount);
            (*s_3) = ((_e165 * _e166) + vec3((0.5f * (1f - _e168))));
            let _e173 = (*s_3);
            let _e175 = (*d_3);
            param_9 = _e175;
            param_10 = (_e173 * 2f);
            let _e176 = spineColorBurn_u0028_vf3_u003b_vf3_u003b((&param_9), (&param_10));
            let _e177 = (*s_3);
            let _e181 = (*d_3);
            param_11 = _e181;
            param_12 = ((_e177 * 2f) - vec3(1f));
            let _e182 = spineColorDodge_u0028_vf3_u003b_vf3_u003b((&param_11), (&param_12));
            let _e183 = (*s_3);
            return mix(_e176, _e182, step(vec3(0.5f), _e183));
        }
        let _e187 = (*d_3);
        let _e188 = (*s_3);
        let _e192 = (*amount);
        return clamp((_e187 + (((_e188 * 2f) - vec3(1f)) * _e192)), vec3(0f), vec3(1f));
    }
    let _e198 = (*mode);
    if (_e198 < 23f) {
        let _e200 = (*mode);
        if (_e200 == 19f) {
            let _e202 = (*s_3);
            let _e203 = (*amount);
            let _e205 = (*amount);
            (*s_3) = ((_e202 * _e203) + vec3((0.5f * (1f - _e205))));
            let _e210 = (*d_3);
            let _e211 = (*s_3);
            let _e214 = (*d_3);
            let _e215 = (*s_3);
            let _e220 = (*s_3);
            return mix(min(_e210, (_e211 * 2f)), max(_e214, ((_e215 * 2f) - vec3(1f))), step(vec3(0.5f), _e220));
        }
        let _e224 = (*mode);
        if (_e224 == 20f) {
            let _e226 = (*amount);
            if (_e226 < 1f) {
                let _e228 = (*d_3);
                let _e229 = (*amount);
                let _e230 = (*s_3);
                let _e235 = (*amount);
                return clamp(((_e228 - ((vec3(1f) - _e230) * _e229)) / vec3((1f - _e235))), vec3(0f), vec3(1f));
            }
            let _e242 = (*d_3);
            let _e243 = (*s_3);
            return step(vec3(0.9980392f), (_e242 + _e243));
        }
        let _e247 = (*mode);
        if (_e247 == 21f) {
            let _e249 = (*d_3);
            let _e250 = (*s_3);
            let _e251 = (*amount);
            return abs((_e249 - (_e250 * _e251)));
        }
        let _e255 = (*s_3);
        let _e256 = (*amount);
        let _e258 = (*amount);
        (*s_3) = ((_e255 * _e256) + vec3((1f - _e258)));
        let _e262 = (*d_3);
        let _e263 = (*s_3);
        let _e269 = (*s_3);
        return mix(vec3<f32>(1f, 1f, 1f), min((_e262 / max(_e263, vec3(0.0001f))), vec3(1f)), step(vec3(0.0001f), _e269));
    }
    let _e273 = (*mode);
    if (_e273 == 23f) {
        let _e275 = (*d_3);
        param_13 = _e275;
        let _e276 = spineSaturation_u0028_vf3_u003b((&param_13));
        let _e277 = (*s_3);
        param_14 = _e277;
        param_15 = _e276;
        let _e278 = spineSetSaturation_u0028_vf3_u003b_f1_u003b((&param_14), (&param_15));
        let _e279 = (*d_3);
        param_16 = _e279;
        let _e280 = spineLuminosity_u0028_vf3_u003b((&param_16));
        param_17 = _e278;
        param_18 = _e280;
        let _e281 = spineSetLuminosity_u0028_vf3_u003b_f1_u003b((&param_17), (&param_18));
        return _e281;
    }
    let _e282 = (*mode);
    if (_e282 == 24f) {
        let _e284 = (*s_3);
        param_19 = _e284;
        let _e285 = spineSaturation_u0028_vf3_u003b((&param_19));
        let _e286 = (*d_3);
        param_20 = _e286;
        param_21 = _e285;
        let _e287 = spineSetSaturation_u0028_vf3_u003b_f1_u003b((&param_20), (&param_21));
        let _e288 = (*d_3);
        param_22 = _e288;
        let _e289 = spineLuminosity_u0028_vf3_u003b((&param_22));
        param_23 = _e287;
        param_24 = _e289;
        let _e290 = spineSetLuminosity_u0028_vf3_u003b_f1_u003b((&param_23), (&param_24));
        return _e290;
    }
    let _e291 = (*mode);
    if (_e291 == 25f) {
        let _e293 = (*d_3);
        param_25 = _e293;
        let _e294 = spineLuminosity_u0028_vf3_u003b((&param_25));
        let _e295 = (*s_3);
        param_26 = _e295;
        param_27 = _e294;
        let _e296 = spineSetLuminosity_u0028_vf3_u003b_f1_u003b((&param_26), (&param_27));
        return _e296;
    }
    let _e297 = (*s_3);
    param_28 = _e297;
    let _e298 = spineLuminosity_u0028_vf3_u003b((&param_28));
    let _e299 = (*d_3);
    param_29 = _e299;
    param_30 = _e298;
    let _e300 = spineSetLuminosity_u0028_vf3_u003b_f1_u003b((&param_29), (&param_30));
    return _e300;
}

fn spineCoverage_u0028_vf4_u003b(color_4: ptr<function, vec4<f32>>) -> f32 {
    let _e50 = (*color_4)[0u];
    let _e52 = (*color_4)[1u];
    let _e55 = (*color_4)[2u];
    let _e57 = (*color_4)[3u];
    return max(max(_e50, _e52), max(_e55, _e57));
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

    let _e65 = (*layer);
    param_31 = _e65;
    let _e66 = spineCoverage_u0028_vf4_u003b((&param_31));
    sa = _e66;
    let _e67 = (*backdrop);
    param_32 = _e67;
    let _e68 = spineCoverage_u0028_vf4_u003b((&param_32));
    da = _e68;
    let _e69 = sa;
    if (_e69 > 0f) {
        let _e71 = (*layer);
        let _e73 = sa;
        local_1 = (_e71.xyz / vec3(_e73));
    } else {
        local_1 = vec3<f32>(0f, 0f, 0f);
    }
    let _e76 = local_1;
    s_4 = _e76;
    let _e77 = da;
    if (_e77 > 0f) {
        let _e79 = (*backdrop);
        let _e81 = da;
        local_2 = (_e79.xyz / vec3(_e81));
    } else {
        local_2 = vec3<f32>(0f, 0f, 0f);
    }
    let _e84 = local_2;
    d_4 = _e84;
    let _e85 = (*mode_1);
    let _e87 = d_4;
    param_33 = _e87;
    let _e88 = s_4;
    param_34 = _e88;
    param_35 = abs(_e85);
    let _e89 = (*amount_1);
    param_36 = _e89;
    let _e90 = spineBlendColor_u0028_vf3_u003b_vf3_u003b_f1_u003b_f1_u003b((&param_33), (&param_34), (&param_35), (&param_36));
    color_5 = _e90;
    let _e91 = sa;
    let _e92 = da;
    let _e94 = color_5;
    color_5 = (_e94 * (_e91 * _e92));
    let _e96 = (*mode_1);
    if (_e96 < 0f) {
        let _e98 = da;
        let _e100 = (*layer);
        let _e103 = color_5;
        color_5 = (_e103 + (_e100.xyz * (1f - _e98)));
    }
    let _e105 = color_5;
    let _e106 = sa;
    return vec4<f32>(_e105.x, _e105.y, _e105.z, _e106);
}

fn spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b(textureColor: ptr<function, vec4<f32>>, light: ptr<function, vec4<f32>>, dark: ptr<function, vec4<f32>>, pmaMode: ptr<function, f32>) -> vec4<f32> {
    let _e52 = (*pmaMode);
    if (_e52 == 2f) {
        let _e55 = (*textureColor)[3u];
        let _e56 = (*textureColor);
        let _e58 = (_e56.xyz * _e55);
        (*textureColor)[0u] = _e58.x;
        (*textureColor)[1u] = _e58.y;
        (*textureColor)[2u] = _e58.z;
    }
    let _e66 = (*textureColor)[3u];
    let _e68 = (*pmaMode);
    let _e72 = (*textureColor);
    let _e76 = (*dark);
    let _e79 = (*textureColor);
    let _e81 = (*light);
    let _e84 = (((vec3((((_e66 - 1f) * min(_e68, 1f)) + 1f)) - _e72.xyz) * _e76.xyz) + (_e79.xyz * _e81.xyz));
    let _e86 = (*textureColor)[3u];
    let _e88 = (*light)[3u];
    return vec4<f32>(_e84.x, _e84.y, _e84.z, (_e86 * _e88));
}

fn main_1() {
    var coords: vec2<f32>;
    var clipCoords: vec2<f32>;
    var param_37: vec4<f32>;
    var param_38: vec4<f32>;
    var param_39: vec4<f32>;
    var param_40: f32;
    var param_41: vec4<f32>;
    var param_42: vec4<f32>;
    var param_43: f32;
    var param_44: f32;

    let _e58 = v_textureCoords_1;
    coords = _e58;
    let _e59 = coords;
    let _e61 = unnamed.u_clipMap;
    let _e65 = unnamed.u_clipMap;
    clipCoords = ((_e59 * _e61.xy) + _e65.zw);
    let _e68 = coords;
    let _e69 = textureSample(u_texture_image, u_texture_sampler, _e68);
    param_37 = _e69;
    let _e70 = v_light_1;
    param_38 = _e70;
    let _e71 = v_dark_1;
    param_39 = _e71;
    let _e74 = unnamed.u_flags[0u];
    param_40 = _e74;
    let _e75 = spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b((&param_37), (&param_38), (&param_39), (&param_40));
    fragColor = _e75;
    let _e76 = clipCoords;
    let _e77 = textureSample(u_clip_image, u_clip_sampler, _e76);
    let _e79 = fragColor;
    fragColor = (_e79 * _e77.x);
    let _e81 = coords;
    let _e82 = textureSample(u_paint_image, u_paint_sampler, _e81);
    let _e83 = fragColor;
    param_41 = _e83;
    param_42 = _e82;
    let _e86 = unnamed.u_flags[1u];
    param_43 = _e86;
    let _e89 = unnamed.u_flags[2u];
    param_44 = _e89;
    let _e90 = spineBlend_u0028_vf4_u003b_vf4_u003b_f1_u003b_f1_u003b((&param_41), (&param_42), (&param_43), (&param_44));
    fragColor = _e90;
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
