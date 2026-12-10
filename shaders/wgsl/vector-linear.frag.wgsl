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
    let _e81 = (*uv);
    let _e82 = textureSampleLevel(s_image, s_sampler, _e81, 0f);
    return _e82;
}

fn window_u0028_() -> vec2<f32> {
    let _e78 = v_position_1;
    let _e81 = v_position_1[2u];
    let _e85 = unnamed.u_viewport;
    let _e89 = unnamed.u_viewport;
    return (((_e78.xy / vec2(_e81)) * _e85.zw) + _e89.xy);
}

fn fetch_u0028_f1_u003b(texel: ptr<function, f32>) -> vec4<f32> {
    var t: i32;

    let _e80 = (*texel);
    t = i32(_e80);
    let _e82 = t;
    let _e84 = t;
    let _e88 = textureLoad(u_data_image, vec2<i32>((_e82 & 255i), (_e84 >> bitcast<u32>(8i))), 0i);
    return _e88;
}

fn clipSample_u0028_f1_u003b(record: ptr<function, f32>) -> f32 {
    var mapping: vec4<f32>;
    var param: f32;
    var param_1: vec2<f32>;
    var param_2: vec2<f32>;

    let _e83 = (*record);
    if (_e83 >= 0f) {
        let _e85 = (*record);
        param = _e85;
        let _e86 = fetch_u0028_f1_u003b((&param));
        mapping = _e86;
        let _e87 = window_u0028_();
        let _e88 = mapping;
        let _e91 = mapping;
        param_1 = ((_e87 * _e88.xy) + _e91.zw);
        let _e94 = sample0_u0028_s21_u003b_vf2_u003b(u_clip_image, u_clip_sampler, (&param_1));
        return _e94.x;
    }
    let _e98 = unnamed.u_flags[3u];
    if (_e98 != 0f) {
        let _e100 = window_u0028_();
        let _e102 = unnamed.u_clipMap;
        let _e106 = unnamed.u_clipMap;
        param_2 = ((_e100 * _e102.xy) + _e106.zw);
        let _e109 = sample0_u0028_s21_u003b_vf2_u003b(u_clip_image, u_clip_sampler, (&param_2));
        return _e109.x;
    }
    return 1f;
}

fn dither_u0028_vf2_u003b(p: ptr<function, vec2<f32>>) -> f32 {
    let _e79 = (*p);
    return (fract((52.982918f * fract(dot(_e79, vec2<f32>(0.06711056f, 0.00583715f))))) - 0.5f);
}

fn spinePreblend_u0028_vf4_u003b_f1_u003b(color: ptr<function, vec4<f32>>, preblend: ptr<function, f32>) -> vec4<f32> {
    let _e80 = (*preblend);
    if (_e80 == 4f) {
        let _e83 = (*color)[3u];
        let _e86 = (*color);
        let _e89 = (_e86.xyz + vec3(((1f - _e83) * 0.5f)));
        (*color)[0u] = _e89.x;
        (*color)[1u] = _e89.y;
        (*color)[2u] = _e89.z;
    } else {
        let _e96 = (*preblend);
        if (_e96 == 3f) {
            let _e99 = (*color)[3u];
            let _e100 = (*color);
            let _e103 = (vec3(_e99) - _e100.xyz);
            (*color)[0u] = _e103.x;
            (*color)[1u] = _e103.y;
            (*color)[2u] = _e103.z;
        } else {
            let _e110 = (*preblend);
            if (_e110 == 2f) {
                let _e113 = (*color)[3u];
                let _e115 = (*color);
                let _e118 = (_e115.xyz + vec3((1f - _e113)));
                (*color)[0u] = _e118.x;
                (*color)[1u] = _e118.y;
                (*color)[2u] = _e118.z;
            }
        }
    }
    let _e125 = (*color);
    return _e125;
}

fn spineSrgb_u0028_vf3_u003b(c: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e79 = (*c);
    return max(((pow(_e79, vec3<f32>(0.41666666f, 0.41666666f, 0.41666666f)) * 1.055f) - vec3(0.055f)), vec3(0f));
}

fn spineSrgbPma_u0028_vf4_u003b(color_1: ptr<function, vec4<f32>>) -> vec4<f32> {
    var local: vec4<f32>;
    var param_3: vec3<f32>;
    var param_4: vec3<f32>;

    let _e83 = (*color_1)[3u];
    if (_e83 > 0f) {
        let _e85 = (*color_1);
        let _e88 = (*color_1)[3u];
        param_3 = min((_e85.xyz / vec3(_e88)), vec3(1f));
        let _e93 = spineSrgb_u0028_vf3_u003b((&param_3));
        let _e95 = (*color_1)[3u];
        let _e96 = (_e93 * _e95);
        let _e98 = (*color_1)[3u];
        local = vec4<f32>(_e96.x, _e96.y, _e96.z, _e98);
    } else {
        let _e103 = (*color_1);
        param_4 = _e103.xyz;
        let _e105 = spineSrgb_u0028_vf3_u003b((&param_4));
        local = vec4<f32>(_e105.x, _e105.y, _e105.z, 0f);
    }
    let _e110 = local;
    return _e110;
}

fn preblendOutput_u0028_vf4_u003b(color_2: ptr<function, vec4<f32>>) -> vec4<f32> {
    var param_5: vec4<f32>;
    var param_6: vec4<f32>;
    var param_7: f32;

    let _e84 = unnamed.u_flags[1u];
    if (_e84 == 4f) {
        let _e86 = (*color_2);
        param_5 = _e86;
        let _e87 = spineSrgbPma_u0028_vf4_u003b((&param_5));
        (*color_2) = _e87;
    }
    let _e88 = (*color_2);
    param_6 = _e88;
    let _e91 = unnamed.u_flags[1u];
    param_7 = _e91;
    let _e92 = spinePreblend_u0028_vf4_u003b_f1_u003b((&param_6), (&param_7));
    return _e92;
}

fn clipRemap_u0028_f1_u003b_f1_u003b(c_1: ptr<function, f32>, perPixel: ptr<function, f32>) -> f32 {
    let _e80 = (*c_1);
    let _e83 = unnamed.u_clipMap[0u];
    let _e87 = unnamed.u_clipMap[1u];
    let _e88 = (*perPixel);
    let _e89 = (*c_1);
    let _e90 = (*c_1);
    return clamp((((_e80 - _e83) / max(_e87, min(_e88, (2f * min(_e89, (1f - _e90)))))) + 0.5f), 0f, 1f);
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

    let _e101 = unnamed.u_clipMap[3u];
    inverse = ((_e101 - (floor((_e101 / 2f)) * 2f)) == 1f);
    let _e107 = inverse;
    none = select(0f, 1f, _e107);
    let _e109 = inverse;
    if _e109 {
        let _e110 = (*alpha);
        let _e111 = (*value);
        local_1 = (_e110 - _e111);
    } else {
        let _e113 = (*value);
        local_1 = _e113;
    }
    let _e114 = local_1;
    let _e115 = (*alpha);
    let _e117 = none;
    let _e118 = none;
    c_2 = (vec2(_e114) + (vec2<f32>(_e117, (1f - _e118)) * (1f - _e115)));
    let _e124 = c_2;
    let _e125 = dpdx(_e124);
    dx = _e125;
    let _e126 = c_2;
    let _e127 = dpdy(_e126);
    dy = _e127;
    let _e128 = dx;
    let _e129 = dx;
    let _e131 = dy;
    let _e132 = dy;
    perPixel_1 = sqrt(((_e128 * _e129) + (_e131 * _e132)));
    let _e137 = c_2[0u];
    param_8 = _e137;
    let _e139 = perPixel_1[0u];
    param_9 = _e139;
    let _e140 = clipRemap_u0028_f1_u003b_f1_u003b((&param_8), (&param_9));
    over = _e140;
    let _e142 = c_2[1u];
    param_10 = _e142;
    let _e144 = perPixel_1[1u];
    param_11 = _e144;
    let _e145 = clipRemap_u0028_f1_u003b_f1_u003b((&param_10), (&param_11));
    full = _e145;
    let _e148 = unnamed.u_clipMap[2u];
    background = _e148;
    let _e149 = none;
    param_12 = (1f - _e149);
    param_13 = 0f;
    let _e151 = clipRemap_u0028_f1_u003b_f1_u003b((&param_12), (&param_13));
    let _e152 = background;
    range = (_e151 - _e152);
    let _e154 = range;
    if (_e154 != 0f) {
        let _e156 = full;
        let _e157 = over;
        let _e159 = range;
        local_2 = min((1f - ((_e156 - _e157) / _e159)), 1f);
    } else {
        local_2 = 0f;
    }
    let _e163 = local_2;
    a = _e163;
    let _e164 = over;
    let _e165 = a;
    let _e167 = background;
    let _e170 = vec3((_e164 - ((1f - _e165) * _e167)));
    let _e171 = a;
    return vec4<f32>(_e170.x, _e170.y, _e170.z, _e171);
}

fn clipLuminance_u0028_vf4_u003b(color_3: ptr<function, vec4<f32>>) -> f32 {
    let _e79 = (*color_3);
    return dot(_e79.xyz, vec3<f32>(0.2125f, 0.7154f, 0.0721f));
}

fn coverageOutput_u0028_vf4_u003b(color_4: ptr<function, vec4<f32>>) -> vec4<f32> {
    var value_1: f32;
    var param_14: vec4<f32>;
    var param_15: vec4<f32>;
    var param_16: f32;
    var param_17: f32;
    var local_3: f32;

    let _e86 = (*color_4)[3u];
    value_1 = _e86;
    let _e89 = unnamed.u_flags[2u];
    if (_e89 >= 2f) {
        let _e91 = (*color_4);
        param_14 = _e91;
        let _e92 = spineSrgbPma_u0028_vf4_u003b((&param_14));
        (*color_4) = _e92;
        let _e93 = (*color_4);
        param_15 = _e93;
        let _e94 = clipLuminance_u0028_vf4_u003b((&param_15));
        value_1 = _e94;
    }
    let _e97 = unnamed.u_clipMap[1u];
    if (_e97 > 0f) {
        let _e99 = value_1;
        param_16 = _e99;
        let _e101 = (*color_4)[3u];
        param_17 = _e101;
        let _e102 = remapSource_u0028_f1_u003b_f1_u003b((&param_16), (&param_17));
        return _e102;
    }
    let _e105 = unnamed.u_flags[2u];
    if (_e105 == 1f) {
        let _e108 = (*color_4)[3u];
        return vec4(_e108);
    }
    let _e112 = unnamed.u_flags[2u];
    if (_e112 == 3f) {
        let _e115 = (*color_4)[3u];
        let _e116 = value_1;
        local_3 = (_e115 - _e116);
    } else {
        let _e118 = value_1;
        local_3 = _e118;
    }
    let _e119 = local_3;
    let _e120 = vec3(_e119);
    let _e122 = (*color_4)[3u];
    return vec4<f32>(_e120.x, _e120.y, _e120.z, _e122);
}

fn spineLinear_u0028_vf3_u003b(c_3: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e79 = (*c_3);
    let _e80 = (*c_3);
    let _e81 = (*c_3);
    return (_e79 * ((_e80 * ((_e81 * 0.30530602f) + vec3(0.6821711f))) + vec3(0.012522878f)));
}

