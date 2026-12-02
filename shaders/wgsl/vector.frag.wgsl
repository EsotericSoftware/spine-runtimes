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
    let _e75 = (*uv);
    let _e76 = textureSampleLevel(s_image, s_sampler, _e75, 0f);
    return _e76;
}

fn window_u0028_() -> vec2<f32> {
    let _e72 = v_position_1;
    let _e75 = v_position_1[2u];
    let _e79 = unnamed.u_viewport;
    let _e83 = unnamed.u_viewport;
    return (((_e72.xy / vec2(_e75)) * _e79.zw) + _e83.xy);
}

fn fetch_u0028_f1_u003b(texel: ptr<function, f32>) -> vec4<f32> {
    var t: i32;

    let _e74 = (*texel);
    t = i32(_e74);
    let _e76 = t;
    let _e78 = t;
    let _e82 = textureLoad(u_data_image, vec2<i32>((_e76 & 255i), (_e78 >> bitcast<u32>(8i))), 0i);
    return _e82;
}

fn clipSample_u0028_f1_u003b(record: ptr<function, f32>) -> f32 {
    var mapping: vec4<f32>;
    var param: f32;
    var param_1: vec2<f32>;
    var param_2: vec2<f32>;

    let _e77 = (*record);
    if (_e77 >= 0f) {
        let _e79 = (*record);
        param = _e79;
        let _e80 = fetch_u0028_f1_u003b((&param));
        mapping = _e80;
        let _e81 = window_u0028_();
        let _e82 = mapping;
        let _e85 = mapping;
        param_1 = ((_e81 * _e82.xy) + _e85.zw);
        let _e88 = sample0_u0028_s21_u003b_vf2_u003b(u_clip_image, u_clip_sampler, (&param_1));
        return _e88.x;
    }
    let _e92 = unnamed.u_flags[3u];
    if (_e92 != 0f) {
        let _e94 = window_u0028_();
        let _e96 = unnamed.u_clipMap;
        let _e100 = unnamed.u_clipMap;
        param_2 = ((_e94 * _e96.xy) + _e100.zw);
        let _e103 = sample0_u0028_s21_u003b_vf2_u003b(u_clip_image, u_clip_sampler, (&param_2));
        return _e103.x;
    }
    return 1f;
}

fn dither_u0028_vf2_u003b(p: ptr<function, vec2<f32>>) -> f32 {
    let _e73 = (*p);
    return (fract((52.982918f * fract(dot(_e73, vec2<f32>(0.06711056f, 0.00583715f))))) - 0.5f);
}

fn spinePreblend_u0028_vf4_u003b_f1_u003b(color: ptr<function, vec4<f32>>, preblend: ptr<function, f32>) -> vec4<f32> {
    let _e74 = (*preblend);
    if (_e74 == 4f) {
        let _e77 = (*color)[3u];
        let _e80 = (*color);
        let _e83 = (_e80.xyz + vec3(((1f - _e77) * 0.5f)));
        (*color)[0u] = _e83.x;
        (*color)[1u] = _e83.y;
        (*color)[2u] = _e83.z;
    } else {
        let _e90 = (*preblend);
        if (_e90 == 3f) {
            let _e93 = (*color)[3u];
            let _e94 = (*color);
            let _e97 = (vec3(_e93) - _e94.xyz);
            (*color)[0u] = _e97.x;
            (*color)[1u] = _e97.y;
            (*color)[2u] = _e97.z;
        } else {
            let _e104 = (*preblend);
            if (_e104 == 2f) {
                let _e107 = (*color)[3u];
                let _e109 = (*color);
                let _e112 = (_e109.xyz + vec3((1f - _e107)));
                (*color)[0u] = _e112.x;
                (*color)[1u] = _e112.y;
                (*color)[2u] = _e112.z;
            }
        }
    }
    let _e119 = (*color);
    return _e119;
}

fn preblendOutput_u0028_vf4_u003b(color_1: ptr<function, vec4<f32>>) -> vec4<f32> {
    var param_3: vec4<f32>;
    var param_4: f32;

    let _e75 = (*color_1);
    param_3 = _e75;
    let _e78 = unnamed.u_flags[1u];
    param_4 = _e78;
    let _e79 = spinePreblend_u0028_vf4_u003b_f1_u003b((&param_3), (&param_4));
    return _e79;
}

fn clipRemap_u0028_f1_u003b_f1_u003b(c: ptr<function, f32>, perPixel: ptr<function, f32>) -> f32 {
    let _e74 = (*c);
    let _e77 = unnamed.u_clipMap[0u];
    let _e81 = unnamed.u_clipMap[1u];
    let _e82 = (*perPixel);
    let _e83 = (*c);
    let _e84 = (*c);
    return clamp((((_e74 - _e77) / max(_e81, min(_e82, (2f * min(_e83, (1f - _e84)))))) + 0.5f), 0f, 1f);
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

    let _e95 = unnamed.u_clipMap[3u];
    inverse = ((_e95 - (floor((_e95 / 2f)) * 2f)) == 1f);
    let _e101 = inverse;
    none = select(0f, 1f, _e101);
    let _e103 = inverse;
    if _e103 {
        let _e104 = (*alpha);
        let _e105 = (*value);
        local = (_e104 - _e105);
    } else {
        let _e107 = (*value);
        local = _e107;
    }
    let _e108 = local;
    let _e109 = (*alpha);
    let _e111 = none;
    let _e112 = none;
    c_1 = (vec2(_e108) + (vec2<f32>(_e111, (1f - _e112)) * (1f - _e109)));
    let _e118 = c_1;
    let _e119 = dpdx(_e118);
    dx = _e119;
    let _e120 = c_1;
    let _e121 = dpdy(_e120);
    dy = _e121;
    let _e122 = dx;
    let _e123 = dx;
    let _e125 = dy;
    let _e126 = dy;
    perPixel_1 = sqrt(((_e122 * _e123) + (_e125 * _e126)));
    let _e131 = c_1[0u];
    param_5 = _e131;
    let _e133 = perPixel_1[0u];
    param_6 = _e133;
    let _e134 = clipRemap_u0028_f1_u003b_f1_u003b((&param_5), (&param_6));
    over = _e134;
    let _e136 = c_1[1u];
    param_7 = _e136;
    let _e138 = perPixel_1[1u];
    param_8 = _e138;
    let _e139 = clipRemap_u0028_f1_u003b_f1_u003b((&param_7), (&param_8));
    full = _e139;
    let _e142 = unnamed.u_clipMap[2u];
    background = _e142;
    let _e143 = none;
    param_9 = (1f - _e143);
    param_10 = 0f;
    let _e145 = clipRemap_u0028_f1_u003b_f1_u003b((&param_9), (&param_10));
    let _e146 = background;
    range = (_e145 - _e146);
    let _e148 = range;
    if (_e148 != 0f) {
        let _e150 = full;
        let _e151 = over;
        let _e153 = range;
        local_1 = min((1f - ((_e150 - _e151) / _e153)), 1f);
    } else {
        local_1 = 0f;
    }
    let _e157 = local_1;
    a = _e157;
    let _e158 = over;
    let _e159 = a;
    let _e161 = background;
    let _e164 = vec3((_e158 - ((1f - _e159) * _e161)));
    let _e165 = a;
    return vec4<f32>(_e164.x, _e164.y, _e164.z, _e165);
}

fn clipLuminance_u0028_vf4_u003b(color_2: ptr<function, vec4<f32>>) -> f32 {
    let _e73 = (*color_2);
    return dot(_e73.xyz, vec3<f32>(0.2125f, 0.7154f, 0.0721f));
}

fn coverageOutput_u0028_vf4_u003b(color_3: ptr<function, vec4<f32>>) -> vec4<f32> {
    var value_1: f32;
    var param_11: vec4<f32>;
    var param_12: f32;
    var param_13: f32;
    var local_2: f32;

    let _e79 = (*color_3)[3u];
    value_1 = _e79;
    let _e82 = unnamed.u_flags[2u];
    if (_e82 >= 2f) {
        let _e84 = (*color_3);
        param_11 = _e84;
        let _e85 = clipLuminance_u0028_vf4_u003b((&param_11));
        value_1 = _e85;
    }
    let _e88 = unnamed.u_clipMap[1u];
    if (_e88 > 0f) {
        let _e90 = value_1;
        param_12 = _e90;
        let _e92 = (*color_3)[3u];
        param_13 = _e92;
        let _e93 = remapSource_u0028_f1_u003b_f1_u003b((&param_12), (&param_13));
        return _e93;
    }
    let _e96 = unnamed.u_flags[2u];
    if (_e96 == 1f) {
        let _e99 = (*color_3)[3u];
        return vec4(_e99);
    }
    let _e103 = unnamed.u_flags[2u];
    if (_e103 == 3f) {
        let _e106 = (*color_3)[3u];
        let _e107 = value_1;
        local_2 = (_e106 - _e107);
    } else {
        let _e109 = value_1;
        local_2 = _e109;
    }
    let _e110 = local_2;
    let _e111 = vec3(_e110);
    let _e113 = (*color_3)[3u];
    return vec4<f32>(_e111.x, _e111.y, _e111.z, _e113);
}

fn tileNone_u0028_f1_u003b_f1_u003b_b1_u003b(t_1: ptr<function, f32>, fw: ptr<function, f32>, radial: ptr<function, bool>) -> f32 {
    var h: f32;
    var cover: f32;
    var local_3: f32;

    let _e78 = (*fw);
    if (_e78 <= 0f) {
        return 0f;
    }
    let _e80 = (*fw);
    h = (_e80 * 0.5f);
    let _e82 = (*t_1);
    let _e83 = h;
    let _e86 = (*t_1);
    let _e87 = h;
    let _e89 = (*radial);
    let _e93 = (*fw);
    cover = clamp(((min((_e82 + _e83), 1f) - max((_e86 - _e87), select(0f, -1f, _e89))) / _e93), 0f, 1f);
    if true {
        let _e96 = cover;
        local_3 = _e96;
    } else {
        let _e97 = cover;
        local_3 = step(0.5f, _e97);
    }
    let _e99 = local_3;
    return _e99;
}

fn paintSample_u0028_vf2_u003b_vf2_u003b_vf2_u003b(uv_1: ptr<function, vec2<f32>>, uvdx: ptr<function, vec2<f32>>, uvdy: ptr<function, vec2<f32>>) -> vec4<f32> {
    let _e75 = (*uv_1);
    let _e76 = (*uvdx);
    let _e77 = (*uvdy);
    let _e78 = textureSampleGrad(u_paint_image, u_paint_sampler, _e75, _e76, _e77);
    return _e78;
}

