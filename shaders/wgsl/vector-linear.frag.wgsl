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
    let _e84 = (*uv);
    let _e85 = textureSampleLevel(s_image, s_sampler, _e84, 0f);
    return _e85;
}

fn window_u0028_() -> vec2<f32> {
    let _e81 = v_position_1;
    let _e84 = v_position_1[2u];
    let _e88 = unnamed.u_viewport;
    let _e92 = unnamed.u_viewport;
    return (((_e81.xy / vec2(_e84)) * _e88.zw) + _e92.xy);
}

fn fetch_u0028_f1_u003b(texel: ptr<function, f32>) -> vec4<f32> {
    var t: i32;

    let _e83 = (*texel);
    t = i32(_e83);
    let _e85 = t;
    let _e87 = t;
    let _e91 = textureLoad(u_data_image, vec2<i32>((_e85 & 255i), (_e87 >> bitcast<u32>(8i))), 0i);
    return _e91;
}

fn clipSample_u0028_f1_u003b(record: ptr<function, f32>) -> f32 {
    var mapping: vec4<f32>;
    var param: f32;
    var param_1: vec2<f32>;
    var param_2: vec2<f32>;

    let _e86 = (*record);
    if (_e86 >= 0f) {
        let _e88 = (*record);
        param = _e88;
        let _e89 = fetch_u0028_f1_u003b((&param));
        mapping = _e89;
        let _e90 = window_u0028_();
        let _e91 = mapping;
        let _e94 = mapping;
        param_1 = ((_e90 * _e91.xy) + _e94.zw);
        let _e97 = sample0_u0028_s21_u003b_vf2_u003b(u_clip_image, u_clip_sampler, (&param_1));
        return _e97.x;
    }
    let _e101 = unnamed.u_flags[3u];
    if (_e101 > 0.5f) {
        let _e103 = window_u0028_();
        let _e105 = unnamed.u_clipMap;
        let _e109 = unnamed.u_clipMap;
        param_2 = ((_e103 * _e105.xy) + _e109.zw);
        let _e112 = sample0_u0028_s21_u003b_vf2_u003b(u_clip_image, u_clip_sampler, (&param_2));
        return _e112.x;
    }
    return 1f;
}

fn dither_u0028_vf2_u003b(p: ptr<function, vec2<f32>>) -> f32 {
    let _e82 = (*p);
    return (fract((52.982918f * fract(dot(_e82, vec2<f32>(0.06711056f, 0.00583715f))))) - 0.5f);
}

fn clipRemap_u0028_f1_u003b_f1_u003b(c: ptr<function, f32>, perPixel: ptr<function, f32>) -> f32 {
    let _e83 = (*c);
    let _e86 = unnamed.u_clipMap[0u];
    let _e90 = unnamed.u_clipMap[1u];
    let _e91 = (*perPixel);
    let _e92 = (*c);
    let _e93 = (*c);
    return clamp((((_e83 - _e86) / max(_e90, min(_e91, (2f * min(_e92, (1f - _e93)))))) + 0.5f), 0f, 1f);
}

fn remapSource_u0028_f1_u003b_f1_u003b(value: ptr<function, f32>, alpha: ptr<function, f32>) -> vec4<f32> {
    var inverse: bool;
    var none: f32;
    var c_1: vec2<f32>;
    var local: f32;
    var dx: vec2<f32>;
    var dy: vec2<f32>;
    var perPixel_1: vec2<f32>;
    var over: f32;
    var param_3: f32;
    var param_4: f32;
    var full: f32;
    var param_5: f32;
    var param_6: f32;
    var background: f32;
    var range: f32;
    var param_7: f32;
    var param_8: f32;
    var a: f32;
    var local_1: f32;

    let _e104 = unnamed.u_clipMap[3u];
    inverse = ((_e104 - (floor((_e104 / 2f)) * 2f)) > 0.5f);
    let _e110 = inverse;
    none = select(0f, 1f, _e110);
    let _e112 = inverse;
    if _e112 {
        let _e113 = (*alpha);
        let _e114 = (*value);
        local = (_e113 - _e114);
    } else {
        let _e116 = (*value);
        local = _e116;
    }
    let _e117 = local;
    let _e118 = (*alpha);
    let _e120 = none;
    let _e121 = none;
    c_1 = (vec2(_e117) + (vec2<f32>(_e120, (1f - _e121)) * (1f - _e118)));
    let _e127 = c_1;
    let _e128 = dpdx(_e127);
    dx = _e128;
    let _e129 = c_1;
    let _e130 = dpdy(_e129);
    dy = _e130;
    let _e131 = dx;
    let _e132 = dx;
    let _e134 = dy;
    let _e135 = dy;
    perPixel_1 = sqrt(((_e131 * _e132) + (_e134 * _e135)));
    let _e140 = c_1[0u];
    param_3 = _e140;
    let _e142 = perPixel_1[0u];
    param_4 = _e142;
    let _e143 = clipRemap_u0028_f1_u003b_f1_u003b((&param_3), (&param_4));
    over = _e143;
    let _e145 = c_1[1u];
    param_5 = _e145;
    let _e147 = perPixel_1[1u];
    param_6 = _e147;
    let _e148 = clipRemap_u0028_f1_u003b_f1_u003b((&param_5), (&param_6));
    full = _e148;
    let _e151 = unnamed.u_clipMap[2u];
    background = _e151;
    let _e152 = none;
    param_7 = (1f - _e152);
    param_8 = 0f;
    let _e154 = clipRemap_u0028_f1_u003b_f1_u003b((&param_7), (&param_8));
    let _e155 = background;
    range = (_e154 - _e155);
    let _e157 = range;
    if (_e157 != 0f) {
        let _e159 = full;
        let _e160 = over;
        let _e162 = range;
        local_1 = min((1f - ((_e159 - _e160) / _e162)), 1f);
    } else {
        local_1 = 0f;
    }
    let _e166 = local_1;
    a = _e166;
    let _e167 = over;
    let _e168 = a;
    let _e170 = background;
    let _e173 = vec3((_e167 - ((1f - _e168) * _e170)));
    let _e174 = a;
    return vec4<f32>(_e173.x, _e173.y, _e173.z, _e174);
}

fn clipLuminance_u0028_vf4_u003b(color: ptr<function, vec4<f32>>) -> f32 {
    let _e82 = (*color);
    return dot(_e82.xyz, vec3<f32>(0.2125f, 0.7154f, 0.0721f));
}

fn spineSrgb_u0028_vf3_u003b(c_2: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e82 = (*c_2);
    return max(((pow(_e82, vec3<f32>(0.41666666f, 0.41666666f, 0.41666666f)) * 1.055f) - vec3(0.055f)), vec3(0f));
}

fn spineSrgbPma_u0028_vf4_u003b(color_1: ptr<function, vec4<f32>>) -> vec4<f32> {
    var local_2: vec4<f32>;
    var param_9: vec3<f32>;
    var param_10: vec3<f32>;

    let _e86 = (*color_1)[3u];
    if (_e86 > 0f) {
        let _e88 = (*color_1);
        let _e91 = (*color_1)[3u];
        param_9 = min((_e88.xyz / vec3(_e91)), vec3(1f));
        let _e96 = spineSrgb_u0028_vf3_u003b((&param_9));
        let _e98 = (*color_1)[3u];
        let _e99 = (_e96 * _e98);
        let _e101 = (*color_1)[3u];
        local_2 = vec4<f32>(_e99.x, _e99.y, _e99.z, _e101);
    } else {
        let _e106 = (*color_1);
        param_10 = _e106.xyz;
        let _e108 = spineSrgb_u0028_vf3_u003b((&param_10));
        local_2 = vec4<f32>(_e108.x, _e108.y, _e108.z, 0f);
    }
    let _e113 = local_2;
    return _e113;
}

fn coverageOutput_u0028_vf4_u003b(color_2: ptr<function, vec4<f32>>) -> vec4<f32> {
    var value_1: f32;
    var param_11: vec4<f32>;
    var param_12: vec4<f32>;
    var param_13: f32;
    var param_14: f32;
    var local_3: f32;

    let _e89 = (*color_2)[3u];
    value_1 = _e89;
    let _e92 = unnamed.u_flags[2u];
    if (_e92 > 1.5f) {
        let _e94 = (*color_2);
        param_11 = _e94;
        let _e95 = spineSrgbPma_u0028_vf4_u003b((&param_11));
        (*color_2) = _e95;
        let _e96 = (*color_2);
        param_12 = _e96;
        let _e97 = clipLuminance_u0028_vf4_u003b((&param_12));
        value_1 = _e97;
    }
    let _e100 = unnamed.u_clipMap[1u];
    if (_e100 > 0f) {
        let _e102 = value_1;
        param_13 = _e102;
        let _e104 = (*color_2)[3u];
        param_14 = _e104;
        let _e105 = remapSource_u0028_f1_u003b_f1_u003b((&param_13), (&param_14));
        return _e105;
    }
    let _e108 = unnamed.u_flags[2u];
    if (_e108 < 1.5f) {
        let _e111 = (*color_2)[3u];
        return vec4(_e111);
    }
    let _e115 = unnamed.u_flags[2u];
    if (_e115 > 2.5f) {
        let _e118 = (*color_2)[3u];
        let _e119 = value_1;
        local_3 = (_e118 - _e119);
    } else {
        let _e121 = value_1;
        local_3 = _e121;
    }
    let _e122 = local_3;
    let _e123 = vec3(_e122);
    let _e125 = (*color_2)[3u];
    return vec4<f32>(_e123.x, _e123.y, _e123.z, _e125);
}

fn tileNone_u0028_f1_u003b_f1_u003b_b1_u003b(t_1: ptr<function, f32>, fw: ptr<function, f32>, radial: ptr<function, bool>) -> f32 {
    var h: f32;
    var cover: f32;
    var local_4: f32;

    let _e87 = (*fw);
    if (_e87 <= 0f) {
        return 0f;
    }
    let _e89 = (*fw);
    h = (_e89 * 0.5f);
    let _e91 = (*t_1);
    let _e92 = h;
    let _e95 = (*t_1);
    let _e96 = h;
    let _e98 = (*radial);
    let _e102 = (*fw);
    cover = clamp(((min((_e91 + _e92), 1f) - max((_e95 - _e96), select(0f, -1f, _e98))) / _e102), 0f, 1f);
    if true {
        let _e105 = cover;
        local_4 = _e105;
    } else {
        let _e106 = cover;
        local_4 = step(0.5f, _e106);
    }
    let _e108 = local_4;
    return _e108;
}

fn paintSample_u0028_vf2_u003b_vf2_u003b_vf2_u003b(uv_1: ptr<function, vec2<f32>>, uvdx: ptr<function, vec2<f32>>, uvdy: ptr<function, vec2<f32>>) -> vec4<f32> {
    let _e84 = (*uv_1);
    let _e85 = (*uvdx);
    let _e86 = (*uvdy);
    let _e87 = textureSampleGrad(u_paint_image, u_paint_sampler, _e84, _e85, _e86);
    return _e87;
}

