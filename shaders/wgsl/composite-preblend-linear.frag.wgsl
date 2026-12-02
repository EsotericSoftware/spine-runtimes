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
    let _e27 = (*preblend);
    if (_e27 == 4f) {
        let _e30 = (*color)[3u];
        let _e33 = (*color);
        let _e36 = (_e33.xyz + vec3(((1f - _e30) * 0.5f)));
        (*color)[0u] = _e36.x;
        (*color)[1u] = _e36.y;
        (*color)[2u] = _e36.z;
    } else {
        let _e43 = (*preblend);
        if (_e43 == 3f) {
            let _e46 = (*color)[3u];
            let _e47 = (*color);
            let _e50 = (vec3(_e46) - _e47.xyz);
            (*color)[0u] = _e50.x;
            (*color)[1u] = _e50.y;
            (*color)[2u] = _e50.z;
        } else {
            let _e57 = (*preblend);
            if (_e57 == 2f) {
                let _e60 = (*color)[3u];
                let _e62 = (*color);
                let _e65 = (_e62.xyz + vec3((1f - _e60)));
                (*color)[0u] = _e65.x;
                (*color)[1u] = _e65.y;
                (*color)[2u] = _e65.z;
            }
        }
    }
    let _e72 = (*color);
    return _e72;
}

fn spineSrgb_u0028_vf3_u003b(c: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e26 = (*c);
    return max(((pow(_e26, vec3<f32>(0.41666666f, 0.41666666f, 0.41666666f)) * 1.055f) - vec3(0.055f)), vec3(0f));
}

fn spineSrgbPma_u0028_vf4_u003b(color_1: ptr<function, vec4<f32>>) -> vec4<f32> {
    var local: vec4<f32>;
    var param: vec3<f32>;
    var param_1: vec3<f32>;

    let _e30 = (*color_1)[3u];
    if (_e30 > 0f) {
        let _e32 = (*color_1);
        let _e35 = (*color_1)[3u];
        param = min((_e32.xyz / vec3(_e35)), vec3(1f));
        let _e40 = spineSrgb_u0028_vf3_u003b((&param));
        let _e42 = (*color_1)[3u];
        let _e43 = (_e40 * _e42);
        let _e45 = (*color_1)[3u];
        local = vec4<f32>(_e43.x, _e43.y, _e43.z, _e45);
    } else {
        let _e50 = (*color_1);
        param_1 = _e50.xyz;
        let _e52 = spineSrgb_u0028_vf3_u003b((&param_1));
        local = vec4<f32>(_e52.x, _e52.y, _e52.z, 0f);
    }
    let _e57 = local;
    return _e57;
}

fn spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b(textureColor: ptr<function, vec4<f32>>, light: ptr<function, vec4<f32>>, dark: ptr<function, vec4<f32>>, pmaMode: ptr<function, f32>) -> vec4<f32> {
    let _e29 = (*pmaMode);
    if (_e29 == 2f) {
        let _e32 = (*textureColor)[3u];
        let _e33 = (*textureColor);
        let _e35 = (_e33.xyz * _e32);
        (*textureColor)[0u] = _e35.x;
        (*textureColor)[1u] = _e35.y;
        (*textureColor)[2u] = _e35.z;
    }
    let _e43 = (*textureColor)[3u];
    let _e45 = (*pmaMode);
    let _e49 = (*textureColor);
    let _e53 = (*dark);
    let _e56 = (*textureColor);
    let _e58 = (*light);
    let _e61 = (((vec3((((_e43 - 1f) * min(_e45, 1f)) + 1f)) - _e49.xyz) * _e53.xyz) + (_e56.xyz * _e58.xyz));
    let _e63 = (*textureColor)[3u];
    let _e65 = (*light)[3u];
    return vec4<f32>(_e61.x, _e61.y, _e61.z, (_e63 * _e65));
}

fn main_1() {
    var coords: vec2<f32>;
    var clipCoords: vec2<f32>;
    var param_2: vec4<f32>;
    var param_3: vec4<f32>;
    var param_4: vec4<f32>;
    var param_5: f32;
    var param_6: vec4<f32>;
    var param_7: vec4<f32>;
    var param_8: f32;

    let _e34 = v_textureCoords_1;
    coords = _e34;
    let _e35 = coords;
    let _e37 = unnamed.u_clipMap;
    let _e41 = unnamed.u_clipMap;
    clipCoords = ((_e35 * _e37.xy) + _e41.zw);
    let _e44 = coords;
    let _e45 = textureSample(u_texture_image, u_texture_sampler, _e44);
    param_2 = _e45;
    let _e46 = v_light_1;
    param_3 = _e46;
    let _e47 = v_dark_1;
    param_4 = _e47;
    let _e50 = unnamed.u_flags[0u];
    param_5 = _e50;
    let _e51 = spineTint_u0028_vf4_u003b_vf4_u003b_vf4_u003b_f1_u003b((&param_2), (&param_3), (&param_4), (&param_5));
    fragColor = _e51;
    let _e52 = clipCoords;
    let _e53 = textureSample(u_clip_image, u_clip_sampler, _e52);
    let _e55 = fragColor;
    fragColor = (_e55 * _e53.x);
    let _e59 = unnamed.u_flags[1u];
    if (_e59 == 4f) {
        let _e61 = fragColor;
        param_6 = _e61;
        let _e62 = spineSrgbPma_u0028_vf4_u003b((&param_6));
        fragColor = _e62;
    }
    let _e63 = fragColor;
    param_7 = _e63;
    let _e66 = unnamed.u_flags[1u];
    param_8 = _e66;
    let _e67 = spinePreblend_u0028_vf4_u003b_f1_u003b((&param_7), (&param_8));
    fragColor = _e67;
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
