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

import type { Affine2, Color, Disposable, RenderConfig, ShapeAttachment, Skeleton, TextureAtlasRegion } from "@esotericsoftware/spine-core";
import { OrthoCamera } from "./Camera.js";
import { GL_ONE, GL_ONE_MINUS_SRC_ALPHA } from "./GL.js";
import type { GLTexture } from "./GLTexture.js";
import type { Shader } from "./Shader.js";
import { ShapeRenderer } from "./ShapeRenderer.js";
import { SkeletonDebugRenderer } from "./SkeletonDebugRenderer.js";
import { SkeletonRenderer } from "./SkeletonRenderer.js";
import { SpineBatch } from "./SpineBatch.js";
import { ManagedWebGLRenderingContext } from "./WebGL.js";

/** Draws skeletons, textures, and shapes with a camera. Skeletons are recorded by {@link drawSkeleton} and drawn together by
 * the {@link SkeletonRenderer} before the next texture or shape draw, or at {@link end}, so consecutive skeletons render
 * faster. Textures are premultiplied on upload ({@link GLTexture}), so drawing uses premultiplied alpha. */
export class SceneRenderer implements Disposable {
	context: ManagedWebGLRenderingContext;
	canvas: HTMLCanvasElement;
	camera: OrthoCamera;
	batch: SpineBatch;
	private shapes: ShapeRenderer;
	private shapesShader: Shader;
	private activeRenderer: SpineBatch | ShapeRenderer | null = null;
	private skeletonsPending = false;
	private maxCanvasWidth = 0;
	private maxCanvasHeight = 0;
	skeletonRenderer: SkeletonRenderer;
	skeletonDebugRenderer: SkeletonDebugRenderer;

