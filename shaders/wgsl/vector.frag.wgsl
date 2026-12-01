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
    let _e77 = (*uv);
    let _e78 = textureSampleLevel(s_image, s_sampler, _e77, 0f);
    return _e78;
}

fn window_u0028_() -> vec2<f32> {
    let _e74 = v_position_1;
    let _e77 = v_position_1[2u];
    let _e81 = unnamed.u_viewport;
    let _e85 = unnamed.u_viewport;
    return (((_e74.xy / vec2(_e77)) * _e81.zw) + _e85.xy);
}

fn fetch_u0028_f1_u003b(texel: ptr<function, f32>) -> vec4<f32> {
    var t: i32;

    let _e76 = (*texel);
    t = i32(_e76);
    let _e78 = t;
    let _e80 = t;
    let _e84 = textureLoad(u_data_image, vec2<i32>((_e78 & 255i), (_e80 >> bitcast<u32>(8i))), 0i);
    return _e84;
}

fn clipSample_u0028_f1_u003b(record: ptr<function, f32>) -> f32 {
    var mapping: vec4<f32>;
    var param: f32;
    var param_1: vec2<f32>;
    var param_2: vec2<f32>;

    let _e79 = (*record);
    if (_e79 >= 0f) {
        let _e81 = (*record);
        param = _e81;
        let _e82 = fetch_u0028_f1_u003b((&param));
        mapping = _e82;
        let _e83 = window_u0028_();
        let _e84 = mapping;
        let _e87 = mapping;
        param_1 = ((_e83 * _e84.xy) + _e87.zw);
        let _e90 = sample0_u0028_s21_u003b_vf2_u003b(u_clip_image, u_clip_sampler, (&param_1));
        return _e90.x;
    }
    let _e94 = unnamed.u_flags[3u];
    if (_e94 > 0.5f) {
        let _e96 = window_u0028_();
        let _e98 = unnamed.u_clipMap;
        let _e102 = unnamed.u_clipMap;
        param_2 = ((_e96 * _e98.xy) + _e102.zw);
        let _e105 = sample0_u0028_s21_u003b_vf2_u003b(u_clip_image, u_clip_sampler, (&param_2));
        return _e105.x;
    }
    return 1f;
}

fn dither_u0028_vf2_u003b(p: ptr<function, vec2<f32>>) -> f32 {
    let _e75 = (*p);
    return (fract((52.982918f * fract(dot(_e75, vec2<f32>(0.06711056f, 0.00583715f))))) - 0.5f);
}

fn clipRemap_u0028_f1_u003b_f1_u003b(c: ptr<function, f32>, perPixel: ptr<function, f32>) -> f32 {
    let _e76 = (*c);
    let _e79 = unnamed.u_clipMap[0u];
    let _e83 = unnamed.u_clipMap[1u];
    let _e84 = (*perPixel);
    let _e85 = (*c);
    let _e86 = (*c);
    return clamp((((_e76 - _e79) / max(_e83, min(_e84, (2f * min(_e85, (1f - _e86)))))) + 0.5f), 0f, 1f);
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

    let _e97 = unnamed.u_clipMap[3u];
    inverse = ((_e97 - (floor((_e97 / 2f)) * 2f)) > 0.5f);
    let _e103 = inverse;
    none = select(0f, 1f, _e103);
    let _e105 = inverse;
    if _e105 {
        let _e106 = (*alpha);
        let _e107 = (*value);
        local = (_e106 - _e107);
    } else {
        let _e109 = (*value);
        local = _e109;
    }
    let _e110 = local;
    let _e111 = (*alpha);
    let _e113 = none;
    let _e114 = none;
    c_1 = (vec2(_e110) + (vec2<f32>(_e113, (1f - _e114)) * (1f - _e111)));
    let _e120 = c_1;
    let _e121 = dpdx(_e120);
    dx = _e121;
    let _e122 = c_1;
    let _e123 = dpdy(_e122);
    dy = _e123;
    let _e124 = dx;
    let _e125 = dx;
    let _e127 = dy;
    let _e128 = dy;
    perPixel_1 = sqrt(((_e124 * _e125) + (_e127 * _e128)));
    let _e133 = c_1[0u];
    param_3 = _e133;
    let _e135 = perPixel_1[0u];
    param_4 = _e135;
    let _e136 = clipRemap_u0028_f1_u003b_f1_u003b((&param_3), (&param_4));
    over = _e136;
    let _e138 = c_1[1u];
    param_5 = _e138;
    let _e140 = perPixel_1[1u];
    param_6 = _e140;
    let _e141 = clipRemap_u0028_f1_u003b_f1_u003b((&param_5), (&param_6));
    full = _e141;
    let _e144 = unnamed.u_clipMap[2u];
    background = _e144;
    let _e145 = none;
    param_7 = (1f - _e145);
    param_8 = 0f;
    let _e147 = clipRemap_u0028_f1_u003b_f1_u003b((&param_7), (&param_8));
    let _e148 = background;
    range = (_e147 - _e148);
    let _e150 = range;
    if (_e150 != 0f) {
        let _e152 = full;
        let _e153 = over;
        let _e155 = range;
        local_1 = min((1f - ((_e152 - _e153) / _e155)), 1f);
    } else {
        local_1 = 0f;
    }
    let _e159 = local_1;
    a = _e159;
    let _e160 = over;
    let _e161 = a;
    let _e163 = background;
    let _e166 = vec3((_e160 - ((1f - _e161) * _e163)));
    let _e167 = a;
    return vec4<f32>(_e166.x, _e166.y, _e166.z, _e167);
}

fn clipLuminance_u0028_vf4_u003b(color: ptr<function, vec4<f32>>) -> f32 {
    let _e75 = (*color);
    return dot(_e75.xyz, vec3<f32>(0.2125f, 0.7154f, 0.0721f));
}

fn coverageOutput_u0028_vf4_u003b(color_1: ptr<function, vec4<f32>>) -> vec4<f32> {
    var value_1: f32;
    var param_9: vec4<f32>;
    var param_10: f32;
    var param_11: f32;
    var local_2: f32;

    let _e81 = (*color_1)[3u];
    value_1 = _e81;
    let _e84 = unnamed.u_flags[2u];
    if (_e84 > 1.5f) {
        let _e86 = (*color_1);
        param_9 = _e86;
        let _e87 = clipLuminance_u0028_vf4_u003b((&param_9));
        value_1 = _e87;
    }
    let _e90 = unnamed.u_clipMap[1u];
    if (_e90 > 0f) {
        let _e92 = value_1;
        param_10 = _e92;
        let _e94 = (*color_1)[3u];
        param_11 = _e94;
        let _e95 = remapSource_u0028_f1_u003b_f1_u003b((&param_10), (&param_11));
        return _e95;
    }
    let _e98 = unnamed.u_flags[2u];
    if (_e98 < 1.5f) {
        let _e101 = (*color_1)[3u];
        return vec4(_e101);
    }
    let _e105 = unnamed.u_flags[2u];
    if (_e105 > 2.5f) {
        let _e108 = (*color_1)[3u];
        let _e109 = value_1;
        local_2 = (_e108 - _e109);
    } else {
        let _e111 = value_1;
        local_2 = _e111;
    }
    let _e112 = local_2;
    let _e113 = vec3(_e112);
    let _e115 = (*color_1)[3u];
    return vec4<f32>(_e113.x, _e113.y, _e113.z, _e115);
}

fn tileNone_u0028_f1_u003b_f1_u003b_b1_u003b(t_1: ptr<function, f32>, fw: ptr<function, f32>, radial: ptr<function, bool>) -> f32 {
    var h: f32;
    var cover: f32;
    var local_3: f32;

    let _e80 = (*fw);
    if (_e80 <= 0f) {
        return 0f;
    }
    let _e82 = (*fw);
    h = (_e82 * 0.5f);
    let _e84 = (*t_1);
    let _e85 = h;
    let _e88 = (*t_1);
    let _e89 = h;
    let _e91 = (*radial);
    let _e95 = (*fw);
    cover = clamp(((min((_e84 + _e85), 1f) - max((_e88 - _e89), select(0f, -1f, _e91))) / _e95), 0f, 1f);
    if true {
        let _e98 = cover;
        local_3 = _e98;
    } else {
        let _e99 = cover;
        local_3 = step(0.5f, _e99);
    }
    let _e101 = local_3;
    return _e101;
}

fn paintSample_u0028_vf2_u003b_vf2_u003b_vf2_u003b(uv_1: ptr<function, vec2<f32>>, uvdx: ptr<function, vec2<f32>>, uvdy: ptr<function, vec2<f32>>) -> vec4<f32> {
    let _e77 = (*uv_1);
    let _e78 = (*uvdx);
    let _e79 = (*uvdy);
    let _e80 = textureSampleGrad(u_paint_image, u_paint_sampler, _e77, _e78, _e79);
    return _e80;
}

fn tile_u0028_f1_u003b_f1_u003b(t_2: ptr<function, f32>, mode: ptr<function, f32>) -> f32 {
    let _e76 = (*mode);
    if (_e76 == 2f) {
        let _e78 = (*t_2);
        let _e79 = (*t_2);
        return (1f - abs(((_e78 - (2f * floor((_e79 * 0.5f)))) - 1f)));
    }
    let _e87 = (*mode);
    if (_e87 == 1f) {
        let _e89 = (*t_2);
        return fract(_e89);
    }
    let _e91 = (*t_2);
    return clamp(_e91, 0f, 1f);
}

