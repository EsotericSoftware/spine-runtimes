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

@group(0) @binding(0) 
var<uniform> unnamed: Uniforms;
@group(0) @binding(2) 
var u_texture_sampler: sampler;
@group(0) @binding(1) 
var u_texture_image: texture_2d<f32>;
var<private> v_textureCoords_1: vec2<f32>;
var<private> v_light_1: vec4<f32>;
var<private> fragColor: vec4<f32>;
var<private> v_dark_1: vec4<f32>;

fn spineSrgb_u0028_vf3_u003b(c: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e28 = (*c);
    return max(((pow(_e28, vec3<f32>(0.41666666f, 0.41666666f, 0.41666666f)) * 1.055f) - vec3(0.055f)), vec3(0f));
}

fn spineSrgbPma_u0028_vf4_u003b(color: ptr<function, vec4<f32>>) -> vec4<f32> {
    var local: vec4<f32>;
    var param: vec3<f32>;
    var param_1: vec3<f32>;

    let _e32 = (*color)[3u];
    if (_e32 > 0f) {
        let _e34 = (*color);
        let _e37 = (*color)[3u];
        param = min((_e34.xyz / vec3(_e37)), vec3(1f));
        let _e42 = spineSrgb_u0028_vf3_u003b((&param));
        let _e44 = (*color)[3u];
        let _e45 = (_e42 * _e44);
        let _e47 = (*color)[3u];
        local = vec4<f32>(_e45.x, _e45.y, _e45.z, _e47);
    } else {
        let _e52 = (*color);
        param_1 = _e52.xyz;
        let _e54 = spineSrgb_u0028_vf3_u003b((&param_1));
        local = vec4<f32>(_e54.x, _e54.y, _e54.z, 0f);
    }
    let _e59 = local;
    return _e59;
}

fn spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b(textureColor: ptr<function, vec4<f32>>, light: ptr<function, vec4<f32>>, dark: ptr<function, vec4<f32>>, pmaMode: ptr<function, f32>) -> vec4<f32> {
    let _e31 = (*pmaMode);
    if (_e31 > 1.5f) {
        let _e34 = (*textureColor)[3u];
        let _e35 = (*textureColor);
        let _e37 = (_e35.xyz * _e34);
        (*textureColor)[0u] = _e37.x;
        (*textureColor)[1u] = _e37.y;
        (*textureColor)[2u] = _e37.z;
    }
    let _e45 = (*textureColor)[3u];
    let _e47 = (*pmaMode);
    let _e51 = (*textureColor);
    let _e55 = (*dark);
    let _e58 = (*textureColor);
    let _e60 = (*light);
    let _e63 = (((vec3((((_e45 - 1f) * min(_e47, 1f)) + 1f)) - _e51.xyz) * _e55.xyz) + (_e58.xyz * _e60.xyz));
    let _e65 = (*textureColor)[3u];
    let _e67 = (*light)[3u];
    return vec4<f32>(_e63.x, _e63.y, _e63.z, (_e65 * _e67));
}

