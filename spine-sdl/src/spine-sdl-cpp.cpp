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

#include "spine-sdl-cpp.h"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

using namespace spine;

static SkeletonRenderer *skeletonRenderer = nullptr;

static void ensureSkeletonRenderer() {
	if (!skeletonRenderer) {
		skeletonRenderer = new SkeletonRenderer();
	}
}

// Sets the texture blend mode for a Spine blend mode. Subtract and, with premultiplied alpha, exclusion use custom SDL blend
// modes (falling back to normal if the renderer doesn't support them). Darken, lighten and linear burn need shader support
// and are drawn as normal, as is screen. Returns false for hidden slots, which are not drawn (the renderer already skips them).
static bool setBlendMode(SDL_Texture *texture, BlendMode blendMode, bool premultipliedAlpha) {
	SDL_BlendMode normal = premultipliedAlpha
		? SDL_ComposeCustomBlendMode(SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_BLENDOPERATION_ADD, SDL_BLENDFACTOR_ONE,
									 SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_BLENDOPERATION_ADD)
		: SDL_BLENDMODE_BLEND;
	SDL_BlendMode target = normal;
	switch (blendMode) {
		case BlendMode_Normal:
		case BlendMode_Screen:
		case BlendMode_Darken:
		case BlendMode_Lighten:
		case BlendMode_LinearBurn:
			break;
		case BlendMode_Additive:
			target = premultipliedAlpha ? SDL_ComposeCustomBlendMode(SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE, SDL_BLENDOPERATION_ADD,
																	 SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE, SDL_BLENDOPERATION_ADD)
										: SDL_BLENDMODE_ADD;
			break;
		case BlendMode_Multiply:
			target = SDL_BLENDMODE_MOD;
			break;
		case BlendMode_Subtract:
			target = SDL_ComposeCustomBlendMode(premultipliedAlpha ? SDL_BLENDFACTOR_ONE : SDL_BLENDFACTOR_SRC_ALPHA, SDL_BLENDFACTOR_ONE,
												SDL_BLENDOPERATION_REV_SUBTRACT, SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_ONE, SDL_BLENDOPERATION_ADD);
			break;
		case BlendMode_Exclusion:
			if (premultipliedAlpha)
				target = SDL_ComposeCustomBlendMode(SDL_BLENDFACTOR_ONE_MINUS_DST_COLOR, SDL_BLENDFACTOR_ONE_MINUS_SRC_COLOR, SDL_BLENDOPERATION_ADD,
													SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_ONE, SDL_BLENDOPERATION_ADD);
			break;
		case BlendMode_Hidden:
		default:
			return false;
	}
	if (SDL_SetTextureBlendMode(texture, target) != 0) SDL_SetTextureBlendMode(texture, normal);
	return true;
}

void spine::SDL_draw(Skeleton &skeleton, SDL_Renderer *renderer, bool premultipliedAlpha) {
	ensureSkeletonRenderer();

	RenderCommand *command = skeletonRenderer->render(skeleton);

	// Pre-allocate vertex and index arrays
	int maxVertices = 1024;
	int maxIndices = 1024 * 3;
	SDL_Vertex *vertices = (SDL_Vertex *) malloc(sizeof(SDL_Vertex) * maxVertices);
	int *indices = (int *) malloc(sizeof(int) * maxIndices);

	while (command) {
		int numVertices = command->numVertices;
		int numIndices = command->numIndices;

		// Resize buffers if needed
		if (numVertices > maxVertices) {
			maxVertices = numVertices * 2;
			vertices = (SDL_Vertex *) realloc(vertices, sizeof(SDL_Vertex) * maxVertices);
		}
		if (numIndices > maxIndices) {
			maxIndices = numIndices * 2;
			indices = (int *) realloc(indices, sizeof(int) * maxIndices);
		}

		// Get vertex data from render command
		float *positions = command->positions;
		float *uvs = command->uvs;
		uint32_t *colors = command->colors;
		uint16_t *commandIndices = command->indices;
		SDL_Texture *texture = (SDL_Texture *) command->texture;
		BlendMode blendMode = command->blendMode;

		// Fill SDL vertices
		for (int i = 0; i < numVertices; i++) {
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
		for (int i = 0; i < numIndices; i++) {
			indices[i] = commandIndices[i];
		}

		// Set blend mode and draw the geometry
		if (setBlendMode(texture, blendMode, premultipliedAlpha)) SDL_RenderGeometry(renderer, texture, vertices, numVertices, indices, numIndices);

		// Move to next command
		RenderCommand *next = command->next;
		command = next;
	}

	free(vertices);
	free(indices);
}

void SDLTextureLoader::load(AtlasPage &page, const String &path) {
	int width, height, components;
	stbi_uc *imageData = stbi_load(path.buffer(), &width, &height, &components, 4);
	if (!imageData) return;

	SDL_Texture *texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STATIC, width, height);
	if (!texture) {
		stbi_image_free(imageData);
		return;
	}

	if (SDL_UpdateTexture(texture, NULL, imageData, width * 4)) {
		SDL_DestroyTexture(texture);
		stbi_image_free(imageData);
		return;
	}

	stbi_image_free(imageData);
	page.texture = texture;
	page.width = width;
	page.height = height;
}

void SDLTextureLoader::unload(void *texture) {
	SDL_DestroyTexture((SDL_Texture *) texture);
}

// Default extension implementation for spine-cpp
spine::SpineExtension *spine::getDefaultExtension() {
	return new spine::DefaultSpineExtension();
}