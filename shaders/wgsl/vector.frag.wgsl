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
    let _e74 = (*uv);
    let _e75 = textureSampleLevel(s_image, s_sampler, _e74, 0f);
    return _e75;
}

fn window_u0028_() -> vec2<f32> {
    let _e71 = v_position_1;
    let _e74 = v_position_1[2u];
    let _e78 = unnamed.u_viewport;
    let _e82 = unnamed.u_viewport;
    return (((_e71.xy / vec2(_e74)) * _e78.zw) + _e82.xy);
}

fn fetch_u0028_f1_u003b(texel: ptr<function, f32>) -> vec4<f32> {
    var t: i32;

    let _e73 = (*texel);
    t = i32(_e73);
    let _e75 = t;
    let _e77 = t;
    let _e81 = textureLoad(u_data_image, vec2<i32>((_e75 & 255i), (_e77 >> bitcast<u32>(8i))), 0i);
    return _e81;
}

fn clipSample_u0028_f1_u003b(record: ptr<function, f32>) -> f32 {
    var mapping: vec4<f32>;
    var param: f32;
    var param_1: vec2<f32>;
    var param_2: vec2<f32>;

    let _e76 = (*record);
    if (_e76 >= 0f) {
        let _e78 = (*record);
        param = _e78;
        let _e79 = fetch_u0028_f1_u003b((&param));
        mapping = _e79;
        let _e80 = window_u0028_();
        let _e81 = mapping;
        let _e84 = mapping;
        param_1 = ((_e80 * _e81.xy) + _e84.zw);
        let _e87 = sample0_u0028_s21_u003b_vf2_u003b(u_clip_image, u_clip_sampler, (&param_1));
        return _e87.x;
    }
    let _e91 = unnamed.u_flags[3u];
    if (_e91 != 0f) {
        let _e93 = window_u0028_();
        let _e95 = unnamed.u_clipMap;
        let _e99 = unnamed.u_clipMap;
        param_2 = ((_e93 * _e95.xy) + _e99.zw);
        let _e102 = sample0_u0028_s21_u003b_vf2_u003b(u_clip_image, u_clip_sampler, (&param_2));
        return _e102.x;
    }
    return 1f;
}

fn dither_u0028_vf2_u003b(p: ptr<function, vec2<f32>>) -> f32 {
    let _e72 = (*p);
    return (fract((52.982918f * fract(dot(_e72, vec2<f32>(0.06711056f, 0.00583715f))))) - 0.5f);
}

fn spinePreblend_u0028_vf4_u003b_f1_u003b(color: ptr<function, vec4<f32>>, preblend: ptr<function, f32>) -> vec4<f32> {
    let _e73 = (*preblend);
    if (_e73 == 4f) {
        let _e76 = (*color)[3u];
        let _e79 = (*color);
        let _e82 = (_e79.xyz + vec3(((1f - _e76) * 0.5f)));
        (*color)[0u] = _e82.x;
        (*color)[1u] = _e82.y;
        (*color)[2u] = _e82.z;
    } else {
        let _e89 = (*preblend);
        if (_e89 == 3f) {
            let _e92 = (*color)[3u];
            let _e93 = (*color);
            let _e96 = (vec3(_e92) - _e93.xyz);
            (*color)[0u] = _e96.x;
            (*color)[1u] = _e96.y;
            (*color)[2u] = _e96.z;
        } else {
            let _e103 = (*preblend);
            if (_e103 == 2f) {
                let _e106 = (*color)[3u];
                let _e108 = (*color);
                let _e111 = (_e108.xyz + vec3((1f - _e106)));
                (*color)[0u] = _e111.x;
                (*color)[1u] = _e111.y;
                (*color)[2u] = _e111.z;
            }
        }
    }
    let _e118 = (*color);
    return _e118;
}

fn preblendOutput_u0028_vf4_u003b(color_1: ptr<function, vec4<f32>>) -> vec4<f32> {
    var param_3: vec4<f32>;
    var param_4: f32;

    let _e74 = (*color_1);
    param_3 = _e74;
    let _e77 = unnamed.u_flags[1u];
    param_4 = _e77;
    let _e78 = spinePreblend_u0028_vf4_u003b_f1_u003b((&param_3), (&param_4));
    return _e78;
}

fn clipRemap_u0028_f1_u003b_f1_u003b(c: ptr<function, f32>, perPixel: ptr<function, f32>) -> f32 {
    let _e73 = (*c);
    let _e76 = unnamed.u_clipMap[0u];
    let _e80 = unnamed.u_clipMap[1u];
    let _e81 = (*perPixel);
    let _e82 = (*c);
    let _e83 = (*c);
    return clamp((((_e73 - _e76) / max(_e80, min(_e81, (2f * min(_e82, (1f - _e83)))))) + 0.5f), 0f, 1f);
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

    let _e94 = unnamed.u_clipMap[3u];
    inverse = ((_e94 - (floor((_e94 / 2f)) * 2f)) == 1f);
    let _e100 = inverse;
    none = select(0f, 1f, _e100);
    let _e102 = inverse;
    if _e102 {
        let _e103 = (*alpha);
        let _e104 = (*value);
        local = (_e103 - _e104);
    } else {
        let _e106 = (*value);
        local = _e106;
    }
    let _e107 = local;
    let _e108 = (*alpha);
    let _e110 = none;
    let _e111 = none;
    c_1 = (vec2(_e107) + (vec2<f32>(_e110, (1f - _e111)) * (1f - _e108)));
    let _e117 = c_1;
    let _e118 = dpdx(_e117);
    dx = _e118;
    let _e119 = c_1;
    let _e120 = dpdy(_e119);
    dy = _e120;
    let _e121 = dx;
    let _e122 = dx;
    let _e124 = dy;
    let _e125 = dy;
    perPixel_1 = sqrt(((_e121 * _e122) + (_e124 * _e125)));
    let _e130 = c_1[0u];
    param_5 = _e130;
    let _e132 = perPixel_1[0u];
    param_6 = _e132;
    let _e133 = clipRemap_u0028_f1_u003b_f1_u003b((&param_5), (&param_6));
    over = _e133;
    let _e135 = c_1[1u];
    param_7 = _e135;
    let _e137 = perPixel_1[1u];
    param_8 = _e137;
    let _e138 = clipRemap_u0028_f1_u003b_f1_u003b((&param_7), (&param_8));
    full = _e138;
    let _e141 = unnamed.u_clipMap[2u];
    background = _e141;
    let _e142 = none;
    param_9 = (1f - _e142);
    param_10 = 0f;
    let _e144 = clipRemap_u0028_f1_u003b_f1_u003b((&param_9), (&param_10));
    let _e145 = background;
    range = (_e144 - _e145);
    let _e147 = range;
    if (_e147 != 0f) {
        let _e149 = full;
        let _e150 = over;
        let _e152 = range;
        local_1 = min((1f - ((_e149 - _e150) / _e152)), 1f);
    } else {
        local_1 = 0f;
    }
    let _e156 = local_1;
    a = _e156;
    let _e157 = over;
    let _e158 = a;
    let _e160 = background;
    let _e163 = vec3((_e157 - ((1f - _e158) * _e160)));
    let _e164 = a;
    return vec4<f32>(_e163.x, _e163.y, _e163.z, _e164);
}

fn clipLuminance_u0028_vf4_u003b(color_2: ptr<function, vec4<f32>>) -> f32 {
    let _e72 = (*color_2);
    return dot(_e72.xyz, vec3<f32>(0.2125f, 0.7154f, 0.0721f));
}

fn coverageOutput_u0028_vf4_u003b(color_3: ptr<function, vec4<f32>>) -> vec4<f32> {
    var value_1: f32;
    var param_11: vec4<f32>;
    var param_12: f32;
    var param_13: f32;
    var local_2: f32;

    let _e78 = (*color_3)[3u];
    value_1 = _e78;
    let _e81 = unnamed.u_flags[2u];
    if (_e81 >= 2f) {
        let _e83 = (*color_3);
        param_11 = _e83;
        let _e84 = clipLuminance_u0028_vf4_u003b((&param_11));
        value_1 = _e84;
    }
    let _e87 = unnamed.u_clipMap[1u];
    if (_e87 > 0f) {
        let _e89 = value_1;
        param_12 = _e89;
        let _e91 = (*color_3)[3u];
        param_13 = _e91;
        let _e92 = remapSource_u0028_f1_u003b_f1_u003b((&param_12), (&param_13));
        return _e92;
    }
    let _e95 = unnamed.u_flags[2u];
    if (_e95 == 1f) {
        let _e98 = (*color_3)[3u];
        return vec4(_e98);
    }
    let _e102 = unnamed.u_flags[2u];
    if (_e102 == 3f) {
        let _e105 = (*color_3)[3u];
        let _e106 = value_1;
        local_2 = (_e105 - _e106);
    } else {
        let _e108 = value_1;
        local_2 = _e108;
    }
    let _e109 = local_2;
    let _e110 = vec3(_e109);
    let _e112 = (*color_3)[3u];
    return vec4<f32>(_e110.x, _e110.y, _e110.z, _e112);
}

fn tileNone_u0028_f1_u003b_f1_u003b(t_1: ptr<function, f32>, fw: ptr<function, f32>) -> f32 {
    var h: f32;
    var cover: f32;
    var local_3: f32;

    let _e76 = (*fw);
    if (_e76 <= 0f) {
        return 0f;
    }
    let _e78 = (*fw);
    h = (_e78 * 0.5f);
    let _e80 = (*t_1);
    let _e81 = h;
    let _e84 = (*t_1);
    let _e85 = h;
    let _e89 = (*fw);
    cover = clamp(((min((_e80 + _e81), 1f) - max((_e84 - _e85), 0f)) / _e89), 0f, 1f);
    if true {
        let _e92 = cover;
        local_3 = _e92;
    } else {
        let _e93 = cover;
        local_3 = step(0.5f, _e93);
    }
    let _e95 = local_3;
    return _e95;
}

