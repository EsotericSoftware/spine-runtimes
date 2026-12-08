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
    let _e72 = (*uv);
    let _e73 = textureSampleLevel(s_image, s_sampler, _e72, 0f);
    return _e73;
}

fn window_u0028_() -> vec2<f32> {
    let _e69 = v_position_1;
    let _e72 = v_position_1[2u];
    let _e76 = unnamed.u_viewport;
    let _e80 = unnamed.u_viewport;
    return (((_e69.xy / vec2(_e72)) * _e76.zw) + _e80.xy);
}

fn fetch_u0028_f1_u003b(texel: ptr<function, f32>) -> vec4<f32> {
    var t: i32;

    let _e71 = (*texel);
    t = i32(_e71);
    let _e73 = t;
    let _e75 = t;
    let _e79 = textureLoad(u_data_image, vec2<i32>((_e73 & 255i), (_e75 >> bitcast<u32>(8i))), 0i);
    return _e79;
}

fn clipSample_u0028_f1_u003b(record: ptr<function, f32>) -> f32 {
    var mapping: vec4<f32>;
    var param: f32;
    var param_1: vec2<f32>;
    var param_2: vec2<f32>;

    let _e74 = (*record);
    if (_e74 >= 0f) {
        let _e76 = (*record);
        param = _e76;
        let _e77 = fetch_u0028_f1_u003b((&param));
        mapping = _e77;
        let _e78 = window_u0028_();
        let _e79 = mapping;
        let _e82 = mapping;
        param_1 = ((_e78 * _e79.xy) + _e82.zw);
        let _e85 = sample0_u0028_s21_u003b_vf2_u003b(u_clip_image, u_clip_sampler, (&param_1));
        return _e85.x;
    }
    let _e89 = unnamed.u_flags[3u];
    if (_e89 != 0f) {
        let _e91 = window_u0028_();
        let _e93 = unnamed.u_clipMap;
        let _e97 = unnamed.u_clipMap;
        param_2 = ((_e91 * _e93.xy) + _e97.zw);
        let _e100 = sample0_u0028_s21_u003b_vf2_u003b(u_clip_image, u_clip_sampler, (&param_2));
        return _e100.x;
    }
    return 1f;
}

fn dither_u0028_vf2_u003b(p: ptr<function, vec2<f32>>) -> f32 {
    let _e70 = (*p);
    return (fract((52.982918f * fract(dot(_e70, vec2<f32>(0.06711056f, 0.00583715f))))) - 0.5f);
}

fn spinePreblend_u0028_vf4_u003b_f1_u003b(color: ptr<function, vec4<f32>>, preblend: ptr<function, f32>) -> vec4<f32> {
    let _e71 = (*preblend);
    if (_e71 == 4f) {
        let _e74 = (*color)[3u];
        let _e77 = (*color);
        let _e80 = (_e77.xyz + vec3(((1f - _e74) * 0.5f)));
        (*color)[0u] = _e80.x;
        (*color)[1u] = _e80.y;
        (*color)[2u] = _e80.z;
    } else {
        let _e87 = (*preblend);
        if (_e87 == 3f) {
            let _e90 = (*color)[3u];
            let _e91 = (*color);
            let _e94 = (vec3(_e90) - _e91.xyz);
            (*color)[0u] = _e94.x;
            (*color)[1u] = _e94.y;
            (*color)[2u] = _e94.z;
        } else {
            let _e101 = (*preblend);
            if (_e101 == 2f) {
                let _e104 = (*color)[3u];
                let _e106 = (*color);
                let _e109 = (_e106.xyz + vec3((1f - _e104)));
                (*color)[0u] = _e109.x;
                (*color)[1u] = _e109.y;
                (*color)[2u] = _e109.z;
            }
        }
    }
    let _e116 = (*color);
    return _e116;
}

fn preblendOutput_u0028_vf4_u003b(color_1: ptr<function, vec4<f32>>) -> vec4<f32> {
    var param_3: vec4<f32>;
    var param_4: f32;

    let _e72 = (*color_1);
    param_3 = _e72;
    let _e75 = unnamed.u_flags[1u];
    param_4 = _e75;
    let _e76 = spinePreblend_u0028_vf4_u003b_f1_u003b((&param_3), (&param_4));
    return _e76;
}

fn clipRemap_u0028_f1_u003b_f1_u003b(c: ptr<function, f32>, perPixel: ptr<function, f32>) -> f32 {
    let _e71 = (*c);
    let _e74 = unnamed.u_clipMap[0u];
    let _e78 = unnamed.u_clipMap[1u];
    let _e79 = (*perPixel);
    let _e80 = (*c);
    let _e81 = (*c);
    return clamp((((_e71 - _e74) / max(_e78, min(_e79, (2f * min(_e80, (1f - _e81)))))) + 0.5f), 0f, 1f);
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
    var param_5: f32;
    var param_6: f32;
    var full: f32;
    var param_7: f32;
    var param_8: f32;
    var background: f32;
    var range: f32;
    var param_9: f32;
    var param_10: f32;
    var a: f32;
    var local_1: f32;

    let _e92 = unnamed.u_clipMap[3u];
    inverse = ((_e92 - (floor((_e92 / 2f)) * 2f)) == 1f);
    let _e98 = inverse;
    none = select(0f, 1f, _e98);
    let _e100 = inverse;
    if _e100 {
        let _e101 = (*alpha);
        let _e102 = (*value);
        local = (_e101 - _e102);
    } else {
        let _e104 = (*value);
        local = _e104;
    }
    let _e105 = local;
    let _e106 = (*alpha);
    let _e108 = none;
    let _e109 = none;
    c_1 = (vec2(_e105) + (vec2<f32>(_e108, (1f - _e109)) * (1f - _e106)));
    let _e115 = c_1;
    let _e116 = dpdx(_e115);
    dx = _e116;
    let _e117 = c_1;
    let _e118 = dpdy(_e117);
    dy = _e118;
    let _e119 = dx;
    let _e120 = dx;
    let _e122 = dy;
    let _e123 = dy;
    perPixel_1 = sqrt(((_e119 * _e120) + (_e122 * _e123)));
    let _e128 = c_1[0u];
    param_5 = _e128;
    let _e130 = perPixel_1[0u];
    param_6 = _e130;
    let _e131 = clipRemap_u0028_f1_u003b_f1_u003b((&param_5), (&param_6));
    over = _e131;
    let _e133 = c_1[1u];
    param_7 = _e133;
    let _e135 = perPixel_1[1u];
    param_8 = _e135;
    let _e136 = clipRemap_u0028_f1_u003b_f1_u003b((&param_7), (&param_8));
    full = _e136;
    let _e139 = unnamed.u_clipMap[2u];
    background = _e139;
    let _e140 = none;
    param_9 = (1f - _e140);
    param_10 = 0f;
    let _e142 = clipRemap_u0028_f1_u003b_f1_u003b((&param_9), (&param_10));
    let _e143 = background;
    range = (_e142 - _e143);
    let _e145 = range;
    if (_e145 != 0f) {
        let _e147 = full;
        let _e148 = over;
        let _e150 = range;
        local_1 = min((1f - ((_e147 - _e148) / _e150)), 1f);
    } else {
        local_1 = 0f;
    }
    let _e154 = local_1;
    a = _e154;
    let _e155 = over;
    let _e156 = a;
    let _e158 = background;
    let _e161 = vec3((_e155 - ((1f - _e156) * _e158)));
    let _e162 = a;
    return vec4<f32>(_e161.x, _e161.y, _e161.z, _e162);
}

fn clipLuminance_u0028_vf4_u003b(color_2: ptr<function, vec4<f32>>) -> f32 {
    let _e70 = (*color_2);
    return dot(_e70.xyz, vec3<f32>(0.2125f, 0.7154f, 0.0721f));
}

fn coverageOutput_u0028_vf4_u003b(color_3: ptr<function, vec4<f32>>) -> vec4<f32> {
    var value_1: f32;
    var param_11: vec4<f32>;
    var param_12: f32;
    var param_13: f32;
    var local_2: f32;

    let _e76 = (*color_3)[3u];
    value_1 = _e76;
    let _e79 = unnamed.u_flags[2u];
    if (_e79 >= 2f) {
        let _e81 = (*color_3);
        param_11 = _e81;
        let _e82 = clipLuminance_u0028_vf4_u003b((&param_11));
        value_1 = _e82;
    }
    let _e85 = unnamed.u_clipMap[1u];
    if (_e85 > 0f) {
        let _e87 = value_1;
        param_12 = _e87;
        let _e89 = (*color_3)[3u];
        param_13 = _e89;
        let _e90 = remapSource_u0028_f1_u003b_f1_u003b((&param_12), (&param_13));
        return _e90;
    }
    let _e93 = unnamed.u_flags[2u];
    if (_e93 == 1f) {
        let _e96 = (*color_3)[3u];
        return vec4(_e96);
    }
    let _e100 = unnamed.u_flags[2u];
    if (_e100 == 3f) {
        let _e103 = (*color_3)[3u];
        let _e104 = value_1;
        local_2 = (_e103 - _e104);
    } else {
        let _e106 = value_1;
        local_2 = _e106;
    }
    let _e107 = local_2;
    let _e108 = vec3(_e107);
    let _e110 = (*color_3)[3u];
    return vec4<f32>(_e108.x, _e108.y, _e108.z, _e110);
}

fn tileNone_u0028_f1_u003b_f1_u003b(t_1: ptr<function, f32>, fw: ptr<function, f32>) -> f32 {
    var h: f32;
    var cover: f32;
    var local_3: f32;

    let _e74 = (*fw);
    if (_e74 <= 0f) {
        return 0f;
    }
    let _e76 = (*fw);
    h = (_e76 * 0.5f);
    let _e78 = (*t_1);
    let _e79 = h;
    let _e82 = (*t_1);
    let _e83 = h;
    let _e87 = (*fw);
    cover = clamp(((min((_e78 + _e79), 1f) - max((_e82 - _e83), 0f)) / _e87), 0f, 1f);
    if true {
        let _e90 = cover;
        local_3 = _e90;
    } else {
        let _e91 = cover;
        local_3 = step(0.5f, _e91);
    }
    let _e93 = local_3;
    return _e93;
}

fn paintSample_u0028_vf2_u003b_vf2_u003b_vf2_u003b(uv_1: ptr<function, vec2<f32>>, uvdx: ptr<function, vec2<f32>>, uvdy: ptr<function, vec2<f32>>) -> vec4<f32> {
    let _e72 = (*uv_1);
    let _e73 = (*uvdx);
    let _e74 = (*uvdy);
    let _e75 = textureSampleGrad(u_paint_image, u_paint_sampler, _e72, _e73, _e74);
    return _e75;
}

