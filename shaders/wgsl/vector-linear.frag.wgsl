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

@group(0) @binding(2) 
var u_data_sampler: sampler;
@group(0) @binding(1) 
var u_data_image: texture_2d<f32>;
@group(0) @binding(4) 
var u_paint_sampler: sampler;
@group(0) @binding(3) 
var u_paint_image: texture_2d<f32>;
var<private> v_position_1: vec3<f32>;
@group(0) @binding(0) 
var<uniform> unnamed: Uniforms;
@group(0) @binding(8) 
var u_feather_sampler: sampler;
@group(0) @binding(7) 
var u_feather_image: texture_2d<f32>;
@group(0) @binding(6) 
var u_clip_sampler: sampler;
@group(0) @binding(5) 
var u_clip_image: texture_2d<f32>;
var<private> v_local_1: vec2<f32>;
var<private> gl_FragCoord_1: vec4<f32>;
var<private> v_slab_1: f32;
var<private> fragColor: vec4<f32>;

fn sample0_u0028_s21_u003b_vf2_u003b(s_image: texture_2d<f32>, s_sampler: sampler, uv: ptr<function, vec2<f32>>) -> vec4<f32> {
    let _e79 = (*uv);
    let _e80 = textureSampleLevel(s_image, s_sampler, _e79, 0f);
    return _e80;
}

fn window_u0028_() -> vec2<f32> {
    let _e76 = v_position_1;
    let _e79 = v_position_1[2u];
    let _e83 = unnamed.u_viewport;
    let _e87 = unnamed.u_viewport;
    return (((_e76.xy / vec2(_e79)) * _e83.zw) + _e87.xy);
}

fn fetch_u0028_f1_u003b(texel: ptr<function, f32>) -> vec4<f32> {
    var t: i32;

    let _e78 = (*texel);
    t = i32(_e78);
    let _e80 = t;
    let _e82 = t;
    let _e86 = textureLoad(u_data_image, vec2<i32>((_e80 & 255i), (_e82 >> bitcast<u32>(8i))), 0i);
    return _e86;
}

fn clipSample_u0028_f1_u003b(record: ptr<function, f32>) -> f32 {
    var mapping: vec4<f32>;
    var param: f32;
    var param_1: vec2<f32>;
    var param_2: vec2<f32>;

    let _e81 = (*record);
    if (_e81 >= 0f) {
        let _e83 = (*record);
        param = _e83;
        let _e84 = fetch_u0028_f1_u003b((&param));
        mapping = _e84;
        let _e85 = window_u0028_();
        let _e86 = mapping;
        let _e89 = mapping;
        param_1 = ((_e85 * _e86.xy) + _e89.zw);
        let _e92 = sample0_u0028_s21_u003b_vf2_u003b(u_clip_image, u_clip_sampler, (&param_1));
        return _e92.x;
    }
    let _e96 = unnamed.u_flags[3u];
    if (_e96 != 0f) {
        let _e98 = window_u0028_();
        let _e100 = unnamed.u_clipMap;
        let _e104 = unnamed.u_clipMap;
        param_2 = ((_e98 * _e100.xy) + _e104.zw);
        let _e107 = sample0_u0028_s21_u003b_vf2_u003b(u_clip_image, u_clip_sampler, (&param_2));
        return _e107.x;
    }
    return 1f;
}

fn dither_u0028_vf2_u003b(p: ptr<function, vec2<f32>>) -> f32 {
    let _e77 = (*p);
    return (fract((52.982918f * fract(dot(_e77, vec2<f32>(0.06711056f, 0.00583715f))))) - 0.5f);
}

fn spinePreblend_u0028_vf4_u003b_f1_u003b(color: ptr<function, vec4<f32>>, preblend: ptr<function, f32>) -> vec4<f32> {
    let _e78 = (*preblend);
    if (_e78 == 4f) {
        let _e81 = (*color)[3u];
        let _e84 = (*color);
        let _e87 = (_e84.xyz + vec3(((1f - _e81) * 0.5f)));
        (*color)[0u] = _e87.x;
        (*color)[1u] = _e87.y;
        (*color)[2u] = _e87.z;
    } else {
        let _e94 = (*preblend);
        if (_e94 == 3f) {
            let _e97 = (*color)[3u];
            let _e98 = (*color);
            let _e101 = (vec3(_e97) - _e98.xyz);
            (*color)[0u] = _e101.x;
            (*color)[1u] = _e101.y;
            (*color)[2u] = _e101.z;
        } else {
            let _e108 = (*preblend);
            if (_e108 == 2f) {
                let _e111 = (*color)[3u];
                let _e113 = (*color);
                let _e116 = (_e113.xyz + vec3((1f - _e111)));
                (*color)[0u] = _e116.x;
                (*color)[1u] = _e116.y;
                (*color)[2u] = _e116.z;
            }
        }
    }
    let _e123 = (*color);
    return _e123;
}

fn spineSrgb_u0028_vf3_u003b(c: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e77 = (*c);
    return max(((pow(_e77, vec3<f32>(0.41666666f, 0.41666666f, 0.41666666f)) * 1.055f) - vec3(0.055f)), vec3(0f));
}

fn spineSrgbPma_u0028_vf4_u003b(color_1: ptr<function, vec4<f32>>) -> vec4<f32> {
    var local: vec4<f32>;
    var param_3: vec3<f32>;
    var param_4: vec3<f32>;

    let _e81 = (*color_1)[3u];
    if (_e81 > 0f) {
        let _e83 = (*color_1);
        let _e86 = (*color_1)[3u];
        param_3 = min((_e83.xyz / vec3(_e86)), vec3(1f));
        let _e91 = spineSrgb_u0028_vf3_u003b((&param_3));
        let _e93 = (*color_1)[3u];
        let _e94 = (_e91 * _e93);
        let _e96 = (*color_1)[3u];
        local = vec4<f32>(_e94.x, _e94.y, _e94.z, _e96);
    } else {
        let _e101 = (*color_1);
        param_4 = _e101.xyz;
        let _e103 = spineSrgb_u0028_vf3_u003b((&param_4));
        local = vec4<f32>(_e103.x, _e103.y, _e103.z, 0f);
    }
    let _e108 = local;
    return _e108;
}

fn preblendOutput_u0028_vf4_u003b(color_2: ptr<function, vec4<f32>>) -> vec4<f32> {
    var param_5: vec4<f32>;
    var param_6: vec4<f32>;
    var param_7: f32;

    let _e82 = unnamed.u_flags[1u];
    if (_e82 == 4f) {
        let _e84 = (*color_2);
        param_5 = _e84;
        let _e85 = spineSrgbPma_u0028_vf4_u003b((&param_5));
        (*color_2) = _e85;
    }
    let _e86 = (*color_2);
    param_6 = _e86;
    let _e89 = unnamed.u_flags[1u];
    param_7 = _e89;
    let _e90 = spinePreblend_u0028_vf4_u003b_f1_u003b((&param_6), (&param_7));
    return _e90;
}

fn clipRemap_u0028_f1_u003b_f1_u003b(c_1: ptr<function, f32>, perPixel: ptr<function, f32>) -> f32 {
    let _e78 = (*c_1);
    let _e81 = unnamed.u_clipMap[0u];
    let _e85 = unnamed.u_clipMap[1u];
    let _e86 = (*perPixel);
    let _e87 = (*c_1);
    let _e88 = (*c_1);
    return clamp((((_e78 - _e81) / max(_e85, min(_e86, (2f * min(_e87, (1f - _e88)))))) + 0.5f), 0f, 1f);
}

fn remapSource_u0028_f1_u003b_f1_u003b(value: ptr<function, f32>, alpha: ptr<function, f32>) -> vec4<f32> {
    var inverse: bool;
    var none: f32;
    var c_2: vec2<f32>;
    var local_1: f32;
    var dx: vec2<f32>;
    var dy: vec2<f32>;
    var perPixel_1: vec2<f32>;
    var over: f32;
    var param_8: f32;
    var param_9: f32;
    var full: f32;
    var param_10: f32;
    var param_11: f32;
    var background: f32;
    var range: f32;
    var param_12: f32;
    var param_13: f32;
    var a: f32;
    var local_2: f32;

    let _e99 = unnamed.u_clipMap[3u];
    inverse = ((_e99 - (floor((_e99 / 2f)) * 2f)) == 1f);
    let _e105 = inverse;
    none = select(0f, 1f, _e105);
    let _e107 = inverse;
    if _e107 {
        let _e108 = (*alpha);
        let _e109 = (*value);
        local_1 = (_e108 - _e109);
    } else {
        let _e111 = (*value);
        local_1 = _e111;
    }
    let _e112 = local_1;
    let _e113 = (*alpha);
    let _e115 = none;
    let _e116 = none;
    c_2 = (vec2(_e112) + (vec2<f32>(_e115, (1f - _e116)) * (1f - _e113)));
    let _e122 = c_2;
    let _e123 = dpdx(_e122);
    dx = _e123;
    let _e124 = c_2;
    let _e125 = dpdy(_e124);
    dy = _e125;
    let _e126 = dx;
    let _e127 = dx;
    let _e129 = dy;
    let _e130 = dy;
    perPixel_1 = sqrt(((_e126 * _e127) + (_e129 * _e130)));
    let _e135 = c_2[0u];
    param_8 = _e135;
    let _e137 = perPixel_1[0u];
    param_9 = _e137;
    let _e138 = clipRemap_u0028_f1_u003b_f1_u003b((&param_8), (&param_9));
    over = _e138;
    let _e140 = c_2[1u];
    param_10 = _e140;
    let _e142 = perPixel_1[1u];
    param_11 = _e142;
    let _e143 = clipRemap_u0028_f1_u003b_f1_u003b((&param_10), (&param_11));
    full = _e143;
    let _e146 = unnamed.u_clipMap[2u];
    background = _e146;
    let _e147 = none;
    param_12 = (1f - _e147);
    param_13 = 0f;
    let _e149 = clipRemap_u0028_f1_u003b_f1_u003b((&param_12), (&param_13));
    let _e150 = background;
    range = (_e149 - _e150);
    let _e152 = range;
    if (_e152 != 0f) {
        let _e154 = full;
        let _e155 = over;
        let _e157 = range;
        local_2 = min((1f - ((_e154 - _e155) / _e157)), 1f);
    } else {
        local_2 = 0f;
    }
    let _e161 = local_2;
    a = _e161;
    let _e162 = over;
    let _e163 = a;
    let _e165 = background;
    let _e168 = vec3((_e162 - ((1f - _e163) * _e165)));
    let _e169 = a;
    return vec4<f32>(_e168.x, _e168.y, _e168.z, _e169);
}

fn clipLuminance_u0028_vf4_u003b(color_3: ptr<function, vec4<f32>>) -> f32 {
    let _e77 = (*color_3);
    return dot(_e77.xyz, vec3<f32>(0.2125f, 0.7154f, 0.0721f));
}

fn coverageOutput_u0028_vf4_u003b(color_4: ptr<function, vec4<f32>>) -> vec4<f32> {
    var value_1: f32;
    var param_14: vec4<f32>;
    var param_15: vec4<f32>;
    var param_16: f32;
    var param_17: f32;
    var local_3: f32;

    let _e84 = (*color_4)[3u];
    value_1 = _e84;
    let _e87 = unnamed.u_flags[2u];
    if (_e87 >= 2f) {
        let _e89 = (*color_4);
        param_14 = _e89;
        let _e90 = spineSrgbPma_u0028_vf4_u003b((&param_14));
        (*color_4) = _e90;
        let _e91 = (*color_4);
        param_15 = _e91;
        let _e92 = clipLuminance_u0028_vf4_u003b((&param_15));
        value_1 = _e92;
    }
    let _e95 = unnamed.u_clipMap[1u];
    if (_e95 > 0f) {
        let _e97 = value_1;
        param_16 = _e97;
        let _e99 = (*color_4)[3u];
        param_17 = _e99;
        let _e100 = remapSource_u0028_f1_u003b_f1_u003b((&param_16), (&param_17));
        return _e100;
    }
    let _e103 = unnamed.u_flags[2u];
    if (_e103 == 1f) {
        let _e106 = (*color_4)[3u];
        return vec4(_e106);
    }
    let _e110 = unnamed.u_flags[2u];
    if (_e110 == 3f) {
        let _e113 = (*color_4)[3u];
        let _e114 = value_1;
        local_3 = (_e113 - _e114);
    } else {
        let _e116 = value_1;
        local_3 = _e116;
    }
    let _e117 = local_3;
    let _e118 = vec3(_e117);
    let _e120 = (*color_4)[3u];
    return vec4<f32>(_e118.x, _e118.y, _e118.z, _e120);
}