fn tile_u0028_f1_u003b_f1_u003b(t_2: ptr<function, f32>, mode: ptr<function, f32>) -> f32 {
    let _e83 = (*mode);
    if (_e83 == 2f) {
        let _e85 = (*t_2);
        let _e86 = (*t_2);
        return (1f - abs(((_e85 - (2f * floor((_e86 * 0.5f)))) - 1f)));
    }
    let _e94 = (*mode);
    if (_e94 == 1f) {
        let _e96 = (*t_2);
        return fract(_e96);
    }
    let _e98 = (*t_2);
    return clamp(_e98, 0f, 1f);
}

fn sampled_u0028_f1_u003b_vf4_u003b_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b(record_1: ptr<function, f32>, r0_: ptr<function, vec4<f32>>, r1_: ptr<function, vec4<f32>>, p_1: ptr<function, vec2<f32>>, dpdx_: ptr<function, vec2<f32>>, dpdy_: ptr<function, vec2<f32>>) -> vec4<f32> {
    var r2_: vec4<f32>;
    var param_15: f32;
    var type_24: f32;
    var at: vec2<f32>;
    var local_5: vec2<f32>;
    var tileY: f32;
    var tileX: f32;
    var st: vec2<f32>;
    var uv_2: vec2<f32>;
    var param_16: f32;
    var param_17: f32;
    var param_18: f32;
    var param_19: f32;
    var param_20: vec2<f32>;
    var stdx: vec2<f32>;
    var stdy: vec2<f32>;
    var color_3: vec4<f32>;
    var param_21: vec2<f32>;
    var param_22: vec2<f32>;
    var param_23: vec2<f32>;
    var param_24: f32;
    var param_25: f32;
    var param_26: bool;
    var param_27: f32;
    var param_28: f32;
    var param_29: bool;

    let _e113 = (*record_1);
    param_15 = (_e113 + 2f);
    let _e115 = fetch_u0028_f1_u003b((&param_15));
    r2_ = _e115;
    let _e117 = (*r1_)[1u];
    type_24 = _e117;
    let _e118 = type_24;
    if (_e118 == 6f) {
        let _e120 = window_u0028_();
        local_5 = _e120;
    } else {
        let _e121 = (*p_1);
        local_5 = _e121;
    }
    let _e122 = local_5;
    at = _e122;
    let _e124 = (*r1_)[0u];
    tileY = floor((_e124 * 0.25f));
    let _e128 = (*r1_)[0u];
    let _e129 = tileY;
    tileX = (_e128 - (_e129 * 4f));
    let _e132 = (*r0_);
    let _e134 = at;
    let _e137 = r2_[2u];
    let _e139 = (*r0_);
    let _e141 = at;
    let _e144 = r2_[3u];
    st = vec2<f32>((dot(_e132.xy, _e134) + _e137), (dot(_e139.zw, _e141) + _e144));
    let _e147 = (*r1_);
    let _e150 = st[0u];
    param_16 = _e150;
    let _e151 = tileX;
    param_17 = _e151;
    let _e152 = tile_u0028_f1_u003b_f1_u003b((&param_16), (&param_17));
    let _e154 = st[1u];
    param_18 = _e154;
    let _e155 = tileY;
    param_19 = _e155;
    let _e156 = tile_u0028_f1_u003b_f1_u003b((&param_18), (&param_19));
    let _e158 = r2_;
    uv_2 = (_e147.zw + (vec2<f32>(_e152, _e156) * _e158.xy));
    let _e162 = type_24;
    let _e164 = type_24;
    if ((_e162 == 5f) || (_e164 == 6f)) {
        let _e167 = uv_2;
        param_20 = _e167;
        let _e168 = sample0_u0028_s21_u003b_vf2_u003b(u_feather_image, u_feather_sampler, (&param_20));
        return vec4(_e168.x);
    }
    let _e171 = (*r0_);
    let _e173 = (*dpdx_);
    let _e175 = (*r0_);
    let _e177 = (*dpdx_);
    stdx = vec2<f32>(dot(_e171.xy, _e173), dot(_e175.zw, _e177));
    let _e180 = (*r0_);
    let _e182 = (*dpdy_);
    let _e184 = (*r0_);
    let _e186 = (*dpdy_);
    stdy = vec2<f32>(dot(_e180.xy, _e182), dot(_e184.zw, _e186));
    let _e189 = stdx;
    let _e190 = r2_;
    let _e193 = stdy;
    let _e194 = r2_;
    let _e197 = uv_2;
    param_21 = _e197;
    param_22 = (_e189 * _e190.xy);
    param_23 = (_e193 * _e194.xy);
    let _e198 = paintSample_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_21), (&param_22), (&param_23));
    color_3 = _e198;
    let _e201 = unnamed.u_flags[0u];
    if (_e201 > 1.5f) {
        let _e204 = color_3[3u];
        let _e205 = color_3;
        let _e207 = (_e205.xyz * _e204);
        color_3[0u] = _e207.x;
        color_3[1u] = _e207.y;
        color_3[2u] = _e207.z;
    }
    let _e214 = tileX;
    if (_e214 == 3f) {
        let _e217 = stdx[0u];
        let _e220 = stdy[0u];
        let _e224 = st[0u];
        param_24 = _e224;
        param_25 = (abs(_e217) + abs(_e220));
        param_26 = false;
        let _e225 = tileNone_u0028_f1_u003b_f1_u003b_b1_u003b((&param_24), (&param_25), (&param_26));
        let _e226 = color_3;
        color_3 = (_e226 * _e225);
    }
    let _e228 = tileY;
    if (_e228 == 3f) {
        let _e231 = stdx[1u];
        let _e234 = stdy[1u];
        let _e238 = st[1u];
        param_27 = _e238;
        param_28 = (abs(_e231) + abs(_e234));
        param_29 = false;
        let _e239 = tileNone_u0028_f1_u003b_f1_u003b_b1_u003b((&param_27), (&param_28), (&param_29));
        let _e240 = color_3;
        color_3 = (_e240 * _e239);
    }
    let _e242 = color_3;
    return _e242;
}

fn spineLinear_u0028_vf3_u003b(c_3: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e82 = (*c_3);
    let _e83 = (*c_3);
    let _e84 = (*c_3);
    return (_e82 * ((_e83 * ((_e84 * 0.30530602f) + vec3(0.6821711f))) + vec3(0.012522878f)));
}

fn spineLinearPma_u0028_vf3_u003b_f1_u003b(rgb: ptr<function, vec3<f32>>, alpha_1: ptr<function, f32>) -> vec3<f32> {
    var local_6: vec3<f32>;
    var param_30: vec3<f32>;
    var param_31: vec3<f32>;

    let _e86 = (*alpha_1);
    if (_e86 > 0f) {
        let _e88 = (*rgb);
        let _e89 = (*alpha_1);
        param_30 = min((_e88 / vec3(_e89)), vec3(1f));
        let _e94 = spineLinear_u0028_vf3_u003b((&param_30));
        let _e95 = (*alpha_1);
        local_6 = (_e94 * _e95);
    } else {
        let _e97 = (*rgb);
        param_31 = _e97;
        let _e98 = spineLinear_u0028_vf3_u003b((&param_31));
        local_6 = _e98;
    }
    let _e99 = local_6;
    return _e99;
}

fn ramp_u0028_f1_u003b_f1_u003b_f1_u003b(t_3: ptr<function, f32>, colors: ptr<function, f32>, transitions: ptr<function, f32>) -> vec4<f32> {
    var color_4: vec4<f32>;
    var param_32: f32;
    var n: i32;
    var stop: f32;
    var i: i32;
    var s: vec4<f32>;
    var param_33: f32;
    var param_34: f32;
    var param_35: vec3<f32>;
    var param_36: f32;

    let _e94 = (*colors);
    param_32 = _e94;
    let _e95 = fetch_u0028_f1_u003b((&param_32));
    color_4 = _e95;
    let _e96 = (*transitions);
    n = i32(_e96);
    let _e98 = (*colors);
    stop = (_e98 + 1f);
    i = 0i;
    loop {
        let _e100 = i;
        if (_e100 < 15i) {
            let _e102 = i;
            let _e103 = n;
            if (_e102 >= _e103) {
                break;
            }
            let _e105 = stop;
            param_33 = _e105;
            let _e106 = fetch_u0028_f1_u003b((&param_33));
            s = _e106;
            let _e107 = (*t_3);
            let _e109 = s[0u];
            if (_e107 <= _e109) {
                break;
            }
            let _e111 = stop;
            param_34 = (_e111 + 1f);
            let _e113 = fetch_u0028_f1_u003b((&param_34));
            let _e114 = (*t_3);
            let _e116 = s[0u];
            let _e119 = s[1u];
            let _e123 = color_4;
            color_4 = (_e123 + (_e113 * min(((_e114 - _e116) * _e119), 1f)));
            let _e125 = stop;
            stop = (_e125 + 2f);
            continue;
        } else {
            break;
        }
        continuing {
            let _e127 = i;
            i = (_e127 + 1i);
        }
    }
    let _e129 = color_4;
    param_35 = _e129.xyz;
    let _e132 = color_4[3u];
    param_36 = _e132;
    let _e133 = spineLinearPma_u0028_vf3_u003b_f1_u003b((&param_35), (&param_36));
    color_4[0u] = _e133.x;
    color_4[1u] = _e133.y;
    color_4[2u] = _e133.z;
    let _e140 = color_4;
    return _e140;
}

fn atan2Fast_u0028_f1_u003b_f1_u003b(y: ptr<function, f32>, x: ptr<function, f32>) -> f32 {
    var ax: f32;
    var ay: f32;
    var z: f32;
    var a_1: f32;
    var local_7: f32;

    let _e88 = (*x);
    ax = abs(_e88);
    let _e90 = (*y);
    ay = abs(_e90);
    let _e92 = ax;
    let _e93 = ay;
    let _e95 = ax;
    let _e96 = ay;
    z = (min(_e92, _e93) / max(max(_e95, _e96), 0.00000000000000000001f));
    let _e100 = z;
    let _e103 = z;
    a_1 = ((1.0584795f - (0.2730814f * _e100)) * _e103);
    let _e105 = ay;
    let _e106 = ax;
    if (_e105 > _e106) {
        let _e108 = a_1;
        a_1 = (1.5707964f - _e108);
    }
    let _e110 = (*x);
    if (_e110 < 0f) {
        let _e112 = a_1;
        a_1 = (3.1415927f - _e112);
    }
    let _e114 = (*y);
    if (_e114 < 0f) {
        let _e116 = a_1;
        local_7 = -(_e116);
    } else {
        let _e118 = a_1;
        local_7 = _e118;
    }
    let _e119 = local_7;
    return _e119;
}

fn det_u0028_vf2_u003b_vf2_u003b(a_2: ptr<function, vec2<f32>>, b: ptr<function, vec2<f32>>) -> f32 {
    let _e84 = (*a_2)[0u];
    let _e86 = (*b)[1u];
    let _e89 = (*b)[0u];
    let _e91 = (*a_2)[1u];
    return ((_e84 * _e86) - (_e89 * _e91));
}