fn tile_u0028_f1_u003b_f1_u003b(t_2: ptr<function, f32>, mode: ptr<function, f32>) -> f32 {
    let _e74 = (*mode);
    if (_e74 == 2f) {
        let _e76 = (*t_2);
        let _e77 = (*t_2);
        return (1f - abs(((_e76 - (2f * floor((_e77 * 0.5f)))) - 1f)));
    }
    let _e85 = (*mode);
    if (_e85 == 1f) {
        let _e87 = (*t_2);
        return fract(_e87);
    }
    let _e89 = (*t_2);
    return clamp(_e89, 0f, 1f);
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
    var param_25: bool;
    var param_26: f32;
    var param_27: f32;
    var param_28: bool;

    let _e104 = (*record_1);
    param_14 = (_e104 + 2f);
    let _e106 = fetch_u0028_f1_u003b((&param_14));
    r2_ = _e106;
    let _e108 = (*r1_)[1u];
    type_23 = _e108;
    let _e109 = type_23;
    if (_e109 == 6f) {
        let _e111 = window_u0028_();
        local_4 = _e111;
    } else {
        let _e112 = (*p_1);
        local_4 = _e112;
    }
    let _e113 = local_4;
    at = _e113;
    let _e115 = (*r1_)[0u];
    tileY = floor((_e115 * 0.25f));
    let _e119 = (*r1_)[0u];
    let _e120 = tileY;
    tileX = (_e119 - (_e120 * 4f));
    let _e123 = (*r0_);
    let _e125 = at;
    let _e128 = r2_[2u];
    let _e130 = (*r0_);
    let _e132 = at;
    let _e135 = r2_[3u];
    st = vec2<f32>((dot(_e123.xy, _e125) + _e128), (dot(_e130.zw, _e132) + _e135));
    let _e138 = (*r1_);
    let _e141 = st[0u];
    param_15 = _e141;
    let _e142 = tileX;
    param_16 = _e142;
    let _e143 = tile_u0028_f1_u003b_f1_u003b((&param_15), (&param_16));
    let _e145 = st[1u];
    param_17 = _e145;
    let _e146 = tileY;
    param_18 = _e146;
    let _e147 = tile_u0028_f1_u003b_f1_u003b((&param_17), (&param_18));
    let _e149 = r2_;
    uv_2 = (_e138.zw + (vec2<f32>(_e143, _e147) * _e149.xy));
    let _e153 = type_23;
    let _e155 = type_23;
    if ((_e153 == 5f) || (_e155 == 6f)) {
        let _e158 = uv_2;
        param_19 = _e158;
        let _e159 = sample0_u0028_s21_u003b_vf2_u003b(u_feather_image, u_feather_sampler, (&param_19));
        return vec4(_e159.x);
    }
    let _e162 = (*r0_);
    let _e164 = (*dpdx_);
    let _e166 = (*r0_);
    let _e168 = (*dpdx_);
    stdx = vec2<f32>(dot(_e162.xy, _e164), dot(_e166.zw, _e168));
    let _e171 = (*r0_);
    let _e173 = (*dpdy_);
    let _e175 = (*r0_);
    let _e177 = (*dpdy_);
    stdy = vec2<f32>(dot(_e171.xy, _e173), dot(_e175.zw, _e177));
    let _e180 = stdx;
    let _e181 = r2_;
    let _e184 = stdy;
    let _e185 = r2_;
    let _e188 = uv_2;
    param_20 = _e188;
    param_21 = (_e180 * _e181.xy);
    param_22 = (_e184 * _e185.xy);
    let _e189 = paintSample_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_20), (&param_21), (&param_22));
    color_4 = _e189;
    let _e192 = unnamed.u_flags[0u];
    if (_e192 == 2f) {
        let _e195 = color_4[3u];
        let _e196 = color_4;
        let _e198 = (_e196.xyz * _e195);
        color_4[0u] = _e198.x;
        color_4[1u] = _e198.y;
        color_4[2u] = _e198.z;
    }
    let _e205 = tileX;
    if (_e205 == 3f) {
        let _e208 = stdx[0u];
        let _e211 = stdy[0u];
        let _e215 = st[0u];
        param_23 = _e215;
        param_24 = (abs(_e208) + abs(_e211));
        param_25 = false;
        let _e216 = tileNone_u0028_f1_u003b_f1_u003b_b1_u003b((&param_23), (&param_24), (&param_25));
        let _e217 = color_4;
        color_4 = (_e217 * _e216);
    }
    let _e219 = tileY;
    if (_e219 == 3f) {
        let _e222 = stdx[1u];
        let _e225 = stdy[1u];
        let _e229 = st[1u];
        param_26 = _e229;
        param_27 = (abs(_e222) + abs(_e225));
        param_28 = false;
        let _e230 = tileNone_u0028_f1_u003b_f1_u003b_b1_u003b((&param_26), (&param_27), (&param_28));
        let _e231 = color_4;
        color_4 = (_e231 * _e230);
    }
    let _e233 = color_4;
    return _e233;
}

fn ramp_u0028_f1_u003b_f1_u003b_f1_u003b(t_3: ptr<function, f32>, colors: ptr<function, f32>, transitions: ptr<function, f32>) -> vec4<f32> {
    var color_5: vec4<f32>;
    var param_29: f32;
    var n: i32;
    var stop: f32;
    var i: i32;
    var s: vec4<f32>;
    var param_30: f32;
    var param_31: f32;

    let _e83 = (*colors);
    param_29 = _e83;
    let _e84 = fetch_u0028_f1_u003b((&param_29));
    color_5 = _e84;
    let _e85 = (*transitions);
    n = i32(_e85);
    let _e87 = (*colors);
    stop = (_e87 + 1f);
    i = 0i;
    loop {
        let _e89 = i;
        if (_e89 < 15i) {
            let _e91 = i;
            let _e92 = n;
            if (_e91 >= _e92) {
                break;
            }
            let _e94 = stop;
            param_30 = _e94;
            let _e95 = fetch_u0028_f1_u003b((&param_30));
            s = _e95;
            let _e96 = (*t_3);
            let _e98 = s[0u];
            if (_e96 <= _e98) {
                break;
            }
            let _e100 = stop;
            param_31 = (_e100 + 1f);
            let _e102 = fetch_u0028_f1_u003b((&param_31));
            let _e103 = (*t_3);
            let _e105 = s[0u];
            let _e108 = s[1u];
            let _e112 = color_5;
            color_5 = (_e112 + (_e102 * min(((_e103 - _e105) * _e108), 1f)));
            let _e114 = stop;
            stop = (_e114 + 2f);
            continue;
        } else {
            break;
        }
        continuing {
            let _e116 = i;
            i = (_e116 + 1i);
        }
    }
    let _e118 = color_5;
    return _e118;
}

fn atan2Fast_u0028_f1_u003b_f1_u003b(y: ptr<function, f32>, x: ptr<function, f32>) -> f32 {
    var ax: f32;
    var ay: f32;
    var z: f32;
    var a_1: f32;
    var local_5: f32;

    let _e79 = (*x);
    ax = abs(_e79);
    let _e81 = (*y);
    ay = abs(_e81);
    let _e83 = ax;
    let _e84 = ay;
    let _e86 = ax;
    let _e87 = ay;
    z = (min(_e83, _e84) / max(max(_e86, _e87), 0.00000000000000000001f));
    let _e91 = z;
    let _e94 = z;
    a_1 = ((1.0584795f - (0.2730814f * _e91)) * _e94);
    let _e96 = ay;
    let _e97 = ax;
    if (_e96 > _e97) {
        let _e99 = a_1;
        a_1 = (1.5707964f - _e99);
    }
    let _e101 = (*x);
    if (_e101 < 0f) {
        let _e103 = a_1;
        a_1 = (3.1415927f - _e103);
    }
    let _e105 = (*y);
    if (_e105 < 0f) {
        let _e107 = a_1;
        local_5 = -(_e107);
    } else {
        let _e109 = a_1;
        local_5 = _e109;
    }
    let _e110 = local_5;
    return _e110;
}

fn det_u0028_vf2_u003b_vf2_u003b(a_2: ptr<function, vec2<f32>>, b: ptr<function, vec2<f32>>) -> f32 {
    let _e75 = (*a_2)[0u];
    let _e77 = (*b)[1u];
    let _e80 = (*b)[0u];
    let _e82 = (*a_2)[1u];
    return ((_e75 * _e77) - (_e80 * _e82));
}

