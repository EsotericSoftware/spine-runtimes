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

package com.esotericsoftware.spine.render;

import static com.esotericsoftware.spine.BlendMode.*;
import static com.esotericsoftware.spine.utils.SpineUtils.*;

import com.badlogic.gdx.utils.IntArray;

/** Internal. Appends {@link RenderCommands} records for {@link RenderCompiler} and its emitters. */
public final class CommandWriter extends RenderCommands { // Ports: use internal/friend access on RenderCommands.
	private final IntArray passTargets = new IntArray();
	private boolean clamping;
	private int clampX, clampY, clampWidth, clampHeight;

	CommandWriter () {
	}

	/** Appends a record with zeroed fields, returning its offset. */
	public int command (int op) {
		int c = commandsSize, size = size(op);
		if (commands.length < c + size) commands = grow(commands, c, size);
		int[] commands = this.commands;
		commands[c] = op;
		for (int i = c + 1, n = c + size; i < n; i++)
			commands[i] = 0;
		commandsSize = c + size;
		return c;
	}

	/** @param keep Loads the target when an earlier pass of the product wrote it, else the pass clears what it samples. */
	public int passBegin (int target, int x, int y, int width, int height, boolean keep) {
		int load = DONT_CARE;
		if (keep) {
			if (passTargets.contains(target))
				load = LOAD;
			else
				passTargets.add(target);
		}
		int p = command(PASS_BEGIN);
		int[] commands = this.commands;
		commands[p + PASS_TARGET] = target;
		commands[p + PASS_LOAD] = load;
		commands[p + PASS_REGION] = x;
		commands[p + PASS_REGION + 1] = y;
		commands[p + PASS_REGION + 2] = width;
		commands[p + PASS_REGION + 3] = height;
		return p;
	}

	/** Grows a PASS_BEGIN's region to include a rect. */
	public void passRegion (int pass, int x, int y, int width, int height) {
		int[] commands = this.commands;
		int r = pass + PASS_REGION, x1 = Math.min(commands[r], x), y1 = Math.min(commands[r + 1], y);
		int x2 = Math.max(commands[r] + commands[r + 2], x + width), y2 = Math.max(commands[r + 1] + commands[r + 3], y + height);
		commands[r] = x1;
		commands[r + 1] = y1;
		commands[r + 2] = x2 - x1;
		commands[r + 3] = y2 - y1;
	}

	/** Scissors the states appended until {@link #unclamp()} to the rect: unscissored states get it as their scissor, others
	 * their scissor within it. For producer passes into a region of a shared target. */
	public void clamp (int x, int y, int width, int height) {
		clamping = true;
		clampX = x;
		clampY = y;
		clampWidth = width;
		clampHeight = height;
	}

	public void unclamp () {
		clamping = false;
	}

	/** Appends a DRAW state, bindings {@link #NONE}. A {@link #clamp(int, int, int, int)} rect applies. */
	public int state (int program, int variant, int blend, int flags, int viewportX, int viewportY, int viewportWidth,
		int viewportHeight, int uniforms) {
		int t = statesSize;
		if (states.length < t + STATE_SIZE) states = grow(states, t, STATE_SIZE);
		statesSize = t + STATE_SIZE;
		int[] states = this.states;
		states[t + STATE_PROGRAM] = program;
		states[t + STATE_VARIANT] = variant;
		states[t + STATE_BLEND] = blend;
		states[t + STATE_FLAGS] = flags;
		states[t + STATE_VIEWPORT] = viewportX;
		states[t + STATE_VIEWPORT + 1] = viewportY;
		states[t + STATE_VIEWPORT + 2] = viewportWidth;
		states[t + STATE_VIEWPORT + 3] = viewportHeight;
		states[t + STATE_SCISSOR] = 0;
		states[t + STATE_SCISSOR + 1] = 0;
		states[t + STATE_SCISSOR + 2] = 0;
		states[t + STATE_SCISSOR + 3] = 0;
		if (clamping) {
			if ((flags & SCISSOR_MASK) == SCISSOR_OFF) states[t + STATE_FLAGS] = flags & ~SCISSOR_MASK | SCISSOR_RECT;
			states[t + STATE_SCISSOR] = clampX;
			states[t + STATE_SCISSOR + 1] = clampY;
			states[t + STATE_SCISSOR + 2] = clampWidth;
			states[t + STATE_SCISSOR + 3] = clampHeight;
		}
		states[t + STATE_UNIFORMS] = uniforms;
		states[t + STATE_DATA] = NONE;
		states[t + STATE_PAINT] = NONE;
		states[t + STATE_CLIP] = NONE;
		states[t + STATE_FEATHER] = NONE;
		return t;
	}

	public void scissor (int state, int x, int y, int width, int height) {
		if (clamping) {
			int x2 = Math.min(x + width, clampX + clampWidth), y2 = Math.min(y + height, clampY + clampHeight);
			x = Math.max(x, clampX);
			y = Math.max(y, clampY);
			width = Math.max(x2 - x, 0);
			height = Math.max(y2 - y, 0);
		}
		int[] states = this.states;
		states[state + STATE_SCISSOR] = x;
		states[state + STATE_SCISSOR + 1] = y;
		states[state + STATE_SCISSOR + 2] = width;
		states[state + STATE_SCISSOR + 3] = height;
	}

