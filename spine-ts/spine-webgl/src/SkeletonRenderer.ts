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

import {
	type Affine2, type Capabilities, type Color, type Disposable, Groups, IntArray, type Marker, Matrix4, type Metrics, PolygonClips,
	RenderCompiler, RenderConfig, RenderSettings, type ShapeAttachment, Shapes, type Skeleton, type SlotData
} from "@esotericsoftware/spine-core";
import { GL_BLEND } from "./GL.js";
import { GLState } from "./GLState.js";
import type { GLTexture } from "./GLTexture.js";
import type { Shader } from "./Shader.js";
import { SpineBatch } from "./SpineBatch.js";
import type { ManagedWebGLRenderingContext } from "./WebGL.js";
import { WebGLCapabilities } from "./WebGLCapabilities.js";
import { WebGLExecutor } from "./WebGLExecutor.js";

/** Renders raster and vector skeleton attachments, with clipping and tint black, using a {@link SpineBatch}, which can also draw
 * the application's other content. Use one renderer for the whole application: each compiles shaders and keeps GPU pages and
 * caches until {@link dispose}.
 *
 * ```
 * batch = new SpineBatch(context);
 * renderer = new SkeletonRenderer(context);
 *
 * renderer.record(skeleton);
 * batch.getProjectionMatrix().set(camera.projectionView);
 * batch.begin();
 * while (renderer.draw(batch)) {}
 * batch.end();
 * ```
 *
 * Skeletons render at {@link draw}, with the batch's matrices and shader at that time. Many skeletons with vector content render
 * much faster when recorded before one draw. {@link prepare} before drawing anything else renders offscreen buffers up front,
 * which is faster on tile-based GPUs. {@link recordShape} records a shape without a skeleton, drawn in order with the skeletons.
 *
 * Skeletons render PMA whether textures are PMA or not. Rendering into a transparent frame buffer yields premultiplied color, to
 * composite with `ONE, ONE_MINUS_SRC_ALPHA`. Custom batch and group clip shaders must follow {@link SpineBatch}'s shader rules.
 *
 * To draw with another batch, use a {@link RenderCompiler} with {@link RenderConfig.raster}, which omits shapes.
 *
 * Sharing the context with another engine: the renderer saves and restores the host's pixel unpack state around its uploads and
 * its WebGL2 vertex array object around {@link SpineBatch.begin} and {@link SpineBatch.end}. After drawing, the current program,
 * the active texture unit and the textures bound to units 0 and {@link GLState.UNIT_CLIP} to {@link GLState.UNIT_FEATHER}, the
 * array and element buffer bindings, and the blend function are left changed: engines that cache GL
 * state must reset their cache (eg three.js `renderer.resetState()`). */
export class SkeletonRenderer implements Disposable {
	readonly context: ManagedWebGLRenderingContext;
	/** @internal */
	readonly glState: GLState;
	/** @internal */
	readonly compiler: RenderCompiler;
	/** @internal */
	readonly executor: WebGLExecutor;
	/** @internal */
	readonly metrics: Metrics;

	/** @internal */
	recording = false;
	/** @internal */
	sectionOpen = false;
	private disposed = false;
	private separators: SlotData[] | null = null;
	/** Section IDs, until their main passes are drawn.
	 * @internal */
	readonly prepared = new IntArray();
	private nextUnit = 0;
	private nextPrepared = 0;
	private hostPmaMode = 0;
	private blendSrc = 0;
	private blendDst = 0;
	private blendSrcAlpha = 0;
	private blendDstAlpha = 0;
	private readonly projection = new Matrix4();

	private warnedDropped = false;

	/** The config may have {@link Groups.Buffered} or {@link Groups.Uncombined} groups, {@link Shapes.Gpu} or {@link Shapes.Omit}
	 * shapes, and {@link PolygonClips.Cpu} polygon clips. {@link RenderConfig.maxRasterVertices} is capped to
	 * {@link SpineBatch.MAX_VERTICES}. Without capabilities, buffered groups and GPU shapes probe the context. The config is
	 * copied: later changes have no effect. With {@link RenderConfig.linearColorSpace} the batch needs a `LINEAR_COLOR` shader, eg
	 * {@link SpineBatch.createDefaultShader}.
	 * @param config A boolean: false disables vector shapes and shape clipped groups,
	 *           true fails if {@link Capabilities.vector} is unavailable. Default is {@link RenderConfig.gpu} with the probed
	 *           capabilities: vector rendering when available.
	 * @throws Error For a config this renderer can't draw, or if the driver rejects the vector shader, even when
	 *            {@link Capabilities.vector} is true. */
	constructor (context: ManagedWebGLRenderingContext, config?: RenderConfig | boolean, capabilities: Capabilities | null = null) {
		this.context = context;
		if (config === undefined)
			config = RenderConfig.gpu(WebGLCapabilities.get(context));
		else if (typeof config === "boolean")
			config = SkeletonRenderer.config(context, config, capabilities);
		this.glState = new GLState(context);
		config = SkeletonRenderer.drawable(context, config);
		this.compiler = new RenderCompiler(config, 0);
		this.executor = new WebGLExecutor(context, this.compiler, this.glState, config.shapes === Shapes.Gpu, config.linearColorSpace);
		this.metrics = this.compiler.getMetrics();
	}