fn paint_u0028_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_b1_u003b(record_2: ptr<function, f32>, p_2: ptr<function, vec2<f32>>, dpdx_1: ptr<function, vec2<f32>>, dpdy_1: ptr<function, vec2<f32>>, gradient: ptr<function, bool>) -> vec4<f32> {
    var r0_1: vec4<f32>;
    var param_32: f32;
    var r1_1: vec4<f32>;
    var param_33: f32;
    var color_6: vec4<f32>;
    var type_24: f32;
    var colors_1: f32;
    var cover_1: f32;
    var none_1: bool;
    var t_4: f32;
    var param_34: f32;
    var param_35: f32;
    var param_36: bool;
    var d: vec2<f32>;
    var d2_: f32;
    var dt: vec2<f32>;
    var local_6: vec2<f32>;
    var param_37: f32;
    var param_38: f32;
    var param_39: bool;
    var d_1: vec2<f32>;
    var param_40: vec2<f32>;
    var param_41: vec2<f32>;
    var param_42: f32;
    var param_43: f32;
    var focal: vec4<f32>;
    var param_44: f32;
    var d_2: vec2<f32>;
    var de: f32;
    var root: f32;
    var dt_1: vec2<f32>;
    var param_45: f32;
    var param_46: f32;
    var param_47: bool;
    var param_48: f32;
    var param_49: f32;
    var param_50: f32;
    var param_51: f32;
    var param_52: f32;
    var param_53: f32;
    var param_54: f32;
    var param_55: f32;
    var param_56: vec4<f32>;
    var param_57: vec4<f32>;
    var param_58: vec2<f32>;
    var param_59: vec2<f32>;
    var param_60: vec2<f32>;

    let _e124 = (*record_2);
    param_32 = _e124;
    let _e125 = fetch_u0028_f1_u003b((&param_32));
    r0_1 = _e125;
    let _e126 = (*record_2);
    param_33 = (_e126 + 1f);
    let _e128 = fetch_u0028_f1_u003b((&param_33));
    r1_1 = _e128;
    color_6 = vec4<f32>(1f, 1f, 1f, 1f);
    let _e130 = r1_1[1u];
    type_24 = _e130;
    let _e131 = type_24;
    if (_e131 < 4f) {
        (*gradient) = true;
        let _e133 = (*record_2);
        colors_1 = (_e133 + 2f);
        cover_1 = 1f;
        let _e136 = r1_1[2u];
        none_1 = (_e136 == 3f);
        let _e138 = type_24;
        if (_e138 == 0f) {
            let _e140 = (*p_2);
            let _e141 = r0_1;
            let _e144 = r0_1;
            t_4 = dot((_e140 - _e141.xy), _e144.zw);
            let _e147 = none_1;
            if _e147 {
                let _e148 = r0_1;
                let _e150 = (*dpdx_1);
                let _e153 = r0_1;
                let _e155 = (*dpdy_1);
                let _e159 = t_4;
                param_34 = _e159;
                param_35 = (abs(dot(_e148.zw, _e150)) + abs(dot(_e153.zw, _e155)));
                param_36 = false;
                let _e160 = tileNone_u0028_f1_u003b_f1_u003b_b1_u003b((&param_34), (&param_35), (&param_36));
                cover_1 = _e160;
            }
        } else {
            let _e161 = type_24;
            if (_e161 == 1f) {
                let _e163 = (*p_2);
                let _e164 = r0_1;
                d = (_e163 - _e164.xy);
                let _e167 = d;
                let _e170 = r0_1[2u];
                t_4 = (length(_e167) * _e170);
                let _e172 = none_1;
                if _e172 {
                    let _e173 = d;
                    let _e174 = d;
                    d2_ = dot(_e173, _e174);
                    let _e176 = d2_;
                    if (_e176 > 0f) {
                        let _e178 = d;
                        let _e180 = r0_1[2u];
                        let _e181 = d2_;
                        local_6 = (_e178 * (_e180 * inverseSqrt(_e181)));
                    } else {
                        let _e186 = r0_1[2u];
                        local_6 = vec2<f32>(_e186, 0f);
                    }
                    let _e188 = local_6;
                    dt = _e188;
                    let _e189 = dt;
                    let _e190 = (*dpdx_1);
                    let _e193 = dt;
                    let _e194 = (*dpdy_1);
                    let _e198 = t_4;
                    param_37 = _e198;
                    param_38 = (abs(dot(_e189, _e190)) + abs(dot(_e193, _e194)));
                    param_39 = true;
                    let _e199 = tileNone_u0028_f1_u003b_f1_u003b_b1_u003b((&param_37), (&param_38), (&param_39));
                    cover_1 = _e199;
                }
            } else {
                let _e200 = type_24;
                if (_e200 == 3f) {
                    let _e202 = (*p_2);
                    let _e203 = r0_1;
                    d_1 = (_e202 - _e203.xy);
                    let _e206 = r0_1;
                    param_40 = _e206.zw;
                    let _e208 = d_1;
                    param_41 = _e208;
                    let _e209 = det_u0028_vf2_u003b_vf2_u003b((&param_40), (&param_41));
                    let _e210 = r0_1;
                    let _e212 = d_1;
                    param_42 = _e209;
                    param_43 = dot(_e210.zw, _e212);
                    let _e214 = atan2Fast_u0028_f1_u003b_f1_u003b((&param_42), (&param_43));
                    t_4 = fract((_e214 * 0.15915494f));
                } else {
                    let _e217 = colors_1;
                    param_44 = _e217;
                    let _e218 = fetch_u0028_f1_u003b((&param_44));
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
                    t_4 = ((_e243 - _e244) * _e247);
                    let _e249 = none_1;
                    if _e249 {
                        let _e250 = de;
                        let _e251 = focal;
                        let _e255 = focal[3u];
                        let _e256 = d_2;
                        let _e259 = root;
                        let _e263 = focal;
                        let _e267 = focal[2u];
                        let _e269 = r0_1[2u];
                        dt_1 = (((((_e251.xy * _e250) + (_e256 * _e255)) / vec2(max(_e259, 0.00000000000000000001f))) - _e263.xy) * (_e267 * _e269));
                        let _e272 = dt_1;
                        let _e273 = (*dpdx_1);
                        let _e276 = dt_1;
                        let _e277 = (*dpdy_1);
                        let _e281 = t_4;
                        param_45 = _e281;
                        param_46 = (abs(dot(_e272, _e273)) + abs(dot(_e276, _e277)));
                        param_47 = true;
                        let _e282 = tileNone_u0028_f1_u003b_f1_u003b_b1_u003b((&param_45), (&param_46), (&param_47));
                        cover_1 = _e282;
                    }
                }
            }
        }
        let _e283 = t_4;
        param_48 = _e283;
        let _e285 = r1_1[2u];
        param_49 = _e285;
        let _e286 = tile_u0028_f1_u003b_f1_u003b((&param_48), (&param_49));
        param_50 = _e286;
        let _e287 = colors_1;
        param_51 = _e287;
        let _e289 = r1_1[0u];
        param_52 = _e289;
        let _e290 = ramp_u0028_f1_u003b_f1_u003b_f1_u003b((&param_50), (&param_51), (&param_52));
        color_6 = _e290;
        let _e291 = none_1;
        if _e291 {
            let _e292 = cover_1;
            let _e293 = color_6;
            color_6 = (_e293 * _e292);
        }
        let _e296 = r1_1[3u];
        if (_e296 == 0f) {
            let _e298 = color_6;
            return _e298;
        }
        let _e300 = r1_1[3u];
        let _e301 = (*record_2);
        (*record_2) = (_e301 + _e300);
        let _e303 = (*record_2);
        param_53 = _e303;
        let _e304 = fetch_u0028_f1_u003b((&param_53));
        r0_1 = _e304;
        let _e305 = (*record_2);
        param_54 = (_e305 + 1f);
        let _e307 = fetch_u0028_f1_u003b((&param_54));
        r1_1 = _e307;
    }
    let _e308 = color_6;
    let _e309 = (*record_2);
    param_55 = _e309;
    let _e310 = r0_1;
    param_56 = _e310;
    let _e311 = r1_1;
    param_57 = _e311;
    let _e312 = (*p_2);
    param_58 = _e312;
    let _e313 = (*dpdx_1);
    param_59 = _e313;
    let _e314 = (*dpdy_1);
    param_60 = _e314;
    let _e315 = sampled_u0028_f1_u003b_vf4_u003b_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b((&param_55), (&param_56), (&param_57), (&param_58), (&param_59), (&param_60));
    return (_e308 * _e315);
}

fn crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b(winding: ptr<function, f32>, crossWeight: ptr<function, f32>, dist2_: ptr<function, f32>, near: ptr<function, vec2<f32>>, dpdx_2: ptr<function, vec2<f32>>, dpdy_2: ptr<function, vec2<f32>>, aaScale: ptr<function, f32>) -> f32 {
    var cover_2: f32;
    var invDist: f32;
    var dist: f32;
    var aa: f32;
    var local_7: f32;

    let _e84 = (*winding);
    cover_2 = abs(_e84);
    let _e86 = cover_2;
    if (_e86 >= 1f) {
        return 1f;
    }
    if false {
        let _e88 = cover_2;
        return _e88;
    }
    let _e89 = (*dist2_);
    invDist = inverseSqrt(max(_e89, 0.000000000000000000000000000001f));
    let _e92 = (*dist2_);
    let _e93 = invDist;
    dist = (_e92 * _e93);
    let _e95 = (*near);
    let _e96 = (*dpdx_2);
    let _e99 = (*near);
    let _e100 = (*dpdy_2);
    let _e104 = invDist;
    let _e106 = (*aaScale);
    aa = max((((abs(dot(_e95, _e96)) + abs(dot(_e99, _e100))) * _e104) * _e106), 0.00000000000000000001f);
    let _e109 = cover_2;
    if (_e109 > 0.5f) {
        let _e111 = dist;
        local_7 = -(_e111);
    } else {
        let _e113 = dist;
        local_7 = _e113;
    }
    let _e114 = local_7;
    let _e115 = aa;
    let _e119 = cover_2;
    let _e120 = (*crossWeight);
    return mix(clamp((0.5f - (_e114 / _e115)), 0f, 1f), _e119, _e120);
}

fn rootsX_u0028_vf2_u003b_vf2_u003b_vf2_u003b(p1_: ptr<function, vec2<f32>>, p2_: ptr<function, vec2<f32>>, p3_: ptr<function, vec2<f32>>) -> vec2<f32> {
    var a_3: vec2<f32>;
    var b_1: vec2<f32>;
    var t_5: vec2<f32>;
    var discriminant: f32;
    var root_1: f32;
    var q: f32;
    var local_8: f32;
    var local_9: vec2<f32>;

    let _e83 = (*p1_);
    let _e84 = (*p2_);
    let _e87 = (*p3_);
    a_3 = ((_e83 - (_e84 * 2f)) + _e87);
    let _e89 = (*p1_);
    let _e90 = (*p2_);
    b_1 = (_e89 - _e90);
    let _e93 = a_3[1u];
    let _e96 = b_1[1u];
    let _e99 = b_1[1u];
    let _e101 = a_3[1u];
    if (abs(_e93) < (0.004f * (abs(_e96) + abs((_e99 - _e101))))) {
        let _e108 = (*p1_)[1u];
        let _e111 = (*p3_)[1u];
        if ((_e108 < 0f) == (_e111 < 0f)) {
            return vec2<f32>(-1000000000f, -1000000000f);
        }
        let _e115 = (*p1_)[1u];
        let _e117 = (*p1_)[1u];
        let _e119 = (*p3_)[1u];
        t_5 = vec2((_e115 / (_e117 - _e119)));
    } else {
        let _e124 = b_1[1u];
        let _e126 = b_1[1u];
        let _e129 = a_3[1u];
        let _e131 = (*p1_)[1u];
        discriminant = ((_e124 * _e126) - (_e129 * _e131));
        let _e134 = discriminant;
        if (_e134 <= 0f) {
            let _e137 = b_1[1u];
            let _e139 = a_3[1u];
            t_5 = vec2((_e137 / _e139));
        } else {
            let _e142 = discriminant;
            root_1 = sqrt(_e142);
            let _e145 = b_1[1u];
            let _e147 = b_1[1u];
            if (_e147 < 0f) {
                let _e149 = root_1;
                local_8 = -(_e149);
            } else {
                let _e151 = root_1;
                local_8 = _e151;
            }
            let _e152 = local_8;
            q = (_e145 + _e152);
            let _e155 = b_1[1u];
            if (_e155 < 0f) {
                let _e157 = q;
                let _e159 = a_3[1u];
                let _e162 = (*p1_)[1u];
                let _e163 = q;
                local_9 = vec2<f32>((_e157 / _e159), (_e162 / _e163));
            } else {
                let _e167 = (*p1_)[1u];
                let _e168 = q;
                let _e170 = q;
                let _e172 = a_3[1u];
                local_9 = vec2<f32>((_e167 / _e168), (_e170 / _e172));
            }
            let _e175 = local_9;
            t_5 = _e175;
        }
    }
    let _e177 = a_3[0u];
    let _e178 = t_5;
    let _e181 = b_1[0u];
    let _e185 = t_5;
    let _e188 = (*p1_)[0u];
    return ((((_e178 * _e177) - vec2((_e181 * 2f))) * _e185) + vec2(_e188));
}