fn paint_u0028_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_b1_u003b(record_2: ptr<function, f32>, p_2: ptr<function, vec2<f32>>, dpdx_1: ptr<function, vec2<f32>>, dpdy_1: ptr<function, vec2<f32>>, gradient: ptr<function, bool>) -> vec4<f32> {
    var r0_1: vec4<f32>;
    var param_37: f32;
    var r1_1: vec4<f32>;
    var param_38: f32;
    var color_5: vec4<f32>;
    var type_25: f32;
    var colors_1: f32;
    var cover_1: f32;
    var none_1: bool;
    var t_4: f32;
    var param_39: f32;
    var param_40: f32;
    var param_41: bool;
    var d: vec2<f32>;
    var d2_: f32;
    var dt: vec2<f32>;
    var local_8: vec2<f32>;
    var param_42: f32;
    var param_43: f32;
    var param_44: bool;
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
    var param_52: bool;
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

    let _e133 = (*record_2);
    param_37 = _e133;
    let _e134 = fetch_u0028_f1_u003b((&param_37));
    r0_1 = _e134;
    let _e135 = (*record_2);
    param_38 = (_e135 + 1f);
    let _e137 = fetch_u0028_f1_u003b((&param_38));
    r1_1 = _e137;
    color_5 = vec4<f32>(1f, 1f, 1f, 1f);
    let _e139 = r1_1[1u];
    type_25 = _e139;
    let _e140 = type_25;
    if (_e140 < 4f) {
        (*gradient) = true;
        let _e142 = (*record_2);
        colors_1 = (_e142 + 2f);
        cover_1 = 1f;
        let _e145 = r1_1[2u];
        none_1 = (_e145 == 3f);
        let _e147 = type_25;
        if (_e147 == 0f) {
            let _e149 = (*p_2);
            let _e150 = r0_1;
            let _e153 = r0_1;
            t_4 = dot((_e149 - _e150.xy), _e153.zw);
            let _e156 = none_1;
            if _e156 {
                let _e157 = r0_1;
                let _e159 = (*dpdx_1);
                let _e162 = r0_1;
                let _e164 = (*dpdy_1);
                let _e168 = t_4;
                param_39 = _e168;
                param_40 = (abs(dot(_e157.zw, _e159)) + abs(dot(_e162.zw, _e164)));
                param_41 = false;
                let _e169 = tileNone_u0028_f1_u003b_f1_u003b_b1_u003b((&param_39), (&param_40), (&param_41));
                cover_1 = _e169;
            }
        } else {
            let _e170 = type_25;
            if (_e170 == 1f) {
                let _e172 = (*p_2);
                let _e173 = r0_1;
                d = (_e172 - _e173.xy);
                let _e176 = d;
                let _e179 = r0_1[2u];
                t_4 = (length(_e176) * _e179);
                let _e181 = none_1;
                if _e181 {
                    let _e182 = d;
                    let _e183 = d;
                    d2_ = dot(_e182, _e183);
                    let _e185 = d2_;
                    if (_e185 > 0f) {
                        let _e187 = d;
                        let _e189 = r0_1[2u];
                        let _e190 = d2_;
                        local_8 = (_e187 * (_e189 * inverseSqrt(_e190)));
                    } else {
                        let _e195 = r0_1[2u];
                        local_8 = vec2<f32>(_e195, 0f);
                    }
                    let _e197 = local_8;
                    dt = _e197;
                    let _e198 = dt;
                    let _e199 = (*dpdx_1);
                    let _e202 = dt;
                    let _e203 = (*dpdy_1);
                    let _e207 = t_4;
                    param_42 = _e207;
                    param_43 = (abs(dot(_e198, _e199)) + abs(dot(_e202, _e203)));
                    param_44 = true;
                    let _e208 = tileNone_u0028_f1_u003b_f1_u003b_b1_u003b((&param_42), (&param_43), (&param_44));
                    cover_1 = _e208;
                }
            } else {
                let _e209 = type_25;
                if (_e209 == 3f) {
                    let _e211 = (*p_2);
                    let _e212 = r0_1;
                    d_1 = (_e211 - _e212.xy);
                    let _e215 = r0_1;
                    param_45 = _e215.zw;
                    let _e217 = d_1;
                    param_46 = _e217;
                    let _e218 = det_u0028_vf2_u003b_vf2_u003b((&param_45), (&param_46));
                    let _e219 = r0_1;
                    let _e221 = d_1;
                    param_47 = _e218;
                    param_48 = dot(_e219.zw, _e221);
                    let _e223 = atan2Fast_u0028_f1_u003b_f1_u003b((&param_47), (&param_48));
                    t_4 = fract((_e223 * 0.15915494f));
                } else {
                    let _e226 = colors_1;
                    param_49 = _e226;
                    let _e227 = fetch_u0028_f1_u003b((&param_49));
                    focal = _e227;
                    let _e228 = colors_1;
                    colors_1 = (_e228 + 1f);
                    let _e230 = (*p_2);
                    let _e231 = r0_1;
                    let _e235 = r0_1[2u];
                    d_2 = ((_e230 - _e231.xy) * _e235);
                    let _e237 = d_2;
                    let _e238 = focal;
                    de = dot(_e237, _e238.xy);
                    let _e241 = de;
                    let _e242 = de;
                    let _e244 = d_2;
                    let _e245 = d_2;
                    let _e248 = focal[3u];
                    root = sqrt(((_e241 * _e242) + (dot(_e244, _e245) * _e248)));
                    let _e252 = root;
                    let _e253 = de;
                    let _e256 = focal[2u];
                    t_4 = ((_e252 - _e253) * _e256);
                    let _e258 = none_1;
                    if _e258 {
                        let _e259 = de;
                        let _e260 = focal;
                        let _e264 = focal[3u];
                        let _e265 = d_2;
                        let _e268 = root;
                        let _e272 = focal;
                        let _e276 = focal[2u];
                        let _e278 = r0_1[2u];
                        dt_1 = (((((_e260.xy * _e259) + (_e265 * _e264)) / vec2(max(_e268, 0.00000000000000000001f))) - _e272.xy) * (_e276 * _e278));
                        let _e281 = dt_1;
                        let _e282 = (*dpdx_1);
                        let _e285 = dt_1;
                        let _e286 = (*dpdy_1);
                        let _e290 = t_4;
                        param_50 = _e290;
                        param_51 = (abs(dot(_e281, _e282)) + abs(dot(_e285, _e286)));
                        param_52 = true;
                        let _e291 = tileNone_u0028_f1_u003b_f1_u003b_b1_u003b((&param_50), (&param_51), (&param_52));
                        cover_1 = _e291;
                    }
                }
            }
        }
        let _e292 = t_4;
        param_53 = _e292;
        let _e294 = r1_1[2u];
        param_54 = _e294;
        let _e295 = tile_u0028_f1_u003b_f1_u003b((&param_53), (&param_54));
        param_55 = _e295;
        let _e296 = colors_1;
        param_56 = _e296;
        let _e298 = r1_1[0u];
        param_57 = _e298;
        let _e299 = ramp_u0028_f1_u003b_f1_u003b_f1_u003b((&param_55), (&param_56), (&param_57));
        color_5 = _e299;
        let _e300 = none_1;
        if _e300 {
            let _e301 = cover_1;
            let _e302 = color_5;
            color_5 = (_e302 * _e301);
        }
        let _e305 = r1_1[3u];
        if (_e305 == 0f) {
            let _e307 = color_5;
            return _e307;
        }
        let _e309 = r1_1[3u];
        let _e310 = (*record_2);
        (*record_2) = (_e310 + _e309);
        let _e312 = (*record_2);
        param_58 = _e312;
        let _e313 = fetch_u0028_f1_u003b((&param_58));
        r0_1 = _e313;
        let _e314 = (*record_2);
        param_59 = (_e314 + 1f);
        let _e316 = fetch_u0028_f1_u003b((&param_59));
        r1_1 = _e316;
    }
    let _e317 = color_5;
    let _e318 = (*record_2);
    param_60 = _e318;
    let _e319 = r0_1;
    param_61 = _e319;
    let _e320 = r1_1;
    param_62 = _e320;
    let _e321 = (*p_2);
    param_63 = _e321;
    let _e322 = (*dpdx_1);
    param_64 = _e322;
    let _e323 = (*dpdy_1);
    param_65 = _e323;
    let _e324 = sampled_u0028_f1_u003b_vf4_u003b_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b((&param_60), (&param_61), (&param_62), (&param_63), (&param_64), (&param_65));
    return (_e317 * _e324);
}

fn crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b(winding: ptr<function, f32>, crossWeight: ptr<function, f32>, dist2_: ptr<function, f32>, near: ptr<function, vec2<f32>>, dpdx_2: ptr<function, vec2<f32>>, dpdy_2: ptr<function, vec2<f32>>, aaScale: ptr<function, f32>) -> f32 {
    var cover_2: f32;
    var invDist: f32;
    var dist: f32;
    var aa: f32;
    var local_9: f32;

    let _e93 = (*winding);
    cover_2 = abs(_e93);
    let _e95 = cover_2;
    if (_e95 >= 1f) {
        return 1f;
    }
    if false {
        let _e97 = cover_2;
        return _e97;
    }
    let _e98 = (*dist2_);
    invDist = inverseSqrt(max(_e98, 0.000000000000000000000000000001f));
    let _e101 = (*dist2_);
    let _e102 = invDist;
    dist = (_e101 * _e102);
    let _e104 = (*near);
    let _e105 = (*dpdx_2);
    let _e108 = (*near);
    let _e109 = (*dpdy_2);
    let _e113 = invDist;
    let _e115 = (*aaScale);
    aa = max((((abs(dot(_e104, _e105)) + abs(dot(_e108, _e109))) * _e113) * _e115), 0.00000000000000000001f);
    let _e118 = cover_2;
    if (_e118 > 0.5f) {
        let _e120 = dist;
        local_9 = -(_e120);
    } else {
        let _e122 = dist;
        local_9 = _e122;
    }
    let _e123 = local_9;
    let _e124 = aa;
    let _e128 = cover_2;
    let _e129 = (*crossWeight);
    return mix(clamp((0.5f - (_e123 / _e124)), 0f, 1f), _e128, _e129);
}

