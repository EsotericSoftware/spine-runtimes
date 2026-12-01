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

// Loads a skeleton through the generated C API (SkeletonJson/SkeletonBinary with an AttachmentLoaderAtlas, or with "-" an
// AttachmentLoaderBase without regions), then poses every skin, plays every animation, mixes, renders with the skeleton drawable,
// and lists the skin entries. Prints a one line summary. Used by tests/compare-all.sh as a spine-c smoke test.

#include <spine-c.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

static void *loadTexture(const char *path) {
	return (void *) 1;
}

static void unloadTexture(void *texture) {
}

static uint8_t *readFile(const char *path, int *length) {
	FILE *file = fopen(path, "rb");
	if (!file) return NULL;
	fseek(file, 0, SEEK_END);
	*length = (int) ftell(file);
	fseek(file, 0, SEEK_SET);
	uint8_t *data = (uint8_t *) malloc(*length + 1);
	if (fread(data, 1, *length, file) != (size_t) *length) {
		fclose(file);
		free(data);
		return NULL;
	}
	data[*length] = '\0';
	fclose(file);
	return data;
}

static int countCommands(spine_render_command command, int *vertices) {
	int count = 0;
	for (; command; command = spine_render_command_get_next(command)) {
		*vertices += spine_render_command_get_num_vertices(command);
		count++;
	}
	return count;
}

static void step(spine_animation_state state, spine_skeleton skeleton, float delta) {
	spine_animation_state_update(state, delta);
	spine_skeleton_update(skeleton, delta);
	spine_animation_state_apply(state, skeleton);
	spine_skeleton_update_world_transform(skeleton, SPINE_PHYSICS_UPDATE);
}

int main(int argc, char *argv[]) {
	setlocale(LC_ALL, "C");
	if (argc < 3) {
		fprintf(stderr, "Usage: smoke-test <skeleton-path> <atlas-path|->\n");
		return 1;
	}
	const char *skeletonPath = argv[1], *atlasPath = argv[2];

	spine_atlas_result atlasResult = NULL;
	spine_attachment_loader loader;
	if (strcmp(atlasPath, "-") == 0)
		loader = spine_attachment_loader_base_cast_to_attachment_loader(spine_attachment_loader_base_create());
	else {
		int atlasLength = 0;
		uint8_t *atlasBytes = readFile(atlasPath, &atlasLength);
		if (!atlasBytes) {
			fprintf(stderr, "Unable to read atlas: %s\n", atlasPath);
			return 1;
		}
		char atlasDir[1024] = "";
		const char *lastSlash = strrchr(atlasPath, '/');
		if (lastSlash) {
			size_t dirLength = lastSlash - atlasPath + 1;
			memcpy(atlasDir, atlasPath, dirLength);
			atlasDir[dirLength] = '\0';
		}
		atlasResult = spine_atlas_load_callback((const char *) atlasBytes, atlasDir, loadTexture, unloadTexture);
		free(atlasBytes);
		if (spine_atlas_result_get_error(atlasResult)) {
			fprintf(stderr, "Unable to load atlas: %s\n", spine_atlas_result_get_error(atlasResult));
			return 1;
		}
		loader = spine_attachment_loader_atlas_cast_to_attachment_loader(
			spine_attachment_loader_atlas_create(spine_atlas_result_get_atlas(atlasResult), false));
	}

	int length = 0;
	uint8_t *bytes = readFile(skeletonPath, &length);
	if (!bytes) {
		fprintf(stderr, "Unable to read skeleton: %s\n", skeletonPath);
		return 1;
	}
	spine_skeleton_data data;
	if (strstr(skeletonPath, ".json")) {
		spine_skeleton_json json = spine_skeleton_json_create2(loader, true);
		data = spine_skeleton_json_read_skeleton_data(json, (const char *) bytes);
		if (!data) fprintf(stderr, "Unable to load skeleton: %s\n", spine_skeleton_json_get_error(json));
		spine_skeleton_json_dispose(json);
	} else {
		spine_skeleton_binary binary = spine_skeleton_binary_create2(loader, true);
		data = spine_skeleton_binary_read_skeleton_data(binary, bytes, length);
		if (!data) fprintf(stderr, "Unable to load skeleton: %s\n", spine_skeleton_binary_get_error(binary));
		spine_skeleton_binary_dispose(binary);
	}
	free(bytes);
	if (!data) return 1;

	spine_skeleton_drawable drawable = spine_skeleton_drawable_create(data);
	spine_skeleton skeleton = spine_skeleton_drawable_get_skeleton(drawable);
	spine_animation_state state = spine_skeleton_drawable_get_animation_state(drawable);
	spine_animation_state_data_set_default_mix(spine_skeleton_drawable_get_animation_state_data(drawable), 0.2f);

	int commands = 0, vertices = 0, entries = 0;
	spine_array_skin skins = spine_skeleton_data_get_skins(data);
	spine_skin *skinItems = spine_array_skin_buffer(skins);
	int skinCount = (int) spine_array_skin_size(skins);
	for (int i = 0; i < skinCount; i++) {
		spine_skin_entries skinEntries = spine_skin_get_entries(skinItems[i]);
		for (int ii = 0, n = spine_skin_entries_get_num_entries(skinEntries); ii < n; ii++) {
			spine_skin_entry entry = spine_skin_entries_get_entry(skinEntries, ii);
			if (spine_skin_entry_get_name(entry) && spine_skin_entry_get_slot_index(entry) < 100000) entries++;
		}
		spine_skin_entries_dispose(skinEntries);
		spine_skeleton_set_skin_2(skeleton, skinItems[i]);
		spine_skeleton_setup_pose(skeleton);
		spine_skeleton_update_world_transform(skeleton, SPINE_PHYSICS_UPDATE);
		commands += countCommands(spine_skeleton_drawable_render(drawable), &vertices);
	}

	spine_array_animation animations = spine_skeleton_data_get_animations(data);
	spine_animation *animationItems = spine_array_animation_buffer(animations);
	int animationCount = (int) spine_array_animation_size(animations);
	for (int i = 0; i < animationCount; i++) {
		spine_animation animation = animationItems[i];
		spine_animation_state_set_animation_2(state, 0, animation, false);
		int steps = (int) (spine_animation_get_duration(animation) * 30) + 2;
		if (steps > 600) steps = 600;
		for (int s = 0; s < steps; s++) {
			step(state, skeleton, 1 / 30.0f);
			if (s % 10 == 0) commands += countCommands(spine_skeleton_drawable_render(drawable), &vertices);
		}
		spine_track_entry entry = spine_animation_state_set_animation_2(state, 0, animationItems[(i + 1) % animationCount], true);
		spine_track_entry_set_reverse(entry, true);
		spine_track_entry_set_alpha(spine_animation_state_add_animation_2(state, 1, animationItems[(i + 2) % animationCount], true, 0.1f), 0.5f);
		for (int s = 0; s < 6; s++) step(state, skeleton, 1 / 30.0f);
		commands += countCommands(spine_skeleton_drawable_render(drawable), &vertices);
		spine_animation_state_clear_tracks(state);
	}

	float x, y, width, height;
	spine_skeleton_get_bounds_1(skeleton, &x, &y, &width, &height);
	printf("{\"skins\":%d,\"skinEntries\":%d,\"animations\":%d,\"renderCommands\":%d,\"vertices\":%d}\n", skinCount, entries, animationCount,
		   commands, vertices);

	spine_skeleton_drawable_dispose(drawable);
	spine_skeleton_data_dispose(data);
	if (atlasResult) spine_atlas_result_dispose(atlasResult);
	return 0;
}
