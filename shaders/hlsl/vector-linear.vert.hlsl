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

cbuffer Uniforms : register(b0) {
    row_major float4x4 _30_u_projection : packoffset(c0);
    float4 _30_u_viewport : packoffset(c4);
    float4 _30_u_clipMap : packoffset(c5);
    float4 _30_u_textureMap : packoffset(c6);
    float4 _30_u_flags : packoffset(c7);
};


static float4 gl_Position;
static float2 v_local;
static float2 a_local;
static float v_slab;
static float a_slab;
static float2 a_position;
static float3 v_position;

struct SPIRV_Cross_Input {
    float2 a_position : TEXCOORD0;
    float2 a_local : TEXCOORD1;
    float a_slab : TEXCOORD2;
};

struct SPIRV_Cross_Output {
    float2 v_local : TEXCOORD0;
    float3 v_position : TEXCOORD1;
    nointerpolation float v_slab : TEXCOORD2;
    float4 gl_Position : SV_Position;
};

void vert_main() {
    v_local = a_local;
    v_slab = a_slab;
    gl_Position = mul(float4(a_position, 0.0f, 1.0f), _30_u_projection);
    v_position = gl_Position.xyw;
}

SPIRV_Cross_Output main(SPIRV_Cross_Input stage_input) {
    a_local = stage_input.a_local;
    a_slab = stage_input.a_slab;
    a_position = stage_input.a_position;
    vert_main();
    SPIRV_Cross_Output stage_output;
    stage_output.gl_Position = gl_Position;
    stage_output.v_local = v_local;
    stage_output.v_slab = v_slab;
    stage_output.v_position = v_position;
    return stage_output;
}
