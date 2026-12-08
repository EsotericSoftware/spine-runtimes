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

import * as THREE from "three";
import * as spine from "@esotericsoftware/spine-threejs";
import { OrbitControls } from 'three/examples/jsm/controls/OrbitControls.js';

let scene: THREE.Scene;
let camera: THREE.PerspectiveCamera;
let renderer: THREE.WebGLRenderer;
let geometry, material, mesh, skeletonMesh: spine.SkeletonMesh;
let atlas;
let atlasLoader;
let assetManager: spine.AssetManager;
let canvas: HTMLCanvasElement;
let controls: OrbitControls;
let lastFrameTime = Date.now() / 1000;

const baseUrl = "/assets/";
const skeletonFile = "raptor-pro.json";
const atlasFile = skeletonFile
	.replace("-pro", "")
	.replace("-ess", "")
	.replace(".json", ".atlas");
const animation = "walk";

function init () {
	// create the THREE.JS camera, scene and renderer (WebGL)
	const width = window.innerWidth,
		height = window.innerHeight;
	camera = new THREE.PerspectiveCamera(75, width / height, 1, 3000);
	camera.position.y = 100;
	camera.position.z = 400;
	scene = new THREE.Scene();
	renderer = new THREE.WebGLRenderer();
	renderer.setSize(width, height);
	document.body.appendChild(renderer.domElement);
	canvas = renderer.domElement;
	controls = new OrbitControls(camera, renderer.domElement);

	// LIGHTS - Ambient
	const ambientLight = new THREE.AmbientLight(0xffffff, 7.0)
	scene.add(ambientLight)

	// LIGHTS - spotLight
	const spotLight = new THREE.SpotLight(0xffffff, 5, 1200, Math.PI / 4, 0, 0)
	spotLight.position.set(0, 1000, 0)
	spotLight.castShadow = true
	spotLight.shadow.mapSize.set(8192, 8192)
	spotLight.shadow.bias = -0.00001;
	scene.add(spotLight)

	// load the assets required to display the Raptor model
	assetManager = new spine.AssetManager(baseUrl);
	assetManager.loadText(skeletonFile);
	assetManager.loadTextureAtlas(atlasFile);

	requestAnimationFrame(load);
}

function load () {
	if (assetManager.isLoadingComplete()) {
		// Add a box to the scene to which we attach the skeleton mesh
		geometry = new THREE.BoxGeometry(200, 200, 200);
		material = new THREE.MeshBasicMaterial({
			color: 0xff0000,
			wireframe: true,
		});
		mesh = new THREE.Mesh(geometry, material);
		scene.add(mesh);

		// Load the texture atlas using name.atlas and name.png from the AssetManager.
		// The function passed to TextureAtlas is used to resolve relative paths.
		atlas = assetManager.require(atlasFile);

		// Create an AttachmentLoaderAtlas that resolves region, mesh, boundingbox and path attachments
		atlasLoader = new spine.AttachmentLoaderAtlas(atlas);

		// Create a SkeletonJson instance for parsing the .json file.
		const skeletonJson = new spine.SkeletonJson(atlasLoader);

		// Set the scale to apply during parsing, parse the file, and create a new skeleton.
		skeletonJson.scale = 0.4;
		const skeletonData = skeletonJson.readSkeletonData(
			assetManager.require(skeletonFile)
		);

		// Create a SkeletonMesh from the data and attach it to the scene
		skeletonMesh = new spine.SkeletonMesh({
			skeletonData,
			materialFactory (parameters) {
				return new THREE.MeshStandardMaterial({ ...parameters, metalness: .5 });
			},
		});
		skeletonMesh.state.setAnimation(0, animation, true);
		mesh.add(skeletonMesh);

		requestAnimationFrame(render);
	} else requestAnimationFrame(load);
}

const lastTime = Date.now();
function render () {
	// calculate delta time for animation purposes
	const now = Date.now() / 1000;
	const delta = now - lastFrameTime;
	lastFrameTime = now;

	// resize canvas to use full page, adjust camera/renderer
	resize();

	// Update orbital controls
	controls.update();

	// update the animation
	skeletonMesh.update(delta);

	// render the scene
	renderer.render(scene, camera);

	requestAnimationFrame(render);
}

function resize () {
	const w = window.innerWidth;
	const h = window.innerHeight;
	if (canvas.width != w || canvas.height != h) {
		canvas.width = w;
		canvas.height = h;
	}

	camera.aspect = w / h;
	camera.updateProjectionMatrix();

	renderer.setSize(w, h);
}

init();