	/** @param config The {@link SkeletonRenderer} config. Default is vector rendering when the context supports it. */
	constructor (canvas: HTMLCanvasElement, context: ManagedWebGLRenderingContext | WebGLRenderingContext, config?: RenderConfig) {
		this.canvas = canvas;
		this.context = context instanceof ManagedWebGLRenderingContext ? context : new ManagedWebGLRenderingContext(context);
		this.camera = new OrthoCamera(canvas.width, canvas.height);
		this.batch = new SpineBatch(this.context);
		this.batch.setPmaDrawing(true);
		this.batch.setBlendFunction(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
		this.shapesShader = ShapeRenderer.newShader(this.context);
		this.shapes = new ShapeRenderer(this.context);
		this.skeletonRenderer = new SkeletonRenderer(this.context, config);
		this.skeletonDebugRenderer = new SkeletonDebugRenderer(this.context);
	}

	dispose () {
		this.batch.dispose();
		this.shapes.dispose();
		this.shapesShader.dispose();
		this.skeletonRenderer.dispose();
		this.skeletonDebugRenderer.dispose();
	}

	begin () {
		this.camera.update();
		this.enableRenderer(this.batch);
	}

	/** Records the skeleton's current pose, drawn before the next texture or shape draw, or at {@link end}.
	 * @param transform Applied to the skeleton's world coordinates before the camera. May be null. */
	drawSkeleton (skeleton: Skeleton, transform: Affine2 | null = null) {
		this.enableRenderer(this.batch);
		this.skeletonRenderer.record(skeleton, transform);
		this.skeletonsPending = true;
	}

	/** Records a shape without a skeleton, drawn in order with the skeletons. See {@link SkeletonRenderer.recordShape}. */
	drawShape (shape: ShapeAttachment, transform: Affine2 | null = null, color: Color | null = null) {
		this.enableRenderer(this.batch);
		this.skeletonRenderer.recordShape(shape, transform, color);
		this.skeletonsPending = true;
	}

	drawSkeletonDebug (skeleton: Skeleton, ignoredBones?: Array<string>) {
		this.enableRenderer(this.shapes);
		this.skeletonDebugRenderer.draw(this.shapes, skeleton, ignoredBones);
	}

	drawTexture (texture: GLTexture, x: number, y: number, width: number, height: number, color?: Color) {
		this.beginBatchDraw(color);
		this.batch.draw(texture, x, y, width, height);
	}

	drawTextureUV (texture: GLTexture, x: number, y: number, width: number, height: number, u: number, v: number, u2: number, v2: number, color?: Color) {
		this.beginBatchDraw(color);
		this.batch.drawUV(texture, x, y, width, height, u, v, u2, v2);
	}

	drawTextureRotated (texture: GLTexture, x: number, y: number, width: number, height: number, pivotX: number, pivotY: number, angle: number, color?: Color) {
		this.beginBatchDraw(color);
		this.batch.drawTransformed(texture, x, y, pivotX, pivotY, width, height, 1, 1, angle, 0, 0, texture.getWidth(),
			texture.getHeight(), false, false);
	}

	drawRegion (region: TextureAtlasRegion, x: number, y: number, width: number, height: number, color?: Color) {
		this.beginBatchDraw(color);
		this.batch.drawRegion(region, x, y, width, height);
	}

	line (x: number, y: number, x2: number, y2: number, color?: Color, color2?: Color) {
		this.enableRenderer(this.shapes);
		this.shapes.line(x, y, x2, y2, color);
	}

	triangle (filled: boolean, x: number, y: number, x2: number, y2: number, x3: number, y3: number, color?: Color, color2?: Color, color3?: Color) {
		this.enableRenderer(this.shapes);
		this.shapes.triangle(filled, x, y, x2, y2, x3, y3, color, color2, color3);
	}

	quad (filled: boolean, x: number, y: number, x2: number, y2: number, x3: number, y3: number, x4: number, y4: number, color?: Color, color2?: Color, color3?: Color, color4?: Color) {
		this.enableRenderer(this.shapes);
		this.shapes.quad(filled, x, y, x2, y2, x3, y3, x4, y4, color, color2, color3, color4);
	}

	rect (filled: boolean, x: number, y: number, width: number, height: number, color?: Color) {
		this.enableRenderer(this.shapes);
		this.shapes.rect(filled, x, y, width, height, color);
	}

	rectLine (filled: boolean, x1: number, y1: number, x2: number, y2: number, width: number, color?: Color) {
		this.enableRenderer(this.shapes);
		this.shapes.rectLine(filled, x1, y1, x2, y2, width, color);
	}

	polygon (polygonVertices: ArrayLike<number>, offset: number, count: number, color?: Color) {
		this.enableRenderer(this.shapes);
		this.shapes.polygon(polygonVertices, offset, count, color);
	}

	circle (filled: boolean, x: number, y: number, radius: number, color?: Color, segments: number = 0) {
		this.enableRenderer(this.shapes);
		this.shapes.circle(filled, x, y, radius, color, segments);
	}

	curve (x1: number, y1: number, cx1: number, cy1: number, cx2: number, cy2: number, x2: number, y2: number, segments: number, color?: Color) {
		this.enableRenderer(this.shapes);
		this.shapes.curve(x1, y1, cx1, cy1, cx2, cy2, x2, y2, segments, color);
	}

	/** Draws the recorded skeletons and ends drawing. */
	end () {
		if (this.activeRenderer === this.batch) {
			this.drawSkeletons();
			this.batch.end();
		} else if (this.activeRenderer === this.shapes) this.shapes.end();
		this.activeRenderer = null;
	}

	resize (resizeMode: ResizeMode, worldWidth?: number, worldHeight?: number) {
		const canvas = this.canvas;
		const dpr = this.getSafeDevicePixelRatio(canvas.clientWidth, canvas.clientHeight);
		var w = Math.round(canvas.clientWidth * dpr);
		var h = Math.round(canvas.clientHeight * dpr);
		if (canvas.width !== w || canvas.height !== h) {
			canvas.width = w;
			canvas.height = h;
		}

		if (resizeMode === ResizeMode.FitClip && worldWidth !== undefined && worldHeight !== undefined) {
			const targetRatio = h / w, sourceRatio = worldHeight / worldWidth;
			const scale = targetRatio > sourceRatio ? w / worldWidth : h / worldHeight;
			worldWidth *= scale;
			worldHeight *= scale;
			this.camera.setViewport(worldWidth, worldHeight);
			this.context.gl.viewport((w - worldWidth) / 2, (h - worldHeight) / 2, worldWidth, worldHeight);
		} else {
			if (resizeMode === ResizeMode.Fit) {
				const targetWidth = this.camera.viewportWidth, targetHeight = this.camera.viewportHeight;
				const targetRatio = targetHeight / targetWidth, sourceRatio = h / w;
				const scale = targetRatio < sourceRatio ? targetWidth / w : targetHeight / h;
				this.camera.setViewport(w * scale, h * scale);
			} else if (resizeMode === ResizeMode.Expand)
				this.camera.setViewport(w, h);
			// Nothing to do for stretch, we simply apply the viewport size of the camera.

			this.context.gl.viewport(0, 0, w, h);
		}
		this.camera.update();
	}

	private getSafeDevicePixelRatio (cssWidth: number, cssHeight: number): number {
		const dpr = window.devicePixelRatio || 1;
		if (cssWidth <= 0 || cssHeight <= 0) return dpr;

		if (this.maxCanvasWidth === 0 || this.maxCanvasHeight === 0) {
			const gl = this.context.gl;
			const maxRenderbufferSize = gl.getParameter(gl.MAX_RENDERBUFFER_SIZE);
			const maxViewportDims = gl.getParameter(gl.MAX_VIEWPORT_DIMS);
			this.maxCanvasWidth = Math.min(maxRenderbufferSize, maxViewportDims[0]);
			this.maxCanvasHeight = Math.min(maxRenderbufferSize, maxViewportDims[1]);
		}

		return Math.min(dpr, this.maxCanvasWidth / cssWidth, this.maxCanvasHeight / cssHeight);
	}

	/** Draws the recorded skeletons, then sets the batch color, premultiplied. */
	private beginBatchDraw (color?: Color) {
		this.enableRenderer(this.batch);
		this.drawSkeletons();
		if (color)
			this.batch.setColor(color.r * color.a, color.g * color.a, color.b * color.a, color.a);
		else
			this.batch.setColor(1, 1, 1, 1);
	}

	private drawSkeletons () {
		if (!this.skeletonsPending) return;
		this.skeletonsPending = false;
		while (this.skeletonRenderer.draw(this.batch)) {
			// Draw every run: SceneRenderer doesn't set separators or end runs.
		}
	}

	private enableRenderer (renderer: SpineBatch | ShapeRenderer) {
		if (this.activeRenderer === renderer) return;
		this.end();
		if (renderer === this.batch) {
			this.batch.setProjectionMatrix(this.camera.projectionView);
			this.batch.begin();
			this.activeRenderer = this.batch;
		} else {
			this.shapesShader.bind();
			this.shapesShader.setUniformMatrix("u_projTrans", this.camera.projectionView);
			this.shapes.begin(this.shapesShader);
			this.activeRenderer = this.shapes;
		}
	}
}

export enum ResizeMode {
	Stretch,
	Expand,
	Fit,
	FitClip,
}
