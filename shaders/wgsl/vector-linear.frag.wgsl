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
    let _e82 = (*uv);
    let _e83 = textureSampleLevel(s_image, s_sampler, _e82, 0f);
    return _e83;
}

fn window_u0028_() -> vec2<f32> {
    let _e79 = v_position_1;
    let _e82 = v_position_1[2u];
    let _e86 = unnamed.u_viewport;
    let _e90 = unnamed.u_viewport;
    return (((_e79.xy / vec2(_e82)) * _e86.zw) + _e90.xy);
}

fn fetch_u0028_f1_u003b(texel: ptr<function, f32>) -> vec4<f32> {
    var t: i32;

    let _e81 = (*texel);
    t = i32(_e81);
    let _e83 = t;
    let _e85 = t;
    let _e89 = textureLoad(u_data_image, vec2<i32>((_e83 & 255i), (_e85 >> bitcast<u32>(8i))), 0i);
    return _e89;
}

fn clipSample_u0028_f1_u003b(record: ptr<function, f32>) -> f32 {
    var mapping: vec4<f32>;
    var param: f32;
    var param_1: vec2<f32>;
    var param_2: vec2<f32>;

    let _e84 = (*record);
    if (_e84 >= 0f) {
        let _e86 = (*record);
        param = _e86;
        let _e87 = fetch_u0028_f1_u003b((&param));
        mapping = _e87;
        let _e88 = window_u0028_();
        let _e89 = mapping;
        let _e92 = mapping;
        param_1 = ((_e88 * _e89.xy) + _e92.zw);
        let _e95 = sample0_u0028_s21_u003b_vf2_u003b(u_clip_image, u_clip_sampler, (&param_1));
        return _e95.x;
    }
    let _e99 = unnamed.u_flags[3u];
    if (_e99 != 0f) {
        let _e101 = window_u0028_();
        let _e103 = unnamed.u_clipMap;
        let _e107 = unnamed.u_clipMap;
        param_2 = ((_e101 * _e103.xy) + _e107.zw);
        let _e110 = sample0_u0028_s21_u003b_vf2_u003b(u_clip_image, u_clip_sampler, (&param_2));
        return _e110.x;
    }
    return 1f;
}

fn dither_u0028_vf2_u003b(p: ptr<function, vec2<f32>>) -> f32 {
    let _e80 = (*p);
    return (fract((52.982918f * fract(dot(_e80, vec2<f32>(0.06711056f, 0.00583715f))))) - 0.5f);
}

fn spinePreblend_u0028_vf4_u003b_f1_u003b(color: ptr<function, vec4<f32>>, preblend: ptr<function, f32>) -> vec4<f32> {
    let _e81 = (*preblend);
    if (_e81 == 4f) {
        let _e84 = (*color)[3u];
        let _e87 = (*color);
        let _e90 = (_e87.xyz + vec3(((1f - _e84) * 0.5f)));
        (*color)[0u] = _e90.x;
        (*color)[1u] = _e90.y;
        (*color)[2u] = _e90.z;
    } else {
        let _e97 = (*preblend);
        if (_e97 == 3f) {
            let _e100 = (*color)[3u];
            let _e101 = (*color);
            let _e104 = (vec3(_e100) - _e101.xyz);
            (*color)[0u] = _e104.x;
            (*color)[1u] = _e104.y;
            (*color)[2u] = _e104.z;
        } else {
            let _e111 = (*preblend);
            if (_e111 == 2f) {
                let _e114 = (*color)[3u];
                let _e116 = (*color);
                let _e119 = (_e116.xyz + vec3((1f - _e114)));
                (*color)[0u] = _e119.x;
                (*color)[1u] = _e119.y;
                (*color)[2u] = _e119.z;
            }
        }
    }
    let _e126 = (*color);
    return _e126;
}

fn spineSrgb_u0028_vf3_u003b(c: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e80 = (*c);
    return max(((pow(_e80, vec3<f32>(0.41666666f, 0.41666666f, 0.41666666f)) * 1.055f) - vec3(0.055f)), vec3(0f));
}

fn spineSrgbPma_u0028_vf4_u003b(color_1: ptr<function, vec4<f32>>) -> vec4<f32> {
    var local: vec4<f32>;
    var param_3: vec3<f32>;
    var param_4: vec3<f32>;

    let _e84 = (*color_1)[3u];
    if (_e84 > 0f) {
        let _e86 = (*color_1);
        let _e89 = (*color_1)[3u];
        param_3 = min((_e86.xyz / vec3(_e89)), vec3(1f));
        let _e94 = spineSrgb_u0028_vf3_u003b((&param_3));
        let _e96 = (*color_1)[3u];
        let _e97 = (_e94 * _e96);
        let _e99 = (*color_1)[3u];
        local = vec4<f32>(_e97.x, _e97.y, _e97.z, _e99);
    } else {
        let _e104 = (*color_1);
        param_4 = _e104.xyz;
        let _e106 = spineSrgb_u0028_vf3_u003b((&param_4));
        local = vec4<f32>(_e106.x, _e106.y, _e106.z, 0f);
    }
    let _e111 = local;
    return _e111;
}

fn preblendOutput_u0028_vf4_u003b(color_2: ptr<function, vec4<f32>>) -> vec4<f32> {
    var param_5: vec4<f32>;
    var param_6: vec4<f32>;
    var param_7: f32;

    let _e85 = unnamed.u_flags[1u];
    if (_e85 == 4f) {
        let _e87 = (*color_2);
        param_5 = _e87;
        let _e88 = spineSrgbPma_u0028_vf4_u003b((&param_5));
        (*color_2) = _e88;
    }
    let _e89 = (*color_2);
    param_6 = _e89;
    let _e92 = unnamed.u_flags[1u];
    param_7 = _e92;
    let _e93 = spinePreblend_u0028_vf4_u003b_f1_u003b((&param_6), (&param_7));
    return _e93;
}

fn clipRemap_u0028_f1_u003b_f1_u003b(c_1: ptr<function, f32>, perPixel: ptr<function, f32>) -> f32 {
    let _e81 = (*c_1);
    let _e84 = unnamed.u_clipMap[0u];
    let _e88 = unnamed.u_clipMap[1u];
    let _e89 = (*perPixel);
    let _e90 = (*c_1);
    let _e91 = (*c_1);
    return clamp((((_e81 - _e84) / max(_e88, min(_e89, (2f * min(_e90, (1f - _e91)))))) + 0.5f), 0f, 1f);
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

    let _e102 = unnamed.u_clipMap[3u];
    inverse = ((_e102 - (floor((_e102 / 2f)) * 2f)) == 1f);
    let _e108 = inverse;
    none = select(0f, 1f, _e108);
    let _e110 = inverse;
    if _e110 {
        let _e111 = (*alpha);
        let _e112 = (*value);
        local_1 = (_e111 - _e112);
    } else {
        let _e114 = (*value);
        local_1 = _e114;
    }
    let _e115 = local_1;
    let _e116 = (*alpha);
    let _e118 = none;
    let _e119 = none;
    c_2 = (vec2(_e115) + (vec2<f32>(_e118, (1f - _e119)) * (1f - _e116)));
    let _e125 = c_2;
    let _e126 = dpdx(_e125);
    dx = _e126;
    let _e127 = c_2;
    let _e128 = dpdy(_e127);
    dy = _e128;
    let _e129 = dx;
    let _e130 = dx;
    let _e132 = dy;
    let _e133 = dy;
    perPixel_1 = sqrt(((_e129 * _e130) + (_e132 * _e133)));
    let _e138 = c_2[0u];
    param_8 = _e138;
    let _e140 = perPixel_1[0u];
    param_9 = _e140;
    let _e141 = clipRemap_u0028_f1_u003b_f1_u003b((&param_8), (&param_9));
    over = _e141;
    let _e143 = c_2[1u];
    param_10 = _e143;
    let _e145 = perPixel_1[1u];
    param_11 = _e145;
    let _e146 = clipRemap_u0028_f1_u003b_f1_u003b((&param_10), (&param_11));
    full = _e146;
    let _e149 = unnamed.u_clipMap[2u];
    background = _e149;
    let _e150 = none;
    param_12 = (1f - _e150);
    param_13 = 0f;
    let _e152 = clipRemap_u0028_f1_u003b_f1_u003b((&param_12), (&param_13));
    let _e153 = background;
    range = (_e152 - _e153);
    let _e155 = range;
    if (_e155 != 0f) {
        let _e157 = full;
        let _e158 = over;
        let _e160 = range;
        local_2 = min((1f - ((_e157 - _e158) / _e160)), 1f);
    } else {
        local_2 = 0f;
    }
    let _e164 = local_2;
    a = _e164;
    let _e165 = over;
    let _e166 = a;
    let _e168 = background;
    let _e171 = vec3((_e165 - ((1f - _e166) * _e168)));
    let _e172 = a;
    return vec4<f32>(_e171.x, _e171.y, _e171.z, _e172);
}

fn clipLuminance_u0028_vf4_u003b(color_3: ptr<function, vec4<f32>>) -> f32 {
    let _e80 = (*color_3);
    return dot(_e80.xyz, vec3<f32>(0.2125f, 0.7154f, 0.0721f));
}

fn coverageOutput_u0028_vf4_u003b(color_4: ptr<function, vec4<f32>>) -> vec4<f32> {
    var value_1: f32;
    var param_14: vec4<f32>;
    var param_15: vec4<f32>;
    var param_16: f32;
    var param_17: f32;
    var local_3: f32;

    let _e87 = (*color_4)[3u];
    value_1 = _e87;
    let _e90 = unnamed.u_flags[2u];
    if (_e90 >= 2f) {
        let _e92 = (*color_4);
        param_14 = _e92;
        let _e93 = spineSrgbPma_u0028_vf4_u003b((&param_14));
        (*color_4) = _e93;
        let _e94 = (*color_4);
        param_15 = _e94;
        let _e95 = clipLuminance_u0028_vf4_u003b((&param_15));
        value_1 = _e95;
    }
    let _e98 = unnamed.u_clipMap[1u];
    if (_e98 > 0f) {
        let _e100 = value_1;
        param_16 = _e100;
        let _e102 = (*color_4)[3u];
        param_17 = _e102;
        let _e103 = remapSource_u0028_f1_u003b_f1_u003b((&param_16), (&param_17));
        return _e103;
    }
    let _e106 = unnamed.u_flags[2u];
    if (_e106 == 1f) {
        let _e109 = (*color_4)[3u];
        return vec4(_e109);
    }
    let _e113 = unnamed.u_flags[2u];
    if (_e113 == 3f) {
        let _e116 = (*color_4)[3u];
        let _e117 = value_1;
        local_3 = (_e116 - _e117);
    } else {
        let _e119 = value_1;
        local_3 = _e119;
    }
    let _e120 = local_3;
    let _e121 = vec3(_e120);
    let _e123 = (*color_4)[3u];
    return vec4<f32>(_e121.x, _e121.y, _e121.z, _e123);
}