fn spineLinear_u0028_vf3_u003b(c_3: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e77 = (*c_3);
    let _e78 = (*c_3);
    let _e79 = (*c_3);
    return (_e77 * ((_e78 * ((_e79 * 0.30530602f) + vec3(0.6821711f))) + vec3(0.012522878f)));
}

fn spineLinearPma_u0028_vf3_u003b_f1_u003b(rgb: ptr<function, vec3<f32>>, alpha_1: ptr<function, f32>) -> vec3<f32> {
    var local_4: vec3<f32>;
    var param_18: vec3<f32>;
    var param_19: vec3<f32>;

    let _e81 = (*alpha_1);
    if (_e81 > 0f) {
        let _e83 = (*rgb);
        let _e84 = (*alpha_1);
        param_18 = min((_e83 / vec3(_e84)), vec3(1f));
        let _e89 = spineLinear_u0028_vf3_u003b((&param_18));
        let _e90 = (*alpha_1);
        local_4 = (_e89 * _e90);
    } else {
        let _e92 = (*rgb);
        param_19 = _e92;
        let _e93 = spineLinear_u0028_vf3_u003b((&param_19));
        local_4 = _e93;
    }
    let _e94 = local_4;
    return _e94;
}

fn tileNone_u0028_f1_u003b_f1_u003b(t_1: ptr<function, f32>, fw: ptr<function, f32>) -> f32 {
    var h: f32;
    var cover: f32;
    var local_5: f32;

    let _e81 = (*fw);
    if (_e81 <= 0f) {
        return 0f;
    }
    let _e83 = (*fw);
    h = (_e83 * 0.5f);
    let _e85 = (*t_1);
    let _e86 = h;
    let _e89 = (*t_1);
    let _e90 = h;
    let _e94 = (*fw);
    cover = clamp(((min((_e85 + _e86), 1f) - max((_e89 - _e90), 0f)) / _e94), 0f, 1f);
    if true {
        let _e97 = cover;
        local_5 = _e97;
    } else {
        let _e98 = cover;
        local_5 = step(0.5f, _e98);
    }
    let _e100 = local_5;
    return _e100;
}

fn paintSample_u0028_vf2_u003b_vf2_u003b_vf2_u003b(uv_1: ptr<function, vec2<f32>>, uvdx: ptr<function, vec2<f32>>, uvdy: ptr<function, vec2<f32>>) -> vec4<f32> {
    let _e79 = (*uv_1);
    let _e80 = (*uvdx);
    let _e81 = (*uvdy);
    let _e82 = textureSampleGrad(u_paint_image, u_paint_sampler, _e79, _e80, _e81);
    return _e82;
}

fn tile_u0028_f1_u003b_f1_u003b(t_2: ptr<function, f32>, mode: ptr<function, f32>) -> f32 {
    let _e78 = (*mode);
    if (_e78 == 2f) {
        let _e80 = (*t_2);
        let _e81 = (*t_2);
        return abs((_e80 - (2f * floor(((_e81 * 0.5f) + 0.5f)))));
    }
    let _e88 = (*mode);
    if (_e88 == 1f) {
        let _e90 = (*t_2);
        return fract(_e90);
    }
    let _e92 = (*t_2);
    return clamp(_e92, 0f, 1f);
}

fn sampled_u0028_f1_u003b_vf4_u003b_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b(record_1: ptr<function, f32>, r0_: ptr<function, vec4<f32>>, r1_: ptr<function, vec4<f32>>, p_1: ptr<function, vec2<f32>>, dpdx_: ptr<function, vec2<f32>>, dpdy_: ptr<function, vec2<f32>>) -> vec4<f32> {
    var r2_: vec4<f32>;
    var param_20: f32;
    var type_24: f32;
    var at: vec2<f32>;
    var local_6: vec2<f32>;
    var tileY: f32;
    var tileX: f32;
    var st: vec2<f32>;
    var uv_2: vec2<f32>;
    var param_21: f32;
    var param_22: f32;
    var param_23: f32;
    var param_24: f32;
    var param_25: vec2<f32>;
    var stdx: vec2<f32>;
    var stdy: vec2<f32>;
    var color_5: vec4<f32>;
    var param_26: vec2<f32>;
    var param_27: vec2<f32>;
    var param_28: vec2<f32>;
    var param_29: f32;
    var param_30: f32;
    var param_31: f32;
    var param_32: f32;

    let _e106 = (*record_1);
    param_20 = (_e106 + 2f);
    let _e108 = fetch_u0028_f1_u003b((&param_20));
    r2_ = _e108;
    let _e110 = (*r1_)[1u];
    type_24 = _e110;
    let _e111 = type_24;
    if (_e111 == 6f) {
        let _e113 = window_u0028_();
        local_6 = _e113;
    } else {
        let _e114 = (*p_1);
        local_6 = _e114;
    }
    let _e115 = local_6;
    at = _e115;
    let _e117 = (*r1_)[0u];
    tileY = floor((_e117 * 0.25f));
    let _e121 = (*r1_)[0u];
    let _e122 = tileY;
    tileX = (_e121 - (_e122 * 4f));
    let _e125 = (*r0_);
    let _e127 = at;
    let _e130 = r2_[2u];
    let _e132 = (*r0_);
    let _e134 = at;
    let _e137 = r2_[3u];
    st = vec2<f32>((dot(_e125.xy, _e127) + _e130), (dot(_e132.zw, _e134) + _e137));
    let _e140 = (*r1_);
    let _e143 = st[0u];
    param_21 = _e143;
    let _e144 = tileX;
    param_22 = _e144;
    let _e145 = tile_u0028_f1_u003b_f1_u003b((&param_21), (&param_22));
    let _e147 = st[1u];
    param_23 = _e147;
    let _e148 = tileY;
    param_24 = _e148;
    let _e149 = tile_u0028_f1_u003b_f1_u003b((&param_23), (&param_24));
    let _e151 = r2_;
    uv_2 = (_e140.zw + (vec2<f32>(_e145, _e149) * _e151.xy));
    let _e155 = type_24;
    let _e157 = type_24;
    if ((_e155 == 5f) || (_e157 == 6f)) {
        let _e160 = uv_2;
        param_25 = _e160;
        let _e161 = sample0_u0028_s21_u003b_vf2_u003b(u_feather_image, u_feather_sampler, (&param_25));
        return vec4(_e161.x);
    }
    let _e164 = (*r0_);
    let _e166 = (*dpdx_);
    let _e168 = (*r0_);
    let _e170 = (*dpdx_);
    stdx = vec2<f32>(dot(_e164.xy, _e166), dot(_e168.zw, _e170));
    let _e173 = (*r0_);
    let _e175 = (*dpdy_);
    let _e177 = (*r0_);
    let _e179 = (*dpdy_);
    stdy = vec2<f32>(dot(_e173.xy, _e175), dot(_e177.zw, _e179));
    let _e182 = stdx;
    let _e183 = r2_;
    let _e186 = stdy;
    let _e187 = r2_;
    let _e190 = uv_2;
    param_26 = _e190;
    param_27 = (_e182 * _e183.xy);
    param_28 = (_e186 * _e187.xy);
    let _e191 = paintSample_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_26), (&param_27), (&param_28));
    color_5 = _e191;
    let _e194 = unnamed.u_flags[0u];
    if (_e194 == 2f) {
        let _e197 = color_5[3u];
        let _e198 = color_5;
        let _e200 = (_e198.xyz * _e197);
        color_5[0u] = _e200.x;
        color_5[1u] = _e200.y;
        color_5[2u] = _e200.z;
    }
    let _e207 = tileX;
    if (_e207 == 3f) {
        let _e210 = stdx[0u];
        let _e213 = stdy[0u];
        let _e217 = st[0u];
        param_29 = _e217;
        param_30 = (abs(_e210) + abs(_e213));
        let _e218 = tileNone_u0028_f1_u003b_f1_u003b((&param_29), (&param_30));
        let _e219 = color_5;
        color_5 = (_e219 * _e218);
    }
    let _e221 = tileY;
    if (_e221 == 3f) {
        let _e224 = stdx[1u];
        let _e227 = stdy[1u];
        let _e231 = st[1u];
        param_31 = _e231;
        param_32 = (abs(_e224) + abs(_e227));
        let _e232 = tileNone_u0028_f1_u003b_f1_u003b((&param_31), (&param_32));
        let _e233 = color_5;
        color_5 = (_e233 * _e232);
    }
    let _e235 = color_5;
    return _e235;
}

fn ramp_u0028_f1_u003b_f1_u003b_f1_u003b(t_3: ptr<function, f32>, colors: ptr<function, f32>, transitions: ptr<function, f32>) -> vec4<f32> {
    var color_6: vec4<f32>;
    var param_33: f32;
    var n: i32;
    var stop: f32;
    var i: i32;
    var s: vec4<f32>;
    var param_34: f32;
    var param_35: f32;
    var param_36: vec3<f32>;
    var param_37: f32;

    let _e89 = (*colors);
    param_33 = _e89;
    let _e90 = fetch_u0028_f1_u003b((&param_33));
    color_6 = _e90;
    let _e91 = (*transitions);
    n = i32(_e91);
    let _e93 = (*colors);
    stop = (_e93 + 1f);
    i = 0i;
    loop {
        let _e95 = i;
        if (_e95 < 15i) {
            let _e97 = i;
            let _e98 = n;
            if (_e97 >= _e98) {
                break;
            }
            let _e100 = stop;
            param_34 = _e100;
            let _e101 = fetch_u0028_f1_u003b((&param_34));
            s = _e101;
            let _e102 = (*t_3);
            let _e104 = s[0u];
            if (_e102 <= _e104) {
                break;
            }
            let _e106 = stop;
            param_35 = (_e106 + 1f);
            let _e108 = fetch_u0028_f1_u003b((&param_35));
            let _e109 = (*t_3);
            let _e111 = s[0u];
            let _e114 = s[1u];
            let _e118 = color_6;
            color_6 = (_e118 + (_e108 * min(((_e109 - _e111) * _e114), 1f)));
            let _e120 = stop;
            stop = (_e120 + 2f);
            continue;
        } else {
            break;
        }
        continuing {
            let _e122 = i;
            i = (_e122 + 1i);
        }
    }
    let _e124 = color_6;
    param_36 = _e124.xyz;
    let _e127 = color_6[3u];
    param_37 = _e127;
    let _e128 = spineLinearPma_u0028_vf3_u003b_f1_u003b((&param_36), (&param_37));
    color_6[0u] = _e128.x;
    color_6[1u] = _e128.y;
    color_6[2u] = _e128.z;
    let _e135 = color_6;
    return _e135;
}

fn atan2Turns_u0028_f1_u003b_f1_u003b(y: ptr<function, f32>, x: ptr<function, f32>) -> f32 {
    var ax: f32;
    var ay: f32;
    var z: f32;
    var a_1: f32;
    var local_7: f32;

    let _e83 = (*x);
    ax = abs(_e83);
    let _e85 = (*y);
    ay = abs(_e85);
    let _e87 = ax;
    let _e88 = ay;
    let _e90 = ax;
    let _e91 = ay;
    z = (min(_e87, _e88) / max(max(_e90, _e91), 0.00000000000000000001f));
    let _e95 = z;
    let _e98 = z;
    a_1 = ((0.16846226f - (0.04346225f * _e95)) * _e98);
    let _e100 = ay;
    let _e101 = ax;
    if (_e100 > _e101) {
        let _e103 = a_1;
        a_1 = (0.25f - _e103);
    }
    let _e105 = (*x);
    if (_e105 < 0f) {
        let _e107 = a_1;
        a_1 = (0.5f - _e107);
    }
    let _e109 = (*y);
    if (_e109 < 0f) {
        let _e111 = a_1;
        local_7 = -(_e111);
    } else {
        let _e113 = a_1;
        local_7 = _e113;
    }
    let _e114 = local_7;
    return _e114;
}

