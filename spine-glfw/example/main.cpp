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

#include <glbinding/glbinding.h>
#include <glbinding/gl/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <iostream>
#include <spine-glfw.h>

using namespace spine;

int width = 800, height = 600;
AnimationState *globalAnimationState = nullptr;

void key_callback(GLFWwindow *window, int key, int scancode, int action, int mods) {
	SP_UNUSED(window);
	SP_UNUSED(scancode);
	SP_UNUSED(mods);
	if (action == GLFW_PRESS && key == GLFW_KEY_SPACE && globalAnimationState) {
		globalAnimationState->setAnimation(0, "walk", true);
	}
}

GLFWwindow *init_glfw() {
	if (!glfwInit()) {
		std::cerr << "Failed to initialize GLFW" << std::endl;
		return nullptr;
	}
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	GLFWwindow *window = glfwCreateWindow(width, height, "spine-glfw", NULL, NULL);
	if (!window) {
		std::cerr << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return nullptr;
	}
	glfwMakeContextCurrent(window);
	glbinding::initialize(glfwGetProcAddress);
	return window;
}

int main() {
	// Initialize GLFW and glbinding
	GLFWwindow *window = init_glfw();
	if (!window) return -1;

	spine_enable_debug_extension(true);

	// We use a y-down coordinate system, see renderer_set_viewport_size()
	Bone::setYDown(true);

	{
		// Load the atlas and the skeleton data
		GlTextureLoader textureLoader;
		Atlas *atlas = new Atlas("data/spineboy-pma.atlas", &textureLoader);
		SkeletonBinary binary(*atlas);
		// SkeletonData *skeletonData = binary.readSkeletonDataFile("data/spineboy-pro.skel");

		SkeletonJson json(*atlas);
		SkeletonData *skeletonData = json.readSkeletonDataFile("data/spineboy-pro.json");

		// Create a skeleton from the data, set the skeleton's position to the bottom center of
		// the screen and scale it to make it smaller.
		Skeleton skeleton(*skeletonData);
		skeleton.setPosition(width / 2, height - 100);
		skeleton.setScaleX(0.3);
		skeleton.setScaleY(0.3);
		skeleton.setupPose();

		// Create an AnimationState to drive animations on the skeleton. Start directly with the
		// non-looping "death" animation so its playback can be inspected in isolation, then loop
		// "run" afterwards.
		AnimationStateData animationStateData(*skeletonData);
		animationStateData.setDefaultMix(0.2f);
		AnimationState animationState(animationStateData);
		globalAnimationState = &animationState;
		animationState.setAnimation(0, "death", false);
		animationState.addAnimation(0, "run", true, 0)
			.setListener([](AnimationState *state, EventType type, TrackEntry *entry, Event *event, void *userData) {
				SP_UNUSED(state);
				SP_UNUSED(entry);
				SP_UNUSED(event);
				SP_UNUSED(userData);
				if (type == EventType_Event) {
					printf("Custom event fired: %s\n", event->getData().getName().buffer());
				}
			});

		// Create the renderer and set the viewport size to match the window size. This sets up a
		// pixel perfect orthogonal projection for 2D rendering.
		renderer_t *renderer = renderer_create();
		renderer_set_viewport_size(renderer, width, height);

		// Set up keyboard callback. When space is pressed, we switch to the "walk" animation.
		glfwSetKeyCallback(window, key_callback);

		// Rendering loop
		double lastTime = glfwGetTime();
		while (!glfwWindowShouldClose(window)) {
			// Calculate the delta time in seconds
			double currTime = glfwGetTime();
			float delta = currTime - lastTime;
			lastTime = currTime;

			// Update and apply the animation state to the skeleton
			animationState.update(delta);
			animationState.apply(skeleton);

			// Update the skeleton time (used for physics)
			skeleton.update(delta);

			// Calculate the new pose
			skeleton.updateWorldTransform(spine::Physics_Update);

			// Clear the screen
			gl::glClear(gl::GL_COLOR_BUFFER_BIT);

			// Render the skeleton in its current pose
			renderer_draw(renderer, &skeleton, true);

			// Present the rendering results and poll for events
			glfwSwapBuffers(window);
			glfwPollEvents();
		}

		// Dispose everything
		globalAnimationState = nullptr;
		renderer_dispose(renderer);
		delete skeletonData;
		delete atlas;
	}

	// Kill the window and GLFW
	spine_report_leaks();
	glfwTerminate();
	return 0;
}
