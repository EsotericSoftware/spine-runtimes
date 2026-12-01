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

#include "spine-sdl-c.h"
#include <stdlib.h>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

static spine_skeleton_renderer renderer = NULL;

static void ensure_renderer(void) {
	if (!renderer) {
		renderer = spine_skeleton_renderer_create();
	}
}

void spine_sdl_draw(spine_skeleton_drawable drawable, struct SDL_Renderer *sdl_renderer, bool premultipliedAlpha) {
	spine_skeleton skeleton = spine_skeleton_drawable_get_skeleton(drawable);
	spine_sdl_draw_skeleton(skeleton, sdl_renderer, premultipliedAlpha);
}

// Sets the texture blend mode for a Spine blend mode. Subtract and, with premultiplied alpha, exclusion use custom SDL blend
// modes (falling back to normal if the renderer doesn't support them). Darken, lighten and linear burn need shader support
// and are drawn as normal, as is screen. Returns false for hidden slots, which are not drawn (the renderer already skips them).
static bool set_blend_mode(SDL_Texture *texture, spine_blend_mode blend_mode, bool premultipliedAlpha) {
	SDL_BlendMode normal = premultipliedAlpha
		? SDL_ComposeCustomBlendMode(SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_BLENDOPERATION_ADD, SDL_BLENDFACTOR_ONE,
									 SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_BLENDOPERATION_ADD)
		: SDL_BLENDMODE_BLEND;
	SDL_BlendMode target = normal;
	switch (blend_mode) {
		case SPINE_BLEND_MODE_NORMAL:
		case SPINE_BLEND_MODE_SCREEN:
		case SPINE_BLEND_MODE_DARKEN:
		case SPINE_BLEND_MODE_LIGHTEN:
		case SPINE_BLEND_MODE_LINEAR_BURN:
			break;
		case SPINE_BLEND_MODE_ADDITIVE:
			target = premultipliedAlpha ? SDL_ComposeCustomBlendMode(SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE, SDL_BLENDOPERATION_ADD,
																	 SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE, SDL_BLENDOPERATION_ADD)
										: SDL_BLENDMODE_ADD;
			break;
		case SPINE_BLEND_MODE_MULTIPLY:
			target = SDL_BLENDMODE_MOD;
			break;
		case SPINE_BLEND_MODE_SUBTRACT:
			target = SDL_ComposeCustomBlendMode(premultipliedAlpha ? SDL_BLENDFACTOR_ONE : SDL_BLENDFACTOR_SRC_ALPHA, SDL_BLENDFACTOR_ONE,
												SDL_BLENDOPERATION_REV_SUBTRACT, SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_ONE, SDL_BLENDOPERATION_ADD);
			break;
		case SPINE_BLEND_MODE_EXCLUSION:
			if (premultipliedAlpha)
				target = SDL_ComposeCustomBlendMode(SDL_BLENDFACTOR_ONE_MINUS_DST_COLOR, SDL_BLENDFACTOR_ONE_MINUS_SRC_COLOR, SDL_BLENDOPERATION_ADD,
													SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_ONE, SDL_BLENDOPERATION_ADD);
			break;
		case SPINE_BLEND_MODE_HIDDEN:
		default:
			return false;
	}
	if (SDL_SetTextureBlendMode(texture, target) != 0) SDL_SetTextureBlendMode(texture, normal);
	return true;
}

void spine_sdl_draw_skeleton(spine_skeleton skeleton, struct SDL_Renderer *sdl_renderer, bool premultipliedAlpha) {
	ensure_renderer();

	spine_render_command command = spine_skeleton_renderer_render(renderer, skeleton);

	// Pre-allocate vertex and index arrays
	int max_vertices = 1024;
	int max_indices = 1024 * 3;
	SDL_Vertex *vertices = (SDL_Vertex *) malloc(sizeof(SDL_Vertex) * max_vertices);
	int *indices = (int *) malloc(sizeof(int) * max_indices);

	while (command) {
		int num_vertices = spine_render_command_get_num_vertices(command);
		int num_indices = spine_render_command_get_num_indices(command);

		// Resize buffers if needed
		if (num_vertices > max_vertices) {
			max_vertices = num_vertices * 2;
			vertices = (SDL_Vertex *) realloc(vertices, sizeof(SDL_Vertex) * max_vertices);
		}
		if (num_indices > max_indices) {
			max_indices = num_indices * 2;
			indices = (int *) realloc(indices, sizeof(int) * max_indices);
		}

		// Get vertex data from render command
		float *positions = spine_render_command_get_positions(command);
		float *uvs = spine_render_command_get_uvs(command);
		uint32_t *colors = spine_render_command_get_colors(command);
		uint16_t *command_indices = spine_render_command_get_indices(command);
		SDL_Texture *texture = (SDL_Texture *) spine_render_command_get_texture(command);
		spine_blend_mode blend_mode = spine_render_command_get_blend_mode(command);

		// Fill SDL vertices
		for (int i = 0; i < num_vertices; i++) {
			vertices[i].position.x = positions[i * 2];
			vertices[i].position.y = positions[i * 2 + 1];
			vertices[i].tex_coord.x = uvs[i * 2];
			vertices[i].tex_coord.y = uvs[i * 2 + 1];

			// Convert color from packed uint32 to SDL_Color
			uint32_t color = colors[i];
			vertices[i].color.r = (color >> 24) & 0xFF;
			vertices[i].color.g = (color >> 16) & 0xFF;
			vertices[i].color.b = (color >> 8) & 0xFF;
			vertices[i].color.a = color & 0xFF;
		}

		// Copy indices
		for (int i = 0; i < num_indices; i++) {
			indices[i] = command_indices[i];
		}

		// Set blend mode and draw the geometry
		if (set_blend_mode(texture, blend_mode, premultipliedAlpha))
			SDL_RenderGeometry(sdl_renderer, texture, vertices, num_vertices, indices, num_indices);

		// Move to next command
		spine_render_command next = spine_render_command_get_next(command);
		command = next;
	}

	free(vertices);
	free(indices);
}

// Texture loading functions for atlas
void *load_texture(const char *path, SDL_Renderer *renderer) {
	int width, height, components;
	stbi_uc *imageData = stbi_load(path, &width, &height, &components, 4);
	if (!imageData) return NULL;

	SDL_Texture *texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STATIC, width, height);
	if (!texture) {
		stbi_image_free(imageData);
		return NULL;
	}

	if (SDL_UpdateTexture(texture, NULL, imageData, width * 4)) {
		SDL_DestroyTexture(texture);
		stbi_image_free(imageData);
		return NULL;
	}

	stbi_image_free(imageData);
	return texture;
}

void unload_texture(void *texture) {
	SDL_DestroyTexture((SDL_Texture *) texture);
}