fn det_u0028_vf2_u003b_vf2_u003b(a_2: ptr<function, vec2<f32>>, b: ptr<function, vec2<f32>>) -> f32 {
    let _e79 = (*a_2)[0u];
    let _e81 = (*b)[1u];
    let _e84 = (*b)[0u];
    let _e86 = (*a_2)[1u];
    return ((_e79 * _e81) - (_e84 * _e86));
}

fn tileNoneRadial_u0028_f1_u003b_f1_u003b_f1_u003b(t_4: ptr<function, f32>, fw_1: ptr<function, f32>, offset: ptr<function, f32>) -> f32 {
    var lo: f32;
    var hi: f32;
    var hole: f32;
    var cover_1: f32;
    var local_8: f32;

    let _e84 = (*fw_1);
    if (_e84 <= 0f) {
        return 0f;
    }
    let _e86 = (*t_4);
    let _e87 = (*fw_1);
    lo = (_e86 - (_e87 * 0.5f));
    let _e90 = (*t_4);
    let _e91 = (*fw_1);
    hi = (_e90 + (_e91 * 0.5f));
    let _e94 = (*offset);
    hole = (-2f * _e94);
    let _e96 = hi;
    let _e98 = lo;
    let _e99 = hole;
    let _e104 = hi;
    let _e106 = lo;
    let _e107 = hole;
    let _e112 = (*fw_1);
    cover_1 = clamp(((max((min(_e96, 1f) - max(_e98, (_e99 - 1f))), 0f) - max((min(_e104, 0f) - max(_e106, _e107)), 0f)) / _e112), 0f, 1f);
    if true {
        let _e115 = cover_1;
        local_8 = _e115;
    } else {
        let _e116 = cover_1;
        local_8 = step(0.5f, _e116);
    }
    let _e118 = local_8;
    return _e118;
}

fn paint_u0028_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_b1_u003b(record_2: ptr<function, f32>, p_2: ptr<function, vec2<f32>>, dpdx_1: ptr<function, vec2<f32>>, dpdy_1: ptr<function, vec2<f32>>, gradient: ptr<function, bool>) -> vec4<f32> {
    var r0_1: vec4<f32>;
    var param_38: f32;
    var r1_1: vec4<f32>;
    var param_39: f32;
    var color_7: vec4<f32>;
    var type_25: f32;
    var colors_1: f32;
    var cover_2: f32;
    var none_1: bool;
    var t_5: f32;
    var param_40: f32;
    var param_41: f32;
    var d: vec2<f32>;
    var d2_: f32;
    var dt: vec2<f32>;
    var local_9: vec2<f32>;
    var param_42: f32;
    var param_43: f32;
    var param_44: f32;
    var d_1: vec2<f32>;
    var param_45: vec2<f32>;
    var param_46: vec2<f32>;
    var param_47: f32;
    var param_48: f32;
    var focal: vec4<f32>;
    var param_49: f32;
    var d_2: vec2<f32>;
    var de: f32;
    var root: f32;
    var dt_1: vec2<f32>;
    var param_50: f32;
    var param_51: f32;
    var param_52: f32;
    var param_53: f32;
    var param_54: f32;
    var param_55: f32;
    var param_56: f32;
    var param_57: f32;
    var param_58: f32;
    var param_59: f32;
    var param_60: f32;
    var param_61: vec4<f32>;
    var param_62: vec4<f32>;
    var param_63: vec2<f32>;
    var param_64: vec2<f32>;
    var param_65: vec2<f32>;

    let _e127 = (*record_2);
    param_38 = _e127;
    let _e128 = fetch_u0028_f1_u003b((&param_38));
    r0_1 = _e128;
    let _e129 = (*record_2);
    param_39 = (_e129 + 1f);
    let _e131 = fetch_u0028_f1_u003b((&param_39));
    r1_1 = _e131;
    color_7 = vec4<f32>(1f, 1f, 1f, 1f);
    let _e133 = r1_1[1u];
    type_25 = _e133;
    let _e134 = type_25;
    if (_e134 < 4f) {
        (*gradient) = true;
        let _e136 = (*record_2);
        colors_1 = (_e136 + 2f);
        cover_2 = 1f;
        let _e139 = r1_1[2u];
        none_1 = (_e139 == 3f);
        let _e141 = type_25;
        if (_e141 == 0f) {
            let _e143 = (*p_2);
            let _e144 = r0_1;
            let _e147 = r0_1;
            t_5 = dot((_e143 - _e144.xy), _e147.zw);
            let _e150 = none_1;
            if _e150 {
                let _e151 = r0_1;
                let _e153 = (*dpdx_1);
                let _e156 = r0_1;
                let _e158 = (*dpdy_1);
                let _e162 = t_5;
                param_40 = _e162;
                param_41 = (abs(dot(_e151.zw, _e153)) + abs(dot(_e156.zw, _e158)));
                let _e163 = tileNone_u0028_f1_u003b_f1_u003b((&param_40), (&param_41));
                cover_2 = _e163;
            }
        } else {
            let _e164 = type_25;
            if (_e164 == 1f) {
                let _e166 = (*p_2);
                let _e167 = r0_1;
                d = (_e166 - _e167.xy);
                let _e170 = d;
                let _e173 = r0_1[2u];
                let _e176 = r0_1[3u];
                t_5 = ((length(_e170) * _e173) - _e176);
                let _e178 = none_1;
                if _e178 {
                    let _e179 = d;
                    let _e180 = d;
                    d2_ = dot(_e179, _e180);
                    let _e182 = d2_;
                    if (_e182 > 0f) {
                        let _e184 = d;
                        let _e186 = r0_1[2u];
                        let _e187 = d2_;
                        local_9 = (_e184 * (_e186 * inverseSqrt(_e187)));
                    } else {
                        let _e192 = r0_1[2u];
                        local_9 = vec2<f32>(_e192, 0f);
                    }
                    let _e194 = local_9;
                    dt = _e194;
                    let _e195 = dt;
                    let _e196 = (*dpdx_1);
                    let _e199 = dt;
                    let _e200 = (*dpdy_1);
                    let _e204 = t_5;
                    param_42 = _e204;
                    param_43 = (abs(dot(_e195, _e196)) + abs(dot(_e199, _e200)));
                    let _e206 = r0_1[3u];
                    param_44 = _e206;
                    let _e207 = tileNoneRadial_u0028_f1_u003b_f1_u003b_f1_u003b((&param_42), (&param_43), (&param_44));
                    cover_2 = _e207;
                }
            } else {
                let _e208 = type_25;
                if (_e208 == 3f) {
                    let _e210 = (*p_2);
                    let _e211 = r0_1;
                    d_1 = (_e210 - _e211.xy);
                    let _e214 = r0_1;
                    param_45 = _e214.zw;
                    let _e216 = d_1;
                    param_46 = _e216;
                    let _e217 = det_u0028_vf2_u003b_vf2_u003b((&param_45), (&param_46));
                    let _e218 = r0_1;
                    let _e220 = d_1;
                    param_47 = _e217;
                    param_48 = dot(_e218.zw, _e220);
                    let _e222 = atan2Turns_u0028_f1_u003b_f1_u003b((&param_47), (&param_48));
                    t_5 = fract(_e222);
                } else {
                    let _e224 = colors_1;
                    param_49 = _e224;
                    let _e225 = fetch_u0028_f1_u003b((&param_49));
                    focal = _e225;
                    let _e226 = colors_1;
                    colors_1 = (_e226 + 1f);
                    let _e228 = (*p_2);
                    let _e229 = r0_1;
                    let _e233 = r0_1[2u];
                    d_2 = ((_e228 - _e229.xy) * _e233);
                    let _e235 = d_2;
                    let _e236 = focal;
                    de = dot(_e235, _e236.xy);
                    let _e239 = de;
                    let _e240 = de;
                    let _e242 = d_2;
                    let _e243 = d_2;
                    let _e246 = focal[3u];
                    root = sqrt(((_e239 * _e240) + (dot(_e242, _e243) * _e246)));
                    let _e250 = root;
                    let _e251 = de;
                    let _e254 = focal[2u];
                    let _e257 = r0_1[3u];
                    t_5 = (((_e250 - _e251) * _e254) - _e257);
                    let _e259 = none_1;
                    if _e259 {
                        let _e260 = de;
                        let _e261 = focal;
                        let _e265 = focal[3u];
                        let _e266 = d_2;
                        let _e269 = root;
                        let _e273 = focal;
                        let _e277 = focal[2u];
                        let _e279 = r0_1[2u];
                        dt_1 = (((((_e261.xy * _e260) + (_e266 * _e265)) / vec2(max(_e269, 0.00000000000000000001f))) - _e273.xy) * (_e277 * _e279));
                        let _e282 = dt_1;
                        let _e283 = (*dpdx_1);
                        let _e286 = dt_1;
                        let _e287 = (*dpdy_1);
                        let _e291 = t_5;
                        param_50 = _e291;
                        param_51 = (abs(dot(_e282, _e283)) + abs(dot(_e286, _e287)));
                        let _e293 = r0_1[3u];
                        param_52 = _e293;
                        let _e294 = tileNoneRadial_u0028_f1_u003b_f1_u003b_f1_u003b((&param_50), (&param_51), (&param_52));
                        cover_2 = _e294;
                    }
                }
            }
        }
        let _e295 = t_5;
        param_53 = _e295;
        let _e297 = r1_1[2u];
        param_54 = _e297;
        let _e298 = tile_u0028_f1_u003b_f1_u003b((&param_53), (&param_54));
        param_55 = _e298;
        let _e299 = colors_1;
        param_56 = _e299;
        let _e301 = r1_1[0u];
        param_57 = _e301;
        let _e302 = ramp_u0028_f1_u003b_f1_u003b_f1_u003b((&param_55), (&param_56), (&param_57));
        let _e303 = cover_2;
        color_7 = (_e302 * _e303);
        let _e306 = r1_1[3u];
        if (_e306 == 0f) {
            let _e308 = color_7;
            return _e308;
        }
        let _e310 = r1_1[3u];
        let _e311 = (*record_2);
        (*record_2) = (_e311 + _e310);
        let _e313 = (*record_2);
        param_58 = _e313;
        let _e314 = fetch_u0028_f1_u003b((&param_58));
        r0_1 = _e314;
        let _e315 = (*record_2);
        param_59 = (_e315 + 1f);
        let _e317 = fetch_u0028_f1_u003b((&param_59));
        r1_1 = _e317;
    }
    let _e318 = color_7;
    let _e319 = (*record_2);
    param_60 = _e319;
    let _e320 = r0_1;
    param_61 = _e320;
    let _e321 = r1_1;
    param_62 = _e321;
    let _e322 = (*p_2);
    param_63 = _e322;
    let _e323 = (*dpdx_1);
    param_64 = _e323;
    let _e324 = (*dpdy_1);
    param_65 = _e324;
    let _e325 = sampled_u0028_f1_u003b_vf4_u003b_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b((&param_60), (&param_61), (&param_62), (&param_63), (&param_64), (&param_65));
    return (_e318 * _e325);
}