fn sampled_u0028_f1_u003b_vf4_u003b_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b(record_1: ptr<function, f32>, r0_: ptr<function, vec4<f32>>, r1_: ptr<function, vec4<f32>>, p_1: ptr<function, vec2<f32>>, dpdx_: ptr<function, vec2<f32>>, dpdy_: ptr<function, vec2<f32>>) -> vec4<f32> {
    var r2_: vec4<f32>;
    var param_12: f32;
    var type_23: f32;
    var at: vec2<f32>;
    var local_4: vec2<f32>;
    var tileY: f32;
    var tileX: f32;
    var st: vec2<f32>;
    var uv_2: vec2<f32>;
    var param_13: f32;
    var param_14: f32;
    var param_15: f32;
    var param_16: f32;
    var param_17: vec2<f32>;
    var stdx: vec2<f32>;
    var stdy: vec2<f32>;
    var color_2: vec4<f32>;
    var param_18: vec2<f32>;
    var param_19: vec2<f32>;
    var param_20: vec2<f32>;
    var param_21: f32;
    var param_22: f32;
    var param_23: bool;
    var param_24: f32;
    var param_25: f32;
    var param_26: bool;

    let _e106 = (*record_1);
    param_12 = (_e106 + 2f);
    let _e108 = fetch_u0028_f1_u003b((&param_12));
    r2_ = _e108;
    let _e110 = (*r1_)[1u];
    type_23 = _e110;
    let _e111 = type_23;
    if (_e111 == 6f) {
        let _e113 = window_u0028_();
        local_4 = _e113;
    } else {
        let _e114 = (*p_1);
        local_4 = _e114;
    }
    let _e115 = local_4;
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
    param_13 = _e143;
    let _e144 = tileX;
    param_14 = _e144;
    let _e145 = tile_u0028_f1_u003b_f1_u003b((&param_13), (&param_14));
    let _e147 = st[1u];
    param_15 = _e147;
    let _e148 = tileY;
    param_16 = _e148;
    let _e149 = tile_u0028_f1_u003b_f1_u003b((&param_15), (&param_16));
    let _e151 = r2_;
    uv_2 = (_e140.zw + (vec2<f32>(_e145, _e149) * _e151.xy));
    let _e155 = type_23;
    let _e157 = type_23;
    if ((_e155 == 5f) || (_e157 == 6f)) {
        let _e160 = uv_2;
        param_17 = _e160;
        let _e161 = sample0_u0028_s21_u003b_vf2_u003b(u_feather_image, u_feather_sampler, (&param_17));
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
    param_18 = _e190;
    param_19 = (_e182 * _e183.xy);
    param_20 = (_e186 * _e187.xy);
    let _e191 = paintSample_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_18), (&param_19), (&param_20));
    color_2 = _e191;
    let _e194 = unnamed.u_flags[0u];
    if (_e194 > 1.5f) {
        let _e197 = color_2[3u];
        let _e198 = color_2;
        let _e200 = (_e198.xyz * _e197);
        color_2[0u] = _e200.x;
        color_2[1u] = _e200.y;
        color_2[2u] = _e200.z;
    }
    let _e207 = tileX;
    if (_e207 == 3f) {
        let _e210 = stdx[0u];
        let _e213 = stdy[0u];
        let _e217 = st[0u];
        param_21 = _e217;
        param_22 = (abs(_e210) + abs(_e213));
        param_23 = false;
        let _e218 = tileNone_u0028_f1_u003b_f1_u003b_b1_u003b((&param_21), (&param_22), (&param_23));
        let _e219 = color_2;
        color_2 = (_e219 * _e218);
    }
    let _e221 = tileY;
    if (_e221 == 3f) {
        let _e224 = stdx[1u];
        let _e227 = stdy[1u];
        let _e231 = st[1u];
        param_24 = _e231;
        param_25 = (abs(_e224) + abs(_e227));
        param_26 = false;
        let _e232 = tileNone_u0028_f1_u003b_f1_u003b_b1_u003b((&param_24), (&param_25), (&param_26));
        let _e233 = color_2;
        color_2 = (_e233 * _e232);
    }
    let _e235 = color_2;
    return _e235;
}

fn ramp_u0028_f1_u003b_f1_u003b_f1_u003b(t_3: ptr<function, f32>, colors: ptr<function, f32>, transitions: ptr<function, f32>) -> vec4<f32> {
    var color_3: vec4<f32>;
    var param_27: f32;
    var n: i32;
    var stop: f32;
    var i: i32;
    var s: vec4<f32>;
    var param_28: f32;
    var param_29: f32;

    let _e85 = (*colors);
    param_27 = _e85;
    let _e86 = fetch_u0028_f1_u003b((&param_27));
    color_3 = _e86;
    let _e87 = (*transitions);
    n = i32(_e87);
    let _e89 = (*colors);
    stop = (_e89 + 1f);
    i = 0i;
    loop {
        let _e91 = i;
        if (_e91 < 15i) {
            let _e93 = i;
            let _e94 = n;
            if (_e93 >= _e94) {
                break;
            }
            let _e96 = stop;
            param_28 = _e96;
            let _e97 = fetch_u0028_f1_u003b((&param_28));
            s = _e97;
            let _e98 = (*t_3);
            let _e100 = s[0u];
            if (_e98 <= _e100) {
                break;
            }
            let _e102 = stop;
            param_29 = (_e102 + 1f);
            let _e104 = fetch_u0028_f1_u003b((&param_29));
            let _e105 = (*t_3);
            let _e107 = s[0u];
            let _e110 = s[1u];
            let _e114 = color_3;
            color_3 = (_e114 + (_e104 * min(((_e105 - _e107) * _e110), 1f)));
            let _e116 = stop;
            stop = (_e116 + 2f);
            continue;
        } else {
            break;
        }
        continuing {
            let _e118 = i;
            i = (_e118 + 1i);
        }
    }
    let _e120 = color_3;
    return _e120;
}

fn atan2Fast_u0028_f1_u003b_f1_u003b(y: ptr<function, f32>, x: ptr<function, f32>) -> f32 {
    var ax: f32;
    var ay: f32;
    var z: f32;
    var a_1: f32;
    var local_5: f32;

    let _e81 = (*x);
    ax = abs(_e81);
    let _e83 = (*y);
    ay = abs(_e83);
    let _e85 = ax;
    let _e86 = ay;
    let _e88 = ax;
    let _e89 = ay;
    z = (min(_e85, _e86) / max(max(_e88, _e89), 0.00000000000000000001f));
    let _e93 = z;
    let _e96 = z;
    a_1 = ((1.0584795f - (0.2730814f * _e93)) * _e96);
    let _e98 = ay;
    let _e99 = ax;
    if (_e98 > _e99) {
        let _e101 = a_1;
        a_1 = (1.5707964f - _e101);
    }
    let _e103 = (*x);
    if (_e103 < 0f) {
        let _e105 = a_1;
        a_1 = (3.1415927f - _e105);
    }
    let _e107 = (*y);
    if (_e107 < 0f) {
        let _e109 = a_1;
        local_5 = -(_e109);
    } else {
        let _e111 = a_1;
        local_5 = _e111;
    }
    let _e112 = local_5;
    return _e112;
}

fn det_u0028_vf2_u003b_vf2_u003b(a_2: ptr<function, vec2<f32>>, b: ptr<function, vec2<f32>>) -> f32 {
    let _e77 = (*a_2)[0u];
    let _e79 = (*b)[1u];
    let _e82 = (*b)[0u];
    let _e84 = (*a_2)[1u];
    return ((_e77 * _e79) - (_e82 * _e84));
}