fn spineLinear_u0028_vf3_u003b(c_3: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e80 = (*c_3);
    let _e81 = (*c_3);
    let _e82 = (*c_3);
    return (_e80 * ((_e81 * ((_e82 * 0.30530602f) + vec3(0.6821711f))) + vec3(0.012522878f)));
}

fn spineLinearPma_u0028_vf3_u003b_f1_u003b(rgb: ptr<function, vec3<f32>>, alpha_1: ptr<function, f32>) -> vec3<f32> {
    var local_4: vec3<f32>;
    var param_18: vec3<f32>;
    var param_19: vec3<f32>;

    let _e84 = (*alpha_1);
    if (_e84 > 0f) {
        let _e86 = (*rgb);
        let _e87 = (*alpha_1);
        param_18 = min((_e86 / vec3(_e87)), vec3(1f));
        let _e92 = spineLinear_u0028_vf3_u003b((&param_18));
        let _e93 = (*alpha_1);
        local_4 = (_e92 * _e93);
    } else {
        let _e95 = (*rgb);
        param_19 = _e95;
        let _e96 = spineLinear_u0028_vf3_u003b((&param_19));
        local_4 = _e96;
    }
    let _e97 = local_4;
    return _e97;
}

fn tileNone_u0028_f1_u003b_f1_u003b_b1_u003b(t_1: ptr<function, f32>, fw: ptr<function, f32>, radial: ptr<function, bool>) -> f32 {
    var h: f32;
    var cover: f32;
    var local_5: f32;

    let _e85 = (*fw);
    if (_e85 <= 0f) {
        return 0f;
    }
    let _e87 = (*fw);
    h = (_e87 * 0.5f);
    let _e89 = (*t_1);
    let _e90 = h;
    let _e93 = (*t_1);
    let _e94 = h;
    let _e96 = (*radial);
    let _e100 = (*fw);
    cover = clamp(((min((_e89 + _e90), 1f) - max((_e93 - _e94), select(0f, -1f, _e96))) / _e100), 0f, 1f);
    if true {
        let _e103 = cover;
        local_5 = _e103;
    } else {
        let _e104 = cover;
        local_5 = step(0.5f, _e104);
    }
    let _e106 = local_5;
    return _e106;
}

fn paintSample_u0028_vf2_u003b_vf2_u003b_vf2_u003b(uv_1: ptr<function, vec2<f32>>, uvdx: ptr<function, vec2<f32>>, uvdy: ptr<function, vec2<f32>>) -> vec4<f32> {
    let _e82 = (*uv_1);
    let _e83 = (*uvdx);
    let _e84 = (*uvdy);
    let _e85 = textureSampleGrad(u_paint_image, u_paint_sampler, _e82, _e83, _e84);
    return _e85;
}

fn tile_u0028_f1_u003b_f1_u003b(t_2: ptr<function, f32>, mode: ptr<function, f32>) -> f32 {
    let _e81 = (*mode);
    if (_e81 == 2f) {
        let _e83 = (*t_2);
        let _e84 = (*t_2);
        return (1f - abs(((_e83 - (2f * floor((_e84 * 0.5f)))) - 1f)));
    }
    let _e92 = (*mode);
    if (_e92 == 1f) {
        let _e94 = (*t_2);
        return fract(_e94);
    }
    let _e96 = (*t_2);
    return clamp(_e96, 0f, 1f);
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
    var param_31: bool;
    var param_32: f32;
    var param_33: f32;
    var param_34: bool;

    let _e111 = (*record_1);
    param_20 = (_e111 + 2f);
    let _e113 = fetch_u0028_f1_u003b((&param_20));
    r2_ = _e113;
    let _e115 = (*r1_)[1u];
    type_24 = _e115;
    let _e116 = type_24;
    if (_e116 == 6f) {
        let _e118 = window_u0028_();
        local_6 = _e118;
    } else {
        let _e119 = (*p_1);
        local_6 = _e119;
    }
    let _e120 = local_6;
    at = _e120;
    let _e122 = (*r1_)[0u];
    tileY = floor((_e122 * 0.25f));
    let _e126 = (*r1_)[0u];
    let _e127 = tileY;
    tileX = (_e126 - (_e127 * 4f));
    let _e130 = (*r0_);
    let _e132 = at;
    let _e135 = r2_[2u];
    let _e137 = (*r0_);
    let _e139 = at;
    let _e142 = r2_[3u];
    st = vec2<f32>((dot(_e130.xy, _e132) + _e135), (dot(_e137.zw, _e139) + _e142));
    let _e145 = (*r1_);
    let _e148 = st[0u];
    param_21 = _e148;
    let _e149 = tileX;
    param_22 = _e149;
    let _e150 = tile_u0028_f1_u003b_f1_u003b((&param_21), (&param_22));
    let _e152 = st[1u];
    param_23 = _e152;
    let _e153 = tileY;
    param_24 = _e153;
    let _e154 = tile_u0028_f1_u003b_f1_u003b((&param_23), (&param_24));
    let _e156 = r2_;
    uv_2 = (_e145.zw + (vec2<f32>(_e150, _e154) * _e156.xy));
    let _e160 = type_24;
    let _e162 = type_24;
    if ((_e160 == 5f) || (_e162 == 6f)) {
        let _e165 = uv_2;
        param_25 = _e165;
        let _e166 = sample0_u0028_s21_u003b_vf2_u003b(u_feather_image, u_feather_sampler, (&param_25));
        return vec4(_e166.x);
    }
    let _e169 = (*r0_);
    let _e171 = (*dpdx_);
    let _e173 = (*r0_);
    let _e175 = (*dpdx_);
    stdx = vec2<f32>(dot(_e169.xy, _e171), dot(_e173.zw, _e175));
    let _e178 = (*r0_);
    let _e180 = (*dpdy_);
    let _e182 = (*r0_);
    let _e184 = (*dpdy_);
    stdy = vec2<f32>(dot(_e178.xy, _e180), dot(_e182.zw, _e184));
    let _e187 = stdx;
    let _e188 = r2_;
    let _e191 = stdy;
    let _e192 = r2_;
    let _e195 = uv_2;
    param_26 = _e195;
    param_27 = (_e187 * _e188.xy);
    param_28 = (_e191 * _e192.xy);
    let _e196 = paintSample_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_26), (&param_27), (&param_28));
    color_5 = _e196;
    let _e199 = unnamed.u_flags[0u];
    if (_e199 == 2f) {
        let _e202 = color_5[3u];
        let _e203 = color_5;
        let _e205 = (_e203.xyz * _e202);
        color_5[0u] = _e205.x;
        color_5[1u] = _e205.y;
        color_5[2u] = _e205.z;
    }
    let _e212 = tileX;
    if (_e212 == 3f) {
        let _e215 = stdx[0u];
        let _e218 = stdy[0u];
        let _e222 = st[0u];
        param_29 = _e222;
        param_30 = (abs(_e215) + abs(_e218));
        param_31 = false;
        let _e223 = tileNone_u0028_f1_u003b_f1_u003b_b1_u003b((&param_29), (&param_30), (&param_31));
        let _e224 = color_5;
        color_5 = (_e224 * _e223);
    }
    let _e226 = tileY;
    if (_e226 == 3f) {
        let _e229 = stdx[1u];
        let _e232 = stdy[1u];
        let _e236 = st[1u];
        param_32 = _e236;
        param_33 = (abs(_e229) + abs(_e232));
        param_34 = false;
        let _e237 = tileNone_u0028_f1_u003b_f1_u003b_b1_u003b((&param_32), (&param_33), (&param_34));
        let _e238 = color_5;
        color_5 = (_e238 * _e237);
    }
    let _e240 = color_5;
    return _e240;
}

fn ramp_u0028_f1_u003b_f1_u003b_f1_u003b(t_3: ptr<function, f32>, colors: ptr<function, f32>, transitions: ptr<function, f32>) -> vec4<f32> {
    var color_6: vec4<f32>;
    var param_35: f32;
    var n: i32;
    var stop: f32;
    var i: i32;
    var s: vec4<f32>;
    var param_36: f32;
    var param_37: f32;
    var param_38: vec3<f32>;
    var param_39: f32;

    let _e92 = (*colors);
    param_35 = _e92;
    let _e93 = fetch_u0028_f1_u003b((&param_35));
    color_6 = _e93;
    let _e94 = (*transitions);
    n = i32(_e94);
    let _e96 = (*colors);
    stop = (_e96 + 1f);
    i = 0i;
    loop {
        let _e98 = i;
        if (_e98 < 15i) {
            let _e100 = i;
            let _e101 = n;
            if (_e100 >= _e101) {
                break;
            }
            let _e103 = stop;
            param_36 = _e103;
            let _e104 = fetch_u0028_f1_u003b((&param_36));
            s = _e104;
            let _e105 = (*t_3);
            let _e107 = s[0u];
            if (_e105 <= _e107) {
                break;
            }
            let _e109 = stop;
            param_37 = (_e109 + 1f);
            let _e111 = fetch_u0028_f1_u003b((&param_37));
            let _e112 = (*t_3);
            let _e114 = s[0u];
            let _e117 = s[1u];
            let _e121 = color_6;
            color_6 = (_e121 + (_e111 * min(((_e112 - _e114) * _e117), 1f)));
            let _e123 = stop;
            stop = (_e123 + 2f);
            continue;
        } else {
            break;
        }
        continuing {
            let _e125 = i;
            i = (_e125 + 1i);
        }
    }
    let _e127 = color_6;
    param_38 = _e127.xyz;
    let _e130 = color_6[3u];
    param_39 = _e130;
    let _e131 = spineLinearPma_u0028_vf3_u003b_f1_u003b((&param_38), (&param_39));
    color_6[0u] = _e131.x;
    color_6[1u] = _e131.y;
    color_6[2u] = _e131.z;
    let _e138 = color_6;
    return _e138;
}

fn atan2Fast_u0028_f1_u003b_f1_u003b(y: ptr<function, f32>, x: ptr<function, f32>) -> f32 {
    var ax: f32;
    var ay: f32;
    var z: f32;
    var a_1: f32;
    var local_7: f32;

    let _e86 = (*x);
    ax = abs(_e86);
    let _e88 = (*y);
    ay = abs(_e88);
    let _e90 = ax;
    let _e91 = ay;
    let _e93 = ax;
    let _e94 = ay;
    z = (min(_e90, _e91) / max(max(_e93, _e94), 0.00000000000000000001f));
    let _e98 = z;
    let _e101 = z;
    a_1 = ((1.0584795f - (0.2730814f * _e98)) * _e101);
    let _e103 = ay;
    let _e104 = ax;
    if (_e103 > _e104) {
        let _e106 = a_1;
        a_1 = (1.5707964f - _e106);
    }
    let _e108 = (*x);
    if (_e108 < 0f) {
        let _e110 = a_1;
        a_1 = (3.1415927f - _e110);
    }
    let _e112 = (*y);
    if (_e112 < 0f) {
        let _e114 = a_1;
        local_7 = -(_e114);
    } else {
        let _e116 = a_1;
        local_7 = _e116;
    }
    let _e117 = local_7;
    return _e117;
}