	/** Records the skeleton's current pose, rendered at the next {@link prepare} or {@link draw}. Content is dropped only when the
	 * skeletons exceed the {@link RenderConfig} budgets. Meshes and clipped output over {@link SpineBatch.MAX_VERTICES} draw split
	 * into batches that fit.
	 * @param transform Applied to the skeleton's world coordinates before the batch matrices. May be null.
	 * @throws Error While skeletons are prepared or partly drawn. */
	record (skeleton: Skeleton, transform: Affine2 | null = null) {
		if (!skeleton) throw new Error("skeleton cannot be null.");
		this.beginRecord();
		try {
			this.compiler.record(skeleton, transform, this.separators);
		} catch (ex) {
			this.recording = false;
			throw ex;
		}
	}

	/** Records a shape without a skeleton, rendered at the next {@link prepare} or {@link draw} in order with the skeletons and
	 * shapes recorded before and after it, which it batches with. The transform and color are copied, the rest of the shape is
	 * read when drawn: it must not change until then. See {@link RenderCompiler.recordShape}.
	 * @param transform The shape's local to world transform, in place of a slot bone's world transform, applied before the batch
	 *           matrices. May be null.
	 * @param color Multiplies {@link ShapeAttachment.color}. May be null.
	 * @throws Error For a shape with bones, or while skeletons are prepared or partly drawn. */
	recordShape (shape: ShapeAttachment, transform: Affine2 | null = null, color: Color | null = null) {
		if (!shape) throw new Error("shape cannot be null.");
		this.beginRecord();
		try {
			this.compiler.recordShape(shape, transform, color);
		} catch (ex) {
			this.recording = false;
			throw ex;
		}
	}

	/** Ends a draw run after the skeletons and shapes recorded so far, so {@link draw} returns a marker there for drawing external
	 * content before those recorded next. Every call ends a run: consecutive calls give an empty run between them, and a call
	 * before recording anything gives an empty first run.
	 * @throws Error While skeletons are prepared or partly drawn. */
	endRun () {
		this.beginRecord();
		this.compiler.endRun();
	}

	private beginRecord () {
		if (this.disposed) throw new Error("The renderer is disposed.");
		if (this.sectionOpen || this.prepared.size > 0) throw SkeletonRenderer.pending();
		if (this.recording) return;
		this.nextUnit = 0;
		this.beginRecording();
		this.compiler.begin();
		this.recording = true;
	}

	/** Makes the last recording pending again, to render the same poses at the next {@link prepare} or {@link draw} with the batch
	 * matrices and viewport at that time, eg for another view. Attachment data (shape styles, paints) is read live, but group
	 * bounds are recorded: edits that grow a shape (stroke width, feathers) need a new recording. Skeletons recorded before then
	 * are added to the recording.
	 * @throws Error While skeletons are pending or without a recording. */
	replay () {
		if (this.disposed) throw new Error("The renderer is disposed.");
		if (this.recording || this.sectionOpen || this.prepared.size > 0)
			throw new Error("Skeletons are pending, draw until it returns null before replay.");
		if (this.compiler.unitCount() === 0) throw new Error("There is no recording to replay.");
		this.recording = true;
		this.nextUnit = 0;
		this.beginRecording();
	}