fn paint_u0028_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_b1_u003b(record_2: ptr<function, f32>, p_2: ptr<function, vec2<f32>>, dpdx_1: ptr<function, vec2<f32>>, dpdy_1: ptr<function, vec2<f32>>, gradient: ptr<function, bool>) -> vec4<f32> {
    var r0_1: vec4<f32>;
    var param_30: f32;
    var r1_1: vec4<f32>;
    var param_31: f32;
    var color_4: vec4<f32>;
    var type_24: f32;
    var colors_1: f32;
    var cover_1: f32;
    var none_1: bool;
    var t_4: f32;
    var param_32: f32;
    var param_33: f32;
    var param_34: bool;
    var d: vec2<f32>;
    var d2_: f32;
    var dt: vec2<f32>;
    var local_6: vec2<f32>;
    var param_35: f32;
    var param_36: f32;
    var param_37: bool;
    var d_1: vec2<f32>;
    var param_38: vec2<f32>;
    var param_39: vec2<f32>;
    var param_40: f32;
    var param_41: f32;
    var focal: vec4<f32>;
    var param_42: f32;
    var d_2: vec2<f32>;
    var de: f32;
    var root: f32;
    var dt_1: vec2<f32>;
    var param_43: f32;
    var param_44: f32;
    var param_45: bool;
    var param_46: f32;
    var param_47: f32;
    var param_48: f32;
    var param_49: f32;
    var param_50: f32;
    var param_51: f32;
    var param_52: f32;
    var param_53: f32;
    var param_54: vec4<f32>;
    var param_55: vec4<f32>;
    var param_56: vec2<f32>;
    var param_57: vec2<f32>;
    var param_58: vec2<f32>;

    let _e126 = (*record_2);
    param_30 = _e126;
    let _e127 = fetch_u0028_f1_u003b((&param_30));
    r0_1 = _e127;
    let _e128 = (*record_2);
    param_31 = (_e128 + 1f);
    let _e130 = fetch_u0028_f1_u003b((&param_31));
    r1_1 = _e130;
    color_4 = vec4<f32>(1f, 1f, 1f, 1f);
    let _e132 = r1_1[1u];
    type_24 = _e132;
    let _e133 = type_24;
    if (_e133 < 4f) {
        (*gradient) = true;
        let _e135 = (*record_2);
        colors_1 = (_e135 + 2f);
        cover_1 = 1f;
        let _e138 = r1_1[2u];
        none_1 = (_e138 == 3f);
        let _e140 = type_24;
        if (_e140 == 0f) {
            let _e142 = (*p_2);
            let _e143 = r0_1;
            let _e146 = r0_1;
            t_4 = dot((_e142 - _e143.xy), _e146.zw);
            let _e149 = none_1;
            if _e149 {
                let _e150 = r0_1;
                let _e152 = (*dpdx_1);
                let _e155 = r0_1;
                let _e157 = (*dpdy_1);
                let _e161 = t_4;
                param_32 = _e161;
                param_33 = (abs(dot(_e150.zw, _e152)) + abs(dot(_e155.zw, _e157)));
                param_34 = false;
                let _e162 = tileNone_u0028_f1_u003b_f1_u003b_b1_u003b((&param_32), (&param_33), (&param_34));
                cover_1 = _e162;
            }
        } else {
            let _e163 = type_24;
            if (_e163 == 1f) {
                let _e165 = (*p_2);
                let _e166 = r0_1;
                d = (_e165 - _e166.xy);
                let _e169 = d;
                let _e172 = r0_1[2u];
                t_4 = (length(_e169) * _e172);
                let _e174 = none_1;
                if _e174 {
                    let _e175 = d;
                    let _e176 = d;
                    d2_ = dot(_e175, _e176);
                    let _e178 = d2_;
                    if (_e178 > 0f) {
                        let _e180 = d;
                        let _e182 = r0_1[2u];
                        let _e183 = d2_;
                        local_6 = (_e180 * (_e182 * inverseSqrt(_e183)));
                    } else {
                        let _e188 = r0_1[2u];
                        local_6 = vec2<f32>(_e188, 0f);
                    }
                    let _e190 = local_6;
                    dt = _e190;
                    let _e191 = dt;
                    let _e192 = (*dpdx_1);
                    let _e195 = dt;
                    let _e196 = (*dpdy_1);
                    let _e200 = t_4;
                    param_35 = _e200;
                    param_36 = (abs(dot(_e191, _e192)) + abs(dot(_e195, _e196)));
                    param_37 = true;
                    let _e201 = tileNone_u0028_f1_u003b_f1_u003b_b1_u003b((&param_35), (&param_36), (&param_37));
                    cover_1 = _e201;
                }
            } else {
                let _e202 = type_24;
                if (_e202 == 3f) {
                    let _e204 = (*p_2);
                    let _e205 = r0_1;
                    d_1 = (_e204 - _e205.xy);
                    let _e208 = r0_1;
                    param_38 = _e208.zw;
                    let _e210 = d_1;
                    param_39 = _e210;
                    let _e211 = det_u0028_vf2_u003b_vf2_u003b((&param_38), (&param_39));
                    let _e212 = r0_1;
                    let _e214 = d_1;
                    param_40 = _e211;
                    param_41 = dot(_e212.zw, _e214);
                    let _e216 = atan2Fast_u0028_f1_u003b_f1_u003b((&param_40), (&param_41));
                    t_4 = fract((_e216 * 0.15915494f));
                } else {
                    let _e219 = colors_1;
                    param_42 = _e219;
                    let _e220 = fetch_u0028_f1_u003b((&param_42));
                    focal = _e220;
                    let _e221 = colors_1;
                    colors_1 = (_e221 + 1f);
                    let _e223 = (*p_2);
                    let _e224 = r0_1;
                    let _e228 = r0_1[2u];
                    d_2 = ((_e223 - _e224.xy) * _e228);
                    let _e230 = d_2;
                    let _e231 = focal;
                    de = dot(_e230, _e231.xy);
                    let _e234 = de;
                    let _e235 = de;
                    let _e237 = d_2;
                    let _e238 = d_2;
                    let _e241 = focal[3u];
                    root = sqrt(((_e234 * _e235) + (dot(_e237, _e238) * _e241)));
                    let _e245 = root;
                    let _e246 = de;
                    let _e249 = focal[2u];
                    t_4 = ((_e245 - _e246) * _e249);
                    let _e251 = none_1;
                    if _e251 {
                        let _e252 = de;
                        let _e253 = focal;
                        let _e257 = focal[3u];
                        let _e258 = d_2;
                        let _e261 = root;
                        let _e265 = focal;
                        let _e269 = focal[2u];
                        let _e271 = r0_1[2u];
                        dt_1 = (((((_e253.xy * _e252) + (_e258 * _e257)) / vec2(max(_e261, 0.00000000000000000001f))) - _e265.xy) * (_e269 * _e271));
                        let _e274 = dt_1;
                        let _e275 = (*dpdx_1);
                        let _e278 = dt_1;
                        let _e279 = (*dpdy_1);
                        let _e283 = t_4;
                        param_43 = _e283;
                        param_44 = (abs(dot(_e274, _e275)) + abs(dot(_e278, _e279)));
                        param_45 = true;
                        let _e284 = tileNone_u0028_f1_u003b_f1_u003b_b1_u003b((&param_43), (&param_44), (&param_45));
                        cover_1 = _e284;
                    }
                }
            }
        }
        let _e285 = t_4;
        param_46 = _e285;
        let _e287 = r1_1[2u];
        param_47 = _e287;
        let _e288 = tile_u0028_f1_u003b_f1_u003b((&param_46), (&param_47));
        param_48 = _e288;
        let _e289 = colors_1;
        param_49 = _e289;
        let _e291 = r1_1[0u];
        param_50 = _e291;
        let _e292 = ramp_u0028_f1_u003b_f1_u003b_f1_u003b((&param_48), (&param_49), (&param_50));
        color_4 = _e292;
        let _e293 = none_1;
        if _e293 {
            let _e294 = cover_1;
            let _e295 = color_4;
            color_4 = (_e295 * _e294);
        }
        let _e298 = r1_1[3u];
        if (_e298 == 0f) {
            let _e300 = color_4;
            return _e300;
        }
        let _e302 = r1_1[3u];
        let _e303 = (*record_2);
        (*record_2) = (_e303 + _e302);
        let _e305 = (*record_2);
        param_51 = _e305;
        let _e306 = fetch_u0028_f1_u003b((&param_51));
        r0_1 = _e306;
        let _e307 = (*record_2);
        param_52 = (_e307 + 1f);
        let _e309 = fetch_u0028_f1_u003b((&param_52));
        r1_1 = _e309;
    }
    let _e310 = color_4;
    let _e311 = (*record_2);
    param_53 = _e311;
    let _e312 = r0_1;
    param_54 = _e312;
    let _e313 = r1_1;
    param_55 = _e313;
    let _e314 = (*p_2);
    param_56 = _e314;
    let _e315 = (*dpdx_1);
    param_57 = _e315;
    let _e316 = (*dpdy_1);
    param_58 = _e316;
    let _e317 = sampled_u0028_f1_u003b_vf4_u003b_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b((&param_53), (&param_54), (&param_55), (&param_56), (&param_57), (&param_58));
    return (_e310 * _e317);
}

fn crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b(winding: ptr<function, f32>, crossWeight: ptr<function, f32>, dist2_: ptr<function, f32>, near: ptr<function, vec2<f32>>, dpdx_2: ptr<function, vec2<f32>>, dpdy_2: ptr<function, vec2<f32>>, aaScale: ptr<function, f32>) -> f32 {
    var cover_2: f32;
    var invDist: f32;
    var dist: f32;
    var aa: f32;
    var local_7: f32;

    let _e86 = (*winding);
    cover_2 = abs(_e86);
    let _e88 = cover_2;
    if (_e88 >= 1f) {
        return 1f;
    }
    if false {
        let _e90 = cover_2;
        return _e90;
    }
    let _e91 = (*dist2_);
    invDist = inverseSqrt(max(_e91, 0.000000000000000000000000000001f));
    let _e94 = (*dist2_);
    let _e95 = invDist;
    dist = (_e94 * _e95);
    let _e97 = (*near);
    let _e98 = (*dpdx_2);
    let _e101 = (*near);
    let _e102 = (*dpdy_2);
    let _e106 = invDist;
    let _e108 = (*aaScale);
    aa = max((((abs(dot(_e97, _e98)) + abs(dot(_e101, _e102))) * _e106) * _e108), 0.00000000000000000001f);
    let _e111 = cover_2;
    if (_e111 > 0.5f) {
        let _e113 = dist;
        local_7 = -(_e113);
    } else {
        let _e115 = dist;
        local_7 = _e115;
    }
    let _e116 = local_7;
    let _e117 = aa;
    let _e121 = cover_2;
    let _e122 = (*crossWeight);
    return mix(clamp((0.5f - (_e116 / _e117)), 0f, 1f), _e121, _e122);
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

    let _e85 = (*p1_);
    let _e86 = (*p2_);
    let _e89 = (*p3_);
    a_3 = ((_e85 - (_e86 * 2f)) + _e89);
    let _e91 = (*p1_);
    let _e92 = (*p2_);
    b_1 = (_e91 - _e92);
    let _e95 = a_3[1u];
    let _e98 = b_1[1u];
    let _e101 = b_1[1u];
    let _e103 = a_3[1u];
    if (abs(_e95) < (0.004f * (abs(_e98) + abs((_e101 - _e103))))) {
        let _e110 = (*p1_)[1u];
        let _e113 = (*p3_)[1u];
        if ((_e110 < 0f) == (_e113 < 0f)) {
            return vec2<f32>(-1000000000f, -1000000000f);
        }
        let _e117 = (*p1_)[1u];
        let _e119 = (*p1_)[1u];
        let _e121 = (*p3_)[1u];
        t_5 = vec2((_e117 / (_e119 - _e121)));
    } else {
        let _e126 = b_1[1u];
        let _e128 = b_1[1u];
        let _e131 = a_3[1u];
        let _e133 = (*p1_)[1u];
        discriminant = ((_e126 * _e128) - (_e131 * _e133));
        let _e136 = discriminant;
        if (_e136 <= 0f) {
            let _e139 = b_1[1u];
            let _e141 = a_3[1u];
            t_5 = vec2((_e139 / _e141));
        } else {
            let _e144 = discriminant;
            root_1 = sqrt(_e144);
            let _e147 = b_1[1u];
            let _e149 = b_1[1u];
            if (_e149 < 0f) {
                let _e151 = root_1;
                local_8 = -(_e151);
            } else {
                let _e153 = root_1;
                local_8 = _e153;
            }
            let _e154 = local_8;
            q = (_e147 + _e154);
            let _e157 = b_1[1u];
            if (_e157 < 0f) {
                let _e159 = q;
                let _e161 = a_3[1u];
                let _e164 = (*p1_)[1u];
                let _e165 = q;
                local_9 = vec2<f32>((_e159 / _e161), (_e164 / _e165));
            } else {
                let _e169 = (*p1_)[1u];
                let _e170 = q;
                let _e172 = q;
                let _e174 = a_3[1u];
                local_9 = vec2<f32>((_e169 / _e170), (_e172 / _e174));
            }
            let _e177 = local_9;
            t_5 = _e177;
        }
    }
    let _e179 = a_3[0u];
    let _e180 = t_5;
    let _e183 = b_1[0u];
    let _e187 = t_5;
    let _e190 = (*p1_)[0u];
    return ((((_e180 * _e179) - vec2((_e183 * 2f))) * _e187) + vec2(_e190));
}

