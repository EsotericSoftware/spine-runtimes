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

fn spineWindow_u0028_vf3_u003b_vf4_u003b(position: ptr<function, vec3<f32>>, viewport: ptr<function, vec4<f32>>) -> vec2<f32> {
    let _e24 = (*position);
    let _e27 = (*position)[2u];
    let _e30 = (*viewport);
    let _e33 = (*viewport);
    return (((_e24.xy / vec2(_e27)) * _e30.zw) + _e33.xy);
}

fn main_1() {
    var window: vec2<f32>;
    var param: vec3<f32>;
    var param_1: vec4<f32>;
    var coords: vec2<f32>;
    var clipCoords: vec2<f32>;
    var param_2: vec4<f32>;
    var param_3: vec4<f32>;
    var param_4: vec4<f32>;
    var param_5: f32;
    var param_6: vec4<f32>;
    var param_7: f32;

    let _e33 = v_position_1;
    param = _e33;
    let _e35 = unnamed.u_viewport;
    param_1 = _e35;
    let _e36 = spineWindow_u0028_vf3_u003b_vf4_u003b((&param), (&param_1));
    window = _e36;
    let _e37 = window;
    let _e39 = unnamed.u_textureMap;
    let _e43 = unnamed.u_textureMap;
    coords = ((_e37 * _e39.xy) + _e43.zw);
    let _e46 = window;
    let _e48 = unnamed.u_clipMap;
    let _e52 = unnamed.u_clipMap;
    clipCoords = ((_e46 * _e48.xy) + _e52.zw);
    let _e55 = coords;
    let _e56 = textureSample(u_texture_image, u_texture_sampler, _e55);
    param_2 = _e56;
    let _e57 = v_light_1;
    param_3 = _e57;
    let _e58 = v_dark_1;
    param_4 = _e58;
    let _e61 = unnamed.u_flags[0u];
    param_5 = _e61;
    let _e62 = spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b((&param_2), (&param_3), (&param_4), (&param_5));
    fragColor = _e62;
    let _e63 = clipCoords;
    let _e64 = textureSample(u_clip_image, u_clip_sampler, _e63);
    let _e66 = fragColor;
    fragColor = (_e66 * _e64.x);
    let _e68 = fragColor;
    param_6 = _e68;
    let _e71 = unnamed.u_flags[1u];
    param_7 = _e71;
    let _e72 = spinePreblend_u0028_vf4_u003b_f1_u003b((&param_6), (&param_7));
    fragColor = _e72;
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
