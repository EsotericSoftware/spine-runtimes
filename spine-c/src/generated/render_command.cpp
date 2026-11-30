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

#include "render_command.h"
#include <spine/spine.h>

using namespace spine;

void spine_render_command_dispose(spine_render_command self) {
	delete (RenderCommand *) self;
}

/*@null*/ float *spine_render_command_get_positions(spine_render_command self) {
	RenderCommand *_self = (RenderCommand *) self;
	return _self->positions;
}

/*@null*/ float *spine_render_command_get_uvs(spine_render_command self) {
	RenderCommand *_self = (RenderCommand *) self;
	return _self->uvs;
}

/*@null*/ uint32_t *spine_render_command_get_colors(spine_render_command self) {
	RenderCommand *_self = (RenderCommand *) self;
	return _self->colors;
}

/*@null*/ uint32_t *spine_render_command_get_dark_colors(spine_render_command self) {
	RenderCommand *_self = (RenderCommand *) self;
	return _self->darkColors;
}

int32_t spine_render_command_get_num_vertices(spine_render_command self) {
	RenderCommand *_self = (RenderCommand *) self;
	return _self->numVertices;
}

/*@null*/ uint16_t *spine_render_command_get_indices(spine_render_command self) {
	RenderCommand *_self = (RenderCommand *) self;
	return _self->indices;
}

int32_t spine_render_command_get_num_indices(spine_render_command self) {
	RenderCommand *_self = (RenderCommand *) self;
	return _self->numIndices;
}

spine_blend_mode spine_render_command_get_blend_mode(spine_render_command self) {
	RenderCommand *_self = (RenderCommand *) self;
	return (spine_blend_mode) _self->blendMode;
}

/*@null*/ void *spine_render_command_get_texture(spine_render_command self) {
	RenderCommand *_self = (RenderCommand *) self;
	return _self->texture;
}

/*@null*/ spine_render_command spine_render_command_get_next(spine_render_command self) {
	RenderCommand *_self = (RenderCommand *) self;
	return (spine_render_command) _self->next;
}
