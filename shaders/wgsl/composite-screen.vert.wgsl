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

fn main_1() {
    let _e12 = a_light_1;
    v_light = _e12;
    let _e13 = a_dark_1;
    v_dark = _e13;
    let _e14 = a_textureCoords_1;
    v_textureCoords = _e14;
    let _e16 = unnamed_1.u_projection;
    let _e17 = a_position_1;
    unnamed.gl_Position = (_e16 * _e17);
    let _e21 = unnamed.gl_Position;
    v_position = _e21.xyw;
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