fn rootsX_u0028_vf2_u003b_vf2_u003b_vf2_u003b(p1_: ptr<function, vec2<f32>>, p2_: ptr<function, vec2<f32>>, p3_: ptr<function, vec2<f32>>) -> vec2<f32> {
    var a_3: vec2<f32>;
    var b_1: vec2<f32>;
    var t_5: vec2<f32>;
    var discriminant: f32;
    var root_1: f32;
    var q: f32;
    var local_10: f32;
    var local_11: vec2<f32>;

    let _e92 = (*p1_);
    let _e93 = (*p2_);
    let _e96 = (*p3_);
    a_3 = ((_e92 - (_e93 * 2f)) + _e96);
    let _e98 = (*p1_);
    let _e99 = (*p2_);
    b_1 = (_e98 - _e99);
    let _e102 = a_3[1u];
    let _e105 = b_1[1u];
    let _e108 = b_1[1u];
    let _e110 = a_3[1u];
    if (abs(_e102) < (0.004f * (abs(_e105) + abs((_e108 - _e110))))) {
        let _e117 = (*p1_)[1u];
        let _e120 = (*p3_)[1u];
        if ((_e117 < 0f) == (_e120 < 0f)) {
            return vec2<f32>(-1000000000f, -1000000000f);
        }
        let _e124 = (*p1_)[1u];
        let _e126 = (*p1_)[1u];
        let _e128 = (*p3_)[1u];
        t_5 = vec2((_e124 / (_e126 - _e128)));
    } else {
        let _e133 = b_1[1u];
        let _e135 = b_1[1u];
        let _e138 = a_3[1u];
        let _e140 = (*p1_)[1u];
        discriminant = ((_e133 * _e135) - (_e138 * _e140));
        let _e143 = discriminant;
        if (_e143 <= 0f) {
            let _e146 = b_1[1u];
            let _e148 = a_3[1u];
            t_5 = vec2((_e146 / _e148));
        } else {
            let _e151 = discriminant;
            root_1 = sqrt(_e151);
            let _e154 = b_1[1u];
            let _e156 = b_1[1u];
            if (_e156 < 0f) {
                let _e158 = root_1;
                local_10 = -(_e158);
            } else {
                let _e160 = root_1;
                local_10 = _e160;
            }
            let _e161 = local_10;
            q = (_e154 + _e161);
            let _e164 = b_1[1u];
            if (_e164 < 0f) {
                let _e166 = q;
                let _e168 = a_3[1u];
                let _e171 = (*p1_)[1u];
                let _e172 = q;
                local_11 = vec2<f32>((_e166 / _e168), (_e171 / _e172));
            } else {
                let _e176 = (*p1_)[1u];
                let _e177 = q;
                let _e179 = q;
                let _e181 = a_3[1u];
                local_11 = vec2<f32>((_e176 / _e177), (_e179 / _e181));
            }
            let _e184 = local_11;
            t_5 = _e184;
        }
    }
    let _e186 = a_3[0u];
    let _e187 = t_5;
    let _e190 = b_1[0u];
    let _e194 = t_5;
    let _e197 = (*p1_)[0u];
    return ((((_e187 * _e186) - vec2((_e190 * 2f))) * _e194) + vec2(_e197));
}

fn rootCode_u0028_f1_u003b_f1_u003b_f1_u003b(y1_: ptr<function, f32>, y2_: ptr<function, f32>, y3_: ptr<function, f32>) -> vec2<f32> {
    var code: i32;

    let _e85 = (*y1_);
    let _e88 = (*y2_);
    let _e92 = (*y3_);
    code = (11892i >> bitcast<u32>(((select(0i, 1i, (_e85 < 0f)) | select(0i, 2i, (_e88 < 0f))) | select(0i, 4i, (_e92 < 0f)))));
    let _e98 = code;
    let _e102 = code;
    return vec2<f32>(select(0f, 1f, ((_e98 & 1i) != 0i)), select(0f, 1f, ((_e102 & 256i) != 0i)));
}

fn crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b(a_4: ptr<function, vec2<f32>>, b_2: ptr<function, vec2<f32>>, c_4: ptr<function, vec2<f32>>, invAaX: ptr<function, f32>, winding_1: ptr<function, f32>, crossWeight_1: ptr<function, f32>) {
    var code_1: vec2<f32>;
    var param_66: f32;
    var param_67: f32;
    var param_68: f32;
    var x_1: vec2<f32>;
    var param_69: vec2<f32>;
    var param_70: vec2<f32>;
    var param_71: vec2<f32>;

    let _e96 = (*a_4)[1u];
    param_66 = _e96;
    let _e98 = (*b_2)[1u];
    param_67 = _e98;
    let _e100 = (*c_4)[1u];
    param_68 = _e100;
    let _e101 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_66), (&param_67), (&param_68));
    code_1 = _e101;
    let _e103 = code_1[0u];
    let _e105 = code_1[1u];
    if ((_e103 + _e105) == 0f) {
        return;
    }
    let _e108 = (*a_4);
    param_69 = _e108;
    let _e109 = (*b_2);
    param_70 = _e109;
    let _e110 = (*c_4);
    param_71 = _e110;
    let _e111 = rootsX_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_69), (&param_70), (&param_71));
    let _e112 = (*invAaX);
    x_1 = (_e111 * _e112);
    let _e115 = code_1[0u];
    if (_e115 > 0f) {
        let _e118 = x_1[0u];
        let _e121 = (*winding_1);
        (*winding_1) = (_e121 + clamp((_e118 + 0.5f), 0f, 1f));
        if true {
            let _e123 = (*crossWeight_1);
            let _e125 = x_1[0u];
            (*crossWeight_1) = max(_e123, clamp((1f - (abs(_e125) * 2f)), 0f, 1f));
        }
    }
    let _e132 = code_1[1u];
    if (_e132 > 0f) {
        let _e135 = x_1[1u];
        let _e138 = (*winding_1);
        (*winding_1) = (_e138 - clamp((_e135 + 0.5f), 0f, 1f));
        if true {
            let _e140 = (*crossWeight_1);
            let _e142 = x_1[1u];
            (*crossWeight_1) = max(_e140, clamp((1f - (abs(_e142) * 2f)), 0f, 1f));
        }
    }
    return;
}

fn nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b(b0_: ptr<function, vec2<f32>>, b1_: ptr<function, vec2<f32>>, b2_: ptr<function, vec2<f32>>, dist2_1: ptr<function, f32>, near_1: ptr<function, vec2<f32>>) {
    var leg: vec2<f32>;
    var chord: vec2<f32>;
    var chord2_: f32;
    var a_5: f32;
    var param_72: vec2<f32>;
    var param_73: vec2<f32>;
    var b_3: f32;
    var param_74: vec2<f32>;
    var param_75: vec2<f32>;
    var d_3: f32;
    var param_76: vec2<f32>;
    var param_77: vec2<f32>;
    var s_1: f32;
    var invChord2_: f32;
    var local_12: f32;
    var u: f32;
    var lambda: f32;
    var t_6: f32;
    var gradient_1: vec2<f32>;
    var gradient2_: f32;
    var b0p: vec2<f32>;
    var param_78: vec2<f32>;
    var param_79: vec2<f32>;
    var param_80: vec2<f32>;
    var param_81: vec2<f32>;
    var v: vec2<f32>;
    var d2_1: f32;

    let _e113 = (*b1_);
    let _e114 = (*b0_);
    leg = (_e113 - _e114);
    let _e116 = (*b2_);
    let _e117 = (*b0_);
    chord = (_e116 - _e117);
    let _e119 = chord;
    let _e120 = chord;
    chord2_ = dot(_e119, _e120);
    let _e122 = (*b0_);
    param_72 = _e122;
    let _e123 = (*b2_);
    param_73 = _e123;
    let _e124 = det_u0028_vf2_u003b_vf2_u003b((&param_72), (&param_73));
    a_5 = _e124;
    let _e125 = (*b1_);
    param_74 = _e125;
    let _e126 = (*b0_);
    param_75 = _e126;
    let _e127 = det_u0028_vf2_u003b_vf2_u003b((&param_74), (&param_75));
    b_3 = (2f * _e127);
    let _e129 = (*b2_);
    param_76 = _e129;
    let _e130 = (*b1_);
    param_77 = _e130;
    let _e131 = det_u0028_vf2_u003b_vf2_u003b((&param_76), (&param_77));
    d_3 = (2f * _e131);
    let _e133 = a_5;
    let _e135 = b_3;
    let _e137 = d_3;
    s_1 = (((2f * _e133) + _e135) + _e137);
    let _e139 = s_1;
    let _e140 = s_1;
    let _e142 = chord2_;
    let _e144 = chord2_;
    if ((_e139 * _e140) <= ((0.04f * _e142) * _e144)) {
        let _e147 = chord2_;
        if (_e147 > 0f) {
            let _e149 = chord2_;
            local_12 = (1f / _e149);
        } else {
            local_12 = 0f;
        }
        let _e151 = local_12;
        invChord2_ = _e151;
        let _e152 = (*b0_);
        let _e153 = chord;
        let _e156 = invChord2_;
        u = clamp((-(dot(_e152, _e153)) * _e156), 0f, 1f);
        let _e159 = leg;
        let _e160 = chord;
        let _e162 = invChord2_;
        lambda = (dot(_e159, _e160) * _e162);
        let _e164 = u;
        let _e165 = lambda;
        let _e166 = lambda;
        let _e167 = lambda;
        let _e169 = lambda;
        let _e172 = u;
        t_6 = clamp((_e164 / max((_e165 + sqrt(max(((_e166 * _e167) + ((1f - (2f * _e169)) * _e172)), 0f))), 0.00000000000000000001f)), 0f, 1f);
    } else {
        let _e181 = b_3;
        let _e182 = (*b2_);
        let _e183 = (*b1_);
        let _e186 = d_3;
        let _e187 = leg;
        let _e190 = a_5;
        let _e191 = chord;
        gradient_1 = (((((_e182 - _e183) * _e181) + (_e187 * _e186)) + (_e191 * _e190)) * 2f);
        let _e196 = gradient_1[1u];
        let _e198 = gradient_1[0u];
        gradient_1 = vec2<f32>(_e196, -(_e198));
        let _e201 = gradient_1;
        let _e202 = gradient_1;
        gradient2_ = dot(_e201, _e202);
        let _e204 = gradient2_;
        let _e205 = s_1;
        let _e207 = s_1;
        let _e209 = chord2_;
        if (_e204 < (((0.000001f * _e205) * _e207) * _e209)) {
            let _e212 = (*b0_);
            let _e213 = (*b0_);
            let _e215 = (*b2_);
            let _e216 = (*b2_);
            t_6 = select(1f, 0f, (dot(_e212, _e213) < dot(_e215, _e216)));
        } else {
            let _e220 = (*b0_);
            let _e221 = b_3;
            let _e222 = d_3;
            let _e224 = a_5;
            let _e225 = a_5;
            let _e228 = gradient_1;
            let _e230 = gradient2_;
            b0p = (_e220 + ((_e228 * ((_e221 * _e222) - (_e224 * _e225))) / vec2(_e230)));
            let _e234 = b0p;
            param_78 = _e234;
            let _e235 = chord;
            param_79 = _e235;
            let _e236 = det_u0028_vf2_u003b_vf2_u003b((&param_78), (&param_79));
            let _e237 = leg;
            param_80 = _e237;
            let _e238 = b0p;
            param_81 = _e238;
            let _e239 = det_u0028_vf2_u003b_vf2_u003b((&param_80), (&param_81));
            let _e242 = s_1;
            t_6 = clamp(((_e236 + (2f * _e239)) / _e242), 0f, 1f);
        }
    }
    let _e245 = (*b0_);
    let _e246 = leg;
    let _e248 = chord;
    let _e249 = leg;
    let _e252 = t_6;
    let _e255 = t_6;
    v = (_e245 + (((_e246 * 2f) + ((_e248 - (_e249 * 2f)) * _e252)) * _e255));
    let _e258 = v;
    let _e259 = v;
    d2_1 = dot(_e258, _e259);
    let _e261 = d2_1;
    let _e262 = (*dist2_1);
    if (_e261 < _e262) {
        let _e264 = d2_1;
        (*dist2_1) = _e264;
        let _e265 = v;
        (*near_1) = _e265;
    }
    return;
}