fn spineLinearPma_u0028_vf3_u003b_f1_u003b(rgb: ptr<function, vec3<f32>>, alpha_1: ptr<function, f32>) -> vec3<f32> {
    var local_4: vec3<f32>;
    var param_18: vec3<f32>;
    var param_19: vec3<f32>;

    let _e83 = (*alpha_1);
    if (_e83 > 0f) {
        let _e85 = (*rgb);
        let _e86 = (*alpha_1);
        param_18 = min((_e85 / vec3(_e86)), vec3(1f));
        let _e91 = spineLinear_u0028_vf3_u003b((&param_18));
        let _e92 = (*alpha_1);
        local_4 = (_e91 * _e92);
    } else {
        let _e94 = (*rgb);
        param_19 = _e94;
        let _e95 = spineLinear_u0028_vf3_u003b((&param_19));
        local_4 = _e95;
    }
    let _e96 = local_4;
    return _e96;
}

fn tileNone_u0028_f1_u003b_f1_u003b(t_1: ptr<function, f32>, fw: ptr<function, f32>) -> f32 {
    var h: f32;
    var cover: f32;
    var local_5: f32;

    let _e83 = (*fw);
    if (_e83 <= 0f) {
        return 0f;
    }
    let _e85 = (*fw);
    h = (_e85 * 0.5f);
    let _e87 = (*t_1);
    let _e88 = h;
    let _e91 = (*t_1);
    let _e92 = h;
    let _e96 = (*fw);
    cover = clamp(((min((_e87 + _e88), 1f) - max((_e91 - _e92), 0f)) / _e96), 0f, 1f);
    if true {
        let _e99 = cover;
        local_5 = _e99;
    } else {
        let _e100 = cover;
        local_5 = step(0.5f, _e100);
    }
    let _e102 = local_5;
    return _e102;
}

fn paintSample_u0028_vf2_u003b_vf2_u003b_vf2_u003b(uv_1: ptr<function, vec2<f32>>, uvdx: ptr<function, vec2<f32>>, uvdy: ptr<function, vec2<f32>>) -> vec4<f32> {
    let _e81 = (*uv_1);
    let _e82 = (*uvdx);
    let _e83 = (*uvdy);
    let _e84 = textureSampleGrad(u_paint_image, u_paint_sampler, _e81, _e82, _e83);
    return _e84;
}

fn tile_u0028_f1_u003b_f1_u003b(t_2: ptr<function, f32>, mode: ptr<function, f32>) -> f32 {
    let _e80 = (*mode);
    if (_e80 == 2f) {
        let _e82 = (*t_2);
        let _e83 = (*t_2);
        return abs((_e82 - (2f * floor(((_e83 * 0.5f) + 0.5f)))));
    }
    let _e90 = (*mode);
    if (_e90 == 1f) {
        let _e92 = (*t_2);
        return fract(_e92);
    }
    let _e94 = (*t_2);
    return clamp(_e94, 0f, 1f);
}

fn sampled_u0028_f1_u003b_vf4_u003b_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b(record_1: ptr<function, f32>, r0_: ptr<function, vec4<f32>>, r1_: ptr<function, vec4<f32>>, p_1: ptr<function, vec2<f32>>, dpdx_: ptr<function, vec2<f32>>, dpdy_: ptr<function, vec2<f32>>) -> vec4<f32> {
    var r2_: vec4<f32>;
    var param_20: f32;
    var type_24: f32;
    var at: vec2<f32>;
    var local_6: vec2<f32>;
    var tiles: f32;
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

    let _e109 = (*record_1);
    param_20 = (_e109 + 2f);
    let _e111 = fetch_u0028_f1_u003b((&param_20));
    r2_ = _e111;
    let _e113 = (*r1_)[1u];
    type_24 = _e113;
    let _e114 = type_24;
    if (_e114 == 6f) {
        let _e116 = window_u0028_();
        local_6 = _e116;
    } else {
        let _e117 = (*p_1);
        local_6 = _e117;
    }
    let _e118 = local_6;
    at = _e118;
    let _e120 = (*r1_)[0u];
    tiles = (_e120 - (floor((_e120 / 16f)) * 16f));
    let _e125 = tiles;
    tileY = floor((_e125 * 0.25f));
    let _e128 = tiles;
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
    param_21 = _e150;
    let _e151 = tileX;
    param_22 = _e151;
    let _e152 = tile_u0028_f1_u003b_f1_u003b((&param_21), (&param_22));
    let _e154 = st[1u];
    param_23 = _e154;
    let _e155 = tileY;
    param_24 = _e155;
    let _e156 = tile_u0028_f1_u003b_f1_u003b((&param_23), (&param_24));
    let _e158 = r2_;
    uv_2 = (_e147.zw + (vec2<f32>(_e152, _e156) * _e158.xy));
    let _e162 = type_24;
    if (_e162 >= 5f) {
        let _e165 = (*r1_)[0u];
        let _e167 = uv_2;
        param_25 = _e167;
        let _e168 = sample0_u0028_s21_u003b_vf2_u003b(u_feather_image, u_feather_sampler, (&param_25));
        return vec4(abs(((_e165 * 0.0625f) - _e168.x)));
    }
    let _e173 = (*r0_);
    let _e175 = (*dpdx_);
    let _e177 = (*r0_);
    let _e179 = (*dpdx_);
    stdx = vec2<f32>(dot(_e173.xy, _e175), dot(_e177.zw, _e179));
    let _e182 = (*r0_);
    let _e184 = (*dpdy_);
    let _e186 = (*r0_);
    let _e188 = (*dpdy_);
    stdy = vec2<f32>(dot(_e182.xy, _e184), dot(_e186.zw, _e188));
    let _e191 = stdx;
    let _e192 = r2_;
    let _e195 = stdy;
    let _e196 = r2_;
    let _e199 = uv_2;
    param_26 = _e199;
    param_27 = (_e191 * _e192.xy);
    param_28 = (_e195 * _e196.xy);
    let _e200 = paintSample_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_26), (&param_27), (&param_28));
    color_5 = _e200;
    let _e203 = unnamed.u_flags[0u];
    if (_e203 == 2f) {
        let _e206 = color_5[3u];
        let _e207 = color_5;
        let _e209 = (_e207.xyz * _e206);
        color_5[0u] = _e209.x;
        color_5[1u] = _e209.y;
        color_5[2u] = _e209.z;
    }
    let _e216 = tileX;
    if (_e216 == 3f) {
        let _e219 = stdx[0u];
        let _e222 = stdy[0u];
        let _e226 = st[0u];
        param_29 = _e226;
        param_30 = (abs(_e219) + abs(_e222));
        let _e227 = tileNone_u0028_f1_u003b_f1_u003b((&param_29), (&param_30));
        let _e228 = color_5;
        color_5 = (_e228 * _e227);
    }
    let _e230 = tileY;
    if (_e230 == 3f) {
        let _e233 = stdx[1u];
        let _e236 = stdy[1u];
        let _e240 = st[1u];
        param_31 = _e240;
        param_32 = (abs(_e233) + abs(_e236));
        let _e241 = tileNone_u0028_f1_u003b_f1_u003b((&param_31), (&param_32));
        let _e242 = color_5;
        color_5 = (_e242 * _e241);
    }
    let _e244 = color_5;
    return _e244;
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

    let _e91 = (*colors);
    param_33 = _e91;
    let _e92 = fetch_u0028_f1_u003b((&param_33));
    color_6 = _e92;
    let _e93 = (*transitions);
    n = i32(_e93);
    let _e95 = (*colors);
    stop = (_e95 + 1f);
    i = 0i;
    loop {
        let _e97 = i;
        if (_e97 < 15i) {
            let _e99 = i;
            let _e100 = n;
            if (_e99 >= _e100) {
                break;
            }
            let _e102 = stop;
            param_34 = _e102;
            let _e103 = fetch_u0028_f1_u003b((&param_34));
            s = _e103;
            let _e104 = (*t_3);
            let _e106 = s[0u];
            if (_e104 <= _e106) {
                break;
            }
            let _e108 = stop;
            param_35 = (_e108 + 1f);
            let _e110 = fetch_u0028_f1_u003b((&param_35));
            let _e111 = (*t_3);
            let _e113 = s[0u];
            let _e116 = s[1u];
            let _e120 = color_6;
            color_6 = (_e120 + (_e110 * min(((_e111 - _e113) * _e116), 1f)));
            let _e122 = stop;
            stop = (_e122 + 2f);
            continue;
        } else {
            break;
        }
        continuing {
            let _e124 = i;
            i = (_e124 + 1i);
        }
    }
    let _e126 = color_6;
    param_36 = _e126.xyz;
    let _e129 = color_6[3u];
    param_37 = _e129;
    let _e130 = spineLinearPma_u0028_vf3_u003b_f1_u003b((&param_36), (&param_37));
    color_6[0u] = _e130.x;
    color_6[1u] = _e130.y;
    color_6[2u] = _e130.z;
    let _e137 = color_6;
    return _e137;
}

fn atan2Turns_u0028_f1_u003b_f1_u003b(y: ptr<function, f32>, x: ptr<function, f32>) -> f32 {
    var ax: f32;
    var ay: f32;
    var z: f32;
    var a_1: f32;
    var local_7: f32;

    let _e85 = (*x);
    ax = abs(_e85);
    let _e87 = (*y);
    ay = abs(_e87);
    let _e89 = ax;
    let _e90 = ay;
    let _e92 = ax;
    let _e93 = ay;
    z = (min(_e89, _e90) / max(max(_e92, _e93), 0.00000000000000000001f));
    let _e97 = z;
    let _e100 = z;
    a_1 = ((0.16846226f - (0.04346225f * _e97)) * _e100);
    let _e102 = ay;
    let _e103 = ax;
    if (_e102 > _e103) {
        let _e105 = a_1;
        a_1 = (0.25f - _e105);
    }
    let _e107 = (*x);
    if (_e107 < 0f) {
        let _e109 = a_1;
        a_1 = (0.5f - _e109);
    }
    let _e111 = (*y);
    if (_e111 < 0f) {
        let _e113 = a_1;
        local_7 = -(_e113);
    } else {
        let _e115 = a_1;
        local_7 = _e115;
    }
    let _e116 = local_7;
    return _e116;
}

fn det_u0028_vf2_u003b_vf2_u003b(a_2: ptr<function, vec2<f32>>, b: ptr<function, vec2<f32>>) -> f32 {
    let _e81 = (*a_2)[0u];
    let _e83 = (*b)[1u];
    let _e86 = (*b)[0u];
    let _e88 = (*a_2)[1u];
    return ((_e81 * _e83) - (_e86 * _e88));
}