fn lightRecord_u0028_vf4_u003b(color_8: ptr<function, vec4<f32>>) -> f32 {
    var additive: f32;
    var param_66: vec3<f32>;
    var param_67: f32;

    let _e81 = (*color_8)[3u];
    additive = floor((_e81 * 0.5f));
    let _e84 = additive;
    let _e87 = (*color_8)[3u];
    (*color_8)[3u] = (_e87 - (_e84 * 2f));
    let _e90 = (*color_8);
    param_66 = _e90.xyz;
    let _e93 = (*color_8)[3u];
    param_67 = _e93;
    let _e94 = spineLinearPma_u0028_vf3_u003b_f1_u003b((&param_66), (&param_67));
    (*color_8)[0u] = _e94.x;
    (*color_8)[1u] = _e94.y;
    (*color_8)[2u] = _e94.z;
    let _e101 = additive;
    return (1f - (_e101 * 0.003921569f));
}

fn crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b(winding: ptr<function, f32>, crossWeight: ptr<function, f32>, dist2_: ptr<function, f32>, near: ptr<function, vec2<f32>>, dpdx_2: ptr<function, vec2<f32>>, dpdy_2: ptr<function, vec2<f32>>, aaScale: ptr<function, f32>) -> f32 {
    var cover_3: f32;
    var invDist: f32;
    var dist: f32;
    var aa: f32;
    var local_10: f32;

    let _e88 = (*winding);
    cover_3 = abs(_e88);
    let _e90 = cover_3;
    if (_e90 >= 1f) {
        return 1f;
    }
    if false {
        let _e92 = cover_3;
        return _e92;
    }
    let _e93 = (*dist2_);
    invDist = inverseSqrt(max(_e93, 0.000000000000000000000000000001f));
    let _e96 = (*dist2_);
    let _e97 = invDist;
    dist = (_e96 * _e97);
    let _e99 = (*near);
    let _e100 = (*dpdx_2);
    let _e103 = (*near);
    let _e104 = (*dpdy_2);
    let _e108 = invDist;
    let _e110 = (*aaScale);
    aa = max((((abs(dot(_e99, _e100)) + abs(dot(_e103, _e104))) * _e108) * _e110), 0.00000000000000000001f);
    let _e113 = cover_3;
    if (_e113 > 0.5f) {
        let _e115 = dist;
        local_10 = -(_e115);
    } else {
        let _e117 = dist;
        local_10 = _e117;
    }
    let _e118 = local_10;
    let _e119 = aa;
    let _e123 = cover_3;
    let _e124 = (*crossWeight);
    return mix(clamp((0.5f - (_e118 / _e119)), 0f, 1f), _e123, _e124);
}

fn rootsX_u0028_vf2_u003b_vf2_u003b_vf2_u003b(p1_: ptr<function, vec2<f32>>, p2_: ptr<function, vec2<f32>>, p3_: ptr<function, vec2<f32>>) -> vec2<f32> {
    var a_3: vec2<f32>;
    var b_1: vec2<f32>;
    var t_6: vec2<f32>;
    var discriminant: f32;
    var root_1: f32;
    var q: f32;
    var local_11: f32;
    var local_12: vec2<f32>;

    let _e87 = (*p1_);
    let _e88 = (*p2_);
    let _e91 = (*p3_);
    a_3 = ((_e87 - (_e88 * 2f)) + _e91);
    let _e93 = (*p1_);
    let _e94 = (*p2_);
    b_1 = (_e93 - _e94);
    let _e97 = a_3[1u];
    let _e100 = b_1[1u];
    let _e103 = b_1[1u];
    let _e105 = a_3[1u];
    if (abs(_e97) < (0.004f * (abs(_e100) + abs((_e103 - _e105))))) {
        let _e112 = (*p1_)[1u];
        let _e115 = (*p3_)[1u];
        if ((_e112 < 0f) == (_e115 < 0f)) {
            return vec2<f32>(-1000000000f, -1000000000f);
        }
        let _e119 = (*p1_)[1u];
        let _e121 = (*p1_)[1u];
        let _e123 = (*p3_)[1u];
        t_6 = vec2((_e119 / (_e121 - _e123)));
    } else {
        let _e128 = b_1[1u];
        let _e130 = b_1[1u];
        let _e133 = a_3[1u];
        let _e135 = (*p1_)[1u];
        discriminant = ((_e128 * _e130) - (_e133 * _e135));
        let _e138 = discriminant;
        if (_e138 <= 0f) {
            let _e141 = b_1[1u];
            let _e143 = a_3[1u];
            t_6 = vec2((_e141 / _e143));
        } else {
            let _e146 = discriminant;
            root_1 = sqrt(_e146);
            let _e149 = b_1[1u];
            let _e151 = b_1[1u];
            if (_e151 < 0f) {
                let _e153 = root_1;
                local_11 = -(_e153);
            } else {
                let _e155 = root_1;
                local_11 = _e155;
            }
            let _e156 = local_11;
            q = (_e149 + _e156);
            let _e159 = b_1[1u];
            if (_e159 < 0f) {
                let _e161 = q;
                let _e163 = a_3[1u];
                let _e166 = (*p1_)[1u];
                let _e167 = q;
                local_12 = vec2<f32>((_e161 / _e163), (_e166 / _e167));
            } else {
                let _e171 = (*p1_)[1u];
                let _e172 = q;
                let _e174 = q;
                let _e176 = a_3[1u];
                local_12 = vec2<f32>((_e171 / _e172), (_e174 / _e176));
            }
            let _e179 = local_12;
            t_6 = _e179;
        }
    }
    let _e181 = a_3[0u];
    let _e182 = t_6;
    let _e185 = b_1[0u];
    let _e189 = t_6;
    let _e192 = (*p1_)[0u];
    return ((((_e182 * _e181) - vec2((_e185 * 2f))) * _e189) + vec2(_e192));
}

fn rootCode_u0028_f1_u003b_f1_u003b_f1_u003b(y1_: ptr<function, f32>, y2_: ptr<function, f32>, y3_: ptr<function, f32>) -> vec2<f32> {
    var code: i32;

    let _e80 = (*y1_);
    let _e83 = (*y2_);
    let _e87 = (*y3_);
    code = (11892i >> bitcast<u32>(((select(0i, 1i, (_e80 < 0f)) | select(0i, 2i, (_e83 < 0f))) | select(0i, 4i, (_e87 < 0f)))));
    let _e93 = code;
    let _e97 = code;
    return vec2<f32>(select(0f, 1f, ((_e93 & 1i) != 0i)), select(0f, 1f, ((_e97 & 256i) != 0i)));
}

fn crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b(a_4: ptr<function, vec2<f32>>, b_2: ptr<function, vec2<f32>>, c_4: ptr<function, vec2<f32>>, invAaX: ptr<function, f32>, winding_1: ptr<function, f32>, crossWeight_1: ptr<function, f32>) {
    var code_1: vec2<f32>;
    var param_68: f32;
    var param_69: f32;
    var param_70: f32;
    var x_1: vec2<f32>;
    var param_71: vec2<f32>;
    var param_72: vec2<f32>;
    var param_73: vec2<f32>;

    let _e91 = (*a_4)[1u];
    param_68 = _e91;
    let _e93 = (*b_2)[1u];
    param_69 = _e93;
    let _e95 = (*c_4)[1u];
    param_70 = _e95;
    let _e96 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_68), (&param_69), (&param_70));
    code_1 = _e96;
    let _e98 = code_1[0u];
    let _e100 = code_1[1u];
    if ((_e98 + _e100) == 0f) {
        return;
    }
    let _e103 = (*a_4);
    param_71 = _e103;
    let _e104 = (*b_2);
    param_72 = _e104;
    let _e105 = (*c_4);
    param_73 = _e105;
    let _e106 = rootsX_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_71), (&param_72), (&param_73));
    let _e107 = (*invAaX);
    x_1 = (_e106 * _e107);
    let _e110 = code_1[0u];
    if (_e110 > 0f) {
        let _e113 = x_1[0u];
        let _e116 = (*winding_1);
        (*winding_1) = (_e116 + clamp((_e113 + 0.5f), 0f, 1f));
        if true {
            let _e118 = (*crossWeight_1);
            let _e120 = x_1[0u];
            (*crossWeight_1) = max(_e118, clamp((1f - (abs(_e120) * 2f)), 0f, 1f));
        }
    }
    let _e127 = code_1[1u];
    if (_e127 > 0f) {
        let _e130 = x_1[1u];
        let _e133 = (*winding_1);
        (*winding_1) = (_e133 - clamp((_e130 + 0.5f), 0f, 1f));
        if true {
            let _e135 = (*crossWeight_1);
            let _e137 = x_1[1u];
            (*crossWeight_1) = max(_e135, clamp((1f - (abs(_e137) * 2f)), 0f, 1f));
        }
    }
    return;
}

fn nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b(b0_: ptr<function, vec2<f32>>, b1_: ptr<function, vec2<f32>>, b2_: ptr<function, vec2<f32>>, dist2_1: ptr<function, f32>, near_1: ptr<function, vec2<f32>>) {
    var leg: vec2<f32>;
    var chord: vec2<f32>;
    var chord2_: f32;
    var a_5: f32;
    var param_74: vec2<f32>;
    var param_75: vec2<f32>;
    var b_3: f32;
    var param_76: vec2<f32>;
    var param_77: vec2<f32>;
    var d_3: f32;
    var param_78: vec2<f32>;
    var param_79: vec2<f32>;
    var s_1: f32;
    var invChord2_: f32;
    var local_13: f32;
    var u: f32;
    var lambda: f32;
    var t_7: f32;
    var gradient_1: vec2<f32>;
    var gradient2_: f32;
    var b0p: vec2<f32>;
    var param_80: vec2<f32>;
    var param_81: vec2<f32>;
    var param_82: vec2<f32>;
    var param_83: vec2<f32>;
    var v: vec2<f32>;
    var d2_1: f32;

    let _e108 = (*b1_);
    let _e109 = (*b0_);
    leg = (_e108 - _e109);
    let _e111 = (*b2_);
    let _e112 = (*b0_);
    chord = (_e111 - _e112);
    let _e114 = chord;
    let _e115 = chord;
    chord2_ = dot(_e114, _e115);
    let _e117 = (*b0_);
    param_74 = _e117;
    let _e118 = (*b2_);
    param_75 = _e118;
    let _e119 = det_u0028_vf2_u003b_vf2_u003b((&param_74), (&param_75));
    a_5 = _e119;
    let _e120 = (*b1_);
    param_76 = _e120;
    let _e121 = (*b0_);
    param_77 = _e121;
    let _e122 = det_u0028_vf2_u003b_vf2_u003b((&param_76), (&param_77));
    b_3 = (2f * _e122);
    let _e124 = (*b2_);
    param_78 = _e124;
    let _e125 = (*b1_);
    param_79 = _e125;
    let _e126 = det_u0028_vf2_u003b_vf2_u003b((&param_78), (&param_79));
    d_3 = (2f * _e126);
    let _e128 = a_5;
    let _e130 = b_3;
    let _e132 = d_3;
    s_1 = (((2f * _e128) + _e130) + _e132);
    let _e134 = s_1;
    let _e135 = s_1;
    let _e137 = chord2_;
    let _e139 = chord2_;
    if ((_e134 * _e135) <= ((0.04f * _e137) * _e139)) {
        let _e142 = chord2_;
        if (_e142 > 0f) {
            let _e144 = chord2_;
            local_13 = (1f / _e144);
        } else {
            local_13 = 0f;
        }
        let _e146 = local_13;
        invChord2_ = _e146;
        let _e147 = (*b0_);
        let _e148 = chord;
        let _e151 = invChord2_;
        u = clamp((-(dot(_e147, _e148)) * _e151), 0f, 1f);
        let _e154 = leg;
        let _e155 = chord;
        let _e157 = invChord2_;
        lambda = (dot(_e154, _e155) * _e157);
        let _e159 = u;
        let _e160 = lambda;
        let _e161 = lambda;
        let _e162 = lambda;
        let _e164 = lambda;
        let _e167 = u;
        t_7 = clamp((_e159 / max((_e160 + sqrt(max(((_e161 * _e162) + ((1f - (2f * _e164)) * _e167)), 0f))), 0.00000000000000000001f)), 0f, 1f);
    } else {
        let _e176 = b_3;
        let _e177 = (*b2_);
        let _e178 = (*b1_);
        let _e181 = d_3;
        let _e182 = leg;
        let _e185 = a_5;
        let _e186 = chord;
        gradient_1 = (((((_e177 - _e178) * _e176) + (_e182 * _e181)) + (_e186 * _e185)) * 2f);
        let _e191 = gradient_1[1u];
        let _e193 = gradient_1[0u];
        gradient_1 = vec2<f32>(_e191, -(_e193));
        let _e196 = gradient_1;
        let _e197 = gradient_1;
        gradient2_ = dot(_e196, _e197);
        let _e199 = gradient2_;
        let _e200 = s_1;
        let _e202 = s_1;
        let _e204 = chord2_;
        if (_e199 < (((0.000001f * _e200) * _e202) * _e204)) {
            let _e207 = (*b0_);
            let _e208 = (*b0_);
            let _e210 = (*b2_);
            let _e211 = (*b2_);
            t_7 = select(1f, 0f, (dot(_e207, _e208) < dot(_e210, _e211)));
        } else {
            let _e215 = (*b0_);
            let _e216 = b_3;
            let _e217 = d_3;
            let _e219 = a_5;
            let _e220 = a_5;
            let _e223 = gradient_1;
            let _e225 = gradient2_;
            b0p = (_e215 + ((_e223 * ((_e216 * _e217) - (_e219 * _e220))) / vec2(_e225)));
            let _e229 = b0p;
            param_80 = _e229;
            let _e230 = chord;
            param_81 = _e230;
            let _e231 = det_u0028_vf2_u003b_vf2_u003b((&param_80), (&param_81));
            let _e232 = leg;
            param_82 = _e232;
            let _e233 = b0p;
            param_83 = _e233;
            let _e234 = det_u0028_vf2_u003b_vf2_u003b((&param_82), (&param_83));
            let _e237 = s_1;
            t_7 = clamp(((_e231 + (2f * _e234)) / _e237), 0f, 1f);
        }
    }
    let _e240 = (*b0_);
    let _e241 = leg;
    let _e243 = chord;
    let _e244 = leg;
    let _e247 = t_7;
    let _e250 = t_7;
    v = (_e240 + (((_e241 * 2f) + ((_e243 - (_e244 * 2f)) * _e247)) * _e250));
    let _e253 = v;
    let _e254 = v;
    d2_1 = dot(_e253, _e254);
    let _e256 = d2_1;
    let _e257 = (*dist2_1);
    if (_e256 < _e257) {
        let _e259 = d2_1;
        (*dist2_1) = _e259;
        let _e260 = v;
        (*near_1) = _e260;
    }
    return;
}

