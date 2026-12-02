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

fn spinePreblend_u0028_vf4_u003b_f1_u003b(color: ptr<function, vec4<f32>>, preblend: ptr<function, f32>) -> vec4<f32> {
    let _e19 = (*preblend);
    if (_e19 == 4f) {
        let _e22 = (*color)[3u];
        let _e25 = (*color);
        let _e28 = (_e25.xyz + vec3(((1f - _e22) * 0.5f)));
        (*color)[0u] = _e28.x;
        (*color)[1u] = _e28.y;
        (*color)[2u] = _e28.z;
    } else {
        let _e35 = (*preblend);
        if (_e35 == 3f) {
            let _e38 = (*color)[3u];
            let _e39 = (*color);
            let _e42 = (vec3(_e38) - _e39.xyz);
            (*color)[0u] = _e42.x;
            (*color)[1u] = _e42.y;
            (*color)[2u] = _e42.z;
        } else {
            let _e49 = (*preblend);
            if (_e49 == 2f) {
                let _e52 = (*color)[3u];
                let _e54 = (*color);
                let _e57 = (_e54.xyz + vec3((1f - _e52)));
                (*color)[0u] = _e57.x;
                (*color)[1u] = _e57.y;
                (*color)[2u] = _e57.z;
            }
        }
    }
    let _e64 = (*color);
    return _e64;
}

fn spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b(textureColor: ptr<function, vec4<f32>>, light: ptr<function, vec4<f32>>, dark: ptr<function, vec4<f32>>, pmaMode: ptr<function, f32>) -> vec4<f32> {
    let _e21 = (*pmaMode);
    if (_e21 == 2f) {
        let _e24 = (*textureColor)[3u];
        let _e25 = (*textureColor);
        let _e27 = (_e25.xyz * _e24);
        (*textureColor)[0u] = _e27.x;
        (*textureColor)[1u] = _e27.y;
        (*textureColor)[2u] = _e27.z;
    }
    let _e35 = (*textureColor)[3u];
    let _e37 = (*pmaMode);
    let _e41 = (*textureColor);
    let _e45 = (*dark);
    let _e48 = (*textureColor);
    let _e50 = (*light);
    let _e53 = (((vec3((((_e35 - 1f) * min(_e37, 1f)) + 1f)) - _e41.xyz) * _e45.xyz) + (_e48.xyz * _e50.xyz));
    let _e55 = (*textureColor)[3u];
    let _e57 = (*light)[3u];
    return vec4<f32>(_e53.x, _e53.y, _e53.z, (_e55 * _e57));
}

fn main_1() {
    var param: vec4<f32>;
    var param_1: vec4<f32>;
    var param_2: vec4<f32>;
    var param_3: f32;
    var param_4: vec4<f32>;
    var param_5: f32;

    let _e23 = v_textureCoords_1;
    let _e24 = textureSample(u_texture_image, u_texture_sampler, _e23);
    param = _e24;
    let _e25 = v_light_1;
    param_1 = _e25;
    let _e26 = v_dark_1;
    param_2 = _e26;
    let _e29 = unnamed.u_flags[0u];
    param_3 = _e29;
    let _e30 = spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b((&param), (&param_1), (&param_2), (&param_3));
    fragColor = _e30;
    let _e31 = fragColor;
    param_4 = _e31;
    let _e34 = unnamed.u_flags[1u];
    param_5 = _e34;
    let _e35 = spinePreblend_u0028_vf4_u003b_f1_u003b((&param_4), (&param_5));
    fragColor = _e35;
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