fn tileNoneRadial_u0028_f1_u003b_f1_u003b_f1_u003b(t_4: ptr<function, f32>, fw_1: ptr<function, f32>, offset: ptr<function, f32>) -> f32 {
    var lo: f32;
    var hi: f32;
    var hole: f32;
    var cover_1: f32;
    var local_8: f32;

    let _e86 = (*fw_1);
    if (_e86 <= 0f) {
        return 0f;
    }
    let _e88 = (*t_4);
    let _e89 = (*fw_1);
    lo = (_e88 - (_e89 * 0.5f));
    let _e92 = (*t_4);
    let _e93 = (*fw_1);
    hi = (_e92 + (_e93 * 0.5f));
    let _e96 = (*offset);
    hole = (-2f * _e96);
    let _e98 = hi;
    let _e100 = lo;
    let _e101 = hole;
    let _e106 = hi;
    let _e108 = lo;
    let _e109 = hole;
    let _e114 = (*fw_1);
    cover_1 = clamp(((max((min(_e98, 1f) - max(_e100, (_e101 - 1f))), 0f) - max((min(_e106, 0f) - max(_e108, _e109)), 0f)) / _e114), 0f, 1f);
    if true {
        let _e117 = cover_1;
        local_8 = _e117;
    } else {
        let _e118 = cover_1;
        local_8 = step(0.5f, _e118);
    }
    let _e120 = local_8;
    return _e120;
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
    var param_66: f32;
    var param_67: f32;
    var param_68: f32;
    var param_69: vec4<f32>;
    var param_70: vec4<f32>;
    var param_71: vec2<f32>;
    var param_72: vec2<f32>;
    var param_73: vec2<f32>;
    var phi_2522_: bool;

    let _e137 = (*record_2);
    param_38 = _e137;
    let _e138 = fetch_u0028_f1_u003b((&param_38));
    r0_1 = _e138;
    let _e139 = (*record_2);
    param_39 = (_e139 + 1f);
    let _e141 = fetch_u0028_f1_u003b((&param_39));
    r1_1 = _e141;
    color_7 = vec4<f32>(1f, 1f, 1f, 1f);
    let _e143 = r1_1[1u];
    type_25 = _e143;
    let _e144 = type_25;
    if (_e144 < 4f) {
        (*gradient) = true;
        let _e146 = (*record_2);
        colors_1 = (_e146 + 2f);
        cover_2 = 1f;
        let _e149 = r1_1[2u];
        none_1 = (_e149 == 3f);
        let _e151 = type_25;
        if (_e151 == 0f) {
            let _e153 = (*p_2);
            let _e154 = r0_1;
            let _e157 = r0_1;
            t_5 = dot((_e153 - _e154.xy), _e157.zw);
            let _e160 = none_1;
            if _e160 {
                let _e161 = r0_1;
                let _e163 = (*dpdx_1);
                let _e166 = r0_1;
                let _e168 = (*dpdy_1);
                let _e172 = t_5;
                param_40 = _e172;
                param_41 = (abs(dot(_e161.zw, _e163)) + abs(dot(_e166.zw, _e168)));
                let _e173 = tileNone_u0028_f1_u003b_f1_u003b((&param_40), (&param_41));
                cover_2 = _e173;
            }
        } else {
            let _e174 = type_25;
            if (_e174 == 1f) {
                let _e176 = (*p_2);
                let _e177 = r0_1;
                d = (_e176 - _e177.xy);
                let _e180 = d;
                let _e183 = r0_1[2u];
                let _e186 = r0_1[3u];
                t_5 = ((length(_e180) * _e183) - _e186);
                let _e188 = none_1;
                if _e188 {
                    let _e189 = d;
                    let _e190 = d;
                    d2_ = dot(_e189, _e190);
                    let _e192 = d2_;
                    if (_e192 > 0f) {
                        let _e194 = d;
                        let _e196 = r0_1[2u];
                        let _e197 = d2_;
                        local_9 = (_e194 * (_e196 * inverseSqrt(_e197)));
                    } else {
                        let _e202 = r0_1[2u];
                        local_9 = vec2<f32>(_e202, 0f);
                    }
                    let _e204 = local_9;
                    dt = _e204;
                    let _e205 = dt;
                    let _e206 = (*dpdx_1);
                    let _e209 = dt;
                    let _e210 = (*dpdy_1);
                    let _e214 = t_5;
                    param_42 = _e214;
                    param_43 = (abs(dot(_e205, _e206)) + abs(dot(_e209, _e210)));
                    let _e216 = r0_1[3u];
                    param_44 = _e216;
                    let _e217 = tileNoneRadial_u0028_f1_u003b_f1_u003b_f1_u003b((&param_42), (&param_43), (&param_44));
                    cover_2 = _e217;
                }
            } else {
                let _e218 = type_25;
                if (_e218 == 3f) {
                    let _e220 = (*p_2);
                    let _e221 = r0_1;
                    d_1 = (_e220 - _e221.xy);
                    let _e224 = r0_1;
                    param_45 = _e224.zw;
                    let _e226 = d_1;
                    param_46 = _e226;
                    let _e227 = det_u0028_vf2_u003b_vf2_u003b((&param_45), (&param_46));
                    let _e228 = r0_1;
                    let _e230 = d_1;
                    param_47 = _e227;
                    param_48 = dot(_e228.zw, _e230);
                    let _e232 = atan2Turns_u0028_f1_u003b_f1_u003b((&param_47), (&param_48));
                    t_5 = fract(_e232);
                } else {
                    let _e234 = colors_1;
                    param_49 = _e234;
                    let _e235 = fetch_u0028_f1_u003b((&param_49));
                    focal = _e235;
                    let _e236 = colors_1;
                    colors_1 = (_e236 + 1f);
                    let _e238 = (*p_2);
                    let _e239 = r0_1;
                    let _e243 = r0_1[2u];
                    d_2 = ((_e238 - _e239.xy) * _e243);
                    let _e245 = d_2;
                    let _e246 = focal;
                    de = dot(_e245, _e246.xy);
                    let _e249 = de;
                    let _e250 = de;
                    let _e252 = d_2;
                    let _e253 = d_2;
                    let _e256 = focal[3u];
                    root = sqrt(((_e249 * _e250) + (dot(_e252, _e253) * _e256)));
                    let _e260 = root;
                    let _e261 = de;
                    let _e264 = focal[2u];
                    let _e267 = r0_1[3u];
                    t_5 = (((_e260 - _e261) * _e264) - _e267);
                    let _e269 = none_1;
                    if _e269 {
                        let _e270 = de;
                        let _e271 = focal;
                        let _e275 = focal[3u];
                        let _e276 = d_2;
                        let _e279 = root;
                        let _e283 = focal;
                        let _e287 = focal[2u];
                        let _e289 = r0_1[2u];
                        dt_1 = (((((_e271.xy * _e270) + (_e276 * _e275)) / vec2(max(_e279, 0.00000000000000000001f))) - _e283.xy) * (_e287 * _e289));
                        let _e292 = dt_1;
                        let _e293 = (*dpdx_1);
                        let _e296 = dt_1;
                        let _e297 = (*dpdy_1);
                        let _e301 = t_5;
                        param_50 = _e301;
                        param_51 = (abs(dot(_e292, _e293)) + abs(dot(_e296, _e297)));
                        let _e303 = r0_1[3u];
                        param_52 = _e303;
                        let _e304 = tileNoneRadial_u0028_f1_u003b_f1_u003b_f1_u003b((&param_50), (&param_51), (&param_52));
                        cover_2 = _e304;
                    }
                }
            }
        }
        let _e305 = t_5;
        param_53 = _e305;
        let _e307 = r1_1[2u];
        param_54 = _e307;
        let _e308 = tile_u0028_f1_u003b_f1_u003b((&param_53), (&param_54));
        param_55 = _e308;
        let _e309 = colors_1;
        param_56 = _e309;
        let _e311 = r1_1[0u];
        param_57 = _e311;
        let _e312 = ramp_u0028_f1_u003b_f1_u003b_f1_u003b((&param_55), (&param_56), (&param_57));
        let _e313 = cover_2;
        color_7 = (_e312 * _e313);
        let _e316 = r1_1[3u];
        if (_e316 == 0f) {
            let _e318 = color_7;
            return _e318;
        }
        let _e320 = r1_1[3u];
        let _e321 = (*record_2);
        (*record_2) = (_e321 + _e320);
        let _e323 = (*record_2);
        param_58 = _e323;
        let _e324 = fetch_u0028_f1_u003b((&param_58));
        r0_1 = _e324;
        let _e325 = (*record_2);
        param_59 = (_e325 + 1f);
        let _e327 = fetch_u0028_f1_u003b((&param_59));
        r1_1 = _e327;
    }
    let _e328 = (*record_2);
    param_60 = _e328;
    let _e329 = r0_1;
    param_61 = _e329;
    let _e330 = r1_1;
    param_62 = _e330;
    let _e331 = (*p_2);
    param_63 = _e331;
    let _e332 = (*dpdx_1);
    param_64 = _e332;
    let _e333 = (*dpdy_1);
    param_65 = _e333;
    let _e334 = sampled_u0028_f1_u003b_vf4_u003b_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b((&param_60), (&param_61), (&param_62), (&param_63), (&param_64), (&param_65));
    let _e335 = color_7;
    color_7 = (_e335 * _e334);
    let _e338 = r1_1[1u];
    let _e339 = (_e338 == 4f);
    phi_2522_ = _e339;
    if _e339 {
        let _e341 = r1_1[0u];
        phi_2522_ = (_e341 >= 16f);
    }
    let _e344 = phi_2522_;
    if _e344 {
        let _e346 = r1_1[0u];
        let _e349 = (*record_2);
        (*record_2) = (_e349 + floor((_e346 * 0.0625f)));
        let _e351 = (*record_2);
        param_66 = _e351;
        let _e352 = fetch_u0028_f1_u003b((&param_66));
        let _e353 = (*record_2);
        param_67 = (_e353 + 1f);
        let _e355 = fetch_u0028_f1_u003b((&param_67));
        let _e356 = (*record_2);
        param_68 = _e356;
        param_69 = _e352;
        param_70 = _e355;
        let _e357 = (*p_2);
        param_71 = _e357;
        let _e358 = (*dpdx_1);
        param_72 = _e358;
        let _e359 = (*dpdy_1);
        param_73 = _e359;
        let _e360 = sampled_u0028_f1_u003b_vf4_u003b_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b((&param_68), (&param_69), (&param_70), (&param_71), (&param_72), (&param_73));
        let _e361 = color_7;
        color_7 = (_e361 * _e360);
    }
    let _e363 = color_7;
    return _e363;
}

fn lightRecord_u0028_vf4_u003b(color_8: ptr<function, vec4<f32>>) -> f32 {
    var additive: f32;
    var param_74: vec3<f32>;
    var param_75: f32;

    let _e83 = (*color_8)[3u];
    additive = floor((_e83 * 0.5f));
    let _e86 = additive;
    let _e89 = (*color_8)[3u];
    (*color_8)[3u] = (_e89 - (_e86 * 2f));
    let _e92 = (*color_8);
    param_74 = _e92.xyz;
    let _e95 = (*color_8)[3u];
    param_75 = _e95;
    let _e96 = spineLinearPma_u0028_vf3_u003b_f1_u003b((&param_74), (&param_75));
    (*color_8)[0u] = _e96.x;
    (*color_8)[1u] = _e96.y;
    (*color_8)[2u] = _e96.z;
    let _e103 = additive;
    return (1f - (_e103 * 0.003921569f));
}