fn rootCode_u0028_f1_u003b_f1_u003b_f1_u003b(y1_: ptr<function, f32>, y2_: ptr<function, f32>, y3_: ptr<function, f32>) -> vec2<f32> {
    var code: i32;

    let _e76 = (*y1_);
    let _e79 = (*y2_);
    let _e83 = (*y3_);
    code = (11892i >> bitcast<u32>(((select(0i, 1i, (_e76 < 0f)) | select(0i, 2i, (_e79 < 0f))) | select(0i, 4i, (_e83 < 0f)))));
    let _e89 = code;
    let _e93 = code;
    return vec2<f32>(select(0f, 1f, ((_e89 & 1i) != 0i)), select(0f, 1f, ((_e93 & 256i) != 0i)));
}

fn crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b(a_4: ptr<function, vec2<f32>>, b_2: ptr<function, vec2<f32>>, c_2: ptr<function, vec2<f32>>, invAaX: ptr<function, f32>, winding_1: ptr<function, f32>, crossWeight_1: ptr<function, f32>) {
    var code_1: vec2<f32>;
    var param_61: f32;
    var param_62: f32;
    var param_63: f32;
    var x_1: vec2<f32>;
    var param_64: vec2<f32>;
    var param_65: vec2<f32>;
    var param_66: vec2<f32>;

    let _e87 = (*a_4)[1u];
    param_61 = _e87;
    let _e89 = (*b_2)[1u];
    param_62 = _e89;
    let _e91 = (*c_2)[1u];
    param_63 = _e91;
    let _e92 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_61), (&param_62), (&param_63));
    code_1 = _e92;
    let _e94 = code_1[0u];
    let _e96 = code_1[1u];
    if ((_e94 + _e96) == 0f) {
        return;
    }
    let _e99 = (*a_4);
    param_64 = _e99;
    let _e100 = (*b_2);
    param_65 = _e100;
    let _e101 = (*c_2);
    param_66 = _e101;
    let _e102 = rootsX_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_64), (&param_65), (&param_66));
    let _e103 = (*invAaX);
    x_1 = (_e102 * _e103);
    let _e106 = code_1[0u];
    if (_e106 > 0f) {
        let _e109 = x_1[0u];
        let _e112 = (*winding_1);
        (*winding_1) = (_e112 + clamp((_e109 + 0.5f), 0f, 1f));
        if true {
            let _e114 = (*crossWeight_1);
            let _e116 = x_1[0u];
            (*crossWeight_1) = max(_e114, clamp((1f - (abs(_e116) * 2f)), 0f, 1f));
        }
    }
    let _e123 = code_1[1u];
    if (_e123 > 0f) {
        let _e126 = x_1[1u];
        let _e129 = (*winding_1);
        (*winding_1) = (_e129 - clamp((_e126 + 0.5f), 0f, 1f));
        if true {
            let _e131 = (*crossWeight_1);
            let _e133 = x_1[1u];
            (*crossWeight_1) = max(_e131, clamp((1f - (abs(_e133) * 2f)), 0f, 1f));
        }
    }
    return;
}

fn nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b(b0_: ptr<function, vec2<f32>>, b1_: ptr<function, vec2<f32>>, b2_: ptr<function, vec2<f32>>, dist2_1: ptr<function, f32>, near_1: ptr<function, vec2<f32>>) {
    var leg: vec2<f32>;
    var chord: vec2<f32>;
    var chord2_: f32;
    var a_5: f32;
    var param_67: vec2<f32>;
    var param_68: vec2<f32>;
    var b_3: f32;
    var param_69: vec2<f32>;
    var param_70: vec2<f32>;
    var d_3: f32;
    var param_71: vec2<f32>;
    var param_72: vec2<f32>;
    var s_1: f32;
    var invChord2_: f32;
    var local_10: f32;
    var u: f32;
    var lambda: f32;
    var t_6: f32;
    var gradient_1: vec2<f32>;
    var gradient2_: f32;
    var b0p: vec2<f32>;
    var param_73: vec2<f32>;
    var param_74: vec2<f32>;
    var param_75: vec2<f32>;
    var param_76: vec2<f32>;
    var v: vec2<f32>;
    var d2_1: f32;

    let _e104 = (*b1_);
    let _e105 = (*b0_);
    leg = (_e104 - _e105);
    let _e107 = (*b2_);
    let _e108 = (*b0_);
    chord = (_e107 - _e108);
    let _e110 = chord;
    let _e111 = chord;
    chord2_ = dot(_e110, _e111);
    let _e113 = (*b0_);
    param_67 = _e113;
    let _e114 = (*b2_);
    param_68 = _e114;
    let _e115 = det_u0028_vf2_u003b_vf2_u003b((&param_67), (&param_68));
    a_5 = _e115;
    let _e116 = (*b1_);
    param_69 = _e116;
    let _e117 = (*b0_);
    param_70 = _e117;
    let _e118 = det_u0028_vf2_u003b_vf2_u003b((&param_69), (&param_70));
    b_3 = (2f * _e118);
    let _e120 = (*b2_);
    param_71 = _e120;
    let _e121 = (*b1_);
    param_72 = _e121;
    let _e122 = det_u0028_vf2_u003b_vf2_u003b((&param_71), (&param_72));
    d_3 = (2f * _e122);
    let _e124 = a_5;
    let _e126 = b_3;
    let _e128 = d_3;
    s_1 = (((2f * _e124) + _e126) + _e128);
    let _e130 = s_1;
    let _e131 = s_1;
    let _e133 = chord2_;
    let _e135 = chord2_;
    if ((_e130 * _e131) <= ((0.04f * _e133) * _e135)) {
        let _e138 = chord2_;
        if (_e138 > 0f) {
            let _e140 = chord2_;
            local_10 = (1f / _e140);
        } else {
            local_10 = 0f;
        }
        let _e142 = local_10;
        invChord2_ = _e142;
        let _e143 = (*b0_);
        let _e144 = chord;
        let _e147 = invChord2_;
        u = clamp((-(dot(_e143, _e144)) * _e147), 0f, 1f);
        let _e150 = leg;
        let _e151 = chord;
        let _e153 = invChord2_;
        lambda = (dot(_e150, _e151) * _e153);
        let _e155 = u;
        let _e156 = lambda;
        let _e157 = lambda;
        let _e158 = lambda;
        let _e160 = lambda;
        let _e163 = u;
        t_6 = clamp((_e155 / max((_e156 + sqrt(max(((_e157 * _e158) + ((1f - (2f * _e160)) * _e163)), 0f))), 0.00000000000000000001f)), 0f, 1f);
    } else {
        let _e172 = b_3;
        let _e173 = (*b2_);
        let _e174 = (*b1_);
        let _e177 = d_3;
        let _e178 = leg;
        let _e181 = a_5;
        let _e182 = chord;
        gradient_1 = (((((_e173 - _e174) * _e172) + (_e178 * _e177)) + (_e182 * _e181)) * 2f);
        let _e187 = gradient_1[1u];
        let _e189 = gradient_1[0u];
        gradient_1 = vec2<f32>(_e187, -(_e189));
        let _e192 = gradient_1;
        let _e193 = gradient_1;
        gradient2_ = dot(_e192, _e193);
        let _e195 = gradient2_;
        let _e196 = s_1;
        let _e198 = s_1;
        let _e200 = chord2_;
        if (_e195 < (((0.000001f * _e196) * _e198) * _e200)) {
            let _e203 = (*b0_);
            let _e204 = (*b0_);
            let _e206 = (*b2_);
            let _e207 = (*b2_);
            t_6 = select(1f, 0f, (dot(_e203, _e204) < dot(_e206, _e207)));
        } else {
            let _e211 = (*b0_);
            let _e212 = b_3;
            let _e213 = d_3;
            let _e215 = a_5;
            let _e216 = a_5;
            let _e219 = gradient_1;
            let _e221 = gradient2_;
            b0p = (_e211 + ((_e219 * ((_e212 * _e213) - (_e215 * _e216))) / vec2(_e221)));
            let _e225 = b0p;
            param_73 = _e225;
            let _e226 = chord;
            param_74 = _e226;
            let _e227 = det_u0028_vf2_u003b_vf2_u003b((&param_73), (&param_74));
            let _e228 = leg;
            param_75 = _e228;
            let _e229 = b0p;
            param_76 = _e229;
            let _e230 = det_u0028_vf2_u003b_vf2_u003b((&param_75), (&param_76));
            let _e233 = s_1;
            t_6 = clamp(((_e227 + (2f * _e230)) / _e233), 0f, 1f);
        }
    }
    let _e236 = (*b0_);
    let _e237 = leg;
    let _e239 = chord;
    let _e240 = leg;
    let _e243 = t_6;
    let _e246 = t_6;
    v = (_e236 + (((_e237 * 2f) + ((_e239 - (_e240 * 2f)) * _e243)) * _e246));
    let _e249 = v;
    let _e250 = v;
    d2_1 = dot(_e249, _e250);
    let _e252 = d2_1;
    let _e253 = (*dist2_1);
    if (_e252 < _e253) {
        let _e255 = d2_1;
        (*dist2_1) = _e255;
        let _e256 = v;
        (*near_1) = _e256;
    }
    return;
}