fn rootCode_u0028_f1_u003b_f1_u003b_f1_u003b(y1_: ptr<function, f32>, y2_: ptr<function, f32>, y3_: ptr<function, f32>) -> vec2<f32> {
    var code: i32;

    let _e78 = (*y1_);
    let _e81 = (*y2_);
    let _e85 = (*y3_);
    code = (11892i >> bitcast<u32>(((select(0i, 1i, (_e78 < 0f)) | select(0i, 2i, (_e81 < 0f))) | select(0i, 4i, (_e85 < 0f)))));
    let _e91 = code;
    let _e95 = code;
    return vec2<f32>(select(0f, 1f, ((_e91 & 1i) != 0i)), select(0f, 1f, ((_e95 & 256i) != 0i)));
}

fn crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b(a_4: ptr<function, vec2<f32>>, b_2: ptr<function, vec2<f32>>, c_2: ptr<function, vec2<f32>>, invAaX: ptr<function, f32>, winding_1: ptr<function, f32>, crossWeight_1: ptr<function, f32>) {
    var code_1: vec2<f32>;
    var param_59: f32;
    var param_60: f32;
    var param_61: f32;
    var x_1: vec2<f32>;
    var param_62: vec2<f32>;
    var param_63: vec2<f32>;
    var param_64: vec2<f32>;

    let _e89 = (*a_4)[1u];
    param_59 = _e89;
    let _e91 = (*b_2)[1u];
    param_60 = _e91;
    let _e93 = (*c_2)[1u];
    param_61 = _e93;
    let _e94 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_59), (&param_60), (&param_61));
    code_1 = _e94;
    let _e96 = code_1[0u];
    let _e98 = code_1[1u];
    if ((_e96 + _e98) == 0f) {
        return;
    }
    let _e101 = (*a_4);
    param_62 = _e101;
    let _e102 = (*b_2);
    param_63 = _e102;
    let _e103 = (*c_2);
    param_64 = _e103;
    let _e104 = rootsX_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_62), (&param_63), (&param_64));
    let _e105 = (*invAaX);
    x_1 = (_e104 * _e105);
    let _e108 = code_1[0u];
    if (_e108 > 0f) {
        let _e111 = x_1[0u];
        let _e114 = (*winding_1);
        (*winding_1) = (_e114 + clamp((_e111 + 0.5f), 0f, 1f));
        if true {
            let _e116 = (*crossWeight_1);
            let _e118 = x_1[0u];
            (*crossWeight_1) = max(_e116, clamp((1f - (abs(_e118) * 2f)), 0f, 1f));
        }
    }
    let _e125 = code_1[1u];
    if (_e125 > 0f) {
        let _e128 = x_1[1u];
        let _e131 = (*winding_1);
        (*winding_1) = (_e131 - clamp((_e128 + 0.5f), 0f, 1f));
        if true {
            let _e133 = (*crossWeight_1);
            let _e135 = x_1[1u];
            (*crossWeight_1) = max(_e133, clamp((1f - (abs(_e135) * 2f)), 0f, 1f));
        }
    }
    return;
}

fn nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b(b0_: ptr<function, vec2<f32>>, b1_: ptr<function, vec2<f32>>, b2_: ptr<function, vec2<f32>>, dist2_1: ptr<function, f32>, near_1: ptr<function, vec2<f32>>) {
    var leg: vec2<f32>;
    var chord: vec2<f32>;
    var chord2_: f32;
    var a_5: f32;
    var param_65: vec2<f32>;
    var param_66: vec2<f32>;
    var b_3: f32;
    var param_67: vec2<f32>;
    var param_68: vec2<f32>;
    var d_3: f32;
    var param_69: vec2<f32>;
    var param_70: vec2<f32>;
    var s_1: f32;
    var invChord2_: f32;
    var local_10: f32;
    var u: f32;
    var lambda: f32;
    var t_6: f32;
    var gradient_1: vec2<f32>;
    var gradient2_: f32;
    var b0p: vec2<f32>;
    var param_71: vec2<f32>;
    var param_72: vec2<f32>;
    var param_73: vec2<f32>;
    var param_74: vec2<f32>;
    var v: vec2<f32>;
    var d2_1: f32;

    let _e106 = (*b1_);
    let _e107 = (*b0_);
    leg = (_e106 - _e107);
    let _e109 = (*b2_);
    let _e110 = (*b0_);
    chord = (_e109 - _e110);
    let _e112 = chord;
    let _e113 = chord;
    chord2_ = dot(_e112, _e113);
    let _e115 = (*b0_);
    param_65 = _e115;
    let _e116 = (*b2_);
    param_66 = _e116;
    let _e117 = det_u0028_vf2_u003b_vf2_u003b((&param_65), (&param_66));
    a_5 = _e117;
    let _e118 = (*b1_);
    param_67 = _e118;
    let _e119 = (*b0_);
    param_68 = _e119;
    let _e120 = det_u0028_vf2_u003b_vf2_u003b((&param_67), (&param_68));
    b_3 = (2f * _e120);
    let _e122 = (*b2_);
    param_69 = _e122;
    let _e123 = (*b1_);
    param_70 = _e123;
    let _e124 = det_u0028_vf2_u003b_vf2_u003b((&param_69), (&param_70));
    d_3 = (2f * _e124);
    let _e126 = a_5;
    let _e128 = b_3;
    let _e130 = d_3;
    s_1 = (((2f * _e126) + _e128) + _e130);
    let _e132 = s_1;
    let _e133 = s_1;
    let _e135 = chord2_;
    let _e137 = chord2_;
    if ((_e132 * _e133) <= ((0.04f * _e135) * _e137)) {
        let _e140 = chord2_;
        if (_e140 > 0f) {
            let _e142 = chord2_;
            local_10 = (1f / _e142);
        } else {
            local_10 = 0f;
        }
        let _e144 = local_10;
        invChord2_ = _e144;
        let _e145 = (*b0_);
        let _e146 = chord;
        let _e149 = invChord2_;
        u = clamp((-(dot(_e145, _e146)) * _e149), 0f, 1f);
        let _e152 = leg;
        let _e153 = chord;
        let _e155 = invChord2_;
        lambda = (dot(_e152, _e153) * _e155);
        let _e157 = u;
        let _e158 = lambda;
        let _e159 = lambda;
        let _e160 = lambda;
        let _e162 = lambda;
        let _e165 = u;
        t_6 = clamp((_e157 / max((_e158 + sqrt(max(((_e159 * _e160) + ((1f - (2f * _e162)) * _e165)), 0f))), 0.00000000000000000001f)), 0f, 1f);
    } else {
        let _e174 = b_3;
        let _e175 = (*b2_);
        let _e176 = (*b1_);
        let _e179 = d_3;
        let _e180 = leg;
        let _e183 = a_5;
        let _e184 = chord;
        gradient_1 = (((((_e175 - _e176) * _e174) + (_e180 * _e179)) + (_e184 * _e183)) * 2f);
        let _e189 = gradient_1[1u];
        let _e191 = gradient_1[0u];
        gradient_1 = vec2<f32>(_e189, -(_e191));
        let _e194 = gradient_1;
        let _e195 = gradient_1;
        gradient2_ = dot(_e194, _e195);
        let _e197 = gradient2_;
        let _e198 = s_1;
        let _e200 = s_1;
        let _e202 = chord2_;
        if (_e197 < (((0.000001f * _e198) * _e200) * _e202)) {
            let _e205 = (*b0_);
            let _e206 = (*b0_);
            let _e208 = (*b2_);
            let _e209 = (*b2_);
            t_6 = select(1f, 0f, (dot(_e205, _e206) < dot(_e208, _e209)));
        } else {
            let _e213 = (*b0_);
            let _e214 = b_3;
            let _e215 = d_3;
            let _e217 = a_5;
            let _e218 = a_5;
            let _e221 = gradient_1;
            let _e223 = gradient2_;
            b0p = (_e213 + ((_e221 * ((_e214 * _e215) - (_e217 * _e218))) / vec2(_e223)));
            let _e227 = b0p;
            param_71 = _e227;
            let _e228 = chord;
            param_72 = _e228;
            let _e229 = det_u0028_vf2_u003b_vf2_u003b((&param_71), (&param_72));
            let _e230 = leg;
            param_73 = _e230;
            let _e231 = b0p;
            param_74 = _e231;
            let _e232 = det_u0028_vf2_u003b_vf2_u003b((&param_73), (&param_74));
            let _e235 = s_1;
            t_6 = clamp(((_e229 + (2f * _e232)) / _e235), 0f, 1f);
        }
    }
    let _e238 = (*b0_);
    let _e239 = leg;
    let _e241 = chord;
    let _e242 = leg;
    let _e245 = t_6;
    let _e248 = t_6;
    v = (_e238 + (((_e239 * 2f) + ((_e241 - (_e242 * 2f)) * _e245)) * _e248));
    let _e251 = v;
    let _e252 = v;
    d2_1 = dot(_e251, _e252);
    let _e254 = d2_1;
    let _e255 = (*dist2_1);
    if (_e254 < _e255) {
        let _e257 = d2_1;
        (*dist2_1) = _e257;
        let _e258 = v;
        (*near_1) = _e258;
    }
    return;
}