fn tile_u0028_f1_u003b_f1_u003b(t_2: ptr<function, f32>, mode: ptr<function, f32>) -> f32 {
    let _e71 = (*mode);
    if (_e71 == 2f) {
        let _e73 = (*t_2);
        let _e74 = (*t_2);
        return abs((_e73 - (2f * floor(((_e74 * 0.5f) + 0.5f)))));
    }
    let _e81 = (*mode);
    if (_e81 == 1f) {
        let _e83 = (*t_2);
        return fract(_e83);
    }
    let _e85 = (*t_2);
    return clamp(_e85, 0f, 1f);
}

fn sampled_u0028_f1_u003b_vf4_u003b_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b(record_1: ptr<function, f32>, r0_: ptr<function, vec4<f32>>, r1_: ptr<function, vec4<f32>>, p_1: ptr<function, vec2<f32>>, dpdx_: ptr<function, vec2<f32>>, dpdy_: ptr<function, vec2<f32>>) -> vec4<f32> {
    var r2_: vec4<f32>;
    var param_14: f32;
    var type_23: f32;
    var at: vec2<f32>;
    var local_4: vec2<f32>;
    var tileY: f32;
    var tileX: f32;
    var st: vec2<f32>;
    var uv_2: vec2<f32>;
    var param_15: f32;
    var param_16: f32;
    var param_17: f32;
    var param_18: f32;
    var param_19: vec2<f32>;
    var stdx: vec2<f32>;
    var stdy: vec2<f32>;
    var color_4: vec4<f32>;
    var param_20: vec2<f32>;
    var param_21: vec2<f32>;
    var param_22: vec2<f32>;
    var param_23: f32;
    var param_24: f32;
    var param_25: f32;
    var param_26: f32;

    let _e99 = (*record_1);
    param_14 = (_e99 + 2f);
    let _e101 = fetch_u0028_f1_u003b((&param_14));
    r2_ = _e101;
    let _e103 = (*r1_)[1u];
    type_23 = _e103;
    let _e104 = type_23;
    if (_e104 == 6f) {
        let _e106 = window_u0028_();
        local_4 = _e106;
    } else {
        let _e107 = (*p_1);
        local_4 = _e107;
    }
    let _e108 = local_4;
    at = _e108;
    let _e110 = (*r1_)[0u];
    tileY = floor((_e110 * 0.25f));
    let _e114 = (*r1_)[0u];
    let _e115 = tileY;
    tileX = (_e114 - (_e115 * 4f));
    let _e118 = (*r0_);
    let _e120 = at;
    let _e123 = r2_[2u];
    let _e125 = (*r0_);
    let _e127 = at;
    let _e130 = r2_[3u];
    st = vec2<f32>((dot(_e118.xy, _e120) + _e123), (dot(_e125.zw, _e127) + _e130));
    let _e133 = (*r1_);
    let _e136 = st[0u];
    param_15 = _e136;
    let _e137 = tileX;
    param_16 = _e137;
    let _e138 = tile_u0028_f1_u003b_f1_u003b((&param_15), (&param_16));
    let _e140 = st[1u];
    param_17 = _e140;
    let _e141 = tileY;
    param_18 = _e141;
    let _e142 = tile_u0028_f1_u003b_f1_u003b((&param_17), (&param_18));
    let _e144 = r2_;
    uv_2 = (_e133.zw + (vec2<f32>(_e138, _e142) * _e144.xy));
    let _e148 = type_23;
    let _e150 = type_23;
    if ((_e148 == 5f) || (_e150 == 6f)) {
        let _e153 = uv_2;
        param_19 = _e153;
        let _e154 = sample0_u0028_s21_u003b_vf2_u003b(u_feather_image, u_feather_sampler, (&param_19));
        return vec4(_e154.x);
    }
    let _e157 = (*r0_);
    let _e159 = (*dpdx_);
    let _e161 = (*r0_);
    let _e163 = (*dpdx_);
    stdx = vec2<f32>(dot(_e157.xy, _e159), dot(_e161.zw, _e163));
    let _e166 = (*r0_);
    let _e168 = (*dpdy_);
    let _e170 = (*r0_);
    let _e172 = (*dpdy_);
    stdy = vec2<f32>(dot(_e166.xy, _e168), dot(_e170.zw, _e172));
    let _e175 = stdx;
    let _e176 = r2_;
    let _e179 = stdy;
    let _e180 = r2_;
    let _e183 = uv_2;
    param_20 = _e183;
    param_21 = (_e175 * _e176.xy);
    param_22 = (_e179 * _e180.xy);
    let _e184 = paintSample_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_20), (&param_21), (&param_22));
    color_4 = _e184;
    let _e187 = unnamed.u_flags[0u];
    if (_e187 == 2f) {
        let _e190 = color_4[3u];
        let _e191 = color_4;
        let _e193 = (_e191.xyz * _e190);
        color_4[0u] = _e193.x;
        color_4[1u] = _e193.y;
        color_4[2u] = _e193.z;
    }
    let _e200 = tileX;
    if (_e200 == 3f) {
        let _e203 = stdx[0u];
        let _e206 = stdy[0u];
        let _e210 = st[0u];
        param_23 = _e210;
        param_24 = (abs(_e203) + abs(_e206));
        let _e211 = tileNone_u0028_f1_u003b_f1_u003b((&param_23), (&param_24));
        let _e212 = color_4;
        color_4 = (_e212 * _e211);
    }
    let _e214 = tileY;
    if (_e214 == 3f) {
        let _e217 = stdx[1u];
        let _e220 = stdy[1u];
        let _e224 = st[1u];
        param_25 = _e224;
        param_26 = (abs(_e217) + abs(_e220));
        let _e225 = tileNone_u0028_f1_u003b_f1_u003b((&param_25), (&param_26));
        let _e226 = color_4;
        color_4 = (_e226 * _e225);
    }
    let _e228 = color_4;
    return _e228;
}

fn ramp_u0028_f1_u003b_f1_u003b_f1_u003b(t_3: ptr<function, f32>, colors: ptr<function, f32>, transitions: ptr<function, f32>) -> vec4<f32> {
    var color_5: vec4<f32>;
    var param_27: f32;
    var n: i32;
    var stop: f32;
    var i: i32;
    var s: vec4<f32>;
    var param_28: f32;
    var param_29: f32;

    let _e80 = (*colors);
    param_27 = _e80;
    let _e81 = fetch_u0028_f1_u003b((&param_27));
    color_5 = _e81;
    let _e82 = (*transitions);
    n = i32(_e82);
    let _e84 = (*colors);
    stop = (_e84 + 1f);
    i = 0i;
    loop {
        let _e86 = i;
        if (_e86 < 15i) {
            let _e88 = i;
            let _e89 = n;
            if (_e88 >= _e89) {
                break;
            }
            let _e91 = stop;
            param_28 = _e91;
            let _e92 = fetch_u0028_f1_u003b((&param_28));
            s = _e92;
            let _e93 = (*t_3);
            let _e95 = s[0u];
            if (_e93 <= _e95) {
                break;
            }
            let _e97 = stop;
            param_29 = (_e97 + 1f);
            let _e99 = fetch_u0028_f1_u003b((&param_29));
            let _e100 = (*t_3);
            let _e102 = s[0u];
            let _e105 = s[1u];
            let _e109 = color_5;
            color_5 = (_e109 + (_e99 * min(((_e100 - _e102) * _e105), 1f)));
            let _e111 = stop;
            stop = (_e111 + 2f);
            continue;
        } else {
            break;
        }
        continuing {
            let _e113 = i;
            i = (_e113 + 1i);
        }
    }
    let _e115 = color_5;
    return _e115;
}

fn atan2Turns_u0028_f1_u003b_f1_u003b(y: ptr<function, f32>, x: ptr<function, f32>) -> f32 {
    var ax: f32;
    var ay: f32;
    var z: f32;
    var a_1: f32;
    var local_5: f32;

    let _e76 = (*x);
    ax = abs(_e76);
    let _e78 = (*y);
    ay = abs(_e78);
    let _e80 = ax;
    let _e81 = ay;
    let _e83 = ax;
    let _e84 = ay;
    z = (min(_e80, _e81) / max(max(_e83, _e84), 0.00000000000000000001f));
    let _e88 = z;
    let _e91 = z;
    a_1 = ((0.16846226f - (0.04346225f * _e88)) * _e91);
    let _e93 = ay;
    let _e94 = ax;
    if (_e93 > _e94) {
        let _e96 = a_1;
        a_1 = (0.25f - _e96);
    }
    let _e98 = (*x);
    if (_e98 < 0f) {
        let _e100 = a_1;
        a_1 = (0.5f - _e100);
    }
    let _e102 = (*y);
    if (_e102 < 0f) {
        let _e104 = a_1;
        local_5 = -(_e104);
    } else {
        let _e106 = a_1;
        local_5 = _e106;
    }
    let _e107 = local_5;
    return _e107;
}

fn det_u0028_vf2_u003b_vf2_u003b(a_2: ptr<function, vec2<f32>>, b: ptr<function, vec2<f32>>) -> f32 {
    let _e72 = (*a_2)[0u];
    let _e74 = (*b)[1u];
    let _e77 = (*b)[0u];
    let _e79 = (*a_2)[1u];
    return ((_e72 * _e74) - (_e77 * _e79));
}

fn tileNoneRadial_u0028_f1_u003b_f1_u003b_f1_u003b(t_4: ptr<function, f32>, fw_1: ptr<function, f32>, offset: ptr<function, f32>) -> f32 {
    var lo: f32;
    var hi: f32;
    var hole: f32;
    var cover_1: f32;
    var local_6: f32;

    let _e77 = (*fw_1);
    if (_e77 <= 0f) {
        return 0f;
    }
    let _e79 = (*t_4);
    let _e80 = (*fw_1);
    lo = (_e79 - (_e80 * 0.5f));
    let _e83 = (*t_4);
    let _e84 = (*fw_1);
    hi = (_e83 + (_e84 * 0.5f));
    let _e87 = (*offset);
    hole = (-2f * _e87);
    let _e89 = hi;
    let _e91 = lo;
    let _e92 = hole;
    let _e97 = hi;
    let _e99 = lo;
    let _e100 = hole;
    let _e105 = (*fw_1);
    cover_1 = clamp(((max((min(_e89, 1f) - max(_e91, (_e92 - 1f))), 0f) - max((min(_e97, 0f) - max(_e99, _e100)), 0f)) / _e105), 0f, 1f);
    if true {
        let _e108 = cover_1;
        local_6 = _e108;
    } else {
        let _e109 = cover_1;
        local_6 = step(0.5f, _e109);
    }
    let _e111 = local_6;
    return _e111;
}