fn paintSample_u0028_vf2_u003b_vf2_u003b_vf2_u003b(uv_1: ptr<function, vec2<f32>>, uvdx: ptr<function, vec2<f32>>, uvdy: ptr<function, vec2<f32>>) -> vec4<f32> {
    let _e74 = (*uv_1);
    let _e75 = (*uvdx);
    let _e76 = (*uvdy);
    let _e77 = textureSampleGrad(u_paint_image, u_paint_sampler, _e74, _e75, _e76);
    return _e77;
}

fn tile_u0028_f1_u003b_f1_u003b(t_2: ptr<function, f32>, mode: ptr<function, f32>) -> f32 {
    let _e73 = (*mode);
    if (_e73 == 2f) {
        let _e75 = (*t_2);
        let _e76 = (*t_2);
        return abs((_e75 - (2f * floor(((_e76 * 0.5f) + 0.5f)))));
    }
    let _e83 = (*mode);
    if (_e83 == 1f) {
        let _e85 = (*t_2);
        return fract(_e85);
    }
    let _e87 = (*t_2);
    return clamp(_e87, 0f, 1f);
}

fn sampled_u0028_f1_u003b_vf4_u003b_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b(record_1: ptr<function, f32>, r0_: ptr<function, vec4<f32>>, r1_: ptr<function, vec4<f32>>, p_1: ptr<function, vec2<f32>>, dpdx_: ptr<function, vec2<f32>>, dpdy_: ptr<function, vec2<f32>>) -> vec4<f32> {
    var r2_: vec4<f32>;
    var param_14: f32;
    var type_23: f32;
    var at: vec2<f32>;
    var local_4: vec2<f32>;
    var tiles: f32;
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

    let _e102 = (*record_1);
    param_14 = (_e102 + 2f);
    let _e104 = fetch_u0028_f1_u003b((&param_14));
    r2_ = _e104;
    let _e106 = (*r1_)[1u];
    type_23 = _e106;
    let _e107 = type_23;
    if (_e107 == 6f) {
        let _e109 = window_u0028_();
        local_4 = _e109;
    } else {
        let _e110 = (*p_1);
        local_4 = _e110;
    }
    let _e111 = local_4;
    at = _e111;
    let _e113 = (*r1_)[0u];
    tiles = (_e113 - (floor((_e113 / 16f)) * 16f));
    let _e118 = tiles;
    tileY = floor((_e118 * 0.25f));
    let _e121 = tiles;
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
    param_15 = _e143;
    let _e144 = tileX;
    param_16 = _e144;
    let _e145 = tile_u0028_f1_u003b_f1_u003b((&param_15), (&param_16));
    let _e147 = st[1u];
    param_17 = _e147;
    let _e148 = tileY;
    param_18 = _e148;
    let _e149 = tile_u0028_f1_u003b_f1_u003b((&param_17), (&param_18));
    let _e151 = r2_;
    uv_2 = (_e140.zw + (vec2<f32>(_e145, _e149) * _e151.xy));
    let _e155 = type_23;
    if (_e155 >= 5f) {
        let _e158 = (*r1_)[0u];
        let _e160 = uv_2;
        param_19 = _e160;
        let _e161 = sample0_u0028_s21_u003b_vf2_u003b(u_feather_image, u_feather_sampler, (&param_19));
        return vec4(abs(((_e158 * 0.0625f) - _e161.x)));
    }
    let _e166 = (*r0_);
    let _e168 = (*dpdx_);
    let _e170 = (*r0_);
    let _e172 = (*dpdx_);
    stdx = vec2<f32>(dot(_e166.xy, _e168), dot(_e170.zw, _e172));
    let _e175 = (*r0_);
    let _e177 = (*dpdy_);
    let _e179 = (*r0_);
    let _e181 = (*dpdy_);
    stdy = vec2<f32>(dot(_e175.xy, _e177), dot(_e179.zw, _e181));
    let _e184 = stdx;
    let _e185 = r2_;
    let _e188 = stdy;
    let _e189 = r2_;
    let _e192 = uv_2;
    param_20 = _e192;
    param_21 = (_e184 * _e185.xy);
    param_22 = (_e188 * _e189.xy);
    let _e193 = paintSample_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_20), (&param_21), (&param_22));
    color_4 = _e193;
    let _e196 = unnamed.u_flags[0u];
    if (_e196 == 2f) {
        let _e199 = color_4[3u];
        let _e200 = color_4;
        let _e202 = (_e200.xyz * _e199);
        color_4[0u] = _e202.x;
        color_4[1u] = _e202.y;
        color_4[2u] = _e202.z;
    }
    let _e209 = tileX;
    if (_e209 == 3f) {
        let _e212 = stdx[0u];
        let _e215 = stdy[0u];
        let _e219 = st[0u];
        param_23 = _e219;
        param_24 = (abs(_e212) + abs(_e215));
        let _e220 = tileNone_u0028_f1_u003b_f1_u003b((&param_23), (&param_24));
        let _e221 = color_4;
        color_4 = (_e221 * _e220);
    }
    let _e223 = tileY;
    if (_e223 == 3f) {
        let _e226 = stdx[1u];
        let _e229 = stdy[1u];
        let _e233 = st[1u];
        param_25 = _e233;
        param_26 = (abs(_e226) + abs(_e229));
        let _e234 = tileNone_u0028_f1_u003b_f1_u003b((&param_25), (&param_26));
        let _e235 = color_4;
        color_4 = (_e235 * _e234);
    }
    let _e237 = color_4;
    return _e237;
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

    let _e82 = (*colors);
    param_27 = _e82;
    let _e83 = fetch_u0028_f1_u003b((&param_27));
    color_5 = _e83;
    let _e84 = (*transitions);
    n = i32(_e84);
    let _e86 = (*colors);
    stop = (_e86 + 1f);
    i = 0i;
    loop {
        let _e88 = i;
        if (_e88 < 15i) {
            let _e90 = i;
            let _e91 = n;
            if (_e90 >= _e91) {
                break;
            }
            let _e93 = stop;
            param_28 = _e93;
            let _e94 = fetch_u0028_f1_u003b((&param_28));
            s = _e94;
            let _e95 = (*t_3);
            let _e97 = s[0u];
            if (_e95 <= _e97) {
                break;
            }
            let _e99 = stop;
            param_29 = (_e99 + 1f);
            let _e101 = fetch_u0028_f1_u003b((&param_29));
            let _e102 = (*t_3);
            let _e104 = s[0u];
            let _e107 = s[1u];
            let _e111 = color_5;
            color_5 = (_e111 + (_e101 * min(((_e102 - _e104) * _e107), 1f)));
            let _e113 = stop;
            stop = (_e113 + 2f);
            continue;
        } else {
            break;
        }
        continuing {
            let _e115 = i;
            i = (_e115 + 1i);
        }
    }
    let _e117 = color_5;
    return _e117;
}

fn atan2Turns_u0028_f1_u003b_f1_u003b(y: ptr<function, f32>, x: ptr<function, f32>) -> f32 {
    var ax: f32;
    var ay: f32;
    var z: f32;
    var a_1: f32;
    var local_5: f32;

    let _e78 = (*x);
    ax = abs(_e78);
    let _e80 = (*y);
    ay = abs(_e80);
    let _e82 = ax;
    let _e83 = ay;
    let _e85 = ax;
    let _e86 = ay;
    z = (min(_e82, _e83) / max(max(_e85, _e86), 0.00000000000000000001f));
    let _e90 = z;
    let _e93 = z;
    a_1 = ((0.16846226f - (0.04346225f * _e90)) * _e93);
    let _e95 = ay;
    let _e96 = ax;
    if (_e95 > _e96) {
        let _e98 = a_1;
        a_1 = (0.25f - _e98);
    }
    let _e100 = (*x);
    if (_e100 < 0f) {
        let _e102 = a_1;
        a_1 = (0.5f - _e102);
    }
    let _e104 = (*y);
    if (_e104 < 0f) {
        let _e106 = a_1;
        local_5 = -(_e106);
    } else {
        let _e108 = a_1;
        local_5 = _e108;
    }
    let _e109 = local_5;
    return _e109;
}

fn det_u0028_vf2_u003b_vf2_u003b(a_2: ptr<function, vec2<f32>>, b: ptr<function, vec2<f32>>) -> f32 {
    let _e74 = (*a_2)[0u];
    let _e76 = (*b)[1u];
    let _e79 = (*b)[0u];
    let _e81 = (*a_2)[1u];
    return ((_e74 * _e76) - (_e79 * _e81));
}