fn blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b(a_6: ptr<function, vec2<f32>>, b_4: ptr<function, vec2<f32>>, c_5: ptr<function, vec2<f32>>, y_1: ptr<function, f32>, interval: ptr<function, f32>, invRadius: ptr<function, f32>, winding_2: ptr<function, f32>) {
    var code_2: vec2<f32>;
    var param_84: f32;
    var param_85: f32;
    var param_86: f32;
    var u_1: f32;
    var weight: f32;
    var x_2: vec2<f32>;
    var param_87: vec2<f32>;
    var param_88: vec2<f32>;
    var param_89: vec2<f32>;

    let _e94 = (*a_6)[1u];
    let _e95 = (*y_1);
    let _e98 = (*b_4)[1u];
    let _e99 = (*y_1);
    let _e102 = (*c_5)[1u];
    let _e103 = (*y_1);
    param_84 = (_e94 - _e95);
    param_85 = (_e98 - _e99);
    param_86 = (_e102 - _e103);
    let _e105 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_84), (&param_85), (&param_86));
    code_2 = _e105;
    let _e107 = code_2[0u];
    let _e109 = code_2[1u];
    if ((_e107 + _e109) == 0f) {
        return;
    }
    let _e112 = (*y_1);
    let _e113 = (*invRadius);
    u_1 = (_e112 * _e113);
    let _e115 = u_1;
    let _e116 = u_1;
    let _e119 = (*interval);
    let _e121 = (*invRadius);
    weight = ((1f - (_e115 * _e116)) * ((0.375f * _e119) * _e121));
    let _e125 = (*a_6)[0u];
    let _e127 = (*a_6)[1u];
    let _e128 = (*y_1);
    let _e132 = (*b_4)[0u];
    let _e134 = (*b_4)[1u];
    let _e135 = (*y_1);
    let _e139 = (*c_5)[0u];
    let _e141 = (*c_5)[1u];
    let _e142 = (*y_1);
    param_87 = vec2<f32>(_e125, (_e127 - _e128));
    param_88 = vec2<f32>(_e132, (_e134 - _e135));
    param_89 = vec2<f32>(_e139, (_e141 - _e142));
    let _e145 = rootsX_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_87), (&param_88), (&param_89));
    let _e146 = (*invRadius);
    x_2 = (_e145 * _e146);
    let _e149 = code_2[0u];
    if (_e149 > 0f) {
        let _e151 = weight;
        let _e153 = x_2[0u];
        let _e156 = (*winding_2);
        (*winding_2) = (_e156 + (_e151 * smoothstep(-1f, 1f, _e153)));
    }
    let _e159 = code_2[1u];
    if (_e159 > 0f) {
        let _e161 = weight;
        let _e163 = x_2[1u];
        let _e166 = (*winding_2);
        (*winding_2) = (_e166 - (_e161 * smoothstep(-1f, 1f, _e163)));
    }
    return;
}

fn blurSegment_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b(a_7: ptr<function, vec2<f32>>, b_5: ptr<function, vec2<f32>>, c_6: ptr<function, vec2<f32>>, xSpan: ptr<function, f32>, radius: ptr<function, f32>, invRadius_1: ptr<function, f32>, winding_3: ptr<function, f32>) {
    var yMin: f32;
    var yMax: f32;
    var curve: f32;
    var tExtremum: f32;
    var local_14: f32;
    var yExtremum: f32;
    var local_15: f32;
    var ySpan: f32;
    var spans: f32;
    var spanLo: f32;
    var interval_1: f32;
    var i_1: i32;
    var y_2: f32;
    var param_90: vec2<f32>;
    var param_91: vec2<f32>;
    var param_92: vec2<f32>;
    var param_93: f32;
    var param_94: f32;
    var param_95: f32;
    var param_96: f32;
    var param_97: vec2<f32>;
    var param_98: vec2<f32>;
    var param_99: vec2<f32>;
    var param_100: f32;
    var param_101: f32;
    var param_102: f32;
    var param_103: f32;
    var tipLo: f32;
    var tip: f32;
    var param_104: vec2<f32>;
    var param_105: vec2<f32>;
    var param_106: vec2<f32>;
    var param_107: f32;
    var param_108: f32;
    var param_109: f32;
    var param_110: f32;
    var param_111: vec2<f32>;
    var param_112: vec2<f32>;
    var param_113: vec2<f32>;
    var param_114: f32;
    var param_115: f32;
    var param_116: f32;
    var param_117: f32;
    var phi_1164_: bool;

    let _e127 = (*a_7)[1u];
    let _e129 = (*c_6)[1u];
    yMin = min(_e127, _e129);
    let _e132 = (*a_7)[1u];
    let _e134 = (*c_6)[1u];
    yMax = max(_e132, _e134);
    let _e137 = (*a_7)[1u];
    let _e139 = (*b_5)[1u];
    let _e143 = (*c_6)[1u];
    curve = ((_e137 - (2f * _e139)) + _e143);
    let _e145 = curve;
    if (_e145 != 0f) {
        let _e148 = (*a_7)[1u];
        let _e150 = (*b_5)[1u];
        let _e152 = curve;
        local_14 = ((_e148 - _e150) / _e152);
    } else {
        local_14 = 0f;
    }
    let _e154 = local_14;
    tExtremum = _e154;
    let _e155 = tExtremum;
    let _e157 = tExtremum;
    if ((_e155 > 0f) && (_e157 < 1f)) {
        let _e160 = curve;
        let _e161 = tExtremum;
        let _e164 = (*b_5)[1u];
        let _e166 = (*a_7)[1u];
        let _e170 = tExtremum;
        let _e173 = (*a_7)[1u];
        local_15 = ((((_e160 * _e161) + (2f * (_e164 - _e166))) * _e170) + _e173);
    } else {
        let _e175 = yMax;
        local_15 = _e175;
    }
    let _e176 = local_15;
    yExtremum = _e176;
    let _e177 = yMax;
    let _e178 = yMin;
    ySpan = (_e177 - _e178);
    spans = 2f;
    if true {
        let _e180 = (*xSpan);
        let _e181 = ySpan;
        let _e182 = (*radius);
        let _e186 = ySpan;
        let _e190 = (*invRadius_1);
        spans = clamp(ceil(((((_e180 * min(_e181, (2f * _e182))) / max(_e186, 0.00000000000000000001f)) * 0.5f) * _e190)), 2f, 3f);
    }
    let _e194 = yMin;
    let _e195 = (*radius);
    spanLo = max(_e194, -(_e195));
    let _e198 = yMax;
    let _e199 = (*radius);
    let _e201 = spanLo;
    let _e203 = spans;
    interval_1 = ((min(_e198, _e199) - _e201) / _e203);
    let _e205 = interval_1;
    if (_e205 > 0f) {
        i_1 = 0i;
        loop {
            let _e207 = i_1;
            if (_e207 < 3i) {
                phi_1164_ = true;
                if true {
                    let _e209 = i_1;
                    let _e211 = spans;
                    phi_1164_ = (f32(_e209) >= _e211);
                }
                let _e214 = phi_1164_;
                if _e214 {
                    break;
                }
                let _e215 = spanLo;
                let _e216 = interval_1;
                let _e217 = i_1;
                y_2 = (_e215 + (_e216 * f32(_e217)));
                let _e221 = y_2;
                let _e222 = interval_1;
                let _e225 = (*a_7);
                param_90 = _e225;
                let _e226 = (*b_5);
                param_91 = _e226;
                let _e227 = (*c_6);
                param_92 = _e227;
                param_93 = (_e221 + (_e222 * 0.21132486f));
                let _e228 = interval_1;
                param_94 = _e228;
                let _e229 = (*invRadius_1);
                param_95 = _e229;
                let _e230 = (*winding_3);
                param_96 = _e230;
                blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_90), (&param_91), (&param_92), (&param_93), (&param_94), (&param_95), (&param_96));
                let _e231 = param_96;
                (*winding_3) = _e231;
                let _e232 = y_2;
                let _e233 = interval_1;
                let _e236 = (*a_7);
                param_97 = _e236;
                let _e237 = (*b_5);
                param_98 = _e237;
                let _e238 = (*c_6);
                param_99 = _e238;
                param_100 = (_e232 + (_e233 * 0.7886751f));
                let _e239 = interval_1;
                param_101 = _e239;
                let _e240 = (*invRadius_1);
                param_102 = _e240;
                let _e241 = (*winding_3);
                param_103 = _e241;
                blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_97), (&param_98), (&param_99), (&param_100), (&param_101), (&param_102), (&param_103));
                let _e242 = param_103;
                (*winding_3) = _e242;
                continue;
            } else {
                break;
            }
            continuing {
                let _e243 = i_1;
                i_1 = (_e243 + 1i);
            }
        }
    }
    let _e245 = yExtremum;
    let _e246 = yMax;
    let _e248 = (*radius);
    tipLo = max(min(_e245, _e246), -(_e248));
    let _e251 = yExtremum;
    let _e252 = yMin;
    let _e254 = (*radius);
    let _e256 = tipLo;
    tip = (min(max(_e251, _e252), _e254) - _e256);
    let _e258 = tip;
    if (_e258 > 0f) {
        let _e260 = tipLo;
        let _e261 = tip;
        let _e264 = (*a_7);
        param_104 = _e264;
        let _e265 = (*b_5);
        param_105 = _e265;
        let _e266 = (*c_6);
        param_106 = _e266;
        param_107 = (_e260 + (_e261 * 0.21132486f));
        let _e267 = tip;
        param_108 = _e267;
        let _e268 = (*invRadius_1);
        param_109 = _e268;
        let _e269 = (*winding_3);
        param_110 = _e269;
        blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_104), (&param_105), (&param_106), (&param_107), (&param_108), (&param_109), (&param_110));
        let _e270 = param_110;
        (*winding_3) = _e270;
        let _e271 = tipLo;
        let _e272 = tip;
        let _e275 = (*a_7);
        param_111 = _e275;
        let _e276 = (*b_5);
        param_112 = _e276;
        let _e277 = (*c_6);
        param_113 = _e277;
        param_114 = (_e271 + (_e272 * 0.7886751f));
        let _e278 = tip;
        param_115 = _e278;
        let _e279 = (*invRadius_1);
        param_116 = _e279;
        let _e280 = (*winding_3);
        param_117 = _e280;
        blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_111), (&param_112), (&param_113), (&param_114), (&param_115), (&param_116), (&param_117));
        let _e281 = param_117;
        (*winding_3) = _e281;
    }
    return;
}