fn paint_u0028_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_b1_u003b(record_2: ptr<function, f32>, p_2: ptr<function, vec2<f32>>, dpdx_1: ptr<function, vec2<f32>>, dpdy_1: ptr<function, vec2<f32>>, gradient: ptr<function, bool>) -> vec4<f32> {
    var r0_1: vec4<f32>;
    var param_30: f32;
    var r1_1: vec4<f32>;
    var param_31: f32;
    var color_6: vec4<f32>;
    var type_24: f32;
    var colors_1: f32;
    var cover_2: f32;
    var none_1: bool;
    var t_5: f32;
    var param_32: f32;
    var param_33: f32;
    var d: vec2<f32>;
    var d2_: f32;
    var dt: vec2<f32>;
    var local_7: vec2<f32>;
    var param_34: f32;
    var param_35: f32;
    var param_36: f32;
    var d_1: vec2<f32>;
    var param_37: vec2<f32>;
    var param_38: vec2<f32>;
    var param_39: f32;
    var param_40: f32;
    var focal: vec4<f32>;
    var param_41: f32;
    var d_2: vec2<f32>;
    var de: f32;
    var root: f32;
    var dt_1: vec2<f32>;
    var param_42: f32;
    var param_43: f32;
    var param_44: f32;
    var param_45: f32;
    var param_46: f32;
    var param_47: f32;
    var param_48: f32;
    var param_49: f32;
    var param_50: f32;
    var param_51: f32;
    var param_52: f32;
    var param_53: vec4<f32>;
    var param_54: vec4<f32>;
    var param_55: vec2<f32>;
    var param_56: vec2<f32>;
    var param_57: vec2<f32>;

    let _e120 = (*record_2);
    param_30 = _e120;
    let _e121 = fetch_u0028_f1_u003b((&param_30));
    r0_1 = _e121;
    let _e122 = (*record_2);
    param_31 = (_e122 + 1f);
    let _e124 = fetch_u0028_f1_u003b((&param_31));
    r1_1 = _e124;
    color_6 = vec4<f32>(1f, 1f, 1f, 1f);
    let _e126 = r1_1[1u];
    type_24 = _e126;
    let _e127 = type_24;
    if (_e127 < 4f) {
        (*gradient) = true;
        let _e129 = (*record_2);
        colors_1 = (_e129 + 2f);
        cover_2 = 1f;
        let _e132 = r1_1[2u];
        none_1 = (_e132 == 3f);
        let _e134 = type_24;
        if (_e134 == 0f) {
            let _e136 = (*p_2);
            let _e137 = r0_1;
            let _e140 = r0_1;
            t_5 = dot((_e136 - _e137.xy), _e140.zw);
            let _e143 = none_1;
            if _e143 {
                let _e144 = r0_1;
                let _e146 = (*dpdx_1);
                let _e149 = r0_1;
                let _e151 = (*dpdy_1);
                let _e155 = t_5;
                param_32 = _e155;
                param_33 = (abs(dot(_e144.zw, _e146)) + abs(dot(_e149.zw, _e151)));
                let _e156 = tileNone_u0028_f1_u003b_f1_u003b((&param_32), (&param_33));
                cover_2 = _e156;
            }
        } else {
            let _e157 = type_24;
            if (_e157 == 1f) {
                let _e159 = (*p_2);
                let _e160 = r0_1;
                d = (_e159 - _e160.xy);
                let _e163 = d;
                let _e166 = r0_1[2u];
                let _e169 = r0_1[3u];
                t_5 = ((length(_e163) * _e166) - _e169);
                let _e171 = none_1;
                if _e171 {
                    let _e172 = d;
                    let _e173 = d;
                    d2_ = dot(_e172, _e173);
                    let _e175 = d2_;
                    if (_e175 > 0f) {
                        let _e177 = d;
                        let _e179 = r0_1[2u];
                        let _e180 = d2_;
                        local_7 = (_e177 * (_e179 * inverseSqrt(_e180)));
                    } else {
                        let _e185 = r0_1[2u];
                        local_7 = vec2<f32>(_e185, 0f);
                    }
                    let _e187 = local_7;
                    dt = _e187;
                    let _e188 = dt;
                    let _e189 = (*dpdx_1);
                    let _e192 = dt;
                    let _e193 = (*dpdy_1);
                    let _e197 = t_5;
                    param_34 = _e197;
                    param_35 = (abs(dot(_e188, _e189)) + abs(dot(_e192, _e193)));
                    let _e199 = r0_1[3u];
                    param_36 = _e199;
                    let _e200 = tileNoneRadial_u0028_f1_u003b_f1_u003b_f1_u003b((&param_34), (&param_35), (&param_36));
                    cover_2 = _e200;
                }
            } else {
                let _e201 = type_24;
                if (_e201 == 3f) {
                    let _e203 = (*p_2);
                    let _e204 = r0_1;
                    d_1 = (_e203 - _e204.xy);
                    let _e207 = r0_1;
                    param_37 = _e207.zw;
                    let _e209 = d_1;
                    param_38 = _e209;
                    let _e210 = det_u0028_vf2_u003b_vf2_u003b((&param_37), (&param_38));
                    let _e211 = r0_1;
                    let _e213 = d_1;
                    param_39 = _e210;
                    param_40 = dot(_e211.zw, _e213);
                    let _e215 = atan2Turns_u0028_f1_u003b_f1_u003b((&param_39), (&param_40));
                    t_5 = fract(_e215);
                } else {
                    let _e217 = colors_1;
                    param_41 = _e217;
                    let _e218 = fetch_u0028_f1_u003b((&param_41));
                    focal = _e218;
                    let _e219 = colors_1;
                    colors_1 = (_e219 + 1f);
                    let _e221 = (*p_2);
                    let _e222 = r0_1;
                    let _e226 = r0_1[2u];
                    d_2 = ((_e221 - _e222.xy) * _e226);
                    let _e228 = d_2;
                    let _e229 = focal;
                    de = dot(_e228, _e229.xy);
                    let _e232 = de;
                    let _e233 = de;
                    let _e235 = d_2;
                    let _e236 = d_2;
                    let _e239 = focal[3u];
                    root = sqrt(((_e232 * _e233) + (dot(_e235, _e236) * _e239)));
                    let _e243 = root;
                    let _e244 = de;
                    let _e247 = focal[2u];
                    let _e250 = r0_1[3u];
                    t_5 = (((_e243 - _e244) * _e247) - _e250);
                    let _e252 = none_1;
                    if _e252 {
                        let _e253 = de;
                        let _e254 = focal;
                        let _e258 = focal[3u];
                        let _e259 = d_2;
                        let _e262 = root;
                        let _e266 = focal;
                        let _e270 = focal[2u];
                        let _e272 = r0_1[2u];
                        dt_1 = (((((_e254.xy * _e253) + (_e259 * _e258)) / vec2(max(_e262, 0.00000000000000000001f))) - _e266.xy) * (_e270 * _e272));
                        let _e275 = dt_1;
                        let _e276 = (*dpdx_1);
                        let _e279 = dt_1;
                        let _e280 = (*dpdy_1);
                        let _e284 = t_5;
                        param_42 = _e284;
                        param_43 = (abs(dot(_e275, _e276)) + abs(dot(_e279, _e280)));
                        let _e286 = r0_1[3u];
                        param_44 = _e286;
                        let _e287 = tileNoneRadial_u0028_f1_u003b_f1_u003b_f1_u003b((&param_42), (&param_43), (&param_44));
                        cover_2 = _e287;
                    }
                }
            }
        }
        let _e288 = t_5;
        param_45 = _e288;
        let _e290 = r1_1[2u];
        param_46 = _e290;
        let _e291 = tile_u0028_f1_u003b_f1_u003b((&param_45), (&param_46));
        param_47 = _e291;
        let _e292 = colors_1;
        param_48 = _e292;
        let _e294 = r1_1[0u];
        param_49 = _e294;
        let _e295 = ramp_u0028_f1_u003b_f1_u003b_f1_u003b((&param_47), (&param_48), (&param_49));
        let _e296 = cover_2;
        color_6 = (_e295 * _e296);
        let _e299 = r1_1[3u];
        if (_e299 == 0f) {
            let _e301 = color_6;
            return _e301;
        }
        let _e303 = r1_1[3u];
        let _e304 = (*record_2);
        (*record_2) = (_e304 + _e303);
        let _e306 = (*record_2);
        param_50 = _e306;
        let _e307 = fetch_u0028_f1_u003b((&param_50));
        r0_1 = _e307;
        let _e308 = (*record_2);
        param_51 = (_e308 + 1f);
        let _e310 = fetch_u0028_f1_u003b((&param_51));
        r1_1 = _e310;
    }
    let _e311 = color_6;
    let _e312 = (*record_2);
    param_52 = _e312;
    let _e313 = r0_1;
    param_53 = _e313;
    let _e314 = r1_1;
    param_54 = _e314;
    let _e315 = (*p_2);
    param_55 = _e315;
    let _e316 = (*dpdx_1);
    param_56 = _e316;
    let _e317 = (*dpdy_1);
    param_57 = _e317;
    let _e318 = sampled_u0028_f1_u003b_vf4_u003b_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b((&param_52), (&param_53), (&param_54), (&param_55), (&param_56), (&param_57));
    return (_e311 * _e318);
}

fn crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b(winding: ptr<function, f32>, crossWeight: ptr<function, f32>, dist2_: ptr<function, f32>, near: ptr<function, vec2<f32>>, dpdx_2: ptr<function, vec2<f32>>, dpdy_2: ptr<function, vec2<f32>>, aaScale: ptr<function, f32>) -> f32 {
    var cover_3: f32;
    var invDist: f32;
    var dist: f32;
    var aa: f32;
    var local_8: f32;

    let _e81 = (*winding);
    cover_3 = abs(_e81);
    let _e83 = cover_3;
    if (_e83 >= 1f) {
        return 1f;
    }
    if false {
        let _e85 = cover_3;
        return _e85;
    }
    let _e86 = (*dist2_);
    invDist = inverseSqrt(max(_e86, 0.000000000000000000000000000001f));
    let _e89 = (*dist2_);
    let _e90 = invDist;
    dist = (_e89 * _e90);
    let _e92 = (*near);
    let _e93 = (*dpdx_2);
    let _e96 = (*near);
    let _e97 = (*dpdy_2);
    let _e101 = invDist;
    let _e103 = (*aaScale);
    aa = max((((abs(dot(_e92, _e93)) + abs(dot(_e96, _e97))) * _e101) * _e103), 0.00000000000000000001f);
    let _e106 = cover_3;
    if (_e106 > 0.5f) {
        let _e108 = dist;
        local_8 = -(_e108);
    } else {
        let _e110 = dist;
        local_8 = _e110;
    }
    let _e111 = local_8;
    let _e112 = aa;
    let _e116 = cover_3;
    let _e117 = (*crossWeight);
    return mix(clamp((0.5f - (_e111 / _e112)), 0f, 1f), _e116, _e117);
}