	/** Appends a DRAW with the state and geometry kind, texture {@link #NONE}, geometry fields zeroed, draw order -1. */
	public int draw (int state, int geometry) {
		int c = commandsSize;
		if (commands.length < c + DRAW_SIZE) commands = grow(commands, c, DRAW_SIZE);
		commandsSize = c + DRAW_SIZE;
		int[] commands = this.commands;
		commands[c] = DRAW;
		commands[c + DRAW_STATE] = state;
		commands[c + DRAW_TEXTURE] = NONE;
		commands[c + DRAW_GEOMETRY] = geometry;
		for (int i = c + DRAW_GEOMETRY + 1, n = c + DRAW_ORDER; i < n; i++)
			commands[i] = 0;
		commands[c + DRAW_ORDER] = -1;
		return c;
	}

	public void clearRegion (int x, int y, int width, int height, float value) {
		int c = command(CLEAR);
		int[] commands = this.commands;
		commands[c + CLEAR_RECT] = x;
		commands[c + CLEAR_RECT + 1] = y;
		commands[c + CLEAR_RECT + 2] = width;
		commands[c + CLEAR_RECT + 3] = height;
		commands[c + CLEAR_VALUE] = Float.floatToRawIntBits(value);
	}

	/** Reserves floats in {@link #values}, returning the offset. */
	public int values (int count) {
		int v = valuesSize;
		if (values.length < v + count) values = grow(values, v, count);
		valuesSize = v + count;
		return v;
	}

	void refreshArenas () {
		Object[] items = objects;
		items[OBJECT_VALUES] = values;
		items[OBJECT_CLIP_POSITIONS] = clipPositions.items;
		items[OBJECT_CLIP_UVS] = clipUvs.items;
		items[OBJECT_CLIP_INDICES] = clipIndices.items;
	}

	/** Reserves a uniform block with the projection and zeros, returning its offset. */
	public int uniforms (float[] projection) {
		int u = values(UNIFORMS_SIZE);
		float[] values = this.values;
		System.arraycopy(projection, 0, values, u, 16);
		for (int i = u + UNIFORM_VIEWPORT, n = u + UNIFORMS_SIZE; i < n; i++)
			values[i] = 0;
		return u;
	}

	/** The {@link #UNIFORM_FLAGS} preblend of a blend mode whose equation needs the program's output adjusted, else 0. */
	static public int preblend (int blend) {
		return blend == BLEND_LIGHTEN ? 1
			: blend == BLEND_DARKEN ? 2 : blend == BLEND_LINEAR_BURN ? 3 : blend == BLEND_MULTIPLY2 ? 4 : 0;
	}

	/** Sets a block's viewport uniform: center x, y, half width, height. */
	public void viewport (int uniforms, int x, int y, int width, int height) {
		float w = width * 0.5f, h = height * 0.5f;
		float[] values = this.values;
		values[uniforms + UNIFORM_VIEWPORT] = x + w;
		values[uniforms + UNIFORM_VIEWPORT + 1] = y + h;
		values[uniforms + UNIFORM_VIEWPORT + 2] = w;
		values[uniforms + UNIFORM_VIEWPORT + 3] = h;
	}

	public void vec4 (int offset, float x, float y, float z, float w) {
		float[] values = this.values;
		values[offset] = x;
		values[offset + 1] = y;
		values[offset + 2] = z;
		values[offset + 3] = w;
	}

	/** Appends a group color pair, returning its offset. */
	int colors (float r, float g, float b, float a, float darkR, float darkG, float darkB) {
		int i = values(COLOR_PAIR_SIZE);
		float[] values = this.values;
		values[i] = r;
		values[i + 1] = g;
		values[i + 2] = b;
		values[i + 3] = a;
		values[i + 4] = darkR;
		values[i + 5] = darkG;
		values[i + 6] = darkB;
		values[i + 7] = 0;
		return i;
	}

	/** Returns the object's index, adding it unless it is the last. */
	public int object (Object object) {
		int index = objectsSize;
		Object[] objects = this.objects;
		if (objects[index - 1] == object) return index - 1;
		if (objects.length == index) this.objects = objects = grow(objects, index, 1);
		objects[index] = object;
		objectsSize = index + 1;
		return index;
	}

	int objects (Object[] objects, int start, int end) {
		int index = objectsSize, count = end - start;
		if (this.objects.length < index + count) this.objects = grow(this.objects, index, count);
		System.arraycopy(objects, start, this.objects, index, count);
		objectsSize = index + count;
		return index;
	}

	Marker marker () {
		int index = markerCount++;
		if (markersUsed < markerCount) markersUsed = markerCount;
		return Marker.pooled(markers, index);
	}

	void clear () {
		super.clear();
		passTargets.clear();
		clamping = false;
	}
}
