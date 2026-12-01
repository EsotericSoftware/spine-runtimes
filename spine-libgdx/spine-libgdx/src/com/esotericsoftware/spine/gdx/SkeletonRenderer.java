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

package com.esotericsoftware.spine.gdx;

import static com.badlogic.gdx.Gdx.*;
import static com.badlogic.gdx.graphics.GL20.*;
import static com.esotericsoftware.spine.render.RenderSettings.*;

import com.badlogic.gdx.graphics.Color;
import com.badlogic.gdx.graphics.Texture;
import com.badlogic.gdx.graphics.glutils.ShaderProgram;
import com.badlogic.gdx.math.Affine2;
import com.badlogic.gdx.math.Matrix4;
import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.Disposable;
import com.badlogic.gdx.utils.IntArray;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.Skeleton;
import com.esotericsoftware.spine.SlotData;
import com.esotericsoftware.spine.render.Capabilities;
import com.esotericsoftware.spine.render.Marker;
import com.esotericsoftware.spine.render.Metrics;
import com.esotericsoftware.spine.render.RenderCompiler;
import com.esotericsoftware.spine.render.RenderConfig;
import com.esotericsoftware.spine.render.RenderConfig.Groups;
import com.esotericsoftware.spine.render.RenderConfig.PolygonClips;
import com.esotericsoftware.spine.render.RenderConfig.Shapes;
import com.esotericsoftware.spine.render.RenderSettings;
import com.esotericsoftware.spine.vector.ShapeAttachment;

/** Renders raster and vector skeleton attachments, with clipping and tint black, using a {@link SpineBatch}, which can also draw
 * the application's other content. Use one renderer for the whole application: each compiles shaders and keeps GPU pages and
 * caches until {@link #dispose()}. Create and use it on the GL thread.
 * 
 * <pre>
 * batch = new SpineBatch();
 * renderer = new SkeletonRenderer();
 *
 * renderer.record(skeleton);
 * batch.getProjectionMatrix().set(camera.combined);
 * batch.begin();
 * renderer.draw(batch);
 * batch.end();
 * </pre>
 * <p>
 * Skeletons render at {@link #draw(SpineBatch)}, with the batch's matrices and shader at that time. Many skeletons with vector
 * content render much faster when recorded before one draw. {@link #prepare(SpineBatch)} before drawing anything else renders
 * offscreen buffers up front, which is faster on tile-based GPUs. {@link #record(ShapeAttachment, Affine2, Color)} records a
 * shape without a skeleton, drawn in order with the skeletons.
 * <p>
 * Skeletons render PMA whether textures are PMA or not. Rendering into a transparent frame buffer yields premultiplied color, to
 * composite with GL_ONE, GL_ONE_MINUS_SRC_ALPHA. Custom batch and group clip shaders must follow {@link SpineBatch}'s shader
 * rules.
 * <p>
 * To draw with another batch, use a {@link RenderCompiler} with {@link RenderConfig#raster()}, which omits shapes. */
public class SkeletonRenderer implements Disposable {
	final GLState glState;
	final RenderCompiler compiler;
	final GdxExecutor executor;
	final Metrics metrics;

	boolean recording, sectionOpen;
	private boolean disposed;
	private @Null Array<SlotData> separators;
	final IntArray prepared = new IntArray(); // Section IDs, until their main passes are drawn.
	private int nextUnit, nextPrepared;
	private int hostPmaMode, blendSrc, blendDst, blendSrcAlpha, blendDstAlpha;
	private final Matrix4 projection = new Matrix4();

	private boolean warnedDropped;

	/** Creates a renderer with vector support when {@link Capabilities#vector} is available. Requires a current GL context. */
	public SkeletonRenderer () {
		this(RenderConfig.gpu(GdxCapabilities.get()));
	}

	/** Requires a current GL context.
	 * @param vector False disables vector shapes and shape clipped groups, true fails if {@link Capabilities#vector} is
	 *           unavailable.
	 * @throws IllegalStateException If the driver rejects the vector shader, even when {@link Capabilities#vector} is true. */
	public SkeletonRenderer (boolean vector) {
		this(vector, null);
	}

	/** Requires a current GL context when vector is true or to probe the device.
	 * @param capabilities May be null to probe the device. */
	public SkeletonRenderer (boolean vector, @Null Capabilities capabilities) {
		this(config(vector, capabilities));
	}

