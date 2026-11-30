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

fn spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b(textureColor: ptr<function, vec4<f32>>, light: ptr<function, vec4<f32>>, dark: ptr<function, vec4<f32>>, pmaMode: ptr<function, f32>) -> vec4<f32> {
    let _e27 = (*pmaMode);
    if (_e27 > 1.5f) {
        let _e30 = (*textureColor)[3u];
        let _e31 = (*textureColor);
        let _e33 = (_e31.xyz * _e30);
        (*textureColor)[0u] = _e33.x;
        (*textureColor)[1u] = _e33.y;
        (*textureColor)[2u] = _e33.z;
    }
    let _e41 = (*textureColor)[3u];
    let _e43 = (*pmaMode);
    let _e47 = (*textureColor);
    let _e51 = (*dark);
    let _e54 = (*textureColor);
    let _e56 = (*light);
    let _e59 = (((vec3((((_e41 - 1f) * min(_e43, 1f)) + 1f)) - _e47.xyz) * _e51.xyz) + (_e54.xyz * _e56.xyz));
    let _e61 = (*textureColor)[3u];
    let _e63 = (*light)[3u];
    return vec4<f32>(_e59.x, _e59.y, _e59.z, (_e61 * _e63));
}

fn clipRemap_u0028_f1_u003b_f1_u003b(c: ptr<function, f32>, perPixel: ptr<function, f32>) -> f32 {
    let _e25 = (*c);
    let _e28 = unnamed.u_clipMap[0u];
    let _e32 = unnamed.u_clipMap[1u];
    let _e33 = (*perPixel);
    let _e34 = (*c);
    let _e35 = (*c);
    return clamp((((_e25 - _e28) / max(_e32, min(_e33, (2f * min(_e34, (1f - _e35)))))) + 0.5f), 0f, 1f);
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
    var param: f32;
    var param_1: f32;
    var full: f32;
    var param_2: f32;
    var param_3: f32;
    var background: f32;
    var range: f32;
    var param_4: f32;
    var param_5: f32;
    var a: f32;
    var local_1: f32;

    let _e46 = unnamed.u_clipMap[3u];
    inverse = ((_e46 - (floor((_e46 / 2f)) * 2f)) > 0.5f);
    let _e52 = inverse;
    none = select(0f, 1f, _e52);
    let _e54 = inverse;
    if _e54 {
        let _e55 = (*alpha);
        let _e56 = (*value);
        local = (_e55 - _e56);
    } else {
        let _e58 = (*value);
        local = _e58;
    }
    let _e59 = local;
    let _e60 = (*alpha);
    let _e62 = none;
    let _e63 = none;
    c_1 = (vec2(_e59) + (vec2<f32>(_e62, (1f - _e63)) * (1f - _e60)));
    let _e69 = c_1;
    let _e70 = dpdx(_e69);
    dx = _e70;
    let _e71 = c_1;
    let _e72 = dpdy(_e71);
    dy = _e72;
    let _e73 = dx;
    let _e74 = dx;
    let _e76 = dy;
    let _e77 = dy;
    perPixel_1 = sqrt(((_e73 * _e74) + (_e76 * _e77)));
    let _e82 = c_1[0u];
    param = _e82;
    let _e84 = perPixel_1[0u];
    param_1 = _e84;
    let _e85 = clipRemap_u0028_f1_u003b_f1_u003b((&param), (&param_1));
    over = _e85;
    let _e87 = c_1[1u];
    param_2 = _e87;
    let _e89 = perPixel_1[1u];
    param_3 = _e89;
    let _e90 = clipRemap_u0028_f1_u003b_f1_u003b((&param_2), (&param_3));
    full = _e90;
    let _e93 = unnamed.u_clipMap[2u];
    background = _e93;
    let _e94 = none;
    param_4 = (1f - _e94);
    param_5 = 0f;
    let _e96 = clipRemap_u0028_f1_u003b_f1_u003b((&param_4), (&param_5));
    let _e97 = background;
    range = (_e96 - _e97);
    let _e99 = range;
    if (_e99 != 0f) {
        let _e101 = full;
        let _e102 = over;
        let _e104 = range;
        local_1 = min((1f - ((_e101 - _e102) / _e104)), 1f);
    } else {
        local_1 = 0f;
    }
    let _e108 = local_1;
    a = _e108;
    let _e109 = over;
    let _e110 = a;
    let _e112 = background;
    let _e115 = vec3((_e109 - ((1f - _e110) * _e112)));
    let _e116 = a;
    return vec4<f32>(_e115.x, _e115.y, _e115.z, _e116);
}

fn main_1() {
    var texel: vec4<f32>;
    var alpha_1: f32;
    var local_2: vec4<f32>;
    var param_6: f32;
    var param_7: f32;
    var color: vec4<f32>;
    var param_8: vec4<f32>;
    var param_9: vec4<f32>;
    var param_10: vec4<f32>;
    var param_11: f32;
    var luminance: f32;
    var param_12: f32;
    var param_13: f32;
    var local_3: f32;

    let _e37 = v_textureCoords_1;
    let _e38 = textureSample(u_texture_image, u_texture_sampler, _e37);
    texel = _e38;
    let _e41 = unnamed.u_clipMap[3u];
    if (_e41 < 1.5f) {
        let _e44 = texel[3u];
        let _e46 = v_light_1[3u];
        alpha_1 = (_e44 * _e46);
        let _e50 = unnamed.u_clipMap[1u];
        if (_e50 > 0f) {
            let _e52 = alpha_1;
            param_6 = _e52;
            let _e53 = alpha_1;
            param_7 = _e53;
            let _e54 = remapSource_u0028_f1_u003b_f1_u003b((&param_6), (&param_7));
            local_2 = _e54;
        } else {
            let _e55 = alpha_1;
            local_2 = vec4(_e55);
        }
        let _e57 = local_2;
        fragColor = _e57;
        return;
    }
    let _e58 = texel;
    param_8 = _e58;
    let _e59 = v_light_1;
    param_9 = _e59;
    let _e60 = v_dark_1;
    param_10 = _e60;
    let _e63 = unnamed.u_flags[0u];
    param_11 = _e63;
    let _e64 = spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b((&param_8), (&param_9), (&param_10), (&param_11));
    color = _e64;
    let _e65 = color;
    luminance = dot(_e65.xyz, vec3<f32>(0.2125f, 0.7154f, 0.0721f));
    let _e70 = unnamed.u_clipMap[1u];
    if (_e70 > 0f) {
        let _e72 = luminance;
        param_12 = _e72;
        let _e74 = color[3u];
        param_13 = _e74;
        let _e75 = remapSource_u0028_f1_u003b_f1_u003b((&param_12), (&param_13));
        fragColor = _e75;
    } else {
        let _e78 = unnamed.u_clipMap[3u];
        if (_e78 > 2.5f) {
            let _e81 = color[3u];
            let _e82 = luminance;
            local_3 = (_e81 - _e82);
        } else {
            let _e84 = luminance;
            local_3 = _e84;
        }
        let _e85 = local_3;
        let _e86 = vec3(_e85);
        let _e88 = color[3u];
        fragColor = vec4<f32>(_e86.x, _e86.y, _e86.z, _e88);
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
