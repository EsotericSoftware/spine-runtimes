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

import java.nio.FloatBuffer;
import java.nio.IntBuffer;

import com.badlogic.gdx.utils.BufferUtils;

/** Tracks the host framebuffer, viewport, scissor, clear color, blend equation, and face culling, which the renderer changes and
 * restores. See {@link SkeletonRenderer#getGLState()}.
 * <p>
 * Undeclared state is queried from GL at most once per recording, only when rendering needs it. A query waits for a threaded
 * driver to catch up, so a host that tracks this state should declare it. Declarations are the host state restored after renderer
 * work, take effect immediately, remain until undeclared, and must be kept current by the host. An undeclared blend equation is
 * assumed to be GL_FUNC_ADD. */
public class GLState {
	/** Diagnostic build switch that throws when declared state doesn't match GL. */
	static public final boolean DEBUG_GLSTATE = false;

	/** Texture units of the renderer's samplers. Units 1-3 are left to batch shaders. Raster and vector clips share a unit. */
	static public final int UNIT_DATA = 0, UNIT_CLIP = 4, UNIT_PAINT = 5, UNIT_FEATHER = 6;

	static final int TARGET = 1, VIEWPORT = 2, SCISSOR = 4, CLEAR_COLOR = 8, BLEND_EQUATION = 16, CULL_FACE = 32;

	private int declared, known;

	private int baseTarget;
	int baseViewportX, baseViewportY, baseViewportWidth, baseViewportHeight;
	boolean baseScissor;
	int baseScissorX, baseScissorY, baseScissorWidth, baseScissorHeight;
	private float baseClearR, baseClearG, baseClearB, baseClearA;
	int baseEquationRgb = GL_FUNC_ADD, baseEquationAlpha = GL_FUNC_ADD;
	private boolean baseCull;

	private int targetHandle;
	int viewportX, viewportY, viewportWidth, viewportHeight;
	boolean scissor;
	int scissorX, scissorY, scissorWidth, scissorHeight;
	float clearR, clearG, clearB, clearA;
	int equationRgb = GL_FUNC_ADD, equationAlpha = GL_FUNC_ADD;
	private boolean cull;

	private final IntBuffer intBuffer = BufferUtils.newIntBuffer(16);
	private final FloatBuffer floatBuffer = BufferUtils.newFloatBuffer(16);

	GLState () {
	}

	public void declareTarget (int framebuffer) {
		declared |= TARGET;
		baseTarget = framebuffer;
		targetHandle = framebuffer;
	}

	public void declareViewport (int x, int y, int width, int height) {
		declared |= VIEWPORT;
		baseViewportX = x;
		baseViewportY = y;
		baseViewportWidth = width;
		baseViewportHeight = height;
		viewportX = x;
		viewportY = y;
		viewportWidth = width;
		viewportHeight = height;
	}

	/** Declares the current host scissor test and box, including when disabled. */
	public void declareScissor (boolean enabled, int x, int y, int width, int height) {
		declared |= SCISSOR;
		baseScissor = enabled;
		baseScissorX = x;
		baseScissorY = y;
		baseScissorWidth = width;
		baseScissorHeight = height;
		scissor = enabled;
		scissorX = x;
		scissorY = y;
		scissorWidth = width;
		scissorHeight = height;
	}

	public void declareClearColor (float r, float g, float b, float a) {
		declared |= CLEAR_COLOR;
		baseClearR = r;
		baseClearG = g;
		baseClearB = b;
		baseClearA = a;
		clearR = r;
		clearG = g;
		clearB = b;
		clearA = a;
	}

	public void declareBlendEquation (int rgb, int alpha) {
		declared |= BLEND_EQUATION;
		baseEquationRgb = rgb;
		baseEquationAlpha = alpha;
		equationRgb = rgb;
		equationAlpha = alpha;
	}

	public void declareCullFace (boolean enabled) {
		declared |= CULL_FACE;
		baseCull = enabled;
		cull = enabled;
	}

	/** Resumes framebuffer queries at the next recording. */
	public void undeclareTarget () {
		declared &= ~TARGET;
	}

	/** Resumes viewport queries at the next recording. */
	public void undeclareViewport () {
		declared &= ~VIEWPORT;
	}

	/** Resumes scissor queries at the next recording. */
	public void undeclareScissor () {
		declared &= ~SCISSOR;
	}

	/** Resumes clear color queries at the next recording. */
	public void undeclareClearColor () {
		declared &= ~CLEAR_COLOR;
	}

	/** Resumes assuming GL_FUNC_ADD at the next recording. */
	public void undeclareBlendEquation () {
		declared &= ~BLEND_EQUATION;
	}