fn wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b(y1_1: ptr<function, f32>, y2_1: ptr<function, f32>, y3_1: ptr<function, f32>) -> f32 {
    var code_3: vec2<f32>;
    var param_118: f32;
    var param_119: f32;
    var param_120: f32;

    let _e83 = (*y1_1);
    param_118 = _e83;
    let _e84 = (*y2_1);
    param_119 = _e84;
    let _e85 = (*y3_1);
    param_120 = _e85;
    let _e86 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_118), (&param_119), (&param_120));
    code_3 = _e86;
    let _e88 = code_3[0u];
    let _e90 = code_3[1u];
    return (_e88 - _e90);
}

fn coverage_u0028_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf4_u003b(slab: ptr<function, vec4<f32>>, p_3: ptr<function, vec2<f32>>, shapeShift: ptr<function, vec2<f32>>, dpdx_3: ptr<function, vec2<f32>>, dpdy_3: ptr<function, vec2<f32>>, aaScale_1: ptr<function, f32>, feather: ptr<function, vec4<f32>>) -> f32 {
    var footprint: vec2<f32>;
    var footprintMax: f32;
    var aa_1: f32;
    var invAaX_1: f32;
    var radius_1: f32;
    var invRadius_2: f32;
    var innerFade: f32;
    var inner: bool;
    var innerBlend: bool;
    var blur: bool;
    var crisp: bool;
    var window: f32;
    var local_16: f32;
    var dist2_2: f32;
    var winding_4: f32;
    var crossWeight_2: f32;
    var blurWinding: f32;
    var shapeDist2_: f32;
    var shapeWinding: f32;
    var shapeCrossWeight: f32;
    var near_2: vec2<f32>;
    var shapeNear: vec2<f32>;
    var count: i32;
    var indexTexel: f32;
    var i_2: i32;
    var indices: vec4<f32>;
    var param_121: f32;
    var lane: i32;
    var segment: f32;
    var ys: vec4<f32>;
    var param_122: f32;
    var ay_1: f32;
    var by: f32;
    var cy: f32;
    var xLo: f32;
    var param_123: f32;
    var param_124: f32;
    var param_125: f32;
    var param_126: f32;
    var param_127: f32;
    var param_128: f32;
    var xs: vec4<f32>;
    var param_129: f32;
    var xHi: f32;
    var a_8: vec2<f32>;
    var b_6: vec2<f32>;
    var c_7: vec2<f32>;
    var param_130: vec2<f32>;
    var param_131: vec2<f32>;
    var param_132: vec2<f32>;
    var param_133: f32;
    var param_134: f32;
    var param_135: f32;
    var param_136: f32;
    var dx_1: f32;
    var param_137: vec2<f32>;
    var param_138: vec2<f32>;
    var param_139: vec2<f32>;
    var param_140: f32;
    var param_141: vec2<f32>;
    var param_142: vec2<f32>;
    var param_143: vec2<f32>;
    var param_144: vec2<f32>;
    var param_145: f32;
    var param_146: f32;
    var param_147: f32;
    var sa: vec2<f32>;
    var sb: vec2<f32>;
    var sc: vec2<f32>;
    var shapeLo: f32;
    var shapeHi: f32;
    var param_148: f32;
    var param_149: f32;
    var param_150: f32;
    var shapeDx: f32;
    var param_151: vec2<f32>;
    var param_152: vec2<f32>;
    var param_153: vec2<f32>;
    var param_154: f32;
    var param_155: vec2<f32>;
    var param_156: vec2<f32>;
    var param_157: vec2<f32>;
    var param_158: vec2<f32>;
    var param_159: f32;
    var param_160: f32;
    var param_161: f32;
    var fillAlpha: f32;
    var local_17: f32;
    var param_162: f32;
    var param_163: f32;
    var param_164: f32;
    var param_165: vec2<f32>;
    var param_166: vec2<f32>;
    var param_167: vec2<f32>;
    var param_168: f32;
    var alpha_2: f32;
    var local_18: f32;
    var shapeAlpha: f32;
    var param_169: f32;
    var param_170: f32;
    var param_171: f32;
    var param_172: vec2<f32>;
    var param_173: vec2<f32>;
    var param_174: vec2<f32>;
    var param_175: f32;
    var crispInner: f32;
    var shadow: f32;
    var local_19: f32;
    var phi_1347_: bool;
    var phi_1348_: bool;
    var phi_1591_: bool;

    let _e191 = (*dpdx_3);
    let _e193 = (*dpdy_3);
    footprint = (abs(_e191) + abs(_e193));
    let _e197 = footprint[0u];
    let _e199 = footprint[1u];
    footprintMax = max(_e197, _e199);
    let _e201 = footprintMax;
    let _e202 = (*aaScale_1);
    aa_1 = max((_e201 * _e202), 0.00000000000000000001f);
    let _e206 = footprint[0u];
    let _e207 = (*aaScale_1);
    invAaX_1 = (1f / max((_e206 * _e207), 0.00000000000000000001f));
    radius_1 = 0f;
    invRadius_2 = 0f;
    innerFade = 1f;
    inner = false;
    innerBlend = false;
    blur = false;
    let _e212 = (*feather)[0u];
    if (_e212 >= 0f) {
        let _e215 = (*feather)[0u];
        let _e216 = aa_1;
        radius_1 = max(_e215, (_e216 * 0.5f));
        let _e219 = radius_1;
        invRadius_2 = (1f / _e219);
        let _e222 = (*feather)[3u];
        inner = (_e222 > 0.5f);
        let _e224 = inner;
        if _e224 {
            let _e226 = (*feather)[0u];
            blur = (_e226 > 0f);
            let _e228 = blur;
            if _e228 {
                let _e230 = (*feather)[0u];
                let _e231 = footprintMax;
                innerFade = min((_e230 / max(_e231, 0.00000000000000000001f)), 1f);
                let _e235 = innerFade;
                let _e236 = (_e235 < 1f);
                phi_1348_ = _e236;
                if _e236 {
                    let _e238 = (*feather)[1u];
                    let _e239 = (_e238 != 0f);
                    phi_1347_ = _e239;
                    if !(_e239) {
                        let _e242 = (*feather)[2u];
                        phi_1347_ = (_e242 != 0f);
                    }
                    let _e245 = phi_1347_;
                    phi_1348_ = _e245;
                }
                let _e247 = phi_1348_;
                innerBlend = _e247;
            }
        } else {
            let _e249 = (*feather)[0u];
            let _e251 = footprint[0u];
            let _e253 = footprint[1u];
            blur = (_e249 > (min(_e251, _e253) * 0.5f));
        }
    }
    let _e257 = blur;
    let _e259 = innerBlend;
    crisp = (!(_e257) || _e259);
    let _e261 = aa_1;
    let _e262 = radius_1;
    let _e264 = inner;
    if _e264 {
        let _e266 = (*shapeShift)[0u];
        local_16 = abs(_e266);
    } else {
        local_16 = 0f;
    }
    let _e268 = local_16;
    window = ((_e261 + _e262) + _e268);
    dist2_2 = 100000000000000000000f;
    winding_4 = 0f;
    crossWeight_2 = 0f;
    blurWinding = 0f;
    shapeDist2_ = 100000000000000000000f;
    shapeWinding = 0f;
    shapeCrossWeight = 0f;
    near_2 = vec2<f32>(0f, 0f);
    shapeNear = vec2<f32>(0f, 0f);
    let _e271 = (*slab)[1u];
    count = i32(_e271);
    let _e274 = (*slab)[0u];
    indexTexel = _e274;
    i_2 = 0i;
    loop {
        let _e275 = i_2;
        if (_e275 < 256i) {
            let _e277 = i_2;
            let _e278 = count;
            if (_e277 >= _e278) {
                break;
            }
            let _e280 = indexTexel;
            param_121 = _e280;
            let _e281 = fetch_u0028_f1_u003b((&param_121));
            indices = _e281;
            let _e282 = indexTexel;
            indexTexel = (_e282 + 1f);
            lane = 0i;
            loop {
                let _e284 = lane;
                if (_e284 < 4i) {
                    let _e286 = i_2;
                    let _e287 = lane;
                    let _e289 = count;
                    if ((_e286 + _e287) >= _e289) {
                        break;
                    }
                    let _e292 = (*slab)[0u];
                    let _e294 = indices[0u];
                    segment = (_e292 - _e294);
                    let _e296 = indices;
                    indices = _e296.yzwx;
                    let _e298 = segment;
                    param_122 = _e298;
                    let _e299 = fetch_u0028_f1_u003b((&param_122));
                    ys = _e299;
                    let _e301 = ys[0u];
                    let _e303 = (*p_3)[1u];
                    ay_1 = (_e301 - _e303);
                    let _e306 = ys[1u];
                    let _e308 = (*p_3)[1u];
                    by = (_e306 - _e308);
                    let _e311 = ys[2u];
                    let _e313 = (*p_3)[1u];
                    cy = (_e311 - _e313);
                    let _e316 = ys[3u];
                    let _e318 = (*p_3)[0u];
                    xLo = (_e316 - _e318);
                    let _e320 = xLo;
                    let _e321 = window;
                    if (_e320 > _e321) {
                        let _e323 = blur;
                        if _e323 {
                            let _e324 = ay_1;
                            let _e325 = invRadius_2;
                            let _e328 = cy;
                            let _e329 = invRadius_2;
                            let _e333 = blurWinding;
                            blurWinding = (_e333 + (smoothstep(-1f, 1f, (_e324 * _e325)) - smoothstep(-1f, 1f, (_e328 * _e329))));
                        }
                        let _e335 = crisp;
                        if _e335 {
                            let _e336 = ay_1;
                            param_123 = _e336;
                            let _e337 = by;
                            param_124 = _e337;
                            let _e338 = cy;
                            param_125 = _e338;
                            let _e339 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_123), (&param_124), (&param_125));
                            let _e340 = winding_4;
                            winding_4 = (_e340 + _e339);
                        }
                        let _e342 = inner;
                        if _e342 {
                            let _e343 = ay_1;
                            let _e345 = (*shapeShift)[1u];
                            let _e347 = by;
                            let _e349 = (*shapeShift)[1u];
                            let _e351 = cy;
                            let _e353 = (*shapeShift)[1u];
                            param_126 = (_e343 + _e345);
                            param_127 = (_e347 + _e349);
                            param_128 = (_e351 + _e353);
                            let _e355 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_126), (&param_127), (&param_128));
                            let _e356 = shapeWinding;
                            shapeWinding = (_e356 + _e355);
                        }
                        continue;
                    }
                    let _e358 = segment;
                    param_129 = (_e358 + 1f);
                    let _e360 = fetch_u0028_f1_u003b((&param_129));
                    xs = _e360;
                    let _e362 = xs[3u];
                    let _e364 = (*p_3)[0u];
                    xHi = (_e362 - _e364);
                    let _e366 = xHi;
                    let _e367 = window;
                    if (_e366 < -(_e367)) {
                        continue;
                    }
                    let _e371 = xs[0u];
                    let _e373 = (*p_3)[0u];
                    let _e375 = ay_1;
                    a_8 = vec2<f32>((_e371 - _e373), _e375);
                    let _e378 = xs[1u];
                    let _e380 = (*p_3)[0u];
                    let _e382 = by;
                    b_6 = vec2<f32>((_e378 - _e380), _e382);
                    let _e385 = xs[2u];
                    let _e387 = (*p_3)[0u];
                    let _e389 = cy;
                    c_7 = vec2<f32>((_e385 - _e387), _e389);
                    let _e391 = blur;
                    if _e391 {
                        let _e392 = xHi;
                        let _e393 = xLo;
                        let _e395 = a_8;
                        param_130 = _e395;
                        let _e396 = b_6;
                        param_131 = _e396;
                        let _e397 = c_7;
                        param_132 = _e397;
                        param_133 = (_e392 - _e393);
                        let _e398 = radius_1;
                        param_134 = _e398;
                        let _e399 = invRadius_2;
                        param_135 = _e399;
                        let _e400 = blurWinding;
                        param_136 = _e400;
                        blurSegment_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_130), (&param_131), (&param_132), (&param_133), (&param_134), (&param_135), (&param_136));
                        let _e401 = param_136;
                        blurWinding = _e401;
                    }
                    let _e402 = crisp;
                    phi_1591_ = _e402;
                    if _e402 {
                        let _e403 = xHi;
                        let _e404 = aa_1;
                        phi_1591_ = (_e403 >= -(_e404));
                    }
                    let _e408 = phi_1591_;
                    if _e408 {
                        if true {
                            let _e409 = xLo;
                            let _e410 = xHi;
                            dx_1 = max(max(_e409, -(_e410)), 0f);
                            let _e414 = dx_1;
                            let _e415 = dx_1;
                            let _e417 = dist2_2;
                            if ((_e414 * _e415) < _e417) {
                                let _e419 = a_8;
                                param_137 = _e419;
                                let _e420 = b_6;
                                param_138 = _e420;
                                let _e421 = c_7;
                                param_139 = _e421;
                                let _e422 = dist2_2;
                                param_140 = _e422;
                                let _e423 = near_2;
                                param_141 = _e423;
                                nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b((&param_137), (&param_138), (&param_139), (&param_140), (&param_141));
                                let _e424 = param_140;
                                dist2_2 = _e424;
                                let _e425 = param_141;
                                near_2 = _e425;
                            }
                        }
                        let _e426 = a_8;
                        param_142 = _e426;
                        let _e427 = b_6;
                        param_143 = _e427;
                        let _e428 = c_7;
                        param_144 = _e428;
                        let _e429 = invAaX_1;
                        param_145 = _e429;
                        let _e430 = winding_4;
                        param_146 = _e430;
                        let _e431 = crossWeight_2;
                        param_147 = _e431;
                        crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b((&param_142), (&param_143), (&param_144), (&param_145), (&param_146), (&param_147));
                        let _e432 = param_146;
                        winding_4 = _e432;
                        let _e433 = param_147;
                        crossWeight_2 = _e433;
                    }
                    let _e434 = inner;
                    if _e434 {
                        let _e435 = a_8;
                        let _e436 = (*shapeShift);
                        sa = (_e435 + _e436);
                        let _e438 = b_6;
                        let _e439 = (*shapeShift);
                        sb = (_e438 + _e439);
                        let _e441 = c_7;
                        let _e442 = (*shapeShift);
                        sc = (_e441 + _e442);
                        let _e444 = xLo;
                        let _e446 = (*shapeShift)[0u];
                        shapeLo = (_e444 + _e446);
                        let _e448 = xHi;
                        let _e450 = (*shapeShift)[0u];
                        shapeHi = (_e448 + _e450);
                        let _e452 = shapeLo;
                        let _e453 = aa_1;
                        if (_e452 > _e453) {
                            let _e456 = sa[1u];
                            param_148 = _e456;
                            let _e458 = sb[1u];
                            param_149 = _e458;
                            let _e460 = sc[1u];
                            param_150 = _e460;
                            let _e461 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_148), (&param_149), (&param_150));
                            let _e462 = shapeWinding;
                            shapeWinding = (_e462 + _e461);
                        } else {
                            let _e464 = shapeHi;
                            let _e465 = aa_1;
                            if (_e464 >= -(_e465)) {
                                if true {
                                    let _e468 = shapeLo;
                                    let _e469 = shapeHi;
                                    shapeDx = max(max(_e468, -(_e469)), 0f);
                                    let _e473 = shapeDx;
                                    let _e474 = shapeDx;
                                    let _e476 = shapeDist2_;
                                    if ((_e473 * _e474) < _e476) {
                                        let _e478 = sa;
                                        param_151 = _e478;
                                        let _e479 = sb;
                                        param_152 = _e479;
                                        let _e480 = sc;
                                        param_153 = _e480;
                                        let _e481 = shapeDist2_;
                                        param_154 = _e481;
                                        let _e482 = shapeNear;
                                        param_155 = _e482;
                                        nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b((&param_151), (&param_152), (&param_153), (&param_154), (&param_155));
                                        let _e483 = param_154;
                                        shapeDist2_ = _e483;
                                        let _e484 = param_155;
                                        shapeNear = _e484;
                                    }
                                }
                                let _e485 = sa;
                                param_156 = _e485;
                                let _e486 = sb;
                                param_157 = _e486;
                                let _e487 = sc;
                                param_158 = _e487;
                                let _e488 = invAaX_1;
                                param_159 = _e488;
                                let _e489 = shapeWinding;
                                param_160 = _e489;
                                let _e490 = shapeCrossWeight;
                                param_161 = _e490;
                                crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b((&param_156), (&param_157), (&param_158), (&param_159), (&param_160), (&param_161));
                                let _e491 = param_160;
                                shapeWinding = _e491;
                                let _e492 = param_161;
                                shapeCrossWeight = _e492;
                            }
                        }
                    }
                    continue;
                } else {
                    break;
                }
                continuing {
                    let _e493 = lane;
                    lane = (_e493 + 1i);
                }
            }
            continue;
        } else {
            break;
        }
        continuing {
            let _e495 = i_2;
            i_2 = (_e495 + 4i);
        }
    }
    let _e497 = crisp;
    if _e497 {
        let _e498 = winding_4;
        param_162 = _e498;
        let _e499 = crossWeight_2;
        param_163 = _e499;
        let _e500 = dist2_2;
        param_164 = _e500;
        let _e501 = near_2;
        param_165 = _e501;
        let _e502 = (*dpdx_3);
        param_166 = _e502;
        let _e503 = (*dpdy_3);
        param_167 = _e503;
        let _e504 = (*aaScale_1);
        param_168 = _e504;
        let _e505 = crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b((&param_162), (&param_163), (&param_164), (&param_165), (&param_166), (&param_167), (&param_168));
        local_17 = _e505;
    } else {
        local_17 = 0f;
    }
    let _e506 = local_17;
    fillAlpha = _e506;
    let _e507 = blur;
    if _e507 {
        let _e508 = blurWinding;
        local_18 = min(abs(_e508), 1f);
    } else {
        let _e511 = fillAlpha;
        local_18 = _e511;
    }
    let _e512 = local_18;
    alpha_2 = _e512;
    let _e513 = inner;
    if !(_e513) {
        let _e515 = alpha_2;
        return _e515;
    }
    let _e516 = shapeWinding;
    param_169 = _e516;
    let _e517 = shapeCrossWeight;
    param_170 = _e517;
    let _e518 = shapeDist2_;
    param_171 = _e518;
    let _e519 = shapeNear;
    param_172 = _e519;
    let _e520 = (*dpdx_3);
    param_173 = _e520;
    let _e521 = (*dpdy_3);
    param_174 = _e521;
    let _e522 = (*aaScale_1);
    param_175 = _e522;
    let _e523 = crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b((&param_169), (&param_170), (&param_171), (&param_172), (&param_173), (&param_174), (&param_175));
    shapeAlpha = _e523;
    let _e524 = shapeAlpha;
    let _e525 = fillAlpha;
    crispInner = max((_e524 - _e525), 0f);
    let _e528 = blur;
    if !(_e528) {
        let _e530 = crispInner;
        return _e530;
    }
    let _e531 = alpha_2;
    let _e533 = shapeAlpha;
    shadow = ((1f - _e531) * _e533);
    let _e535 = innerBlend;
    if _e535 {
        let _e536 = crispInner;
        let _e537 = shadow;
        let _e538 = innerFade;
        local_19 = mix(_e536, _e537, _e538);
    } else {
        let _e540 = shadow;
        let _e541 = innerFade;
        local_19 = (_e540 * _e541);
    }
    let _e543 = local_19;
    return _e543;
}