fn blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b(a_6: ptr<function, vec2<f32>>, b_4: ptr<function, vec2<f32>>, c_5: ptr<function, vec2<f32>>, y_1: ptr<function, f32>, interval: ptr<function, f32>, invRadius: ptr<function, f32>, winding_2: ptr<function, f32>) {
    var code_2: vec2<f32>;
    var param_82: f32;
    var param_83: f32;
    var param_84: f32;
    var u_1: f32;
    var weight: f32;
    var x_2: vec2<f32>;
    var param_85: vec2<f32>;
    var param_86: vec2<f32>;
    var param_87: vec2<f32>;

    let _e99 = (*a_6)[1u];
    let _e100 = (*y_1);
    let _e103 = (*b_4)[1u];
    let _e104 = (*y_1);
    let _e107 = (*c_5)[1u];
    let _e108 = (*y_1);
    param_82 = (_e99 - _e100);
    param_83 = (_e103 - _e104);
    param_84 = (_e107 - _e108);
    let _e110 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_82), (&param_83), (&param_84));
    code_2 = _e110;
    let _e112 = code_2[0u];
    let _e114 = code_2[1u];
    if ((_e112 + _e114) == 0f) {
        return;
    }
    let _e117 = (*y_1);
    let _e118 = (*invRadius);
    u_1 = (_e117 * _e118);
    let _e120 = u_1;
    let _e121 = u_1;
    let _e124 = (*interval);
    let _e126 = (*invRadius);
    weight = ((1f - (_e120 * _e121)) * ((0.375f * _e124) * _e126));
    let _e130 = (*a_6)[0u];
    let _e132 = (*a_6)[1u];
    let _e133 = (*y_1);
    let _e137 = (*b_4)[0u];
    let _e139 = (*b_4)[1u];
    let _e140 = (*y_1);
    let _e144 = (*c_5)[0u];
    let _e146 = (*c_5)[1u];
    let _e147 = (*y_1);
    param_85 = vec2<f32>(_e130, (_e132 - _e133));
    param_86 = vec2<f32>(_e137, (_e139 - _e140));
    param_87 = vec2<f32>(_e144, (_e146 - _e147));
    let _e150 = rootsX_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_85), (&param_86), (&param_87));
    let _e151 = (*invRadius);
    x_2 = (_e150 * _e151);
    let _e154 = code_2[0u];
    if (_e154 > 0f) {
        let _e156 = weight;
        let _e158 = x_2[0u];
        let _e161 = (*winding_2);
        (*winding_2) = (_e161 + (_e156 * smoothstep(-1f, 1f, _e158)));
    }
    let _e164 = code_2[1u];
    if (_e164 > 0f) {
        let _e166 = weight;
        let _e168 = x_2[1u];
        let _e171 = (*winding_2);
        (*winding_2) = (_e171 - (_e166 * smoothstep(-1f, 1f, _e168)));
    }
    return;
}

fn blurSegment_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b(a_7: ptr<function, vec2<f32>>, b_5: ptr<function, vec2<f32>>, c_6: ptr<function, vec2<f32>>, xSpan: ptr<function, f32>, radius: ptr<function, f32>, invRadius_1: ptr<function, f32>, winding_3: ptr<function, f32>) {
    var yMin: f32;
    var yMax: f32;
    var curve: f32;
    var tExtremum: f32;
    var local_13: f32;
    var yExtremum: f32;
    var local_14: f32;
    var ySpan: f32;
    var spans: f32;
    var spanLo: f32;
    var interval_1: f32;
    var i_1: i32;
    var y_2: f32;
    var param_88: vec2<f32>;
    var param_89: vec2<f32>;
    var param_90: vec2<f32>;
    var param_91: f32;
    var param_92: f32;
    var param_93: f32;
    var param_94: f32;
    var param_95: vec2<f32>;
    var param_96: vec2<f32>;
    var param_97: vec2<f32>;
    var param_98: f32;
    var param_99: f32;
    var param_100: f32;
    var param_101: f32;
    var tipLo: f32;
    var tip: f32;
    var param_102: vec2<f32>;
    var param_103: vec2<f32>;
    var param_104: vec2<f32>;
    var param_105: f32;
    var param_106: f32;
    var param_107: f32;
    var param_108: f32;
    var param_109: vec2<f32>;
    var param_110: vec2<f32>;
    var param_111: vec2<f32>;
    var param_112: f32;
    var param_113: f32;
    var param_114: f32;
    var param_115: f32;
    var phi_1062_: bool;

    let _e132 = (*a_7)[1u];
    let _e134 = (*c_6)[1u];
    yMin = min(_e132, _e134);
    let _e137 = (*a_7)[1u];
    let _e139 = (*c_6)[1u];
    yMax = max(_e137, _e139);
    let _e142 = (*a_7)[1u];
    let _e144 = (*b_5)[1u];
    let _e148 = (*c_6)[1u];
    curve = ((_e142 - (2f * _e144)) + _e148);
    let _e150 = curve;
    if (_e150 != 0f) {
        let _e153 = (*a_7)[1u];
        let _e155 = (*b_5)[1u];
        let _e157 = curve;
        local_13 = ((_e153 - _e155) / _e157);
    } else {
        local_13 = 0f;
    }
    let _e159 = local_13;
    tExtremum = _e159;
    let _e160 = tExtremum;
    let _e162 = tExtremum;
    if ((_e160 > 0f) && (_e162 < 1f)) {
        let _e165 = curve;
        let _e166 = tExtremum;
        let _e169 = (*b_5)[1u];
        let _e171 = (*a_7)[1u];
        let _e175 = tExtremum;
        let _e178 = (*a_7)[1u];
        local_14 = ((((_e165 * _e166) + (2f * (_e169 - _e171))) * _e175) + _e178);
    } else {
        let _e180 = yMax;
        local_14 = _e180;
    }
    let _e181 = local_14;
    yExtremum = _e181;
    let _e182 = yMax;
    let _e183 = yMin;
    ySpan = (_e182 - _e183);
    spans = 2f;
    if true {
        let _e185 = (*xSpan);
        let _e186 = ySpan;
        let _e187 = (*radius);
        let _e191 = ySpan;
        let _e195 = (*invRadius_1);
        spans = clamp(ceil(((((_e185 * min(_e186, (2f * _e187))) / max(_e191, 0.00000000000000000001f)) * 0.5f) * _e195)), 2f, 3f);
    }
    let _e199 = yMin;
    let _e200 = (*radius);
    spanLo = max(_e199, -(_e200));
    let _e203 = yMax;
    let _e204 = (*radius);
    let _e206 = spanLo;
    let _e208 = spans;
    interval_1 = ((min(_e203, _e204) - _e206) / _e208);
    let _e210 = interval_1;
    if (_e210 > 0f) {
        i_1 = 0i;
        loop {
            let _e212 = i_1;
            if (_e212 < 3i) {
                phi_1062_ = true;
                if true {
                    let _e214 = i_1;
                    let _e216 = spans;
                    phi_1062_ = (f32(_e214) >= _e216);
                }
                let _e219 = phi_1062_;
                if _e219 {
                    break;
                }
                let _e220 = spanLo;
                let _e221 = interval_1;
                let _e222 = i_1;
                y_2 = (_e220 + (_e221 * f32(_e222)));
                let _e226 = y_2;
                let _e227 = interval_1;
                let _e230 = (*a_7);
                param_88 = _e230;
                let _e231 = (*b_5);
                param_89 = _e231;
                let _e232 = (*c_6);
                param_90 = _e232;
                param_91 = (_e226 + (_e227 * 0.21132486f));
                let _e233 = interval_1;
                param_92 = _e233;
                let _e234 = (*invRadius_1);
                param_93 = _e234;
                let _e235 = (*winding_3);
                param_94 = _e235;
                blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_88), (&param_89), (&param_90), (&param_91), (&param_92), (&param_93), (&param_94));
                let _e236 = param_94;
                (*winding_3) = _e236;
                let _e237 = y_2;
                let _e238 = interval_1;
                let _e241 = (*a_7);
                param_95 = _e241;
                let _e242 = (*b_5);
                param_96 = _e242;
                let _e243 = (*c_6);
                param_97 = _e243;
                param_98 = (_e237 + (_e238 * 0.7886751f));
                let _e244 = interval_1;
                param_99 = _e244;
                let _e245 = (*invRadius_1);
                param_100 = _e245;
                let _e246 = (*winding_3);
                param_101 = _e246;
                blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_95), (&param_96), (&param_97), (&param_98), (&param_99), (&param_100), (&param_101));
                let _e247 = param_101;
                (*winding_3) = _e247;
                continue;
            } else {
                break;
            }
            continuing {
                let _e248 = i_1;
                i_1 = (_e248 + 1i);
            }
        }
    }
    let _e250 = yExtremum;
    let _e251 = yMax;
    let _e253 = (*radius);
    tipLo = max(min(_e250, _e251), -(_e253));
    let _e256 = yExtremum;
    let _e257 = yMin;
    let _e259 = (*radius);
    let _e261 = tipLo;
    tip = (min(max(_e256, _e257), _e259) - _e261);
    let _e263 = tip;
    if (_e263 > 0f) {
        let _e265 = tipLo;
        let _e266 = tip;
        let _e269 = (*a_7);
        param_102 = _e269;
        let _e270 = (*b_5);
        param_103 = _e270;
        let _e271 = (*c_6);
        param_104 = _e271;
        param_105 = (_e265 + (_e266 * 0.21132486f));
        let _e272 = tip;
        param_106 = _e272;
        let _e273 = (*invRadius_1);
        param_107 = _e273;
        let _e274 = (*winding_3);
        param_108 = _e274;
        blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_102), (&param_103), (&param_104), (&param_105), (&param_106), (&param_107), (&param_108));
        let _e275 = param_108;
        (*winding_3) = _e275;
        let _e276 = tipLo;
        let _e277 = tip;
        let _e280 = (*a_7);
        param_109 = _e280;
        let _e281 = (*b_5);
        param_110 = _e281;
        let _e282 = (*c_6);
        param_111 = _e282;
        param_112 = (_e276 + (_e277 * 0.7886751f));
        let _e283 = tip;
        param_113 = _e283;
        let _e284 = (*invRadius_1);
        param_114 = _e284;
        let _e285 = (*winding_3);
        param_115 = _e285;
        blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_109), (&param_110), (&param_111), (&param_112), (&param_113), (&param_114), (&param_115));
        let _e286 = param_115;
        (*winding_3) = _e286;
    }
    return;
}