fn tileNoneRadial_u0028_f1_u003b_f1_u003b_f1_u003b(t_4: ptr<function, f32>, fw_1: ptr<function, f32>, offset: ptr<function, f32>) -> f32 {
    var lo: f32;
    var hi: f32;
    var hole: f32;
    var cover_1: f32;
    var local_6: f32;

    let _e79 = (*fw_1);
    if (_e79 <= 0f) {
        return 0f;
    }
    let _e81 = (*t_4);
    let _e82 = (*fw_1);
    lo = (_e81 - (_e82 * 0.5f));
    let _e85 = (*t_4);
    let _e86 = (*fw_1);
    hi = (_e85 + (_e86 * 0.5f));
    let _e89 = (*offset);
    hole = (-2f * _e89);
    let _e91 = hi;
    let _e93 = lo;
    let _e94 = hole;
    let _e99 = hi;
    let _e101 = lo;
    let _e102 = hole;
    let _e107 = (*fw_1);
    cover_1 = clamp(((max((min(_e91, 1f) - max(_e93, (_e94 - 1f))), 0f) - max((min(_e99, 0f) - max(_e101, _e102)), 0f)) / _e107), 0f, 1f);
    if true {
        let _e110 = cover_1;
        local_6 = _e110;
    } else {
        let _e111 = cover_1;
        local_6 = step(0.5f, _e111);
    }
    let _e113 = local_6;
    return _e113;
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
    var param_58: f32;
    var param_59: f32;
    var param_60: f32;
    var param_61: vec4<f32>;
    var param_62: vec4<f32>;
    var param_63: vec2<f32>;
    var param_64: vec2<f32>;
    var param_65: vec2<f32>;
    var phi_2373_: bool;

    let _e130 = (*record_2);
    param_30 = _e130;
    let _e131 = fetch_u0028_f1_u003b((&param_30));
    r0_1 = _e131;
    let _e132 = (*record_2);
    param_31 = (_e132 + 1f);
    let _e134 = fetch_u0028_f1_u003b((&param_31));
    r1_1 = _e134;
    color_6 = vec4<f32>(1f, 1f, 1f, 1f);
    let _e136 = r1_1[1u];
    type_24 = _e136;
    let _e137 = type_24;
    if (_e137 < 4f) {
        (*gradient) = true;
        let _e139 = (*record_2);
        colors_1 = (_e139 + 2f);
        cover_2 = 1f;
        let _e142 = r1_1[2u];
        none_1 = (_e142 == 3f);
        let _e144 = type_24;
        if (_e144 == 0f) {
            let _e146 = (*p_2);
            let _e147 = r0_1;
            let _e150 = r0_1;
            t_5 = dot((_e146 - _e147.xy), _e150.zw);
            let _e153 = none_1;
            if _e153 {
                let _e154 = r0_1;
                let _e156 = (*dpdx_1);
                let _e159 = r0_1;
                let _e161 = (*dpdy_1);
                let _e165 = t_5;
                param_32 = _e165;
                param_33 = (abs(dot(_e154.zw, _e156)) + abs(dot(_e159.zw, _e161)));
                let _e166 = tileNone_u0028_f1_u003b_f1_u003b((&param_32), (&param_33));
                cover_2 = _e166;
            }
        } else {
            let _e167 = type_24;
            if (_e167 == 1f) {
                let _e169 = (*p_2);
                let _e170 = r0_1;
                d = (_e169 - _e170.xy);
                let _e173 = d;
                let _e176 = r0_1[2u];
                let _e179 = r0_1[3u];
                t_5 = ((length(_e173) * _e176) - _e179);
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
                        local_7 = (_e187 * (_e189 * inverseSqrt(_e190)));
                    } else {
                        let _e195 = r0_1[2u];
                        local_7 = vec2<f32>(_e195, 0f);
                    }
                    let _e197 = local_7;
                    dt = _e197;
                    let _e198 = dt;
                    let _e199 = (*dpdx_1);
                    let _e202 = dt;
                    let _e203 = (*dpdy_1);
                    let _e207 = t_5;
                    param_34 = _e207;
                    param_35 = (abs(dot(_e198, _e199)) + abs(dot(_e202, _e203)));
                    let _e209 = r0_1[3u];
                    param_36 = _e209;
                    let _e210 = tileNoneRadial_u0028_f1_u003b_f1_u003b_f1_u003b((&param_34), (&param_35), (&param_36));
                    cover_2 = _e210;
                }
            } else {
                let _e211 = type_24;
                if (_e211 == 3f) {
                    let _e213 = (*p_2);
                    let _e214 = r0_1;
                    d_1 = (_e213 - _e214.xy);
                    let _e217 = r0_1;
                    param_37 = _e217.zw;
                    let _e219 = d_1;
                    param_38 = _e219;
                    let _e220 = det_u0028_vf2_u003b_vf2_u003b((&param_37), (&param_38));
                    let _e221 = r0_1;
                    let _e223 = d_1;
                    param_39 = _e220;
                    param_40 = dot(_e221.zw, _e223);
                    let _e225 = atan2Turns_u0028_f1_u003b_f1_u003b((&param_39), (&param_40));
                    t_5 = fract(_e225);
                } else {
                    let _e227 = colors_1;
                    param_41 = _e227;
                    let _e228 = fetch_u0028_f1_u003b((&param_41));
                    focal = _e228;
                    let _e229 = colors_1;
                    colors_1 = (_e229 + 1f);
                    let _e231 = (*p_2);
                    let _e232 = r0_1;
                    let _e236 = r0_1[2u];
                    d_2 = ((_e231 - _e232.xy) * _e236);
                    let _e238 = d_2;
                    let _e239 = focal;
                    de = dot(_e238, _e239.xy);
                    let _e242 = de;
                    let _e243 = de;
                    let _e245 = d_2;
                    let _e246 = d_2;
                    let _e249 = focal[3u];
                    root = sqrt(((_e242 * _e243) + (dot(_e245, _e246) * _e249)));
                    let _e253 = root;
                    let _e254 = de;
                    let _e257 = focal[2u];
                    let _e260 = r0_1[3u];
                    t_5 = (((_e253 - _e254) * _e257) - _e260);
                    let _e262 = none_1;
                    if _e262 {
                        let _e263 = de;
                        let _e264 = focal;
                        let _e268 = focal[3u];
                        let _e269 = d_2;
                        let _e272 = root;
                        let _e276 = focal;
                        let _e280 = focal[2u];
                        let _e282 = r0_1[2u];
                        dt_1 = (((((_e264.xy * _e263) + (_e269 * _e268)) / vec2(max(_e272, 0.00000000000000000001f))) - _e276.xy) * (_e280 * _e282));
                        let _e285 = dt_1;
                        let _e286 = (*dpdx_1);
                        let _e289 = dt_1;
                        let _e290 = (*dpdy_1);
                        let _e294 = t_5;
                        param_42 = _e294;
                        param_43 = (abs(dot(_e285, _e286)) + abs(dot(_e289, _e290)));
                        let _e296 = r0_1[3u];
                        param_44 = _e296;
                        let _e297 = tileNoneRadial_u0028_f1_u003b_f1_u003b_f1_u003b((&param_42), (&param_43), (&param_44));
                        cover_2 = _e297;
                    }
                }
            }
        }
        let _e298 = t_5;
        param_45 = _e298;
        let _e300 = r1_1[2u];
        param_46 = _e300;
        let _e301 = tile_u0028_f1_u003b_f1_u003b((&param_45), (&param_46));
        param_47 = _e301;
        let _e302 = colors_1;
        param_48 = _e302;
        let _e304 = r1_1[0u];
        param_49 = _e304;
        let _e305 = ramp_u0028_f1_u003b_f1_u003b_f1_u003b((&param_47), (&param_48), (&param_49));
        let _e306 = cover_2;
        color_6 = (_e305 * _e306);
        let _e309 = r1_1[3u];
        if (_e309 == 0f) {
            let _e311 = color_6;
            return _e311;
        }
        let _e313 = r1_1[3u];
        let _e314 = (*record_2);
        (*record_2) = (_e314 + _e313);
        let _e316 = (*record_2);
        param_50 = _e316;
        let _e317 = fetch_u0028_f1_u003b((&param_50));
        r0_1 = _e317;
        let _e318 = (*record_2);
        param_51 = (_e318 + 1f);
        let _e320 = fetch_u0028_f1_u003b((&param_51));
        r1_1 = _e320;
    }
    let _e321 = (*record_2);
    param_52 = _e321;
    let _e322 = r0_1;
    param_53 = _e322;
    let _e323 = r1_1;
    param_54 = _e323;
    let _e324 = (*p_2);
    param_55 = _e324;
    let _e325 = (*dpdx_1);
    param_56 = _e325;
    let _e326 = (*dpdy_1);
    param_57 = _e326;
    let _e327 = sampled_u0028_f1_u003b_vf4_u003b_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b((&param_52), (&param_53), (&param_54), (&param_55), (&param_56), (&param_57));
    let _e328 = color_6;
    color_6 = (_e328 * _e327);
    let _e331 = r1_1[1u];
    let _e332 = (_e331 == 4f);
    phi_2373_ = _e332;
    if _e332 {
        let _e334 = r1_1[0u];
        phi_2373_ = (_e334 >= 16f);
    }
    let _e337 = phi_2373_;
    if _e337 {
        let _e339 = r1_1[0u];
        let _e342 = (*record_2);
        (*record_2) = (_e342 + floor((_e339 * 0.0625f)));
        let _e344 = (*record_2);
        param_58 = _e344;
        let _e345 = fetch_u0028_f1_u003b((&param_58));
        let _e346 = (*record_2);
        param_59 = (_e346 + 1f);
        let _e348 = fetch_u0028_f1_u003b((&param_59));
        let _e349 = (*record_2);
        param_60 = _e349;
        param_61 = _e345;
        param_62 = _e348;
        let _e350 = (*p_2);
        param_63 = _e350;
        let _e351 = (*dpdx_1);
        param_64 = _e351;
        let _e352 = (*dpdy_1);
        param_65 = _e352;
        let _e353 = sampled_u0028_f1_u003b_vf4_u003b_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b((&param_60), (&param_61), (&param_62), (&param_63), (&param_64), (&param_65));
        let _e354 = color_6;
        color_6 = (_e354 * _e353);
    }
    let _e356 = color_6;
    return _e356;
}

