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

var<private> v_textureCoords_1: vec2<f32>;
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
    let _e23 = (*pmaMode);
    if (_e23 == 2f) {
        let _e26 = (*textureColor)[3u];
        let _e27 = (*textureColor);
        let _e29 = (_e27.xyz * _e26);
        (*textureColor)[0u] = _e29.x;
        (*textureColor)[1u] = _e29.y;
        (*textureColor)[2u] = _e29.z;
    }
    let _e37 = (*textureColor)[3u];
    let _e39 = (*pmaMode);
    let _e43 = (*textureColor);
    let _e47 = (*dark);
    let _e50 = (*textureColor);
    let _e52 = (*light);
    let _e55 = (((vec3((((_e37 - 1f) * min(_e39, 1f)) + 1f)) - _e43.xyz) * _e47.xyz) + (_e50.xyz * _e52.xyz));
    let _e57 = (*textureColor)[3u];
    let _e59 = (*light)[3u];
    return vec4<f32>(_e55.x, _e55.y, _e55.z, (_e57 * _e59));
}

fn main_1() {
    var coords: vec2<f32>;
    var clipCoords: vec2<f32>;
    var param: vec4<f32>;
    var param_1: vec4<f32>;
    var param_2: vec4<f32>;
    var param_3: f32;

    let _e25 = v_textureCoords_1;
    coords = _e25;
    let _e26 = coords;
    let _e28 = unnamed.u_clipMap;
    let _e32 = unnamed.u_clipMap;
    clipCoords = ((_e26 * _e28.xy) + _e32.zw);
    let _e35 = coords;
    let _e36 = textureSample(u_texture_image, u_texture_sampler, _e35);
    param = _e36;
    let _e37 = v_light_1;
    param_1 = _e37;
    let _e38 = v_dark_1;
    param_2 = _e38;
    let _e41 = unnamed.u_flags[0u];
    param_3 = _e41;
    let _e42 = spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b((&param), (&param_1), (&param_2), (&param_3));
    fragColor = _e42;
    let _e43 = clipCoords;
    let _e44 = textureSample(u_clip_image, u_clip_sampler, _e43);
    let _e46 = fragColor;
    fragColor = (_e46 * _e44.x);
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