fn shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b(slab_1: ptr<function, vec4<f32>>, dpdx_4: ptr<function, vec2<f32>>, dpdy_4: ptr<function, vec2<f32>>, covered: ptr<function, bool>, gradient_2: ptr<function, bool>, polygonRecord: ptr<function, f32>) -> vec4<f32> {
    var paintRecord: f32;
    var featherRecord: f32;
    var aaScale_2: f32;
    var dark: bool;
    var appearance: vec4<f32>;
    var param_176: f32;
    var polygonBits: f32;
    var feather_1: vec4<f32>;
    var local_20: vec4<f32>;
    var param_177: f32;
    var p_4: vec2<f32>;
    var alpha_3: f32;
    var param_178: vec4<f32>;
    var param_179: vec2<f32>;
    var param_180: vec2<f32>;
    var param_181: vec2<f32>;
    var param_182: vec2<f32>;
    var param_183: f32;
    var param_184: vec4<f32>;
    var color_9: vec4<f32>;
    var param_185: f32;
    var keep: f32;
    var param_186: vec4<f32>;
    var paintColor: vec4<f32>;
    var local_21: vec4<f32>;
    var param_187: f32;
    var param_188: vec2<f32>;
    var param_189: vec2<f32>;
    var param_190: vec2<f32>;
    var param_191: bool;
    var darkColor: vec4<f32>;
    var param_192: f32;
    var style: vec4<f32>;
    var param_193: f32;
    var param_194: vec3<f32>;
    var param_195: f32;
    var param_196: vec3<f32>;
    var param_197: f32;
    var param_198: vec2<f32>;

    paintRecord = -1f;
    featherRecord = -1f;
    aaScale_2 = 1f;
    dark = false;
    (*gradient_2) = false;
    (*polygonRecord) = -1f;
    let _e122 = (*slab_1)[3u];
    if (_e122 >= 0f) {
        let _e125 = (*slab_1)[3u];
        if (_e125 <= 1f) {
            let _e128 = (*slab_1)[3u];
            aaScale_2 = _e128;
        } else {
            let _e130 = (*slab_1)[3u];
            paintRecord = (_e130 - 2f);
        }
    } else {
        let _e133 = (*slab_1)[3u];
        if (_e133 <= -2f) {
            let _e136 = (*slab_1)[3u];
            featherRecord = (-(_e136) - 2f);
        } else {
            let _e140 = (*slab_1)[2u];
            param_176 = (_e140 + 1f);
            let _e142 = fetch_u0028_f1_u003b((&param_176));
            appearance = _e142;
            let _e144 = appearance[0u];
            paintRecord = _e144;
            let _e146 = appearance[1u];
            featherRecord = _e146;
            let _e148 = appearance[2u];
            aaScale_2 = _e148;
            let _e150 = appearance[3u];
            polygonBits = floor((_e150 * 0.5f));
            let _e154 = appearance[3u];
            let _e155 = polygonBits;
            dark = ((_e154 - (_e155 * 2f)) > 0.5f);
            let _e159 = polygonBits;
            (*polygonRecord) = (_e159 - 1f);
        }
    }
    let _e161 = featherRecord;
    if (_e161 >= 0f) {
        let _e163 = featherRecord;
        param_177 = _e163;
        let _e164 = fetch_u0028_f1_u003b((&param_177));
        local_20 = _e164;
    } else {
        local_20 = vec4<f32>(-1f, 0f, 0f, 0f);
    }
    let _e165 = local_20;
    feather_1 = _e165;
    let _e166 = v_local_1;
    let _e167 = feather_1;
    p_4 = (_e166 - _e167.yz);
    let _e170 = p_4;
    let _e171 = v_local_1;
    let _e173 = (*slab_1);
    param_178 = _e173;
    let _e174 = p_4;
    param_179 = _e174;
    param_180 = (_e170 - _e171);
    let _e175 = (*dpdx_4);
    param_181 = _e175;
    let _e176 = (*dpdy_4);
    param_182 = _e176;
    let _e177 = aaScale_2;
    param_183 = _e177;
    let _e178 = feather_1;
    param_184 = _e178;
    let _e179 = coverage_u0028_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf4_u003b((&param_178), (&param_179), (&param_180), (&param_181), (&param_182), (&param_183), (&param_184));
    alpha_3 = _e179;
    let _e180 = alpha_3;
    (*covered) = (_e180 > 0f);
    let _e182 = (*covered);
    if !(_e182) {
        return vec4<f32>(0f, 0f, 0f, 0f);
    }
    let _e185 = (*slab_1)[2u];
    param_185 = _e185;
    let _e186 = fetch_u0028_f1_u003b((&param_185));
    color_9 = _e186;
    let _e187 = color_9;
    param_186 = _e187;
    let _e188 = lightRecord_u0028_vf4_u003b((&param_186));
    let _e189 = param_186;
    color_9 = _e189;
    keep = _e188;
    let _e190 = paintRecord;
    if (_e190 >= 0f) {
        let _e192 = paintRecord;
        param_187 = _e192;
        let _e193 = p_4;
        param_188 = _e193;
        let _e194 = (*dpdx_4);
        param_189 = _e194;
        let _e195 = (*dpdy_4);
        param_190 = _e195;
        let _e196 = (*gradient_2);
        param_191 = _e196;
        let _e197 = paint_u0028_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_b1_u003b((&param_187), (&param_188), (&param_189), (&param_190), (&param_191));
        let _e198 = param_191;
        (*gradient_2) = _e198;
        local_21 = _e197;
    } else {
        local_21 = vec4<f32>(1f, 1f, 1f, 1f);
    }
    let _e199 = local_21;
    paintColor = _e199;
    let _e200 = dark;
    if _e200 {
        let _e202 = (*slab_1)[2u];
        param_192 = (_e202 + 2f);
        let _e204 = fetch_u0028_f1_u003b((&param_192));
        darkColor = _e204;
        let _e206 = (*slab_1)[2u];
        param_193 = (_e206 + 3f);
        let _e208 = fetch_u0028_f1_u003b((&param_193));
        style = _e208;
        let _e209 = darkColor;
        param_194 = _e209.xyz;
        let _e212 = color_9[3u];
        param_195 = _e212;
        let _e213 = spineLinearPma_u0028_vf3_u003b_f1_u003b((&param_194), (&param_195));
        darkColor[0u] = _e213.x;
        darkColor[1u] = _e213.y;
        darkColor[2u] = _e213.z;
        let _e220 = style;
        param_196 = _e220.xyz;
        let _e223 = style[3u];
        param_197 = _e223;
        let _e224 = spineLinearPma_u0028_vf3_u003b_f1_u003b((&param_196), (&param_197));
        style[0u] = _e224.x;
        style[1u] = _e224.y;
        style[2u] = _e224.z;
        let _e231 = style;
        let _e232 = paintColor;
        paintColor = (_e232 * _e231);
        let _e234 = darkColor;
        let _e237 = paintColor[3u];
        let _e238 = paintColor;
        let _e243 = color_9;
        let _e245 = paintColor;
        let _e248 = ((_e234.xyz * (vec3(_e237) - _e238.xyz)) + (_e243.xyz * _e245.xyz));
        let _e250 = paintColor[3u];
        let _e252 = color_9[3u];
        color_9 = vec4<f32>(_e248.x, _e248.y, _e248.z, (_e250 * _e252));
    } else {
        let _e258 = paintColor;
        let _e259 = color_9;
        color_9 = (_e259 * _e258);
    }
    let _e261 = keep;
    let _e263 = color_9[3u];
    color_9[3u] = (_e263 * _e261);
    let _e266 = alpha_3;
    if (false && (_e266 < 1f)) {
        let _e269 = alpha_3;
        let _e270 = gl_FragCoord_1;
        param_198 = _e270.xy;
        let _e272 = dither_u0028_vf2_u003b((&param_198));
        alpha_3 = clamp((_e269 + (_e272 * 0.003921569f)), 0f, 1f);
    }
    let _e276 = color_9;
    let _e277 = alpha_3;
    return (_e276 * _e277);
}