fn crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b(winding: ptr<function, f32>, crossWeight: ptr<function, f32>, dist2_: ptr<function, f32>, near: ptr<function, vec2<f32>>, dpdx_2: ptr<function, vec2<f32>>, dpdy_2: ptr<function, vec2<f32>>, aaScale: ptr<function, f32>) -> f32 {
    var cover_3: f32;
    var invDist: f32;
    var dist: f32;
    var aa: f32;
    var local_10: f32;

    let _e90 = (*winding);
    cover_3 = abs(_e90);
    let _e92 = cover_3;
    if (_e92 >= 1f) {
        return 1f;
    }
    if false {
        let _e94 = cover_3;
        return _e94;
    }
    let _e95 = (*dist2_);
    invDist = inverseSqrt(max(_e95, 0.000000000000000000000000000001f));
    let _e98 = (*dist2_);
    let _e99 = invDist;
    dist = (_e98 * _e99);
    let _e101 = (*near);
    let _e102 = (*dpdx_2);
    let _e105 = (*near);
    let _e106 = (*dpdy_2);
    let _e110 = invDist;
    let _e112 = (*aaScale);
    aa = max((((abs(dot(_e101, _e102)) + abs(dot(_e105, _e106))) * _e110) * _e112), 0.00000000000000000001f);
    let _e115 = cover_3;
    if (_e115 > 0.5f) {
        let _e117 = dist;
        local_10 = -(_e117);
    } else {
        let _e119 = dist;
        local_10 = _e119;
    }
    let _e120 = local_10;
    let _e121 = aa;
    let _e125 = cover_3;
    let _e126 = (*crossWeight);
    return mix(clamp((0.5f - (_e120 / _e121)), 0f, 1f), _e125, _e126);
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

    let _e89 = (*p1_);
    let _e90 = (*p2_);
    let _e93 = (*p3_);
    a_3 = ((_e89 - (_e90 * 2f)) + _e93);
    let _e95 = (*p1_);
    let _e96 = (*p2_);
    b_1 = (_e95 - _e96);
    let _e99 = a_3[1u];
    let _e102 = b_1[1u];
    let _e105 = b_1[1u];
    let _e107 = a_3[1u];
    if (abs(_e99) < (0.004f * (abs(_e102) + abs((_e105 - _e107))))) {
        let _e114 = (*p1_)[1u];
        let _e117 = (*p3_)[1u];
        if ((_e114 < 0f) == (_e117 < 0f)) {
            return vec2<f32>(-1000000000f, -1000000000f);
        }
        let _e121 = (*p1_)[1u];
        let _e123 = (*p1_)[1u];
        let _e125 = (*p3_)[1u];
        t_6 = vec2((_e121 / (_e123 - _e125)));
    } else {
        let _e130 = b_1[1u];
        let _e132 = b_1[1u];
        let _e135 = a_3[1u];
        let _e137 = (*p1_)[1u];
        discriminant = ((_e130 * _e132) - (_e135 * _e137));
        let _e140 = discriminant;
        if (_e140 <= 0f) {
            let _e143 = b_1[1u];
            let _e145 = a_3[1u];
            t_6 = vec2((_e143 / _e145));
        } else {
            let _e148 = discriminant;
            root_1 = sqrt(_e148);
            let _e151 = b_1[1u];
            let _e153 = b_1[1u];
            if (_e153 < 0f) {
                let _e155 = root_1;
                local_11 = -(_e155);
            } else {
                let _e157 = root_1;
                local_11 = _e157;
            }
            let _e158 = local_11;
            q = (_e151 + _e158);
            let _e161 = b_1[1u];
            if (_e161 < 0f) {
                let _e163 = q;
                let _e165 = a_3[1u];
                let _e168 = (*p1_)[1u];
                let _e169 = q;
                local_12 = vec2<f32>((_e163 / _e165), (_e168 / _e169));
            } else {
                let _e173 = (*p1_)[1u];
                let _e174 = q;
                let _e176 = q;
                let _e178 = a_3[1u];
                local_12 = vec2<f32>((_e173 / _e174), (_e176 / _e178));
            }
            let _e181 = local_12;
            t_6 = _e181;
        }
    }
    let _e183 = a_3[0u];
    let _e184 = t_6;
    let _e187 = b_1[0u];
    let _e191 = t_6;
    let _e194 = (*p1_)[0u];
    return ((((_e184 * _e183) - vec2((_e187 * 2f))) * _e191) + vec2(_e194));
}

fn rootCode_u0028_f1_u003b_f1_u003b_f1_u003b(y1_: ptr<function, f32>, y2_: ptr<function, f32>, y3_: ptr<function, f32>) -> vec2<f32> {
    var code: i32;

    let _e82 = (*y1_);
    let _e85 = (*y2_);
    let _e89 = (*y3_);
    code = (11892i >> bitcast<u32>(((select(0i, 1i, (_e82 < 0f)) | select(0i, 2i, (_e85 < 0f))) | select(0i, 4i, (_e89 < 0f)))));
    let _e95 = code;
    let _e99 = code;
    return vec2<f32>(select(0f, 1f, ((_e95 & 1i) != 0i)), select(0f, 1f, ((_e99 & 256i) != 0i)));
}

fn crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b(a_4: ptr<function, vec2<f32>>, b_2: ptr<function, vec2<f32>>, c_4: ptr<function, vec2<f32>>, invAaX: ptr<function, f32>, winding_1: ptr<function, f32>, crossWeight_1: ptr<function, f32>) {
    var code_1: vec2<f32>;
    var param_76: f32;
    var param_77: f32;
    var param_78: f32;
    var x_1: vec2<f32>;
    var param_79: vec2<f32>;
    var param_80: vec2<f32>;
    var param_81: vec2<f32>;

    let _e93 = (*a_4)[1u];
    param_76 = _e93;
    let _e95 = (*b_2)[1u];
    param_77 = _e95;
    let _e97 = (*c_4)[1u];
    param_78 = _e97;
    let _e98 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_76), (&param_77), (&param_78));
    code_1 = _e98;
    let _e100 = code_1[0u];
    let _e102 = code_1[1u];
    if ((_e100 + _e102) == 0f) {
        return;
    }
    let _e105 = (*a_4);
    param_79 = _e105;
    let _e106 = (*b_2);
    param_80 = _e106;
    let _e107 = (*c_4);
    param_81 = _e107;
    let _e108 = rootsX_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_79), (&param_80), (&param_81));
    let _e109 = (*invAaX);
    x_1 = (_e108 * _e109);
    let _e112 = code_1[0u];
    if (_e112 > 0f) {
        let _e115 = x_1[0u];
        let _e118 = (*winding_1);
        (*winding_1) = (_e118 + clamp((_e115 + 0.5f), 0f, 1f));
        if true {
            let _e120 = (*crossWeight_1);
            let _e122 = x_1[0u];
            (*crossWeight_1) = max(_e120, clamp((1f - (abs(_e122) * 2f)), 0f, 1f));
        }
    }
    let _e129 = code_1[1u];
    if (_e129 > 0f) {
        let _e132 = x_1[1u];
        let _e135 = (*winding_1);
        (*winding_1) = (_e135 - clamp((_e132 + 0.5f), 0f, 1f));
        if true {
            let _e137 = (*crossWeight_1);
            let _e139 = x_1[1u];
            (*crossWeight_1) = max(_e137, clamp((1f - (abs(_e139) * 2f)), 0f, 1f));
        }
    }
    return;
}

fn nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b(b0_: ptr<function, vec2<f32>>, b1_: ptr<function, vec2<f32>>, b2_: ptr<function, vec2<f32>>, dist2_1: ptr<function, f32>, near_1: ptr<function, vec2<f32>>) {
    var leg: vec2<f32>;
    var chord: vec2<f32>;
    var chord2_: f32;
    var a_5: f32;
    var param_82: vec2<f32>;
    var param_83: vec2<f32>;
    var b_3: f32;
    var param_84: vec2<f32>;
    var param_85: vec2<f32>;
    var d_3: f32;
    var param_86: vec2<f32>;
    var param_87: vec2<f32>;
    var s_1: f32;
    var invChord2_: f32;
    var local_13: f32;
    var u: f32;
    var lambda: f32;
    var t_7: f32;
    var gradient_1: vec2<f32>;
    var gradient2_: f32;
    var b0p: vec2<f32>;
    var param_88: vec2<f32>;
    var param_89: vec2<f32>;
    var param_90: vec2<f32>;
    var param_91: vec2<f32>;
    var v: vec2<f32>;
    var d2_1: f32;

    let _e110 = (*b1_);
    let _e111 = (*b0_);
    leg = (_e110 - _e111);
    let _e113 = (*b2_);
    let _e114 = (*b0_);
    chord = (_e113 - _e114);
    let _e116 = chord;
    let _e117 = chord;
    chord2_ = dot(_e116, _e117);
    let _e119 = (*b0_);
    param_82 = _e119;
    let _e120 = (*b2_);
    param_83 = _e120;
    let _e121 = det_u0028_vf2_u003b_vf2_u003b((&param_82), (&param_83));
    a_5 = _e121;
    let _e122 = (*b1_);
    param_84 = _e122;
    let _e123 = (*b0_);
    param_85 = _e123;
    let _e124 = det_u0028_vf2_u003b_vf2_u003b((&param_84), (&param_85));
    b_3 = (2f * _e124);
    let _e126 = (*b2_);
    param_86 = _e126;
    let _e127 = (*b1_);
    param_87 = _e127;
    let _e128 = det_u0028_vf2_u003b_vf2_u003b((&param_86), (&param_87));
    d_3 = (2f * _e128);
    let _e130 = a_5;
    let _e132 = b_3;
    let _e134 = d_3;
    s_1 = (((2f * _e130) + _e132) + _e134);
    let _e136 = s_1;
    let _e137 = s_1;
    let _e139 = chord2_;
    let _e141 = chord2_;
    if ((_e136 * _e137) <= ((0.04f * _e139) * _e141)) {
        let _e144 = chord2_;
        if (_e144 > 0f) {
            let _e146 = chord2_;
            local_13 = (1f / _e146);
        } else {
            local_13 = 0f;
        }
        let _e148 = local_13;
        invChord2_ = _e148;
        let _e149 = (*b0_);
        let _e150 = chord;
        let _e153 = invChord2_;
        u = clamp((-(dot(_e149, _e150)) * _e153), 0f, 1f);
        let _e156 = leg;
        let _e157 = chord;
        let _e159 = invChord2_;
        lambda = (dot(_e156, _e157) * _e159);
        let _e161 = u;
        let _e162 = lambda;
        let _e163 = lambda;
        let _e164 = lambda;
        let _e166 = lambda;
        let _e169 = u;
        t_7 = clamp((_e161 / max((_e162 + sqrt(max(((_e163 * _e164) + ((1f - (2f * _e166)) * _e169)), 0f))), 0.00000000000000000001f)), 0f, 1f);
    } else {
        let _e178 = b_3;
        let _e179 = (*b2_);
        let _e180 = (*b1_);
        let _e183 = d_3;
        let _e184 = leg;
        let _e187 = a_5;
        let _e188 = chord;
        gradient_1 = (((((_e179 - _e180) * _e178) + (_e184 * _e183)) + (_e188 * _e187)) * 2f);
        let _e193 = gradient_1[1u];
        let _e195 = gradient_1[0u];
        gradient_1 = vec2<f32>(_e193, -(_e195));
        let _e198 = gradient_1;
        let _e199 = gradient_1;
        gradient2_ = dot(_e198, _e199);
        let _e201 = gradient2_;
        let _e202 = s_1;
        let _e204 = s_1;
        let _e206 = chord2_;
        if (_e201 < (((0.000001f * _e202) * _e204) * _e206)) {
            let _e209 = (*b0_);
            let _e210 = (*b0_);
            let _e212 = (*b2_);
            let _e213 = (*b2_);
            t_7 = select(1f, 0f, (dot(_e209, _e210) < dot(_e212, _e213)));
        } else {
            let _e217 = (*b0_);
            let _e218 = b_3;
            let _e219 = d_3;
            let _e221 = a_5;
            let _e222 = a_5;
            let _e225 = gradient_1;
            let _e227 = gradient2_;
            b0p = (_e217 + ((_e225 * ((_e218 * _e219) - (_e221 * _e222))) / vec2(_e227)));
            let _e231 = b0p;
            param_88 = _e231;
            let _e232 = chord;
            param_89 = _e232;
            let _e233 = det_u0028_vf2_u003b_vf2_u003b((&param_88), (&param_89));
            let _e234 = leg;
            param_90 = _e234;
            let _e235 = b0p;
            param_91 = _e235;
            let _e236 = det_u0028_vf2_u003b_vf2_u003b((&param_90), (&param_91));
            let _e239 = s_1;
            t_7 = clamp(((_e233 + (2f * _e236)) / _e239), 0f, 1f);
        }
    }
    let _e242 = (*b0_);
    let _e243 = leg;
    let _e245 = chord;
    let _e246 = leg;
    let _e249 = t_7;
    let _e252 = t_7;
    v = (_e242 + (((_e243 * 2f) + ((_e245 - (_e246 * 2f)) * _e249)) * _e252));
    let _e255 = v;
    let _e256 = v;
    d2_1 = dot(_e255, _e256);
    let _e258 = d2_1;
    let _e259 = (*dist2_1);
    if (_e258 < _e259) {
        let _e261 = d2_1;
        (*dist2_1) = _e261;
        let _e262 = v;
        (*near_1) = _e262;
    }
    return;
}