	/** Resumes face culling queries at the next recording. */
	public void undeclareCullFace () {
		declared &= ~CULL_FACE;
	}

	/** Resumes queries for all components at the next recording. */
	public void undeclareAll () {
		declared = 0;
	}

	void beginBuild () {
		known = declared;
		if ((declared & BLEND_EQUATION) == 0) {
			baseEquationRgb = equationRgb = GL_FUNC_ADD;
			baseEquationAlpha = equationAlpha = GL_FUNC_ADD;
		}
		if (DEBUG_GLSTATE) verify();
	}

	void ensure (int components) {
		int missing = components & ~known;
		if (missing == 0) return;
		known |= missing;
		for (int component = TARGET; component <= CULL_FACE; component <<= 1)
			if ((missing & component) != 0) query(component);
		if (DEBUG_GLSTATE) verify();
	}

	void query (int component) {
		IntBuffer intBuffer = this.intBuffer;
		intBuffer.clear();
		switch (component) {
		case TARGET -> {
			gl.glGetIntegerv(GL_FRAMEBUFFER_BINDING, intBuffer);
			baseTarget = targetHandle = intBuffer.get(0);
		}
		case VIEWPORT -> {
			gl.glGetIntegerv(GL_VIEWPORT, intBuffer);
			baseViewportX = viewportX = intBuffer.get(0);
			baseViewportY = viewportY = intBuffer.get(1);
			baseViewportWidth = viewportWidth = intBuffer.get(2);
			baseViewportHeight = viewportHeight = intBuffer.get(3);
		}
		case SCISSOR -> {
			baseScissor = scissor = gl.glIsEnabled(GL_SCISSOR_TEST);
			gl.glGetIntegerv(GL_SCISSOR_BOX, intBuffer); // Even when disabled, producer clears change the box.
			baseScissorX = scissorX = intBuffer.get(0);
			baseScissorY = scissorY = intBuffer.get(1);
			baseScissorWidth = scissorWidth = intBuffer.get(2);
			baseScissorHeight = scissorHeight = intBuffer.get(3);
		}
		case CLEAR_COLOR -> {
			FloatBuffer floatBuffer = this.floatBuffer;
			floatBuffer.clear();
			gl.glGetFloatv(GL_COLOR_CLEAR_VALUE, floatBuffer);
			baseClearR = clearR = floatBuffer.get(0);
			baseClearG = clearG = floatBuffer.get(1);
			baseClearB = clearB = floatBuffer.get(2);
			baseClearA = clearA = floatBuffer.get(3);
		}
		case CULL_FACE -> baseCull = cull = gl.glIsEnabled(GL_CULL_FACE);
		}
	}

	void restore () {
		target(baseTarget);
		restoreView();
	}

	void abandon () {
		int known = this.known;
		if ((known & TARGET) != 0) target(baseTarget);
		if ((known & VIEWPORT) != 0) viewport(baseViewportX, baseViewportY, baseViewportWidth, baseViewportHeight);
		if ((known & SCISSOR) != 0) {
			scissorBox(baseScissorX, baseScissorY, baseScissorWidth, baseScissorHeight);
			scissorTest(baseScissor);
		}
		if ((known & CLEAR_COLOR) != 0) clearColor(baseClearR, baseClearG, baseClearB, baseClearA);
		if ((known & CULL_FACE) != 0) cullFace(baseCull);
		blendEquation(baseEquationRgb, baseEquationAlpha);
	}

	void restoreView () {
		viewport(baseViewportX, baseViewportY, baseViewportWidth, baseViewportHeight);
		restoreScissor();
		clearColor(baseClearR, baseClearG, baseClearB, baseClearA);
	}

	void restoreScissor () {
		scissorBox(baseScissorX, baseScissorY, baseScissorWidth, baseScissorHeight);
		scissorTest(baseScissor);
	}

	/** True when the scissor differs from the host's. */
	boolean scissorChanged () {
		return scissor != baseScissor || scissorX != baseScissorX || scissorY != baseScissorY || scissorWidth != baseScissorWidth
			|| scissorHeight != baseScissorHeight;
	}

	void target (int framebuffer) {
		targetHandle = framebuffer;
		gl.glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
	}

	void viewport (int x, int y, int width, int height) {
		viewportX = x;
		viewportY = y;
		viewportWidth = width;
		viewportHeight = height;
		gl.glViewport(x, y, width, height);
	}

	void scissorTest (boolean enabled) {
		scissor = enabled;
		if (enabled)
			gl.glEnable(GL_SCISSOR_TEST);
		else
			gl.glDisable(GL_SCISSOR_TEST);
	}