fn wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b(y1_1: ptr<function, f32>, y2_1: ptr<function, f32>, y3_1: ptr<function, f32>) -> f32 {
    var code_3: vec2<f32>;
    var param_116: f32;
    var param_117: f32;
    var param_118: f32;

    let _e88 = (*y1_1);
    param_116 = _e88;
    let _e89 = (*y2_1);
    param_117 = _e89;
    let _e90 = (*y3_1);
    param_118 = _e90;
    let _e91 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_116), (&param_117), (&param_118));
    code_3 = _e91;
    let _e93 = code_3[0u];
    let _e95 = code_3[1u];
    return (_e93 - _e95);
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
    var local_15: f32;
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
    var param_119: f32;
    var lane: i32;
    var segment: f32;
    var ys: vec4<f32>;
    var param_120: f32;
    var ay_1: f32;
    var by: f32;
    var cy: f32;
    var xLo: f32;
    var param_121: f32;
    var param_122: f32;
    var param_123: f32;
    var param_124: f32;
    var param_125: f32;
    var param_126: f32;
    var xs: vec4<f32>;
    var param_127: f32;
    var xHi: f32;
    var a_8: vec2<f32>;
    var b_6: vec2<f32>;
    var c_7: vec2<f32>;
    var param_128: vec2<f32>;
    var param_129: vec2<f32>;
    var param_130: vec2<f32>;
    var param_131: f32;
    var param_132: f32;
    var param_133: f32;
    var param_134: f32;
    var dx_1: f32;
    var param_135: vec2<f32>;
    var param_136: vec2<f32>;
    var param_137: vec2<f32>;
    var param_138: f32;
    var param_139: vec2<f32>;
    var param_140: vec2<f32>;
    var param_141: vec2<f32>;
    var param_142: vec2<f32>;
    var param_143: f32;
    var param_144: f32;
    var param_145: f32;
    var sa: vec2<f32>;
    var sb: vec2<f32>;
    var sc: vec2<f32>;
    var shapeLo: f32;
    var shapeHi: f32;
    var param_146: f32;
    var param_147: f32;
    var param_148: f32;
    var shapeDx: f32;
    var param_149: vec2<f32>;
    var param_150: vec2<f32>;
    var param_151: vec2<f32>;
    var param_152: f32;
    var param_153: vec2<f32>;
    var param_154: vec2<f32>;
    var param_155: vec2<f32>;
    var param_156: vec2<f32>;
    var param_157: f32;
    var param_158: f32;
    var param_159: f32;
    var fillAlpha: f32;
    var local_16: f32;
    var param_160: f32;
    var param_161: f32;
    var param_162: f32;
    var param_163: vec2<f32>;
    var param_164: vec2<f32>;
    var param_165: vec2<f32>;
    var param_166: f32;
    var alpha_2: f32;
    var local_17: f32;
    var shapeAlpha: f32;
    var param_167: f32;
    var param_168: f32;
    var param_169: f32;
    var param_170: vec2<f32>;
    var param_171: vec2<f32>;
    var param_172: vec2<f32>;
    var param_173: f32;
    var crispInner: f32;
    var shadow: f32;
    var local_18: f32;
    var phi_1246_: bool;
    var phi_1247_: bool;
    var phi_1490_: bool;

    let _e196 = (*dpdx_3);
    let _e198 = (*dpdy_3);
    footprint = (abs(_e196) + abs(_e198));
    let _e202 = footprint[0u];
    let _e204 = footprint[1u];
    footprintMax = max(_e202, _e204);
    let _e206 = footprintMax;
    let _e207 = (*aaScale_1);
    aa_1 = max((_e206 * _e207), 0.00000000000000000001f);
    let _e211 = footprint[0u];
    let _e212 = (*aaScale_1);
    invAaX_1 = (1f / max((_e211 * _e212), 0.00000000000000000001f));
    radius_1 = 0f;
    invRadius_2 = 0f;
    innerFade = 1f;
    inner = false;
    innerBlend = false;
    blur = false;
    let _e217 = (*feather)[0u];
    if (_e217 >= 0f) {
        let _e220 = (*feather)[0u];
        let _e221 = aa_1;
        radius_1 = max(_e220, (_e221 * 0.5f));
        let _e224 = radius_1;
        invRadius_2 = (1f / _e224);
        let _e227 = (*feather)[3u];
        inner = (_e227 > 0.5f);
        let _e229 = inner;
        if _e229 {
            let _e231 = (*feather)[0u];
            blur = (_e231 > 0f);
            let _e233 = blur;
            if _e233 {
                let _e235 = (*feather)[0u];
                let _e236 = footprintMax;
                innerFade = min((_e235 / max(_e236, 0.00000000000000000001f)), 1f);
                let _e240 = innerFade;
                let _e241 = (_e240 < 1f);
                phi_1247_ = _e241;
                if _e241 {
                    let _e243 = (*feather)[1u];
                    let _e244 = (_e243 != 0f);
                    phi_1246_ = _e244;
                    if !(_e244) {
                        let _e247 = (*feather)[2u];
                        phi_1246_ = (_e247 != 0f);
                    }
                    let _e250 = phi_1246_;
                    phi_1247_ = _e250;
                }
                let _e252 = phi_1247_;
                innerBlend = _e252;
            }
        } else {
            let _e254 = (*feather)[0u];
            let _e256 = footprint[0u];
            let _e258 = footprint[1u];
            blur = (_e254 > (min(_e256, _e258) * 0.5f));
        }
    }
    let _e262 = blur;
    let _e264 = innerBlend;
    crisp = (!(_e262) || _e264);
    let _e266 = aa_1;
    let _e267 = radius_1;
    let _e269 = inner;
    if _e269 {
        let _e271 = (*shapeShift)[0u];
        local_15 = abs(_e271);
    } else {
        local_15 = 0f;
    }
    let _e273 = local_15;
    window = ((_e266 + _e267) + _e273);
    dist2_2 = 100000000000000000000f;
    winding_4 = 0f;
    crossWeight_2 = 0f;
    blurWinding = 0f;
    shapeDist2_ = 100000000000000000000f;
    shapeWinding = 0f;
    shapeCrossWeight = 0f;
    near_2 = vec2<f32>(0f, 0f);
    shapeNear = vec2<f32>(0f, 0f);
    let _e276 = (*slab)[1u];
    count = i32(_e276);
    let _e279 = (*slab)[0u];
    indexTexel = _e279;
    i_2 = 0i;
    loop {
        let _e280 = i_2;
        if (_e280 < 256i) {
            let _e282 = i_2;
            let _e283 = count;
            if (_e282 >= _e283) {
                break;
            }
            let _e285 = indexTexel;
            param_119 = _e285;
            let _e286 = fetch_u0028_f1_u003b((&param_119));
            indices = _e286;
            let _e287 = indexTexel;
            indexTexel = (_e287 + 1f);
            lane = 0i;
            loop {
                let _e289 = lane;
                if (_e289 < 4i) {
                    let _e291 = i_2;
                    let _e292 = lane;
                    let _e294 = count;
                    if ((_e291 + _e292) >= _e294) {
                        break;
                    }
                    let _e297 = (*slab)[0u];
                    let _e299 = indices[0u];
                    segment = (_e297 - _e299);
                    let _e301 = indices;
                    indices = _e301.yzwx;
                    let _e303 = segment;
                    param_120 = _e303;
                    let _e304 = fetch_u0028_f1_u003b((&param_120));
                    ys = _e304;
                    let _e306 = ys[0u];
                    let _e308 = (*p_3)[1u];
                    ay_1 = (_e306 - _e308);
                    let _e311 = ys[1u];
                    let _e313 = (*p_3)[1u];
                    by = (_e311 - _e313);
                    let _e316 = ys[2u];
                    let _e318 = (*p_3)[1u];
                    cy = (_e316 - _e318);
                    let _e321 = ys[3u];
                    let _e323 = (*p_3)[0u];
                    xLo = (_e321 - _e323);
                    let _e325 = xLo;
                    let _e326 = window;
                    if (_e325 > _e326) {
                        let _e328 = blur;
                        if _e328 {
                            let _e329 = ay_1;
                            let _e330 = invRadius_2;
                            let _e333 = cy;
                            let _e334 = invRadius_2;
                            let _e338 = blurWinding;
                            blurWinding = (_e338 + (smoothstep(-1f, 1f, (_e329 * _e330)) - smoothstep(-1f, 1f, (_e333 * _e334))));
                        }
                        let _e340 = crisp;
                        if _e340 {
                            let _e341 = ay_1;
                            param_121 = _e341;
                            let _e342 = by;
                            param_122 = _e342;
                            let _e343 = cy;
                            param_123 = _e343;
                            let _e344 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_121), (&param_122), (&param_123));
                            let _e345 = winding_4;
                            winding_4 = (_e345 + _e344);
                        }
                        let _e347 = inner;
                        if _e347 {
                            let _e348 = ay_1;
                            let _e350 = (*shapeShift)[1u];
                            let _e352 = by;
                            let _e354 = (*shapeShift)[1u];
                            let _e356 = cy;
                            let _e358 = (*shapeShift)[1u];
                            param_124 = (_e348 + _e350);
                            param_125 = (_e352 + _e354);
                            param_126 = (_e356 + _e358);
                            let _e360 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_124), (&param_125), (&param_126));
                            let _e361 = shapeWinding;
                            shapeWinding = (_e361 + _e360);
                        }
                        continue;
                    }
                    let _e363 = segment;
                    param_127 = (_e363 + 1f);
                    let _e365 = fetch_u0028_f1_u003b((&param_127));
                    xs = _e365;
                    let _e367 = xs[3u];
                    let _e369 = (*p_3)[0u];
                    xHi = (_e367 - _e369);
                    let _e371 = xHi;
                    let _e372 = window;
                    if (_e371 < -(_e372)) {
                        continue;
                    }
                    let _e376 = xs[0u];
                    let _e378 = (*p_3)[0u];
                    let _e380 = ay_1;
                    a_8 = vec2<f32>((_e376 - _e378), _e380);
                    let _e383 = xs[1u];
                    let _e385 = (*p_3)[0u];
                    let _e387 = by;
                    b_6 = vec2<f32>((_e383 - _e385), _e387);
                    let _e390 = xs[2u];
                    let _e392 = (*p_3)[0u];
                    let _e394 = cy;
                    c_7 = vec2<f32>((_e390 - _e392), _e394);
                    let _e396 = blur;
                    if _e396 {
                        let _e397 = xHi;
                        let _e398 = xLo;
                        let _e400 = a_8;
                        param_128 = _e400;
                        let _e401 = b_6;
                        param_129 = _e401;
                        let _e402 = c_7;
                        param_130 = _e402;
                        param_131 = (_e397 - _e398);
                        let _e403 = radius_1;
                        param_132 = _e403;
                        let _e404 = invRadius_2;
                        param_133 = _e404;
                        let _e405 = blurWinding;
                        param_134 = _e405;
                        blurSegment_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_128), (&param_129), (&param_130), (&param_131), (&param_132), (&param_133), (&param_134));
                        let _e406 = param_134;
                        blurWinding = _e406;
                    }
                    let _e407 = crisp;
                    phi_1490_ = _e407;
                    if _e407 {
                        let _e408 = xHi;
                        let _e409 = aa_1;
                        phi_1490_ = (_e408 >= -(_e409));
                    }
                    let _e413 = phi_1490_;
                    if _e413 {
                        if true {
                            let _e414 = xLo;
                            let _e415 = xHi;
                            dx_1 = max(max(_e414, -(_e415)), 0f);
                            let _e419 = dx_1;
                            let _e420 = dx_1;
                            let _e422 = dist2_2;
                            if ((_e419 * _e420) < _e422) {
                                let _e424 = a_8;
                                param_135 = _e424;
                                let _e425 = b_6;
                                param_136 = _e425;
                                let _e426 = c_7;
                                param_137 = _e426;
                                let _e427 = dist2_2;
                                param_138 = _e427;
                                let _e428 = near_2;
                                param_139 = _e428;
                                nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b((&param_135), (&param_136), (&param_137), (&param_138), (&param_139));
                                let _e429 = param_138;
                                dist2_2 = _e429;
                                let _e430 = param_139;
                                near_2 = _e430;
                            }
                        }
                        let _e431 = a_8;
                        param_140 = _e431;
                        let _e432 = b_6;
                        param_141 = _e432;
                        let _e433 = c_7;
                        param_142 = _e433;
                        let _e434 = invAaX_1;
                        param_143 = _e434;
                        let _e435 = winding_4;
                        param_144 = _e435;
                        let _e436 = crossWeight_2;
                        param_145 = _e436;
                        crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b((&param_140), (&param_141), (&param_142), (&param_143), (&param_144), (&param_145));
                        let _e437 = param_144;
                        winding_4 = _e437;
                        let _e438 = param_145;
                        crossWeight_2 = _e438;
                    }
                    let _e439 = inner;
                    if _e439 {
                        let _e440 = a_8;
                        let _e441 = (*shapeShift);
                        sa = (_e440 + _e441);
                        let _e443 = b_6;
                        let _e444 = (*shapeShift);
                        sb = (_e443 + _e444);
                        let _e446 = c_7;
                        let _e447 = (*shapeShift);
                        sc = (_e446 + _e447);
                        let _e449 = xLo;
                        let _e451 = (*shapeShift)[0u];
                        shapeLo = (_e449 + _e451);
                        let _e453 = xHi;
                        let _e455 = (*shapeShift)[0u];
                        shapeHi = (_e453 + _e455);
                        let _e457 = shapeLo;
                        let _e458 = aa_1;
                        if (_e457 > _e458) {
                            let _e461 = sa[1u];
                            param_146 = _e461;
                            let _e463 = sb[1u];
                            param_147 = _e463;
                            let _e465 = sc[1u];
                            param_148 = _e465;
                            let _e466 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_146), (&param_147), (&param_148));
                            let _e467 = shapeWinding;
                            shapeWinding = (_e467 + _e466);
                        } else {
                            let _e469 = shapeHi;
                            let _e470 = aa_1;
                            if (_e469 >= -(_e470)) {
                                if true {
                                    let _e473 = shapeLo;
                                    let _e474 = shapeHi;
                                    shapeDx = max(max(_e473, -(_e474)), 0f);
                                    let _e478 = shapeDx;
                                    let _e479 = shapeDx;
                                    let _e481 = shapeDist2_;
                                    if ((_e478 * _e479) < _e481) {
                                        let _e483 = sa;
                                        param_149 = _e483;
                                        let _e484 = sb;
                                        param_150 = _e484;
                                        let _e485 = sc;
                                        param_151 = _e485;
                                        let _e486 = shapeDist2_;
                                        param_152 = _e486;
                                        let _e487 = shapeNear;
                                        param_153 = _e487;
                                        nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b((&param_149), (&param_150), (&param_151), (&param_152), (&param_153));
                                        let _e488 = param_152;
                                        shapeDist2_ = _e488;
                                        let _e489 = param_153;
                                        shapeNear = _e489;
                                    }
                                }
                                let _e490 = sa;
                                param_154 = _e490;
                                let _e491 = sb;
                                param_155 = _e491;
                                let _e492 = sc;
                                param_156 = _e492;
                                let _e493 = invAaX_1;
                                param_157 = _e493;
                                let _e494 = shapeWinding;
                                param_158 = _e494;
                                let _e495 = shapeCrossWeight;
                                param_159 = _e495;
                                crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b((&param_154), (&param_155), (&param_156), (&param_157), (&param_158), (&param_159));
                                let _e496 = param_158;
                                shapeWinding = _e496;
                                let _e497 = param_159;
                                shapeCrossWeight = _e497;
                            }
                        }
                    }
                    continue;
                } else {
                    break;
                }
                continuing {
                    let _e498 = lane;
                    lane = (_e498 + 1i);
                }
            }
            continue;
        } else {
            break;
        }
        continuing {
            let _e500 = i_2;
            i_2 = (_e500 + 4i);
        }
    }
    let _e502 = crisp;
    if _e502 {
        let _e503 = winding_4;
        param_160 = _e503;
        let _e504 = crossWeight_2;
        param_161 = _e504;
        let _e505 = dist2_2;
        param_162 = _e505;
        let _e506 = near_2;
        param_163 = _e506;
        let _e507 = (*dpdx_3);
        param_164 = _e507;
        let _e508 = (*dpdy_3);
        param_165 = _e508;
        let _e509 = (*aaScale_1);
        param_166 = _e509;
        let _e510 = crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b((&param_160), (&param_161), (&param_162), (&param_163), (&param_164), (&param_165), (&param_166));
        local_16 = _e510;
    } else {
        local_16 = 0f;
    }
    let _e511 = local_16;
    fillAlpha = _e511;
    let _e512 = blur;
    if _e512 {
        let _e513 = blurWinding;
        local_17 = min(abs(_e513), 1f);
    } else {
        let _e516 = fillAlpha;
        local_17 = _e516;
    }
    let _e517 = local_17;
    alpha_2 = _e517;
    let _e518 = inner;
    if !(_e518) {
        let _e520 = alpha_2;
        return _e520;
    }
    let _e521 = shapeWinding;
    param_167 = _e521;
    let _e522 = shapeCrossWeight;
    param_168 = _e522;
    let _e523 = shapeDist2_;
    param_169 = _e523;
    let _e524 = shapeNear;
    param_170 = _e524;
    let _e525 = (*dpdx_3);
    param_171 = _e525;
    let _e526 = (*dpdy_3);
    param_172 = _e526;
    let _e527 = (*aaScale_1);
    param_173 = _e527;
    let _e528 = crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b((&param_167), (&param_168), (&param_169), (&param_170), (&param_171), (&param_172), (&param_173));
    shapeAlpha = _e528;
    let _e529 = shapeAlpha;
    let _e530 = fillAlpha;
    crispInner = max((_e529 - _e530), 0f);
    let _e533 = blur;
    if !(_e533) {
        let _e535 = crispInner;
        return _e535;
    }
    let _e536 = alpha_2;
    let _e538 = shapeAlpha;
    shadow = ((1f - _e536) * _e538);
    let _e540 = innerBlend;
    if _e540 {
        let _e541 = crispInner;
        let _e542 = shadow;
        let _e543 = innerFade;
        local_18 = mix(_e541, _e542, _e543);
    } else {
        let _e545 = shadow;
        let _e546 = innerFade;
        local_18 = (_e545 * _e546);
    }
    let _e548 = local_18;
    return _e548;
}

