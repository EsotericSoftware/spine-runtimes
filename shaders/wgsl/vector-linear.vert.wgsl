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
    @location(0) member: vec2<f32>,
    @location(2) @interpolate(flat) member_1: f32,
    @builtin(position) gl_Position: vec4<f32>,
    @location(1) member_2: vec3<f32>,
}

var<private> v_local: vec2<f32>;
var<private> a_local_1: vec2<f32>;
var<private> v_slab: f32;
var<private> a_slab_1: f32;
var<private> unnamed: gl_PerVertex = gl_PerVertex(vec4<f32>(0f, 0f, 0f, 1f), 1f, array<f32, 1>(), array<f32, 1>());
@group(0) @binding(0) 
var<uniform> unnamed_1: Uniforms;
var<private> a_position_1: vec2<f32>;
var<private> v_position: vec3<f32>;

fn main_1() {
    let _e12 = a_local_1;
    v_local = _e12;
    let _e13 = a_slab_1;
    v_slab = _e13;
    let _e15 = unnamed_1.u_projection;
    let _e16 = a_position_1;
    unnamed.gl_Position = (_e15 * vec4<f32>(_e16.x, _e16.y, 0f, 1f));
    let _e23 = unnamed.gl_Position;
    v_position = _e23.xyw;
    return;
}

@vertex 
fn main(@location(1) a_local: vec2<f32>, @location(2) a_slab: f32, @location(0) a_position: vec2<f32>) -> VertexOutput {
    a_local_1 = a_local;
    a_slab_1 = a_slab;
    a_position_1 = a_position;
    main_1();
    let _e12 = unnamed.gl_Position.y;
    unnamed.gl_Position.y = -(_e12);
    let _e14 = v_local;
    let _e15 = v_slab;
    let _e16 = unnamed.gl_Position;
    let _e17 = v_position;
    return VertexOutput(_e14, _e15, _e16, _e17);
}