fn rootsX_u0028_vf2_u003b_vf2_u003b_vf2_u003b(p1_: ptr<function, vec2<f32>>, p2_: ptr<function, vec2<f32>>, p3_: ptr<function, vec2<f32>>) -> vec2<f32> {
    var a_3: vec2<f32>;
    var b_1: vec2<f32>;
    var t_6: vec2<f32>;
    var discriminant: f32;
    var root_1: f32;
    var q: f32;
    var local_9: f32;
    var local_10: vec2<f32>;

    let _e80 = (*p1_);
    let _e81 = (*p2_);
    let _e84 = (*p3_);
    a_3 = ((_e80 - (_e81 * 2f)) + _e84);
    let _e86 = (*p1_);
    let _e87 = (*p2_);
    b_1 = (_e86 - _e87);
    let _e90 = a_3[1u];
    let _e93 = b_1[1u];
    let _e96 = b_1[1u];
    let _e98 = a_3[1u];
    if (abs(_e90) < (0.004f * (abs(_e93) + abs((_e96 - _e98))))) {
        let _e105 = (*p1_)[1u];
        let _e108 = (*p3_)[1u];
        if ((_e105 < 0f) == (_e108 < 0f)) {
            return vec2<f32>(-1000000000f, -1000000000f);
        }
        let _e112 = (*p1_)[1u];
        let _e114 = (*p1_)[1u];
        let _e116 = (*p3_)[1u];
        t_6 = vec2((_e112 / (_e114 - _e116)));
    } else {
        let _e121 = b_1[1u];
        let _e123 = b_1[1u];
        let _e126 = a_3[1u];
        let _e128 = (*p1_)[1u];
        discriminant = ((_e121 * _e123) - (_e126 * _e128));
        let _e131 = discriminant;
        if (_e131 <= 0f) {
            let _e134 = b_1[1u];
            let _e136 = a_3[1u];
            t_6 = vec2((_e134 / _e136));
        } else {
            let _e139 = discriminant;
            root_1 = sqrt(_e139);
            let _e142 = b_1[1u];
            let _e144 = b_1[1u];
            if (_e144 < 0f) {
                let _e146 = root_1;
                local_9 = -(_e146);
            } else {
                let _e148 = root_1;
                local_9 = _e148;
            }
            let _e149 = local_9;
            q = (_e142 + _e149);
            let _e152 = b_1[1u];
            if (_e152 < 0f) {
                let _e154 = q;
                let _e156 = a_3[1u];
                let _e159 = (*p1_)[1u];
                let _e160 = q;
                local_10 = vec2<f32>((_e154 / _e156), (_e159 / _e160));
            } else {
                let _e164 = (*p1_)[1u];
                let _e165 = q;
                let _e167 = q;
                let _e169 = a_3[1u];
                local_10 = vec2<f32>((_e164 / _e165), (_e167 / _e169));
            }
            let _e172 = local_10;
            t_6 = _e172;
        }
    }
    let _e174 = a_3[0u];
    let _e175 = t_6;
    let _e178 = b_1[0u];
    let _e182 = t_6;
    let _e185 = (*p1_)[0u];
    return ((((_e175 * _e174) - vec2((_e178 * 2f))) * _e182) + vec2(_e185));
}

fn rootCode_u0028_f1_u003b_f1_u003b_f1_u003b(y1_: ptr<function, f32>, y2_: ptr<function, f32>, y3_: ptr<function, f32>) -> vec2<f32> {
    var code: i32;

    let _e73 = (*y1_);
    let _e76 = (*y2_);
    let _e80 = (*y3_);
    code = (11892i >> bitcast<u32>(((select(0i, 1i, (_e73 < 0f)) | select(0i, 2i, (_e76 < 0f))) | select(0i, 4i, (_e80 < 0f)))));
    let _e86 = code;
    let _e90 = code;
    return vec2<f32>(select(0f, 1f, ((_e86 & 1i) != 0i)), select(0f, 1f, ((_e90 & 256i) != 0i)));
}

fn crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b(a_4: ptr<function, vec2<f32>>, b_2: ptr<function, vec2<f32>>, c_2: ptr<function, vec2<f32>>, invAaX: ptr<function, f32>, winding_1: ptr<function, f32>, crossWeight_1: ptr<function, f32>) {
    var code_1: vec2<f32>;
    var param_58: f32;
    var param_59: f32;
    var param_60: f32;
    var x_1: vec2<f32>;
    var param_61: vec2<f32>;
    var param_62: vec2<f32>;
    var param_63: vec2<f32>;

    let _e84 = (*a_4)[1u];
    param_58 = _e84;
    let _e86 = (*b_2)[1u];
    param_59 = _e86;
    let _e88 = (*c_2)[1u];
    param_60 = _e88;
    let _e89 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_58), (&param_59), (&param_60));
    code_1 = _e89;
    let _e91 = code_1[0u];
    let _e93 = code_1[1u];
    if ((_e91 + _e93) == 0f) {
        return;
    }
    let _e96 = (*a_4);
    param_61 = _e96;
    let _e97 = (*b_2);
    param_62 = _e97;
    let _e98 = (*c_2);
    param_63 = _e98;
    let _e99 = rootsX_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_61), (&param_62), (&param_63));
    let _e100 = (*invAaX);
    x_1 = (_e99 * _e100);
    let _e103 = code_1[0u];
    if (_e103 > 0f) {
        let _e106 = x_1[0u];
        let _e109 = (*winding_1);
        (*winding_1) = (_e109 + clamp((_e106 + 0.5f), 0f, 1f));
        if true {
            let _e111 = (*crossWeight_1);
            let _e113 = x_1[0u];
            (*crossWeight_1) = max(_e111, clamp((1f - (abs(_e113) * 2f)), 0f, 1f));
        }
    }
    let _e120 = code_1[1u];
    if (_e120 > 0f) {
        let _e123 = x_1[1u];
        let _e126 = (*winding_1);
        (*winding_1) = (_e126 - clamp((_e123 + 0.5f), 0f, 1f));
        if true {
            let _e128 = (*crossWeight_1);
            let _e130 = x_1[1u];
            (*crossWeight_1) = max(_e128, clamp((1f - (abs(_e130) * 2f)), 0f, 1f));
        }
    }
    return;
}

fn nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b(b0_: ptr<function, vec2<f32>>, b1_: ptr<function, vec2<f32>>, b2_: ptr<function, vec2<f32>>, dist2_1: ptr<function, f32>, near_1: ptr<function, vec2<f32>>) {
    var leg: vec2<f32>;
    var chord: vec2<f32>;
    var chord2_: f32;
    var a_5: f32;
    var param_64: vec2<f32>;
    var param_65: vec2<f32>;
    var b_3: f32;
    var param_66: vec2<f32>;
    var param_67: vec2<f32>;
    var d_3: f32;
    var param_68: vec2<f32>;
    var param_69: vec2<f32>;
    var s_1: f32;
    var invChord2_: f32;
    var local_11: f32;
    var u: f32;
    var lambda: f32;
    var t_7: f32;
    var gradient_1: vec2<f32>;
    var gradient2_: f32;
    var b0p: vec2<f32>;
    var param_70: vec2<f32>;
    var param_71: vec2<f32>;
    var param_72: vec2<f32>;
    var param_73: vec2<f32>;
    var v: vec2<f32>;
    var d2_1: f32;

    let _e101 = (*b1_);
    let _e102 = (*b0_);
    leg = (_e101 - _e102);
    let _e104 = (*b2_);
    let _e105 = (*b0_);
    chord = (_e104 - _e105);
    let _e107 = chord;
    let _e108 = chord;
    chord2_ = dot(_e107, _e108);
    let _e110 = (*b0_);
    param_64 = _e110;
    let _e111 = (*b2_);
    param_65 = _e111;
    let _e112 = det_u0028_vf2_u003b_vf2_u003b((&param_64), (&param_65));
    a_5 = _e112;
    let _e113 = (*b1_);
    param_66 = _e113;
    let _e114 = (*b0_);
    param_67 = _e114;
    let _e115 = det_u0028_vf2_u003b_vf2_u003b((&param_66), (&param_67));
    b_3 = (2f * _e115);
    let _e117 = (*b2_);
    param_68 = _e117;
    let _e118 = (*b1_);
    param_69 = _e118;
    let _e119 = det_u0028_vf2_u003b_vf2_u003b((&param_68), (&param_69));
    d_3 = (2f * _e119);
    let _e121 = a_5;
    let _e123 = b_3;
    let _e125 = d_3;
    s_1 = (((2f * _e121) + _e123) + _e125);
    let _e127 = s_1;
    let _e128 = s_1;
    let _e130 = chord2_;
    let _e132 = chord2_;
    if ((_e127 * _e128) <= ((0.04f * _e130) * _e132)) {
        let _e135 = chord2_;
        if (_e135 > 0f) {
            let _e137 = chord2_;
            local_11 = (1f / _e137);
        } else {
            local_11 = 0f;
        }
        let _e139 = local_11;
        invChord2_ = _e139;
        let _e140 = (*b0_);
        let _e141 = chord;
        let _e144 = invChord2_;
        u = clamp((-(dot(_e140, _e141)) * _e144), 0f, 1f);
        let _e147 = leg;
        let _e148 = chord;
        let _e150 = invChord2_;
        lambda = (dot(_e147, _e148) * _e150);
        let _e152 = u;
        let _e153 = lambda;
        let _e154 = lambda;
        let _e155 = lambda;
        let _e157 = lambda;
        let _e160 = u;
        t_7 = clamp((_e152 / max((_e153 + sqrt(max(((_e154 * _e155) + ((1f - (2f * _e157)) * _e160)), 0f))), 0.00000000000000000001f)), 0f, 1f);
    } else {
        let _e169 = b_3;
        let _e170 = (*b2_);
        let _e171 = (*b1_);
        let _e174 = d_3;
        let _e175 = leg;
        let _e178 = a_5;
        let _e179 = chord;
        gradient_1 = (((((_e170 - _e171) * _e169) + (_e175 * _e174)) + (_e179 * _e178)) * 2f);
        let _e184 = gradient_1[1u];
        let _e186 = gradient_1[0u];
        gradient_1 = vec2<f32>(_e184, -(_e186));
        let _e189 = gradient_1;
        let _e190 = gradient_1;
        gradient2_ = dot(_e189, _e190);
        let _e192 = gradient2_;
        let _e193 = s_1;
        let _e195 = s_1;
        let _e197 = chord2_;
        if (_e192 < (((0.000001f * _e193) * _e195) * _e197)) {
            let _e200 = (*b0_);
            let _e201 = (*b0_);
            let _e203 = (*b2_);
            let _e204 = (*b2_);
            t_7 = select(1f, 0f, (dot(_e200, _e201) < dot(_e203, _e204)));
        } else {
            let _e208 = (*b0_);
            let _e209 = b_3;
            let _e210 = d_3;
            let _e212 = a_5;
            let _e213 = a_5;
            let _e216 = gradient_1;
            let _e218 = gradient2_;
            b0p = (_e208 + ((_e216 * ((_e209 * _e210) - (_e212 * _e213))) / vec2(_e218)));
            let _e222 = b0p;
            param_70 = _e222;
            let _e223 = chord;
            param_71 = _e223;
            let _e224 = det_u0028_vf2_u003b_vf2_u003b((&param_70), (&param_71));
            let _e225 = leg;
            param_72 = _e225;
            let _e226 = b0p;
            param_73 = _e226;
            let _e227 = det_u0028_vf2_u003b_vf2_u003b((&param_72), (&param_73));
            let _e230 = s_1;
            t_7 = clamp(((_e224 + (2f * _e227)) / _e230), 0f, 1f);
        }
    }
    let _e233 = (*b0_);
    let _e234 = leg;
    let _e236 = chord;
    let _e237 = leg;
    let _e240 = t_7;
    let _e243 = t_7;
    v = (_e233 + (((_e234 * 2f) + ((_e236 - (_e237 * 2f)) * _e240)) * _e243));
    let _e246 = v;
    let _e247 = v;
    d2_1 = dot(_e246, _e247);
    let _e249 = d2_1;
    let _e250 = (*dist2_1);
    if (_e249 < _e250) {
        let _e252 = d2_1;
        (*dist2_1) = _e252;
        let _e253 = v;
        (*near_1) = _e253;
    }
    return;
}

