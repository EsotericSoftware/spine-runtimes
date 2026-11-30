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
    row_major float4x4 _33_u_projection : packoffset(c0);
    float4 _33_u_viewport : packoffset(c4);
    float4 _33_u_clipMap : packoffset(c5);
    float4 _33_u_textureMap : packoffset(c6);
    float4 _33_u_flags : packoffset(c7);
};


static float4 gl_Position;
static float4 v_light;
static float4 a_light;
static float4 v_dark;
static float4 a_dark;
static float2 v_textureCoords;
static float2 a_textureCoords;
static float4 a_position;
static float3 v_position;

struct SPIRV_Cross_Input {
    float4 a_position : TEXCOORD0;
    float4 a_light : TEXCOORD1;
    float4 a_dark : TEXCOORD2;
    float2 a_textureCoords : TEXCOORD3;
};

struct SPIRV_Cross_Output {
    float4 v_light : TEXCOORD0;
    float4 v_dark : TEXCOORD1;
    float2 v_textureCoords : TEXCOORD2;
    float3 v_position : TEXCOORD3;
    float4 gl_Position : SV_Position;
};

void vert_main() {
    v_light = a_light;
    v_dark = a_dark;
    v_textureCoords = a_textureCoords;
    gl_Position = mul(a_position, _33_u_projection);
    v_position = gl_Position.xyw;
}

SPIRV_Cross_Output main(SPIRV_Cross_Input stage_input) {
    a_light = stage_input.a_light;
    a_dark = stage_input.a_dark;
    a_textureCoords = stage_input.a_textureCoords;
    a_position = stage_input.a_position;
    vert_main();
    SPIRV_Cross_Output stage_output;
    stage_output.gl_Position = gl_Position;
    stage_output.v_light = v_light;
    stage_output.v_dark = v_dark;
    stage_output.v_textureCoords = v_textureCoords;
    stage_output.v_position = v_position;
    return stage_output;
}