fn det_u0028_vf2_u003b_vf2_u003b(a_2: ptr<function, vec2<f32>>, b: ptr<function, vec2<f32>>) -> f32 {
    let _e82 = (*a_2)[0u];
    let _e84 = (*b)[1u];
    let _e87 = (*b)[0u];
    let _e89 = (*a_2)[1u];
    return ((_e82 * _e84) - (_e87 * _e89));
}

fn paint_u0028_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_b1_u003b(record_2: ptr<function, f32>, p_2: ptr<function, vec2<f32>>, dpdx_1: ptr<function, vec2<f32>>, dpdy_1: ptr<function, vec2<f32>>, gradient: ptr<function, bool>) -> vec4<f32> {
    var r0_1: vec4<f32>;
    var param_40: f32;
    var r1_1: vec4<f32>;
    var param_41: f32;
    var color_7: vec4<f32>;
    var type_25: f32;
    var colors_1: f32;
    var cover_1: f32;
    var none_1: bool;
    var t_4: f32;
    var param_42: f32;
    var param_43: f32;
    var param_44: bool;
    var d: vec2<f32>;
    var d2_: f32;
    var dt: vec2<f32>;
    var local_8: vec2<f32>;
    var param_45: f32;
    var param_46: f32;
    var param_47: bool;
    var d_1: vec2<f32>;
    var param_48: vec2<f32>;
    var param_49: vec2<f32>;
    var param_50: f32;
    var param_51: f32;
    var focal: vec4<f32>;
    var param_52: f32;
    var d_2: vec2<f32>;
    var de: f32;
    var root: f32;
    var dt_1: vec2<f32>;
    var param_53: f32;
    var param_54: f32;
    var param_55: bool;
    var param_56: f32;
    var param_57: f32;
    var param_58: f32;
    var param_59: f32;
    var param_60: f32;
    var param_61: f32;
    var param_62: f32;
    var param_63: f32;
    var param_64: vec4<f32>;
    var param_65: vec4<f32>;
    var param_66: vec2<f32>;
    var param_67: vec2<f32>;
    var param_68: vec2<f32>;

    let _e131 = (*record_2);
    param_40 = _e131;
    let _e132 = fetch_u0028_f1_u003b((&param_40));
    r0_1 = _e132;
    let _e133 = (*record_2);
    param_41 = (_e133 + 1f);
    let _e135 = fetch_u0028_f1_u003b((&param_41));
    r1_1 = _e135;
    color_7 = vec4<f32>(1f, 1f, 1f, 1f);
    let _e137 = r1_1[1u];
    type_25 = _e137;
    let _e138 = type_25;
    if (_e138 < 4f) {
        (*gradient) = true;
        let _e140 = (*record_2);
        colors_1 = (_e140 + 2f);
        cover_1 = 1f;
        let _e143 = r1_1[2u];
        none_1 = (_e143 == 3f);
        let _e145 = type_25;
        if (_e145 == 0f) {
            let _e147 = (*p_2);
            let _e148 = r0_1;
            let _e151 = r0_1;
            t_4 = dot((_e147 - _e148.xy), _e151.zw);
            let _e154 = none_1;
            if _e154 {
                let _e155 = r0_1;
                let _e157 = (*dpdx_1);
                let _e160 = r0_1;
                let _e162 = (*dpdy_1);
                let _e166 = t_4;
                param_42 = _e166;
                param_43 = (abs(dot(_e155.zw, _e157)) + abs(dot(_e160.zw, _e162)));
                param_44 = false;
                let _e167 = tileNone_u0028_f1_u003b_f1_u003b_b1_u003b((&param_42), (&param_43), (&param_44));
                cover_1 = _e167;
            }
        } else {
            let _e168 = type_25;
            if (_e168 == 1f) {
                let _e170 = (*p_2);
                let _e171 = r0_1;
                d = (_e170 - _e171.xy);
                let _e174 = d;
                let _e177 = r0_1[2u];
                t_4 = (length(_e174) * _e177);
                let _e179 = none_1;
                if _e179 {
                    let _e180 = d;
                    let _e181 = d;
                    d2_ = dot(_e180, _e181);
                    let _e183 = d2_;
                    if (_e183 > 0f) {
                        let _e185 = d;
                        let _e187 = r0_1[2u];
                        let _e188 = d2_;
                        local_8 = (_e185 * (_e187 * inverseSqrt(_e188)));
                    } else {
                        let _e193 = r0_1[2u];
                        local_8 = vec2<f32>(_e193, 0f);
                    }
                    let _e195 = local_8;
                    dt = _e195;
                    let _e196 = dt;
                    let _e197 = (*dpdx_1);
                    let _e200 = dt;
                    let _e201 = (*dpdy_1);
                    let _e205 = t_4;
                    param_45 = _e205;
                    param_46 = (abs(dot(_e196, _e197)) + abs(dot(_e200, _e201)));
                    param_47 = true;
                    let _e206 = tileNone_u0028_f1_u003b_f1_u003b_b1_u003b((&param_45), (&param_46), (&param_47));
                    cover_1 = _e206;
                }
            } else {
                let _e207 = type_25;
                if (_e207 == 3f) {
                    let _e209 = (*p_2);
                    let _e210 = r0_1;
                    d_1 = (_e209 - _e210.xy);
                    let _e213 = r0_1;
                    param_48 = _e213.zw;
                    let _e215 = d_1;
                    param_49 = _e215;
                    let _e216 = det_u0028_vf2_u003b_vf2_u003b((&param_48), (&param_49));
                    let _e217 = r0_1;
                    let _e219 = d_1;
                    param_50 = _e216;
                    param_51 = dot(_e217.zw, _e219);
                    let _e221 = atan2Fast_u0028_f1_u003b_f1_u003b((&param_50), (&param_51));
                    t_4 = fract((_e221 * 0.15915494f));
                } else {
                    let _e224 = colors_1;
                    param_52 = _e224;
                    let _e225 = fetch_u0028_f1_u003b((&param_52));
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
                    t_4 = ((_e250 - _e251) * _e254);
                    let _e256 = none_1;
                    if _e256 {
                        let _e257 = de;
                        let _e258 = focal;
                        let _e262 = focal[3u];
                        let _e263 = d_2;
                        let _e266 = root;
                        let _e270 = focal;
                        let _e274 = focal[2u];
                        let _e276 = r0_1[2u];
                        dt_1 = (((((_e258.xy * _e257) + (_e263 * _e262)) / vec2(max(_e266, 0.00000000000000000001f))) - _e270.xy) * (_e274 * _e276));
                        let _e279 = dt_1;
                        let _e280 = (*dpdx_1);
                        let _e283 = dt_1;
                        let _e284 = (*dpdy_1);
                        let _e288 = t_4;
                        param_53 = _e288;
                        param_54 = (abs(dot(_e279, _e280)) + abs(dot(_e283, _e284)));
                        param_55 = true;
                        let _e289 = tileNone_u0028_f1_u003b_f1_u003b_b1_u003b((&param_53), (&param_54), (&param_55));
                        cover_1 = _e289;
                    }
                }
            }
        }
        let _e290 = t_4;
        param_56 = _e290;
        let _e292 = r1_1[2u];
        param_57 = _e292;
        let _e293 = tile_u0028_f1_u003b_f1_u003b((&param_56), (&param_57));
        param_58 = _e293;
        let _e294 = colors_1;
        param_59 = _e294;
        let _e296 = r1_1[0u];
        param_60 = _e296;
        let _e297 = ramp_u0028_f1_u003b_f1_u003b_f1_u003b((&param_58), (&param_59), (&param_60));
        color_7 = _e297;
        let _e298 = none_1;
        if _e298 {
            let _e299 = cover_1;
            let _e300 = color_7;
            color_7 = (_e300 * _e299);
        }
        let _e303 = r1_1[3u];
        if (_e303 == 0f) {
            let _e305 = color_7;
            return _e305;
        }
        let _e307 = r1_1[3u];
        let _e308 = (*record_2);
        (*record_2) = (_e308 + _e307);
        let _e310 = (*record_2);
        param_61 = _e310;
        let _e311 = fetch_u0028_f1_u003b((&param_61));
        r0_1 = _e311;
        let _e312 = (*record_2);
        param_62 = (_e312 + 1f);
        let _e314 = fetch_u0028_f1_u003b((&param_62));
        r1_1 = _e314;
    }
    let _e315 = color_7;
    let _e316 = (*record_2);
    param_63 = _e316;
    let _e317 = r0_1;
    param_64 = _e317;
    let _e318 = r1_1;
    param_65 = _e318;
    let _e319 = (*p_2);
    param_66 = _e319;
    let _e320 = (*dpdx_1);
    param_67 = _e320;
    let _e321 = (*dpdy_1);
    param_68 = _e321;
    let _e322 = sampled_u0028_f1_u003b_vf4_u003b_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b((&param_63), (&param_64), (&param_65), (&param_66), (&param_67), (&param_68));
    return (_e315 * _e322);
}

fn lightRecord_u0028_vf4_u003b(color_8: ptr<function, vec4<f32>>) -> f32 {
    var additive: f32;
    var param_69: vec3<f32>;
    var param_70: f32;

    let _e84 = (*color_8)[3u];
    additive = floor((_e84 * 0.5f));
    let _e87 = additive;
    let _e90 = (*color_8)[3u];
    (*color_8)[3u] = (_e90 - (_e87 * 2f));
    let _e93 = (*color_8);
    param_69 = _e93.xyz;
    let _e96 = (*color_8)[3u];
    param_70 = _e96;
    let _e97 = spineLinearPma_u0028_vf3_u003b_f1_u003b((&param_69), (&param_70));
    (*color_8)[0u] = _e97.x;
    (*color_8)[1u] = _e97.y;
    (*color_8)[2u] = _e97.z;
    let _e104 = additive;
    return (1f - (_e104 * 0.003921569f));
}