fn blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b(a_6: ptr<function, vec2<f32>>, b_4: ptr<function, vec2<f32>>, c_5: ptr<function, vec2<f32>>, y_1: ptr<function, f32>, interval: ptr<function, f32>, invRadius: ptr<function, f32>, winding_2: ptr<function, f32>) {
    var code_2: vec2<f32>;
    var param_92: f32;
    var param_93: f32;
    var param_94: f32;
    var u_1: f32;
    var weight: f32;
    var x_2: vec2<f32>;
    var param_95: vec2<f32>;
    var param_96: vec2<f32>;
    var param_97: vec2<f32>;

    let _e96 = (*a_6)[1u];
    let _e97 = (*y_1);
    let _e100 = (*b_4)[1u];
    let _e101 = (*y_1);
    let _e104 = (*c_5)[1u];
    let _e105 = (*y_1);
    param_92 = (_e96 - _e97);
    param_93 = (_e100 - _e101);
    param_94 = (_e104 - _e105);
    let _e107 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_92), (&param_93), (&param_94));
    code_2 = _e107;
    let _e109 = code_2[0u];
    let _e111 = code_2[1u];
    if ((_e109 + _e111) == 0f) {
        return;
    }
    let _e114 = (*y_1);
    let _e115 = (*invRadius);
    u_1 = (_e114 * _e115);
    let _e117 = u_1;
    let _e118 = u_1;
    let _e121 = (*interval);
    let _e123 = (*invRadius);
    weight = ((1f - (_e117 * _e118)) * ((0.375f * _e121) * _e123));
    let _e127 = (*a_6)[0u];
    let _e129 = (*a_6)[1u];
    let _e130 = (*y_1);
    let _e134 = (*b_4)[0u];
    let _e136 = (*b_4)[1u];
    let _e137 = (*y_1);
    let _e141 = (*c_5)[0u];
    let _e143 = (*c_5)[1u];
    let _e144 = (*y_1);
    param_95 = vec2<f32>(_e127, (_e129 - _e130));
    param_96 = vec2<f32>(_e134, (_e136 - _e137));
    param_97 = vec2<f32>(_e141, (_e143 - _e144));
    let _e147 = rootsX_u0028_vf2_u003b_vf2_u003b_vf2_u003b((&param_95), (&param_96), (&param_97));
    let _e148 = (*invRadius);
    x_2 = (_e147 * _e148);
    let _e151 = code_2[0u];
    if (_e151 > 0f) {
        let _e153 = weight;
        let _e155 = x_2[0u];
        let _e158 = (*winding_2);
        (*winding_2) = (_e158 + (_e153 * smoothstep(-1f, 1f, _e155)));
    }
    let _e161 = code_2[1u];
    if (_e161 > 0f) {
        let _e163 = weight;
        let _e165 = x_2[1u];
        let _e168 = (*winding_2);
        (*winding_2) = (_e168 - (_e163 * smoothstep(-1f, 1f, _e165)));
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
    var param_98: vec2<f32>;
    var param_99: vec2<f32>;
    var param_100: vec2<f32>;
    var param_101: f32;
    var param_102: f32;
    var param_103: f32;
    var param_104: f32;
    var param_105: vec2<f32>;
    var param_106: vec2<f32>;
    var param_107: vec2<f32>;
    var param_108: f32;
    var param_109: f32;
    var param_110: f32;
    var param_111: f32;
    var tipLo: f32;
    var tip: f32;
    var param_112: vec2<f32>;
    var param_113: vec2<f32>;
    var param_114: vec2<f32>;
    var param_115: f32;
    var param_116: f32;
    var param_117: f32;
    var param_118: f32;
    var param_119: vec2<f32>;
    var param_120: vec2<f32>;
    var param_121: vec2<f32>;
    var param_122: f32;
    var param_123: f32;
    var param_124: f32;
    var param_125: f32;
    var phi_1164_: bool;

    let _e129 = (*a_7)[1u];
    let _e131 = (*c_6)[1u];
    yMin = min(_e129, _e131);
    let _e134 = (*a_7)[1u];
    let _e136 = (*c_6)[1u];
    yMax = max(_e134, _e136);
    let _e139 = (*a_7)[1u];
    let _e141 = (*b_5)[1u];
    let _e145 = (*c_6)[1u];
    curve = ((_e139 - (2f * _e141)) + _e145);
    let _e147 = curve;
    if (_e147 != 0f) {
        let _e150 = (*a_7)[1u];
        let _e152 = (*b_5)[1u];
        let _e154 = curve;
        local_14 = ((_e150 - _e152) / _e154);
    } else {
        local_14 = 0f;
    }
    let _e156 = local_14;
    tExtremum = _e156;
    let _e157 = tExtremum;
    let _e159 = tExtremum;
    if ((_e157 > 0f) && (_e159 < 1f)) {
        let _e162 = curve;
        let _e163 = tExtremum;
        let _e166 = (*b_5)[1u];
        let _e168 = (*a_7)[1u];
        let _e172 = tExtremum;
        let _e175 = (*a_7)[1u];
        local_15 = ((((_e162 * _e163) + (2f * (_e166 - _e168))) * _e172) + _e175);
    } else {
        let _e177 = yMax;
        local_15 = _e177;
    }
    let _e178 = local_15;
    yExtremum = _e178;
    let _e179 = yMax;
    let _e180 = yMin;
    ySpan = (_e179 - _e180);
    spans = 2f;
    if true {
        let _e182 = (*xSpan);
        let _e183 = ySpan;
        let _e184 = (*radius);
        let _e188 = ySpan;
        let _e192 = (*invRadius_1);
        spans = clamp(ceil(((((_e182 * min(_e183, (2f * _e184))) / max(_e188, 0.00000000000000000001f)) * 0.5f) * _e192)), 2f, 3f);
    }
    let _e196 = yMin;
    let _e197 = (*radius);
    spanLo = max(_e196, -(_e197));
    let _e200 = yMax;
    let _e201 = (*radius);
    let _e203 = spanLo;
    let _e205 = spans;
    interval_1 = ((min(_e200, _e201) - _e203) / _e205);
    let _e207 = interval_1;
    if (_e207 > 0f) {
        i_1 = 0i;
        loop {
            let _e209 = i_1;
            if (_e209 < 3i) {
                phi_1164_ = true;
                if true {
                    let _e211 = i_1;
                    let _e213 = spans;
                    phi_1164_ = (f32(_e211) >= _e213);
                }
                let _e216 = phi_1164_;
                if _e216 {
                    break;
                }
                let _e217 = spanLo;
                let _e218 = interval_1;
                let _e219 = i_1;
                y_2 = (_e217 + (_e218 * f32(_e219)));
                let _e223 = y_2;
                let _e224 = interval_1;
                let _e227 = (*a_7);
                param_98 = _e227;
                let _e228 = (*b_5);
                param_99 = _e228;
                let _e229 = (*c_6);
                param_100 = _e229;
                param_101 = (_e223 + (_e224 * 0.21132486f));
                let _e230 = interval_1;
                param_102 = _e230;
                let _e231 = (*invRadius_1);
                param_103 = _e231;
                let _e232 = (*winding_3);
                param_104 = _e232;
                blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_98), (&param_99), (&param_100), (&param_101), (&param_102), (&param_103), (&param_104));
                let _e233 = param_104;
                (*winding_3) = _e233;
                let _e234 = y_2;
                let _e235 = interval_1;
                let _e238 = (*a_7);
                param_105 = _e238;
                let _e239 = (*b_5);
                param_106 = _e239;
                let _e240 = (*c_6);
                param_107 = _e240;
                param_108 = (_e234 + (_e235 * 0.7886751f));
                let _e241 = interval_1;
                param_109 = _e241;
                let _e242 = (*invRadius_1);
                param_110 = _e242;
                let _e243 = (*winding_3);
                param_111 = _e243;
                blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_105), (&param_106), (&param_107), (&param_108), (&param_109), (&param_110), (&param_111));
                let _e244 = param_111;
                (*winding_3) = _e244;
                continue;
            } else {
                break;
            }
            continuing {
                let _e245 = i_1;
                i_1 = (_e245 + 1i);
            }
        }
    }
    let _e247 = yExtremum;
    let _e248 = yMax;
    let _e250 = (*radius);
    tipLo = max(min(_e247, _e248), -(_e250));
    let _e253 = yExtremum;
    let _e254 = yMin;
    let _e256 = (*radius);
    let _e258 = tipLo;
    tip = (min(max(_e253, _e254), _e256) - _e258);
    let _e260 = tip;
    if (_e260 > 0f) {
        let _e262 = tipLo;
        let _e263 = tip;
        let _e266 = (*a_7);
        param_112 = _e266;
        let _e267 = (*b_5);
        param_113 = _e267;
        let _e268 = (*c_6);
        param_114 = _e268;
        param_115 = (_e262 + (_e263 * 0.21132486f));
        let _e269 = tip;
        param_116 = _e269;
        let _e270 = (*invRadius_1);
        param_117 = _e270;
        let _e271 = (*winding_3);
        param_118 = _e271;
        blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_112), (&param_113), (&param_114), (&param_115), (&param_116), (&param_117), (&param_118));
        let _e272 = param_118;
        (*winding_3) = _e272;
        let _e273 = tipLo;
        let _e274 = tip;
        let _e277 = (*a_7);
        param_119 = _e277;
        let _e278 = (*b_5);
        param_120 = _e278;
        let _e279 = (*c_6);
        param_121 = _e279;
        param_122 = (_e273 + (_e274 * 0.7886751f));
        let _e280 = tip;
        param_123 = _e280;
        let _e281 = (*invRadius_1);
        param_124 = _e281;
        let _e282 = (*winding_3);
        param_125 = _e282;
        blurTap_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_119), (&param_120), (&param_121), (&param_122), (&param_123), (&param_124), (&param_125));
        let _e283 = param_125;
        (*winding_3) = _e283;
    }
    return;
}

