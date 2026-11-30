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

fn spineMinMax_u0028_vf4_u003b_f1_u003b(color: ptr<function, vec4<f32>>, minMax: ptr<function, f32>) -> vec4<f32> {
    let _e16 = (*minMax);
    if (_e16 > 1.5f) {
        let _e19 = (*color)[3u];
        let _e21 = (*color);
        let _e24 = (_e21.xyz + vec3((1f - _e19)));
        (*color)[0u] = _e24.x;
        (*color)[1u] = _e24.y;
        (*color)[2u] = _e24.z;
    }
    let _e31 = (*color);
    return _e31;
}

fn spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b(textureColor: ptr<function, vec4<f32>>, light: ptr<function, vec4<f32>>, dark: ptr<function, vec4<f32>>, pmaMode: ptr<function, f32>) -> vec4<f32> {
    let _e18 = (*pmaMode);
    if (_e18 > 1.5f) {
        let _e21 = (*textureColor)[3u];
        let _e22 = (*textureColor);
        let _e24 = (_e22.xyz * _e21);
        (*textureColor)[0u] = _e24.x;
        (*textureColor)[1u] = _e24.y;
        (*textureColor)[2u] = _e24.z;
    }
    let _e32 = (*textureColor)[3u];
    let _e34 = (*pmaMode);
    let _e38 = (*textureColor);
    let _e42 = (*dark);
    let _e45 = (*textureColor);
    let _e47 = (*light);
    let _e50 = (((vec3((((_e32 - 1f) * min(_e34, 1f)) + 1f)) - _e38.xyz) * _e42.xyz) + (_e45.xyz * _e47.xyz));
    let _e52 = (*textureColor)[3u];
    let _e54 = (*light)[3u];
    return vec4<f32>(_e50.x, _e50.y, _e50.z, (_e52 * _e54));
}

fn main_1() {
    var param: vec4<f32>;
    var param_1: vec4<f32>;
    var param_2: vec4<f32>;
    var param_3: f32;
    var param_4: vec4<f32>;
    var param_5: f32;

    let _e20 = v_textureCoords_1;
    let _e21 = textureSample(u_texture_image, u_texture_sampler, _e20);
    param = _e21;
    let _e22 = v_light_1;
    param_1 = _e22;
    let _e23 = v_dark_1;
    param_2 = _e23;
    let _e26 = unnamed.u_flags[0u];
    param_3 = _e26;
    let _e27 = spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b((&param), (&param_1), (&param_2), (&param_3));
    fragColor = _e27;
    let _e28 = fragColor;
    param_4 = _e28;
    let _e31 = unnamed.u_flags[1u];
    param_5 = _e31;
    let _e32 = spineMinMax_u0028_vf4_u003b_f1_u003b((&param_4), (&param_5));
    fragColor = _e32;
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