	/** The config may have {@link Groups#BUFFERED} or {@link Groups#UNCOMBINED} groups, {@link Shapes#GPU} or {@link Shapes#OMIT}
	 * shapes, and {@link PolygonClips#CPU} polygon clips. {@link RenderConfig#maxRasterVertices} is capped to
	 * {@link SpineBatch#MAX_VERTICES}. Without capabilities, buffered groups and GPU shapes probe the device. Requires a current
	 * GL context for GPU shapes or to probe. The config is copied: later changes have no effect. With
	 * {@link RenderConfig#linearColorSpace} the batch needs a {@code LINEAR_COLOR} shader, eg
	 * {@link SpineBatch#createDefaultShader(boolean)}.
	 * @throws IllegalArgumentException For a config this renderer can't draw. */
	public SkeletonRenderer (RenderConfig config) {
		glState = new GLState();
		config = drawable(config);
		compiler = new RenderCompiler(config, 0);
		executor = new GdxExecutor(compiler, glState, config.shapes == Shapes.GPU, config.linearColorSpace);
		metrics = compiler.getMetrics();
	}

	SkeletonRenderer (RenderCompiler compiler, GdxExecutor executor, GLState glState) {
		this.glState = glState;
		this.compiler = compiler;
		this.executor = executor;
		metrics = compiler.getMetrics();
	}

	/** Records the skeleton's current pose, rendered at the next {@link #prepare(SpineBatch)} or {@link #draw(SpineBatch)}.
	 * Content is dropped only when the skeletons exceed the {@link RenderConfig} budgets. Meshes and clipped output over
	 * {@link SpineBatch#MAX_VERTICES} draw split into batches that fit.
	 * @throws IllegalStateException While skeletons are prepared or partly drawn. */
	public void record (Skeleton skeleton) {
		record(skeleton, null);
	}

	/** Like {@link #record(Skeleton)} but with the transform applied to the skeleton's world coordinates before the batch
	 * matrices.
	 * @param transform May be null. */
	public void record (Skeleton skeleton, @Null Affine2 transform) {
		if (skeleton == null) throw new IllegalArgumentException("skeleton cannot be null.");
		beginRecord();
		try {
			compiler.record(skeleton, transform, separators);
		} catch (Throwable ex) {
			recording = false;
			throw ex;
		}
	}

	/** Records a shape without a skeleton, rendered at the next {@link #prepare(SpineBatch)} or {@link #draw(SpineBatch)} in order
	 * with the skeletons and shapes recorded before and after it, which it batches with. The transform and color are copied, the
	 * rest of the shape is read when drawn: it must not change until then. See
	 * {@link RenderCompiler#record(ShapeAttachment, Affine2, Color)}.
	 * @param transform The shape's local to world transform, in place of a slot bone's world transform, applied before the batch
	 *           matrices. May be null.
	 * @param color Multiplies {@link ShapeAttachment#getColor()}. May be null.
	 * @throws IllegalArgumentException For a shape with {@link ShapeAttachment#getBones() bones}.
	 * @throws IllegalStateException While skeletons are prepared or partly drawn. */
	public void record (ShapeAttachment shape, @Null Affine2 transform, @Null Color color) {
		if (shape == null) throw new IllegalArgumentException("shape cannot be null.");
		beginRecord();
		try {
			compiler.record(shape, transform, color);
		} catch (Throwable ex) {
			recording = false;
			throw ex;
		}
	}

	/** Ends a draw run after the skeletons and shapes recorded so far, so {@link #draw(SpineBatch)} returns a marker there for
	 * drawing external content before those recorded next. Every call ends a run: consecutive calls give an empty run between
	 * them, and a call before recording anything gives an empty first run.
	 * @throws IllegalStateException While skeletons are prepared or partly drawn. */
	public void endRun () {
		beginRecord();
		compiler.endRun();
	}

	private void beginRecord () {
		if (disposed) throw new IllegalStateException("The renderer is disposed.");
		if (sectionOpen || prepared.size > 0) throw pending();
		if (recording) return;
		nextUnit = 0;
		beginRecording();
		compiler.begin();
		recording = true;
	}

	/** Makes the last recording pending again, to render the same poses at the next {@link #prepare(SpineBatch)} or
	 * {@link #draw(SpineBatch)} with the batch matrices and viewport at that time, eg for another view. Attachment data (shape
	 * styles, paints) is read live, but group bounds are recorded: edits that grow a shape (stroke width, feathers) need a new
	 * recording. Skeletons recorded before then are added to the recording.
	 * @throws IllegalStateException While skeletons are pending or without a recording. */
	public void replay () {
		if (disposed) throw new IllegalStateException("The renderer is disposed.");
		if (recording || sectionOpen || prepared.size > 0)
			throw new IllegalStateException("Skeletons are pending, draw until it returns null before replay.");
		if (compiler.unitCount() == 0) throw new IllegalStateException("There is no recording to replay.");
		recording = true;
		nextUnit = 0;
		beginRecording();
	}