fn featherColor_u0028_vf4_u003b(slab_2: ptr<function, vec4<f32>>) -> vec4<f32> {
    var mapping_1: vec4<f32>;
    var param_199: f32;
    var color_10: vec4<f32>;
    var param_200: f32;
    var keep_1: f32;
    var param_201: vec4<f32>;
    var param_202: vec2<f32>;
    var param_203: f32;

    let _e86 = (*slab_2)[0u];
    param_199 = _e86;
    let _e87 = fetch_u0028_f1_u003b((&param_199));
    mapping_1 = _e87;
    let _e89 = (*slab_2)[0u];
    param_200 = (_e89 + 2f);
    let _e91 = fetch_u0028_f1_u003b((&param_200));
    color_10 = _e91;
    let _e92 = color_10;
    param_201 = _e92;
    let _e93 = lightRecord_u0028_vf4_u003b((&param_201));
    let _e94 = param_201;
    color_10 = _e94;
    keep_1 = _e93;
    let _e95 = keep_1;
    let _e97 = color_10[3u];
    color_10[3u] = (_e97 * _e95);
    let _e100 = color_10;
    let _e101 = window_u0028_();
    let _e102 = mapping_1;
    let _e105 = mapping_1;
    param_202 = ((_e101 * _e102.xy) + _e105.zw);
    let _e108 = sample0_u0028_s21_u003b_vf2_u003b(u_feather_image, u_feather_sampler, (&param_202));
    let _e111 = (*slab_2)[2u];
    param_203 = _e111;
    let _e112 = clipSample_u0028_f1_u003b((&param_203));
    return (_e100 * (_e108.x * _e112));
}

fn main_1() {
    var dpdx_5: vec2<f32>;
    var dpdy_5: vec2<f32>;
    var slabTexel: f32;
    var slab_3: vec4<f32>;
    var param_204: f32;
    var color_11: vec4<f32>;
    var param_205: vec4<f32>;
    var covered_1: bool;
    var gradient_3: bool;
    var polygonRecord_1: f32;
    var param_206: vec4<f32>;
    var param_207: vec2<f32>;
    var param_208: vec2<f32>;
    var param_209: bool;
    var param_210: bool;
    var param_211: f32;
    var param_212: vec4<f32>;
    var param_213: vec4<f32>;
    var param_214: vec4<f32>;
    var color_12: vec4<f32>;
    var param_215: vec4<f32>;
    var param_216: vec2<f32>;
    var param_217: vec2<f32>;
    var param_218: bool;
    var param_219: bool;
    var param_220: f32;
    var param_221: vec4<f32>;
    var param_222: f32;
    var param_223: vec2<f32>;
    var param_224: f32;
    var param_225: vec4<f32>;
    var phi_3124_: bool;

    let _e107 = v_local_1;
    let _e108 = dpdx(_e107);
    dpdx_5 = _e108;
    let _e109 = v_local_1;
    let _e110 = dpdy(_e109);
    dpdy_5 = _e110;
    let _e111 = v_slab_1;
    slabTexel = _e111;
    let _e112 = slabTexel;
    param_204 = _e112;
    let _e113 = fetch_u0028_f1_u003b((&param_204));
    slab_3 = _e113;
    let _e116 = unnamed.u_flags[2u];
    if (_e116 != 0f) {
        let _e119 = slab_3[1u];
        if (_e119 < 0f) {
            let _e121 = slab_3;
            param_205 = _e121;
            let _e122 = featherColor_u0028_vf4_u003b((&param_205));
            color_11 = _e122;
        } else {
            let _e123 = slab_3;
            param_206 = _e123;
            let _e124 = dpdx_5;
            param_207 = _e124;
            let _e125 = dpdy_5;
            param_208 = _e125;
            let _e126 = shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b((&param_206), (&param_207), (&param_208), (&param_209), (&param_210), (&param_211));
            let _e127 = param_209;
            covered_1 = _e127;
            let _e128 = param_210;
            gradient_3 = _e128;
            let _e129 = param_211;
            polygonRecord_1 = _e129;
            color_11 = _e126;
        }
        let _e130 = color_11;
        param_212 = _e130;
        let _e131 = coverageOutput_u0028_vf4_u003b((&param_212));
        fragColor = _e131;
        return;
    }
    let _e133 = slab_3[1u];
    if (_e133 < 0f) {
        let _e135 = slab_3;
        param_213 = _e135;
        let _e136 = featherColor_u0028_vf4_u003b((&param_213));
        fragColor = _e136;
        let _e137 = fragColor;
        param_214 = _e137;
        let _e138 = preblendOutput_u0028_vf4_u003b((&param_214));
        fragColor = _e138;
        return;
    }
    let _e139 = slab_3;
    param_215 = _e139;
    let _e140 = dpdx_5;
    param_216 = _e140;
    let _e141 = dpdy_5;
    param_217 = _e141;
    let _e142 = shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b((&param_215), (&param_216), (&param_217), (&param_218), (&param_219), (&param_220));
    let _e143 = param_218;
    covered_1 = _e143;
    let _e144 = param_219;
    gradient_3 = _e144;
    let _e145 = param_220;
    polygonRecord_1 = _e145;
    color_12 = _e142;
    let _e146 = covered_1;
    if !(_e146) {
        param_221 = vec4<f32>(0f, 0f, 0f, 0f);
        let _e150 = unnamed.u_flags[1u];
        param_222 = _e150;
        let _e151 = spinePreblend_u0028_vf4_u003b_f1_u003b((&param_221), (&param_222));
        fragColor = _e151;
        return;
    }
    let _e152 = gradient_3;
    let _e153 = (true && _e152);
    phi_3124_ = _e153;
    if _e153 {
        let _e155 = color_12[3u];
        phi_3124_ = (_e155 > 0.99607843f);
    }
    let _e158 = phi_3124_;
    if _e158 {
        let _e159 = color_12;
        let _e161 = gl_FragCoord_1;
        param_223 = (_e161.xy + vec2<f32>(0f, 0f));
        let _e164 = dither_u0028_vf2_u003b((&param_223));
        let _e170 = clamp((_e159.xyz + vec3((_e164 * 0.003921569f))), vec3(0f), vec3(1f));
        color_12[0u] = _e170.x;
        color_12[1u] = _e170.y;
        color_12[2u] = _e170.z;
    }
    let _e177 = color_12;
    let _e178 = polygonRecord_1;
    param_224 = _e178;
    let _e179 = clipSample_u0028_f1_u003b((&param_224));
    fragColor = (_e177 * _e179);
    let _e181 = fragColor;
    param_225 = _e181;
    let _e182 = preblendOutput_u0028_vf4_u003b((&param_225));
    fragColor = _e182;
    return;
}

@fragment 
fn main(@location(1) v_position: vec3<f32>, @location(0) v_local: vec2<f32>, @builtin(position) gl_FragCoord: vec4<f32>, @location(2) @interpolate(flat) v_slab: f32) -> @location(0) vec4<f32> {
    v_position_1 = v_position;
    v_local_1 = v_local;
    gl_FragCoord_1 = gl_FragCoord;
    v_slab_1 = v_slab;
    main_1();
    let _e9 = fragColor;
    return _e9;
}
