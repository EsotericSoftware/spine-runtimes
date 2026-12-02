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

var<private> fragColor: vec4<f32>;
@group(0) @binding(2) 
var u_texture_sampler: sampler;
@group(0) @binding(1) 
var u_texture_image: texture_2d<f32>;
var<private> v_textureCoords_1: vec2<f32>;
var<private> v_light_1: vec4<f32>;
var<private> v_dark_1: vec4<f32>;
@group(0) @binding(0) 
var<uniform> unnamed: Uniforms;
@group(0) @binding(4) 
var u_clip_sampler: sampler;
@group(0) @binding(3) 
var u_clip_image: texture_2d<f32>;
var<private> v_position_1: vec3<f32>;

fn spinePreblend_u0028_vf4_u003b_f1_u003b(color: ptr<function, vec4<f32>>, preblend: ptr<function, f32>) -> vec4<f32> {
    let _e24 = (*preblend);
    if (_e24 == 4f) {
        let _e27 = (*color)[3u];
        let _e30 = (*color);
        let _e33 = (_e30.xyz + vec3(((1f - _e27) * 0.5f)));
        (*color)[0u] = _e33.x;
        (*color)[1u] = _e33.y;
        (*color)[2u] = _e33.z;
    } else {
        let _e40 = (*preblend);
        if (_e40 == 3f) {
            let _e43 = (*color)[3u];
            let _e44 = (*color);
            let _e47 = (vec3(_e43) - _e44.xyz);
            (*color)[0u] = _e47.x;
            (*color)[1u] = _e47.y;
            (*color)[2u] = _e47.z;
        } else {
            let _e54 = (*preblend);
            if (_e54 == 2f) {
                let _e57 = (*color)[3u];
                let _e59 = (*color);
                let _e62 = (_e59.xyz + vec3((1f - _e57)));
                (*color)[0u] = _e62.x;
                (*color)[1u] = _e62.y;
                (*color)[2u] = _e62.z;
            }
        }
    }
    let _e69 = (*color);
    return _e69;
}

fn spineWindow_u0028_vf3_u003b_vf4_u003b(position: ptr<function, vec3<f32>>, viewport: ptr<function, vec4<f32>>) -> vec2<f32> {
    let _e24 = (*position);
    let _e27 = (*position)[2u];
    let _e30 = (*viewport);
    let _e33 = (*viewport);
    return (((_e24.xy / vec2(_e27)) * _e30.zw) + _e33.xy);
}

fn spineClipCoords_u0028_vf3_u003b_vf4_u003b_vf4_u003b(position_1: ptr<function, vec3<f32>>, viewport_1: ptr<function, vec4<f32>>, clipMap: ptr<function, vec4<f32>>) -> vec2<f32> {
    var param: vec3<f32>;
    var param_1: vec4<f32>;

    let _e27 = (*position_1);
    param = _e27;
    let _e28 = (*viewport_1);
    param_1 = _e28;
    let _e29 = spineWindow_u0028_vf3_u003b_vf4_u003b((&param), (&param_1));
    let _e30 = (*clipMap);
    let _e33 = (*clipMap);
    return ((_e29 * _e30.xy) + _e33.zw);
}

fn spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b(textureColor: ptr<function, vec4<f32>>, light: ptr<function, vec4<f32>>, dark: ptr<function, vec4<f32>>, pmaMode: ptr<function, f32>) -> vec4<f32> {
    let _e26 = (*pmaMode);
    if (_e26 == 2f) {
        let _e29 = (*textureColor)[3u];
        let _e30 = (*textureColor);
        let _e32 = (_e30.xyz * _e29);
        (*textureColor)[0u] = _e32.x;
        (*textureColor)[1u] = _e32.y;
        (*textureColor)[2u] = _e32.z;
    }
    let _e40 = (*textureColor)[3u];
    let _e42 = (*pmaMode);
    let _e46 = (*textureColor);
    let _e50 = (*dark);
    let _e53 = (*textureColor);
    let _e55 = (*light);
    let _e58 = (((vec3((((_e40 - 1f) * min(_e42, 1f)) + 1f)) - _e46.xyz) * _e50.xyz) + (_e53.xyz * _e55.xyz));
    let _e60 = (*textureColor)[3u];
    let _e62 = (*light)[3u];
    return vec4<f32>(_e58.x, _e58.y, _e58.z, (_e60 * _e62));
}

fn main_1() {
    var param_2: vec4<f32>;
    var param_3: vec4<f32>;
    var param_4: vec4<f32>;
    var param_5: f32;
    var param_6: vec3<f32>;
    var param_7: vec4<f32>;
    var param_8: vec4<f32>;
    var param_9: vec4<f32>;
    var param_10: f32;

    let _e31 = v_textureCoords_1;
    let _e32 = textureSample(u_texture_image, u_texture_sampler, _e31);
    param_2 = _e32;
    let _e33 = v_light_1;
    param_3 = _e33;
    let _e34 = v_dark_1;
    param_4 = _e34;
    let _e37 = unnamed.u_flags[0u];
    param_5 = _e37;
    let _e38 = spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b((&param_2), (&param_3), (&param_4), (&param_5));
    fragColor = _e38;
    let _e39 = v_position_1;
    param_6 = _e39;
    let _e41 = unnamed.u_viewport;
    param_7 = _e41;
    let _e43 = unnamed.u_clipMap;
    param_8 = _e43;
    let _e44 = spineClipCoords_u0028_vf3_u003b_vf4_u003b_vf4_u003b((&param_6), (&param_7), (&param_8));
    let _e45 = textureSample(u_clip_image, u_clip_sampler, _e44);
    let _e47 = fragColor;
    fragColor = (_e47 * _e45.x);
    let _e49 = fragColor;
    param_9 = _e49;
    let _e52 = unnamed.u_flags[1u];
    param_10 = _e52;
    let _e53 = spinePreblend_u0028_vf4_u003b_f1_u003b((&param_9), (&param_10));
    fragColor = _e53;
    return;
}

@fragment 
fn main(@location(2) v_textureCoords: vec2<f32>, @location(0) v_light: vec4<f32>, @location(1) v_dark: vec4<f32>, @location(3) v_position: vec3<f32>) -> @location(0) vec4<f32> {
    v_textureCoords_1 = v_textureCoords;
    v_light_1 = v_light;
    v_dark_1 = v_dark;
    v_position_1 = v_position;
    main_1();
    let _e9 = fragColor;
    return _e9;
}