fn blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b(a_6: ptr<function, vec2<f32>>, b_4: ptr<function, vec2<f32>>, c_3: ptr<function, vec2<f32>>, y_1: ptr<function, f32>, interval: ptr<function, f32>, invRadius: ptr<function, f32>, winding_2: ptr<function, f32>) {
    var code_2: vec2<f32>;
    var param_74: f32;
    var param_75: f32;
    var param_76: f32;
    var u_1: f32;
    var weight: f32;
    var x_2: vec2<f32>;
    var param_77: vec2<f32>;
    var param_78: vec2<f32>;
    var param_79: vec2<f32>;

    let _e87 = (*a_6)[1u];
    let _e88 = (*y_1);
    let _e91 = (*b_4)[1u];
    let _e92 = (*y_1);
    let _e95 = (*c_3)[1u];
    let _e96 = (*y_1);
    param_74 = (_e87 - _e88);
    param_75 = (_e91 - _e92);
    param_76 = (_e95 - _e96);
    let _e98 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_74), (&param_75), (&param_76));
    code_2 = _e98;
    let _e100 = code_2[0u];
    let _e102 = code_2[1u];
    if ((_e100 + _e102) == 0f) {
        return;
    }
    let _e105 = (*y_1);
    let _e106 = (*invRadius);
    u_1 = (_e105 * _e106);
    let _e108 = u_1;
    let _e109 = u_1;
    let _e112 = (*interval);
    let _e114 = (*invRadius);
    weight = ((1f - (_e108 * _e109)) * ((0.375f * _e112) * _e114));
    let _e118 = (*a_6)[0u];
    let _e120 = (*a_6)[1u];
    let _e121 = (*y_1);
    let _e125 = (*b_4)[0u];
    let _e127 = (*b_4)[1u];
    let _e128 = (*y_1);
    let _e132 = (*c_3)[0u];
    let _e134 = (*c_3)[1u];
    let _e135 = (*y_1);
    param_77 = vec2<f32>(_e118, (_e120 - _e121));
    param_78 = vec2<f32>(_e125, (_e127 - _e128));
    param_79 = vec2<f32>(_e132, (_e134 - _e135));
    let _e138 = rootsX_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_77), (&param_78), (&param_79));
    let _e139 = (*invRadius);
    x_2 = (_e138 * _e139);
    let _e142 = code_2[0u];
    if (_e142 > 0f) {
        let _e144 = weight;
        let _e146 = x_2[0u];
        let _e149 = (*winding_2);
        (*winding_2) = (_e149 + (_e144 * smoothstep(-1f, 1f, _e146)));
    }
    let _e152 = code_2[1u];
    if (_e152 > 0f) {
        let _e154 = weight;
        let _e156 = x_2[1u];
        let _e159 = (*winding_2);
        (*winding_2) = (_e159 - (_e154 * smoothstep(-1f, 1f, _e156)));
    }
    return;
}

fn blurSegment_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b(a_7: ptr<function, vec2<f32>>, b_5: ptr<function, vec2<f32>>, c_4: ptr<function, vec2<f32>>, xSpan: ptr<function, f32>, radius: ptr<function, f32>, invRadius_1: ptr<function, f32>, winding_3: ptr<function, f32>) {
    var yMin: f32;
    var yMax: f32;
    var curve: f32;
    var tExtremum: f32;
    var local_12: f32;
    var yExtremum: f32;
    var local_13: f32;
    var ySpan: f32;
    var spans: f32;
    var spanLo: f32;
    var interval_1: f32;
    var i_1: i32;
    var y_2: f32;
    var param_80: vec2<f32>;
    var param_81: vec2<f32>;
    var param_82: vec2<f32>;
    var param_83: f32;
    var param_84: f32;
    var param_85: f32;
    var param_86: f32;
    var param_87: vec2<f32>;
    var param_88: vec2<f32>;
    var param_89: vec2<f32>;
    var param_90: f32;
    var param_91: f32;
    var param_92: f32;
    var param_93: f32;
    var tipLo: f32;
    var tip: f32;
    var param_94: vec2<f32>;
    var param_95: vec2<f32>;
    var param_96: vec2<f32>;
    var param_97: f32;
    var param_98: f32;
    var param_99: f32;
    var param_100: f32;
    var param_101: vec2<f32>;
    var param_102: vec2<f32>;
    var param_103: vec2<f32>;
    var param_104: f32;
    var param_105: f32;
    var param_106: f32;
    var param_107: f32;
    var phi_1028_: bool;

    let _e120 = (*a_7)[1u];
    let _e122 = (*c_4)[1u];
    yMin = min(_e120, _e122);
    let _e125 = (*a_7)[1u];
    let _e127 = (*c_4)[1u];
    yMax = max(_e125, _e127);
    let _e130 = (*a_7)[1u];
    let _e132 = (*b_5)[1u];
    let _e136 = (*c_4)[1u];
    curve = ((_e130 - (2f * _e132)) + _e136);
    let _e138 = curve;
    if (_e138 != 0f) {
        let _e141 = (*a_7)[1u];
        let _e143 = (*b_5)[1u];
        let _e145 = curve;
        local_12 = ((_e141 - _e143) / _e145);
    } else {
        local_12 = 0f;
    }
    let _e147 = local_12;
    tExtremum = _e147;
    let _e148 = tExtremum;
    let _e150 = tExtremum;
    if ((_e148 > 0f) && (_e150 < 1f)) {
        let _e153 = curve;
        let _e154 = tExtremum;
        let _e157 = (*b_5)[1u];
        let _e159 = (*a_7)[1u];
        let _e163 = tExtremum;
        let _e166 = (*a_7)[1u];
        local_13 = ((((_e153 * _e154) + (2f * (_e157 - _e159))) * _e163) + _e166);
    } else {
        let _e168 = yMax;
        local_13 = _e168;
    }
    let _e169 = local_13;
    yExtremum = _e169;
    let _e170 = yMax;
    let _e171 = yMin;
    ySpan = (_e170 - _e171);
    spans = 2f;
    if true {
        let _e173 = (*xSpan);
        let _e174 = ySpan;
        let _e175 = (*radius);
        let _e179 = ySpan;
        let _e183 = (*invRadius_1);
        spans = clamp(ceil(((((_e173 * min(_e174, (2f * _e175))) / max(_e179, 0.00000000000000000001f)) * 0.5f) * _e183)), 2f, 3f);
    }
    let _e187 = yMin;
    let _e188 = (*radius);
    spanLo = max(_e187, -(_e188));
    let _e191 = yMax;
    let _e192 = (*radius);
    let _e194 = spanLo;
    let _e196 = spans;
    interval_1 = ((min(_e191, _e192) - _e194) / _e196);
    let _e198 = interval_1;
    if (_e198 > 0f) {
        i_1 = 0i;
        loop {
            let _e200 = i_1;
            if (_e200 < 3i) {
                phi_1028_ = true;
                if true {
                    let _e202 = i_1;
                    let _e204 = spans;
                    phi_1028_ = (f32(_e202) >= _e204);
                }
                let _e207 = phi_1028_;
                if _e207 {
                    break;
                }
                let _e208 = spanLo;
                let _e209 = interval_1;
                let _e210 = i_1;
                y_2 = (_e208 + (_e209 * f32(_e210)));
                let _e214 = y_2;
                let _e215 = interval_1;
                let _e218 = (*a_7);
                param_80 = _e218;
                let _e219 = (*b_5);
                param_81 = _e219;
                let _e220 = (*c_4);
                param_82 = _e220;
                param_83 = (_e214 + (_e215 * 0.21132486f));
                let _e221 = interval_1;
                param_84 = _e221;
                let _e222 = (*invRadius_1);
                param_85 = _e222;
                let _e223 = (*winding_3);
                param_86 = _e223;
                blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_80), (&param_81), (&param_82), (&param_83), (&param_84), (&param_85), (&param_86));
                let _e224 = param_86;
                (*winding_3) = _e224;
                let _e225 = y_2;
                let _e226 = interval_1;
                let _e229 = (*a_7);
                param_87 = _e229;
                let _e230 = (*b_5);
                param_88 = _e230;
                let _e231 = (*c_4);
                param_89 = _e231;
                param_90 = (_e225 + (_e226 * 0.7886751f));
                let _e232 = interval_1;
                param_91 = _e232;
                let _e233 = (*invRadius_1);
                param_92 = _e233;
                let _e234 = (*winding_3);
                param_93 = _e234;
                blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_87), (&param_88), (&param_89), (&param_90), (&param_91), (&param_92), (&param_93));
                let _e235 = param_93;
                (*winding_3) = _e235;
                continue;
            } else {
                break;
            }
            continuing {
                let _e236 = i_1;
                i_1 = (_e236 + 1i);
            }
        }
    }
    let _e238 = yExtremum;
    let _e239 = yMax;
    let _e241 = (*radius);
    tipLo = max(min(_e238, _e239), -(_e241));
    let _e244 = yExtremum;
    let _e245 = yMin;
    let _e247 = (*radius);
    let _e249 = tipLo;
    tip = (min(max(_e244, _e245), _e247) - _e249);
    let _e251 = tip;
    if (_e251 > 0f) {
        let _e253 = tipLo;
        let _e254 = tip;
        let _e257 = (*a_7);
        param_94 = _e257;
        let _e258 = (*b_5);
        param_95 = _e258;
        let _e259 = (*c_4);
        param_96 = _e259;
        param_97 = (_e253 + (_e254 * 0.21132486f));
        let _e260 = tip;
        param_98 = _e260;
        let _e261 = (*invRadius_1);
        param_99 = _e261;
        let _e262 = (*winding_3);
        param_100 = _e262;
        blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_94), (&param_95), (&param_96), (&param_97), (&param_98), (&param_99), (&param_100));
        let _e263 = param_100;
        (*winding_3) = _e263;
        let _e264 = tipLo;
        let _e265 = tip;
        let _e268 = (*a_7);
        param_101 = _e268;
        let _e269 = (*b_5);
        param_102 = _e269;
        let _e270 = (*c_4);
        param_103 = _e270;
        param_104 = (_e264 + (_e265 * 0.7886751f));
        let _e271 = tip;
        param_105 = _e271;
        let _e272 = (*invRadius_1);
        param_106 = _e272;
        let _e273 = (*winding_3);
        param_107 = _e273;
        blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_101), (&param_102), (&param_103), (&param_104), (&param_105), (&param_106), (&param_107));
        let _e274 = param_107;
        (*winding_3) = _e274;
    }
    return;
}