fn blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b(a_6: ptr<function, vec2<f32>>, b_4: ptr<function, vec2<f32>>, c_3: ptr<function, vec2<f32>>, y_1: ptr<function, f32>, interval: ptr<function, f32>, invRadius: ptr<function, f32>, winding_2: ptr<function, f32>) {
    var code_2: vec2<f32>;
    var param_77: f32;
    var param_78: f32;
    var param_79: f32;
    var u_1: f32;
    var weight: f32;
    var x_2: vec2<f32>;
    var param_80: vec2<f32>;
    var param_81: vec2<f32>;
    var param_82: vec2<f32>;

    let _e90 = (*a_6)[1u];
    let _e91 = (*y_1);
    let _e94 = (*b_4)[1u];
    let _e95 = (*y_1);
    let _e98 = (*c_3)[1u];
    let _e99 = (*y_1);
    param_77 = (_e90 - _e91);
    param_78 = (_e94 - _e95);
    param_79 = (_e98 - _e99);
    let _e101 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_77), (&param_78), (&param_79));
    code_2 = _e101;
    let _e103 = code_2[0u];
    let _e105 = code_2[1u];
    if ((_e103 + _e105) == 0f) {
        return;
    }
    let _e108 = (*y_1);
    let _e109 = (*invRadius);
    u_1 = (_e108 * _e109);
    let _e111 = u_1;
    let _e112 = u_1;
    let _e115 = (*interval);
    let _e117 = (*invRadius);
    weight = ((1f - (_e111 * _e112)) * ((0.375f * _e115) * _e117));
    let _e121 = (*a_6)[0u];
    let _e123 = (*a_6)[1u];
    let _e124 = (*y_1);
    let _e128 = (*b_4)[0u];
    let _e130 = (*b_4)[1u];
    let _e131 = (*y_1);
    let _e135 = (*c_3)[0u];
    let _e137 = (*c_3)[1u];
    let _e138 = (*y_1);
    param_80 = vec2<f32>(_e121, (_e123 - _e124));
    param_81 = vec2<f32>(_e128, (_e130 - _e131));
    param_82 = vec2<f32>(_e135, (_e137 - _e138));
    let _e141 = rootsX_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_80), (&param_81), (&param_82));
    let _e142 = (*invRadius);
    x_2 = (_e141 * _e142);
    let _e145 = code_2[0u];
    if (_e145 > 0f) {
        let _e147 = weight;
        let _e149 = x_2[0u];
        let _e152 = (*winding_2);
        (*winding_2) = (_e152 + (_e147 * smoothstep(-1f, 1f, _e149)));
    }
    let _e155 = code_2[1u];
    if (_e155 > 0f) {
        let _e157 = weight;
        let _e159 = x_2[1u];
        let _e162 = (*winding_2);
        (*winding_2) = (_e162 - (_e157 * smoothstep(-1f, 1f, _e159)));
    }
    return;
}

fn blurSegment_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b(a_7: ptr<function, vec2<f32>>, b_5: ptr<function, vec2<f32>>, c_4: ptr<function, vec2<f32>>, xSpan: ptr<function, f32>, radius: ptr<function, f32>, invRadius_1: ptr<function, f32>, winding_3: ptr<function, f32>) {
    var yMin: f32;
    var yMax: f32;
    var curve: f32;
    var tExtremum: f32;
    var local_11: f32;
    var yExtremum: f32;
    var local_12: f32;
    var ySpan: f32;
    var spans: f32;
    var spanLo: f32;
    var interval_1: f32;
    var i_1: i32;
    var y_2: f32;
    var param_83: vec2<f32>;
    var param_84: vec2<f32>;
    var param_85: vec2<f32>;
    var param_86: f32;
    var param_87: f32;
    var param_88: f32;
    var param_89: f32;
    var param_90: vec2<f32>;
    var param_91: vec2<f32>;
    var param_92: vec2<f32>;
    var param_93: f32;
    var param_94: f32;
    var param_95: f32;
    var param_96: f32;
    var tipLo: f32;
    var tip: f32;
    var param_97: vec2<f32>;
    var param_98: vec2<f32>;
    var param_99: vec2<f32>;
    var param_100: f32;
    var param_101: f32;
    var param_102: f32;
    var param_103: f32;
    var param_104: vec2<f32>;
    var param_105: vec2<f32>;
    var param_106: vec2<f32>;
    var param_107: f32;
    var param_108: f32;
    var param_109: f32;
    var param_110: f32;
    var phi_1025_: bool;

    let _e123 = (*a_7)[1u];
    let _e125 = (*c_4)[1u];
    yMin = min(_e123, _e125);
    let _e128 = (*a_7)[1u];
    let _e130 = (*c_4)[1u];
    yMax = max(_e128, _e130);
    let _e133 = (*a_7)[1u];
    let _e135 = (*b_5)[1u];
    let _e139 = (*c_4)[1u];
    curve = ((_e133 - (2f * _e135)) + _e139);
    let _e141 = curve;
    if (_e141 != 0f) {
        let _e144 = (*a_7)[1u];
        let _e146 = (*b_5)[1u];
        let _e148 = curve;
        local_11 = ((_e144 - _e146) / _e148);
    } else {
        local_11 = 0f;
    }
    let _e150 = local_11;
    tExtremum = _e150;
    let _e151 = tExtremum;
    let _e153 = tExtremum;
    if ((_e151 > 0f) && (_e153 < 1f)) {
        let _e156 = curve;
        let _e157 = tExtremum;
        let _e160 = (*b_5)[1u];
        let _e162 = (*a_7)[1u];
        let _e166 = tExtremum;
        let _e169 = (*a_7)[1u];
        local_12 = ((((_e156 * _e157) + (2f * (_e160 - _e162))) * _e166) + _e169);
    } else {
        let _e171 = yMax;
        local_12 = _e171;
    }
    let _e172 = local_12;
    yExtremum = _e172;
    let _e173 = yMax;
    let _e174 = yMin;
    ySpan = (_e173 - _e174);
    spans = 2f;
    if true {
        let _e176 = (*xSpan);
        let _e177 = ySpan;
        let _e178 = (*radius);
        let _e182 = ySpan;
        let _e186 = (*invRadius_1);
        spans = clamp(ceil(((((_e176 * min(_e177, (2f * _e178))) / max(_e182, 0.00000000000000000001f)) * 0.5f) * _e186)), 2f, 3f);
    }
    let _e190 = yMin;
    let _e191 = (*radius);
    spanLo = max(_e190, -(_e191));
    let _e194 = yMax;
    let _e195 = (*radius);
    let _e197 = spanLo;
    let _e199 = spans;
    interval_1 = ((min(_e194, _e195) - _e197) / _e199);
    let _e201 = interval_1;
    if (_e201 > 0f) {
        i_1 = 0i;
        loop {
            let _e203 = i_1;
            if (_e203 < 3i) {
                phi_1025_ = true;
                if true {
                    let _e205 = i_1;
                    let _e207 = spans;
                    phi_1025_ = (f32(_e205) >= _e207);
                }
                let _e210 = phi_1025_;
                if _e210 {
                    break;
                }
                let _e211 = spanLo;
                let _e212 = interval_1;
                let _e213 = i_1;
                y_2 = (_e211 + (_e212 * f32(_e213)));
                let _e217 = y_2;
                let _e218 = interval_1;
                let _e221 = (*a_7);
                param_83 = _e221;
                let _e222 = (*b_5);
                param_84 = _e222;
                let _e223 = (*c_4);
                param_85 = _e223;
                param_86 = (_e217 + (_e218 * 0.21132486f));
                let _e224 = interval_1;
                param_87 = _e224;
                let _e225 = (*invRadius_1);
                param_88 = _e225;
                let _e226 = (*winding_3);
                param_89 = _e226;
                blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_83), (&param_84), (&param_85), (&param_86), (&param_87), (&param_88), (&param_89));
                let _e227 = param_89;
                (*winding_3) = _e227;
                let _e228 = y_2;
                let _e229 = interval_1;
                let _e232 = (*a_7);
                param_90 = _e232;
                let _e233 = (*b_5);
                param_91 = _e233;
                let _e234 = (*c_4);
                param_92 = _e234;
                param_93 = (_e228 + (_e229 * 0.7886751f));
                let _e235 = interval_1;
                param_94 = _e235;
                let _e236 = (*invRadius_1);
                param_95 = _e236;
                let _e237 = (*winding_3);
                param_96 = _e237;
                blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_90), (&param_91), (&param_92), (&param_93), (&param_94), (&param_95), (&param_96));
                let _e238 = param_96;
                (*winding_3) = _e238;
                continue;
            } else {
                break;
            }
            continuing {
                let _e239 = i_1;
                i_1 = (_e239 + 1i);
            }
        }
    }
    let _e241 = yExtremum;
    let _e242 = yMax;
    let _e244 = (*radius);
    tipLo = max(min(_e241, _e242), -(_e244));
    let _e247 = yExtremum;
    let _e248 = yMin;
    let _e250 = (*radius);
    let _e252 = tipLo;
    tip = (min(max(_e247, _e248), _e250) - _e252);
    let _e254 = tip;
    if (_e254 > 0f) {
        let _e256 = tipLo;
        let _e257 = tip;
        let _e260 = (*a_7);
        param_97 = _e260;
        let _e261 = (*b_5);
        param_98 = _e261;
        let _e262 = (*c_4);
        param_99 = _e262;
        param_100 = (_e256 + (_e257 * 0.21132486f));
        let _e263 = tip;
        param_101 = _e263;
        let _e264 = (*invRadius_1);
        param_102 = _e264;
        let _e265 = (*winding_3);
        param_103 = _e265;
        blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_97), (&param_98), (&param_99), (&param_100), (&param_101), (&param_102), (&param_103));
        let _e266 = param_103;
        (*winding_3) = _e266;
        let _e267 = tipLo;
        let _e268 = tip;
        let _e271 = (*a_7);
        param_104 = _e271;
        let _e272 = (*b_5);
        param_105 = _e272;
        let _e273 = (*c_4);
        param_106 = _e273;
        param_107 = (_e267 + (_e268 * 0.7886751f));
        let _e274 = tip;
        param_108 = _e274;
        let _e275 = (*invRadius_1);
        param_109 = _e275;
        let _e276 = (*winding_3);
        param_110 = _e276;
        blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_104), (&param_105), (&param_106), (&param_107), (&param_108), (&param_109), (&param_110));
        let _e277 = param_110;
        (*winding_3) = _e277;
    }
    return;
}