fn wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b(y1_1: ptr<function, f32>, y2_1: ptr<function, f32>, y3_1: ptr<function, f32>) -> f32 {
    var code_3: vec2<f32>;
    var param_126: f32;
    var param_127: f32;
    var param_128: f32;

    let _e85 = (*y1_1);
    param_126 = _e85;
    let _e86 = (*y2_1);
    param_127 = _e86;
    let _e87 = (*y3_1);
    param_128 = _e87;
    let _e88 = rootCode_u0028_f1_u003b_f1_u003b_f1_u003b((&param_126), (&param_127), (&param_128));
    code_3 = _e88;
    let _e90 = code_3[0u];
    let _e92 = code_3[1u];
    return (_e90 - _e92);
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
    var param_129: f32;
    var lane: i32;
    var segment: f32;
    var ys: vec4<f32>;
    var param_130: f32;
    var ay_1: f32;
    var by: f32;
    var cy: f32;
    var xLo: f32;
    var param_131: f32;
    var param_132: f32;
    var param_133: f32;
    var param_134: f32;
    var param_135: f32;
    var param_136: f32;
    var xs: vec4<f32>;
    var param_137: f32;
    var xHi: f32;
    var a_8: vec2<f32>;
    var b_6: vec2<f32>;
    var c_7: vec2<f32>;
    var param_138: vec2<f32>;
    var param_139: vec2<f32>;
    var param_140: vec2<f32>;
    var param_141: f32;
    var param_142: f32;
    var param_143: f32;
    var param_144: f32;
    var dx_1: f32;
    var param_145: vec2<f32>;
    var param_146: vec2<f32>;
    var param_147: vec2<f32>;
    var param_148: f32;
    var param_149: vec2<f32>;
    var param_150: vec2<f32>;
    var param_151: vec2<f32>;
    var param_152: vec2<f32>;
    var param_153: f32;
    var param_154: f32;
    var param_155: f32;
    var sa: vec2<f32>;
    var sb: vec2<f32>;
    var sc: vec2<f32>;
    var shapeLo: f32;
    var shapeHi: f32;
    var param_156: f32;
    var param_157: f32;
    var param_158: f32;
    var shapeDx: f32;
    var param_159: vec2<f32>;
    var param_160: vec2<f32>;
    var param_161: vec2<f32>;
    var param_162: f32;
    var param_163: vec2<f32>;
    var param_164: vec2<f32>;
    var param_165: vec2<f32>;
    var param_166: vec2<f32>;
    var param_167: f32;
    var param_168: f32;
    var param_169: f32;
    var fillAlpha: f32;
    var local_17: f32;
    var param_170: f32;
    var param_171: f32;
    var param_172: f32;
    var param_173: vec2<f32>;
    var param_174: vec2<f32>;
    var param_175: vec2<f32>;
    var param_176: f32;
    var alpha_2: f32;
    var local_18: f32;
    var shapeAlpha: f32;
    var param_177: f32;
    var param_178: f32;
    var param_179: f32;
    var param_180: vec2<f32>;
    var param_181: vec2<f32>;
    var param_182: vec2<f32>;
    var param_183: f32;
    var crispInner: f32;
    var shadow: f32;
    var local_19: f32;
    var phi_1347_: bool;
    var phi_1348_: bool;
    var phi_1591_: bool;

    let _e193 = (*dpdx_3);
    let _e195 = (*dpdy_3);
    footprint = (abs(_e193) + abs(_e195));
    let _e199 = footprint[0u];
    let _e201 = footprint[1u];
    footprintMax = max(_e199, _e201);
    let _e203 = footprintMax;
    let _e204 = (*aaScale_1);
    aa_1 = max((_e203 * _e204), 0.00000000000000000001f);
    let _e208 = footprint[0u];
    let _e209 = (*aaScale_1);
    invAaX_1 = (1f / max((_e208 * _e209), 0.00000000000000000001f));
    radius_1 = 0f;
    invRadius_2 = 0f;
    innerFade = 1f;
    inner = false;
    innerBlend = false;
    blur = false;
    let _e214 = (*feather)[0u];
    if (_e214 >= 0f) {
        let _e217 = (*feather)[0u];
        let _e218 = aa_1;
        radius_1 = max(_e217, (_e218 * 0.5f));
        let _e221 = radius_1;
        invRadius_2 = (1f / _e221);
        let _e224 = (*feather)[3u];
        inner = (_e224 > 0.5f);
        let _e226 = inner;
        if _e226 {
            let _e228 = (*feather)[0u];
            blur = (_e228 > 0f);
            let _e230 = blur;
            if _e230 {
                let _e232 = (*feather)[0u];
                let _e233 = footprintMax;
                innerFade = min((_e232 / max(_e233, 0.00000000000000000001f)), 1f);
                let _e237 = innerFade;
                let _e238 = (_e237 < 1f);
                phi_1348_ = _e238;
                if _e238 {
                    let _e240 = (*feather)[1u];
                    let _e241 = (_e240 != 0f);
                    phi_1347_ = _e241;
                    if !(_e241) {
                        let _e244 = (*feather)[2u];
                        phi_1347_ = (_e244 != 0f);
                    }
                    let _e247 = phi_1347_;
                    phi_1348_ = _e247;
                }
                let _e249 = phi_1348_;
                innerBlend = _e249;
            }
        } else {
            let _e251 = (*feather)[0u];
            let _e253 = footprint[0u];
            let _e255 = footprint[1u];
            blur = (_e251 > (min(_e253, _e255) * 0.5f));
        }
    }
    let _e259 = blur;
    let _e261 = innerBlend;
    crisp = (!(_e259) || _e261);
    let _e263 = aa_1;
    let _e264 = radius_1;
    let _e266 = inner;
    if _e266 {
        let _e268 = (*shapeShift)[0u];
        local_16 = abs(_e268);
    } else {
        local_16 = 0f;
    }
    let _e270 = local_16;
    window = ((_e263 + _e264) + _e270);
    dist2_2 = 100000000000000000000f;
    winding_4 = 0f;
    crossWeight_2 = 0f;
    blurWinding = 0f;
    shapeDist2_ = 100000000000000000000f;
    shapeWinding = 0f;
    shapeCrossWeight = 0f;
    near_2 = vec2<f32>(0f, 0f);
    shapeNear = vec2<f32>(0f, 0f);
    let _e273 = (*slab)[1u];
    count = i32(_e273);
    let _e276 = (*slab)[0u];
    indexTexel = _e276;
    i_2 = 0i;
    loop {
        let _e277 = i_2;
        if (_e277 < 256i) {
            let _e279 = i_2;
            let _e280 = count;
            if (_e279 >= _e280) {
                break;
            }
            let _e282 = indexTexel;
            param_129 = _e282;
            let _e283 = fetch_u0028_f1_u003b((&param_129));
            indices = _e283;
            let _e284 = indexTexel;
            indexTexel = (_e284 + 1f);
            lane = 0i;
            loop {
                let _e286 = lane;
                if (_e286 < 4i) {
                    let _e288 = i_2;
                    let _e289 = lane;
                    let _e291 = count;
                    if ((_e288 + _e289) >= _e291) {
                        break;
                    }
                    let _e294 = (*slab)[0u];
                    let _e296 = indices[0u];
                    segment = (_e294 - _e296);
                    let _e298 = indices;
                    indices = _e298.yzwx;
                    let _e300 = segment;
                    param_130 = _e300;
                    let _e301 = fetch_u0028_f1_u003b((&param_130));
                    ys = _e301;
                    let _e303 = ys[0u];
                    let _e305 = (*p_3)[1u];
                    ay_1 = (_e303 - _e305);
                    let _e308 = ys[1u];
                    let _e310 = (*p_3)[1u];
                    by = (_e308 - _e310);
                    let _e313 = ys[2u];
                    let _e315 = (*p_3)[1u];
                    cy = (_e313 - _e315);
                    let _e318 = ys[3u];
                    let _e320 = (*p_3)[0u];
                    xLo = (_e318 - _e320);
                    let _e322 = xLo;
                    let _e323 = window;
                    if (_e322 > _e323) {
                        let _e325 = blur;
                        if _e325 {
                            let _e326 = ay_1;
                            let _e327 = invRadius_2;
                            let _e330 = cy;
                            let _e331 = invRadius_2;
                            let _e335 = blurWinding;
                            blurWinding = (_e335 + (smoothstep(-1f, 1f, (_e326 * _e327)) - smoothstep(-1f, 1f, (_e330 * _e331))));
                        }
                        let _e337 = crisp;
                        if _e337 {
                            let _e338 = ay_1;
                            param_131 = _e338;
                            let _e339 = by;
                            param_132 = _e339;
                            let _e340 = cy;
                            param_133 = _e340;
                            let _e341 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_131), (&param_132), (&param_133));
                            let _e342 = winding_4;
                            winding_4 = (_e342 + _e341);
                        }
                        let _e344 = inner;
                        if _e344 {
                            let _e345 = ay_1;
                            let _e347 = (*shapeShift)[1u];
                            let _e349 = by;
                            let _e351 = (*shapeShift)[1u];
                            let _e353 = cy;
                            let _e355 = (*shapeShift)[1u];
                            param_134 = (_e345 + _e347);
                            param_135 = (_e349 + _e351);
                            param_136 = (_e353 + _e355);
                            let _e357 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_134), (&param_135), (&param_136));
                            let _e358 = shapeWinding;
                            shapeWinding = (_e358 + _e357);
                        }
                        continue;
                    }
                    let _e360 = segment;
                    param_137 = (_e360 + 1f);
                    let _e362 = fetch_u0028_f1_u003b((&param_137));
                    xs = _e362;
                    let _e364 = xs[3u];
                    let _e366 = (*p_3)[0u];
                    xHi = (_e364 - _e366);
                    let _e368 = xHi;
                    let _e369 = window;
                    if (_e368 < -(_e369)) {
                        continue;
                    }
                    let _e373 = xs[0u];
                    let _e375 = (*p_3)[0u];
                    let _e377 = ay_1;
                    a_8 = vec2<f32>((_e373 - _e375), _e377);
                    let _e380 = xs[1u];
                    let _e382 = (*p_3)[0u];
                    let _e384 = by;
                    b_6 = vec2<f32>((_e380 - _e382), _e384);
                    let _e387 = xs[2u];
                    let _e389 = (*p_3)[0u];
                    let _e391 = cy;
                    c_7 = vec2<f32>((_e387 - _e389), _e391);
                    let _e393 = blur;
                    if _e393 {
                        let _e394 = xHi;
                        let _e395 = xLo;
                        let _e397 = a_8;
                        param_138 = _e397;
                        let _e398 = b_6;
                        param_139 = _e398;
                        let _e399 = c_7;
                        param_140 = _e399;
                        param_141 = (_e394 - _e395);
                        let _e400 = radius_1;
                        param_142 = _e400;
                        let _e401 = invRadius_2;
                        param_143 = _e401;
                        let _e402 = blurWinding;
                        param_144 = _e402;
                        blurSegment_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b_f1_u003b((&param_138), (&param_139), (&param_140), (&param_141), (&param_142), (&param_143), (&param_144));
                        let _e403 = param_144;
                        blurWinding = _e403;
                    }
                    let _e404 = crisp;
                    phi_1591_ = _e404;
                    if _e404 {
                        let _e405 = xHi;
                        let _e406 = aa_1;
                        phi_1591_ = (_e405 >= -(_e406));
                    }
                    let _e410 = phi_1591_;
                    if _e410 {
                        if true {
                            let _e411 = xLo;
                            let _e412 = xHi;
                            dx_1 = max(max(_e411, -(_e412)), 0f);
                            let _e416 = dx_1;
                            let _e417 = dx_1;
                            let _e419 = dist2_2;
                            if ((_e416 * _e417) < _e419) {
                                let _e421 = a_8;
                                param_145 = _e421;
                                let _e422 = b_6;
                                param_146 = _e422;
                                let _e423 = c_7;
                                param_147 = _e423;
                                let _e424 = dist2_2;
                                param_148 = _e424;
                                let _e425 = near_2;
                                param_149 = _e425;
                                nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b((&param_145), (&param_146), (&param_147), (&param_148), (&param_149));
                                let _e426 = param_148;
                                dist2_2 = _e426;
                                let _e427 = param_149;
                                near_2 = _e427;
                            }
                        }
                        let _e428 = a_8;
                        param_150 = _e428;
                        let _e429 = b_6;
                        param_151 = _e429;
                        let _e430 = c_7;
                        param_152 = _e430;
                        let _e431 = invAaX_1;
                        param_153 = _e431;
                        let _e432 = winding_4;
                        param_154 = _e432;
                        let _e433 = crossWeight_2;
                        param_155 = _e433;
                        crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b((&param_150), (&param_151), (&param_152), (&param_153), (&param_154), (&param_155));
                        let _e434 = param_154;
                        winding_4 = _e434;
                        let _e435 = param_155;
                        crossWeight_2 = _e435;
                    }
                    let _e436 = inner;
                    if _e436 {
                        let _e437 = a_8;
                        let _e438 = (*shapeShift);
                        sa = (_e437 + _e438);
                        let _e440 = b_6;
                        let _e441 = (*shapeShift);
                        sb = (_e440 + _e441);
                        let _e443 = c_7;
                        let _e444 = (*shapeShift);
                        sc = (_e443 + _e444);
                        let _e446 = xLo;
                        let _e448 = (*shapeShift)[0u];
                        shapeLo = (_e446 + _e448);
                        let _e450 = xHi;
                        let _e452 = (*shapeShift)[0u];
                        shapeHi = (_e450 + _e452);
                        let _e454 = shapeLo;
                        let _e455 = aa_1;
                        if (_e454 > _e455) {
                            let _e458 = sa[1u];
                            param_156 = _e458;
                            let _e460 = sb[1u];
                            param_157 = _e460;
                            let _e462 = sc[1u];
                            param_158 = _e462;
                            let _e463 = wholeCrossings_u0028_f1_u003b_f1_u003b_f1_u003b((&param_156), (&param_157), (&param_158));
                            let _e464 = shapeWinding;
                            shapeWinding = (_e464 + _e463);
                        } else {
                            let _e466 = shapeHi;
                            let _e467 = aa_1;
                            if (_e466 >= -(_e467)) {
                                if true {
                                    let _e470 = shapeLo;
                                    let _e471 = shapeHi;
                                    shapeDx = max(max(_e470, -(_e471)), 0f);
                                    let _e475 = shapeDx;
                                    let _e476 = shapeDx;
                                    let _e478 = shapeDist2_;
                                    if ((_e475 * _e476) < _e478) {
                                        let _e480 = sa;
                                        param_159 = _e480;
                                        let _e481 = sb;
                                        param_160 = _e481;
                                        let _e482 = sc;
                                        param_161 = _e482;
                                        let _e483 = shapeDist2_;
                                        param_162 = _e483;
                                        let _e484 = shapeNear;
                                        param_163 = _e484;
                                        nearest_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf2_u003b((&param_159), (&param_160), (&param_161), (&param_162), (&param_163));
                                        let _e485 = param_162;
                                        shapeDist2_ = _e485;
                                        let _e486 = param_163;
                                        shapeNear = _e486;
                                    }
                                }
                                let _e487 = sa;
                                param_164 = _e487;
                                let _e488 = sb;
                                param_165 = _e488;
                                let _e489 = sc;
                                param_166 = _e489;
                                let _e490 = invAaX_1;
                                param_167 = _e490;
                                let _e491 = shapeWinding;
                                param_168 = _e491;
                                let _e492 = shapeCrossWeight;
                                param_169 = _e492;
                                crossings_u0028_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_f1_u003b_f1_u003b((&param_164), (&param_165), (&param_166), (&param_167), (&param_168), (&param_169));
                                let _e493 = param_168;
                                shapeWinding = _e493;
                                let _e494 = param_169;
                                shapeCrossWeight = _e494;
                            }
                        }
                    }
                    continue;
                } else {
                    break;
                }
                continuing {
                    let _e495 = lane;
                    lane = (_e495 + 1i);
                }
            }
            continue;
        } else {
            break;
        }
        continuing {
            let _e497 = i_2;
            i_2 = (_e497 + 4i);
        }
    }
    let _e499 = crisp;
    if _e499 {
        let _e500 = winding_4;
        param_170 = _e500;
        let _e501 = crossWeight_2;
        param_171 = _e501;
        let _e502 = dist2_2;
        param_172 = _e502;
        let _e503 = near_2;
        param_173 = _e503;
        let _e504 = (*dpdx_3);
        param_174 = _e504;
        let _e505 = (*dpdy_3);
        param_175 = _e505;
        let _e506 = (*aaScale_1);
        param_176 = _e506;
        let _e507 = crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b((&param_170), (&param_171), (&param_172), (&param_173), (&param_174), (&param_175), (&param_176));
        local_17 = _e507;
    } else {
        local_17 = 0f;
    }
    let _e508 = local_17;
    fillAlpha = _e508;
    let _e509 = blur;
    if _e509 {
        let _e510 = blurWinding;
        local_18 = min(abs(_e510), 1f);
    } else {
        let _e513 = fillAlpha;
        local_18 = _e513;
    }
    let _e514 = local_18;
    alpha_2 = _e514;
    let _e515 = inner;
    if !(_e515) {
        let _e517 = alpha_2;
        return _e517;
    }
    let _e518 = shapeWinding;
    param_177 = _e518;
    let _e519 = shapeCrossWeight;
    param_178 = _e519;
    let _e520 = shapeDist2_;
    param_179 = _e520;
    let _e521 = shapeNear;
    param_180 = _e521;
    let _e522 = (*dpdx_3);
    param_181 = _e522;
    let _e523 = (*dpdy_3);
    param_182 = _e523;
    let _e524 = (*aaScale_1);
    param_183 = _e524;
    let _e525 = crispAlpha_u0028_f1_u003b_f1_u003b_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b((&param_177), (&param_178), (&param_179), (&param_180), (&param_181), (&param_182), (&param_183));
    shapeAlpha = _e525;
    let _e526 = shapeAlpha;
    let _e527 = fillAlpha;
    crispInner = max((_e526 - _e527), 0f);
    let _e530 = blur;
    if !(_e530) {
        let _e532 = crispInner;
        return _e532;
    }
    let _e533 = alpha_2;
    let _e535 = shapeAlpha;
    shadow = ((1f - _e533) * _e535);
    let _e537 = innerBlend;
    if _e537 {
        let _e538 = crispInner;
        let _e539 = shadow;
        let _e540 = innerFade;
        local_19 = mix(_e538, _e539, _e540);
    } else {
        let _e542 = shadow;
        let _e543 = innerFade;
        local_19 = (_e542 * _e543);
    }
    let _e545 = local_19;
    return _e545;
}