fn wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b(y1_1: ptr<function, f32>, y2_1: ptr<function, f32>, y3_1: ptr<function, f32>) -> f32 {
    var code_3: vec2<f32>;
    var param_108: f32;
    var param_109: f32;
    var param_110: f32;

    let _e76 = (*y1_1);
    param_108 = _e76;
    let _e77 = (*y2_1);
    param_109 = _e77;
    let _e78 = (*y3_1);
    param_110 = _e78;
    let _e79 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_108), (&param_109), (&param_110));
    code_3 = _e79;
    let _e81 = code_3[0u];
    let _e83 = code_3[1u];
    return (_e81 - _e83);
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
    var local_14: f32;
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
    var param_111: f32;
    var lane: i32;
    var segment: f32;
    var ys: vec4<f32>;
    var param_112: f32;
    var ay_1: f32;
    var by: f32;
    var cy: f32;
    var xLo: f32;
    var param_113: f32;
    var param_114: f32;
    var param_115: f32;
    var param_116: f32;
    var param_117: f32;
    var param_118: f32;
    var xs: vec4<f32>;
    var param_119: f32;
    var xHi: f32;
    var a_8: vec2<f32>;
    var b_6: vec2<f32>;
    var c_5: vec2<f32>;
    var param_120: vec2<f32>;
    var param_121: vec2<f32>;
    var param_122: vec2<f32>;
    var param_123: f32;
    var param_124: f32;
    var param_125: f32;
    var param_126: f32;
    var dx_1: f32;
    var param_127: vec2<f32>;
    var param_128: vec2<f32>;
    var param_129: vec2<f32>;
    var param_130: f32;
    var param_131: vec2<f32>;
    var param_132: vec2<f32>;
    var param_133: vec2<f32>;
    var param_134: vec2<f32>;
    var param_135: f32;
    var param_136: f32;
    var param_137: f32;
    var sa: vec2<f32>;
    var sb: vec2<f32>;
    var sc: vec2<f32>;
    var shapeLo: f32;
    var shapeHi: f32;
    var param_138: f32;
    var param_139: f32;
    var param_140: f32;
    var shapeDx: f32;
    var param_141: vec2<f32>;
    var param_142: vec2<f32>;
    var param_143: vec2<f32>;
    var param_144: f32;
    var param_145: vec2<f32>;
    var param_146: vec2<f32>;
    var param_147: vec2<f32>;
    var param_148: vec2<f32>;
    var param_149: f32;
    var param_150: f32;
    var param_151: f32;
    var fillAlpha: f32;
    var local_15: f32;
    var param_152: f32;
    var param_153: f32;
    var param_154: f32;
    var param_155: vec2<f32>;
    var param_156: vec2<f32>;
    var param_157: vec2<f32>;
    var param_158: f32;
    var alpha_1: f32;
    var local_16: f32;
    var shapeAlpha: f32;
    var param_159: f32;
    var param_160: f32;
    var param_161: f32;
    var param_162: vec2<f32>;
    var param_163: vec2<f32>;
    var param_164: vec2<f32>;
    var param_165: f32;
    var crispInner: f32;
    var shadow: f32;
    var local_17: f32;
    var phi_1211_: bool;
    var phi_1212_: bool;
    var phi_1455_: bool;

    let _e184 = (*dpdx_3);
    let _e186 = (*dpdy_3);
    footprint = (abs(_e184) + abs(_e186));
    let _e190 = footprint[0u];
    let _e192 = footprint[1u];
    footprintMax = max(_e190, _e192);
    let _e194 = footprintMax;
    let _e195 = (*aaScale_1);
    aa_1 = max((_e194 * _e195), 0.00000000000000000001f);
    let _e199 = footprint[0u];
    let _e200 = (*aaScale_1);
    invAaX_1 = (1f / max((_e199 * _e200), 0.00000000000000000001f));
    radius_1 = 0f;
    invRadius_2 = 0f;
    innerFade = 1f;
    inner = false;
    innerBlend = false;
    blur = false;
    let _e205 = (*feather)[0u];
    if (_e205 >= 0f) {
        let _e208 = (*feather)[0u];
        let _e209 = aa_1;
        radius_1 = max(_e208, (_e209 * 0.5f));
        let _e212 = radius_1;
        invRadius_2 = (1f / _e212);
        let _e215 = (*feather)[3u];
        inner = (_e215 > 0.5f);
        let _e217 = inner;
        if _e217 {
            let _e219 = (*feather)[0u];
            blur = (_e219 > 0f);
            let _e221 = blur;
            if _e221 {
                let _e223 = (*feather)[0u];
                let _e224 = footprintMax;
                innerFade = min((_e223 / max(_e224, 0.00000000000000000001f)), 1f);
                let _e228 = innerFade;
                let _e229 = (_e228 < 1f);
                phi_1212_ = _e229;
                if _e229 {
                    let _e231 = (*feather)[1u];
                    let _e232 = (_e231 != 0f);
                    phi_1211_ = _e232;
                    if !(_e232) {
                        let _e235 = (*feather)[2u];
                        phi_1211_ = (_e235 != 0f);
                    }
                    let _e238 = phi_1211_;
                    phi_1212_ = _e238;
                }
                let _e240 = phi_1212_;
                innerBlend = _e240;
            }
        } else {
            let _e242 = (*feather)[0u];
            let _e244 = footprint[0u];
            let _e246 = footprint[1u];
            blur = (_e242 > (min(_e244, _e246) * 0.5f));
        }
    }
    let _e250 = blur;
    let _e252 = innerBlend;
    crisp = (!(_e250) || _e252);
    let _e254 = aa_1;
    let _e255 = radius_1;
    let _e257 = inner;
    if _e257 {
        let _e259 = (*shapeShift)[0u];
        local_14 = abs(_e259);
    } else {
        local_14 = 0f;
    }
    let _e261 = local_14;
    window = ((_e254 + _e255) + _e261);
    dist2_2 = 100000000000000000000f;
    winding_4 = 0f;
    crossWeight_2 = 0f;
    blurWinding = 0f;
    shapeDist2_ = 100000000000000000000f;
    shapeWinding = 0f;
    shapeCrossWeight = 0f;
    near_2 = vec2<f32>(0f, 0f);
    shapeNear = vec2<f32>(0f, 0f);
    let _e264 = (*slab)[1u];
    count = i32(_e264);
    let _e267 = (*slab)[0u];
    indexTexel = _e267;
    i_2 = 0i;
    loop {
        let _e268 = i_2;
        if (_e268 < 256i) {
            let _e270 = i_2;
            let _e271 = count;
            if (_e270 >= _e271) {
                break;
            }
            let _e273 = indexTexel;
            param_111 = _e273;
            let _e274 = fetch_u0028_f1_u003b((&param_111));
            indices = _e274;
            let _e275 = indexTexel;
            indexTexel = (_e275 + 1f);
            lane = 0i;
            loop {
                let _e277 = lane;
                if (_e277 < 4i) {
                    let _e279 = i_2;
                    let _e280 = lane;
                    let _e282 = count;
                    if ((_e279 + _e280) >= _e282) {
                        break;
                    }
                    let _e285 = (*slab)[0u];
                    let _e287 = indices[0u];
                    segment = (_e285 - _e287);
                    let _e289 = indices;
                    indices = _e289.yzwx;
                    let _e291 = segment;
                    param_112 = _e291;
                    let _e292 = fetch_u0028_f1_u003b((&param_112));
                    ys = _e292;
                    let _e294 = ys[0u];
                    let _e296 = (*p_3)[1u];
                    ay_1 = (_e294 - _e296);
                    let _e299 = ys[1u];
                    let _e301 = (*p_3)[1u];
                    by = (_e299 - _e301);
                    let _e304 = ys[2u];
                    let _e306 = (*p_3)[1u];
                    cy = (_e304 - _e306);
                    let _e309 = ys[3u];
                    let _e311 = (*p_3)[0u];
                    xLo = (_e309 - _e311);
                    let _e313 = xLo;
                    let _e314 = window;
                    if (_e313 > _e314) {
                        let _e316 = blur;
                        if _e316 {
                            let _e317 = ay_1;
                            let _e318 = invRadius_2;
                            let _e321 = cy;
                            let _e322 = invRadius_2;
                            let _e326 = blurWinding;
                            blurWinding = (_e326 + (smoothstep(-1f, 1f, (_e317 * _e318)) - smoothstep(-1f, 1f, (_e321 * _e322))));
                        }
                        let _e328 = crisp;
                        if _e328 {
                            let _e329 = ay_1;
                            param_113 = _e329;
                            let _e330 = by;
                            param_114 = _e330;
                            let _e331 = cy;
                            param_115 = _e331;
                            let _e332 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_113), (&param_114), (&param_115));
                            let _e333 = winding_4;
                            winding_4 = (_e333 + _e332);
                        }
                        let _e335 = inner;
                        if _e335 {
                            let _e336 = ay_1;
                            let _e338 = (*shapeShift)[1u];
                            let _e340 = by;
                            let _e342 = (*shapeShift)[1u];
                            let _e344 = cy;
                            let _e346 = (*shapeShift)[1u];
                            param_116 = (_e336 + _e338);
                            param_117 = (_e340 + _e342);
                            param_118 = (_e344 + _e346);
                            let _e348 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_116), (&param_117), (&param_118));
                            let _e349 = shapeWinding;
                            shapeWinding = (_e349 + _e348);
                        }
                        continue;
                    }
                    let _e351 = segment;
                    param_119 = (_e351 + 1f);
                    let _e353 = fetch_u0028_f1_u003b((&param_119));
                    xs = _e353;
                    let _e355 = xs[3u];
                    let _e357 = (*p_3)[0u];
                    xHi = (_e355 - _e357);
                    let _e359 = xHi;
                    let _e360 = window;
                    if (_e359 < -(_e360)) {
                        continue;
                    }
                    let _e364 = xs[0u];
                    let _e366 = (*p_3)[0u];
                    let _e368 = ay_1;
                    a_8 = vec2<f32>((_e364 - _e366), _e368);
                    let _e371 = xs[1u];
                    let _e373 = (*p_3)[0u];
                    let _e375 = by;
                    b_6 = vec2<f32>((_e371 - _e373), _e375);
                    let _e378 = xs[2u];
                    let _e380 = (*p_3)[0u];
                    let _e382 = cy;
                    c_5 = vec2<f32>((_e378 - _e380), _e382);
                    let _e384 = blur;
                    if _e384 {
                        let _e385 = xHi;
                        let _e386 = xLo;
                        let _e388 = a_8;
                        param_120 = _e388;
                        let _e389 = b_6;
                        param_121 = _e389;
                        let _e390 = c_5;
                        param_122 = _e390;
                        param_123 = (_e385 - _e386);
                        let _e391 = radius_1;
                        param_124 = _e391;
                        let _e392 = invRadius_2;
                        param_125 = _e392;
                        let _e393 = blurWinding;
                        param_126 = _e393;
                        blurSegment_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_120), (&param_121), (&param_122), (&param_123), (&param_124), (&param_125), (&param_126));
                        let _e394 = param_126;
                        blurWinding = _e394;
                    }
                    let _e395 = crisp;
                    phi_1455_ = _e395;
                    if _e395 {
                        let _e396 = xHi;
                        let _e397 = aa_1;
                        phi_1455_ = (_e396 >= -(_e397));
                    }
                    let _e401 = phi_1455_;
                    if _e401 {
                        if true {
                            let _e402 = xLo;
                            let _e403 = xHi;
                            dx_1 = max(max(_e402, -(_e403)), 0f);
                            let _e407 = dx_1;
                            let _e408 = dx_1;
                            let _e410 = dist2_2;
                            if ((_e407 * _e408) < _e410) {
                                let _e412 = a_8;
                                param_127 = _e412;
                                let _e413 = b_6;
                                param_128 = _e413;
                                let _e414 = c_5;
                                param_129 = _e414;
                                let _e415 = dist2_2;
                                param_130 = _e415;
                                let _e416 = near_2;
                                param_131 = _e416;
                                nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b((&param_127), (&param_128), (&param_129), (&param_130), (&param_131));
                                let _e417 = param_130;
                                dist2_2 = _e417;
                                let _e418 = param_131;
                                near_2 = _e418;
                            }
                        }
                        let _e419 = a_8;
                        param_132 = _e419;
                        let _e420 = b_6;
                        param_133 = _e420;
                        let _e421 = c_5;
                        param_134 = _e421;
                        let _e422 = invAaX_1;
                        param_135 = _e422;
                        let _e423 = winding_4;
                        param_136 = _e423;
                        let _e424 = crossWeight_2;
                        param_137 = _e424;
                        crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b((&param_132), (&param_133), (&param_134), (&param_135), (&param_136), (&param_137));
                        let _e425 = param_136;
                        winding_4 = _e425;
                        let _e426 = param_137;
                        crossWeight_2 = _e426;
                    }
                    let _e427 = inner;
                    if _e427 {
                        let _e428 = a_8;
                        let _e429 = (*shapeShift);
                        sa = (_e428 + _e429);
                        let _e431 = b_6;
                        let _e432 = (*shapeShift);
                        sb = (_e431 + _e432);
                        let _e434 = c_5;
                        let _e435 = (*shapeShift);
                        sc = (_e434 + _e435);
                        let _e437 = xLo;
                        let _e439 = (*shapeShift)[0u];
                        shapeLo = (_e437 + _e439);
                        let _e441 = xHi;
                        let _e443 = (*shapeShift)[0u];
                        shapeHi = (_e441 + _e443);
                        let _e445 = shapeLo;
                        let _e446 = aa_1;
                        if (_e445 > _e446) {
                            let _e449 = sa[1u];
                            param_138 = _e449;
                            let _e451 = sb[1u];
                            param_139 = _e451;
                            let _e453 = sc[1u];
                            param_140 = _e453;
                            let _e454 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_138), (&param_139), (&param_140));
                            let _e455 = shapeWinding;
                            shapeWinding = (_e455 + _e454);
                        } else {
                            let _e457 = shapeHi;
                            let _e458 = aa_1;
                            if (_e457 >= -(_e458)) {
                                if true {
                                    let _e461 = shapeLo;
                                    let _e462 = shapeHi;
                                    shapeDx = max(max(_e461, -(_e462)), 0f);
                                    let _e466 = shapeDx;
                                    let _e467 = shapeDx;
                                    let _e469 = shapeDist2_;
                                    if ((_e466 * _e467) < _e469) {
                                        let _e471 = sa;
                                        param_141 = _e471;
                                        let _e472 = sb;
                                        param_142 = _e472;
                                        let _e473 = sc;
                                        param_143 = _e473;
                                        let _e474 = shapeDist2_;
                                        param_144 = _e474;
                                        let _e475 = shapeNear;
                                        param_145 = _e475;
                                        nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b((&param_141), (&param_142), (&param_143), (&param_144), (&param_145));
                                        let _e476 = param_144;
                                        shapeDist2_ = _e476;
                                        let _e477 = param_145;
                                        shapeNear = _e477;
                                    }
                                }
                                let _e478 = sa;
                                param_146 = _e478;
                                let _e479 = sb;
                                param_147 = _e479;
                                let _e480 = sc;
                                param_148 = _e480;
                                let _e481 = invAaX_1;
                                param_149 = _e481;
                                let _e482 = shapeWinding;
                                param_150 = _e482;
                                let _e483 = shapeCrossWeight;
                                param_151 = _e483;
                                crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b((&param_146), (&param_147), (&param_148), (&param_149), (&param_150), (&param_151));
                                let _e484 = param_150;
                                shapeWinding = _e484;
                                let _e485 = param_151;
                                shapeCrossWeight = _e485;
                            }
                        }
                    }
                    continue;
                } else {
                    break;
                }
                continuing {
                    let _e486 = lane;
                    lane = (_e486 + 1i);
                }
            }
            continue;
        } else {
            break;
        }
        continuing {
            let _e488 = i_2;
            i_2 = (_e488 + 4i);
        }
    }
    let _e490 = crisp;
    if _e490 {
        let _e491 = winding_4;
        param_152 = _e491;
        let _e492 = crossWeight_2;
        param_153 = _e492;
        let _e493 = dist2_2;
        param_154 = _e493;
        let _e494 = near_2;
        param_155 = _e494;
        let _e495 = (*dpdx_3);
        param_156 = _e495;
        let _e496 = (*dpdy_3);
        param_157 = _e496;
        let _e497 = (*aaScale_1);
        param_158 = _e497;
        let _e498 = crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b((&param_152), (&param_153), (&param_154), (&param_155), (&param_156), (&param_157), (&param_158));
        local_15 = _e498;
    } else {
        local_15 = 0f;
    }
    let _e499 = local_15;
    fillAlpha = _e499;
    let _e500 = blur;
    if _e500 {
        let _e501 = blurWinding;
        local_16 = min(abs(_e501), 1f);
    } else {
        let _e504 = fillAlpha;
        local_16 = _e504;
    }
    let _e505 = local_16;
    alpha_1 = _e505;
    let _e506 = inner;
    if !(_e506) {
        let _e508 = alpha_1;
        return _e508;
    }
    let _e509 = shapeWinding;
    param_159 = _e509;
    let _e510 = shapeCrossWeight;
    param_160 = _e510;
    let _e511 = shapeDist2_;
    param_161 = _e511;
    let _e512 = shapeNear;
    param_162 = _e512;
    let _e513 = (*dpdx_3);
    param_163 = _e513;
    let _e514 = (*dpdy_3);
    param_164 = _e514;
    let _e515 = (*aaScale_1);
    param_165 = _e515;
    let _e516 = crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b((&param_159), (&param_160), (&param_161), (&param_162), (&param_163), (&param_164), (&param_165));
    shapeAlpha = _e516;
    let _e517 = shapeAlpha;
    let _e518 = fillAlpha;
    crispInner = max((_e517 - _e518), 0f);
    let _e521 = blur;
    if !(_e521) {
        let _e523 = crispInner;
        return _e523;
    }
    let _e524 = alpha_1;
    let _e526 = shapeAlpha;
    shadow = ((1f - _e524) * _e526);
    let _e528 = innerBlend;
    if _e528 {
        let _e529 = crispInner;
        let _e530 = shadow;
        let _e531 = innerFade;
        local_17 = mix(_e529, _e530, _e531);
    } else {
        let _e533 = shadow;
        let _e534 = innerFade;
        local_17 = (_e533 * _e534);
    }
    let _e536 = local_17;
    return _e536;
}

