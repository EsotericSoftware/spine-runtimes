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

struct gl_PerVertex {
    @builtin(position) gl_Position: vec4<f32>,
    gl_PointSize: f32,
    gl_ClipDistance: array<f32, 1>,
    gl_CullDistance: array<f32, 1>,
}

struct Uniforms {
    u_projection: mat4x4<f32>,
    u_viewport: vec4<f32>,
    u_clipMap: vec4<f32>,
    u_textureMap: vec4<f32>,
    u_flags: vec4<f32>,
}

struct VertexOutput {
    @location(0) member: vec4<f32>,
    @location(1) member_1: vec4<f32>,
    @location(2) member_2: vec2<f32>,
    @builtin(position) gl_Position: vec4<f32>,
    @location(3) member_3: vec3<f32>,
}

var<private> v_light: vec4<f32>;
var<private> a_light_1: vec4<f32>;
var<private> v_dark: vec4<f32>;
var<private> a_dark_1: vec4<f32>;
var<private> v_textureCoords: vec2<f32>;
var<private> a_textureCoords_1: vec2<f32>;
var<private> unnamed: gl_PerVertex = gl_PerVertex(vec4<f32>(0f, 0f, 0f, 1f), 1f, array<f32, 1>(), array<f32, 1>());
@group(0) @binding(0) 
var<uniform> unnamed_1: Uniforms;
var<private> a_position_1: vec4<f32>;
var<private> v_position: vec3<f32>;

fn spineLinear_u0028_vf3_u003b(c: ptr<function, vec3<f32>>) -> vec3<f32> {
    let _e21 = (*c);
    let _e22 = (*c);
    let _e23 = (*c);
    return (_e21 * ((_e22 * ((_e23 * 0.30530602f) + vec3(0.6821711f))) + vec3(0.012522878f)));
}

fn spineLinearPma_u0028_vf3_u003b_f1_u003b(rgb: ptr<function, vec3<f32>>, alpha: ptr<function, f32>) -> vec3<f32> {
    var local: vec3<f32>;
    var param: vec3<f32>;
    var param_1: vec3<f32>;

    let _e25 = (*alpha);
    if (_e25 > 0f) {
        let _e27 = (*rgb);
        let _e28 = (*alpha);
        param = min((_e27 / vec3(_e28)), vec3(1f));
        let _e33 = spineLinear_u0028_vf3_u003b((&param));
        let _e34 = (*alpha);
        local = (_e33 * _e34);
    } else {
        let _e36 = (*rgb);
        param_1 = _e36;
        let _e37 = spineLinear_u0028_vf3_u003b((&param_1));
        local = _e37;
    }
    let _e38 = local;
    return _e38;
}

fn main_1() {
    var param_2: vec3<f32>;
    var param_3: f32;
    var param_4: vec3<f32>;
    var param_5: f32;

    let _e24 = a_light_1;
    v_light = _e24;
    let _e25 = a_dark_1;
    v_dark = _e25;
    let _e26 = v_dark;
    param_2 = _e26.xyz;
    let _e29 = v_light[3u];
    param_3 = _e29;
    let _e30 = spineLinearPma_u0028_vf3_u003b_f1_u003b((&param_2), (&param_3));
    v_dark[0u] = _e30.x;
    v_dark[1u] = _e30.y;
    v_dark[2u] = _e30.z;
    let _e37 = v_light;
    param_4 = _e37.xyz;
    let _e40 = v_light[3u];
    param_5 = _e40;
    let _e41 = spineLinearPma_u0028_vf3_u003b_f1_u003b((&param_4), (&param_5));
    v_light[0u] = _e41.x;
    v_light[1u] = _e41.y;
    v_light[2u] = _e41.z;
    let _e49 = v_dark[3u];
    let _e52 = v_light[3u];
    v_light[3u] = (_e52 * (1f - _e49));
    let _e55 = a_textureCoords_1;
    v_textureCoords = _e55;
    let _e57 = unnamed_1.u_projection;
    let _e58 = a_position_1;
    unnamed.gl_Position = (_e57 * _e58);
    let _e62 = unnamed.gl_Position;
    v_position = _e62.xyw;
    return;
}

@vertex 
fn main(@location(1) a_light: vec4<f32>, @location(2) a_dark: vec4<f32>, @location(3) a_textureCoords: vec2<f32>, @location(0) a_position: vec4<f32>) -> VertexOutput {
    a_light_1 = a_light;
    a_dark_1 = a_dark;
    a_textureCoords_1 = a_textureCoords;
    a_position_1 = a_position;
    main_1();
    let _e15 = unnamed.gl_Position.y;
    unnamed.gl_Position.y = -(_e15);
    let _e17 = v_light;
    let _e18 = v_dark;
    let _e19 = v_textureCoords;
    let _e20 = unnamed.gl_Position;
    let _e21 = v_position;
    return VertexOutput(_e17, _e18, _e19, _e20, _e21);
}