fn shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b(slab_1: ptr<function, vec4<f32>>, dpdx_4: ptr<function, vec2<f32>>, dpdy_4: ptr<function, vec2<f32>>, covered: ptr<function, bool>, gradient_2: ptr<function, bool>, polygonRecord: ptr<function, f32>) -> vec4<f32> {
    var paintRecord: f32;
    var featherRecord: f32;
    var aaScale_2: f32;
    var dark: bool;
    var appearance: vec4<f32>;
    var param_174: f32;
    var polygonBits: f32;
    var feather_1: vec4<f32>;
    var local_19: vec4<f32>;
    var param_175: f32;
    var p_4: vec2<f32>;
    var alpha_3: f32;
    var param_176: vec4<f32>;
    var param_177: vec2<f32>;
    var param_178: vec2<f32>;
    var param_179: vec2<f32>;
    var param_180: vec2<f32>;
    var param_181: f32;
    var param_182: vec4<f32>;
    var color_6: vec4<f32>;
    var param_183: f32;
    var param_184: vec3<f32>;
    var param_185: f32;
    var paintColor: vec4<f32>;
    var local_20: vec4<f32>;
    var param_186: f32;
    var param_187: vec2<f32>;
    var param_188: vec2<f32>;
    var param_189: vec2<f32>;
    var param_190: bool;
    var darkColor: vec4<f32>;
    var param_191: f32;
    var style: vec4<f32>;
    var param_192: f32;
    var param_193: vec3<f32>;
    var param_194: f32;
    var param_195: vec3<f32>;
    var param_196: f32;
    var param_197: vec2<f32>;

    paintRecord = -1f;
    featherRecord = -1f;
    aaScale_2 = 1f;
    dark = false;
    (*gradient_2) = false;
    (*polygonRecord) = -1f;
    let _e127 = (*slab_1)[3u];
    if (_e127 >= 0f) {
        let _e130 = (*slab_1)[3u];
        if (_e130 <= 1f) {
            let _e133 = (*slab_1)[3u];
            aaScale_2 = _e133;
        } else {
            let _e135 = (*slab_1)[3u];
            paintRecord = (_e135 - 2f);
        }
    } else {
        let _e138 = (*slab_1)[3u];
        if (_e138 <= -2f) {
            let _e141 = (*slab_1)[3u];
            featherRecord = (-(_e141) - 2f);
        } else {
            let _e145 = (*slab_1)[2u];
            param_174 = (_e145 + 1f);
            let _e147 = fetch_u0028_f1_u003b((&param_174));
            appearance = _e147;
            let _e149 = appearance[0u];
            paintRecord = _e149;
            let _e151 = appearance[1u];
            featherRecord = _e151;
            let _e153 = appearance[2u];
            aaScale_2 = _e153;
            let _e155 = appearance[3u];
            polygonBits = floor((_e155 * 0.5f));
            let _e159 = appearance[3u];
            let _e160 = polygonBits;
            dark = ((_e159 - (_e160 * 2f)) > 0.5f);
            let _e164 = polygonBits;
            (*polygonRecord) = (_e164 - 1f);
        }
    }
    let _e166 = featherRecord;
    if (_e166 >= 0f) {
        let _e168 = featherRecord;
        param_175 = _e168;
        let _e169 = fetch_u0028_f1_u003b((&param_175));
        local_19 = _e169;
    } else {
        local_19 = vec4<f32>(-1f, 0f, 0f, 0f);
    }
    let _e170 = local_19;
    feather_1 = _e170;
    let _e171 = v_local_1;
    let _e172 = feather_1;
    p_4 = (_e171 - _e172.yz);
    let _e175 = p_4;
    let _e176 = v_local_1;
    let _e178 = (*slab_1);
    param_176 = _e178;
    let _e179 = p_4;
    param_177 = _e179;
    param_178 = (_e175 - _e176);
    let _e180 = (*dpdx_4);
    param_179 = _e180;
    let _e181 = (*dpdy_4);
    param_180 = _e181;
    let _e182 = aaScale_2;
    param_181 = _e182;
    let _e183 = feather_1;
    param_182 = _e183;
    let _e184 = coverage_u0028_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf4_u003b((&param_176), (&param_177), (&param_178), (&param_179), (&param_180), (&param_181), (&param_182));
    alpha_3 = _e184;
    let _e185 = alpha_3;
    (*covered) = (_e185 > 0f);
    let _e187 = (*covered);
    if !(_e187) {
        return vec4<f32>(0f, 0f, 0f, 0f);
    }
    let _e190 = (*slab_1)[2u];
    param_183 = _e190;
    let _e191 = fetch_u0028_f1_u003b((&param_183));
    color_6 = _e191;
    let _e192 = color_6;
    param_184 = _e192.xyz;
    let _e195 = color_6[3u];
    param_185 = _e195;
    let _e196 = spineLinearPma_u0028_vf3_u003b_f1_u003b((&param_184), (&param_185));
    color_6[0u] = _e196.x;
    color_6[1u] = _e196.y;
    color_6[2u] = _e196.z;
    let _e203 = paintRecord;
    if (_e203 >= 0f) {
        let _e205 = paintRecord;
        param_186 = _e205;
        let _e206 = p_4;
        param_187 = _e206;
        let _e207 = (*dpdx_4);
        param_188 = _e207;
        let _e208 = (*dpdy_4);
        param_189 = _e208;
        let _e209 = (*gradient_2);
        param_190 = _e209;
        let _e210 = paint_u0028_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_b1_u003b((&param_186), (&param_187), (&param_188), (&param_189), (&param_190));
        let _e211 = param_190;
        (*gradient_2) = _e211;
        local_20 = _e210;
    } else {
        local_20 = vec4<f32>(1f, 1f, 1f, 1f);
    }
    let _e212 = local_20;
    paintColor = _e212;
    let _e213 = dark;
    if _e213 {
        let _e215 = (*slab_1)[2u];
        param_191 = (_e215 + 2f);
        let _e217 = fetch_u0028_f1_u003b((&param_191));
        darkColor = _e217;
        let _e219 = (*slab_1)[2u];
        param_192 = (_e219 + 3f);
        let _e221 = fetch_u0028_f1_u003b((&param_192));
        style = _e221;
        let _e222 = darkColor;
        param_193 = _e222.xyz;
        let _e225 = color_6[3u];
        param_194 = _e225;
        let _e226 = spineLinearPma_u0028_vf3_u003b_f1_u003b((&param_193), (&param_194));
        darkColor[0u] = _e226.x;
        darkColor[1u] = _e226.y;
        darkColor[2u] = _e226.z;
        let _e233 = style;
        param_195 = _e233.xyz;
        let _e236 = style[3u];
        param_196 = _e236;
        let _e237 = spineLinearPma_u0028_vf3_u003b_f1_u003b((&param_195), (&param_196));
        style[0u] = _e237.x;
        style[1u] = _e237.y;
        style[2u] = _e237.z;
        let _e244 = style;
        let _e245 = paintColor;
        paintColor = (_e245 * _e244);
        let _e247 = darkColor;
        let _e250 = paintColor[3u];
        let _e251 = paintColor;
        let _e256 = color_6;
        let _e258 = paintColor;
        let _e261 = ((_e247.xyz * (vec3(_e250) - _e251.xyz)) + (_e256.xyz * _e258.xyz));
        let _e263 = paintColor[3u];
        let _e265 = color_6[3u];
        color_6 = vec4<f32>(_e261.x, _e261.y, _e261.z, (_e263 * _e265));
    } else {
        let _e271 = paintColor;
        let _e272 = color_6;
        color_6 = (_e272 * _e271);
    }
    let _e274 = alpha_3;
    if (false && (_e274 < 1f)) {
        let _e277 = alpha_3;
        let _e278 = gl_FragCoord_1;
        param_197 = _e278.xy;
        let _e280 = dither_u0028_vf2_u003b((&param_197));
        alpha_3 = clamp((_e277 + (_e280 * 0.003921569f)), 0f, 1f);
    }
    let _e284 = color_6;
    let _e285 = alpha_3;
    return (_e284 * _e285);
}