fn crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b(winding: ptr<function, f32>, crossWeight: ptr<function, f32>, dist2_: ptr<function, f32>, near: ptr<function, vec2<f32>>, dpdx_2: ptr<function, vec2<f32>>, dpdy_2: ptr<function, vec2<f32>>, aaScale: ptr<function, f32>) -> f32 {
    var cover_3: f32;
    var invDist: f32;
    var dist: f32;
    var aa: f32;
    var local_8: f32;

    let _e83 = (*winding);
    cover_3 = abs(_e83);
    let _e85 = cover_3;
    if (_e85 >= 1f) {
        return 1f;
    }
    if false {
        let _e87 = cover_3;
        return _e87;
    }
    let _e88 = (*dist2_);
    invDist = inverseSqrt(max(_e88, 0.000000000000000000000000000001f));
    let _e91 = (*dist2_);
    let _e92 = invDist;
    dist = (_e91 * _e92);
    let _e94 = (*near);
    let _e95 = (*dpdx_2);
    let _e98 = (*near);
    let _e99 = (*dpdy_2);
    let _e103 = invDist;
    let _e105 = (*aaScale);
    aa = max((((abs(dot(_e94, _e95)) + abs(dot(_e98, _e99))) * _e103) * _e105), 0.00000000000000000001f);
    let _e108 = cover_3;
    if (_e108 > 0.5f) {
        let _e110 = dist;
        local_8 = -(_e110);
    } else {
        let _e112 = dist;
        local_8 = _e112;
    }
    let _e113 = local_8;
    let _e114 = aa;
    let _e118 = cover_3;
    let _e119 = (*crossWeight);
    return mix(clamp((0.5f - (_e113 / _e114)), 0f, 1f), _e118, _e119);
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

    let _e82 = (*p1_);
    let _e83 = (*p2_);
    let _e86 = (*p3_);
    a_3 = ((_e82 - (_e83 * 2f)) + _e86);
    let _e88 = (*p1_);
    let _e89 = (*p2_);
    b_1 = (_e88 - _e89);
    let _e92 = a_3[1u];
    let _e95 = b_1[1u];
    let _e98 = b_1[1u];
    let _e100 = a_3[1u];
    if (abs(_e92) < (0.004f * (abs(_e95) + abs((_e98 - _e100))))) {
        let _e107 = (*p1_)[1u];
        let _e110 = (*p3_)[1u];
        if ((_e107 < 0f) == (_e110 < 0f)) {
            return vec2<f32>(-1000000000f, -1000000000f);
        }
        let _e114 = (*p1_)[1u];
        let _e116 = (*p1_)[1u];
        let _e118 = (*p3_)[1u];
        t_6 = vec2((_e114 / (_e116 - _e118)));
    } else {
        let _e123 = b_1[1u];
        let _e125 = b_1[1u];
        let _e128 = a_3[1u];
        let _e130 = (*p1_)[1u];
        discriminant = ((_e123 * _e125) - (_e128 * _e130));
        let _e133 = discriminant;
        if (_e133 <= 0f) {
            let _e136 = b_1[1u];
            let _e138 = a_3[1u];
            t_6 = vec2((_e136 / _e138));
        } else {
            let _e141 = discriminant;
            root_1 = sqrt(_e141);
            let _e144 = b_1[1u];
            let _e146 = b_1[1u];
            if (_e146 < 0f) {
                let _e148 = root_1;
                local_9 = -(_e148);
            } else {
                let _e150 = root_1;
                local_9 = _e150;
            }
            let _e151 = local_9;
            q = (_e144 + _e151);
            let _e154 = b_1[1u];
            if (_e154 < 0f) {
                let _e156 = q;
                let _e158 = a_3[1u];
                let _e161 = (*p1_)[1u];
                let _e162 = q;
                local_10 = vec2<f32>((_e156 / _e158), (_e161 / _e162));
            } else {
                let _e166 = (*p1_)[1u];
                let _e167 = q;
                let _e169 = q;
                let _e171 = a_3[1u];
                local_10 = vec2<f32>((_e166 / _e167), (_e169 / _e171));
            }
            let _e174 = local_10;
            t_6 = _e174;
        }
    }
    let _e176 = a_3[0u];
    let _e177 = t_6;
    let _e180 = b_1[0u];
    let _e184 = t_6;
    let _e187 = (*p1_)[0u];
    return ((((_e177 * _e176) - vec2((_e180 * 2f))) * _e184) + vec2(_e187));
}

fn rootCode_u0028_f1_u003b_f1_u003b_f1_u003b(y1_: ptr<function, f32>, y2_: ptr<function, f32>, y3_: ptr<function, f32>) -> vec2<f32> {
    var code: i32;

    let _e75 = (*y1_);
    let _e78 = (*y2_);
    let _e82 = (*y3_);
    code = (11892i >> bitcast<u32>(((select(0i, 1i, (_e75 < 0f)) | select(0i, 2i, (_e78 < 0f))) | select(0i, 4i, (_e82 < 0f)))));
    let _e88 = code;
    let _e92 = code;
    return vec2<f32>(select(0f, 1f, ((_e88 & 1i) != 0i)), select(0f, 1f, ((_e92 & 256i) != 0i)));
}

