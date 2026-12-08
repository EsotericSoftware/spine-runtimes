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

// The GL enums the renderer uses. Not read from WebGLRenderingContext, which doesn't
// exist outside browsers.

export const GL_ZERO = 0, GL_ONE = 1;
export const GL_SRC_COLOR = 0x0300, GL_ONE_MINUS_SRC_COLOR = 0x0301, GL_SRC_ALPHA = 0x0302, GL_ONE_MINUS_SRC_ALPHA = 0x0303;
export const GL_DST_ALPHA = 0x0304, GL_ONE_MINUS_DST_ALPHA = 0x0305, GL_DST_COLOR = 0x0306, GL_ONE_MINUS_DST_COLOR = 0x0307;
export const GL_FUNC_ADD = 0x8006, GL_MIN = 0x8007, GL_MAX = 0x8008, GL_FUNC_SUBTRACT = 0x800a, GL_FUNC_REVERSE_SUBTRACT = 0x800b;
export const GL_BLEND_EQUATION_RGB = 0x8009, GL_BLEND_EQUATION_ALPHA = 0x883d;
export const GL_BLEND = 0x0be2, GL_CULL_FACE = 0x0b44, GL_DEPTH_TEST = 0x0b71, GL_SCISSOR_TEST = 0x0c11;
export const GL_VIEWPORT = 0x0ba2, GL_SCISSOR_BOX = 0x0c10, GL_COLOR_CLEAR_VALUE = 0x0c22, GL_COLOR_BUFFER_BIT = 0x4000;
export const GL_FRAMEBUFFER = 0x8d40, GL_RENDERBUFFER = 0x8d41, GL_FRAMEBUFFER_BINDING = 0x8ca6, GL_RENDERBUFFER_BINDING = 0x8ca7;
export const GL_FRAMEBUFFER_COMPLETE = 0x8cd5, GL_COLOR_ATTACHMENT0 = 0x8ce0;
export const GL_TEXTURE_2D = 0x0de1, GL_TEXTURE0 = 0x84c0, GL_TEXTURE_BINDING_2D = 0x8069;
export const GL_MAX_TEXTURE_IMAGE_UNITS = 0x8872, GL_MAX_TEXTURE_SIZE = 0x0d33;
export const GL_TEXTURE_MAG_FILTER = 0x2800, GL_TEXTURE_MIN_FILTER = 0x2801, GL_TEXTURE_WRAP_S = 0x2802, GL_TEXTURE_WRAP_T = 0x2803;
export const GL_NEAREST = 0x2600, GL_LINEAR = 0x2601, GL_CLAMP_TO_EDGE = 0x812f;
export const GL_RGBA = 0x1908, GL_UNSIGNED_BYTE = 0x1401, GL_UNSIGNED_SHORT = 0x1403, GL_FLOAT = 0x1406;
export const GL_RED = 0x1903, GL_R8 = 0x8229, GL_RGBA32F = 0x8814;
export const GL_TRIANGLES = 0x0004;
export const GL_ARRAY_BUFFER = 0x8892, GL_ELEMENT_ARRAY_BUFFER = 0x8893;
export const GL_STREAM_DRAW = 0x88e0, GL_STATIC_DRAW = 0x88e4, GL_DYNAMIC_DRAW = 0x88e8;
export const GL_NO_ERROR = 0;