fn crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b(winding: ptr<function, f32>, crossWeight: ptr<function, f32>, dist2_: ptr<function, f32>, near: ptr<function, vec2<f32>>, dpdx_2: ptr<function, vec2<f32>>, dpdy_2: ptr<function, vec2<f32>>, aaScale: ptr<function, f32>) -> f32 {
    var cover_2: f32;
    var invDist: f32;
    var dist: f32;
    var aa: f32;
    var local_9: f32;

    let _e91 = (*winding);
    cover_2 = abs(_e91);
    let _e93 = cover_2;
    if (_e93 >= 1f) {
        return 1f;
    }
    if false {
        let _e95 = cover_2;
        return _e95;
    }
    let _e96 = (*dist2_);
    invDist = inverseSqrt(max(_e96, 0.000000000000000000000000000001f));
    let _e99 = (*dist2_);
    let _e100 = invDist;
    dist = (_e99 * _e100);
    let _e102 = (*near);
    let _e103 = (*dpdx_2);
    let _e106 = (*near);
    let _e107 = (*dpdy_2);
    let _e111 = invDist;
    let _e113 = (*aaScale);
    aa = max((((abs(dot(_e102, _e103)) + abs(dot(_e106, _e107))) * _e111) * _e113), 0.00000000000000000001f);
    let _e116 = cover_2;
    if (_e116 > 0.5f) {
        let _e118 = dist;
        local_9 = -(_e118);
    } else {
        let _e120 = dist;
        local_9 = _e120;
    }
    let _e121 = local_9;
    let _e122 = aa;
    let _e126 = cover_2;
    let _e127 = (*crossWeight);
    return mix(clamp((0.5f - (_e121 / _e122)), 0f, 1f), _e126, _e127);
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

    let _e90 = (*p1_);
    let _e91 = (*p2_);
    let _e94 = (*p3_);
    a_3 = ((_e90 - (_e91 * 2f)) + _e94);
    let _e96 = (*p1_);
    let _e97 = (*p2_);
    b_1 = (_e96 - _e97);
    let _e100 = a_3[1u];
    let _e103 = b_1[1u];
    let _e106 = b_1[1u];
    let _e108 = a_3[1u];
    if (abs(_e100) < (0.004f * (abs(_e103) + abs((_e106 - _e108))))) {
        let _e115 = (*p1_)[1u];
        let _e118 = (*p3_)[1u];
        if ((_e115 < 0f) == (_e118 < 0f)) {
            return vec2<f32>(-1000000000f, -1000000000f);
        }
        let _e122 = (*p1_)[1u];
        let _e124 = (*p1_)[1u];
        let _e126 = (*p3_)[1u];
        t_5 = vec2((_e122 / (_e124 - _e126)));
    } else {
        let _e131 = b_1[1u];
        let _e133 = b_1[1u];
        let _e136 = a_3[1u];
        let _e138 = (*p1_)[1u];
        discriminant = ((_e131 * _e133) - (_e136 * _e138));
        let _e141 = discriminant;
        if (_e141 <= 0f) {
            let _e144 = b_1[1u];
            let _e146 = a_3[1u];
            t_5 = vec2((_e144 / _e146));
        } else {
            let _e149 = discriminant;
            root_1 = sqrt(_e149);
            let _e152 = b_1[1u];
            let _e154 = b_1[1u];
            if (_e154 < 0f) {
                let _e156 = root_1;
                local_10 = -(_e156);
            } else {
                let _e158 = root_1;
                local_10 = _e158;
            }
            let _e159 = local_10;
            q = (_e152 + _e159);
            let _e162 = b_1[1u];
            if (_e162 < 0f) {
                let _e164 = q;
                let _e166 = a_3[1u];
                let _e169 = (*p1_)[1u];
                let _e170 = q;
                local_11 = vec2<f32>((_e164 / _e166), (_e169 / _e170));
            } else {
                let _e174 = (*p1_)[1u];
                let _e175 = q;
                let _e177 = q;
                let _e179 = a_3[1u];
                local_11 = vec2<f32>((_e174 / _e175), (_e177 / _e179));
            }
            let _e182 = local_11;
            t_5 = _e182;
        }
    }
    let _e184 = a_3[0u];
    let _e185 = t_5;
    let _e188 = b_1[0u];
    let _e192 = t_5;
    let _e195 = (*p1_)[0u];
    return ((((_e185 * _e184) - vec2((_e188 * 2f))) * _e192) + vec2(_e195));
}

fn rootCode_u0028_f1_u003b_f1_u003b_f1_u003b(y1_: ptr<function, f32>, y2_: ptr<function, f32>, y3_: ptr<function, f32>) -> vec2<f32> {
    var code: i32;

    let _e83 = (*y1_);
    let _e86 = (*y2_);
    let _e90 = (*y3_);
    code = (11892i >> bitcast<u32>(((select(0i, 1i, (_e83 < 0f)) | select(0i, 2i, (_e86 < 0f))) | select(0i, 4i, (_e90 < 0f)))));
    let _e96 = code;
    let _e100 = code;
    return vec2<f32>(select(0f, 1f, ((_e96 & 1i) != 0i)), select(0f, 1f, ((_e100 & 256i) != 0i)));
}

fn crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b(a_4: ptr<function, vec2<f32>>, b_2: ptr<function, vec2<f32>>, c_4: ptr<function, vec2<f32>>, invAaX: ptr<function, f32>, winding_1: ptr<function, f32>, crossWeight_1: ptr<function, f32>) {
    var code_1: vec2<f32>;
    var param_71: f32;
    var param_72: f32;
    var param_73: f32;
    var x_1: vec2<f32>;
    var param_74: vec2<f32>;
    var param_75: vec2<f32>;
    var param_76: vec2<f32>;

    let _e94 = (*a_4)[1u];
    param_71 = _e94;
    let _e96 = (*b_2)[1u];
    param_72 = _e96;
    let _e98 = (*c_4)[1u];
    param_73 = _e98;
    let _e99 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_71), (&param_72), (&param_73));
    code_1 = _e99;
    let _e101 = code_1[0u];
    let _e103 = code_1[1u];
    if ((_e101 + _e103) == 0f) {
        return;
    }
    let _e106 = (*a_4);
    param_74 = _e106;
    let _e107 = (*b_2);
    param_75 = _e107;
    let _e108 = (*c_4);
    param_76 = _e108;
    let _e109 = rootsX_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_74), (&param_75), (&param_76));
    let _e110 = (*invAaX);
    x_1 = (_e109 * _e110);
    let _e113 = code_1[0u];
    if (_e113 > 0f) {
        let _e116 = x_1[0u];
        let _e119 = (*winding_1);
        (*winding_1) = (_e119 + clamp((_e116 + 0.5f), 0f, 1f));
        if true {
            let _e121 = (*crossWeight_1);
            let _e123 = x_1[0u];
            (*crossWeight_1) = max(_e121, clamp((1f - (abs(_e123) * 2f)), 0f, 1f));
        }
    }
    let _e130 = code_1[1u];
    if (_e130 > 0f) {
        let _e133 = x_1[1u];
        let _e136 = (*winding_1);
        (*winding_1) = (_e136 - clamp((_e133 + 0.5f), 0f, 1f));
        if true {
            let _e138 = (*crossWeight_1);
            let _e140 = x_1[1u];
            (*crossWeight_1) = max(_e138, clamp((1f - (abs(_e140) * 2f)), 0f, 1f));
        }
    }
    return;
}

fn nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b(b0_: ptr<function, vec2<f32>>, b1_: ptr<function, vec2<f32>>, b2_: ptr<function, vec2<f32>>, dist2_1: ptr<function, f32>, near_1: ptr<function, vec2<f32>>) {
    var leg: vec2<f32>;
    var chord: vec2<f32>;
    var chord2_: f32;
    var a_5: f32;
    var param_77: vec2<f32>;
    var param_78: vec2<f32>;
    var b_3: f32;
    var param_79: vec2<f32>;
    var param_80: vec2<f32>;
    var d_3: f32;
    var param_81: vec2<f32>;
    var param_82: vec2<f32>;
    var s_1: f32;
    var invChord2_: f32;
    var local_12: f32;
    var u: f32;
    var lambda: f32;
    var t_6: f32;
    var gradient_1: vec2<f32>;
    var gradient2_: f32;
    var b0p: vec2<f32>;
    var param_83: vec2<f32>;
    var param_84: vec2<f32>;
    var param_85: vec2<f32>;
    var param_86: vec2<f32>;
    var v: vec2<f32>;
    var d2_1: f32;

    let _e111 = (*b1_);
    let _e112 = (*b0_);
    leg = (_e111 - _e112);
    let _e114 = (*b2_);
    let _e115 = (*b0_);
    chord = (_e114 - _e115);
    let _e117 = chord;
    let _e118 = chord;
    chord2_ = dot(_e117, _e118);
    let _e120 = (*b0_);
    param_77 = _e120;
    let _e121 = (*b2_);
    param_78 = _e121;
    let _e122 = det_u0028_vf2_u003b_vf2_u003b((&param_77), (&param_78));
    a_5 = _e122;
    let _e123 = (*b1_);
    param_79 = _e123;
    let _e124 = (*b0_);
    param_80 = _e124;
    let _e125 = det_u0028_vf2_u003b_vf2_u003b((&param_79), (&param_80));
    b_3 = (2f * _e125);
    let _e127 = (*b2_);
    param_81 = _e127;
    let _e128 = (*b1_);
    param_82 = _e128;
    let _e129 = det_u0028_vf2_u003b_vf2_u003b((&param_81), (&param_82));
    d_3 = (2f * _e129);
    let _e131 = a_5;
    let _e133 = b_3;
    let _e135 = d_3;
    s_1 = (((2f * _e131) + _e133) + _e135);
    let _e137 = s_1;
    let _e138 = s_1;
    let _e140 = chord2_;
    let _e142 = chord2_;
    if ((_e137 * _e138) <= ((0.04f * _e140) * _e142)) {
        let _e145 = chord2_;
        if (_e145 > 0f) {
            let _e147 = chord2_;
            local_12 = (1f / _e147);
        } else {
            local_12 = 0f;
        }
        let _e149 = local_12;
        invChord2_ = _e149;
        let _e150 = (*b0_);
        let _e151 = chord;
        let _e154 = invChord2_;
        u = clamp((-(dot(_e150, _e151)) * _e154), 0f, 1f);
        let _e157 = leg;
        let _e158 = chord;
        let _e160 = invChord2_;
        lambda = (dot(_e157, _e158) * _e160);
        let _e162 = u;
        let _e163 = lambda;
        let _e164 = lambda;
        let _e165 = lambda;
        let _e167 = lambda;
        let _e170 = u;
        t_6 = clamp((_e162 / max((_e163 + sqrt(max(((_e164 * _e165) + ((1f - (2f * _e167)) * _e170)), 0f))), 0.00000000000000000001f)), 0f, 1f);
    } else {
        let _e179 = b_3;
        let _e180 = (*b2_);
        let _e181 = (*b1_);
        let _e184 = d_3;
        let _e185 = leg;
        let _e188 = a_5;
        let _e189 = chord;
        gradient_1 = (((((_e180 - _e181) * _e179) + (_e185 * _e184)) + (_e189 * _e188)) * 2f);
        let _e194 = gradient_1[1u];
        let _e196 = gradient_1[0u];
        gradient_1 = vec2<f32>(_e194, -(_e196));
        let _e199 = gradient_1;
        let _e200 = gradient_1;
        gradient2_ = dot(_e199, _e200);
        let _e202 = gradient2_;
        let _e203 = s_1;
        let _e205 = s_1;
        let _e207 = chord2_;
        if (_e202 < (((0.000001f * _e203) * _e205) * _e207)) {
            let _e210 = (*b0_);
            let _e211 = (*b0_);
            let _e213 = (*b2_);
            let _e214 = (*b2_);
            t_6 = select(1f, 0f, (dot(_e210, _e211) < dot(_e213, _e214)));
        } else {
            let _e218 = (*b0_);
            let _e219 = b_3;
            let _e220 = d_3;
            let _e222 = a_5;
            let _e223 = a_5;
            let _e226 = gradient_1;
            let _e228 = gradient2_;
            b0p = (_e218 + ((_e226 * ((_e219 * _e220) - (_e222 * _e223))) / vec2(_e228)));
            let _e232 = b0p;
            param_83 = _e232;
            let _e233 = chord;
            param_84 = _e233;
            let _e234 = det_u0028_vf2_u003b_vf2_u003b((&param_83), (&param_84));
            let _e235 = leg;
            param_85 = _e235;
            let _e236 = b0p;
            param_86 = _e236;
            let _e237 = det_u0028_vf2_u003b_vf2_u003b((&param_85), (&param_86));
            let _e240 = s_1;
            t_6 = clamp(((_e234 + (2f * _e237)) / _e240), 0f, 1f);
        }
    }
    let _e243 = (*b0_);
    let _e244 = leg;
    let _e246 = chord;
    let _e247 = leg;
    let _e250 = t_6;
    let _e253 = t_6;
    v = (_e243 + (((_e244 * 2f) + ((_e246 - (_e247 * 2f)) * _e250)) * _e253));
    let _e256 = v;
    let _e257 = v;
    d2_1 = dot(_e256, _e257);
    let _e259 = d2_1;
    let _e260 = (*dist2_1);
    if (_e259 < _e260) {
        let _e262 = d2_1;
        (*dist2_1) = _e262;
        let _e263 = v;
        (*near_1) = _e263;
    }
    return;
}