fn crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b(a_4: ptr<function, vec2<f32>>, b_2: ptr<function, vec2<f32>>, c_2: ptr<function, vec2<f32>>, invAaX: ptr<function, f32>, winding_1: ptr<function, f32>, crossWeight_1: ptr<function, f32>) {
    var code_1: vec2<f32>;
    var param_66: f32;
    var param_67: f32;
    var param_68: f32;
    var x_1: vec2<f32>;
    var param_69: vec2<f32>;
    var param_70: vec2<f32>;
    var param_71: vec2<f32>;

    let _e86 = (*a_4)[1u];
    param_66 = _e86;
    let _e88 = (*b_2)[1u];
    param_67 = _e88;
    let _e90 = (*c_2)[1u];
    param_68 = _e90;
    let _e91 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_66), (&param_67), (&param_68));
    code_1 = _e91;
    let _e93 = code_1[0u];
    let _e95 = code_1[1u];
    if ((_e93 + _e95) == 0f) {
        return;
    }
    let _e98 = (*a_4);
    param_69 = _e98;
    let _e99 = (*b_2);
    param_70 = _e99;
    let _e100 = (*c_2);
    param_71 = _e100;
    let _e101 = rootsX_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_69), (&param_70), (&param_71));
    let _e102 = (*invAaX);
    x_1 = (_e101 * _e102);
    let _e105 = code_1[0u];
    if (_e105 > 0f) {
        let _e108 = x_1[0u];
        let _e111 = (*winding_1);
        (*winding_1) = (_e111 + clamp((_e108 + 0.5f), 0f, 1f));
        if true {
            let _e113 = (*crossWeight_1);
            let _e115 = x_1[0u];
            (*crossWeight_1) = max(_e113, clamp((1f - (abs(_e115) * 2f)), 0f, 1f));
        }
    }
    let _e122 = code_1[1u];
    if (_e122 > 0f) {
        let _e125 = x_1[1u];
        let _e128 = (*winding_1);
        (*winding_1) = (_e128 - clamp((_e125 + 0.5f), 0f, 1f));
        if true {
            let _e130 = (*crossWeight_1);
            let _e132 = x_1[1u];
            (*crossWeight_1) = max(_e130, clamp((1f - (abs(_e132) * 2f)), 0f, 1f));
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
    var local_11: f32;
    var u: f32;
    var lambda: f32;
    var t_7: f32;
    var gradient_1: vec2<f32>;
    var gradient2_: f32;
    var b0p: vec2<f32>;
    var param_78: vec2<f32>;
    var param_79: vec2<f32>;
    var param_80: vec2<f32>;
    var param_81: vec2<f32>;
    var v: vec2<f32>;
    var d2_1: f32;

    let _e103 = (*b1_);
    let _e104 = (*b0_);
    leg = (_e103 - _e104);
    let _e106 = (*b2_);
    let _e107 = (*b0_);
    chord = (_e106 - _e107);
    let _e109 = chord;
    let _e110 = chord;
    chord2_ = dot(_e109, _e110);
    let _e112 = (*b0_);
    param_72 = _e112;
    let _e113 = (*b2_);
    param_73 = _e113;
    let _e114 = det_u0028_vf2_u003b_vf2_u003b((&param_72), (&param_73));
    a_5 = _e114;
    let _e115 = (*b1_);
    param_74 = _e115;
    let _e116 = (*b0_);
    param_75 = _e116;
    let _e117 = det_u0028_vf2_u003b_vf2_u003b((&param_74), (&param_75));
    b_3 = (2f * _e117);
    let _e119 = (*b2_);
    param_76 = _e119;
    let _e120 = (*b1_);
    param_77 = _e120;
    let _e121 = det_u0028_vf2_u003b_vf2_u003b((&param_76), (&param_77));
    d_3 = (2f * _e121);
    let _e123 = a_5;
    let _e125 = b_3;
    let _e127 = d_3;
    s_1 = (((2f * _e123) + _e125) + _e127);
    let _e129 = s_1;
    let _e130 = s_1;
    let _e132 = chord2_;
    let _e134 = chord2_;
    if ((_e129 * _e130) <= ((0.04f * _e132) * _e134)) {
        let _e137 = chord2_;
        if (_e137 > 0f) {
            let _e139 = chord2_;
            local_11 = (1f / _e139);
        } else {
            local_11 = 0f;
        }
        let _e141 = local_11;
        invChord2_ = _e141;
        let _e142 = (*b0_);
        let _e143 = chord;
        let _e146 = invChord2_;
        u = clamp((-(dot(_e142, _e143)) * _e146), 0f, 1f);
        let _e149 = leg;
        let _e150 = chord;
        let _e152 = invChord2_;
        lambda = (dot(_e149, _e150) * _e152);
        let _e154 = u;
        let _e155 = lambda;
        let _e156 = lambda;
        let _e157 = lambda;
        let _e159 = lambda;
        let _e162 = u;
        t_7 = clamp((_e154 / max((_e155 + sqrt(max(((_e156 * _e157) + ((1f - (2f * _e159)) * _e162)), 0f))), 0.00000000000000000001f)), 0f, 1f);
    } else {
        let _e171 = b_3;
        let _e172 = (*b2_);
        let _e173 = (*b1_);
        let _e176 = d_3;
        let _e177 = leg;
        let _e180 = a_5;
        let _e181 = chord;
        gradient_1 = (((((_e172 - _e173) * _e171) + (_e177 * _e176)) + (_e181 * _e180)) * 2f);
        let _e186 = gradient_1[1u];
        let _e188 = gradient_1[0u];
        gradient_1 = vec2<f32>(_e186, -(_e188));
        let _e191 = gradient_1;
        let _e192 = gradient_1;
        gradient2_ = dot(_e191, _e192);
        let _e194 = gradient2_;
        let _e195 = s_1;
        let _e197 = s_1;
        let _e199 = chord2_;
        if (_e194 < (((0.000001f * _e195) * _e197) * _e199)) {
            let _e202 = (*b0_);
            let _e203 = (*b0_);
            let _e205 = (*b2_);
            let _e206 = (*b2_);
            t_7 = select(1f, 0f, (dot(_e202, _e203) < dot(_e205, _e206)));
        } else {
            let _e210 = (*b0_);
            let _e211 = b_3;
            let _e212 = d_3;
            let _e214 = a_5;
            let _e215 = a_5;
            let _e218 = gradient_1;
            let _e220 = gradient2_;
            b0p = (_e210 + ((_e218 * ((_e211 * _e212) - (_e214 * _e215))) / vec2(_e220)));
            let _e224 = b0p;
            param_78 = _e224;
            let _e225 = chord;
            param_79 = _e225;
            let _e226 = det_u0028_vf2_u003b_vf2_u003b((&param_78), (&param_79));
            let _e227 = leg;
            param_80 = _e227;
            let _e228 = b0p;
            param_81 = _e228;
            let _e229 = det_u0028_vf2_u003b_vf2_u003b((&param_80), (&param_81));
            let _e232 = s_1;
            t_7 = clamp(((_e226 + (2f * _e229)) / _e232), 0f, 1f);
        }
    }
    let _e235 = (*b0_);
    let _e236 = leg;
    let _e238 = chord;
    let _e239 = leg;
    let _e242 = t_7;
    let _e245 = t_7;
    v = (_e235 + (((_e236 * 2f) + ((_e238 - (_e239 * 2f)) * _e242)) * _e245));
    let _e248 = v;
    let _e249 = v;
    d2_1 = dot(_e248, _e249);
    let _e251 = d2_1;
    let _e252 = (*dist2_1);
    if (_e251 < _e252) {
        let _e254 = d2_1;
        (*dist2_1) = _e254;
        let _e255 = v;
        (*near_1) = _e255;
    }
    return;
}

fn blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b(a_6: ptr<function, vec2<f32>>, b_4: ptr<function, vec2<f32>>, c_3: ptr<function, vec2<f32>>, y_1: ptr<function, f32>, interval: ptr<function, f32>, invRadius: ptr<function, f32>, winding_2: ptr<function, f32>) {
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

    let _e89 = (*a_6)[1u];
    let _e90 = (*y_1);
    let _e93 = (*b_4)[1u];
    let _e94 = (*y_1);
    let _e97 = (*c_3)[1u];
    let _e98 = (*y_1);
    param_82 = (_e89 - _e90);
    param_83 = (_e93 - _e94);
    param_84 = (_e97 - _e98);
    let _e100 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_82), (&param_83), (&param_84));
    code_2 = _e100;
    let _e102 = code_2[0u];
    let _e104 = code_2[1u];
    if ((_e102 + _e104) == 0f) {
        return;
    }
    let _e107 = (*y_1);
    let _e108 = (*invRadius);
    u_1 = (_e107 * _e108);
    let _e110 = u_1;
    let _e111 = u_1;
    let _e114 = (*interval);
    let _e116 = (*invRadius);
    weight = ((1f - (_e110 * _e111)) * ((0.375f * _e114) * _e116));
    let _e120 = (*a_6)[0u];
    let _e122 = (*a_6)[1u];
    let _e123 = (*y_1);
    let _e127 = (*b_4)[0u];
    let _e129 = (*b_4)[1u];
    let _e130 = (*y_1);
    let _e134 = (*c_3)[0u];
    let _e136 = (*c_3)[1u];
    let _e137 = (*y_1);
    param_85 = vec2<f32>(_e120, (_e122 - _e123));
    param_86 = vec2<f32>(_e127, (_e129 - _e130));
    param_87 = vec2<f32>(_e134, (_e136 - _e137));
    let _e140 = rootsX_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_85), (&param_86), (&param_87));
    let _e141 = (*invRadius);
    x_2 = (_e140 * _e141);
    let _e144 = code_2[0u];
    if (_e144 > 0f) {
        let _e146 = weight;
        let _e148 = x_2[0u];
        let _e151 = (*winding_2);
        (*winding_2) = (_e151 + (_e146 * smoothstep(-1f, 1f, _e148)));
    }
    let _e154 = code_2[1u];
    if (_e154 > 0f) {
        let _e156 = weight;
        let _e158 = x_2[1u];
        let _e161 = (*winding_2);
        (*winding_2) = (_e161 - (_e156 * smoothstep(-1f, 1f, _e158)));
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
    var phi_1028_: bool;

    let _e122 = (*a_7)[1u];
    let _e124 = (*c_4)[1u];
    yMin = min(_e122, _e124);
    let _e127 = (*a_7)[1u];
    let _e129 = (*c_4)[1u];
    yMax = max(_e127, _e129);
    let _e132 = (*a_7)[1u];
    let _e134 = (*b_5)[1u];
    let _e138 = (*c_4)[1u];
    curve = ((_e132 - (2f * _e134)) + _e138);
    let _e140 = curve;
    if (_e140 != 0f) {
        let _e143 = (*a_7)[1u];
        let _e145 = (*b_5)[1u];
        let _e147 = curve;
        local_12 = ((_e143 - _e145) / _e147);
    } else {
        local_12 = 0f;
    }
    let _e149 = local_12;
    tExtremum = _e149;
    let _e150 = tExtremum;
    let _e152 = tExtremum;
    if ((_e150 > 0f) && (_e152 < 1f)) {
        let _e155 = curve;
        let _e156 = tExtremum;
        let _e159 = (*b_5)[1u];
        let _e161 = (*a_7)[1u];
        let _e165 = tExtremum;
        let _e168 = (*a_7)[1u];
        local_13 = ((((_e155 * _e156) + (2f * (_e159 - _e161))) * _e165) + _e168);
    } else {
        let _e170 = yMax;
        local_13 = _e170;
    }
    let _e171 = local_13;
    yExtremum = _e171;
    let _e172 = yMax;
    let _e173 = yMin;
    ySpan = (_e172 - _e173);
    spans = 2f;
    if true {
        let _e175 = (*xSpan);
        let _e176 = ySpan;
        let _e177 = (*radius);
        let _e181 = ySpan;
        let _e185 = (*invRadius_1);
        spans = clamp(ceil(((((_e175 * min(_e176, (2f * _e177))) / max(_e181, 0.00000000000000000001f)) * 0.5f) * _e185)), 2f, 3f);
    }
    let _e189 = yMin;
    let _e190 = (*radius);
    spanLo = max(_e189, -(_e190));
    let _e193 = yMax;
    let _e194 = (*radius);
    let _e196 = spanLo;
    let _e198 = spans;
    interval_1 = ((min(_e193, _e194) - _e196) / _e198);
    let _e200 = interval_1;
    if (_e200 > 0f) {
        i_1 = 0i;
        loop {
            let _e202 = i_1;
            if (_e202 < 3i) {
                phi_1028_ = true;
                if true {
                    let _e204 = i_1;
                    let _e206 = spans;
                    phi_1028_ = (f32(_e204) >= _e206);
                }
                let _e209 = phi_1028_;
                if _e209 {
                    break;
                }
                let _e210 = spanLo;
                let _e211 = interval_1;
                let _e212 = i_1;
                y_2 = (_e210 + (_e211 * f32(_e212)));
                let _e216 = y_2;
                let _e217 = interval_1;
                let _e220 = (*a_7);
                param_88 = _e220;
                let _e221 = (*b_5);
                param_89 = _e221;
                let _e222 = (*c_4);
                param_90 = _e222;
                param_91 = (_e216 + (_e217 * 0.21132486f));
                let _e223 = interval_1;
                param_92 = _e223;
                let _e224 = (*invRadius_1);
                param_93 = _e224;
                let _e225 = (*winding_3);
                param_94 = _e225;
                blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_88), (&param_89), (&param_90), (&param_91), (&param_92), (&param_93), (&param_94));
                let _e226 = param_94;
                (*winding_3) = _e226;
                let _e227 = y_2;
                let _e228 = interval_1;
                let _e231 = (*a_7);
                param_95 = _e231;
                let _e232 = (*b_5);
                param_96 = _e232;
                let _e233 = (*c_4);
                param_97 = _e233;
                param_98 = (_e227 + (_e228 * 0.7886751f));
                let _e234 = interval_1;
                param_99 = _e234;
                let _e235 = (*invRadius_1);
                param_100 = _e235;
                let _e236 = (*winding_3);
                param_101 = _e236;
                blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_95), (&param_96), (&param_97), (&param_98), (&param_99), (&param_100), (&param_101));
                let _e237 = param_101;
                (*winding_3) = _e237;
                continue;
            } else {
                break;
            }
            continuing {
                let _e238 = i_1;
                i_1 = (_e238 + 1i);
            }
        }
    }
    let _e240 = yExtremum;
    let _e241 = yMax;
    let _e243 = (*radius);
    tipLo = max(min(_e240, _e241), -(_e243));
    let _e246 = yExtremum;
    let _e247 = yMin;
    let _e249 = (*radius);
    let _e251 = tipLo;
    tip = (min(max(_e246, _e247), _e249) - _e251);
    let _e253 = tip;
    if (_e253 > 0f) {
        let _e255 = tipLo;
        let _e256 = tip;
        let _e259 = (*a_7);
        param_102 = _e259;
        let _e260 = (*b_5);
        param_103 = _e260;
        let _e261 = (*c_4);
        param_104 = _e261;
        param_105 = (_e255 + (_e256 * 0.21132486f));
        let _e262 = tip;
        param_106 = _e262;
        let _e263 = (*invRadius_1);
        param_107 = _e263;
        let _e264 = (*winding_3);
        param_108 = _e264;
        blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_102), (&param_103), (&param_104), (&param_105), (&param_106), (&param_107), (&param_108));
        let _e265 = param_108;
        (*winding_3) = _e265;
        let _e266 = tipLo;
        let _e267 = tip;
        let _e270 = (*a_7);
        param_109 = _e270;
        let _e271 = (*b_5);
        param_110 = _e271;
        let _e272 = (*c_4);
        param_111 = _e272;
        param_112 = (_e266 + (_e267 * 0.7886751f));
        let _e273 = tip;
        param_113 = _e273;
        let _e274 = (*invRadius_1);
        param_114 = _e274;
        let _e275 = (*winding_3);
        param_115 = _e275;
        blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_109), (&param_110), (&param_111), (&param_112), (&param_113), (&param_114), (&param_115));
        let _e276 = param_115;
        (*winding_3) = _e276;
    }
    return;
}

