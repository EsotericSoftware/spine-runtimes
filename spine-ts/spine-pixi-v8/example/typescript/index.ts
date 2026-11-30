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

import { Spine } from '@esotericsoftware/spine-pixi-v8';
import { Application, Assets } from 'pixi.js';

/** The PixiJS app Application instance, shared across the project */
export const app = new Application();

/** Setup app and initialise assets */
async function init () {
	await app.init({
		width: window.innerWidth,
		height: window.innerHeight,
		resolution: window.devicePixelRatio || 1,
		autoDensity: true,
		resizeTo: window,
		backgroundColor: 0x2c3e50,
		hello: true,
	})

	// Add pixi canvas element (app.view) to the document's body
	document.body.appendChild(app.canvas);

	// Pre-load the skeleton data and atlas. You can also load .json skeleton data.
	Assets.add({ alias: "spineboyData", src: "assets/spineboy-pro.skel" });
	Assets.add({ alias: "spineboyAtlas", src: "assets/spineboy-pma.atlas" });
	await Assets.load(["spineboyData", "spineboyAtlas"]);

	// Create the spine display object
	const spineboy = new Spine({
		atlas: "spineboyAtlas",
		skeleton: "spineboyData",
		scale: 0.5,
	});

	// Set the default mix time to use when transitioning
	// from one animation to the next.
	spineboy.state.data.defaultMix = 0.2;

	// Center the spine object on screen.
	spineboy.x = window.innerWidth / 2;
	spineboy.y = window.innerHeight / 2 + spineboy.getBounds().height / 2;

	// Set animation "cape-follow-example" on track 0, looped.
	spineboy.state.setAnimation(0, "run", true);

	// Add the display object to the stage.
	app.stage.addChild(spineboy);
}

// Init everything
init();