fn blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b(a_6: ptr<function, vec2<f32>>, b_4: ptr<function, vec2<f32>>, c_3: ptr<function, vec2<f32>>, y_1: ptr<function, f32>, interval: ptr<function, f32>, invRadius: ptr<function, f32>, winding_2: ptr<function, f32>) {
    var code_2: vec2<f32>;
    var param_75: f32;
    var param_76: f32;
    var param_77: f32;
    var u_1: f32;
    var weight: f32;
    var x_2: vec2<f32>;
    var param_78: vec2<f32>;
    var param_79: vec2<f32>;
    var param_80: vec2<f32>;

    let _e92 = (*a_6)[1u];
    let _e93 = (*y_1);
    let _e96 = (*b_4)[1u];
    let _e97 = (*y_1);
    let _e100 = (*c_3)[1u];
    let _e101 = (*y_1);
    param_75 = (_e92 - _e93);
    param_76 = (_e96 - _e97);
    param_77 = (_e100 - _e101);
    let _e103 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_75), (&param_76), (&param_77));
    code_2 = _e103;
    let _e105 = code_2[0u];
    let _e107 = code_2[1u];
    if ((_e105 + _e107) == 0f) {
        return;
    }
    let _e110 = (*y_1);
    let _e111 = (*invRadius);
    u_1 = (_e110 * _e111);
    let _e113 = u_1;
    let _e114 = u_1;
    let _e117 = (*interval);
    let _e119 = (*invRadius);
    weight = ((1f - (_e113 * _e114)) * ((0.375f * _e117) * _e119));
    let _e123 = (*a_6)[0u];
    let _e125 = (*a_6)[1u];
    let _e126 = (*y_1);
    let _e130 = (*b_4)[0u];
    let _e132 = (*b_4)[1u];
    let _e133 = (*y_1);
    let _e137 = (*c_3)[0u];
    let _e139 = (*c_3)[1u];
    let _e140 = (*y_1);
    param_78 = vec2<f32>(_e123, (_e125 - _e126));
    param_79 = vec2<f32>(_e130, (_e132 - _e133));
    param_80 = vec2<f32>(_e137, (_e139 - _e140));
    let _e143 = rootsX_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_78), (&param_79), (&param_80));
    let _e144 = (*invRadius);
    x_2 = (_e143 * _e144);
    let _e147 = code_2[0u];
    if (_e147 > 0f) {
        let _e149 = weight;
        let _e151 = x_2[0u];
        let _e154 = (*winding_2);
        (*winding_2) = (_e154 + (_e149 * smoothstep(-1f, 1f, _e151)));
    }
    let _e157 = code_2[1u];
    if (_e157 > 0f) {
        let _e159 = weight;
        let _e161 = x_2[1u];
        let _e164 = (*winding_2);
        (*winding_2) = (_e164 - (_e159 * smoothstep(-1f, 1f, _e161)));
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
    var param_81: vec2<f32>;
    var param_82: vec2<f32>;
    var param_83: vec2<f32>;
    var param_84: f32;
    var param_85: f32;
    var param_86: f32;
    var param_87: f32;
    var param_88: vec2<f32>;
    var param_89: vec2<f32>;
    var param_90: vec2<f32>;
    var param_91: f32;
    var param_92: f32;
    var param_93: f32;
    var param_94: f32;
    var tipLo: f32;
    var tip: f32;
    var param_95: vec2<f32>;
    var param_96: vec2<f32>;
    var param_97: vec2<f32>;
    var param_98: f32;
    var param_99: f32;
    var param_100: f32;
    var param_101: f32;
    var param_102: vec2<f32>;
    var param_103: vec2<f32>;
    var param_104: vec2<f32>;
    var param_105: f32;
    var param_106: f32;
    var param_107: f32;
    var param_108: f32;
    var phi_957_: bool;

    let _e125 = (*a_7)[1u];
    let _e127 = (*c_4)[1u];
    yMin = min(_e125, _e127);
    let _e130 = (*a_7)[1u];
    let _e132 = (*c_4)[1u];
    yMax = max(_e130, _e132);
    let _e135 = (*a_7)[1u];
    let _e137 = (*b_5)[1u];
    let _e141 = (*c_4)[1u];
    curve = ((_e135 - (2f * _e137)) + _e141);
    let _e143 = curve;
    if (_e143 != 0f) {
        let _e146 = (*a_7)[1u];
        let _e148 = (*b_5)[1u];
        let _e150 = curve;
        local_11 = ((_e146 - _e148) / _e150);
    } else {
        local_11 = 0f;
    }
    let _e152 = local_11;
    tExtremum = _e152;
    let _e153 = tExtremum;
    let _e155 = tExtremum;
    if ((_e153 > 0f) && (_e155 < 1f)) {
        let _e158 = curve;
        let _e159 = tExtremum;
        let _e162 = (*b_5)[1u];
        let _e164 = (*a_7)[1u];
        let _e168 = tExtremum;
        let _e171 = (*a_7)[1u];
        local_12 = ((((_e158 * _e159) + (2f * (_e162 - _e164))) * _e168) + _e171);
    } else {
        let _e173 = yMax;
        local_12 = _e173;
    }
    let _e174 = local_12;
    yExtremum = _e174;
    let _e175 = yMax;
    let _e176 = yMin;
    ySpan = (_e175 - _e176);
    spans = 2f;
    if true {
        let _e178 = (*xSpan);
        let _e179 = ySpan;
        let _e180 = (*radius);
        let _e184 = ySpan;
        let _e188 = (*invRadius_1);
        spans = clamp(ceil(((((_e178 * min(_e179, (2f * _e180))) / max(_e184, 0.00000000000000000001f)) * 0.5f) * _e188)), 2f, 3f);
    }
    let _e192 = yMin;
    let _e193 = (*radius);
    spanLo = max(_e192, -(_e193));
    let _e196 = yMax;
    let _e197 = (*radius);
    let _e199 = spanLo;
    let _e201 = spans;
    interval_1 = ((min(_e196, _e197) - _e199) / _e201);
    let _e203 = interval_1;
    if (_e203 > 0f) {
        i_1 = 0i;
        loop {
            let _e205 = i_1;
            if (_e205 < 3i) {
                phi_957_ = true;
                if true {
                    let _e207 = i_1;
                    let _e209 = spans;
                    phi_957_ = (f32(_e207) >= _e209);
                }
                let _e212 = phi_957_;
                if _e212 {
                    break;
                }
                let _e213 = spanLo;
                let _e214 = interval_1;
                let _e215 = i_1;
                y_2 = (_e213 + (_e214 * f32(_e215)));
                let _e219 = y_2;
                let _e220 = interval_1;
                let _e223 = (*a_7);
                param_81 = _e223;
                let _e224 = (*b_5);
                param_82 = _e224;
                let _e225 = (*c_4);
                param_83 = _e225;
                param_84 = (_e219 + (_e220 * 0.21132486f));
                let _e226 = interval_1;
                param_85 = _e226;
                let _e227 = (*invRadius_1);
                param_86 = _e227;
                let _e228 = (*winding_3);
                param_87 = _e228;
                blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_81), (&param_82), (&param_83), (&param_84), (&param_85), (&param_86), (&param_87));
                let _e229 = param_87;
                (*winding_3) = _e229;
                let _e230 = y_2;
                let _e231 = interval_1;
                let _e234 = (*a_7);
                param_88 = _e234;
                let _e235 = (*b_5);
                param_89 = _e235;
                let _e236 = (*c_4);
                param_90 = _e236;
                param_91 = (_e230 + (_e231 * 0.7886751f));
                let _e237 = interval_1;
                param_92 = _e237;
                let _e238 = (*invRadius_1);
                param_93 = _e238;
                let _e239 = (*winding_3);
                param_94 = _e239;
                blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_88), (&param_89), (&param_90), (&param_91), (&param_92), (&param_93), (&param_94));
                let _e240 = param_94;
                (*winding_3) = _e240;
                continue;
            } else {
                break;
            }
            continuing {
                let _e241 = i_1;
                i_1 = (_e241 + 1i);
            }
        }
    }
    let _e243 = yExtremum;
    let _e244 = yMax;
    let _e246 = (*radius);
    tipLo = max(min(_e243, _e244), -(_e246));
    let _e249 = yExtremum;
    let _e250 = yMin;
    let _e252 = (*radius);
    let _e254 = tipLo;
    tip = (min(max(_e249, _e250), _e252) - _e254);
    let _e256 = tip;
    if (_e256 > 0f) {
        let _e258 = tipLo;
        let _e259 = tip;
        let _e262 = (*a_7);
        param_95 = _e262;
        let _e263 = (*b_5);
        param_96 = _e263;
        let _e264 = (*c_4);
        param_97 = _e264;
        param_98 = (_e258 + (_e259 * 0.21132486f));
        let _e265 = tip;
        param_99 = _e265;
        let _e266 = (*invRadius_1);
        param_100 = _e266;
        let _e267 = (*winding_3);
        param_101 = _e267;
        blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_95), (&param_96), (&param_97), (&param_98), (&param_99), (&param_100), (&param_101));
        let _e268 = param_101;
        (*winding_3) = _e268;
        let _e269 = tipLo;
        let _e270 = tip;
        let _e273 = (*a_7);
        param_102 = _e273;
        let _e274 = (*b_5);
        param_103 = _e274;
        let _e275 = (*c_4);
        param_104 = _e275;
        param_105 = (_e269 + (_e270 * 0.7886751f));
        let _e276 = tip;
        param_106 = _e276;
        let _e277 = (*invRadius_1);
        param_107 = _e277;
        let _e278 = (*winding_3);
        param_108 = _e278;
        blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_102), (&param_103), (&param_104), (&param_105), (&param_106), (&param_107), (&param_108));
        let _e279 = param_108;
        (*winding_3) = _e279;
    }
    return;
}

