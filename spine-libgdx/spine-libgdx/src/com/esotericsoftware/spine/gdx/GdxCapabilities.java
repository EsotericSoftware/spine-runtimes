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

import java.nio.IntBuffer;

import com.badlogic.gdx.Application.ApplicationType;
import com.badlogic.gdx.Gdx;
import com.badlogic.gdx.graphics.GL30;
import com.badlogic.gdx.graphics.Pixmap.Format;
import com.badlogic.gdx.graphics.glutils.FrameBuffer;
import com.badlogic.gdx.graphics.glutils.GLFrameBuffer.FrameBufferBuilder;
import com.badlogic.gdx.utils.BufferUtils;

import com.esotericsoftware.spine.render.Capabilities;

/** Probes the libgdx device for its {@link Capabilities}. */
public class GdxCapabilities {
	/** Texture units left to batch shaders: 1-3. */
	static public final int RESERVED_UNITS = 3;

	/** Set when GL20 texture uploads with null pixels read the bound pixel unpack buffer from offset 0, as JGLFW does. */
	static boolean nullPixelsUnpack;

	static private volatile Capabilities instance;
	static private volatile int desktopGL = -1;

	/** Returns the immutable device capabilities. The first call probes and must be on the GL thread with a current context.
	 * Headless applications get empty capabilities, not cached. */
	static public Capabilities get () {
		Capabilities instance = GdxCapabilities.instance;
		if (instance == null) {
			if (gl == null) {
				if (app != null && app.getType() == ApplicationType.HeadlessDesktop)
					return new Capabilities(false, false, false, 0, 0, false, false, false);
				throw new IllegalStateException("Capabilities requires the GL thread with a current context.");
			}
			boolean desktop = desktopGL(), gl30 = Gdx.gl30 != null;

			IntBuffer buffer = BufferUtils.newIntBuffer(16);
			gl.glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, buffer);
			int samplers = buffer.get(0);

			buffer.clear();
			gl.glGetIntegerv(GL_MAX_TEXTURE_SIZE, buffer);
			int textureSize = buffer.get(0);

			boolean highp = desktop || gl30 || app.getType() == ApplicationType.WebGL;
			if (!highp) {
				buffer.clear();
				IntBuffer precision = BufferUtils.newIntBuffer(1);
				gl.glGetShaderPrecisionFormat(GL_FRAGMENT_SHADER, GL_HIGH_FLOAT, buffer, precision);
				highp = precision.get(0) > 0;
			}

			buffer.clear();
			gl.glGetIntegerv(GL_FRAMEBUFFER_BINDING, buffer);
			int boundTarget = buffer.get(0);

			buffer.clear();
			gl.glGetIntegerv(GL_RENDERBUFFER_BINDING, buffer);
			int boundRenderbuffer = buffer.get(0);

			buffer.clear();
			gl.glGetIntegerv(GL_TEXTURE_BINDING_2D, buffer);
			int boundTexture = buffer.get(0);

			instance = new Capabilities( //
				probeFloatTexture(desktop, gl30), //
				highp, //
				desktop || gl30 || extension("OES_standard_derivatives"), //
				Math.max(0, samplers - RESERVED_UNITS), textureSize, //
				probeRgba8Target(), //
				probeR8Target(gl30), //
				desktop || gl30 || extension("EXT_blend_minmax")); // On WebGL1 this also enables it.

			drainErrors();
			gl.glBindFramebuffer(GL_FRAMEBUFFER, boundTarget);
			gl.glBindRenderbuffer(GL_RENDERBUFFER, boundRenderbuffer);
			gl.glBindTexture(GL_TEXTURE_2D, boundTexture);
			GdxCapabilities.instance = instance;
		}
		return instance;
	}

	static private boolean probeFloatTexture (boolean desktop, boolean gl30) {
		if (gl30) return true;
		if (desktop) return graphics.supportsExtension("GL_ARB_texture_float");
		if (!extension("OES_texture_float")) return false;
		drainErrors();
		int handle = gl.glGenTexture();
		gl.glBindTexture(GL_TEXTURE_2D, handle);
		gl.glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 4, 4, 0, GL_RGBA, GL_FLOAT, null);
		boolean success = gl.glGetError() == GL_NO_ERROR;
		gl.glDeleteTexture(handle);
		return success;
	}

	static private boolean probeRgba8Target () {
		try {
			new FrameBuffer(Format.RGBA8888, 4, 4, false).dispose();
			return true;
		} catch (Throwable ex) {
			return false;
		}
	}

	static private boolean probeR8Target (boolean gl30) {
		if (!gl30 && !graphics.supportsExtension("GL_ARB_texture_rg") && !extension("EXT_texture_rg")) return false;
		try {
			new FrameBufferBuilder(4, 4).addColorTextureAttachment(r8Format(), GL30.GL_RED, GL_UNSIGNED_BYTE).build().dispose();
			return true;
		} catch (Throwable ex) {
			return false;
		}
	}

	/** True for desktop OpenGL, false for OpenGL ES, including ANGLE on desktop, and WebGL. GL thread only. */
	static boolean desktopGL () {
		int desktop = desktopGL;
		if (desktop == -1) {
			desktop = app.getType() == ApplicationType.Desktop && !gl.glGetString(GL_VERSION).startsWith("OpenGL ES") ? 1 : 0;
			desktopGL = desktop;
		}
		return desktop == 1;
	}

	/** The internal format of R8 targets: unsized for EXT_texture_rg on OpenGL ES 2. */
	static int r8Format () {
		return Gdx.gl30 != null || desktopGL() ? GL30.GL_R8 : GL30.GL_RED;
	}

	/** An ES or WebGL extension, which desktop contexts like ANGLE's report with the GL_ prefix. */
	static private boolean extension (String name) {
		return graphics.supportsExtension(name) || graphics.supportsExtension("GL_" + name);
	}

	static private void drainErrors () {
		for (int i = 0; i < 8 && gl.glGetError() != GL_NO_ERROR; i++) {
		}
	}
}