fn wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b(y1_1: ptr<function, f32>, y2_1: ptr<function, f32>, y3_1: ptr<function, f32>) -> f32 {
    var code_3: vec2<f32>;
    var param_111: f32;
    var param_112: f32;
    var param_113: f32;

    let _e79 = (*y1_1);
    param_111 = _e79;
    let _e80 = (*y2_1);
    param_112 = _e80;
    let _e81 = (*y3_1);
    param_113 = _e81;
    let _e82 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_111), (&param_112), (&param_113));
    code_3 = _e82;
    let _e84 = code_3[0u];
    let _e86 = code_3[1u];
    return (_e84 - _e86);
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
    var local_13: f32;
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
    var param_114: f32;
    var lane: i32;
    var segment: f32;
    var ys: vec4<f32>;
    var param_115: f32;
    var ay_1: f32;
    var by: f32;
    var cy: f32;
    var xLo: f32;
    var param_116: f32;
    var param_117: f32;
    var param_118: f32;
    var param_119: f32;
    var param_120: f32;
    var param_121: f32;
    var xs: vec4<f32>;
    var param_122: f32;
    var xHi: f32;
    var a_8: vec2<f32>;
    var b_6: vec2<f32>;
    var c_5: vec2<f32>;
    var param_123: vec2<f32>;
    var param_124: vec2<f32>;
    var param_125: vec2<f32>;
    var param_126: f32;
    var param_127: f32;
    var param_128: f32;
    var param_129: f32;
    var dx_1: f32;
    var param_130: vec2<f32>;
    var param_131: vec2<f32>;
    var param_132: vec2<f32>;
    var param_133: f32;
    var param_134: vec2<f32>;
    var param_135: vec2<f32>;
    var param_136: vec2<f32>;
    var param_137: vec2<f32>;
    var param_138: f32;
    var param_139: f32;
    var param_140: f32;
    var sa: vec2<f32>;
    var sb: vec2<f32>;
    var sc: vec2<f32>;
    var shapeLo: f32;
    var shapeHi: f32;
    var param_141: f32;
    var param_142: f32;
    var param_143: f32;
    var shapeDx: f32;
    var param_144: vec2<f32>;
    var param_145: vec2<f32>;
    var param_146: vec2<f32>;
    var param_147: f32;
    var param_148: vec2<f32>;
    var param_149: vec2<f32>;
    var param_150: vec2<f32>;
    var param_151: vec2<f32>;
    var param_152: f32;
    var param_153: f32;
    var param_154: f32;
    var fillAlpha: f32;
    var local_14: f32;
    var param_155: f32;
    var param_156: f32;
    var param_157: f32;
    var param_158: vec2<f32>;
    var param_159: vec2<f32>;
    var param_160: vec2<f32>;
    var param_161: f32;
    var alpha_1: f32;
    var local_15: f32;
    var shapeAlpha: f32;
    var param_162: f32;
    var param_163: f32;
    var param_164: f32;
    var param_165: vec2<f32>;
    var param_166: vec2<f32>;
    var param_167: vec2<f32>;
    var param_168: f32;
    var crispInner: f32;
    var shadow: f32;
    var local_16: f32;
    var phi_1208_: bool;
    var phi_1209_: bool;
    var phi_1452_: bool;

    let _e187 = (*dpdx_3);
    let _e189 = (*dpdy_3);
    footprint = (abs(_e187) + abs(_e189));
    let _e193 = footprint[0u];
    let _e195 = footprint[1u];
    footprintMax = max(_e193, _e195);
    let _e197 = footprintMax;
    let _e198 = (*aaScale_1);
    aa_1 = max((_e197 * _e198), 0.00000000000000000001f);
    let _e202 = footprint[0u];
    let _e203 = (*aaScale_1);
    invAaX_1 = (1f / max((_e202 * _e203), 0.00000000000000000001f));
    radius_1 = 0f;
    invRadius_2 = 0f;
    innerFade = 1f;
    inner = false;
    innerBlend = false;
    blur = false;
    let _e208 = (*feather)[0u];
    if (_e208 >= 0f) {
        let _e211 = (*feather)[0u];
        let _e212 = aa_1;
        radius_1 = max(_e211, (_e212 * 0.5f));
        let _e215 = radius_1;
        invRadius_2 = (1f / _e215);
        let _e218 = (*feather)[3u];
        inner = (_e218 > 0.5f);
        let _e220 = inner;
        if _e220 {
            let _e222 = (*feather)[0u];
            blur = (_e222 > 0f);
            let _e224 = blur;
            if _e224 {
                let _e226 = (*feather)[0u];
                let _e227 = footprintMax;
                innerFade = min((_e226 / max(_e227, 0.00000000000000000001f)), 1f);
                let _e231 = innerFade;
                let _e232 = (_e231 < 1f);
                phi_1209_ = _e232;
                if _e232 {
                    let _e234 = (*feather)[1u];
                    let _e235 = (_e234 != 0f);
                    phi_1208_ = _e235;
                    if !(_e235) {
                        let _e238 = (*feather)[2u];
                        phi_1208_ = (_e238 != 0f);
                    }
                    let _e241 = phi_1208_;
                    phi_1209_ = _e241;
                }
                let _e243 = phi_1209_;
                innerBlend = _e243;
            }
        } else {
            let _e245 = (*feather)[0u];
            let _e247 = footprint[0u];
            let _e249 = footprint[1u];
            blur = (_e245 > (min(_e247, _e249) * 0.5f));
        }
    }
    let _e253 = blur;
    let _e255 = innerBlend;
    crisp = (!(_e253) || _e255);
    let _e257 = aa_1;
    let _e258 = radius_1;
    let _e260 = inner;
    if _e260 {
        let _e262 = (*shapeShift)[0u];
        local_13 = abs(_e262);
    } else {
        local_13 = 0f;
    }
    let _e264 = local_13;
    window = ((_e257 + _e258) + _e264);
    dist2_2 = 100000000000000000000f;
    winding_4 = 0f;
    crossWeight_2 = 0f;
    blurWinding = 0f;
    shapeDist2_ = 100000000000000000000f;
    shapeWinding = 0f;
    shapeCrossWeight = 0f;
    near_2 = vec2<f32>(0f, 0f);
    shapeNear = vec2<f32>(0f, 0f);
    let _e267 = (*slab)[1u];
    count = i32(_e267);
    let _e270 = (*slab)[0u];
    indexTexel = _e270;
    i_2 = 0i;
    loop {
        let _e271 = i_2;
        if (_e271 < 256i) {
            let _e273 = i_2;
            let _e274 = count;
            if (_e273 >= _e274) {
                break;
            }
            let _e276 = indexTexel;
            param_114 = _e276;
            let _e277 = fetch_u0028_f1_u003b((&param_114));
            indices = _e277;
            let _e278 = indexTexel;
            indexTexel = (_e278 + 1f);
            lane = 0i;
            loop {
                let _e280 = lane;
                if (_e280 < 4i) {
                    let _e282 = i_2;
                    let _e283 = lane;
                    let _e285 = count;
                    if ((_e282 + _e283) >= _e285) {
                        break;
                    }
                    let _e288 = (*slab)[0u];
                    let _e290 = indices[0u];
                    segment = (_e288 - _e290);
                    let _e292 = indices;
                    indices = _e292.yzwx;
                    let _e294 = segment;
                    param_115 = _e294;
                    let _e295 = fetch_u0028_f1_u003b((&param_115));
                    ys = _e295;
                    let _e297 = ys[0u];
                    let _e299 = (*p_3)[1u];
                    ay_1 = (_e297 - _e299);
                    let _e302 = ys[1u];
                    let _e304 = (*p_3)[1u];
                    by = (_e302 - _e304);
                    let _e307 = ys[2u];
                    let _e309 = (*p_3)[1u];
                    cy = (_e307 - _e309);
                    let _e312 = ys[3u];
                    let _e314 = (*p_3)[0u];
                    xLo = (_e312 - _e314);
                    let _e316 = xLo;
                    let _e317 = window;
                    if (_e316 > _e317) {
                        let _e319 = blur;
                        if _e319 {
                            let _e320 = ay_1;
                            let _e321 = invRadius_2;
                            let _e324 = cy;
                            let _e325 = invRadius_2;
                            let _e329 = blurWinding;
                            blurWinding = (_e329 + (smoothstep(-1f, 1f, (_e320 * _e321)) - smoothstep(-1f, 1f, (_e324 * _e325))));
                        }
                        let _e331 = crisp;
                        if _e331 {
                            let _e332 = ay_1;
                            param_116 = _e332;
                            let _e333 = by;
                            param_117 = _e333;
                            let _e334 = cy;
                            param_118 = _e334;
                            let _e335 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_116), (&param_117), (&param_118));
                            let _e336 = winding_4;
                            winding_4 = (_e336 + _e335);
                        }
                        let _e338 = inner;
                        if _e338 {
                            let _e339 = ay_1;
                            let _e341 = (*shapeShift)[1u];
                            let _e343 = by;
                            let _e345 = (*shapeShift)[1u];
                            let _e347 = cy;
                            let _e349 = (*shapeShift)[1u];
                            param_119 = (_e339 + _e341);
                            param_120 = (_e343 + _e345);
                            param_121 = (_e347 + _e349);
                            let _e351 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_119), (&param_120), (&param_121));
                            let _e352 = shapeWinding;
                            shapeWinding = (_e352 + _e351);
                        }
                        continue;
                    }
                    let _e354 = segment;
                    param_122 = (_e354 + 1f);
                    let _e356 = fetch_u0028_f1_u003b((&param_122));
                    xs = _e356;
                    let _e358 = xs[3u];
                    let _e360 = (*p_3)[0u];
                    xHi = (_e358 - _e360);
                    let _e362 = xHi;
                    let _e363 = window;
                    if (_e362 < -(_e363)) {
                        continue;
                    }
                    let _e367 = xs[0u];
                    let _e369 = (*p_3)[0u];
                    let _e371 = ay_1;
                    a_8 = vec2<f32>((_e367 - _e369), _e371);
                    let _e374 = xs[1u];
                    let _e376 = (*p_3)[0u];
                    let _e378 = by;
                    b_6 = vec2<f32>((_e374 - _e376), _e378);
                    let _e381 = xs[2u];
                    let _e383 = (*p_3)[0u];
                    let _e385 = cy;
                    c_5 = vec2<f32>((_e381 - _e383), _e385);
                    let _e387 = blur;
                    if _e387 {
                        let _e388 = xHi;
                        let _e389 = xLo;
                        let _e391 = a_8;
                        param_123 = _e391;
                        let _e392 = b_6;
                        param_124 = _e392;
                        let _e393 = c_5;
                        param_125 = _e393;
                        param_126 = (_e388 - _e389);
                        let _e394 = radius_1;
                        param_127 = _e394;
                        let _e395 = invRadius_2;
                        param_128 = _e395;
                        let _e396 = blurWinding;
                        param_129 = _e396;
                        blurSegment_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_123), (&param_124), (&param_125), (&param_126), (&param_127), (&param_128), (&param_129));
                        let _e397 = param_129;
                        blurWinding = _e397;
                    }
                    let _e398 = crisp;
                    phi_1452_ = _e398;
                    if _e398 {
                        let _e399 = xHi;
                        let _e400 = aa_1;
                        phi_1452_ = (_e399 >= -(_e400));
                    }
                    let _e404 = phi_1452_;
                    if _e404 {
                        if true {
                            let _e405 = xLo;
                            let _e406 = xHi;
                            dx_1 = max(max(_e405, -(_e406)), 0f);
                            let _e410 = dx_1;
                            let _e411 = dx_1;
                            let _e413 = dist2_2;
                            if ((_e410 * _e411) < _e413) {
                                let _e415 = a_8;
                                param_130 = _e415;
                                let _e416 = b_6;
                                param_131 = _e416;
                                let _e417 = c_5;
                                param_132 = _e417;
                                let _e418 = dist2_2;
                                param_133 = _e418;
                                let _e419 = near_2;
                                param_134 = _e419;
                                nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b((&param_130), (&param_131), (&param_132), (&param_133), (&param_134));
                                let _e420 = param_133;
                                dist2_2 = _e420;
                                let _e421 = param_134;
                                near_2 = _e421;
                            }
                        }
                        let _e422 = a_8;
                        param_135 = _e422;
                        let _e423 = b_6;
                        param_136 = _e423;
                        let _e424 = c_5;
                        param_137 = _e424;
                        let _e425 = invAaX_1;
                        param_138 = _e425;
                        let _e426 = winding_4;
                        param_139 = _e426;
                        let _e427 = crossWeight_2;
                        param_140 = _e427;
                        crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b((&param_135), (&param_136), (&param_137), (&param_138), (&param_139), (&param_140));
                        let _e428 = param_139;
                        winding_4 = _e428;
                        let _e429 = param_140;
                        crossWeight_2 = _e429;
                    }
                    let _e430 = inner;
                    if _e430 {
                        let _e431 = a_8;
                        let _e432 = (*shapeShift);
                        sa = (_e431 + _e432);
                        let _e434 = b_6;
                        let _e435 = (*shapeShift);
                        sb = (_e434 + _e435);
                        let _e437 = c_5;
                        let _e438 = (*shapeShift);
                        sc = (_e437 + _e438);
                        let _e440 = xLo;
                        let _e442 = (*shapeShift)[0u];
                        shapeLo = (_e440 + _e442);
                        let _e444 = xHi;
                        let _e446 = (*shapeShift)[0u];
                        shapeHi = (_e444 + _e446);
                        let _e448 = shapeLo;
                        let _e449 = aa_1;
                        if (_e448 > _e449) {
                            let _e452 = sa[1u];
                            param_141 = _e452;
                            let _e454 = sb[1u];
                            param_142 = _e454;
                            let _e456 = sc[1u];
                            param_143 = _e456;
                            let _e457 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_141), (&param_142), (&param_143));
                            let _e458 = shapeWinding;
                            shapeWinding = (_e458 + _e457);
                        } else {
                            let _e460 = shapeHi;
                            let _e461 = aa_1;
                            if (_e460 >= -(_e461)) {
                                if true {
                                    let _e464 = shapeLo;
                                    let _e465 = shapeHi;
                                    shapeDx = max(max(_e464, -(_e465)), 0f);
                                    let _e469 = shapeDx;
                                    let _e470 = shapeDx;
                                    let _e472 = shapeDist2_;
                                    if ((_e469 * _e470) < _e472) {
                                        let _e474 = sa;
                                        param_144 = _e474;
                                        let _e475 = sb;
                                        param_145 = _e475;
                                        let _e476 = sc;
                                        param_146 = _e476;
                                        let _e477 = shapeDist2_;
                                        param_147 = _e477;
                                        let _e478 = shapeNear;
                                        param_148 = _e478;
                                        nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b((&param_144), (&param_145), (&param_146), (&param_147), (&param_148));
                                        let _e479 = param_147;
                                        shapeDist2_ = _e479;
                                        let _e480 = param_148;
                                        shapeNear = _e480;
                                    }
                                }
                                let _e481 = sa;
                                param_149 = _e481;
                                let _e482 = sb;
                                param_150 = _e482;
                                let _e483 = sc;
                                param_151 = _e483;
                                let _e484 = invAaX_1;
                                param_152 = _e484;
                                let _e485 = shapeWinding;
                                param_153 = _e485;
                                let _e486 = shapeCrossWeight;
                                param_154 = _e486;
                                crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b((&param_149), (&param_150), (&param_151), (&param_152), (&param_153), (&param_154));
                                let _e487 = param_153;
                                shapeWinding = _e487;
                                let _e488 = param_154;
                                shapeCrossWeight = _e488;
                            }
                        }
                    }
                    continue;
                } else {
                    break;
                }
                continuing {
                    let _e489 = lane;
                    lane = (_e489 + 1i);
                }
            }
            continue;
        } else {
            break;
        }
        continuing {
            let _e491 = i_2;
            i_2 = (_e491 + 4i);
        }
    }
    let _e493 = crisp;
    if _e493 {
        let _e494 = winding_4;
        param_155 = _e494;
        let _e495 = crossWeight_2;
        param_156 = _e495;
        let _e496 = dist2_2;
        param_157 = _e496;
        let _e497 = near_2;
        param_158 = _e497;
        let _e498 = (*dpdx_3);
        param_159 = _e498;
        let _e499 = (*dpdy_3);
        param_160 = _e499;
        let _e500 = (*aaScale_1);
        param_161 = _e500;
        let _e501 = crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b((&param_155), (&param_156), (&param_157), (&param_158), (&param_159), (&param_160), (&param_161));
        local_14 = _e501;
    } else {
        local_14 = 0f;
    }
    let _e502 = local_14;
    fillAlpha = _e502;
    let _e503 = blur;
    if _e503 {
        let _e504 = blurWinding;
        local_15 = min(abs(_e504), 1f);
    } else {
        let _e507 = fillAlpha;
        local_15 = _e507;
    }
    let _e508 = local_15;
    alpha_1 = _e508;
    let _e509 = inner;
    if !(_e509) {
        let _e511 = alpha_1;
        return _e511;
    }
    let _e512 = shapeWinding;
    param_162 = _e512;
    let _e513 = shapeCrossWeight;
    param_163 = _e513;
    let _e514 = shapeDist2_;
    param_164 = _e514;
    let _e515 = shapeNear;
    param_165 = _e515;
    let _e516 = (*dpdx_3);
    param_166 = _e516;
    let _e517 = (*dpdy_3);
    param_167 = _e517;
    let _e518 = (*aaScale_1);
    param_168 = _e518;
    let _e519 = crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b((&param_162), (&param_163), (&param_164), (&param_165), (&param_166), (&param_167), (&param_168));
    shapeAlpha = _e519;
    let _e520 = shapeAlpha;
    let _e521 = fillAlpha;
    crispInner = max((_e520 - _e521), 0f);
    let _e524 = blur;
    if !(_e524) {
        let _e526 = crispInner;
        return _e526;
    }
    let _e527 = alpha_1;
    let _e529 = shapeAlpha;
    shadow = ((1f - _e527) * _e529);
    let _e531 = innerBlend;
    if _e531 {
        let _e532 = crispInner;
        let _e533 = shadow;
        let _e534 = innerFade;
        local_16 = mix(_e532, _e533, _e534);
    } else {
        let _e536 = shadow;
        let _e537 = innerFade;
        local_16 = (_e536 * _e537);
    }
    let _e539 = local_16;
    return _e539;
}