fn shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b(slab_1: ptr<function, vec4<f32>>, dpdx_4: ptr<function, vec2<f32>>, dpdy_4: ptr<function, vec2<f32>>, covered: ptr<function, bool>, gradient_2: ptr<function, bool>, polygonRecord: ptr<function, f32>) -> vec4<f32> {
    var paintRecord: f32;
    var featherRecord: f32;
    var aaScale_2: f32;
    var dark: bool;
    var appearance: vec4<f32>;
    var param_184: f32;
    var polygonBits: f32;
    var feather_1: vec4<f32>;
    var local_20: vec4<f32>;
    var param_185: f32;
    var p_4: vec2<f32>;
    var alpha_3: f32;
    var param_186: vec4<f32>;
    var param_187: vec2<f32>;
    var param_188: vec2<f32>;
    var param_189: vec2<f32>;
    var param_190: vec2<f32>;
    var param_191: f32;
    var param_192: vec4<f32>;
    var color_9: vec4<f32>;
    var param_193: f32;
    var keep: f32;
    var param_194: vec4<f32>;
    var paintColor: vec4<f32>;
    var local_21: vec4<f32>;
    var param_195: f32;
    var param_196: vec2<f32>;
    var param_197: vec2<f32>;
    var param_198: vec2<f32>;
    var param_199: bool;
    var darkColor: vec4<f32>;
    var param_200: f32;
    var style: vec4<f32>;
    var param_201: f32;
    var param_202: vec3<f32>;
    var param_203: f32;
    var param_204: vec3<f32>;
    var param_205: f32;
    var param_206: vec2<f32>;

    paintRecord = -1f;
    featherRecord = -1f;
    aaScale_2 = 1f;
    dark = false;
    (*gradient_2) = false;
    (*polygonRecord) = -1f;
    let _e124 = (*slab_1)[3u];
    if (_e124 >= 0f) {
        let _e127 = (*slab_1)[3u];
        if (_e127 <= 1f) {
            let _e130 = (*slab_1)[3u];
            aaScale_2 = _e130;
        } else {
            let _e132 = (*slab_1)[3u];
            paintRecord = (_e132 - 2f);
        }
    } else {
        let _e135 = (*slab_1)[3u];
        if (_e135 <= -2f) {
            let _e138 = (*slab_1)[3u];
            featherRecord = (-(_e138) - 2f);
        } else {
            let _e142 = (*slab_1)[2u];
            param_184 = (_e142 + 1f);
            let _e144 = fetch_u0028_f1_u003b((&param_184));
            appearance = _e144;
            let _e146 = appearance[0u];
            paintRecord = _e146;
            let _e148 = appearance[1u];
            featherRecord = _e148;
            let _e150 = appearance[2u];
            aaScale_2 = _e150;
            let _e152 = appearance[3u];
            polygonBits = floor((_e152 * 0.5f));
            let _e156 = appearance[3u];
            let _e157 = polygonBits;
            dark = ((_e156 - (_e157 * 2f)) > 0.5f);
            let _e161 = polygonBits;
            (*polygonRecord) = (_e161 - 1f);
        }
    }
    let _e163 = featherRecord;
    if (_e163 >= 0f) {
        let _e165 = featherRecord;
        param_185 = _e165;
        let _e166 = fetch_u0028_f1_u003b((&param_185));
        local_20 = _e166;
    } else {
        local_20 = vec4<f32>(-1f, 0f, 0f, 0f);
    }
    let _e167 = local_20;
    feather_1 = _e167;
    let _e168 = v_local_1;
    let _e169 = feather_1;
    p_4 = (_e168 - _e169.yz);
    let _e172 = p_4;
    let _e173 = v_local_1;
    let _e175 = (*slab_1);
    param_186 = _e175;
    let _e176 = p_4;
    param_187 = _e176;
    param_188 = (_e172 - _e173);
    let _e177 = (*dpdx_4);
    param_189 = _e177;
    let _e178 = (*dpdy_4);
    param_190 = _e178;
    let _e179 = aaScale_2;
    param_191 = _e179;
    let _e180 = feather_1;
    param_192 = _e180;
    let _e181 = coverage_u0028_vf4_u003b_vf2_u003b_vf2_u003b_vf2_u003b_vf2_u003b_f1_u003b_vf4_u003b((&param_186), (&param_187), (&param_188), (&param_189), (&param_190), (&param_191), (&param_192));
    alpha_3 = _e181;
    let _e182 = alpha_3;
    (*covered) = (_e182 > 0f);
    let _e184 = (*covered);
    if !(_e184) {
        return vec4<f32>(0f, 0f, 0f, 0f);
    }
    let _e187 = (*slab_1)[2u];
    param_193 = _e187;
    let _e188 = fetch_u0028_f1_u003b((&param_193));
    color_9 = _e188;
    let _e189 = color_9;
    param_194 = _e189;
    let _e190 = lightRecord_u0028_vf4_u003b((&param_194));
    let _e191 = param_194;
    color_9 = _e191;
    keep = _e190;
    let _e192 = paintRecord;
    if (_e192 >= 0f) {
        let _e194 = paintRecord;
        param_195 = _e194;
        let _e195 = p_4;
        param_196 = _e195;
        let _e196 = (*dpdx_4);
        param_197 = _e196;
        let _e197 = (*dpdy_4);
        param_198 = _e197;
        let _e198 = (*gradient_2);
        param_199 = _e198;
        let _e199 = paint_u0028_f1_u003b_vf2_u003b_vf2_u003b_vf2_u003b_b1_u003b((&param_195), (&param_196), (&param_197), (&param_198), (&param_199));
        let _e200 = param_199;
        (*gradient_2) = _e200;
        local_21 = _e199;
    } else {
        local_21 = vec4<f32>(1f, 1f, 1f, 1f);
    }
    let _e201 = local_21;
    paintColor = _e201;
    let _e202 = dark;
    if _e202 {
        let _e204 = (*slab_1)[2u];
        param_200 = (_e204 + 2f);
        let _e206 = fetch_u0028_f1_u003b((&param_200));
        darkColor = _e206;
        let _e208 = (*slab_1)[2u];
        param_201 = (_e208 + 3f);
        let _e210 = fetch_u0028_f1_u003b((&param_201));
        style = _e210;
        let _e211 = darkColor;
        param_202 = _e211.xyz;
        let _e214 = color_9[3u];
        param_203 = _e214;
        let _e215 = spineLinearPma_u0028_vf3_u003b_f1_u003b((&param_202), (&param_203));
        darkColor[0u] = _e215.x;
        darkColor[1u] = _e215.y;
        darkColor[2u] = _e215.z;
        let _e222 = style;
        param_204 = _e222.xyz;
        let _e225 = style[3u];
        param_205 = _e225;
        let _e226 = spineLinearPma_u0028_vf3_u003b_f1_u003b((&param_204), (&param_205));
        style[0u] = _e226.x;
        style[1u] = _e226.y;
        style[2u] = _e226.z;
        let _e233 = style;
        let _e234 = paintColor;
        paintColor = (_e234 * _e233);
        let _e236 = darkColor;
        let _e239 = paintColor[3u];
        let _e240 = paintColor;
        let _e245 = color_9;
        let _e247 = paintColor;
        let _e250 = ((_e236.xyz * (vec3(_e239) - _e240.xyz)) + (_e245.xyz * _e247.xyz));
        let _e252 = paintColor[3u];
        let _e254 = color_9[3u];
        color_9 = vec4<f32>(_e250.x, _e250.y, _e250.z, (_e252 * _e254));
    } else {
        let _e260 = paintColor;
        let _e261 = color_9;
        color_9 = (_e261 * _e260);
    }
    let _e263 = keep;
    let _e265 = color_9[3u];
    color_9[3u] = (_e265 * _e263);
    let _e268 = alpha_3;
    if (false && (_e268 < 1f)) {
        let _e271 = alpha_3;
        let _e272 = gl_FragCoord_1;
        param_206 = _e272.xy;
        let _e274 = dither_u0028_vf2_u003b((&param_206));
        alpha_3 = clamp((_e271 + (_e274 * 0.003921569f)), 0f, 1f);
    }
    let _e278 = color_9;
    let _e279 = alpha_3;
    return (_e278 * _e279);
}

