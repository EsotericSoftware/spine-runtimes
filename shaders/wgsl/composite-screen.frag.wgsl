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

fn spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b(textureColor: ptr<function, vec4<f32>>, light: ptr<function, vec4<f32>>, dark: ptr<function, vec4<f32>>, pmaMode: ptr<function, f32>) -> vec4<f32> {
    let _e25 = (*pmaMode);
    if (_e25 == 2f) {
        let _e28 = (*textureColor)[3u];
        let _e29 = (*textureColor);
        let _e31 = (_e29.xyz * _e28);
        (*textureColor)[0u] = _e31.x;
        (*textureColor)[1u] = _e31.y;
        (*textureColor)[2u] = _e31.z;
    }
    let _e39 = (*textureColor)[3u];
    let _e41 = (*pmaMode);
    let _e45 = (*textureColor);
    let _e49 = (*dark);
    let _e52 = (*textureColor);
    let _e54 = (*light);
    let _e57 = (((vec3((((_e39 - 1f) * min(_e41, 1f)) + 1f)) - _e45.xyz) * _e49.xyz) + (_e52.xyz * _e54.xyz));
    let _e59 = (*textureColor)[3u];
    let _e61 = (*light)[3u];
    return vec4<f32>(_e57.x, _e57.y, _e57.z, (_e59 * _e61));
}

fn spineWindow_u0028_vf3_u003b_vf4_u003b(position: ptr<function, vec3<f32>>, viewport: ptr<function, vec4<f32>>) -> vec2<f32> {
    let _e23 = (*position);
    let _e26 = (*position)[2u];
    let _e29 = (*viewport);
    let _e32 = (*viewport);
    return (((_e23.xy / vec2(_e26)) * _e29.zw) + _e32.xy);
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

    let _e30 = v_position_1;
    param = _e30;
    let _e32 = unnamed.u_viewport;
    param_1 = _e32;
    let _e33 = spineWindow_u0028_vf3_u003b_vf4_u003b((&param), (&param_1));
    window = _e33;
    let _e34 = window;
    let _e36 = unnamed.u_textureMap;
    let _e40 = unnamed.u_textureMap;
    coords = ((_e34 * _e36.xy) + _e40.zw);
    let _e43 = window;
    let _e45 = unnamed.u_clipMap;
    let _e49 = unnamed.u_clipMap;
    clipCoords = ((_e43 * _e45.xy) + _e49.zw);
    let _e52 = coords;
    let _e53 = textureSample(u_texture_image, u_texture_sampler, _e52);
    param_2 = _e53;
    let _e54 = v_light_1;
    param_3 = _e54;
    let _e55 = v_dark_1;
    param_4 = _e55;
    let _e58 = unnamed.u_flags[0u];
    param_5 = _e58;
    let _e59 = spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b((&param_2), (&param_3), (&param_4), (&param_5));
    fragColor = _e59;
    let _e60 = clipCoords;
    let _e61 = textureSample(u_clip_image, u_clip_sampler, _e60);
    let _e63 = fragColor;
    fragColor = (_e63 * _e61.x);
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