fn shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b(slab_1: ptr<function, vec4<f32>>, dpdx_4: ptr<function, vec2<f32>>, dpdy_4: ptr<function, vec2<f32>>, covered: ptr<function, bool>, gradient_2: ptr<function, bool>, polygonRecord: ptr<function, f32>) -> vec4<f32> {
    var paintRecord: f32;
    var featherRecord: f32;
    var aaScale_2: f32;
    var dark: bool;
    var appearance: vec4<f32>;
    var param_169: f32;
    var polygonBits: f32;
    var feather_1: vec4<f32>;
    var local_17: vec4<f32>;
    var param_170: f32;
    var p_4: vec2<f32>;
    var alpha_2: f32;
    var param_171: vec4<f32>;
    var param_172: vec2<f32>;
    var param_173: vec2<f32>;
    var param_174: vec2<f32>;
    var param_175: vec2<f32>;
    var param_176: f32;
    var param_177: vec4<f32>;
    var color_7: vec4<f32>;
    var param_178: f32;
    var paintColor: vec4<f32>;
    var local_18: vec4<f32>;
    var param_179: f32;
    var param_180: vec2<f32>;
    var param_181: vec2<f32>;
    var param_182: vec2<f32>;
    var param_183: bool;
    var darkColor: vec4<f32>;
    var param_184: f32;
    var style: vec4<f32>;
    var param_185: f32;
    var param_186: vec2<f32>;

    paintRecord = -1f;
    featherRecord = -1f;
    aaScale_2 = 1f;
    dark = false;
    (*gradient_2) = false;
    (*polygonRecord) = -1f;
    let _e112 = (*slab_1)[3u];
    if (_e112 >= 0f) {
        let _e115 = (*slab_1)[3u];
        if (_e115 <= 1f) {
            let _e118 = (*slab_1)[3u];
            aaScale_2 = _e118;
        } else {
            let _e120 = (*slab_1)[3u];
            paintRecord = (_e120 - 2f);
        }
    } else {
        let _e123 = (*slab_1)[3u];
        if (_e123 <= -2f) {
            let _e126 = (*slab_1)[3u];
            featherRecord = (-(_e126) - 2f);
        } else {
            let _e130 = (*slab_1)[2u];
            param_169 = (_e130 + 1f);
            let _e132 = fetch_u0028_f1_u003b((&param_169));
            appearance = _e132;
            let _e134 = appearance[0u];
            paintRecord = _e134;
            let _e136 = appearance[1u];
            featherRecord = _e136;
            let _e138 = appearance[2u];
            aaScale_2 = _e138;
            let _e140 = appearance[3u];
            polygonBits = floor((_e140 * 0.5f));
            let _e144 = appearance[3u];
            let _e145 = polygonBits;
            dark = ((_e144 - (_e145 * 2f)) > 0.5f);
            let _e149 = polygonBits;
            (*polygonRecord) = (_e149 - 1f);
        }
    }
    let _e151 = featherRecord;
    if (_e151 >= 0f) {
        let _e153 = featherRecord;
        param_170 = _e153;
        let _e154 = fetch_u0028_f1_u003b((&param_170));
        local_17 = _e154;
    } else {
        local_17 = vec4<f32>(-1f, 0f, 0f, 0f);
    }
    let _e155 = local_17;
    feather_1 = _e155;
    let _e156 = v_local_1;
    let _e157 = feather_1;
    p_4 = (_e156 - _e157.yz);
    let _e160 = p_4;
    let _e161 = v_local_1;
    let _e163 = (*slab_1);
    param_171 = _e163;
    let _e164 = p_4;
    param_172 = _e164;
    param_173 = (_e160 - _e161);
    let _e165 = (*dpdx_4);
    param_174 = _e165;
    let _e166 = (*dpdy_4);
    param_175 = _e166;
    let _e167 = aaScale_2;
    param_176 = _e167;
    let _e168 = feather_1;
    param_177 = _e168;
    let _e169 = coverage_u0028_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf4_u003b((&param_171), (&param_172), (&param_173), (&param_174), (&param_175), (&param_176), (&param_177));
    alpha_2 = _e169;
    let _e170 = alpha_2;
    (*covered) = (_e170 > 0f);
    let _e172 = (*covered);
    if !(_e172) {
        return vec4<f32>(0f, 0f, 0f, 0f);
    }
    let _e175 = (*slab_1)[2u];
    param_178 = _e175;
    let _e176 = fetch_u0028_f1_u003b((&param_178));
    color_7 = _e176;
    let _e177 = paintRecord;
    if (_e177 >= 0f) {
        let _e179 = paintRecord;
        param_179 = _e179;
        let _e180 = p_4;
        param_180 = _e180;
        let _e181 = (*dpdx_4);
        param_181 = _e181;
        let _e182 = (*dpdy_4);
        param_182 = _e182;
        let _e183 = (*gradient_2);
        param_183 = _e183;
        let _e184 = paint_u0028_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_b1_u003b((&param_179), (&param_180), (&param_181), (&param_182), (&param_183));
        let _e185 = param_183;
        (*gradient_2) = _e185;
        local_18 = _e184;
    } else {
        local_18 = vec4<f32>(1f, 1f, 1f, 1f);
    }
    let _e186 = local_18;
    paintColor = _e186;
    let _e187 = dark;
    if _e187 {
        let _e189 = (*slab_1)[2u];
        param_184 = (_e189 + 2f);
        let _e191 = fetch_u0028_f1_u003b((&param_184));
        darkColor = _e191;
        let _e193 = (*slab_1)[2u];
        param_185 = (_e193 + 3f);
        let _e195 = fetch_u0028_f1_u003b((&param_185));
        style = _e195;
        let _e196 = style;
        let _e197 = paintColor;
        paintColor = (_e197 * _e196);
        let _e199 = darkColor;
        let _e202 = paintColor[3u];
        let _e203 = paintColor;
        let _e208 = color_7;
        let _e210 = paintColor;
        let _e213 = ((_e199.xyz * (vec3(_e202) - _e203.xyz)) + (_e208.xyz * _e210.xyz));
        let _e215 = paintColor[3u];
        let _e217 = color_7[3u];
        color_7 = vec4<f32>(_e213.x, _e213.y, _e213.z, (_e215 * _e217));
    } else {
        let _e223 = paintColor;
        let _e224 = color_7;
        color_7 = (_e224 * _e223);
    }
    let _e226 = alpha_2;
    if (false && (_e226 < 1f)) {
        let _e229 = alpha_2;
        let _e230 = gl_FragCoord_1;
        param_186 = _e230.xy;
        let _e232 = dither_u0028_vf2_u003b((&param_186));
        alpha_2 = clamp((_e229 + (_e232 * 0.003921569f)), 0f, 1f);
    }
    let _e236 = color_7;
    let _e237 = alpha_2;
    return (_e236 * _e237);
}