	/** Renders the offscreen buffers of the skeletons recorded and not yet drawn, so {@link draw} draws them without changing the
	 * frame buffer. Optional: call it before drawing anything else to the frame buffer, where tile-based GPUs would otherwise
	 * store the partly drawn frame buffer and load it back. Uses the batch matrices and the frame buffer and viewport
	 * ({@link getGLState}) at this time, which must be the same when drawing. The batch may be drawing, otherwise it is begun and
	 * ended. The offscreen buffers of all the skeletons exist at once, so {@link RenderConfig.maxTargetBytes} applies to them
	 * together: content over it is dropped ({@link getOmitted}).
	 * @throws Error While skeletons are prepared or partly drawn. */
	prepare (batch: SpineBatch) {
		if (!batch) throw new Error("batch cannot be null.");
		if (this.disposed) throw new Error("The renderer is disposed.");
		if (this.sectionOpen || this.prepared.size > 0) throw SkeletonRenderer.pending();
		if (!this.recording) return;
		const begin = !batch.isDrawing();
		if (begin) batch.begin();
		this.beginDraw(batch);
		try {
			const prepared = this.prepared;
			while (this.recording) {
				this.build(batch);
				prepared.add(this.compiler.emit());
			}
			this.executor.prepare(batch, prepared);
			this.endDraw(batch);
			this.executor.restoreHostEquation(batch);
		} catch (ex) {
			this.abandon(batch, ex);
			throw ex;
		} finally {
			if (begin) batch.end();
		}
	}

	/** Draws the next draw run of the skeletons and shapes recorded or prepared and not yet drawn. Without separators or
	 * {@link endRun} that is all of them. Runs end at {@link setSeparators | separators} and at each endRun: call draw until it
	 * returns null. The first call uses the batch shader, blend function, and matrices and the frame buffer, viewport, and
	 * scissor ({@link getGLState}) at that time. After a run the batch is flushed and its blend function and the host blend
	 * equation are restored for drawing external content. That content must restore what it changes of the batch shader, blend
	 * function, and matrices, and of the frame buffer, viewport, scissor, clear color, blend equation, and face culling
	 * ({@link getGLState}). A separator inside a combined group composites the group in two parts.
	 * @returns The marker after the run, valid until the next record, prepare, or draw, or null after the final run or when
	 *          nothing is pending.
	 * @throws Error If the batch is not drawing. */
	draw (batch: SpineBatch): Marker | null {
		if (!batch) throw new Error("batch cannot be null.");
		if (!batch.isDrawing()) throw new Error("batch.begin must be called before draw.");
		if (!this.sectionOpen && !this.recording && this.prepared.size === 0) return null;
		this.beginDraw(batch);
		try {
			const executor = this.executor;
			let marker: number;
			while (true) {
				if (!this.sectionOpen) {
					if (this.nextPrepared < this.prepared.size) {
						executor.beginMain(this.prepared.items[this.nextPrepared++]);
						this.sectionOpen = true;
					} else if (this.recording) {
						this.build(batch);
						this.produce(batch);
						this.restoreBlend(batch);
						executor.restoreHostEquation(batch);
					} else {
						this.endDraw(batch);
						return null;
					}
				}
				marker = executor.drawRun(batch);
				if (marker !== -1) break;
				this.finish(batch);
			}
			// Finishing after the final marker lets recording follow it. Markers outlive the reset.
			if (!this.recording && this.nextPrepared === this.prepared.size && executor.finalRunEmpty()) this.finish(batch);
			executor.clearGroupClip(batch);
			batch.flush();
			this.endDraw(batch);
			batch.applyPending(); // External content may draw with raw GL.
			executor.restoreHostEquation(batch);
			return this.compiler.getCommands().markers[marker];
		} catch (ex) {
			this.abandon(batch, ex);
			throw ex;
		}
	}

	private static pending (): Error {
		return new Error("Skeletons are prepared or partly drawn, draw until it returns null first.");
	}

	private abandon (batch: SpineBatch, cause: unknown) {
		this.recording = false;
		this.sectionOpen = false;
		this.prepared.clear();
		this.nextPrepared = 0;
		try {
			batch.flush();
		} catch (_) { // The cause is rethrown.
			batch.discard();
		}
		const executor = this.executor;
		executor.abandon(batch);
		this.compiler.reset();
		batch.setShader(executor.hostShader);
		batch.getShader().bind(); // Producers and vector passes bind other programs, blend functions, and blending.
		batch.blendChanged();
		const gl = this.context.gl;
		if (batch.isBlendingEnabled())
			gl.enable(GL_BLEND);
		else
			gl.disable(GL_BLEND);
		this.glState.abandon();
		this.endDraw(batch);
	}

