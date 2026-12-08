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

import type { Disposable, Restorable } from "@esotericsoftware/spine-core";

let lastFrameTime: number | null = null, frameCount = 0;

/** A new id each animation frame: `document.timeline.currentTime` is the same for every callback of a frame. Without a
 * timeline, each call is a new frame. */
function timelineFrameId (): number {
	const time = typeof document !== "undefined" && document.timeline ? document.timeline.currentTime : null;
	if (time === null || time !== lastFrameTime) {
		lastFrameTime = time as number | null;
		frameCount++;
	}
	return frameCount;
}

export class ManagedWebGLRenderingContext implements Disposable, Restorable {
	public canvas: HTMLCanvasElement | OffscreenCanvas;
	public gl: WebGLRenderingContext;
	/** The same context when it is WebGL2, else null. */
	public gl2: WebGL2RenderingContext | null;
	private restorables = [] as Restorable[];
	/** Returns the host's frame counter: the same value for all rendering in a frame, a different
	 * one the next frame. The renderer evicts idle caches by it. The default changes with `document.timeline.currentTime`, so
	 * a host should set a counter when it renders several frames without returning to the browser (eg offscreen captures), when
	 * it renders from timers in a hidden tab (the timeline doesn't advance), and in a Worker or anywhere without a document
	 * timeline (there each call is a new frame, so idle caches would be evicted after a few real frames). */
	frameId: () => number = timelineFrameId;
	private uploadFlipY = false;
	private uploadPremultiply = false;
	private uploadRowLength = 0;
	private uploadSkipRows = 0;
	private uploadSkipPixels = 0;
	private uploadBuffer: WebGLBuffer | null = null;
	private hostVertexArray: WebGLVertexArrayObject | null = null;
	private vertexArrayDepth = 0;

	constructor (canvasOrContext: HTMLCanvasElement | WebGLRenderingContext, contextConfig: WebGLContextAttributes = { alpha: true }) {
		if (!((canvasOrContext instanceof WebGLRenderingContext) || (typeof WebGL2RenderingContext !== 'undefined' && canvasOrContext instanceof WebGL2RenderingContext))) {
			const canvas: HTMLCanvasElement = canvasOrContext;
			this.gl = <WebGLRenderingContext>(canvas.getContext("webgl2", contextConfig) || canvas.getContext("webgl", contextConfig));
			this.canvas = canvas;
			canvas.addEventListener("webglcontextlost", this.contextLostHandler);
			canvas.addEventListener("webglcontextrestored", this.contextRestoredHandler);
		} else {
			this.gl = canvasOrContext;
			this.canvas = this.gl.canvas;
		}
		this.gl2 = typeof WebGL2RenderingContext !== "undefined" && this.gl instanceof WebGL2RenderingContext ? this.gl : null;
	}

	private contextLostHandler = (e: Event) => {
		if (e) e.preventDefault();
	}

	private contextRestoredHandler = () => {
		this.restore();
	}

	restore (): void {
		for (let i = 0, n = this.restorables.length; i < n; i++)
			this.restorables[i].restore();
	}

	dispose (): void {
		this.canvas.removeEventListener("webglcontextlost", this.contextLostHandler);
		this.canvas.removeEventListener("webglcontextrestored", this.contextRestoredHandler);
	}

	/** Sets the pixel unpack state to the defaults the renderer's texture uploads expect, saving the host's: flip Y and premultiply
	 * alpha off and, on WebGL2, no row length, skips, or pixel unpack buffer. Hosts sharing the context (eg engines that flip
	 * images) may leave them set, which would corrupt the uploads or make them fail. Call {@link endUpload} after the upload. */
	beginUpload () {
		const gl = this.gl;
		this.uploadFlipY = gl.getParameter(gl.UNPACK_FLIP_Y_WEBGL);
		this.uploadPremultiply = gl.getParameter(gl.UNPACK_PREMULTIPLY_ALPHA_WEBGL);
		if (this.uploadFlipY) gl.pixelStorei(gl.UNPACK_FLIP_Y_WEBGL, false);
		if (this.uploadPremultiply) gl.pixelStorei(gl.UNPACK_PREMULTIPLY_ALPHA_WEBGL, false);
		const gl2 = this.gl2;
		if (gl2) {
			this.uploadRowLength = gl2.getParameter(gl2.UNPACK_ROW_LENGTH);
			this.uploadSkipRows = gl2.getParameter(gl2.UNPACK_SKIP_ROWS);
			this.uploadSkipPixels = gl2.getParameter(gl2.UNPACK_SKIP_PIXELS);
			this.uploadBuffer = gl2.getParameter(gl2.PIXEL_UNPACK_BUFFER_BINDING);
			if (this.uploadRowLength !== 0) gl2.pixelStorei(gl2.UNPACK_ROW_LENGTH, 0);
			if (this.uploadSkipRows !== 0) gl2.pixelStorei(gl2.UNPACK_SKIP_ROWS, 0);
			if (this.uploadSkipPixels !== 0) gl2.pixelStorei(gl2.UNPACK_SKIP_PIXELS, 0);
			if (this.uploadBuffer !== null) gl2.bindBuffer(gl2.PIXEL_UNPACK_BUFFER, null);
		}
	}

	/** Unbinds the host's WebGL2 vertex array object, if any, for drawing with the default vertex array: the renderer's buffer and
	 * attribute setup would otherwise change the host's. Calls nest, {@link endVertexArray} rebinds it after the outermost. */
	beginVertexArray () {
		const gl2 = this.gl2;
		if (!gl2 || this.vertexArrayDepth++ > 0) return;
		this.hostVertexArray = gl2.getParameter(gl2.VERTEX_ARRAY_BINDING);
		if (this.hostVertexArray !== null) gl2.bindVertexArray(null);
	}

	/** Rebinds the host's vertex array object unbound by {@link beginVertexArray}. */
	endVertexArray () {
		const gl2 = this.gl2;
		if (!gl2 || --this.vertexArrayDepth > 0) return;
		if (this.hostVertexArray !== null) gl2.bindVertexArray(this.hostVertexArray);
		this.hostVertexArray = null;
	}

	/** Restores the host's pixel unpack state saved by {@link beginUpload}. */
	endUpload () {
		const gl = this.gl;
		if (this.uploadFlipY) gl.pixelStorei(gl.UNPACK_FLIP_Y_WEBGL, true);
		if (this.uploadPremultiply) gl.pixelStorei(gl.UNPACK_PREMULTIPLY_ALPHA_WEBGL, true);
		const gl2 = this.gl2;
		if (gl2) {
			if (this.uploadRowLength !== 0) gl2.pixelStorei(gl2.UNPACK_ROW_LENGTH, this.uploadRowLength);
			if (this.uploadSkipRows !== 0) gl2.pixelStorei(gl2.UNPACK_SKIP_ROWS, this.uploadSkipRows);
			if (this.uploadSkipPixels !== 0) gl2.pixelStorei(gl2.UNPACK_SKIP_PIXELS, this.uploadSkipPixels);
			if (this.uploadBuffer !== null) gl2.bindBuffer(gl2.PIXEL_UNPACK_BUFFER, this.uploadBuffer);
		}
	}

	addRestorable (restorable: Restorable) {
		this.restorables.push(restorable);
	}

	removeRestorable (restorable: Restorable) {
		const index = this.restorables.indexOf(restorable);
		if (index > -1) this.restorables.splice(index, 1);
	}

}