	void scissorBox (int x, int y, int width, int height) {
		scissorX = x;
		scissorY = y;
		scissorWidth = width;
		scissorHeight = height;
		gl.glScissor(x, y, width, height);
	}

	void blendEquation (int rgb, int alpha) {
		if (equationRgb == rgb && equationAlpha == alpha) return;
		equationRgb = rgb;
		equationAlpha = alpha;
		gl.glBlendEquationSeparate(rgb, alpha);
	}

	void cullFace (boolean enabled) {
		ensure(CULL_FACE);
		if (cull == enabled) return;
		cull = enabled;
		if (enabled)
			gl.glEnable(GL_CULL_FACE);
		else
			gl.glDisable(GL_CULL_FACE);
	}

	void restoreCullFace () {
		cullFace(baseCull);
	}

	void clearColor (float r, float g, float b, float a) {
		clearR = r;
		clearG = g;
		clearB = b;
		clearA = a;
		gl.glClearColor(r, g, b, a);
	}

	private void verify () {
		IntBuffer intBuffer = this.intBuffer;
		int declared = this.declared;
		intBuffer.clear();
		gl.glGetIntegerv(GL_BLEND_EQUATION_RGB, intBuffer);
		int equationRgb = intBuffer.get(0);
		intBuffer.clear();
		gl.glGetIntegerv(GL_BLEND_EQUATION_ALPHA, intBuffer);
		if (equationRgb != this.equationRgb || intBuffer.get(0) != equationAlpha) {
			String detail = this.equationRgb + "," + equationAlpha + " != " + equationRgb + "," + intBuffer.get(0);
			if ((declared & BLEND_EQUATION) != 0) throw stale("blend equation", detail);
			throw new IllegalStateException("Assumed GL state does not match actual blend equation: " + detail);
		}

		if ((declared & CULL_FACE) != 0 && gl.glIsEnabled(GL_CULL_FACE) != cull) throw stale("cull face", cull + " != " + !cull);

		if ((declared & TARGET) != 0) {
			intBuffer.clear();
			gl.glGetIntegerv(GL_FRAMEBUFFER_BINDING, intBuffer);
			if (intBuffer.get(0) != targetHandle) throw stale("target", targetHandle + " != " + intBuffer.get(0));
		}

		if ((declared & VIEWPORT) != 0) {
			intBuffer.clear();
			gl.glGetIntegerv(GL_VIEWPORT, intBuffer);
			if (intBuffer.get(0) != viewportX || intBuffer.get(1) != viewportY || intBuffer.get(2) != viewportWidth
				|| intBuffer.get(3) != viewportHeight)
				throw stale("viewport", viewportX + "," + viewportY + "," + viewportWidth + "," + viewportHeight + " != "
					+ intBuffer.get(0) + "," + intBuffer.get(1) + "," + intBuffer.get(2) + "," + intBuffer.get(3));
		}

		if ((declared & SCISSOR) != 0) {
			boolean enabled = gl.glIsEnabled(GL_SCISSOR_TEST);
			intBuffer.clear();
			gl.glGetIntegerv(GL_SCISSOR_BOX, intBuffer);
			if (enabled != scissor || intBuffer.get(0) != scissorX || intBuffer.get(1) != scissorY
				|| intBuffer.get(2) != scissorWidth || intBuffer.get(3) != scissorHeight)
				throw stale("scissor", scissor + " " + scissorX + "," + scissorY + "," + scissorWidth + "," + scissorHeight + " != "
					+ enabled + " " + intBuffer.get(0) + "," + intBuffer.get(1) + "," + intBuffer.get(2) + "," + intBuffer.get(3));
		}

		if ((declared & CLEAR_COLOR) != 0) {
			FloatBuffer floatBuffer = this.floatBuffer;
			floatBuffer.clear();
			gl.glGetFloatv(GL_COLOR_CLEAR_VALUE, floatBuffer);
			if (floatBuffer.get(0) != clearR || floatBuffer.get(1) != clearG || floatBuffer.get(2) != clearB
				|| floatBuffer.get(3) != clearA)
				throw stale("clear color", clearR + "," + clearG + "," + clearB + "," + clearA + " != " + floatBuffer.get(0) + ","
					+ floatBuffer.get(1) + "," + floatBuffer.get(2) + "," + floatBuffer.get(3));
		}
	}

	static private IllegalStateException stale (String component, String detail) {
		return new IllegalStateException("Declared GL state does not match actual " + component + ": " + detail);
	}
}