fn wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b(y1_1: ptr<function, f32>, y2_1: ptr<function, f32>, y3_1: ptr<function, f32>) -> f32 {
    var code_3: vec2<f32>;
    var param_109: f32;
    var param_110: f32;
    var param_111: f32;

    let _e81 = (*y1_1);
    param_109 = _e81;
    let _e82 = (*y2_1);
    param_110 = _e82;
    let _e83 = (*y3_1);
    param_111 = _e83;
    let _e84 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_109), (&param_110), (&param_111));
    code_3 = _e84;
    let _e86 = code_3[0u];
    let _e88 = code_3[1u];
    return (_e86 - _e88);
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
    var param_112: f32;
    var lane: i32;
    var segment: f32;
    var ys: vec4<f32>;
    var param_113: f32;
    var ay_1: f32;
    var by: f32;
    var cy: f32;
    var xLo: f32;
    var param_114: f32;
    var param_115: f32;
    var param_116: f32;
    var param_117: f32;
    var param_118: f32;
    var param_119: f32;
    var xs: vec4<f32>;
    var param_120: f32;
    var xHi: f32;
    var a_8: vec2<f32>;
    var b_6: vec2<f32>;
    var c_5: vec2<f32>;
    var param_121: vec2<f32>;
    var param_122: vec2<f32>;
    var param_123: vec2<f32>;
    var param_124: f32;
    var param_125: f32;
    var param_126: f32;
    var param_127: f32;
    var dx_1: f32;
    var param_128: vec2<f32>;
    var param_129: vec2<f32>;
    var param_130: vec2<f32>;
    var param_131: f32;
    var param_132: vec2<f32>;
    var param_133: vec2<f32>;
    var param_134: vec2<f32>;
    var param_135: vec2<f32>;
    var param_136: f32;
    var param_137: f32;
    var param_138: f32;
    var sa: vec2<f32>;
    var sb: vec2<f32>;
    var sc: vec2<f32>;
    var shapeLo: f32;
    var shapeHi: f32;
    var param_139: f32;
    var param_140: f32;
    var param_141: f32;
    var shapeDx: f32;
    var param_142: vec2<f32>;
    var param_143: vec2<f32>;
    var param_144: vec2<f32>;
    var param_145: f32;
    var param_146: vec2<f32>;
    var param_147: vec2<f32>;
    var param_148: vec2<f32>;
    var param_149: vec2<f32>;
    var param_150: f32;
    var param_151: f32;
    var param_152: f32;
    var fillAlpha: f32;
    var local_14: f32;
    var param_153: f32;
    var param_154: f32;
    var param_155: f32;
    var param_156: vec2<f32>;
    var param_157: vec2<f32>;
    var param_158: vec2<f32>;
    var param_159: f32;
    var alpha_1: f32;
    var local_15: f32;
    var shapeAlpha: f32;
    var param_160: f32;
    var param_161: f32;
    var param_162: f32;
    var param_163: vec2<f32>;
    var param_164: vec2<f32>;
    var param_165: vec2<f32>;
    var param_166: f32;
    var crispInner: f32;
    var shadow: f32;
    var local_16: f32;
    var phi_1142_: bool;
    var phi_1143_: bool;
    var phi_1386_: bool;

    let _e189 = (*dpdx_3);
    let _e191 = (*dpdy_3);
    footprint = (abs(_e189) + abs(_e191));
    let _e195 = footprint[0u];
    let _e197 = footprint[1u];
    footprintMax = max(_e195, _e197);
    let _e199 = footprintMax;
    let _e200 = (*aaScale_1);
    aa_1 = max((_e199 * _e200), 0.00000000000000000001f);
    let _e204 = footprint[0u];
    let _e205 = (*aaScale_1);
    invAaX_1 = (1f / max((_e204 * _e205), 0.00000000000000000001f));
    radius_1 = 0f;
    invRadius_2 = 0f;
    innerFade = 1f;
    inner = false;
    innerBlend = false;
    blur = false;
    let _e210 = (*feather)[0u];
    if (_e210 >= 0f) {
        let _e213 = (*feather)[0u];
        let _e214 = aa_1;
        radius_1 = max(_e213, (_e214 * 0.5f));
        let _e217 = radius_1;
        invRadius_2 = (1f / _e217);
        let _e220 = (*feather)[3u];
        inner = (_e220 > 0.5f);
        let _e222 = inner;
        if _e222 {
            let _e224 = (*feather)[0u];
            blur = (_e224 > 0f);
            let _e226 = blur;
            if _e226 {
                let _e228 = (*feather)[0u];
                let _e229 = footprintMax;
                innerFade = min((_e228 / max(_e229, 0.00000000000000000001f)), 1f);
                let _e233 = innerFade;
                let _e234 = (_e233 < 1f);
                phi_1143_ = _e234;
                if _e234 {
                    let _e236 = (*feather)[1u];
                    let _e237 = (_e236 != 0f);
                    phi_1142_ = _e237;
                    if !(_e237) {
                        let _e240 = (*feather)[2u];
                        phi_1142_ = (_e240 != 0f);
                    }
                    let _e243 = phi_1142_;
                    phi_1143_ = _e243;
                }
                let _e245 = phi_1143_;
                innerBlend = _e245;
            }
        } else {
            let _e247 = (*feather)[0u];
            let _e249 = footprint[0u];
            let _e251 = footprint[1u];
            blur = (_e247 > (min(_e249, _e251) * 0.5f));
        }
    }
    let _e255 = blur;
    let _e257 = innerBlend;
    crisp = (!(_e255) || _e257);
    let _e259 = aa_1;
    let _e260 = radius_1;
    let _e262 = inner;
    if _e262 {
        let _e264 = (*shapeShift)[0u];
        local_13 = abs(_e264);
    } else {
        local_13 = 0f;
    }
    let _e266 = local_13;
    window = ((_e259 + _e260) + _e266);
    dist2_2 = 100000000000000000000f;
    winding_4 = 0f;
    crossWeight_2 = 0f;
    blurWinding = 0f;
    shapeDist2_ = 100000000000000000000f;
    shapeWinding = 0f;
    shapeCrossWeight = 0f;
    near_2 = vec2<f32>(0f, 0f);
    shapeNear = vec2<f32>(0f, 0f);
    let _e269 = (*slab)[1u];
    count = i32(_e269);
    let _e272 = (*slab)[0u];
    indexTexel = _e272;
    i_2 = 0i;
    loop {
        let _e273 = i_2;
        if (_e273 < 256i) {
            let _e275 = i_2;
            let _e276 = count;
            if (_e275 >= _e276) {
                break;
            }
            let _e278 = indexTexel;
            param_112 = _e278;
            let _e279 = fetch_u0028_f1_u003b((&param_112));
            indices = _e279;
            let _e280 = indexTexel;
            indexTexel = (_e280 + 1f);
            lane = 0i;
            loop {
                let _e282 = lane;
                if (_e282 < 4i) {
                    let _e284 = i_2;
                    let _e285 = lane;
                    let _e287 = count;
                    if ((_e284 + _e285) >= _e287) {
                        break;
                    }
                    let _e290 = (*slab)[0u];
                    let _e292 = indices[0u];
                    segment = (_e290 - _e292);
                    let _e294 = indices;
                    indices = _e294.yzwx;
                    let _e296 = segment;
                    param_113 = _e296;
                    let _e297 = fetch_u0028_f1_u003b((&param_113));
                    ys = _e297;
                    let _e299 = ys[0u];
                    let _e301 = (*p_3)[1u];
                    ay_1 = (_e299 - _e301);
                    let _e304 = ys[1u];
                    let _e306 = (*p_3)[1u];
                    by = (_e304 - _e306);
                    let _e309 = ys[2u];
                    let _e311 = (*p_3)[1u];
                    cy = (_e309 - _e311);
                    let _e314 = ys[3u];
                    let _e316 = (*p_3)[0u];
                    xLo = (_e314 - _e316);
                    let _e318 = xLo;
                    let _e319 = window;
                    if (_e318 > _e319) {
                        let _e321 = blur;
                        if _e321 {
                            let _e322 = ay_1;
                            let _e323 = invRadius_2;
                            let _e326 = cy;
                            let _e327 = invRadius_2;
                            let _e331 = blurWinding;
                            blurWinding = (_e331 + (smoothstep(-1f, 1f, (_e322 * _e323)) - smoothstep(-1f, 1f, (_e326 * _e327))));
                        }
                        let _e333 = crisp;
                        if _e333 {
                            let _e334 = ay_1;
                            param_114 = _e334;
                            let _e335 = by;
                            param_115 = _e335;
                            let _e336 = cy;
                            param_116 = _e336;
                            let _e337 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_114), (&param_115), (&param_116));
                            let _e338 = winding_4;
                            winding_4 = (_e338 + _e337);
                        }
                        let _e340 = inner;
                        if _e340 {
                            let _e341 = ay_1;
                            let _e343 = (*shapeShift)[1u];
                            let _e345 = by;
                            let _e347 = (*shapeShift)[1u];
                            let _e349 = cy;
                            let _e351 = (*shapeShift)[1u];
                            param_117 = (_e341 + _e343);
                            param_118 = (_e345 + _e347);
                            param_119 = (_e349 + _e351);
                            let _e353 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_117), (&param_118), (&param_119));
                            let _e354 = shapeWinding;
                            shapeWinding = (_e354 + _e353);
                        }
                        continue;
                    }
                    let _e356 = segment;
                    param_120 = (_e356 + 1f);
                    let _e358 = fetch_u0028_f1_u003b((&param_120));
                    xs = _e358;
                    let _e360 = xs[3u];
                    let _e362 = (*p_3)[0u];
                    xHi = (_e360 - _e362);
                    let _e364 = xHi;
                    let _e365 = window;
                    if (_e364 < -(_e365)) {
                        continue;
                    }
                    let _e369 = xs[0u];
                    let _e371 = (*p_3)[0u];
                    let _e373 = ay_1;
                    a_8 = vec2<f32>((_e369 - _e371), _e373);
                    let _e376 = xs[1u];
                    let _e378 = (*p_3)[0u];
                    let _e380 = by;
                    b_6 = vec2<f32>((_e376 - _e378), _e380);
                    let _e383 = xs[2u];
                    let _e385 = (*p_3)[0u];
                    let _e387 = cy;
                    c_5 = vec2<f32>((_e383 - _e385), _e387);
                    let _e389 = blur;
                    if _e389 {
                        let _e390 = xHi;
                        let _e391 = xLo;
                        let _e393 = a_8;
                        param_121 = _e393;
                        let _e394 = b_6;
                        param_122 = _e394;
                        let _e395 = c_5;
                        param_123 = _e395;
                        param_124 = (_e390 - _e391);
                        let _e396 = radius_1;
                        param_125 = _e396;
                        let _e397 = invRadius_2;
                        param_126 = _e397;
                        let _e398 = blurWinding;
                        param_127 = _e398;
                        blurSegment_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_121), (&param_122), (&param_123), (&param_124), (&param_125), (&param_126), (&param_127));
                        let _e399 = param_127;
                        blurWinding = _e399;
                    }
                    let _e400 = crisp;
                    phi_1386_ = _e400;
                    if _e400 {
                        let _e401 = xHi;
                        let _e402 = aa_1;
                        phi_1386_ = (_e401 >= -(_e402));
                    }
                    let _e406 = phi_1386_;
                    if _e406 {
                        if true {
                            let _e407 = xLo;
                            let _e408 = xHi;
                            dx_1 = max(max(_e407, -(_e408)), 0f);
                            let _e412 = dx_1;
                            let _e413 = dx_1;
                            let _e415 = dist2_2;
                            if ((_e412 * _e413) < _e415) {
                                let _e417 = a_8;
                                param_128 = _e417;
                                let _e418 = b_6;
                                param_129 = _e418;
                                let _e419 = c_5;
                                param_130 = _e419;
                                let _e420 = dist2_2;
                                param_131 = _e420;
                                let _e421 = near_2;
                                param_132 = _e421;
                                nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b((&param_128), (&param_129), (&param_130), (&param_131), (&param_132));
                                let _e422 = param_131;
                                dist2_2 = _e422;
                                let _e423 = param_132;
                                near_2 = _e423;
                            }
                        }
                        let _e424 = a_8;
                        param_133 = _e424;
                        let _e425 = b_6;
                        param_134 = _e425;
                        let _e426 = c_5;
                        param_135 = _e426;
                        let _e427 = invAaX_1;
                        param_136 = _e427;
                        let _e428 = winding_4;
                        param_137 = _e428;
                        let _e429 = crossWeight_2;
                        param_138 = _e429;
                        crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b((&param_133), (&param_134), (&param_135), (&param_136), (&param_137), (&param_138));
                        let _e430 = param_137;
                        winding_4 = _e430;
                        let _e431 = param_138;
                        crossWeight_2 = _e431;
                    }
                    let _e432 = inner;
                    if _e432 {
                        let _e433 = a_8;
                        let _e434 = (*shapeShift);
                        sa = (_e433 + _e434);
                        let _e436 = b_6;
                        let _e437 = (*shapeShift);
                        sb = (_e436 + _e437);
                        let _e439 = c_5;
                        let _e440 = (*shapeShift);
                        sc = (_e439 + _e440);
                        let _e442 = xLo;
                        let _e444 = (*shapeShift)[0u];
                        shapeLo = (_e442 + _e444);
                        let _e446 = xHi;
                        let _e448 = (*shapeShift)[0u];
                        shapeHi = (_e446 + _e448);
                        let _e450 = shapeLo;
                        let _e451 = aa_1;
                        if (_e450 > _e451) {
                            let _e454 = sa[1u];
                            param_139 = _e454;
                            let _e456 = sb[1u];
                            param_140 = _e456;
                            let _e458 = sc[1u];
                            param_141 = _e458;
                            let _e459 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_139), (&param_140), (&param_141));
                            let _e460 = shapeWinding;
                            shapeWinding = (_e460 + _e459);
                        } else {
                            let _e462 = shapeHi;
                            let _e463 = aa_1;
                            if (_e462 >= -(_e463)) {
                                if true {
                                    let _e466 = shapeLo;
                                    let _e467 = shapeHi;
                                    shapeDx = max(max(_e466, -(_e467)), 0f);
                                    let _e471 = shapeDx;
                                    let _e472 = shapeDx;
                                    let _e474 = shapeDist2_;
                                    if ((_e471 * _e472) < _e474) {
                                        let _e476 = sa;
                                        param_142 = _e476;
                                        let _e477 = sb;
                                        param_143 = _e477;
                                        let _e478 = sc;
                                        param_144 = _e478;
                                        let _e479 = shapeDist2_;
                                        param_145 = _e479;
                                        let _e480 = shapeNear;
                                        param_146 = _e480;
                                        nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b((&param_142), (&param_143), (&param_144), (&param_145), (&param_146));
                                        let _e481 = param_145;
                                        shapeDist2_ = _e481;
                                        let _e482 = param_146;
                                        shapeNear = _e482;
                                    }
                                }
                                let _e483 = sa;
                                param_147 = _e483;
                                let _e484 = sb;
                                param_148 = _e484;
                                let _e485 = sc;
                                param_149 = _e485;
                                let _e486 = invAaX_1;
                                param_150 = _e486;
                                let _e487 = shapeWinding;
                                param_151 = _e487;
                                let _e488 = shapeCrossWeight;
                                param_152 = _e488;
                                crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b((&param_147), (&param_148), (&param_149), (&param_150), (&param_151), (&param_152));
                                let _e489 = param_151;
                                shapeWinding = _e489;
                                let _e490 = param_152;
                                shapeCrossWeight = _e490;
                            }
                        }
                    }
                    continue;
                } else {
                    break;
                }
                continuing {
                    let _e491 = lane;
                    lane = (_e491 + 1i);
                }
            }
            continue;
        } else {
            break;
        }
        continuing {
            let _e493 = i_2;
            i_2 = (_e493 + 4i);
        }
    }
    let _e495 = crisp;
    if _e495 {
        let _e496 = winding_4;
        param_153 = _e496;
        let _e497 = crossWeight_2;
        param_154 = _e497;
        let _e498 = dist2_2;
        param_155 = _e498;
        let _e499 = near_2;
        param_156 = _e499;
        let _e500 = (*dpdx_3);
        param_157 = _e500;
        let _e501 = (*dpdy_3);
        param_158 = _e501;
        let _e502 = (*aaScale_1);
        param_159 = _e502;
        let _e503 = crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b((&param_153), (&param_154), (&param_155), (&param_156), (&param_157), (&param_158), (&param_159));
        local_14 = _e503;
    } else {
        local_14 = 0f;
    }
    let _e504 = local_14;
    fillAlpha = _e504;
    let _e505 = blur;
    if _e505 {
        let _e506 = blurWinding;
        local_15 = min(abs(_e506), 1f);
    } else {
        let _e509 = fillAlpha;
        local_15 = _e509;
    }
    let _e510 = local_15;
    alpha_1 = _e510;
    let _e511 = inner;
    if !(_e511) {
        let _e513 = alpha_1;
        return _e513;
    }
    let _e514 = shapeWinding;
    param_160 = _e514;
    let _e515 = shapeCrossWeight;
    param_161 = _e515;
    let _e516 = shapeDist2_;
    param_162 = _e516;
    let _e517 = shapeNear;
    param_163 = _e517;
    let _e518 = (*dpdx_3);
    param_164 = _e518;
    let _e519 = (*dpdy_3);
    param_165 = _e519;
    let _e520 = (*aaScale_1);
    param_166 = _e520;
    let _e521 = crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b((&param_160), (&param_161), (&param_162), (&param_163), (&param_164), (&param_165), (&param_166));
    shapeAlpha = _e521;
    let _e522 = shapeAlpha;
    let _e523 = fillAlpha;
    crispInner = max((_e522 - _e523), 0f);
    let _e526 = blur;
    if !(_e526) {
        let _e528 = crispInner;
        return _e528;
    }
    let _e529 = alpha_1;
    let _e531 = shapeAlpha;
    shadow = ((1f - _e529) * _e531);
    let _e533 = innerBlend;
    if _e533 {
        let _e534 = crispInner;
        let _e535 = shadow;
        let _e536 = innerFade;
        local_16 = mix(_e534, _e535, _e536);
    } else {
        let _e538 = shadow;
        let _e539 = innerFade;
        local_16 = (_e538 * _e539);
    }
    let _e541 = local_16;
    return _e541;
}