fn blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b(a_6: ptr<function, vec2<f32>>, b_4: ptr<function, vec2<f32>>, c_5: ptr<function, vec2<f32>>, y_1: ptr<function, f32>, interval: ptr<function, f32>, invRadius: ptr<function, f32>, winding_2: ptr<function, f32>) {
    var code_2: vec2<f32>;
    var param_87: f32;
    var param_88: f32;
    var param_89: f32;
    var u_1: f32;
    var weight: f32;
    var x_2: vec2<f32>;
    var param_90: vec2<f32>;
    var param_91: vec2<f32>;
    var param_92: vec2<f32>;

    let _e97 = (*a_6)[1u];
    let _e98 = (*y_1);
    let _e101 = (*b_4)[1u];
    let _e102 = (*y_1);
    let _e105 = (*c_5)[1u];
    let _e106 = (*y_1);
    param_87 = (_e97 - _e98);
    param_88 = (_e101 - _e102);
    param_89 = (_e105 - _e106);
    let _e108 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_87), (&param_88), (&param_89));
    code_2 = _e108;
    let _e110 = code_2[0u];
    let _e112 = code_2[1u];
    if ((_e110 + _e112) == 0f) {
        return;
    }
    let _e115 = (*y_1);
    let _e116 = (*invRadius);
    u_1 = (_e115 * _e116);
    let _e118 = u_1;
    let _e119 = u_1;
    let _e122 = (*interval);
    let _e124 = (*invRadius);
    weight = ((1f - (_e118 * _e119)) * ((0.375f * _e122) * _e124));
    let _e128 = (*a_6)[0u];
    let _e130 = (*a_6)[1u];
    let _e131 = (*y_1);
    let _e135 = (*b_4)[0u];
    let _e137 = (*b_4)[1u];
    let _e138 = (*y_1);
    let _e142 = (*c_5)[0u];
    let _e144 = (*c_5)[1u];
    let _e145 = (*y_1);
    param_90 = vec2<f32>(_e128, (_e130 - _e131));
    param_91 = vec2<f32>(_e135, (_e137 - _e138));
    param_92 = vec2<f32>(_e142, (_e144 - _e145));
    let _e148 = rootsX_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_90), (&param_91), (&param_92));
    let _e149 = (*invRadius);
    x_2 = (_e148 * _e149);
    let _e152 = code_2[0u];
    if (_e152 > 0f) {
        let _e154 = weight;
        let _e156 = x_2[0u];
        let _e159 = (*winding_2);
        (*winding_2) = (_e159 + (_e154 * smoothstep(-1f, 1f, _e156)));
    }
    let _e162 = code_2[1u];
    if (_e162 > 0f) {
        let _e164 = weight;
        let _e166 = x_2[1u];
        let _e169 = (*winding_2);
        (*winding_2) = (_e169 - (_e164 * smoothstep(-1f, 1f, _e166)));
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
    var param_93: vec2<f32>;
    var param_94: vec2<f32>;
    var param_95: vec2<f32>;
    var param_96: f32;
    var param_97: f32;
    var param_98: f32;
    var param_99: f32;
    var param_100: vec2<f32>;
    var param_101: vec2<f32>;
    var param_102: vec2<f32>;
    var param_103: f32;
    var param_104: f32;
    var param_105: f32;
    var param_106: f32;
    var tipLo: f32;
    var tip: f32;
    var param_107: vec2<f32>;
    var param_108: vec2<f32>;
    var param_109: vec2<f32>;
    var param_110: f32;
    var param_111: f32;
    var param_112: f32;
    var param_113: f32;
    var param_114: vec2<f32>;
    var param_115: vec2<f32>;
    var param_116: vec2<f32>;
    var param_117: f32;
    var param_118: f32;
    var param_119: f32;
    var param_120: f32;
    var phi_1161_: bool;

    let _e130 = (*a_7)[1u];
    let _e132 = (*c_6)[1u];
    yMin = min(_e130, _e132);
    let _e135 = (*a_7)[1u];
    let _e137 = (*c_6)[1u];
    yMax = max(_e135, _e137);
    let _e140 = (*a_7)[1u];
    let _e142 = (*b_5)[1u];
    let _e146 = (*c_6)[1u];
    curve = ((_e140 - (2f * _e142)) + _e146);
    let _e148 = curve;
    if (_e148 != 0f) {
        let _e151 = (*a_7)[1u];
        let _e153 = (*b_5)[1u];
        let _e155 = curve;
        local_13 = ((_e151 - _e153) / _e155);
    } else {
        local_13 = 0f;
    }
    let _e157 = local_13;
    tExtremum = _e157;
    let _e158 = tExtremum;
    let _e160 = tExtremum;
    if ((_e158 > 0f) && (_e160 < 1f)) {
        let _e163 = curve;
        let _e164 = tExtremum;
        let _e167 = (*b_5)[1u];
        let _e169 = (*a_7)[1u];
        let _e173 = tExtremum;
        let _e176 = (*a_7)[1u];
        local_14 = ((((_e163 * _e164) + (2f * (_e167 - _e169))) * _e173) + _e176);
    } else {
        let _e178 = yMax;
        local_14 = _e178;
    }
    let _e179 = local_14;
    yExtremum = _e179;
    let _e180 = yMax;
    let _e181 = yMin;
    ySpan = (_e180 - _e181);
    spans = 2f;
    if true {
        let _e183 = (*xSpan);
        let _e184 = ySpan;
        let _e185 = (*radius);
        let _e189 = ySpan;
        let _e193 = (*invRadius_1);
        spans = clamp(ceil(((((_e183 * min(_e184, (2f * _e185))) / max(_e189, 0.00000000000000000001f)) * 0.5f) * _e193)), 2f, 3f);
    }
    let _e197 = yMin;
    let _e198 = (*radius);
    spanLo = max(_e197, -(_e198));
    let _e201 = yMax;
    let _e202 = (*radius);
    let _e204 = spanLo;
    let _e206 = spans;
    interval_1 = ((min(_e201, _e202) - _e204) / _e206);
    let _e208 = interval_1;
    if (_e208 > 0f) {
        i_1 = 0i;
        loop {
            let _e210 = i_1;
            if (_e210 < 3i) {
                phi_1161_ = true;
                if true {
                    let _e212 = i_1;
                    let _e214 = spans;
                    phi_1161_ = (f32(_e212) >= _e214);
                }
                let _e217 = phi_1161_;
                if _e217 {
                    break;
                }
                let _e218 = spanLo;
                let _e219 = interval_1;
                let _e220 = i_1;
                y_2 = (_e218 + (_e219 * f32(_e220)));
                let _e224 = y_2;
                let _e225 = interval_1;
                let _e228 = (*a_7);
                param_93 = _e228;
                let _e229 = (*b_5);
                param_94 = _e229;
                let _e230 = (*c_6);
                param_95 = _e230;
                param_96 = (_e224 + (_e225 * 0.21132486f));
                let _e231 = interval_1;
                param_97 = _e231;
                let _e232 = (*invRadius_1);
                param_98 = _e232;
                let _e233 = (*winding_3);
                param_99 = _e233;
                blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_93), (&param_94), (&param_95), (&param_96), (&param_97), (&param_98), (&param_99));
                let _e234 = param_99;
                (*winding_3) = _e234;
                let _e235 = y_2;
                let _e236 = interval_1;
                let _e239 = (*a_7);
                param_100 = _e239;
                let _e240 = (*b_5);
                param_101 = _e240;
                let _e241 = (*c_6);
                param_102 = _e241;
                param_103 = (_e235 + (_e236 * 0.7886751f));
                let _e242 = interval_1;
                param_104 = _e242;
                let _e243 = (*invRadius_1);
                param_105 = _e243;
                let _e244 = (*winding_3);
                param_106 = _e244;
                blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_100), (&param_101), (&param_102), (&param_103), (&param_104), (&param_105), (&param_106));
                let _e245 = param_106;
                (*winding_3) = _e245;
                continue;
            } else {
                break;
            }
            continuing {
                let _e246 = i_1;
                i_1 = (_e246 + 1i);
            }
        }
    }
    let _e248 = yExtremum;
    let _e249 = yMax;
    let _e251 = (*radius);
    tipLo = max(min(_e248, _e249), -(_e251));
    let _e254 = yExtremum;
    let _e255 = yMin;
    let _e257 = (*radius);
    let _e259 = tipLo;
    tip = (min(max(_e254, _e255), _e257) - _e259);
    let _e261 = tip;
    if (_e261 > 0f) {
        let _e263 = tipLo;
        let _e264 = tip;
        let _e267 = (*a_7);
        param_107 = _e267;
        let _e268 = (*b_5);
        param_108 = _e268;
        let _e269 = (*c_6);
        param_109 = _e269;
        param_110 = (_e263 + (_e264 * 0.21132486f));
        let _e270 = tip;
        param_111 = _e270;
        let _e271 = (*invRadius_1);
        param_112 = _e271;
        let _e272 = (*winding_3);
        param_113 = _e272;
        blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_107), (&param_108), (&param_109), (&param_110), (&param_111), (&param_112), (&param_113));
        let _e273 = param_113;
        (*winding_3) = _e273;
        let _e274 = tipLo;
        let _e275 = tip;
        let _e278 = (*a_7);
        param_114 = _e278;
        let _e279 = (*b_5);
        param_115 = _e279;
        let _e280 = (*c_6);
        param_116 = _e280;
        param_117 = (_e274 + (_e275 * 0.7886751f));
        let _e281 = tip;
        param_118 = _e281;
        let _e282 = (*invRadius_1);
        param_119 = _e282;
        let _e283 = (*winding_3);
        param_120 = _e283;
        blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_114), (&param_115), (&param_116), (&param_117), (&param_118), (&param_119), (&param_120));
        let _e284 = param_120;
        (*winding_3) = _e284;
    }
    return;
}