	private beginDraw (batch: SpineBatch) {
		if (!this.sectionOpen) this.executor.hostShader = batch.getShader(); // A plan's later runs keep the first run's.
		this.hostPmaMode = batch.pmaMode;
		this.blendSrc = batch.getBlendSrcFunc();
		this.blendDst = batch.getBlendDstFunc();
		this.blendSrcAlpha = batch.getBlendSrcFuncAlpha();
		this.blendDstAlpha = batch.getBlendDstFuncAlpha();
	}

	private endDraw (batch: SpineBatch) {
		this.restoreBlend(batch);
		batch.setPmaMode(this.hostPmaMode);
	}

	private restoreBlend (batch: SpineBatch) {
		batch.setBlendFunctionSeparate(this.blendSrc, this.blendDst, this.blendSrcAlpha, this.blendDstAlpha);
	}

	private finish (batch: SpineBatch) {
		this.executor.finish(batch);
		this.sectionOpen = false;
		if (this.nextPrepared === this.prepared.size) { // A prepared product resets after its last section.
			this.prepared.clear();
			this.nextPrepared = 0;
			this.compiler.reset();
		}
		this.executor.restoreHostEquation(batch);
	}

	/** @internal */
	build (batch: SpineBatch) {
		const glState = this.glState;
		if (this.nextUnit === 0) glState.beginBuild();

		const compiler = this.compiler;
		let vx = 0, vy = 0, vw = 0, vh = 0;
		if (compiler.needsViewport()) {
			glState.ensure(GLState.VIEWPORT);
			vx = glState.baseViewportX;
			vy = glState.baseViewportY;
			vw = glState.baseViewportWidth;
			vh = glState.baseViewportHeight;
		}
		const count = compiler.unitCount();
		const projection = this.projection.set(batch.getProjectionMatrix()).multiply(batch.getTransformMatrix());
		this.nextUnit = compiler.plan(this.nextUnit, count, projection, vx, vy, vw, vh);
		this.recording = this.nextUnit < count;

		const metrics = this.metrics;
		if (RenderSettings.RENDER_METRICS && !this.warnedDropped && (metrics.unsupportedShapes | metrics.unsupportedGroups
			| metrics.droppedScopeBuffers | metrics.droppedGroupClips | metrics.droppedVectorContent) !== 0) {
			this.warnedDropped = true;
			console.error(`SkeletonRenderer: Content omitted: unsupported by the device (shapes: ${metrics.unsupportedShapes}, groups: `
				+ `${metrics.unsupportedGroups}), over resource limits (group buffers: ${metrics.droppedScopeBuffers}, clips: `
				+ `${metrics.droppedGroupClips}, vector content: ${metrics.droppedVectorContent}). Over limits usually means many group `
				+ "clips or combined groups covering large screen areas at once: raise RenderConfig.maxTargetBytes (vector data and "
				+ "meshes: maxDataPageBytes, maxDataPages, maxMeshBytes; huge or extremely magnified shapes: "
				+ "RenderSettings.BUDGET_SHAPE_SEGMENTS).");
		}
	}

	/** @internal */
	produce (batch: SpineBatch) {
		this.executor.begin(this.compiler.emit());
		this.sectionOpen = true;
		this.executor.produce(batch);
	}

	getSeparators (): SlotData[] | null {
		return this.separators;
	}

	/** Sets slots that split the draw order of skeletons recorded afterward into draw runs, each drawn by {@link draw}. Each
	 * separator slot starts a run, even when it doesn't have an attachment visible. */
	setSeparators (separators: SlotData[] | null) {
		this.separators = separators;
	}

	/** The host GL state tracker, owned by this renderer. */
	getGLState (): GLState {
		return this.glState;
	}

	/** The group clip page a marker's {@link Marker.groupClipResource} names, valid as long as the marker, or null. Sample its red
	 * channel at the marker's window mapping. */
	getGroupClipTexture (marker: Marker): GLTexture | null {
		return marker.groupClipResource === -1 ? null : this.executor.texture(marker.groupClipResource);
	}

	/** The shader applying an uncombined group's clip slot to region and mesh attachments, or null for the built-in one. It must
	 * follow {@link SpineBatch}'s shader rules and receives the batch uniforms, plus `u_clip` on texture unit
	 * {@link GLState.UNIT_CLIP}, `u_clipMap` (scale x, y, offset x, y), and `u_viewport` (center x, y, half width, height), any
	 * of which may be unused. Coverage multiplies the premultiplied output and is
	 * `texture2D(u_clip, spineClipCoords(v_position, u_viewport, u_clipMap)).r` from `raster.inc` ({@link WebGLShaders.includes}),
	 * where `v_position = gl_Position.xyw` ({@link SpineBatch.vertexShader} with `WINDOW` defined), as in `raster.frag` with
	 * `GROUP_CLIP`. The renderer doesn't dispose it. */
	setGroupClipShader (shader: Shader | null) {
		this.executor.groupClipShader = shader;
	}