	/** Renders the offscreen buffers of the skeletons recorded and not yet drawn, so {@link #draw(SpineBatch)} draws them without
	 * changing the frame buffer. Optional: call it before drawing anything else to the frame buffer, where tile-based GPUs would
	 * otherwise store the partly drawn frame buffer and load it back. Uses the batch matrices and the frame buffer and viewport
	 * ({@link #getGLState()}) at this time, which must be the same when drawing. The batch may be drawing, otherwise it is begun
	 * and ended. The offscreen buffers of all the skeletons exist at once, so {@link RenderConfig#maxTargetBytes} applies to them
	 * together: content over it is dropped ({@link #getOmitted()}).
	 * @throws IllegalStateException While skeletons are prepared or partly drawn. */
	public void prepare (SpineBatch batch) {
		if (batch == null) throw new IllegalArgumentException("batch cannot be null.");
		if (disposed) throw new IllegalStateException("The renderer is disposed.");
		if (sectionOpen || prepared.size > 0) throw pending();
		if (!recording) return;
		boolean begin = !batch.isDrawing();
		if (begin) batch.begin();
		beginDraw(batch);
		try {
			IntArray prepared = this.prepared;
			while (recording) {
				build(batch);
				prepared.add(compiler.emit());
			}
			executor.prepare(batch, prepared);
			endDraw(batch);
			executor.restoreHostEquation(batch);
		} catch (Throwable ex) {
			abandon(batch, ex);
			throw ex;
		} finally {
			if (begin) batch.end();
		}
	}

	/** Draws the next draw run of the skeletons and shapes recorded or prepared and not yet drawn. Without separators or
	 * {@link #endRun()} that is all of them. Runs end at {@link #setSeparators(Array) separators} and at each endRun: call draw
	 * until it returns null. The first call uses the batch shader, blend function, and matrices and the frame buffer, viewport,
	 * and scissor ({@link #getGLState()}) at that time. After a run the batch is flushed and its blend function and the host blend
	 * equation are restored for drawing external content. That content must restore what it changes of the batch shader, blend
	 * function, and matrices, and of the frame buffer, viewport, scissor, clear color, blend equation, and face culling
	 * ({@link #getGLState()}). A separator inside a combined group composites the group in two parts.
	 * @return The marker after the run, valid until the next record, prepare, or draw, or null after the final run or when nothing
	 *         is pending.
	 * @throws IllegalStateException If the batch is not drawing. */
	public @Null Marker draw (SpineBatch batch) {
		if (batch == null) throw new IllegalArgumentException("batch cannot be null.");
		if (!batch.isDrawing()) throw new IllegalStateException("batch.begin must be called before draw.");
		if (!sectionOpen && !recording && prepared.size == 0) return null;
		beginDraw(batch);
		try {
			GdxExecutor executor = this.executor;
			int marker;
			while (true) {
				if (!sectionOpen) {
					if (nextPrepared < prepared.size) {
						executor.beginMain(prepared.items[nextPrepared++]);
						sectionOpen = true;
					} else if (recording) {
						build(batch);
						produce(batch);
						restoreBlend(batch);
						executor.restoreHostEquation(batch);
					} else {
						endDraw(batch);
						return null;
					}
				}
				marker = executor.drawRun(batch);
				if (marker != -1) break;
				finish(batch);
			}
			// Finishing after the final marker lets recording follow it. Markers outlive the reset.
			if (!recording && nextPrepared == prepared.size && executor.finalRunEmpty()) finish(batch);
			executor.clearGroupClip(batch);
			batch.flush();
			endDraw(batch);
			batch.applyPending(); // External content may draw with raw GL.
			executor.restoreHostEquation(batch);
			return compiler.getCommands().markers.items[marker];
		} catch (Throwable ex) {
			abandon(batch, ex);
			throw ex;
		}
	}

	private IllegalStateException pending () {
		return new IllegalStateException("Skeletons are prepared or partly drawn, draw until it returns null first.");
	}

	private void abandon (SpineBatch batch, Throwable cause) {
		recording = false;
		sectionOpen = false;
		prepared.clear();
		nextPrepared = 0;
		try {
			batch.flush();
		} catch (Throwable ex) {
			cause.addSuppressed(ex);
			batch.discard();
		}
		GdxExecutor executor = this.executor;
		executor.abandon(batch);
		compiler.reset();
		batch.setShader(executor.hostShader);
		batch.getShader().bind(); // Producers and vector passes bind other programs, blend functions, and blending.
		batch.blendChanged();
		if (batch.isBlendingEnabled())
			gl.glEnable(GL_BLEND);
		else
			gl.glDisable(GL_BLEND);
		glState.abandon();
		endDraw(batch);
	}

