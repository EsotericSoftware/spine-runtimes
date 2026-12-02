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

var<private> v_position_1: vec3<f32>;
@group(0) @binding(0) 
var<uniform> unnamed: Uniforms;
var<private> fragColor: vec4<f32>;
@group(0) @binding(2) 
var u_texture_sampler: sampler;
@group(0) @binding(1) 
var u_texture_image: texture_2d<f32>;
var<private> v_light_1: vec4<f32>;
var<private> v_dark_1: vec4<f32>;
@group(0) @binding(4) 
var u_clip_sampler: sampler;
@group(0) @binding(3) 
var u_clip_image: texture_2d<f32>;

fn spinePreblend_u0028_vf4_u003b_f1_u003b(color: ptr<function, vec4<f32>>, preblend: ptr<function, f32>) -> vec4<f32> {
    let _e29 = (*preblend);
    if (_e29 == 4f) {
        let _e32 = (*color)[3u];
        let _e35 = (*color);
        let _e38 = (_e35.xyz + vec3(((1f - _e32) * 0.5f)));
        (*color)[0u] = _e38.x;
        (*color)[1u] = _e38.y;
        (*color)[2u] = _e38.z;
    } else {
        let _e45 = (*preblend);
        if (_e45 == 3f) {
            let _e48 = (*color)[3u];
            let _e49 = (*color);
            let _e52 = (vec3(_e48) - _e49.xyz);
            (*color)[0u] = _e52.x;
            (*color)[1u] = _e52.y;
            (*color)[2u] = _e52.z;
        } else {
            let _e59 = (*preblend);
            if (_e59 == 2f) {
                let _e62 = (*color)[3u];
                let _e64 = (*color);
                let _e67 = (_e64.xyz + vec3((1f - _e62)));
                (*color)[0u] = _e67.x;
                (*color)[1u] = _e67.y;
                (*color)[2u] = _e67.z;
            }
        }
    }
    let _e74 = (*color);
    return _e74;
}

fn spineSrgb_u0028_vf3_u003b(c: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e28 = (*c);
    return max(((pow(_e28, vec3<f32>(0.41666666f, 0.41666666f, 0.41666666f)) * 1.055f) - vec3(0.055f)), vec3(0f));
}

fn spineSrgbPma_u0028_vf4_u003b(color_1: ptr<function, vec4<f32>>) -> vec4<f32> {
    var local: vec4<f32>;
    var param: vec3<f32>;
    var param_1: vec3<f32>;

    let _e32 = (*color_1)[3u];
    if (_e32 > 0f) {
        let _e34 = (*color_1);
        let _e37 = (*color_1)[3u];
        param = min((_e34.xyz / vec3(_e37)), vec3(1f));
        let _e42 = spineSrgb_u0028_vf3_u003b((&param));
        let _e44 = (*color_1)[3u];
        let _e45 = (_e42 * _e44);
        let _e47 = (*color_1)[3u];
        local = vec4<f32>(_e45.x, _e45.y, _e45.z, _e47);
    } else {
        let _e52 = (*color_1);
        param_1 = _e52.xyz;
        let _e54 = spineSrgb_u0028_vf3_u003b((&param_1));
        local = vec4<f32>(_e54.x, _e54.y, _e54.z, 0f);
    }
    let _e59 = local;
    return _e59;
}

fn spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b(textureColor: ptr<function, vec4<f32>>, light: ptr<function, vec4<f32>>, dark: ptr<function, vec4<f32>>, pmaMode: ptr<function, f32>) -> vec4<f32> {
    let _e31 = (*pmaMode);
    if (_e31 == 2f) {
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

fn spineWindow_u0028_vf3_u003b_vf4_u003b(position: ptr<function, vec3<f32>>, viewport: ptr<function, vec4<f32>>) -> vec2<f32> {
    let _e29 = (*position);
    let _e32 = (*position)[2u];
    let _e35 = (*viewport);
    let _e38 = (*viewport);
    return (((_e29.xy / vec2(_e32)) * _e35.zw) + _e38.xy);
}

fn main_1() {
    var window: vec2<f32>;
    var param_2: vec3<f32>;
    var param_3: vec4<f32>;
    var coords: vec2<f32>;
    var clipCoords: vec2<f32>;
    var param_4: vec4<f32>;
    var param_5: vec4<f32>;
    var param_6: vec4<f32>;
    var param_7: f32;
    var param_8: vec4<f32>;
    var param_9: vec4<f32>;
    var param_10: f32;

    let _e39 = v_position_1;
    param_2 = _e39;
    let _e41 = unnamed.u_viewport;
    param_3 = _e41;
    let _e42 = spineWindow_u0028_vf3_u003b_vf4_u003b((&param_2), (&param_3));
    window = _e42;
    let _e43 = window;
    let _e45 = unnamed.u_textureMap;
    let _e49 = unnamed.u_textureMap;
    coords = ((_e43 * _e45.xy) + _e49.zw);
    let _e52 = window;
    let _e54 = unnamed.u_clipMap;
    let _e58 = unnamed.u_clipMap;
    clipCoords = ((_e52 * _e54.xy) + _e58.zw);
    let _e61 = coords;
    let _e62 = textureSample(u_texture_image, u_texture_sampler, _e61);
    param_4 = _e62;
    let _e63 = v_light_1;
    param_5 = _e63;
    let _e64 = v_dark_1;
    param_6 = _e64;
    let _e67 = unnamed.u_flags[0u];
    param_7 = _e67;
    let _e68 = spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b((&param_4), (&param_5), (&param_6), (&param_7));
    fragColor = _e68;
    let _e69 = clipCoords;
    let _e70 = textureSample(u_clip_image, u_clip_sampler, _e69);
    let _e72 = fragColor;
    fragColor = (_e72 * _e70.x);
    let _e76 = unnamed.u_flags[1u];
    if (_e76 == 4f) {
        let _e78 = fragColor;
        param_8 = _e78;
        let _e79 = spineSrgbPma_u0028_vf4_u003b((&param_8));
        fragColor = _e79;
    }
    let _e80 = fragColor;
    param_9 = _e80;
    let _e83 = unnamed.u_flags[1u];
    param_10 = _e83;
    let _e84 = spinePreblend_u0028_vf4_u003b_f1_u003b((&param_9), (&param_10));
    fragColor = _e84;
    return;
}

@fragment 
fn main(@location(2) v_position: vec3<f32>, @location(0) v_light: vec4<f32>, @location(1) v_dark: vec4<f32>) -> @location(0) vec4<f32> {
    v_position_1 = v_position;
    v_light_1 = v_light;
    v_dark_1 = v_dark;
    main_1();
    let _e7 = fragColor;
    return _e7;
}