fn featherColor_u0028_vf4_u003b(slab_2: ptr<function, vec4<f32>>) -> vec4<f32> {
    var mapping_1: vec4<f32>;
    var param_198: f32;
    var color_7: vec4<f32>;
    var param_199: f32;
    var param_200: vec3<f32>;
    var param_201: f32;
    var param_202: vec2<f32>;
    var param_203: f32;

    let _e91 = (*slab_2)[0u];
    param_198 = _e91;
    let _e92 = fetch_u0028_f1_u003b((&param_198));
    mapping_1 = _e92;
    let _e94 = (*slab_2)[0u];
    param_199 = (_e94 + 2f);
    let _e96 = fetch_u0028_f1_u003b((&param_199));
    color_7 = _e96;
    let _e97 = color_7;
    param_200 = _e97.xyz;
    let _e100 = color_7[3u];
    param_201 = _e100;
    let _e101 = spineLinearPma_u0028_vf3_u003b_f1_u003b((&param_200), (&param_201));
    color_7[0u] = _e101.x;
    color_7[1u] = _e101.y;
    color_7[2u] = _e101.z;
    let _e108 = color_7;
    let _e109 = window_u0028_();
    let _e110 = mapping_1;
    let _e113 = mapping_1;
    param_202 = ((_e109 * _e110.xy) + _e113.zw);
    let _e116 = sample0_u0028_s21_u003b_vf2_u003b(u_feather_image, u_feather_sampler, (&param_202));
    let _e119 = (*slab_2)[2u];
    param_203 = _e119;
    let _e120 = clipSample_u0028_f1_u003b((&param_203));
    return (_e108 * (_e116.x * _e120));
}

fn main_1() {
    var dpdx_5: vec2<f32>;
    var dpdy_5: vec2<f32>;
    var slabTexel: f32;
    var slab_3: vec4<f32>;
    var param_204: f32;
    var color_8: vec4<f32>;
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
    var darken: bool;
    var burn: bool;
    var param_213: vec4<f32>;
    var color_9: vec4<f32>;
    var param_214: vec4<f32>;
    var param_215: vec2<f32>;
    var param_216: vec2<f32>;
    var param_217: bool;
    var param_218: bool;
    var param_219: f32;
    var param_220: vec2<f32>;
    var param_221: f32;
    var phi_3014_: bool;

    let _e110 = v_local_1;
    let _e111 = dpdx(_e110);
    dpdx_5 = _e111;
    let _e112 = v_local_1;
    let _e113 = dpdy(_e112);
    dpdy_5 = _e113;
    let _e114 = v_slab_1;
    slabTexel = _e114;
    let _e115 = slabTexel;
    param_204 = _e115;
    let _e116 = fetch_u0028_f1_u003b((&param_204));
    slab_3 = _e116;
    let _e119 = unnamed.u_flags[2u];
    if (_e119 > 0.5f) {
        let _e122 = slab_3[1u];
        if (_e122 < 0f) {
            let _e124 = slab_3;
            param_205 = _e124;
            let _e125 = featherColor_u0028_vf4_u003b((&param_205));
            color_8 = _e125;
        } else {
            let _e126 = slab_3;
            param_206 = _e126;
            let _e127 = dpdx_5;
            param_207 = _e127;
            let _e128 = dpdy_5;
            param_208 = _e128;
            let _e129 = shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b((&param_206), (&param_207), (&param_208), (&param_209), (&param_210), (&param_211));
            let _e130 = param_209;
            covered_1 = _e130;
            let _e131 = param_210;
            gradient_3 = _e131;
            let _e132 = param_211;
            polygonRecord_1 = _e132;
            color_8 = _e129;
        }
        let _e133 = color_8;
        param_212 = _e133;
        let _e134 = coverageOutput_u0028_vf4_u003b((&param_212));
        fragColor = _e134;
        return;
    }
    let _e137 = unnamed.u_flags[1u];
    darken = (abs((_e137 - 2f)) < 0.5f);
    let _e143 = unnamed.u_flags[1u];
    burn = (_e143 > 2.5f);
    let _e146 = slab_3[1u];
    if (_e146 < 0f) {
        let _e148 = slab_3;
        param_213 = _e148;
        let _e149 = featherColor_u0028_vf4_u003b((&param_213));
        fragColor = _e149;
        let _e150 = darken;
        if _e150 {
            let _e152 = fragColor[3u];
            let _e154 = fragColor;
            let _e157 = (_e154.xyz + vec3((1f - _e152)));
            fragColor[0u] = _e157.x;
            fragColor[1u] = _e157.y;
            fragColor[2u] = _e157.z;
        }
        let _e164 = burn;
        if _e164 {
            let _e166 = fragColor[3u];
            let _e167 = fragColor;
            let _e170 = (vec3(_e166) - _e167.xyz);
            fragColor[0u] = _e170.x;
            fragColor[1u] = _e170.y;
            fragColor[2u] = _e170.z;
        }
        return;
    }
    let _e177 = slab_3;
    param_214 = _e177;
    let _e178 = dpdx_5;
    param_215 = _e178;
    let _e179 = dpdy_5;
    param_216 = _e179;
    let _e180 = shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b((&param_214), (&param_215), (&param_216), (&param_217), (&param_218), (&param_219));
    let _e181 = param_217;
    covered_1 = _e181;
    let _e182 = param_218;
    gradient_3 = _e182;
    let _e183 = param_219;
    polygonRecord_1 = _e183;
    color_9 = _e180;
    let _e184 = covered_1;
    if !(_e184) {
        let _e186 = darken;
        let _e188 = vec3(select(0f, 1f, _e186));
        fragColor = vec4<f32>(_e188.x, _e188.y, _e188.z, 0f);
        return;
    }
    let _e193 = gradient_3;
    let _e194 = (true && _e193);
    phi_3014_ = _e194;
    if _e194 {
        let _e196 = color_9[3u];
        phi_3014_ = (_e196 > 0.99607843f);
    }
    let _e199 = phi_3014_;
    if _e199 {
        let _e200 = color_9;
        let _e202 = gl_FragCoord_1;
        param_220 = (_e202.xy + vec2<f32>(0f, 0f));
        let _e205 = dither_u0028_vf2_u003b((&param_220));
        let _e211 = clamp((_e200.xyz + vec3((_e205 * 0.003921569f))), vec3(0f), vec3(1f));
        color_9[0u] = _e211.x;
        color_9[1u] = _e211.y;
        color_9[2u] = _e211.z;
    }
    let _e218 = color_9;
    let _e219 = polygonRecord_1;
    param_221 = _e219;
    let _e220 = clipSample_u0028_f1_u003b((&param_221));
    fragColor = (_e218 * _e220);
    let _e222 = darken;
    if _e222 {
        let _e224 = fragColor[3u];
        let _e226 = fragColor;
        let _e229 = (_e226.xyz + vec3((1f - _e224)));
        fragColor[0u] = _e229.x;
        fragColor[1u] = _e229.y;
        fragColor[2u] = _e229.z;
    }
    let _e236 = burn;
    if _e236 {
        let _e238 = fragColor[3u];
        let _e239 = fragColor;
        let _e242 = (vec3(_e238) - _e239.xyz);
        fragColor[0u] = _e242.x;
        fragColor[1u] = _e242.y;
        fragColor[2u] = _e242.z;
    }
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