	private void beginDraw (SpineBatch batch) {
		if (!sectionOpen) executor.hostShader = batch.getShader(); // A plan's later runs keep the first run's.
		hostPmaMode = batch.pmaMode;
		blendSrc = batch.getBlendSrcFunc();
		blendDst = batch.getBlendDstFunc();
		blendSrcAlpha = batch.getBlendSrcFuncAlpha();
		blendDstAlpha = batch.getBlendDstFuncAlpha();
	}

	private void endDraw (SpineBatch batch) {
		restoreBlend(batch);
		batch.setPmaMode(hostPmaMode);
	}

	private void restoreBlend (SpineBatch batch) {
		batch.setBlendFunctionSeparate(blendSrc, blendDst, blendSrcAlpha, blendDstAlpha);
	}

	private void finish (SpineBatch batch) {
		executor.finish(batch);
		sectionOpen = false;
		if (nextPrepared == prepared.size) { // A prepared product resets after its last section.
			prepared.clear();
			nextPrepared = 0;
			compiler.reset();
		}
		executor.restoreHostEquation(batch);
	}

	void build (SpineBatch batch) {
		GLState glState = this.glState;
		if (nextUnit == 0) glState.beginBuild();

		RenderCompiler compiler = this.compiler;
		int vx = 0, vy = 0, vw = 0, vh = 0;
		if (compiler.needsViewport()) {
			glState.ensure(GLState.VIEWPORT);
			vx = glState.baseViewportX;
			vy = glState.baseViewportY;
			vw = glState.baseViewportWidth;
			vh = glState.baseViewportHeight;
		}
		int count = compiler.unitCount();
		nextUnit = compiler.plan(nextUnit, count, projection.set(batch.getProjectionMatrix()).mul(batch.getTransformMatrix()), vx,
			vy, vw, vh);
		recording = nextUnit < count;

		Metrics metrics = this.metrics;
		if (RENDER_METRICS && !warnedDropped && (metrics.unsupportedShapes | metrics.unsupportedGroups | metrics.droppedScopeBuffers
			| metrics.droppedGroupClips | metrics.droppedVectorContent) != 0) {
			warnedDropped = true;
			app.error("SkeletonRenderer",
				"Content omitted: unsupported by the device (shapes: " + metrics.unsupportedShapes + ", groups: "
					+ metrics.unsupportedGroups + "), over resource limits (group buffers: " + metrics.droppedScopeBuffers
					+ ", clips: " + metrics.droppedGroupClips + ", vector content: " + metrics.droppedVectorContent
					+ "). Over limits usually means many group clips or combined groups covering large screen areas at once: raise"
					+ " RenderConfig.maxTargetBytes (vector data and meshes: maxDataPageBytes, maxDataPages, maxMeshBytes; huge or"
					+ " extremely magnified shapes: RenderSettings.BUDGET_SHAPE_SEGMENTS).");
		}
	}

	void produce (SpineBatch batch) {
		executor.begin(compiler.emit());
		sectionOpen = true;
		executor.produce(batch);
	}

	public @Null Array<SlotData> getSeparators () {
		return separators;
	}

	/** Sets slots that split the draw order of skeletons recorded afterward into draw runs, each drawn by
	 * {@link #draw(SpineBatch)}. Each separator slot starts a run, even when it doesn't have an attachment visible. */
	public void setSeparators (@Null Array<SlotData> separators) {
		this.separators = separators;
	}

	/** The host GL state tracker, owned by this renderer. */
	public GLState getGLState () {
		return glState;
	}

	/** The group clip page a marker's {@link Marker#groupClipResource} names, valid as long as the marker, or null. Sample its red
	 * channel at the marker's window mapping. */
	public @Null Texture getGroupClipTexture (Marker marker) {
		return marker.groupClipResource == -1 ? null : executor.texture(marker.groupClipResource);
	}

