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
    let _e17 = (*preblend);
    if (_e17 > 2.5f) {
        let _e20 = (*color)[3u];
        let _e21 = (*color);
        let _e24 = (vec3(_e20) - _e21.xyz);
        (*color)[0u] = _e24.x;
        (*color)[1u] = _e24.y;
        (*color)[2u] = _e24.z;
    } else {
        let _e31 = (*preblend);
        if (_e31 > 1.5f) {
            let _e34 = (*color)[3u];
            let _e36 = (*color);
            let _e39 = (_e36.xyz + vec3((1f - _e34)));
            (*color)[0u] = _e39.x;
            (*color)[1u] = _e39.y;
            (*color)[2u] = _e39.z;
        }
    }
    let _e46 = (*color);
    return _e46;
}

fn spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b(textureColor: ptr<function, vec4<f32>>, light: ptr<function, vec4<f32>>, dark: ptr<function, vec4<f32>>, pmaMode: ptr<function, f32>) -> vec4<f32> {
    let _e19 = (*pmaMode);
    if (_e19 > 1.5f) {
        let _e22 = (*textureColor)[3u];
        let _e23 = (*textureColor);
        let _e25 = (_e23.xyz * _e22);
        (*textureColor)[0u] = _e25.x;
        (*textureColor)[1u] = _e25.y;
        (*textureColor)[2u] = _e25.z;
    }
    let _e33 = (*textureColor)[3u];
    let _e35 = (*pmaMode);
    let _e39 = (*textureColor);
    let _e43 = (*dark);
    let _e46 = (*textureColor);
    let _e48 = (*light);
    let _e51 = (((vec3((((_e33 - 1f) * min(_e35, 1f)) + 1f)) - _e39.xyz) * _e43.xyz) + (_e46.xyz * _e48.xyz));
    let _e53 = (*textureColor)[3u];
    let _e55 = (*light)[3u];
    return vec4<f32>(_e51.x, _e51.y, _e51.z, (_e53 * _e55));
}

fn main_1() {
    var param: vec4<f32>;
    var param_1: vec4<f32>;
    var param_2: vec4<f32>;
    var param_3: f32;
    var param_4: vec4<f32>;
    var param_5: f32;

    let _e21 = v_textureCoords_1;
    let _e22 = textureSample(u_texture_image, u_texture_sampler, _e21);
    param = _e22;
    let _e23 = v_light_1;
    param_1 = _e23;
    let _e24 = v_dark_1;
    param_2 = _e24;
    let _e27 = unnamed.u_flags[0u];
    param_3 = _e27;
    let _e28 = spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b((&param), (&param_1), (&param_2), (&param_3));
    fragColor = _e28;
    let _e29 = fragColor;
    param_4 = _e29;
    let _e32 = unnamed.u_flags[1u];
    param_5 = _e32;
    let _e33 = spinePreblend_u0028_vf4_u003b_f1_u003b((&param_4), (&param_5));
    fragColor = _e33;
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
