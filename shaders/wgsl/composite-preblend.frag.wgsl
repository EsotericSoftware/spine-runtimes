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

fn spinePreblend_u0028_vf4_u003b_f1_u003b(color: ptr<function, vec4<f32>>, preblend: ptr<function, f32>) -> vec4<f32> {
    let _e22 = (*preblend);
    if (_e22 == 4f) {
        let _e25 = (*color)[3u];
        let _e28 = (*color);
        let _e31 = (_e28.xyz + vec3(((1f - _e25) * 0.5f)));
        (*color)[0u] = _e31.x;
        (*color)[1u] = _e31.y;
        (*color)[2u] = _e31.z;
    } else {
        let _e38 = (*preblend);
        if (_e38 == 3f) {
            let _e41 = (*color)[3u];
            let _e42 = (*color);
            let _e45 = (vec3(_e41) - _e42.xyz);
            (*color)[0u] = _e45.x;
            (*color)[1u] = _e45.y;
            (*color)[2u] = _e45.z;
        } else {
            let _e52 = (*preblend);
            if (_e52 == 2f) {
                let _e55 = (*color)[3u];
                let _e57 = (*color);
                let _e60 = (_e57.xyz + vec3((1f - _e55)));
                (*color)[0u] = _e60.x;
                (*color)[1u] = _e60.y;
                (*color)[2u] = _e60.z;
            }
        }
    }
    let _e67 = (*color);
    return _e67;
}

fn spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b(textureColor: ptr<function, vec4<f32>>, light: ptr<function, vec4<f32>>, dark: ptr<function, vec4<f32>>, pmaMode: ptr<function, f32>) -> vec4<f32> {
    let _e24 = (*pmaMode);
    if (_e24 == 2f) {
        let _e27 = (*textureColor)[3u];
        let _e28 = (*textureColor);
        let _e30 = (_e28.xyz * _e27);
        (*textureColor)[0u] = _e30.x;
        (*textureColor)[1u] = _e30.y;
        (*textureColor)[2u] = _e30.z;
    }
    let _e38 = (*textureColor)[3u];
    let _e40 = (*pmaMode);
    let _e44 = (*textureColor);
    let _e48 = (*dark);
    let _e51 = (*textureColor);
    let _e53 = (*light);
    let _e56 = (((vec3((((_e38 - 1f) * min(_e40, 1f)) + 1f)) - _e44.xyz) * _e48.xyz) + (_e51.xyz * _e53.xyz));
    let _e58 = (*textureColor)[3u];
    let _e60 = (*light)[3u];
    return vec4<f32>(_e56.x, _e56.y, _e56.z, (_e58 * _e60));
}

fn main_1() {
    var coords: vec2<f32>;
    var clipCoords: vec2<f32>;
    var param: vec4<f32>;
    var param_1: vec4<f32>;
    var param_2: vec4<f32>;
    var param_3: f32;
    var param_4: vec4<f32>;
    var param_5: f32;

    let _e28 = v_textureCoords_1;
    coords = _e28;
    let _e29 = coords;
    let _e31 = unnamed.u_clipMap;
    let _e35 = unnamed.u_clipMap;
    clipCoords = ((_e29 * _e31.xy) + _e35.zw);
    let _e38 = coords;
    let _e39 = textureSample(u_texture_image, u_texture_sampler, _e38);
    param = _e39;
    let _e40 = v_light_1;
    param_1 = _e40;
    let _e41 = v_dark_1;
    param_2 = _e41;
    let _e44 = unnamed.u_flags[0u];
    param_3 = _e44;
    let _e45 = spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b((&param), (&param_1), (&param_2), (&param_3));
    fragColor = _e45;
    let _e46 = clipCoords;
    let _e47 = textureSample(u_clip_image, u_clip_sampler, _e46);
    let _e49 = fragColor;
    fragColor = (_e49 * _e47.x);
    let _e51 = fragColor;
    param_4 = _e51;
    let _e54 = unnamed.u_flags[1u];
    param_5 = _e54;
    let _e55 = spinePreblend_u0028_vf4_u003b_f1_u003b((&param_4), (&param_5));
    fragColor = _e55;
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