	/** The shader applying an uncombined group's clip slot to region and mesh attachments, or null for the built-in one. It must
	 * follow {@link SpineBatch}'s shader rules and receives the batch uniforms, plus {@code u_clip} on texture unit
	 * {@link GLState#UNIT_CLIP}, {@code u_clipMap} (scale x, y, offset x, y), and {@code u_viewport} (center x, y, half width,
	 * height), any of which may be unused. Coverage multiplies the premultiplied output and is
	 * {@code texture2D(u_clip, spineClipCoords(v_position, u_viewport, u_clipMap)).r} from {@code raster.inc}
	 * ({@link GdxShaders#includes(String)}), where {@code v_position = gl_Position.xyw} ({@link SpineBatch#vertexShader()} with
	 * {@code WINDOW} defined), as in {@code raster.frag} with {@code GROUP_CLIP}. The renderer doesn't dispose it. */
	public void setGroupClipShader (@Null ShaderProgram shader) {
		executor.groupClipShader = shader;
	}

	public @Null ShaderProgram getGroupClipShader () {
		return executor.groupClipShader;
	}

	/** Sets GLSL appended to vector.frag to light shapes, or null for none. It defines
	 * {@code vec4 shade (vec4 color, vec2 world, vec2 target)} and any uniforms it uses (see vector.frag), which are set on
	 * {@link #getVectorShader()} outside {@link SpineBatch#begin()} and {@link SpineBatch#end()}. Its textures use units 1 to 3.
	 * @throws IllegalStateException While skeletons are prepared or partly drawn, or without vector rendering. */
	public void setVectorShade (@Null String shade) {
		if (sectionOpen || prepared.size > 0) throw pending();
		if (executor.vectorShader == null) throw new IllegalStateException("Vector rendering is disabled.");
		executor.setVectorShade(shade);
	}

	/** The vector program, null without vector rendering. Replaced by {@link #setVectorShade(String)}. */
	public @Null ShaderProgram getVectorShader () {
		return executor.vectorShader;
	}

	public boolean getPmaTextures () {
		return compiler.getPmaTextures();
	}

	/** True if attachment and vector paint textures have premultiplied alpha (Spine's atlas export default), false if straight.
	 * Default is true.
	 * @throws IllegalArgumentException For true with {@link RenderConfig#linearColorSpace}.
	 * @throws IllegalStateException While skeletons are pending. */
	public void setPmaTextures (boolean pmaTextures) {
		if (recording || sectionOpen || prepared.size > 0)
			throw new IllegalStateException("Skeletons are pending, draw them before changing premultiplied textures.");
		compiler.setPmaTextures(pmaTextures);
	}

	/** True if content was omitted since {@link #clearOmitted()}, unsupported by the device or over the {@link RenderConfig}
	 * budgets. Unlike {@link #getMetrics()}, works without {@link RenderSettings#RENDER_METRICS}. */
	public boolean getOmitted () {
		return compiler.getOmitted();
	}

	public void clearOmitted () {
		compiler.clearOmitted();
	}

	/** Returns the shared live metrics after recomputing their resource byte totals. */
	public Metrics getMetrics () {
		return compiler.getMetrics();
	}

	/** Discards skeletons recorded and not yet drawn, releases the skeleton, attachment, and texture references retained from
	 * previous draws, and discards cached vector geometry. GPU resources are kept until {@link #dispose()}.
	 * @throws IllegalStateException While skeletons are prepared or partly drawn. */
	public void clear () {
		if (sectionOpen || prepared.size > 0) throw pending();
		recording = false;
		compiler.clear();
		executor.hostShader = null;
	}

	public void dispose () {
		disposed = true;
		executor.dispose();
		compiler.releaseResources();
	}

	/** Called at a recording's first record or replay, before recording, to start the frame. */
	void beginRecording () {
		compiler.beginFrame((int)graphics.getFrameId(), System.currentTimeMillis());
	}

	static private RenderConfig config (boolean vector, @Null Capabilities capabilities) {
		RenderConfig config = RenderConfig.gpu(capabilities != null ? capabilities : GdxCapabilities.get());
		config.shapes = vector ? Shapes.GPU : Shapes.OMIT;
		return config;
	}

	static private RenderConfig drawable (RenderConfig config) {
		config = new RenderConfig(config);
		config.validate();
		if ((config.groups != Groups.BUFFERED && config.groups != Groups.UNCOMBINED) || config.shapes == Shapes.PATHS
			|| config.polygonClips != PolygonClips.CPU) {
			throw new IllegalArgumentException("SkeletonRenderer draws BUFFERED or UNCOMBINED groups, GPU or OMIT shapes, and CPU "
				+ "polygon clips: " + config.groups + "/" + config.shapes + "/" + config.polygonClips);
		}
		config.maxRasterVertices = Math.min(config.maxRasterVertices, SpineBatch.MAX_VERTICES);
		if (config.capabilities == null && (config.groups == Groups.BUFFERED || config.shapes == Shapes.GPU))
			config.capabilities = GdxCapabilities.get();
		return config;
	}
}