fn shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b(slab_1: ptr<function, vec4<f32>>, dpdx_4: ptr<function, vec2<f32>>, dpdy_4: ptr<function, vec2<f32>>, covered: ptr<function, bool>, gradient_2: ptr<function, bool>, polygonRecord: ptr<function, f32>) -> vec4<f32> {
    var paintRecord: f32;
    var featherRecord: f32;
    var aaScale_2: f32;
    var dark: bool;
    var appearance: vec4<f32>;
    var param_167: f32;
    var polygonBits: f32;
    var feather_1: vec4<f32>;
    var local_17: vec4<f32>;
    var param_168: f32;
    var p_4: vec2<f32>;
    var alpha_2: f32;
    var param_169: vec4<f32>;
    var param_170: vec2<f32>;
    var param_171: vec2<f32>;
    var param_172: vec2<f32>;
    var param_173: vec2<f32>;
    var param_174: f32;
    var param_175: vec4<f32>;
    var color_5: vec4<f32>;
    var param_176: f32;
    var paintColor: vec4<f32>;
    var local_18: vec4<f32>;
    var param_177: f32;
    var param_178: vec2<f32>;
    var param_179: vec2<f32>;
    var param_180: vec2<f32>;
    var param_181: bool;
    var darkColor: vec4<f32>;
    var param_182: f32;
    var style: vec4<f32>;
    var param_183: f32;
    var param_184: vec2<f32>;

    paintRecord = -1f;
    featherRecord = -1f;
    aaScale_2 = 1f;
    dark = false;
    (*gradient_2) = false;
    (*polygonRecord) = -1f;
    let _e114 = (*slab_1)[3u];
    if (_e114 >= 0f) {
        let _e117 = (*slab_1)[3u];
        if (_e117 <= 1f) {
            let _e120 = (*slab_1)[3u];
            aaScale_2 = _e120;
        } else {
            let _e122 = (*slab_1)[3u];
            paintRecord = (_e122 - 2f);
        }
    } else {
        let _e125 = (*slab_1)[3u];
        if (_e125 <= -2f) {
            let _e128 = (*slab_1)[3u];
            featherRecord = (-(_e128) - 2f);
        } else {
            let _e132 = (*slab_1)[2u];
            param_167 = (_e132 + 1f);
            let _e134 = fetch_u0028_f1_u003b((&param_167));
            appearance = _e134;
            let _e136 = appearance[0u];
            paintRecord = _e136;
            let _e138 = appearance[1u];
            featherRecord = _e138;
            let _e140 = appearance[2u];
            aaScale_2 = _e140;
            let _e142 = appearance[3u];
            polygonBits = floor((_e142 * 0.5f));
            let _e146 = appearance[3u];
            let _e147 = polygonBits;
            dark = ((_e146 - (_e147 * 2f)) > 0.5f);
            let _e151 = polygonBits;
            (*polygonRecord) = (_e151 - 1f);
        }
    }
    let _e153 = featherRecord;
    if (_e153 >= 0f) {
        let _e155 = featherRecord;
        param_168 = _e155;
        let _e156 = fetch_u0028_f1_u003b((&param_168));
        local_17 = _e156;
    } else {
        local_17 = vec4<f32>(-1f, 0f, 0f, 0f);
    }
    let _e157 = local_17;
    feather_1 = _e157;
    let _e158 = v_local_1;
    let _e159 = feather_1;
    p_4 = (_e158 - _e159.yz);
    let _e162 = p_4;
    let _e163 = v_local_1;
    let _e165 = (*slab_1);
    param_169 = _e165;
    let _e166 = p_4;
    param_170 = _e166;
    param_171 = (_e162 - _e163);
    let _e167 = (*dpdx_4);
    param_172 = _e167;
    let _e168 = (*dpdy_4);
    param_173 = _e168;
    let _e169 = aaScale_2;
    param_174 = _e169;
    let _e170 = feather_1;
    param_175 = _e170;
    let _e171 = coverage_u0028_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf4_u003b((&param_169), (&param_170), (&param_171), (&param_172), (&param_173), (&param_174), (&param_175));
    alpha_2 = _e171;
    let _e172 = alpha_2;
    (*covered) = (_e172 > 0f);
    let _e174 = (*covered);
    if !(_e174) {
        return vec4<f32>(0f, 0f, 0f, 0f);
    }
    let _e177 = (*slab_1)[2u];
    param_176 = _e177;
    let _e178 = fetch_u0028_f1_u003b((&param_176));
    color_5 = _e178;
    let _e179 = paintRecord;
    if (_e179 >= 0f) {
        let _e181 = paintRecord;
        param_177 = _e181;
        let _e182 = p_4;
        param_178 = _e182;
        let _e183 = (*dpdx_4);
        param_179 = _e183;
        let _e184 = (*dpdy_4);
        param_180 = _e184;
        let _e185 = (*gradient_2);
        param_181 = _e185;
        let _e186 = paint_u0028_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_b1_u003b((&param_177), (&param_178), (&param_179), (&param_180), (&param_181));
        let _e187 = param_181;
        (*gradient_2) = _e187;
        local_18 = _e186;
    } else {
        local_18 = vec4<f32>(1f, 1f, 1f, 1f);
    }
    let _e188 = local_18;
    paintColor = _e188;
    let _e189 = dark;
    if _e189 {
        let _e191 = (*slab_1)[2u];
        param_182 = (_e191 + 2f);
        let _e193 = fetch_u0028_f1_u003b((&param_182));
        darkColor = _e193;
        let _e195 = (*slab_1)[2u];
        param_183 = (_e195 + 3f);
        let _e197 = fetch_u0028_f1_u003b((&param_183));
        style = _e197;
        let _e198 = style;
        let _e199 = paintColor;
        paintColor = (_e199 * _e198);
        let _e201 = darkColor;
        let _e204 = paintColor[3u];
        let _e205 = paintColor;
        let _e210 = color_5;
        let _e212 = paintColor;
        let _e215 = ((_e201.xyz * (vec3(_e204) - _e205.xyz)) + (_e210.xyz * _e212.xyz));
        let _e217 = paintColor[3u];
        let _e219 = color_5[3u];
        color_5 = vec4<f32>(_e215.x, _e215.y, _e215.z, (_e217 * _e219));
    } else {
        let _e225 = paintColor;
        let _e226 = color_5;
        color_5 = (_e226 * _e225);
    }
    let _e228 = alpha_2;
    if (false && (_e228 < 1f)) {
        let _e231 = alpha_2;
        let _e232 = gl_FragCoord_1;
        param_184 = _e232.xy;
        let _e234 = dither_u0028_vf2_u003b((&param_184));
        alpha_2 = clamp((_e231 + (_e234 * 0.003921569f)), 0f, 1f);
    }
    let _e238 = color_5;
    let _e239 = alpha_2;
    return (_e238 * _e239);
}