fn wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b(y1_1: ptr<function, f32>, y2_1: ptr<function, f32>, y3_1: ptr<function, f32>) -> f32 {
    var code_3: vec2<f32>;
    var param_121: f32;
    var param_122: f32;
    var param_123: f32;

    let _e86 = (*y1_1);
    param_121 = _e86;
    let _e87 = (*y2_1);
    param_122 = _e87;
    let _e88 = (*y3_1);
    param_123 = _e88;
    let _e89 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_121), (&param_122), (&param_123));
    code_3 = _e89;
    let _e91 = code_3[0u];
    let _e93 = code_3[1u];
    return (_e91 - _e93);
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
    var param_124: f32;
    var lane: i32;
    var segment: f32;
    var ys: vec4<f32>;
    var param_125: f32;
    var ay_1: f32;
    var by: f32;
    var cy: f32;
    var xLo: f32;
    var param_126: f32;
    var param_127: f32;
    var param_128: f32;
    var param_129: f32;
    var param_130: f32;
    var param_131: f32;
    var xs: vec4<f32>;
    var param_132: f32;
    var xHi: f32;
    var a_8: vec2<f32>;
    var b_6: vec2<f32>;
    var c_7: vec2<f32>;
    var param_133: vec2<f32>;
    var param_134: vec2<f32>;
    var param_135: vec2<f32>;
    var param_136: f32;
    var param_137: f32;
    var param_138: f32;
    var param_139: f32;
    var dx_1: f32;
    var param_140: vec2<f32>;
    var param_141: vec2<f32>;
    var param_142: vec2<f32>;
    var param_143: f32;
    var param_144: vec2<f32>;
    var param_145: vec2<f32>;
    var param_146: vec2<f32>;
    var param_147: vec2<f32>;
    var param_148: f32;
    var param_149: f32;
    var param_150: f32;
    var sa: vec2<f32>;
    var sb: vec2<f32>;
    var sc: vec2<f32>;
    var shapeLo: f32;
    var shapeHi: f32;
    var param_151: f32;
    var param_152: f32;
    var param_153: f32;
    var shapeDx: f32;
    var param_154: vec2<f32>;
    var param_155: vec2<f32>;
    var param_156: vec2<f32>;
    var param_157: f32;
    var param_158: vec2<f32>;
    var param_159: vec2<f32>;
    var param_160: vec2<f32>;
    var param_161: vec2<f32>;
    var param_162: f32;
    var param_163: f32;
    var param_164: f32;
    var fillAlpha: f32;
    var local_16: f32;
    var param_165: f32;
    var param_166: f32;
    var param_167: f32;
    var param_168: vec2<f32>;
    var param_169: vec2<f32>;
    var param_170: vec2<f32>;
    var param_171: f32;
    var alpha_2: f32;
    var local_17: f32;
    var shapeAlpha: f32;
    var param_172: f32;
    var param_173: f32;
    var param_174: f32;
    var param_175: vec2<f32>;
    var param_176: vec2<f32>;
    var param_177: vec2<f32>;
    var param_178: f32;
    var crispInner: f32;
    var shadow: f32;
    var local_18: f32;
    var phi_1344_: bool;
    var phi_1345_: bool;
    var phi_1588_: bool;

    let _e194 = (*dpdx_3);
    let _e196 = (*dpdy_3);
    footprint = (abs(_e194) + abs(_e196));
    let _e200 = footprint[0u];
    let _e202 = footprint[1u];
    footprintMax = max(_e200, _e202);
    let _e204 = footprintMax;
    let _e205 = (*aaScale_1);
    aa_1 = max((_e204 * _e205), 0.00000000000000000001f);
    let _e209 = footprint[0u];
    let _e210 = (*aaScale_1);
    invAaX_1 = (1f / max((_e209 * _e210), 0.00000000000000000001f));
    radius_1 = 0f;
    invRadius_2 = 0f;
    innerFade = 1f;
    inner = false;
    innerBlend = false;
    blur = false;
    let _e215 = (*feather)[0u];
    if (_e215 >= 0f) {
        let _e218 = (*feather)[0u];
        let _e219 = aa_1;
        radius_1 = max(_e218, (_e219 * 0.5f));
        let _e222 = radius_1;
        invRadius_2 = (1f / _e222);
        let _e225 = (*feather)[3u];
        inner = (_e225 > 0.5f);
        let _e227 = inner;
        if _e227 {
            let _e229 = (*feather)[0u];
            blur = (_e229 > 0f);
            let _e231 = blur;
            if _e231 {
                let _e233 = (*feather)[0u];
                let _e234 = footprintMax;
                innerFade = min((_e233 / max(_e234, 0.00000000000000000001f)), 1f);
                let _e238 = innerFade;
                let _e239 = (_e238 < 1f);
                phi_1345_ = _e239;
                if _e239 {
                    let _e241 = (*feather)[1u];
                    let _e242 = (_e241 != 0f);
                    phi_1344_ = _e242;
                    if !(_e242) {
                        let _e245 = (*feather)[2u];
                        phi_1344_ = (_e245 != 0f);
                    }
                    let _e248 = phi_1344_;
                    phi_1345_ = _e248;
                }
                let _e250 = phi_1345_;
                innerBlend = _e250;
            }
        } else {
            let _e252 = (*feather)[0u];
            let _e254 = footprint[0u];
            let _e256 = footprint[1u];
            blur = (_e252 > (min(_e254, _e256) * 0.5f));
        }
    }
    let _e260 = blur;
    let _e262 = innerBlend;
    crisp = (!(_e260) || _e262);
    let _e264 = aa_1;
    let _e265 = radius_1;
    let _e267 = inner;
    if _e267 {
        let _e269 = (*shapeShift)[0u];
        local_15 = abs(_e269);
    } else {
        local_15 = 0f;
    }
    let _e271 = local_15;
    window = ((_e264 + _e265) + _e271);
    dist2_2 = 100000000000000000000f;
    winding_4 = 0f;
    crossWeight_2 = 0f;
    blurWinding = 0f;
    shapeDist2_ = 100000000000000000000f;
    shapeWinding = 0f;
    shapeCrossWeight = 0f;
    near_2 = vec2<f32>(0f, 0f);
    shapeNear = vec2<f32>(0f, 0f);
    let _e274 = (*slab)[1u];
    count = i32(_e274);
    let _e277 = (*slab)[0u];
    indexTexel = _e277;
    i_2 = 0i;
    loop {
        let _e278 = i_2;
        if (_e278 < 256i) {
            let _e280 = i_2;
            let _e281 = count;
            if (_e280 >= _e281) {
                break;
            }
            let _e283 = indexTexel;
            param_124 = _e283;
            let _e284 = fetch_u0028_f1_u003b((&param_124));
            indices = _e284;
            let _e285 = indexTexel;
            indexTexel = (_e285 + 1f);
            lane = 0i;
            loop {
                let _e287 = lane;
                if (_e287 < 4i) {
                    let _e289 = i_2;
                    let _e290 = lane;
                    let _e292 = count;
                    if ((_e289 + _e290) >= _e292) {
                        break;
                    }
                    let _e295 = (*slab)[0u];
                    let _e297 = indices[0u];
                    segment = (_e295 - _e297);
                    let _e299 = indices;
                    indices = _e299.yzwx;
                    let _e301 = segment;
                    param_125 = _e301;
                    let _e302 = fetch_u0028_f1_u003b((&param_125));
                    ys = _e302;
                    let _e304 = ys[0u];
                    let _e306 = (*p_3)[1u];
                    ay_1 = (_e304 - _e306);
                    let _e309 = ys[1u];
                    let _e311 = (*p_3)[1u];
                    by = (_e309 - _e311);
                    let _e314 = ys[2u];
                    let _e316 = (*p_3)[1u];
                    cy = (_e314 - _e316);
                    let _e319 = ys[3u];
                    let _e321 = (*p_3)[0u];
                    xLo = (_e319 - _e321);
                    let _e323 = xLo;
                    let _e324 = window;
                    if (_e323 > _e324) {
                        let _e326 = blur;
                        if _e326 {
                            let _e327 = ay_1;
                            let _e328 = invRadius_2;
                            let _e331 = cy;
                            let _e332 = invRadius_2;
                            let _e336 = blurWinding;
                            blurWinding = (_e336 + (smoothstep(-1f, 1f, (_e327 * _e328)) - smoothstep(-1f, 1f, (_e331 * _e332))));
                        }
                        let _e338 = crisp;
                        if _e338 {
                            let _e339 = ay_1;
                            param_126 = _e339;
                            let _e340 = by;
                            param_127 = _e340;
                            let _e341 = cy;
                            param_128 = _e341;
                            let _e342 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_126), (&param_127), (&param_128));
                            let _e343 = winding_4;
                            winding_4 = (_e343 + _e342);
                        }
                        let _e345 = inner;
                        if _e345 {
                            let _e346 = ay_1;
                            let _e348 = (*shapeShift)[1u];
                            let _e350 = by;
                            let _e352 = (*shapeShift)[1u];
                            let _e354 = cy;
                            let _e356 = (*shapeShift)[1u];
                            param_129 = (_e346 + _e348);
                            param_130 = (_e350 + _e352);
                            param_131 = (_e354 + _e356);
                            let _e358 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_129), (&param_130), (&param_131));
                            let _e359 = shapeWinding;
                            shapeWinding = (_e359 + _e358);
                        }
                        continue;
                    }
                    let _e361 = segment;
                    param_132 = (_e361 + 1f);
                    let _e363 = fetch_u0028_f1_u003b((&param_132));
                    xs = _e363;
                    let _e365 = xs[3u];
                    let _e367 = (*p_3)[0u];
                    xHi = (_e365 - _e367);
                    let _e369 = xHi;
                    let _e370 = window;
                    if (_e369 < -(_e370)) {
                        continue;
                    }
                    let _e374 = xs[0u];
                    let _e376 = (*p_3)[0u];
                    let _e378 = ay_1;
                    a_8 = vec2<f32>((_e374 - _e376), _e378);
                    let _e381 = xs[1u];
                    let _e383 = (*p_3)[0u];
                    let _e385 = by;
                    b_6 = vec2<f32>((_e381 - _e383), _e385);
                    let _e388 = xs[2u];
                    let _e390 = (*p_3)[0u];
                    let _e392 = cy;
                    c_7 = vec2<f32>((_e388 - _e390), _e392);
                    let _e394 = blur;
                    if _e394 {
                        let _e395 = xHi;
                        let _e396 = xLo;
                        let _e398 = a_8;
                        param_133 = _e398;
                        let _e399 = b_6;
                        param_134 = _e399;
                        let _e400 = c_7;
                        param_135 = _e400;
                        param_136 = (_e395 - _e396);
                        let _e401 = radius_1;
                        param_137 = _e401;
                        let _e402 = invRadius_2;
                        param_138 = _e402;
                        let _e403 = blurWinding;
                        param_139 = _e403;
                        blurSegment_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_133), (&param_134), (&param_135), (&param_136), (&param_137), (&param_138), (&param_139));
                        let _e404 = param_139;
                        blurWinding = _e404;
                    }
                    let _e405 = crisp;
                    phi_1588_ = _e405;
                    if _e405 {
                        let _e406 = xHi;
                        let _e407 = aa_1;
                        phi_1588_ = (_e406 >= -(_e407));
                    }
                    let _e411 = phi_1588_;
                    if _e411 {
                        if true {
                            let _e412 = xLo;
                            let _e413 = xHi;
                            dx_1 = max(max(_e412, -(_e413)), 0f);
                            let _e417 = dx_1;
                            let _e418 = dx_1;
                            let _e420 = dist2_2;
                            if ((_e417 * _e418) < _e420) {
                                let _e422 = a_8;
                                param_140 = _e422;
                                let _e423 = b_6;
                                param_141 = _e423;
                                let _e424 = c_7;
                                param_142 = _e424;
                                let _e425 = dist2_2;
                                param_143 = _e425;
                                let _e426 = near_2;
                                param_144 = _e426;
                                nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b((&param_140), (&param_141), (&param_142), (&param_143), (&param_144));
                                let _e427 = param_143;
                                dist2_2 = _e427;
                                let _e428 = param_144;
                                near_2 = _e428;
                            }
                        }
                        let _e429 = a_8;
                        param_145 = _e429;
                        let _e430 = b_6;
                        param_146 = _e430;
                        let _e431 = c_7;
                        param_147 = _e431;
                        let _e432 = invAaX_1;
                        param_148 = _e432;
                        let _e433 = winding_4;
                        param_149 = _e433;
                        let _e434 = crossWeight_2;
                        param_150 = _e434;
                        crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b((&param_145), (&param_146), (&param_147), (&param_148), (&param_149), (&param_150));
                        let _e435 = param_149;
                        winding_4 = _e435;
                        let _e436 = param_150;
                        crossWeight_2 = _e436;
                    }
                    let _e437 = inner;
                    if _e437 {
                        let _e438 = a_8;
                        let _e439 = (*shapeShift);
                        sa = (_e438 + _e439);
                        let _e441 = b_6;
                        let _e442 = (*shapeShift);
                        sb = (_e441 + _e442);
                        let _e444 = c_7;
                        let _e445 = (*shapeShift);
                        sc = (_e444 + _e445);
                        let _e447 = xLo;
                        let _e449 = (*shapeShift)[0u];
                        shapeLo = (_e447 + _e449);
                        let _e451 = xHi;
                        let _e453 = (*shapeShift)[0u];
                        shapeHi = (_e451 + _e453);
                        let _e455 = shapeLo;
                        let _e456 = aa_1;
                        if (_e455 > _e456) {
                            let _e459 = sa[1u];
                            param_151 = _e459;
                            let _e461 = sb[1u];
                            param_152 = _e461;
                            let _e463 = sc[1u];
                            param_153 = _e463;
                            let _e464 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_151), (&param_152), (&param_153));
                            let _e465 = shapeWinding;
                            shapeWinding = (_e465 + _e464);
                        } else {
                            let _e467 = shapeHi;
                            let _e468 = aa_1;
                            if (_e467 >= -(_e468)) {
                                if true {
                                    let _e471 = shapeLo;
                                    let _e472 = shapeHi;
                                    shapeDx = max(max(_e471, -(_e472)), 0f);
                                    let _e476 = shapeDx;
                                    let _e477 = shapeDx;
                                    let _e479 = shapeDist2_;
                                    if ((_e476 * _e477) < _e479) {
                                        let _e481 = sa;
                                        param_154 = _e481;
                                        let _e482 = sb;
                                        param_155 = _e482;
                                        let _e483 = sc;
                                        param_156 = _e483;
                                        let _e484 = shapeDist2_;
                                        param_157 = _e484;
                                        let _e485 = shapeNear;
                                        param_158 = _e485;
                                        nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b((&param_154), (&param_155), (&param_156), (&param_157), (&param_158));
                                        let _e486 = param_157;
                                        shapeDist2_ = _e486;
                                        let _e487 = param_158;
                                        shapeNear = _e487;
                                    }
                                }
                                let _e488 = sa;
                                param_159 = _e488;
                                let _e489 = sb;
                                param_160 = _e489;
                                let _e490 = sc;
                                param_161 = _e490;
                                let _e491 = invAaX_1;
                                param_162 = _e491;
                                let _e492 = shapeWinding;
                                param_163 = _e492;
                                let _e493 = shapeCrossWeight;
                                param_164 = _e493;
                                crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b((&param_159), (&param_160), (&param_161), (&param_162), (&param_163), (&param_164));
                                let _e494 = param_163;
                                shapeWinding = _e494;
                                let _e495 = param_164;
                                shapeCrossWeight = _e495;
                            }
                        }
                    }
                    continue;
                } else {
                    break;
                }
                continuing {
                    let _e496 = lane;
                    lane = (_e496 + 1i);
                }
            }
            continue;
        } else {
            break;
        }
        continuing {
            let _e498 = i_2;
            i_2 = (_e498 + 4i);
        }
    }
    let _e500 = crisp;
    if _e500 {
        let _e501 = winding_4;
        param_165 = _e501;
        let _e502 = crossWeight_2;
        param_166 = _e502;
        let _e503 = dist2_2;
        param_167 = _e503;
        let _e504 = near_2;
        param_168 = _e504;
        let _e505 = (*dpdx_3);
        param_169 = _e505;
        let _e506 = (*dpdy_3);
        param_170 = _e506;
        let _e507 = (*aaScale_1);
        param_171 = _e507;
        let _e508 = crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b((&param_165), (&param_166), (&param_167), (&param_168), (&param_169), (&param_170), (&param_171));
        local_16 = _e508;
    } else {
        local_16 = 0f;
    }
    let _e509 = local_16;
    fillAlpha = _e509;
    let _e510 = blur;
    if _e510 {
        let _e511 = blurWinding;
        local_17 = min(abs(_e511), 1f);
    } else {
        let _e514 = fillAlpha;
        local_17 = _e514;
    }
    let _e515 = local_17;
    alpha_2 = _e515;
    let _e516 = inner;
    if !(_e516) {
        let _e518 = alpha_2;
        return _e518;
    }
    let _e519 = shapeWinding;
    param_172 = _e519;
    let _e520 = shapeCrossWeight;
    param_173 = _e520;
    let _e521 = shapeDist2_;
    param_174 = _e521;
    let _e522 = shapeNear;
    param_175 = _e522;
    let _e523 = (*dpdx_3);
    param_176 = _e523;
    let _e524 = (*dpdy_3);
    param_177 = _e524;
    let _e525 = (*aaScale_1);
    param_178 = _e525;
    let _e526 = crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b((&param_172), (&param_173), (&param_174), (&param_175), (&param_176), (&param_177), (&param_178));
    shapeAlpha = _e526;
    let _e527 = shapeAlpha;
    let _e528 = fillAlpha;
    crispInner = max((_e527 - _e528), 0f);
    let _e531 = blur;
    if !(_e531) {
        let _e533 = crispInner;
        return _e533;
    }
    let _e534 = alpha_2;
    let _e536 = shapeAlpha;
    shadow = ((1f - _e534) * _e536);
    let _e538 = innerBlend;
    if _e538 {
        let _e539 = crispInner;
        let _e540 = shadow;
        let _e541 = innerFade;
        local_18 = mix(_e539, _e540, _e541);
    } else {
        let _e543 = shadow;
        let _e544 = innerFade;
        local_18 = (_e543 * _e544);
    }
    let _e546 = local_18;
    return _e546;
}