fn shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b(slab_1: ptr<function, vec4<f32>>, dpdx_4: ptr<function, vec2<f32>>, dpdy_4: ptr<function, vec2<f32>>, covered: ptr<function, bool>, gradient_2: ptr<function, bool>, polygonRecord: ptr<function, f32>) -> vec4<f32> {
    var paintRecord: f32;
    var featherRecord: f32;
    var aaScale_2: f32;
    var dark: bool;
    var appearance: vec4<f32>;
    var param_166: f32;
    var polygonBits: f32;
    var feather_1: vec4<f32>;
    var local_18: vec4<f32>;
    var param_167: f32;
    var p_4: vec2<f32>;
    var alpha_2: f32;
    var param_168: vec4<f32>;
    var param_169: vec2<f32>;
    var param_170: vec2<f32>;
    var param_171: vec2<f32>;
    var param_172: vec2<f32>;
    var param_173: f32;
    var param_174: vec4<f32>;
    var color_7: vec4<f32>;
    var param_175: f32;
    var paintColor: vec4<f32>;
    var local_19: vec4<f32>;
    var param_176: f32;
    var param_177: vec2<f32>;
    var param_178: vec2<f32>;
    var param_179: vec2<f32>;
    var param_180: bool;
    var darkColor: vec4<f32>;
    var param_181: f32;
    var style: vec4<f32>;
    var param_182: f32;
    var param_183: vec2<f32>;

    paintRecord = -1f;
    featherRecord = -1f;
    aaScale_2 = 1f;
    dark = false;
    (*gradient_2) = false;
    (*polygonRecord) = -1f;
    let _e109 = (*slab_1)[3u];
    if (_e109 >= 0f) {
        let _e112 = (*slab_1)[3u];
        if (_e112 <= 1f) {
            let _e115 = (*slab_1)[3u];
            aaScale_2 = _e115;
        } else {
            let _e117 = (*slab_1)[3u];
            paintRecord = (_e117 - 2f);
        }
    } else {
        let _e120 = (*slab_1)[3u];
        if (_e120 <= -2f) {
            let _e123 = (*slab_1)[3u];
            featherRecord = (-(_e123) - 2f);
        } else {
            let _e127 = (*slab_1)[2u];
            param_166 = (_e127 + 1f);
            let _e129 = fetch_u0028_f1_u003b((&param_166));
            appearance = _e129;
            let _e131 = appearance[0u];
            paintRecord = _e131;
            let _e133 = appearance[1u];
            featherRecord = _e133;
            let _e135 = appearance[2u];
            aaScale_2 = _e135;
            let _e137 = appearance[3u];
            polygonBits = floor((_e137 * 0.5f));
            let _e141 = appearance[3u];
            let _e142 = polygonBits;
            dark = ((_e141 - (_e142 * 2f)) > 0.5f);
            let _e146 = polygonBits;
            (*polygonRecord) = (_e146 - 1f);
        }
    }
    let _e148 = featherRecord;
    if (_e148 >= 0f) {
        let _e150 = featherRecord;
        param_167 = _e150;
        let _e151 = fetch_u0028_f1_u003b((&param_167));
        local_18 = _e151;
    } else {
        local_18 = vec4<f32>(-1f, 0f, 0f, 0f);
    }
    let _e152 = local_18;
    feather_1 = _e152;
    let _e153 = v_local_1;
    let _e154 = feather_1;
    p_4 = (_e153 - _e154.yz);
    let _e157 = p_4;
    let _e158 = v_local_1;
    let _e160 = (*slab_1);
    param_168 = _e160;
    let _e161 = p_4;
    param_169 = _e161;
    param_170 = (_e157 - _e158);
    let _e162 = (*dpdx_4);
    param_171 = _e162;
    let _e163 = (*dpdy_4);
    param_172 = _e163;
    let _e164 = aaScale_2;
    param_173 = _e164;
    let _e165 = feather_1;
    param_174 = _e165;
    let _e166 = coverage_u0028_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf4_u003b((&param_168), (&param_169), (&param_170), (&param_171), (&param_172), (&param_173), (&param_174));
    alpha_2 = _e166;
    let _e167 = alpha_2;
    (*covered) = (_e167 > 0f);
    let _e169 = (*covered);
    if !(_e169) {
        return vec4<f32>(0f, 0f, 0f, 0f);
    }
    let _e172 = (*slab_1)[2u];
    param_175 = _e172;
    let _e173 = fetch_u0028_f1_u003b((&param_175));
    color_7 = _e173;
    let _e174 = paintRecord;
    if (_e174 >= 0f) {
        let _e176 = paintRecord;
        param_176 = _e176;
        let _e177 = p_4;
        param_177 = _e177;
        let _e178 = (*dpdx_4);
        param_178 = _e178;
        let _e179 = (*dpdy_4);
        param_179 = _e179;
        let _e180 = (*gradient_2);
        param_180 = _e180;
        let _e181 = paint_u0028_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_b1_u003b((&param_176), (&param_177), (&param_178), (&param_179), (&param_180));
        let _e182 = param_180;
        (*gradient_2) = _e182;
        local_19 = _e181;
    } else {
        local_19 = vec4<f32>(1f, 1f, 1f, 1f);
    }
    let _e183 = local_19;
    paintColor = _e183;
    let _e184 = dark;
    if _e184 {
        let _e186 = (*slab_1)[2u];
        param_181 = (_e186 + 2f);
        let _e188 = fetch_u0028_f1_u003b((&param_181));
        darkColor = _e188;
        let _e190 = (*slab_1)[2u];
        param_182 = (_e190 + 3f);
        let _e192 = fetch_u0028_f1_u003b((&param_182));
        style = _e192;
        let _e193 = style;
        let _e194 = paintColor;
        paintColor = (_e194 * _e193);
        let _e196 = darkColor;
        let _e199 = paintColor[3u];
        let _e200 = paintColor;
        let _e205 = color_7;
        let _e207 = paintColor;
        let _e210 = ((_e196.xyz * (vec3(_e199) - _e200.xyz)) + (_e205.xyz * _e207.xyz));
        let _e212 = paintColor[3u];
        let _e214 = color_7[3u];
        color_7 = vec4<f32>(_e210.x, _e210.y, _e210.z, (_e212 * _e214));
    } else {
        let _e220 = paintColor;
        let _e221 = color_7;
        color_7 = (_e221 * _e220);
    }
    let _e223 = alpha_2;
    if (false && (_e223 < 1f)) {
        let _e226 = alpha_2;
        let _e227 = gl_FragCoord_1;
        param_183 = _e227.xy;
        let _e229 = dither_u0028_vf2_u003b((&param_183));
        alpha_2 = clamp((_e226 + (_e229 * 0.003921569f)), 0f, 1f);
    }
    let _e233 = color_7;
    let _e234 = alpha_2;
    return (_e233 * _e234);
}