fn clipRemap_u0028_f1_u003b_f1_u003b(c_1: ptr<function, f32>, perPixel: ptr<function, f32>) -> f32 {
    let _e29 = (*c_1);
    let _e32 = unnamed.u_clipMap[0u];
    let _e36 = unnamed.u_clipMap[1u];
    let _e37 = (*perPixel);
    let _e38 = (*c_1);
    let _e39 = (*c_1);
    return clamp((((_e29 - _e32) / max(_e36, min(_e37, (2f * min(_e38, (1f - _e39)))))) + 0.5f), 0f, 1f);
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
    var param_2: f32;
    var param_3: f32;
    var full: f32;
    var param_4: f32;
    var param_5: f32;
    var background: f32;
    var range: f32;
    var param_6: f32;
    var param_7: f32;
    var a: f32;
    var local_2: f32;

    let _e50 = unnamed.u_clipMap[3u];
    inverse = ((_e50 - (floor((_e50 / 2f)) * 2f)) > 0.5f);
    let _e56 = inverse;
    none = select(0f, 1f, _e56);
    let _e58 = inverse;
    if _e58 {
        let _e59 = (*alpha);
        let _e60 = (*value);
        local_1 = (_e59 - _e60);
    } else {
        let _e62 = (*value);
        local_1 = _e62;
    }
    let _e63 = local_1;
    let _e64 = (*alpha);
    let _e66 = none;
    let _e67 = none;
    c_2 = (vec2(_e63) + (vec2<f32>(_e66, (1f - _e67)) * (1f - _e64)));
    let _e73 = c_2;
    let _e74 = dpdx(_e73);
    dx = _e74;
    let _e75 = c_2;
    let _e76 = dpdy(_e75);
    dy = _e76;
    let _e77 = dx;
    let _e78 = dx;
    let _e80 = dy;
    let _e81 = dy;
    perPixel_1 = sqrt(((_e77 * _e78) + (_e80 * _e81)));
    let _e86 = c_2[0u];
    param_2 = _e86;
    let _e88 = perPixel_1[0u];
    param_3 = _e88;
    let _e89 = clipRemap_u0028_f1_u003b_f1_u003b((&param_2), (&param_3));
    over = _e89;
    let _e91 = c_2[1u];
    param_4 = _e91;
    let _e93 = perPixel_1[1u];
    param_5 = _e93;
    let _e94 = clipRemap_u0028_f1_u003b_f1_u003b((&param_4), (&param_5));
    full = _e94;
    let _e97 = unnamed.u_clipMap[2u];
    background = _e97;
    let _e98 = none;
    param_6 = (1f - _e98);
    param_7 = 0f;
    let _e100 = clipRemap_u0028_f1_u003b_f1_u003b((&param_6), (&param_7));
    let _e101 = background;
    range = (_e100 - _e101);
    let _e103 = range;
    if (_e103 != 0f) {
        let _e105 = full;
        let _e106 = over;
        let _e108 = range;
        local_2 = min((1f - ((_e105 - _e106) / _e108)), 1f);
    } else {
        local_2 = 0f;
    }
    let _e112 = local_2;
    a = _e112;
    let _e113 = over;
    let _e114 = a;
    let _e116 = background;
    let _e119 = vec3((_e113 - ((1f - _e114) * _e116)));
    let _e120 = a;
    return vec4<f32>(_e119.x, _e119.y, _e119.z, _e120);
}

fn main_1() {
    var texel: vec4<f32>;
    var alpha_1: f32;
    var local_3: vec4<f32>;
    var param_8: f32;
    var param_9: f32;
    var color_1: vec4<f32>;
    var param_10: vec4<f32>;
    var param_11: vec4<f32>;
    var param_12: vec4<f32>;
    var param_13: f32;
    var param_14: vec4<f32>;
    var luminance: f32;
    var param_15: f32;
    var param_16: f32;
    var local_4: f32;

    let _e42 = v_textureCoords_1;
    let _e43 = textureSample(u_texture_image, u_texture_sampler, _e42);
    texel = _e43;
    let _e46 = unnamed.u_clipMap[3u];
    if (_e46 < 1.5f) {
        let _e49 = texel[3u];
        let _e51 = v_light_1[3u];
        alpha_1 = (_e49 * _e51);
        let _e55 = unnamed.u_clipMap[1u];
        if (_e55 > 0f) {
            let _e57 = alpha_1;
            param_8 = _e57;
            let _e58 = alpha_1;
            param_9 = _e58;
            let _e59 = remapSource_u0028_f1_u003b_f1_u003b((&param_8), (&param_9));
            local_3 = _e59;
        } else {
            let _e60 = alpha_1;
            local_3 = vec4(_e60);
        }
        let _e62 = local_3;
        fragColor = _e62;
        return;
    }
    let _e63 = texel;
    param_10 = _e63;
    let _e64 = v_light_1;
    param_11 = _e64;
    let _e65 = v_dark_1;
    param_12 = _e65;
    let _e68 = unnamed.u_flags[0u];
    param_13 = _e68;
    let _e69 = spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b((&param_10), (&param_11), (&param_12), (&param_13));
    color_1 = _e69;
    let _e70 = color_1;
    param_14 = _e70;
    let _e71 = spineSrgbPma_u0028_vf4_u003b((&param_14));
    color_1 = _e71;
    let _e72 = color_1;
    luminance = dot(_e72.xyz, vec3<f32>(0.2125f, 0.7154f, 0.0721f));
    let _e77 = unnamed.u_clipMap[1u];
    if (_e77 > 0f) {
        let _e79 = luminance;
        param_15 = _e79;
        let _e81 = color_1[3u];
        param_16 = _e81;
        let _e82 = remapSource_u0028_f1_u003b_f1_u003b((&param_15), (&param_16));
        fragColor = _e82;
    } else {
        let _e85 = unnamed.u_clipMap[3u];
        if (_e85 > 2.5f) {
            let _e88 = color_1[3u];
            let _e89 = luminance;
            local_4 = (_e88 - _e89);
        } else {
            let _e91 = luminance;
            local_4 = _e91;
        }
        let _e92 = local_4;
        let _e93 = vec3(_e92);
        let _e95 = color_1[3u];
        fragColor = vec4<f32>(_e93.x, _e93.y, _e93.z, _e95);
    }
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