fn shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b(slab_1: ptr<function, vec4<f32>>, dpdx_4: ptr<function, vec2<f32>>, dpdy_4: ptr<function, vec2<f32>>, covered: ptr<function, bool>, gradient_2: ptr<function, bool>, polygonRecord: ptr<function, f32>) -> vec4<f32> {
    var paintRecord: f32;
    var featherRecord: f32;
    var aaScale_2: f32;
    var dark: bool;
    var appearance: vec4<f32>;
    var param_179: f32;
    var polygonBits: f32;
    var feather_1: vec4<f32>;
    var local_19: vec4<f32>;
    var param_180: f32;
    var p_4: vec2<f32>;
    var alpha_3: f32;
    var param_181: vec4<f32>;
    var param_182: vec2<f32>;
    var param_183: vec2<f32>;
    var param_184: vec2<f32>;
    var param_185: vec2<f32>;
    var param_186: f32;
    var param_187: vec4<f32>;
    var color_9: vec4<f32>;
    var param_188: f32;
    var keep: f32;
    var param_189: vec4<f32>;
    var paintColor: vec4<f32>;
    var local_20: vec4<f32>;
    var param_190: f32;
    var param_191: vec2<f32>;
    var param_192: vec2<f32>;
    var param_193: vec2<f32>;
    var param_194: bool;
    var darkColor: vec4<f32>;
    var param_195: f32;
    var style: vec4<f32>;
    var param_196: f32;
    var param_197: vec3<f32>;
    var param_198: f32;
    var param_199: vec3<f32>;
    var param_200: f32;
    var param_201: vec2<f32>;

    paintRecord = -1f;
    featherRecord = -1f;
    aaScale_2 = 1f;
    dark = false;
    (*gradient_2) = false;
    (*polygonRecord) = -1f;
    let _e125 = (*slab_1)[3u];
    if (_e125 >= 0f) {
        let _e128 = (*slab_1)[3u];
        if (_e128 <= 1f) {
            let _e131 = (*slab_1)[3u];
            aaScale_2 = _e131;
        } else {
            let _e133 = (*slab_1)[3u];
            paintRecord = (_e133 - 2f);
        }
    } else {
        let _e136 = (*slab_1)[3u];
        if (_e136 <= -2f) {
            let _e139 = (*slab_1)[3u];
            featherRecord = (-(_e139) - 2f);
        } else {
            let _e143 = (*slab_1)[2u];
            param_179 = (_e143 + 1f);
            let _e145 = fetch_u0028_f1_u003b((&param_179));
            appearance = _e145;
            let _e147 = appearance[0u];
            paintRecord = _e147;
            let _e149 = appearance[1u];
            featherRecord = _e149;
            let _e151 = appearance[2u];
            aaScale_2 = _e151;
            let _e153 = appearance[3u];
            polygonBits = floor((_e153 * 0.5f));
            let _e157 = appearance[3u];
            let _e158 = polygonBits;
            dark = ((_e157 - (_e158 * 2f)) > 0.5f);
            let _e162 = polygonBits;
            (*polygonRecord) = (_e162 - 1f);
        }
    }
    let _e164 = featherRecord;
    if (_e164 >= 0f) {
        let _e166 = featherRecord;
        param_180 = _e166;
        let _e167 = fetch_u0028_f1_u003b((&param_180));
        local_19 = _e167;
    } else {
        local_19 = vec4<f32>(-1f, 0f, 0f, 0f);
    }
    let _e168 = local_19;
    feather_1 = _e168;
    let _e169 = v_local_1;
    let _e170 = feather_1;
    p_4 = (_e169 - _e170.yz);
    let _e173 = p_4;
    let _e174 = v_local_1;
    let _e176 = (*slab_1);
    param_181 = _e176;
    let _e177 = p_4;
    param_182 = _e177;
    param_183 = (_e173 - _e174);
    let _e178 = (*dpdx_4);
    param_184 = _e178;
    let _e179 = (*dpdy_4);
    param_185 = _e179;
    let _e180 = aaScale_2;
    param_186 = _e180;
    let _e181 = feather_1;
    param_187 = _e181;
    let _e182 = coverage_u0028_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf4_u003b((&param_181), (&param_182), (&param_183), (&param_184), (&param_185), (&param_186), (&param_187));
    alpha_3 = _e182;
    let _e183 = alpha_3;
    (*covered) = (_e183 > 0f);
    let _e185 = (*covered);
    if !(_e185) {
        return vec4<f32>(0f, 0f, 0f, 0f);
    }
    let _e188 = (*slab_1)[2u];
    param_188 = _e188;
    let _e189 = fetch_u0028_f1_u003b((&param_188));
    color_9 = _e189;
    let _e190 = color_9;
    param_189 = _e190;
    let _e191 = lightRecord_u0028_vf4_u003b((&param_189));
    let _e192 = param_189;
    color_9 = _e192;
    keep = _e191;
    let _e193 = paintRecord;
    if (_e193 >= 0f) {
        let _e195 = paintRecord;
        param_190 = _e195;
        let _e196 = p_4;
        param_191 = _e196;
        let _e197 = (*dpdx_4);
        param_192 = _e197;
        let _e198 = (*dpdy_4);
        param_193 = _e198;
        let _e199 = (*gradient_2);
        param_194 = _e199;
        let _e200 = paint_u0028_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_b1_u003b((&param_190), (&param_191), (&param_192), (&param_193), (&param_194));
        let _e201 = param_194;
        (*gradient_2) = _e201;
        local_20 = _e200;
    } else {
        local_20 = vec4<f32>(1f, 1f, 1f, 1f);
    }
    let _e202 = local_20;
    paintColor = _e202;
    let _e203 = dark;
    if _e203 {
        let _e205 = (*slab_1)[2u];
        param_195 = (_e205 + 2f);
        let _e207 = fetch_u0028_f1_u003b((&param_195));
        darkColor = _e207;
        let _e209 = (*slab_1)[2u];
        param_196 = (_e209 + 3f);
        let _e211 = fetch_u0028_f1_u003b((&param_196));
        style = _e211;
        let _e212 = darkColor;
        param_197 = _e212.xyz;
        let _e215 = color_9[3u];
        param_198 = _e215;
        let _e216 = spineLinearPma_u0028_vf3_u003b_f1_u003b((&param_197), (&param_198));
        darkColor[0u] = _e216.x;
        darkColor[1u] = _e216.y;
        darkColor[2u] = _e216.z;
        let _e223 = style;
        param_199 = _e223.xyz;
        let _e226 = style[3u];
        param_200 = _e226;
        let _e227 = spineLinearPma_u0028_vf3_u003b_f1_u003b((&param_199), (&param_200));
        style[0u] = _e227.x;
        style[1u] = _e227.y;
        style[2u] = _e227.z;
        let _e234 = style;
        let _e235 = paintColor;
        paintColor = (_e235 * _e234);
        let _e237 = darkColor;
        let _e240 = paintColor[3u];
        let _e241 = paintColor;
        let _e246 = color_9;
        let _e248 = paintColor;
        let _e251 = ((_e237.xyz * (vec3(_e240) - _e241.xyz)) + (_e246.xyz * _e248.xyz));
        let _e253 = paintColor[3u];
        let _e255 = color_9[3u];
        color_9 = vec4<f32>(_e251.x, _e251.y, _e251.z, (_e253 * _e255));
    } else {
        let _e261 = paintColor;
        let _e262 = color_9;
        color_9 = (_e262 * _e261);
    }
    let _e264 = keep;
    let _e266 = color_9[3u];
    color_9[3u] = (_e266 * _e264);
    let _e269 = alpha_3;
    if (false && (_e269 < 1f)) {
        let _e272 = alpha_3;
        let _e273 = gl_FragCoord_1;
        param_201 = _e273.xy;
        let _e275 = dither_u0028_vf2_u003b((&param_201));
        alpha_3 = clamp((_e272 + (_e275 * 0.003921569f)), 0f, 1f);
    }
    let _e279 = color_9;
    let _e280 = alpha_3;
    return (_e279 * _e280);
}