fn featherColor_u0028_vf4_u003b(slab_2: ptr<function, vec4<f32>>) -> vec4<f32> {
    var mapping_1: vec4<f32>;
    var param_184: f32;
    var color_8: vec4<f32>;
    var param_185: f32;
    var param_186: vec2<f32>;
    var param_187: f32;

    let _e77 = (*slab_2)[0u];
    param_184 = _e77;
    let _e78 = fetch_u0028_f1_u003b((&param_184));
    mapping_1 = _e78;
    let _e80 = (*slab_2)[0u];
    param_185 = (_e80 + 2f);
    let _e82 = fetch_u0028_f1_u003b((&param_185));
    color_8 = _e82;
    let _e83 = color_8;
    let _e84 = window_u0028_();
    let _e85 = mapping_1;
    let _e88 = mapping_1;
    param_186 = ((_e84 * _e85.xy) + _e88.zw);
    let _e91 = sample0_u0028_s21_u003b_vf2_u003b(u_feather_image, u_feather_sampler, (&param_186));
    let _e94 = (*slab_2)[2u];
    param_187 = _e94;
    let _e95 = clipSample_u0028_f1_u003b((&param_187));
    return (_e83 * (_e91.x * _e95));
}

fn main_1() {
    var dpdx_5: vec2<f32>;
    var dpdy_5: vec2<f32>;
    var slabTexel: f32;
    var slab_3: vec4<f32>;
    var param_188: f32;
    var color_9: vec4<f32>;
    var param_189: vec4<f32>;
    var covered_1: bool;
    var gradient_3: bool;
    var polygonRecord_1: f32;
    var param_190: vec4<f32>;
    var param_191: vec2<f32>;
    var param_192: vec2<f32>;
    var param_193: bool;
    var param_194: bool;
    var param_195: f32;
    var param_196: vec4<f32>;
    var param_197: vec4<f32>;
    var param_198: vec4<f32>;
    var color_10: vec4<f32>;
    var param_199: vec4<f32>;
    var param_200: vec2<f32>;
    var param_201: vec2<f32>;
    var param_202: bool;
    var param_203: bool;
    var param_204: f32;
    var param_205: vec4<f32>;
    var param_206: f32;
    var param_207: vec2<f32>;
    var param_208: f32;
    var param_209: vec4<f32>;
    var phi_2919_: bool;

    let _e100 = v_local_1;
    let _e101 = dpdx(_e100);
    dpdx_5 = _e101;
    let _e102 = v_local_1;
    let _e103 = dpdy(_e102);
    dpdy_5 = _e103;
    let _e104 = v_slab_1;
    slabTexel = _e104;
    let _e105 = slabTexel;
    param_188 = _e105;
    let _e106 = fetch_u0028_f1_u003b((&param_188));
    slab_3 = _e106;
    let _e109 = unnamed.u_flags[2u];
    if (_e109 != 0f) {
        let _e112 = slab_3[1u];
        if (_e112 < 0f) {
            let _e114 = slab_3;
            param_189 = _e114;
            let _e115 = featherColor_u0028_vf4_u003b((&param_189));
            color_9 = _e115;
        } else {
            let _e116 = slab_3;
            param_190 = _e116;
            let _e117 = dpdx_5;
            param_191 = _e117;
            let _e118 = dpdy_5;
            param_192 = _e118;
            let _e119 = shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b((&param_190), (&param_191), (&param_192), (&param_193), (&param_194), (&param_195));
            let _e120 = param_193;
            covered_1 = _e120;
            let _e121 = param_194;
            gradient_3 = _e121;
            let _e122 = param_195;
            polygonRecord_1 = _e122;
            color_9 = _e119;
        }
        let _e123 = color_9;
        param_196 = _e123;
        let _e124 = coverageOutput_u0028_vf4_u003b((&param_196));
        fragColor = _e124;
        return;
    }
    let _e126 = slab_3[1u];
    if (_e126 < 0f) {
        let _e128 = slab_3;
        param_197 = _e128;
        let _e129 = featherColor_u0028_vf4_u003b((&param_197));
        fragColor = _e129;
        let _e130 = fragColor;
        param_198 = _e130;
        let _e131 = preblendOutput_u0028_vf4_u003b((&param_198));
        fragColor = _e131;
        return;
    }
    let _e132 = slab_3;
    param_199 = _e132;
    let _e133 = dpdx_5;
    param_200 = _e133;
    let _e134 = dpdy_5;
    param_201 = _e134;
    let _e135 = shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b((&param_199), (&param_200), (&param_201), (&param_202), (&param_203), (&param_204));
    let _e136 = param_202;
    covered_1 = _e136;
    let _e137 = param_203;
    gradient_3 = _e137;
    let _e138 = param_204;
    polygonRecord_1 = _e138;
    color_10 = _e135;
    let _e139 = covered_1;
    if !(_e139) {
        param_205 = vec4<f32>(0f, 0f, 0f, 0f);
        let _e143 = unnamed.u_flags[1u];
        param_206 = _e143;
        let _e144 = spinePreblend_u0028_vf4_u003b_f1_u003b((&param_205), (&param_206));
        fragColor = _e144;
        return;
    }
    let _e145 = gradient_3;
    let _e146 = (true && _e145);
    phi_2919_ = _e146;
    if _e146 {
        let _e148 = color_10[3u];
        phi_2919_ = (_e148 > 0.99607843f);
    }
    let _e151 = phi_2919_;
    if _e151 {
        let _e152 = color_10;
        let _e154 = gl_FragCoord_1;
        param_207 = (_e154.xy + vec2<f32>(0f, 0f));
        let _e157 = dither_u0028_vf2_u003b((&param_207));
        let _e163 = clamp((_e152.xyz + vec3((_e157 * 0.003921569f))), vec3(0f), vec3(1f));
        color_10[0u] = _e163.x;
        color_10[1u] = _e163.y;
        color_10[2u] = _e163.z;
    }
    let _e170 = color_10;
    let _e171 = polygonRecord_1;
    param_208 = _e171;
    let _e172 = clipSample_u0028_f1_u003b((&param_208));
    fragColor = (_e170 * _e172);
    let _e174 = fragColor;
    param_209 = _e174;
    let _e175 = preblendOutput_u0028_vf4_u003b((&param_209));
    fragColor = _e175;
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