fn featherColor_u0028_vf4_u003b(slab_2: ptr<function, vec4<f32>>) -> vec4<f32> {
    var mapping_1: vec4<f32>;
    var param_207: f32;
    var color_10: vec4<f32>;
    var param_208: f32;
    var keep_1: f32;
    var param_209: vec4<f32>;
    var param_210: vec2<f32>;
    var param_211: f32;

    let _e88 = (*slab_2)[0u];
    param_207 = _e88;
    let _e89 = fetch_u0028_f1_u003b((&param_207));
    mapping_1 = _e89;
    let _e91 = (*slab_2)[0u];
    param_208 = (_e91 + 2f);
    let _e93 = fetch_u0028_f1_u003b((&param_208));
    color_10 = _e93;
    let _e94 = color_10;
    param_209 = _e94;
    let _e95 = lightRecord_u0028_vf4_u003b((&param_209));
    let _e96 = param_209;
    color_10 = _e96;
    keep_1 = _e95;
    let _e97 = keep_1;
    let _e99 = color_10[3u];
    color_10[3u] = (_e99 * _e97);
    let _e102 = color_10;
    let _e103 = window_u0028_();
    let _e104 = mapping_1;
    let _e107 = mapping_1;
    param_210 = ((_e103 * _e104.xy) + _e107.zw);
    let _e110 = sample0_u0028_s21_u003b_vf2_u003b(u_feather_image, u_feather_sampler, (&param_210));
    let _e113 = (*slab_2)[2u];
    param_211 = _e113;
    let _e114 = clipSample_u0028_f1_u003b((&param_211));
    return (_e102 * (_e110.x * _e114));
}

fn main_1() {
    var dpdx_5: vec2<f32>;
    var dpdy_5: vec2<f32>;
    var slabTexel: f32;
    var slab_3: vec4<f32>;
    var param_212: f32;
    var color_11: vec4<f32>;
    var param_213: vec4<f32>;
    var covered_1: bool;
    var gradient_3: bool;
    var polygonRecord_1: f32;
    var param_214: vec4<f32>;
    var param_215: vec2<f32>;
    var param_216: vec2<f32>;
    var param_217: bool;
    var param_218: bool;
    var param_219: f32;
    var param_220: vec4<f32>;
    var param_221: vec4<f32>;
    var param_222: vec4<f32>;
    var color_12: vec4<f32>;
    var param_223: vec4<f32>;
    var param_224: vec2<f32>;
    var param_225: vec2<f32>;
    var param_226: bool;
    var param_227: bool;
    var param_228: f32;
    var param_229: vec4<f32>;
    var param_230: f32;
    var param_231: vec2<f32>;
    var param_232: f32;
    var param_233: vec4<f32>;
    var phi_3168_: bool;

    let _e109 = v_local_1;
    let _e110 = dpdx(_e109);
    dpdx_5 = _e110;
    let _e111 = v_local_1;
    let _e112 = dpdy(_e111);
    dpdy_5 = _e112;
    let _e113 = v_slab_1;
    slabTexel = _e113;
    let _e114 = slabTexel;
    param_212 = _e114;
    let _e115 = fetch_u0028_f1_u003b((&param_212));
    slab_3 = _e115;
    let _e118 = unnamed.u_flags[2u];
    if (_e118 != 0f) {
        let _e121 = slab_3[1u];
        if (_e121 < 0f) {
            let _e123 = slab_3;
            param_213 = _e123;
            let _e124 = featherColor_u0028_vf4_u003b((&param_213));
            color_11 = _e124;
        } else {
            let _e125 = slab_3;
            param_214 = _e125;
            let _e126 = dpdx_5;
            param_215 = _e126;
            let _e127 = dpdy_5;
            param_216 = _e127;
            let _e128 = shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b((&param_214), (&param_215), (&param_216), (&param_217), (&param_218), (&param_219));
            let _e129 = param_217;
            covered_1 = _e129;
            let _e130 = param_218;
            gradient_3 = _e130;
            let _e131 = param_219;
            polygonRecord_1 = _e131;
            color_11 = _e128;
        }
        let _e132 = color_11;
        param_220 = _e132;
        let _e133 = coverageOutput_u0028_vf4_u003b((&param_220));
        fragColor = _e133;
        return;
    }
    let _e135 = slab_3[1u];
    if (_e135 < 0f) {
        let _e137 = slab_3;
        param_221 = _e137;
        let _e138 = featherColor_u0028_vf4_u003b((&param_221));
        fragColor = _e138;
        let _e139 = fragColor;
        param_222 = _e139;
        let _e140 = preblendOutput_u0028_vf4_u003b((&param_222));
        fragColor = _e140;
        return;
    }
    let _e141 = slab_3;
    param_223 = _e141;
    let _e142 = dpdx_5;
    param_224 = _e142;
    let _e143 = dpdy_5;
    param_225 = _e143;
    let _e144 = shapeColor_u0028_vf4_u003b_vf2_u003b_vf2_u003b_b1_u003b_b1_u003b_f1_u003b((&param_223), (&param_224), (&param_225), (&param_226), (&param_227), (&param_228));
    let _e145 = param_226;
    covered_1 = _e145;
    let _e146 = param_227;
    gradient_3 = _e146;
    let _e147 = param_228;
    polygonRecord_1 = _e147;
    color_12 = _e144;
    let _e148 = covered_1;
    if !(_e148) {
        param_229 = vec4<f32>(0f, 0f, 0f, 0f);
        let _e152 = unnamed.u_flags[1u];
        param_230 = _e152;
        let _e153 = spinePreblend_u0028_vf4_u003b_f1_u003b((&param_229), (&param_230));
        fragColor = _e153;
        return;
    }
    let _e154 = gradient_3;
    let _e155 = (true && _e154);
    phi_3168_ = _e155;
    if _e155 {
        let _e157 = color_12[3u];
        phi_3168_ = (_e157 > 0.99607843f);
    }
    let _e160 = phi_3168_;
    if _e160 {
        let _e161 = color_12;
        let _e163 = gl_FragCoord_1;
        param_231 = (_e163.xy + vec2<f32>(0f, 0f));
        let _e166 = dither_u0028_vf2_u003b((&param_231));
        let _e172 = clamp((_e161.xyz + vec3((_e166 * 0.003921569f))), vec3(0f), vec3(1f));
        color_12[0u] = _e172.x;
        color_12[1u] = _e172.y;
        color_12[2u] = _e172.z;
    }
    let _e179 = color_12;
    let _e180 = polygonRecord_1;
    param_232 = _e180;
    let _e181 = clipSample_u0028_f1_u003b((&param_232));
    fragColor = (_e179 * _e181);
    let _e183 = fragColor;
    param_233 = _e183;
    let _e184 = preblendOutput_u0028_vf4_u003b((&param_233));
    fragColor = _e184;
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