fn featherColor_u0028_vf4_u003b(slab_2: ptr<function, vec4<f32>>) -> vec4<f32> {
    var mapping_1: vec4<f32>;
    var param_187: f32;
    var color_8: vec4<f32>;
    var param_188: f32;
    var param_189: vec2<f32>;
    var param_190: f32;

    let _e80 = (*slab_2)[0u];
    param_187 = _e80;
    let _e81 = fetch_u0028_f1_u003b((&param_187));
    mapping_1 = _e81;
    let _e83 = (*slab_2)[0u];
    param_188 = (_e83 + 2f);
    let _e85 = fetch_u0028_f1_u003b((&param_188));
    color_8 = _e85;
    let _e86 = color_8;
    let _e87 = window_u0028_();
    let _e88 = mapping_1;
    let _e91 = mapping_1;
    param_189 = ((_e87 * _e88.xy) + _e91.zw);
    let _e94 = sample0_u0028_s21_u003b_vf2_u003b(u_feather_image, u_feather_sampler, (&param_189));
    let _e97 = (*slab_2)[2u];
    param_190 = _e97;
    let _e98 = clipSample_u0028_f1_u003b((&param_190));
    return (_e86 * (_e94.x * _e98));
}

fn main_1() {
    var dpdx_5: vec2<f32>;
    var dpdy_5: vec2<f32>;
    var slabTexel: f32;
    var slab_3: vec4<f32>;
    var param_191: f32;
    var color_9: vec4<f32>;
    var param_192: vec4<f32>;
    var covered_1: bool;
    var gradient_3: bool;
    var polygonRecord_1: f32;
    var param_193: vec4<f32>;
    var param_194: vec2<f32>;
    var param_195: vec2<f32>;
    var param_196: bool;
    var param_197: bool;
    var param_198: f32;
    var param_199: vec4<f32>;
    var param_200: vec4<f32>;
    var param_201: vec4<f32>;
    var color_10: vec4<f32>;
    var param_202: vec4<f32>;
    var param_203: vec2<f32>;
    var param_204: vec2<f32>;
    var param_205: bool;
    var param_206: bool;
    var param_207: f32;
    var param_208: vec4<f32>;
    var param_209: f32;
    var param_210: vec2<f32>;
    var param_211: f32;
    var param_212: vec4<f32>;
    var phi_2872_: bool;

    let _e103 = v_local_1;
    let _e104 = dpdx(_e103);
    dpdx_5 = _e104;
    let _e105 = v_local_1;
    let _e106 = dpdy(_e105);
    dpdy_5 = _e106;
    let _e107 = v_slab_1;
    slabTexel = _e107;
    let _e108 = slabTexel;
    param_191 = _e108;
    let _e109 = fetch_u0028_f1_u003b((&param_191));
    slab_3 = _e109;
    let _e112 = unnamed.u_flags[2u];
    if (_e112 != 0f) {
        let _e115 = slab_3[1u];
        if (_e115 < 0f) {
            let _e117 = slab_3;
            param_192 = _e117;
            let _e118 = featherColor_u0028_vf4_u003b((&param_192));
            color_9 = _e118;
        } else {
            let _e119 = slab_3;
            param_193 = _e119;
            let _e120 = dpdx_5;
            param_194 = _e120;
            let _e121 = dpdy_5;
            param_195 = _e121;
            let _e122 = shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b((&param_193), (&param_194), (&param_195), (&param_196), (&param_197), (&param_198));
            let _e123 = param_196;
            covered_1 = _e123;
            let _e124 = param_197;
            gradient_3 = _e124;
            let _e125 = param_198;
            polygonRecord_1 = _e125;
            color_9 = _e122;
        }
        let _e126 = color_9;
        param_199 = _e126;
        let _e127 = coverageOutput_u0028_vf4_u003b((&param_199));
        fragColor = _e127;
        return;
    }
    let _e129 = slab_3[1u];
    if (_e129 < 0f) {
        let _e131 = slab_3;
        param_200 = _e131;
        let _e132 = featherColor_u0028_vf4_u003b((&param_200));
        fragColor = _e132;
        let _e133 = fragColor;
        param_201 = _e133;
        let _e134 = preblendOutput_u0028_vf4_u003b((&param_201));
        fragColor = _e134;
        return;
    }
    let _e135 = slab_3;
    param_202 = _e135;
    let _e136 = dpdx_5;
    param_203 = _e136;
    let _e137 = dpdy_5;
    param_204 = _e137;
    let _e138 = shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b((&param_202), (&param_203), (&param_204), (&param_205), (&param_206), (&param_207));
    let _e139 = param_205;
    covered_1 = _e139;
    let _e140 = param_206;
    gradient_3 = _e140;
    let _e141 = param_207;
    polygonRecord_1 = _e141;
    color_10 = _e138;
    let _e142 = covered_1;
    if !(_e142) {
        param_208 = vec4<f32>(0f, 0f, 0f, 0f);
        let _e146 = unnamed.u_flags[1u];
        param_209 = _e146;
        let _e147 = spinePreblend_u0028_vf4_u003b_f1_u003b((&param_208), (&param_209));
        fragColor = _e147;
        return;
    }
    let _e148 = gradient_3;
    let _e149 = (true && _e148);
    phi_2872_ = _e149;
    if _e149 {
        let _e151 = color_10[3u];
        phi_2872_ = (_e151 > 0.99607843f);
    }
    let _e154 = phi_2872_;
    if _e154 {
        let _e155 = color_10;
        let _e157 = gl_FragCoord_1;
        param_210 = (_e157.xy + vec2<f32>(0f, 0f));
        let _e160 = dither_u0028_vf2_u003b((&param_210));
        let _e166 = clamp((_e155.xyz + vec3((_e160 * 0.003921569f))), vec3(0f), vec3(1f));
        color_10[0u] = _e166.x;
        color_10[1u] = _e166.y;
        color_10[2u] = _e166.z;
    }
    let _e173 = color_10;
    let _e174 = polygonRecord_1;
    param_211 = _e174;
    let _e175 = clipSample_u0028_f1_u003b((&param_211));
    fragColor = (_e173 * _e175);
    let _e177 = fragColor;
    param_212 = _e177;
    let _e178 = preblendOutput_u0028_vf4_u003b((&param_212));
    fragColor = _e178;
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