fn featherColor_u0028_vf4_u003b(slab_2: ptr<function, vec4<f32>>) -> vec4<f32> {
    var mapping_1: vec4<f32>;
    var param_185: f32;
    var color_6: vec4<f32>;
    var param_186: f32;
    var param_187: vec2<f32>;
    var param_188: f32;

    let _e82 = (*slab_2)[0u];
    param_185 = _e82;
    let _e83 = fetch_u0028_f1_u003b((&param_185));
    mapping_1 = _e83;
    let _e85 = (*slab_2)[0u];
    param_186 = (_e85 + 2f);
    let _e87 = fetch_u0028_f1_u003b((&param_186));
    color_6 = _e87;
    let _e88 = color_6;
    let _e89 = window_u0028_();
    let _e90 = mapping_1;
    let _e93 = mapping_1;
    param_187 = ((_e89 * _e90.xy) + _e93.zw);
    let _e96 = sample0_u0028_s21_u003b_vf2_u003b(u_feather_image, u_feather_sampler, (&param_187));
    let _e99 = (*slab_2)[2u];
    param_188 = _e99;
    let _e100 = clipSample_u0028_f1_u003b((&param_188));
    return (_e88 * (_e96.x * _e100));
}

fn main_1() {
    var dpdx_5: vec2<f32>;
    var dpdy_5: vec2<f32>;
    var slabTexel: f32;
    var slab_3: vec4<f32>;
    var param_189: f32;
    var color_7: vec4<f32>;
    var param_190: vec4<f32>;
    var covered_1: bool;
    var gradient_3: bool;
    var polygonRecord_1: f32;
    var param_191: vec4<f32>;
    var param_192: vec2<f32>;
    var param_193: vec2<f32>;
    var param_194: bool;
    var param_195: bool;
    var param_196: f32;
    var param_197: vec4<f32>;
    var darken: bool;
    var burn: bool;
    var param_198: vec4<f32>;
    var color_8: vec4<f32>;
    var param_199: vec4<f32>;
    var param_200: vec2<f32>;
    var param_201: vec2<f32>;
    var param_202: bool;
    var param_203: bool;
    var param_204: f32;
    var param_205: vec2<f32>;
    var param_206: f32;
    var phi_2843_: bool;

    let _e103 = v_local_1;
    let _e104 = dpdx(_e103);
    dpdx_5 = _e104;
    let _e105 = v_local_1;
    let _e106 = dpdy(_e105);
    dpdy_5 = _e106;
    let _e107 = v_slab_1;
    slabTexel = _e107;
    let _e108 = slabTexel;
    param_189 = _e108;
    let _e109 = fetch_u0028_f1_u003b((&param_189));
    slab_3 = _e109;
    let _e112 = unnamed.u_flags[2u];
    if (_e112 > 0.5f) {
        let _e115 = slab_3[1u];
        if (_e115 < 0f) {
            let _e117 = slab_3;
            param_190 = _e117;
            let _e118 = featherColor_u0028_vf4_u003b((&param_190));
            color_7 = _e118;
        } else {
            let _e119 = slab_3;
            param_191 = _e119;
            let _e120 = dpdx_5;
            param_192 = _e120;
            let _e121 = dpdy_5;
            param_193 = _e121;
            let _e122 = shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b((&param_191), (&param_192), (&param_193), (&param_194), (&param_195), (&param_196));
            let _e123 = param_194;
            covered_1 = _e123;
            let _e124 = param_195;
            gradient_3 = _e124;
            let _e125 = param_196;
            polygonRecord_1 = _e125;
            color_7 = _e122;
        }
        let _e126 = color_7;
        param_197 = _e126;
        let _e127 = coverageOutput_u0028_vf4_u003b((&param_197));
        fragColor = _e127;
        return;
    }
    let _e130 = unnamed.u_flags[1u];
    darken = (abs((_e130 - 2f)) < 0.5f);
    let _e136 = unnamed.u_flags[1u];
    burn = (_e136 > 2.5f);
    let _e139 = slab_3[1u];
    if (_e139 < 0f) {
        let _e141 = slab_3;
        param_198 = _e141;
        let _e142 = featherColor_u0028_vf4_u003b((&param_198));
        fragColor = _e142;
        let _e143 = darken;
        if _e143 {
            let _e145 = fragColor[3u];
            let _e147 = fragColor;
            let _e150 = (_e147.xyz + vec3((1f - _e145)));
            fragColor[0u] = _e150.x;
            fragColor[1u] = _e150.y;
            fragColor[2u] = _e150.z;
        }
        let _e157 = burn;
        if _e157 {
            let _e159 = fragColor[3u];
            let _e160 = fragColor;
            let _e163 = (vec3(_e159) - _e160.xyz);
            fragColor[0u] = _e163.x;
            fragColor[1u] = _e163.y;
            fragColor[2u] = _e163.z;
        }
        return;
    }
    let _e170 = slab_3;
    param_199 = _e170;
    let _e171 = dpdx_5;
    param_200 = _e171;
    let _e172 = dpdy_5;
    param_201 = _e172;
    let _e173 = shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b((&param_199), (&param_200), (&param_201), (&param_202), (&param_203), (&param_204));
    let _e174 = param_202;
    covered_1 = _e174;
    let _e175 = param_203;
    gradient_3 = _e175;
    let _e176 = param_204;
    polygonRecord_1 = _e176;
    color_8 = _e173;
    let _e177 = covered_1;
    if !(_e177) {
        let _e179 = darken;
        let _e181 = vec3(select(0f, 1f, _e179));
        fragColor = vec4<f32>(_e181.x, _e181.y, _e181.z, 0f);
        return;
    }
    let _e186 = gradient_3;
    let _e187 = (true && _e186);
    phi_2843_ = _e187;
    if _e187 {
        let _e189 = color_8[3u];
        phi_2843_ = (_e189 > 0.99607843f);
    }
    let _e192 = phi_2843_;
    if _e192 {
        let _e193 = color_8;
        let _e195 = gl_FragCoord_1;
        param_205 = (_e195.xy + vec2<f32>(0f, 0f));
        let _e198 = dither_u0028_vf2_u003b((&param_205));
        let _e204 = clamp((_e193.xyz + vec3((_e198 * 0.003921569f))), vec3(0f), vec3(1f));
        color_8[0u] = _e204.x;
        color_8[1u] = _e204.y;
        color_8[2u] = _e204.z;
    }
    let _e211 = color_8;
    let _e212 = polygonRecord_1;
    param_206 = _e212;
    let _e213 = clipSample_u0028_f1_u003b((&param_206));
    fragColor = (_e211 * _e213);
    let _e215 = darken;
    if _e215 {
        let _e217 = fragColor[3u];
        let _e219 = fragColor;
        let _e222 = (_e219.xyz + vec3((1f - _e217)));
        fragColor[0u] = _e222.x;
        fragColor[1u] = _e222.y;
        fragColor[2u] = _e222.z;
    }
    let _e229 = burn;
    if _e229 {
        let _e231 = fragColor[3u];
        let _e232 = fragColor;
        let _e235 = (vec3(_e231) - _e232.xyz);
        fragColor[0u] = _e235.x;
        fragColor[1u] = _e235.y;
        fragColor[2u] = _e235.z;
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