fn wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b(y1_1: ptr<function, f32>, y2_1: ptr<function, f32>, y3_1: ptr<function, f32>) -> f32 {
    var code_3: vec2<f32>;
    var param_116: f32;
    var param_117: f32;
    var param_118: f32;

    let _e78 = (*y1_1);
    param_116 = _e78;
    let _e79 = (*y2_1);
    param_117 = _e79;
    let _e80 = (*y3_1);
    param_118 = _e80;
    let _e81 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_116), (&param_117), (&param_118));
    code_3 = _e81;
    let _e83 = code_3[0u];
    let _e85 = code_3[1u];
    return (_e83 - _e85);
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
    var c_5: vec2<f32>;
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
    var local_15: f32;
    var param_160: f32;
    var param_161: f32;
    var param_162: f32;
    var param_163: vec2<f32>;
    var param_164: vec2<f32>;
    var param_165: vec2<f32>;
    var param_166: f32;
    var alpha_1: f32;
    var local_16: f32;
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
    var local_17: f32;
    var phi_1211_: bool;
    var phi_1212_: bool;
    var phi_1455_: bool;

    let _e186 = (*dpdx_3);
    let _e188 = (*dpdy_3);
    footprint = (abs(_e186) + abs(_e188));
    let _e192 = footprint[0u];
    let _e194 = footprint[1u];
    footprintMax = max(_e192, _e194);
    let _e196 = footprintMax;
    let _e197 = (*aaScale_1);
    aa_1 = max((_e196 * _e197), 0.00000000000000000001f);
    let _e201 = footprint[0u];
    let _e202 = (*aaScale_1);
    invAaX_1 = (1f / max((_e201 * _e202), 0.00000000000000000001f));
    radius_1 = 0f;
    invRadius_2 = 0f;
    innerFade = 1f;
    inner = false;
    innerBlend = false;
    blur = false;
    let _e207 = (*feather)[0u];
    if (_e207 >= 0f) {
        let _e210 = (*feather)[0u];
        let _e211 = aa_1;
        radius_1 = max(_e210, (_e211 * 0.5f));
        let _e214 = radius_1;
        invRadius_2 = (1f / _e214);
        let _e217 = (*feather)[3u];
        inner = (_e217 > 0.5f);
        let _e219 = inner;
        if _e219 {
            let _e221 = (*feather)[0u];
            blur = (_e221 > 0f);
            let _e223 = blur;
            if _e223 {
                let _e225 = (*feather)[0u];
                let _e226 = footprintMax;
                innerFade = min((_e225 / max(_e226, 0.00000000000000000001f)), 1f);
                let _e230 = innerFade;
                let _e231 = (_e230 < 1f);
                phi_1212_ = _e231;
                if _e231 {
                    let _e233 = (*feather)[1u];
                    let _e234 = (_e233 != 0f);
                    phi_1211_ = _e234;
                    if !(_e234) {
                        let _e237 = (*feather)[2u];
                        phi_1211_ = (_e237 != 0f);
                    }
                    let _e240 = phi_1211_;
                    phi_1212_ = _e240;
                }
                let _e242 = phi_1212_;
                innerBlend = _e242;
            }
        } else {
            let _e244 = (*feather)[0u];
            let _e246 = footprint[0u];
            let _e248 = footprint[1u];
            blur = (_e244 > (min(_e246, _e248) * 0.5f));
        }
    }
    let _e252 = blur;
    let _e254 = innerBlend;
    crisp = (!(_e252) || _e254);
    let _e256 = aa_1;
    let _e257 = radius_1;
    let _e259 = inner;
    if _e259 {
        let _e261 = (*shapeShift)[0u];
        local_14 = abs(_e261);
    } else {
        local_14 = 0f;
    }
    let _e263 = local_14;
    window = ((_e256 + _e257) + _e263);
    dist2_2 = 100000000000000000000f;
    winding_4 = 0f;
    crossWeight_2 = 0f;
    blurWinding = 0f;
    shapeDist2_ = 100000000000000000000f;
    shapeWinding = 0f;
    shapeCrossWeight = 0f;
    near_2 = vec2<f32>(0f, 0f);
    shapeNear = vec2<f32>(0f, 0f);
    let _e266 = (*slab)[1u];
    count = i32(_e266);
    let _e269 = (*slab)[0u];
    indexTexel = _e269;
    i_2 = 0i;
    loop {
        let _e270 = i_2;
        if (_e270 < 256i) {
            let _e272 = i_2;
            let _e273 = count;
            if (_e272 >= _e273) {
                break;
            }
            let _e275 = indexTexel;
            param_119 = _e275;
            let _e276 = fetch_u0028_f1_u003b((&param_119));
            indices = _e276;
            let _e277 = indexTexel;
            indexTexel = (_e277 + 1f);
            lane = 0i;
            loop {
                let _e279 = lane;
                if (_e279 < 4i) {
                    let _e281 = i_2;
                    let _e282 = lane;
                    let _e284 = count;
                    if ((_e281 + _e282) >= _e284) {
                        break;
                    }
                    let _e287 = (*slab)[0u];
                    let _e289 = indices[0u];
                    segment = (_e287 - _e289);
                    let _e291 = indices;
                    indices = _e291.yzwx;
                    let _e293 = segment;
                    param_120 = _e293;
                    let _e294 = fetch_u0028_f1_u003b((&param_120));
                    ys = _e294;
                    let _e296 = ys[0u];
                    let _e298 = (*p_3)[1u];
                    ay_1 = (_e296 - _e298);
                    let _e301 = ys[1u];
                    let _e303 = (*p_3)[1u];
                    by = (_e301 - _e303);
                    let _e306 = ys[2u];
                    let _e308 = (*p_3)[1u];
                    cy = (_e306 - _e308);
                    let _e311 = ys[3u];
                    let _e313 = (*p_3)[0u];
                    xLo = (_e311 - _e313);
                    let _e315 = xLo;
                    let _e316 = window;
                    if (_e315 > _e316) {
                        let _e318 = blur;
                        if _e318 {
                            let _e319 = ay_1;
                            let _e320 = invRadius_2;
                            let _e323 = cy;
                            let _e324 = invRadius_2;
                            let _e328 = blurWinding;
                            blurWinding = (_e328 + (smoothstep(-1f, 1f, (_e319 * _e320)) - smoothstep(-1f, 1f, (_e323 * _e324))));
                        }
                        let _e330 = crisp;
                        if _e330 {
                            let _e331 = ay_1;
                            param_121 = _e331;
                            let _e332 = by;
                            param_122 = _e332;
                            let _e333 = cy;
                            param_123 = _e333;
                            let _e334 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_121), (&param_122), (&param_123));
                            let _e335 = winding_4;
                            winding_4 = (_e335 + _e334);
                        }
                        let _e337 = inner;
                        if _e337 {
                            let _e338 = ay_1;
                            let _e340 = (*shapeShift)[1u];
                            let _e342 = by;
                            let _e344 = (*shapeShift)[1u];
                            let _e346 = cy;
                            let _e348 = (*shapeShift)[1u];
                            param_124 = (_e338 + _e340);
                            param_125 = (_e342 + _e344);
                            param_126 = (_e346 + _e348);
                            let _e350 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_124), (&param_125), (&param_126));
                            let _e351 = shapeWinding;
                            shapeWinding = (_e351 + _e350);
                        }
                        continue;
                    }
                    let _e353 = segment;
                    param_127 = (_e353 + 1f);
                    let _e355 = fetch_u0028_f1_u003b((&param_127));
                    xs = _e355;
                    let _e357 = xs[3u];
                    let _e359 = (*p_3)[0u];
                    xHi = (_e357 - _e359);
                    let _e361 = xHi;
                    let _e362 = window;
                    if (_e361 < -(_e362)) {
                        continue;
                    }
                    let _e366 = xs[0u];
                    let _e368 = (*p_3)[0u];
                    let _e370 = ay_1;
                    a_8 = vec2<f32>((_e366 - _e368), _e370);
                    let _e373 = xs[1u];
                    let _e375 = (*p_3)[0u];
                    let _e377 = by;
                    b_6 = vec2<f32>((_e373 - _e375), _e377);
                    let _e380 = xs[2u];
                    let _e382 = (*p_3)[0u];
                    let _e384 = cy;
                    c_5 = vec2<f32>((_e380 - _e382), _e384);
                    let _e386 = blur;
                    if _e386 {
                        let _e387 = xHi;
                        let _e388 = xLo;
                        let _e390 = a_8;
                        param_128 = _e390;
                        let _e391 = b_6;
                        param_129 = _e391;
                        let _e392 = c_5;
                        param_130 = _e392;
                        param_131 = (_e387 - _e388);
                        let _e393 = radius_1;
                        param_132 = _e393;
                        let _e394 = invRadius_2;
                        param_133 = _e394;
                        let _e395 = blurWinding;
                        param_134 = _e395;
                        blurSegment_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_128), (&param_129), (&param_130), (&param_131), (&param_132), (&param_133), (&param_134));
                        let _e396 = param_134;
                        blurWinding = _e396;
                    }
                    let _e397 = crisp;
                    phi_1455_ = _e397;
                    if _e397 {
                        let _e398 = xHi;
                        let _e399 = aa_1;
                        phi_1455_ = (_e398 >= -(_e399));
                    }
                    let _e403 = phi_1455_;
                    if _e403 {
                        if true {
                            let _e404 = xLo;
                            let _e405 = xHi;
                            dx_1 = max(max(_e404, -(_e405)), 0f);
                            let _e409 = dx_1;
                            let _e410 = dx_1;
                            let _e412 = dist2_2;
                            if ((_e409 * _e410) < _e412) {
                                let _e414 = a_8;
                                param_135 = _e414;
                                let _e415 = b_6;
                                param_136 = _e415;
                                let _e416 = c_5;
                                param_137 = _e416;
                                let _e417 = dist2_2;
                                param_138 = _e417;
                                let _e418 = near_2;
                                param_139 = _e418;
                                nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b((&param_135), (&param_136), (&param_137), (&param_138), (&param_139));
                                let _e419 = param_138;
                                dist2_2 = _e419;
                                let _e420 = param_139;
                                near_2 = _e420;
                            }
                        }
                        let _e421 = a_8;
                        param_140 = _e421;
                        let _e422 = b_6;
                        param_141 = _e422;
                        let _e423 = c_5;
                        param_142 = _e423;
                        let _e424 = invAaX_1;
                        param_143 = _e424;
                        let _e425 = winding_4;
                        param_144 = _e425;
                        let _e426 = crossWeight_2;
                        param_145 = _e426;
                        crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b((&param_140), (&param_141), (&param_142), (&param_143), (&param_144), (&param_145));
                        let _e427 = param_144;
                        winding_4 = _e427;
                        let _e428 = param_145;
                        crossWeight_2 = _e428;
                    }
                    let _e429 = inner;
                    if _e429 {
                        let _e430 = a_8;
                        let _e431 = (*shapeShift);
                        sa = (_e430 + _e431);
                        let _e433 = b_6;
                        let _e434 = (*shapeShift);
                        sb = (_e433 + _e434);
                        let _e436 = c_5;
                        let _e437 = (*shapeShift);
                        sc = (_e436 + _e437);
                        let _e439 = xLo;
                        let _e441 = (*shapeShift)[0u];
                        shapeLo = (_e439 + _e441);
                        let _e443 = xHi;
                        let _e445 = (*shapeShift)[0u];
                        shapeHi = (_e443 + _e445);
                        let _e447 = shapeLo;
                        let _e448 = aa_1;
                        if (_e447 > _e448) {
                            let _e451 = sa[1u];
                            param_146 = _e451;
                            let _e453 = sb[1u];
                            param_147 = _e453;
                            let _e455 = sc[1u];
                            param_148 = _e455;
                            let _e456 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_146), (&param_147), (&param_148));
                            let _e457 = shapeWinding;
                            shapeWinding = (_e457 + _e456);
                        } else {
                            let _e459 = shapeHi;
                            let _e460 = aa_1;
                            if (_e459 >= -(_e460)) {
                                if true {
                                    let _e463 = shapeLo;
                                    let _e464 = shapeHi;
                                    shapeDx = max(max(_e463, -(_e464)), 0f);
                                    let _e468 = shapeDx;
                                    let _e469 = shapeDx;
                                    let _e471 = shapeDist2_;
                                    if ((_e468 * _e469) < _e471) {
                                        let _e473 = sa;
                                        param_149 = _e473;
                                        let _e474 = sb;
                                        param_150 = _e474;
                                        let _e475 = sc;
                                        param_151 = _e475;
                                        let _e476 = shapeDist2_;
                                        param_152 = _e476;
                                        let _e477 = shapeNear;
                                        param_153 = _e477;
                                        nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b((&param_149), (&param_150), (&param_151), (&param_152), (&param_153));
                                        let _e478 = param_152;
                                        shapeDist2_ = _e478;
                                        let _e479 = param_153;
                                        shapeNear = _e479;
                                    }
                                }
                                let _e480 = sa;
                                param_154 = _e480;
                                let _e481 = sb;
                                param_155 = _e481;
                                let _e482 = sc;
                                param_156 = _e482;
                                let _e483 = invAaX_1;
                                param_157 = _e483;
                                let _e484 = shapeWinding;
                                param_158 = _e484;
                                let _e485 = shapeCrossWeight;
                                param_159 = _e485;
                                crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b((&param_154), (&param_155), (&param_156), (&param_157), (&param_158), (&param_159));
                                let _e486 = param_158;
                                shapeWinding = _e486;
                                let _e487 = param_159;
                                shapeCrossWeight = _e487;
                            }
                        }
                    }
                    continue;
                } else {
                    break;
                }
                continuing {
                    let _e488 = lane;
                    lane = (_e488 + 1i);
                }
            }
            continue;
        } else {
            break;
        }
        continuing {
            let _e490 = i_2;
            i_2 = (_e490 + 4i);
        }
    }
    let _e492 = crisp;
    if _e492 {
        let _e493 = winding_4;
        param_160 = _e493;
        let _e494 = crossWeight_2;
        param_161 = _e494;
        let _e495 = dist2_2;
        param_162 = _e495;
        let _e496 = near_2;
        param_163 = _e496;
        let _e497 = (*dpdx_3);
        param_164 = _e497;
        let _e498 = (*dpdy_3);
        param_165 = _e498;
        let _e499 = (*aaScale_1);
        param_166 = _e499;
        let _e500 = crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b((&param_160), (&param_161), (&param_162), (&param_163), (&param_164), (&param_165), (&param_166));
        local_15 = _e500;
    } else {
        local_15 = 0f;
    }
    let _e501 = local_15;
    fillAlpha = _e501;
    let _e502 = blur;
    if _e502 {
        let _e503 = blurWinding;
        local_16 = min(abs(_e503), 1f);
    } else {
        let _e506 = fillAlpha;
        local_16 = _e506;
    }
    let _e507 = local_16;
    alpha_1 = _e507;
    let _e508 = inner;
    if !(_e508) {
        let _e510 = alpha_1;
        return _e510;
    }
    let _e511 = shapeWinding;
    param_167 = _e511;
    let _e512 = shapeCrossWeight;
    param_168 = _e512;
    let _e513 = shapeDist2_;
    param_169 = _e513;
    let _e514 = shapeNear;
    param_170 = _e514;
    let _e515 = (*dpdx_3);
    param_171 = _e515;
    let _e516 = (*dpdy_3);
    param_172 = _e516;
    let _e517 = (*aaScale_1);
    param_173 = _e517;
    let _e518 = crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b((&param_167), (&param_168), (&param_169), (&param_170), (&param_171), (&param_172), (&param_173));
    shapeAlpha = _e518;
    let _e519 = shapeAlpha;
    let _e520 = fillAlpha;
    crispInner = max((_e519 - _e520), 0f);
    let _e523 = blur;
    if !(_e523) {
        let _e525 = crispInner;
        return _e525;
    }
    let _e526 = alpha_1;
    let _e528 = shapeAlpha;
    shadow = ((1f - _e526) * _e528);
    let _e530 = innerBlend;
    if _e530 {
        let _e531 = crispInner;
        let _e532 = shadow;
        let _e533 = innerFade;
        local_17 = mix(_e531, _e532, _e533);
    } else {
        let _e535 = shadow;
        let _e536 = innerFade;
        local_17 = (_e535 * _e536);
    }
    let _e538 = local_17;
    return _e538;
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
    var local_18: vec4<f32>;
    var param_175: f32;
    var p_4: vec2<f32>;
    var alpha_2: f32;
    var param_176: vec4<f32>;
    var param_177: vec2<f32>;
    var param_178: vec2<f32>;
    var param_179: vec2<f32>;
    var param_180: vec2<f32>;
    var param_181: f32;
    var param_182: vec4<f32>;
    var color_7: vec4<f32>;
    var param_183: f32;
    var paintColor: vec4<f32>;
    var local_19: vec4<f32>;
    var param_184: f32;
    var param_185: vec2<f32>;
    var param_186: vec2<f32>;
    var param_187: vec2<f32>;
    var param_188: bool;
    var darkColor: vec4<f32>;
    var param_189: f32;
    var style: vec4<f32>;
    var param_190: f32;
    var param_191: vec2<f32>;

    paintRecord = -1f;
    featherRecord = -1f;
    aaScale_2 = 1f;
    dark = false;
    (*gradient_2) = false;
    (*polygonRecord) = -1f;
    let _e111 = (*slab_1)[3u];
    if (_e111 >= 0f) {
        let _e114 = (*slab_1)[3u];
        if (_e114 <= 1f) {
            let _e117 = (*slab_1)[3u];
            aaScale_2 = _e117;
        } else {
            let _e119 = (*slab_1)[3u];
            paintRecord = (_e119 - 2f);
        }
    } else {
        let _e122 = (*slab_1)[3u];
        if (_e122 <= -2f) {
            let _e125 = (*slab_1)[3u];
            featherRecord = (-(_e125) - 2f);
        } else {
            let _e129 = (*slab_1)[2u];
            param_174 = (_e129 + 1f);
            let _e131 = fetch_u0028_f1_u003b((&param_174));
            appearance = _e131;
            let _e133 = appearance[0u];
            paintRecord = _e133;
            let _e135 = appearance[1u];
            featherRecord = _e135;
            let _e137 = appearance[2u];
            aaScale_2 = _e137;
            let _e139 = appearance[3u];
            polygonBits = floor((_e139 * 0.5f));
            let _e143 = appearance[3u];
            let _e144 = polygonBits;
            dark = ((_e143 - (_e144 * 2f)) > 0.5f);
            let _e148 = polygonBits;
            (*polygonRecord) = (_e148 - 1f);
        }
    }
    let _e150 = featherRecord;
    if (_e150 >= 0f) {
        let _e152 = featherRecord;
        param_175 = _e152;
        let _e153 = fetch_u0028_f1_u003b((&param_175));
        local_18 = _e153;
    } else {
        local_18 = vec4<f32>(-1f, 0f, 0f, 0f);
    }
    let _e154 = local_18;
    feather_1 = _e154;
    let _e155 = v_local_1;
    let _e156 = feather_1;
    p_4 = (_e155 - _e156.yz);
    let _e159 = p_4;
    let _e160 = v_local_1;
    let _e162 = (*slab_1);
    param_176 = _e162;
    let _e163 = p_4;
    param_177 = _e163;
    param_178 = (_e159 - _e160);
    let _e164 = (*dpdx_4);
    param_179 = _e164;
    let _e165 = (*dpdy_4);
    param_180 = _e165;
    let _e166 = aaScale_2;
    param_181 = _e166;
    let _e167 = feather_1;
    param_182 = _e167;
    let _e168 = coverage_u0028_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf4_u003b((&param_176), (&param_177), (&param_178), (&param_179), (&param_180), (&param_181), (&param_182));
    alpha_2 = _e168;
    let _e169 = alpha_2;
    (*covered) = (_e169 > 0f);
    let _e171 = (*covered);
    if !(_e171) {
        return vec4<f32>(0f, 0f, 0f, 0f);
    }
    let _e174 = (*slab_1)[2u];
    param_183 = _e174;
    let _e175 = fetch_u0028_f1_u003b((&param_183));
    color_7 = _e175;
    let _e176 = paintRecord;
    if (_e176 >= 0f) {
        let _e178 = paintRecord;
        param_184 = _e178;
        let _e179 = p_4;
        param_185 = _e179;
        let _e180 = (*dpdx_4);
        param_186 = _e180;
        let _e181 = (*dpdy_4);
        param_187 = _e181;
        let _e182 = (*gradient_2);
        param_188 = _e182;
        let _e183 = paint_u0028_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_b1_u003b((&param_184), (&param_185), (&param_186), (&param_187), (&param_188));
        let _e184 = param_188;
        (*gradient_2) = _e184;
        local_19 = _e183;
    } else {
        local_19 = vec4<f32>(1f, 1f, 1f, 1f);
    }
    let _e185 = local_19;
    paintColor = _e185;
    let _e186 = dark;
    if _e186 {
        let _e188 = (*slab_1)[2u];
        param_189 = (_e188 + 2f);
        let _e190 = fetch_u0028_f1_u003b((&param_189));
        darkColor = _e190;
        let _e192 = (*slab_1)[2u];
        param_190 = (_e192 + 3f);
        let _e194 = fetch_u0028_f1_u003b((&param_190));
        style = _e194;
        let _e195 = style;
        let _e196 = paintColor;
        paintColor = (_e196 * _e195);
        let _e198 = darkColor;
        let _e201 = paintColor[3u];
        let _e202 = paintColor;
        let _e207 = color_7;
        let _e209 = paintColor;
        let _e212 = ((_e198.xyz * (vec3(_e201) - _e202.xyz)) + (_e207.xyz * _e209.xyz));
        let _e214 = paintColor[3u];
        let _e216 = color_7[3u];
        color_7 = vec4<f32>(_e212.x, _e212.y, _e212.z, (_e214 * _e216));
    } else {
        let _e222 = paintColor;
        let _e223 = color_7;
        color_7 = (_e223 * _e222);
    }
    let _e225 = alpha_2;
    if (false && (_e225 < 1f)) {
        let _e228 = alpha_2;
        let _e229 = gl_FragCoord_1;
        param_191 = _e229.xy;
        let _e231 = dither_u0028_vf2_u003b((&param_191));
        alpha_2 = clamp((_e228 + (_e231 * 0.003921569f)), 0f, 1f);
    }
    let _e235 = color_7;
    let _e236 = alpha_2;
    return (_e235 * _e236);
}