fn featherColor_u0028_vf4_u003b(slab_2: ptr<function, vec4<f32>>) -> vec4<f32> {
    var mapping_1: vec4<f32>;
    var param_202: f32;
    var color_10: vec4<f32>;
    var param_203: f32;
    var keep_1: f32;
    var param_204: vec4<f32>;
    var param_205: vec2<f32>;
    var param_206: f32;

    let _e89 = (*slab_2)[0u];
    param_202 = _e89;
    let _e90 = fetch_u0028_f1_u003b((&param_202));
    mapping_1 = _e90;
    let _e92 = (*slab_2)[0u];
    param_203 = (_e92 + 2f);
    let _e94 = fetch_u0028_f1_u003b((&param_203));
    color_10 = _e94;
    let _e95 = color_10;
    param_204 = _e95;
    let _e96 = lightRecord_u0028_vf4_u003b((&param_204));
    let _e97 = param_204;
    color_10 = _e97;
    keep_1 = _e96;
    let _e98 = keep_1;
    let _e100 = color_10[3u];
    color_10[3u] = (_e100 * _e98);
    let _e103 = color_10;
    let _e104 = window_u0028_();
    let _e105 = mapping_1;
    let _e108 = mapping_1;
    param_205 = ((_e104 * _e105.xy) + _e108.zw);
    let _e111 = sample0_u0028_s21_u003b_vf2_u003b(u_feather_image, u_feather_sampler, (&param_205));
    let _e114 = (*slab_2)[2u];
    param_206 = _e114;
    let _e115 = clipSample_u0028_f1_u003b((&param_206));
    return (_e103 * (_e111.x * _e115));
}

fn main_1() {
    var dpdx_5: vec2<f32>;
    var dpdy_5: vec2<f32>;
    var slabTexel: f32;
    var slab_3: vec4<f32>;
    var param_207: f32;
    var color_11: vec4<f32>;
    var param_208: vec4<f32>;
    var covered_1: bool;
    var gradient_3: bool;
    var polygonRecord_1: f32;
    var param_209: vec4<f32>;
    var param_210: vec2<f32>;
    var param_211: vec2<f32>;
    var param_212: bool;
    var param_213: bool;
    var param_214: f32;
    var param_215: vec4<f32>;
    var param_216: vec4<f32>;
    var param_217: vec4<f32>;
    var color_12: vec4<f32>;
    var param_218: vec4<f32>;
    var param_219: vec2<f32>;
    var param_220: vec2<f32>;
    var param_221: bool;
    var param_222: bool;
    var param_223: f32;
    var param_224: vec4<f32>;
    var param_225: f32;
    var param_226: vec2<f32>;
    var param_227: f32;
    var param_228: vec4<f32>;
    var phi_3077_: bool;

    let _e110 = v_local_1;
    let _e111 = dpdx(_e110);
    dpdx_5 = _e111;
    let _e112 = v_local_1;
    let _e113 = dpdy(_e112);
    dpdy_5 = _e113;
    let _e114 = v_slab_1;
    slabTexel = _e114;
    let _e115 = slabTexel;
    param_207 = _e115;
    let _e116 = fetch_u0028_f1_u003b((&param_207));
    slab_3 = _e116;
    let _e119 = unnamed.u_flags[2u];
    if (_e119 != 0f) {
        let _e122 = slab_3[1u];
        if (_e122 < 0f) {
            let _e124 = slab_3;
            param_208 = _e124;
            let _e125 = featherColor_u0028_vf4_u003b((&param_208));
            color_11 = _e125;
        } else {
            let _e126 = slab_3;
            param_209 = _e126;
            let _e127 = dpdx_5;
            param_210 = _e127;
            let _e128 = dpdy_5;
            param_211 = _e128;
            let _e129 = shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b((&param_209), (&param_210), (&param_211), (&param_212), (&param_213), (&param_214));
            let _e130 = param_212;
            covered_1 = _e130;
            let _e131 = param_213;
            gradient_3 = _e131;
            let _e132 = param_214;
            polygonRecord_1 = _e132;
            color_11 = _e129;
        }
        let _e133 = color_11;
        param_215 = _e133;
        let _e134 = coverageOutput_u0028_vf4_u003b((&param_215));
        fragColor = _e134;
        return;
    }
    let _e136 = slab_3[1u];
    if (_e136 < 0f) {
        let _e138 = slab_3;
        param_216 = _e138;
        let _e139 = featherColor_u0028_vf4_u003b((&param_216));
        fragColor = _e139;
        let _e140 = fragColor;
        param_217 = _e140;
        let _e141 = preblendOutput_u0028_vf4_u003b((&param_217));
        fragColor = _e141;
        return;
    }
    let _e142 = slab_3;
    param_218 = _e142;
    let _e143 = dpdx_5;
    param_219 = _e143;
    let _e144 = dpdy_5;
    param_220 = _e144;
    let _e145 = shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b((&param_218), (&param_219), (&param_220), (&param_221), (&param_222), (&param_223));
    let _e146 = param_221;
    covered_1 = _e146;
    let _e147 = param_222;
    gradient_3 = _e147;
    let _e148 = param_223;
    polygonRecord_1 = _e148;
    color_12 = _e145;
    let _e149 = covered_1;
    if !(_e149) {
        param_224 = vec4<f32>(0f, 0f, 0f, 0f);
        let _e153 = unnamed.u_flags[1u];
        param_225 = _e153;
        let _e154 = spinePreblend_u0028_vf4_u003b_f1_u003b((&param_224), (&param_225));
        fragColor = _e154;
        return;
    }
    let _e155 = gradient_3;
    let _e156 = (true && _e155);
    phi_3077_ = _e156;
    if _e156 {
        let _e158 = color_12[3u];
        phi_3077_ = (_e158 > 0.99607843f);
    }
    let _e161 = phi_3077_;
    if _e161 {
        let _e162 = color_12;
        let _e164 = gl_FragCoord_1;
        param_226 = (_e164.xy + vec2<f32>(0f, 0f));
        let _e167 = dither_u0028_vf2_u003b((&param_226));
        let _e173 = clamp((_e162.xyz + vec3((_e167 * 0.003921569f))), vec3(0f), vec3(1f));
        color_12[0u] = _e173.x;
        color_12[1u] = _e173.y;
        color_12[2u] = _e173.z;
    }
    let _e180 = color_12;
    let _e181 = polygonRecord_1;
    param_227 = _e181;
    let _e182 = clipSample_u0028_f1_u003b((&param_227));
    fragColor = (_e180 * _e182);
    let _e184 = fragColor;
    param_228 = _e184;
    let _e185 = preblendOutput_u0028_vf4_u003b((&param_228));
    fragColor = _e185;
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