	getGroupClipShader (): Shader | null {
		return this.executor.groupClipShader;
	}

	/** Sets GLSL appended to vector.frag to light shapes, or null for none. It defines
	 * `vec4 shade (vec4 color, vec2 world, vec2 target)` and any uniforms it uses (see vector.frag), which are set on
	 * {@link getVectorShader} outside {@link SpineBatch.begin} and {@link SpineBatch.end}. Its textures use units 1 to 3.
	 * @throws Error While skeletons are prepared or partly drawn, or without vector rendering. */
	setVectorShade (shade: string | null) {
		if (this.sectionOpen || this.prepared.size > 0) throw SkeletonRenderer.pending();
		if (this.executor.vectorShader === null) throw new Error("Vector rendering is disabled.");
		this.executor.setVectorShade(shade);
	}

	/** The vector program, null without vector rendering. Replaced by {@link setVectorShade}. */
	getVectorShader (): Shader | null {
		return this.executor.vectorShader;
	}

	getPmaTextures (): boolean {
		return this.compiler.getPmaTextures();
	}

	/** True if attachment and vector paint textures have premultiplied alpha (Spine's atlas export default), false if straight.
	 * Default is true.
	 * @throws Error For true with {@link RenderConfig.linearColorSpace}, or while skeletons are pending. */
	setPmaTextures (pmaTextures: boolean) {
		if (this.recording || this.sectionOpen || this.prepared.size > 0)
			throw new Error("Skeletons are pending, draw them before changing premultiplied textures.");
		this.compiler.setPmaTextures(pmaTextures);
	}

	/** True if content was omitted since {@link clearOmitted}, unsupported by the device or over the {@link RenderConfig}
	 * budgets. Unlike {@link getMetrics}, works without {@link RenderSettings.RENDER_METRICS}. */
	getOmitted (): boolean {
		return this.compiler.getOmitted();
	}

	clearOmitted () {
		this.compiler.clearOmitted();
	}

	/** Returns the shared live metrics after recomputing their resource byte totals. */
	getMetrics (): Metrics {
		return this.compiler.getMetrics();
	}

	/** Discards skeletons recorded and not yet drawn, releases the skeleton, attachment, and texture references retained from
	 * previous draws, and discards cached vector geometry. GPU resources are kept until {@link dispose}.
	 * @throws Error While skeletons are prepared or partly drawn. */
	clear () {
		if (this.sectionOpen || this.prepared.size > 0) throw SkeletonRenderer.pending();
		this.recording = false;
		this.compiler.clear();
		this.executor.hostShader = null;
	}

	dispose () {
		this.disposed = true;
		this.executor.dispose();
		this.compiler.releaseResources();
	}

	/** Called at a recording's first record or replay, before recording, to start the frame.
	 * @internal */
	beginRecording () {
		this.compiler.beginFrame(this.context.frameId(), Date.now());
	}

	private static config (context: ManagedWebGLRenderingContext, vector: boolean, capabilities: Capabilities | null): RenderConfig {
		const config = RenderConfig.gpu(capabilities ?? WebGLCapabilities.get(context));
		config.shapes = vector ? Shapes.Gpu : Shapes.Omit;
		return config;
	}

	private static drawable (context: ManagedWebGLRenderingContext, config: RenderConfig): RenderConfig {
		config = config.copy();
		config.validate();
		if ((config.groups !== Groups.Buffered && config.groups !== Groups.Uncombined) || config.shapes === Shapes.Paths
			|| config.polygonClips !== PolygonClips.Cpu) {
			throw new Error("SkeletonRenderer draws Buffered or Uncombined groups, Gpu or Omit shapes, and Cpu polygon clips: "
				+ `${Groups[config.groups]}/${Shapes[config.shapes]}/${PolygonClips[config.polygonClips]}`);
		}
		config.maxRasterVertices = Math.min(config.maxRasterVertices, SpineBatch.MAX_VERTICES);
		if (config.capabilities === null && (config.groups === Groups.Buffered || config.shapes === Shapes.Gpu))
			config.capabilities = WebGLCapabilities.get(context);
		return config;
	}
}