fn featherColor_u0028_vf4_u003b(slab_2: ptr<function, vec4<f32>>) -> vec4<f32> {
    var mapping_1: vec4<f32>;
    var param_192: f32;
    var color_8: vec4<f32>;
    var param_193: f32;
    var param_194: vec2<f32>;
    var param_195: f32;

    let _e79 = (*slab_2)[0u];
    param_192 = _e79;
    let _e80 = fetch_u0028_f1_u003b((&param_192));
    mapping_1 = _e80;
    let _e82 = (*slab_2)[0u];
    param_193 = (_e82 + 2f);
    let _e84 = fetch_u0028_f1_u003b((&param_193));
    color_8 = _e84;
    let _e85 = color_8;
    let _e86 = window_u0028_();
    let _e87 = mapping_1;
    let _e90 = mapping_1;
    param_194 = ((_e86 * _e87.xy) + _e90.zw);
    let _e93 = sample0_u0028_s21_u003b_vf2_u003b(u_feather_image, u_feather_sampler, (&param_194));
    let _e96 = (*slab_2)[2u];
    param_195 = _e96;
    let _e97 = clipSample_u0028_f1_u003b((&param_195));
    return (_e85 * (_e93.x * _e97));
}

fn main_1() {
    var dpdx_5: vec2<f32>;
    var dpdy_5: vec2<f32>;
    var slabTexel: f32;
    var slab_3: vec4<f32>;
    var param_196: f32;
    var color_9: vec4<f32>;
    var param_197: vec4<f32>;
    var covered_1: bool;
    var gradient_3: bool;
    var polygonRecord_1: f32;
    var param_198: vec4<f32>;
    var param_199: vec2<f32>;
    var param_200: vec2<f32>;
    var param_201: bool;
    var param_202: bool;
    var param_203: f32;
    var param_204: vec4<f32>;
    var param_205: vec4<f32>;
    var param_206: vec4<f32>;
    var color_10: vec4<f32>;
    var param_207: vec4<f32>;
    var param_208: vec2<f32>;
    var param_209: vec2<f32>;
    var param_210: bool;
    var param_211: bool;
    var param_212: f32;
    var param_213: vec4<f32>;
    var param_214: f32;
    var param_215: vec2<f32>;
    var param_216: f32;
    var param_217: vec4<f32>;
    var phi_2963_: bool;

    let _e102 = v_local_1;
    let _e103 = dpdx(_e102);
    dpdx_5 = _e103;
    let _e104 = v_local_1;
    let _e105 = dpdy(_e104);
    dpdy_5 = _e105;
    let _e106 = v_slab_1;
    slabTexel = _e106;
    let _e107 = slabTexel;
    param_196 = _e107;
    let _e108 = fetch_u0028_f1_u003b((&param_196));
    slab_3 = _e108;
    let _e111 = unnamed.u_flags[2u];
    if (_e111 != 0f) {
        let _e114 = slab_3[1u];
        if (_e114 < 0f) {
            let _e116 = slab_3;
            param_197 = _e116;
            let _e117 = featherColor_u0028_vf4_u003b((&param_197));
            color_9 = _e117;
        } else {
            let _e118 = slab_3;
            param_198 = _e118;
            let _e119 = dpdx_5;
            param_199 = _e119;
            let _e120 = dpdy_5;
            param_200 = _e120;
            let _e121 = shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b((&param_198), (&param_199), (&param_200), (&param_201), (&param_202), (&param_203));
            let _e122 = param_201;
            covered_1 = _e122;
            let _e123 = param_202;
            gradient_3 = _e123;
            let _e124 = param_203;
            polygonRecord_1 = _e124;
            color_9 = _e121;
        }
        let _e125 = color_9;
        param_204 = _e125;
        let _e126 = coverageOutput_u0028_vf4_u003b((&param_204));
        fragColor = _e126;
        return;
    }
    let _e128 = slab_3[1u];
    if (_e128 < 0f) {
        let _e130 = slab_3;
        param_205 = _e130;
        let _e131 = featherColor_u0028_vf4_u003b((&param_205));
        fragColor = _e131;
        let _e132 = fragColor;
        param_206 = _e132;
        let _e133 = preblendOutput_u0028_vf4_u003b((&param_206));
        fragColor = _e133;
        return;
    }
    let _e134 = slab_3;
    param_207 = _e134;
    let _e135 = dpdx_5;
    param_208 = _e135;
    let _e136 = dpdy_5;
    param_209 = _e136;
    let _e137 = shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b((&param_207), (&param_208), (&param_209), (&param_210), (&param_211), (&param_212));
    let _e138 = param_210;
    covered_1 = _e138;
    let _e139 = param_211;
    gradient_3 = _e139;
    let _e140 = param_212;
    polygonRecord_1 = _e140;
    color_10 = _e137;
    let _e141 = covered_1;
    if !(_e141) {
        param_213 = vec4<f32>(0f, 0f, 0f, 0f);
        let _e145 = unnamed.u_flags[1u];
        param_214 = _e145;
        let _e146 = spinePreblend_u0028_vf4_u003b_f1_u003b((&param_213), (&param_214));
        fragColor = _e146;
        return;
    }
    let _e147 = gradient_3;
    let _e148 = (true && _e147);
    phi_2963_ = _e148;
    if _e148 {
        let _e150 = color_10[3u];
        phi_2963_ = (_e150 > 0.99607843f);
    }
    let _e153 = phi_2963_;
    if _e153 {
        let _e154 = color_10;
        let _e156 = gl_FragCoord_1;
        param_215 = (_e156.xy + vec2<f32>(0f, 0f));
        let _e159 = dither_u0028_vf2_u003b((&param_215));
        let _e165 = clamp((_e154.xyz + vec3((_e159 * 0.003921569f))), vec3(0f), vec3(1f));
        color_10[0u] = _e165.x;
        color_10[1u] = _e165.y;
        color_10[2u] = _e165.z;
    }
    let _e172 = color_10;
    let _e173 = polygonRecord_1;
    param_216 = _e173;
    let _e174 = clipSample_u0028_f1_u003b((&param_216));
    fragColor = (_e172 * _e174);
    let _e176 = fragColor;
    param_217 = _e176;
    let _e177 = preblendOutput_u0028_vf4_u003b((&param_217));
    fragColor = _e177;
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
